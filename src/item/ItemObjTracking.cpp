#define NW4R_MATH_BROADWAY
#include "item/ItemObjTracking.hpp"

#include "field/CourseModel.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemMath.hpp"
#include "item/ItemNormalize.hpp"
#include "item/ItemPlayer.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartState.hpp"
#include "system/RaceGlobals.hpp"
#include "system/RaceManager.hpp"

// TODO: rename these once the files they live in name them.
extern "C" {
f32 KartObjectProxy_getTriggersCollisionRadius(const Kart::KartObjectProxy* kart);
bool fn_1_80EB0(const Kart::KartObjectProxy* kart);
bool KartObjectProxy_isRespawning(const Kart::KartObjectProxy* kart);
bool fn_1_2AD3B4(const Kart::KartObjectProxy* kart);
const EGG::Vector3f* PlayerPointers_getMalCol2(const Kart::KartObjectProxy* kart);
}

namespace Item {

void ItemObjTracking::resetTracking() {
  mTarget = nullptr;
  mTargetDist = 0.0f;
  mWaitFrames = 0;
}

void ItemObjTracking::onSpawn() {
  ItemObj::onSpawn();
  mTarget = nullptr;
  mTargetDist = 0.0f;
}

inline void negate(EGG::Vector3f* out, const EGG::Vector3f* v) {
  f32 scale = -1.0f;
  VEC3Scale(out, v, scale);
}

inline f32 getDistSq(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  return PSVECSquareDistance((const Vec*)&a, (const Vec*)&b);
}

inline f32 getDist(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  return checkedSqrt(getDistSq(a, b));
}

inline void addScaled(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b,
                      f32 scale) {
  out.x = a.x + b.x * scale;
  out.y = a.y + b.y * scale;
  out.z = a.z + b.z * scale;
}

inline void limitLength(EGG::Vector3f& v, f32 max) {
  f32 lenSq = VEC3LenSq(&v);
  if (!(lenSq <= max * max)) {
    VEC3Scale(&v, &v, max * FrSqrt(lenSq));
  }
}

inline bool isWithinFlat(const EGG::Vector3f& v, f32 dist) {
  return v.x * v.x + v.z * v.z < dist * dist;
}

// True if the angle between the vectors is smaller than the one with the given sine.
inline bool isAngleBelow(const EGG::Vector3f& a, const EGG::Vector3f& b, f32 sin) {
  f32 dot = VEC3Dot(&a, &b);
  return dot > 0.0f && dot * dot > (1.0f - sin * sin) * (VEC3LenSq(&a) * VEC3LenSq(&b));
}

// Kart state in groups of flags, each with the ones before it. The names are guesses.
inline bool testHit(Kart::KartState* state) {
  bool ret = true;
  if ((state->field(1) & 0x102) == 0 && (state->field(2) & 0x20c6000) == 0) {
    ret = false;
  }
  return ret;
}

inline bool isHit(Kart::KartState* state) { return testHit(state); }

inline bool testRespawning(Kart::KartState* state) {
  bool ret = true;
  if (!isHit(state) && (state->field(0) & 0x10) == 0) {
    ret = false;
  }
  return ret;
}

inline bool isRespawning(Kart::KartState* state) { return testRespawning(state); }

inline bool testStopped(Kart::KartState* state) {
  bool ret = true;
  if (!isRespawning(state) && (state->field(4) & 0x80) == 0) {
    ret = false;
  }
  return ret;
}

inline bool isStopped(Kart::KartState* state) { return testStopped(state); }

inline bool testStunned(Kart::KartState* state) {
  bool ret = true;
  if (!isStopped(state) && (state->field(1) & 0x80000019) == 0) {
    ret = false;
  }
  return ret;
}

inline bool isStunned(Kart::KartState* state) { return testStunned(state); }

inline bool testOutOfControl(Kart::KartState* state) {
  bool ret = true;
  if (!isStunned(state) && (state->field(2) & 0xa008000) == 0) {
    ret = false;
  }
  return ret;
}

inline bool isOutOfControl(Kart::KartState* state) { return testOutOfControl(state); }

bool ItemObjTracking::track(bool breaksAtWall, f32 speed, f32 accel) {
  bool isLost = false;
  EGG::Vector3f back;
  negate(&back, PlayerPointers_getMalCol2(mTarget));
  f32 rate = fn_1_2AD3B4(mTarget) ? 0.01f : 0.05f;
  VEC3Lerp(&mTargetBack, &mTargetBack, &back, rate);

  if (mFlags78 & 0x20) {
    f32 distSq = PSVECSquareDistance((const Vec*)&mPos, (const Vec*)&mTarget->getPos());
    f32 slow = clamp(remap(checkedSqrt(distSq), 500.0f, 3000.0f, 0.93f, 1.0f), 0.93f, 1.0f);
    mSpeed.x *= slow;
    mSpeed.z *= slow;
  } else {
    if (isOutOfControl(mTarget->kartState())) {
      speed *= 0.5f;
    }
    f32 distSq = PSVECSquareDistance((const Vec*)&mPos, (const Vec*)&mTarget->getPos());
    f32 ahead = clamp(remap(checkedSqrt(distSq), 0.0f, 4000.0f, 0.0f, 2000.0f), 0.0f, 2000.0f);
    ahead *= mTarget->getSpeedRatioCapped();
    addScaled(mTargetPos, mTarget->getPos(), mTargetBack, ahead);
    EGG::Vector3f v;
    VEC3Sub(&v, &mTargetPos, &mPos);
    if (!mTarget->mIsRemote) {
      f32 height = VEC3Dot(&mUp, &v);
      if ((height > 1050.0f || height < -1550.0f) && isWithinFlat(v, 150.0f)) {
        isLost = true;
      }
    }
    mTargetDist = normalizeLen(v, v);
    VEC3Scale(&v, &v, speed);
    if (isOnline() && mTarget->mIsRemote && mTargetDist < KartObjectProxy_getTriggersCollisionRadius(mTarget->mKart)) {
      mWaitFrames++;
      if (mWaitFrames > 300) {
        breakByPlayer(false, mTarget->mPlayerIdx);
        return false;
      }
      v.set(0.0f, 0.0f, 0.0f);
    }
    VEC3Sub(&v, &v, &mTrackSpeed);
    VEC3Scale(&v, &v, accel);
    VEC3Add(&mTrackSpeed, &mTrackSpeed, &v);
    limitLength(mTrackSpeed, lerp(75.0f, 25.0f, mTarget->getSpeedRatioCapped()));

    // The rest of the speed gets closer to that of the target.
    VEC3Sub(&v, playerPointers_getSpeed(mTarget), &mSpeed);
    v.y = 0.0f;
    VEC3Scale(&v, &v, accel);
    EGG::Vector3f delta =
        Kart::KartObjectManager::spInstance->getObject(getThrowerIdx())->getPos();
    VEC3Sub(&delta, &mPos, &delta);
    if (VEC3Dot(&v, &delta) < 0.0f) {
      // Keep the shell from coming back to the player who threw it.
      f32 dist = normalizeLen(delta, delta);
      f32 part = clamp(remap(dist, 2000.0f, 500.0f, 0.0f, 1.0f), 0.0f, 1.0f);
      EGG::Vector3f along;
      fn_1_2CE46C(&v, &delta, &along);
      VEC3Scale(&along, &along, part);
      VEC3Sub(&v, &v, &along);
    }
    VEC3Add(&mSpeed, &mSpeed, &v);
  }

  mTarget->_239 = true;
  f32 height = mHeight;
  VEC3Add(&mPos, &mTrackSpeed, &mPos);
  VEC3Add(&mPos, &mSpeed, &mPos);
  if (Field::CourseModel::spInstance->checkSphereFullPush(
          mPos, mLastPos, COL_ITEM, &mCol.mInfo, &mCol.mKclFlags, height, mDelay)) {
    VEC3Add(&mPos, &mPos, &mCol.mInfo.tangentOff);
    if (Field::lookupCollisionEntry(&mCol.mKclFlags, COL_ANY)) {
      mUp = mCol.mInfo.floorNrm;
      removeParallel(mSpeed, mUp, mSpeed);
      setBrightness(Field::closestCollisionEntry->attribute >> 8 & 7);
    }
    if ((mCol.mKclFlags & COL_WALL) && !_1cc && breaksAtWall) {
      breakByObject(true);
      return false;
    }
    if (mCol.mKclFlags & 0x20000) {
      disappear(true);
      return false;
    }
    if (mCol.mKclFlags & 0x10000) {
      _1cf = true;
    }
  }
  calcGravity();
  return isLost;
}

// The player is out of the race for a moment or cannot be hit.
inline bool isOut(ItemPlayer* player) {
  return (KartObjectProxy_isRespawning(player) || player->mUseTimer > 0) ? true : false;
}

inline f32 getLenSqFlat(const EGG::Vector3f* v) { return v->x * v->x + v->z * v->z; }

inline void ItemObjTracking::setTarget(ItemPlayer* player) {
  mTarget = player;
  mWaitFrames = 0;
  mTargetDist = getDist(mPos, mTarget->getPos());
  mTargetPos = mTarget->getPos();
  negate(&mTargetBack, PlayerPointers_getMalCol2(mTarget));
}

f32 ItemObjTracking::checkTarget(u8 playerIdx, f32* bestDistSq, bool needsPosition) {
  u8 throwerIdx = getThrowerIdx();
  System::RaceManagerPlayer** racePlayers = System::RaceManager::spInstance->players;
  u8 position = racePlayers[playerIdx]->position;
  if (throwerIdx < 12 && needsPosition) {
    u8 throwerPosition = racePlayers[throwerIdx]->position;
    if (throwerPosition <= position) {
      if (throwerPosition != 1) {
        return 0.0f;
      }
      // The first player can only hit those right behind.
      if (position > 3) {
        return 0.0f;
      }
      if (position == 1 && RaceGlobals::playerCount > 1) {
        return 0.0f;
      }
    }
  }
  ItemPlayer* player = &ItemManager::spInstance->mPlayers[playerIdx];
  if (isOut(player) || (position != 1 && fn_1_80EB0(player))) {
    return 0.0f;
  }
  if (isSameTeam(playerIdx)) {
    return 0.0f;
  }
  EGG::Vector3f delta;
  VEC3Sub(&delta, &player->getPos(), &mPos);
  f32 distSq = getLenSqFlat(&delta);
  if (distSq > 16000000.0f || distSq > *bestDistSq) {
    return 0.0f;
  }
  if (!isAngleBelow(mSpeed, delta, 0.95f)) {
    return 0.0f;
  }
  f32 height = VEC3Dot(&mUp, &delta);
  if (height > 1000.0f || height < -1500.0f) {
    return 0.0f;
  }
  if (mFlags7c & FLAG7C_HELD) {
    return 0.0f;
  }
  startTracking(playerIdx);
  *bestDistSq = distSq;
  return 1.0f;
}

bool ItemObjTracking::findTarget(bool needsPosition, bool isSlow) {
  bool ret = false;
  f32 bestDistSq = 3.4028235e38f; // any distance
  for (u8 i = 0, count = RaceGlobals::playerCount; i < count; i++) {
    if (isSlow && !RaceGlobals::isUpdateFrame(i)) {
      continue;
    }
    if (checkTarget(i, &bestDistSq, needsPosition)) {
      ret = true;
    }
  }
  return ret;
}

void ItemObjTracking::startTracking(u8 playerIdx) {
  setTarget(&ItemManager::spInstance->mPlayers[playerIdx]);
  mTrackSpeed.set(0.0f, 0.0f, 0.0f);
}

void ItemObjTracking::changeTarget(u8 playerIdx) {
  mTarget = &ItemManager::spInstance->mPlayers[playerIdx];
  mWaitFrames = 0;
  mTargetDist = getDist(mPos, mTarget->getPos());
  mTargetPos = mTarget->getPos();
  negate(&mTargetBack, PlayerPointers_getMalCol2(mTarget));
}

void ItemObjTracking::stopTracking() {
  VEC3Add(&mSpeed, &mSpeed, &mTrackSpeed);
  mTarget = nullptr;
  startSlide();
}

} // namespace Item
