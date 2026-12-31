#define NW4R_MATH_BROADWAY
#include "item/ItemObjTarget.hpp"

#include <nw4r/math/mathTriangular.hpp>

#include "field/CourseModel.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemMath.hpp"
#include "item/ItemNormalize.hpp"
#include "item/ItemPlayer.hpp"
#include "kart/KartMove.hpp"
#include "kart/KartObjectManager.hpp"
#include "system/RaceConfig.hpp"

// Always null
extern u32* const lbl_1_rodata_16FAC;

// TODO: rename these once the file they live in names them.
extern "C" {
bool fn_1_80F90(const Kart::KartObjectProxy* kart);
bool fn_1_80FC4(const Kart::KartObjectProxy* kart);
}

namespace Item {

// The player is out of the race for a moment or cannot be hit.
inline bool isOut(ItemPlayer* player) {
  return fn_1_80FC4(player) || player->mUseTimer > 0;
}

void ItemObjTarget::resetTarget() {
  mTarget = nullptr;
  mCircleAngle = 0;
}

void ItemObjTarget::onSpawn() {
  ItemObj::onSpawn();
  mTarget = nullptr;
  _2a9 = false;
  mClosePlayerIdx = NO_PLAYER;
}

const EGG::Vector3f& ItemObjTarget::updateTargetPos(ItemPlayer* target) {
  if (isOut(target)) {
    mFollowsTarget = false;
  }
  if (mFollowsTarget) {
    mTargetPos = target->getPos();
  }
  return mTargetPos;
}

inline void addScaled(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b,
                      f32 scale) {
  out.x = a.x + b.x * scale;
  out.y = a.y + b.y * scale;
  out.z = a.z + b.z * scale;
}

inline bool isBehind(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  if (a.x * b.x + a.z * b.z < 0.0f) {
    return true;
  }
  return false;
}

inline bool checkGround(const EGG::Vector3f& pos, const EGG::Vector3f& lastPos, u32 mask,
                        Field::ColInfo* info, f32 radius, s16 delay) {
  return Field::CourseModel::spInstance->checkSphereFull(pos, lastPos, mask, info,
                                                         lbl_1_rodata_16FAC, radius, delay);
}

inline void limitLength(EGG::Vector3f& v, f32 max) {
  f32 lenSq = VEC3LenSq(&v);
  if (!(lenSq <= max * max)) {
    VEC3Scale(&v, &v, max * FrSqrt(lenSq));
  }
}

void ItemObjTarget::chase(f32 maxSpeed, f32 radius, f32 speedRate, f32 turnRate, u16 angle,
                          bool isTurn) {
  Kart::KartMove* move = mTarget->kartMove();
  mTargetDir = move->intVelDir();
  if (!_2a9 && mTimer < 30) {
    turnRate = clamp(remap((f32)mTimer, 0.0f, 30.0f, 0.0f, turnRate), 0.0f, turnRate);
  }

  EGG::Vector3f v;
  PSVECCrossProduct((const Vec*)&mTargetDir, (const Vec*)&move->smoothedUp(), (Vec*)&v);
  f32 sin;
  f32 cos;
  nw4r::math::SinCosIdx(&sin, &cos, angle);
  VEC3Scale(&mOffset, &v, radius * cos);
  addScaled(mOffset, mTargetDir, radius * sin);
  addScaled(v, mOffset, mTargetDir, 300.0f);
  updateTargetPos(mTarget);
  VEC3Add(&v, &mTargetPos, &v);
  VEC3Sub(&mDelta, &v, &mPos);
  VEC3Scale(&v, &mDelta, speedRate);
  if (isTurn) {
    if (isBehind(mSpeed, v)) {
      if (mSpeed.z * v.x - mSpeed.x * v.z > 0.0f) {
        v.x = mSpeed.z;
        v.z = -mSpeed.x;
      } else {
        v.z = mSpeed.x;
        v.x = -mSpeed.z;
      }
    }
  }
  limitLength(v, maxSpeed);
  VEC3Lerp(&mSpeed, &mSpeed, &v, turnRate);
  VEC3Add(&mPos, &mPos, &mSpeed);
  if (checkGround(mPos, mLastPos, COL_ITEM & ~0x400, &mCol.mInfo, mHeight, mDelay)) {
    mPos.y += mCol.mInfo.tangentOff.y;
  }
}

void ItemObjTarget::chase(f32 speedRate, f32 maxSpeed, f32 radius) {
  chase(maxSpeed, radius, speedRate, 0.125f, 0, true);
}

void ItemObjTarget::circle(f32 speedRate, f32 maxSpeed, f32 radius, s32 angleSpeed) {
  mCircleAngle += angleSpeed;
  chase(maxSpeed, radius, speedRate, 0.5f, mCircleAngle, false);
}

void ItemObjTarget::hover(f32 rate, f32 height) {
  mTargetDir = mTarget->kartMove()->intVelDir();
  updateTargetPos(mTarget);
  EGG::Vector3f v;
  addScaled(v, mTargetPos, mTargetDir, 210.0f);
  // The original stores y twice.
  *(volatile f32*)&v.y = v.y + height;
  VEC3Sub(&v, &v, &mPos);
  VEC3Scale(&mSpeed, &v, rate);
  VEC3Add(&mPos, &mPos, &mSpeed);
}

inline bool isWithinFlat(const EGG::Vector3f& v, f32 dist) {
  return v.x * v.x + v.z * v.z < dist * dist;
}

inline bool isWithin(const EGG::Vector3f& v, f32 dist) { return VEC3LenSq(&v) < dist * dist; }

// True if the angle between the vectors is smaller than the given one.
inline bool isAngleBelow(const EGG::Vector3f& a, const EGG::Vector3f& b, f32 fidx) {
  f32 sin = nw4r::math::SinFIdx(fidx);
  f32 dot = VEC3Dot(&a, &b);
  return dot > 0.0f && dot * dot > (1.0f - sin * sin) * (VEC3LenSq(&a) * VEC3LenSq(&b));
}

bool ItemObjTarget::tryLock(u8 playerIdx, bool arg) {
  if (fn_1_80F90(Kart::KartObjectManager::spInstance->getObject(playerIdx))) {
    return false;
  }
  ItemPlayer* player = ItemManager::spInstance->getPlayer(playerIdx);
  const EGG::Vector3f& pos = player->getPos();
  EGG::Vector3f delta;
  VEC3Sub(&delta, &pos, &mPos);
  if (mClosePlayerIdx != playerIdx) {
    mClosePlayerIdx = player->mPoint.mIdx == mNextPoint.mIdx ? playerIdx : NO_PLAYER;
  }
  u8 closeIdx = mClosePlayerIdx;
  f32 dist = 8000.0f;
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0) {
    dist = 5000.0f;
  }
  if (!isWithinFlat(delta, dist) && closeIdx != playerIdx) {
    return false;
  }
  if ((delta.y > 1000.0f || delta.y < -1500.0f) && closeIdx != playerIdx) {
    return false;
  }
  if (isWithin(delta, 1000.0f)) {
    dist = 0.0f; // never read
  } else {
    EGG::Vector3f next;
    VEC3Sub(&next, &mNextPoint.mPos, &mPos);
    if (isAngleBelow(delta, next, 30.0f * (256.0f / 360.0f))) {
      return false;
    }
  }
  mTarget = player;
  mTargetPos = pos;
  mFollowsTarget = true;
  return true;
}

void ItemObjTarget::lock(u32 playerIdx) {
  ItemPlayer* player = &ItemManager::spInstance->mPlayers[playerIdx];
  mTarget = player;
  mTargetPos = player->getPos();
  mFollowsTarget = true;
}

// Frames until a shell turns at its full rate
extern const s32 EASE_FRAMES = 30;

} // namespace Item
