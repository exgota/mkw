// Texts of the header checks that this unit keeps its own copy of. MWCC emits the strings of an
// inline function after the vtables, and those of the first function last, so this one comes before
// the includes.
inline void retainObjBattleBalloonDiagnostics() {
  const char* const arithmeticFile = "arithmetic.h";
  const char* const squareRootError = "FSqrt: Input is out of the domain.";
}

#define EGG_VECTOR3F_DESTRUCTOR
#include <egg/math/eggVector.hpp>

#include "battle/ObjBattleBalloon.hpp"

#include <nw4r/math/mathArithmetic.hpp>
#include <nw4r/math/mathTriangular.hpp>
#include <rvl/mtx/mtx.h>
#include <stdio.h>

#include "battle/BalloonManager.hpp"
#include "field/VectorUtil.hpp"

#include "field/VectorDivide.hpp" // its constants come after those of VectorUtil.hpp
#include "geo/obj/ObjectUtil.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartState.hpp"
#include "sound/ObjectActor.hpp"

using namespace Field;

namespace Kart {
/// Only what is needed here
class KartSnd {
public:
  u8 _00[0xe0];
  bool mIsLocal; // 0xe0
};
} // namespace Kart

extern "C" {
extern const EGG::Vector3f lbl_802A4148;                              // ez
const EGG::Vector2f* KartObjectProxy_getBalloonsPosition(const Kart::KartObjectProxy* kart);   // where the balloons are tied, y and z
const EGG::Vector3f& KartObjectProxy_getBodyMatCol1_80590CD0(const Kart::KartObjectProxy* kart);   // its up axis
const EGG::Vector3f& PlayerPointers_getMalCol2(const Kart::KartObjectProxy* kart); // its forward axis
}

static f32 sHiddenSize = 0.1f;
static f32 sSize = 4.0f;
static f32 sRootScale = 1.7f;
static f32 sUpRate = 0.12f;
static f32 sTurnRate = 0.05f;
static f32 sStringSpeedRate = 0.99f;
static f32 sSpeedRate = 0.967f;
static f32 sStringForce = 2.0f;
static f32 sCenterForce = 1.0f;
static f32 sEndPushRate = 0.5f;
static f32 sBounceRate = 1.28f;
static f32 sImpulseRate = 0.5f;
static f32 sSeparationRate = 1.0f;
static f32 sGrowSpeed = 40.0f;
static f32 sGrownRate = 0.1f;
static f32 sDragRate = 0.12f;
static f32 sMinStringSpeed = 40.0f;
static f32 sMaxStringSpeed = 100.0f;
static f32 sStringCatchUpRate = 0.1f;
static f32 sLiftRate = 0.05f;
static f32 sStringLength = 160.0f;
static f32 sBalloonLength = 50.0f;
static f32 sSpreadAngle = 0.41f;
static f32 sSideTilt = -0.01f;
static f32 sForwardTilt = -0.003f;
static f32 sUphillOffset = 100.0f;
static f32 sRadius = 38.0f;
static u32 sAppearFrames = 40;
static u32 sDisappearFrames = 90;
static f32 sCatchUpRate = 0.1f;
static u32 sStepCount = 3;
u8 sUnusedBalloonAlpha = 0xff;

static EGG::Vector3f sBuoyancy(0.0f, 1.0f, 0.0f);
static EGG::Vector3f sGravity(0.0f, -0.35f, 0.0f);
static f32 sMinBounceSpeed = 0.0f;
static f32 sEndPullRate = 0.0f;
static f32 sEndPullForce = 0.0f;

static inline f32 getLength(const EGG::Vector3f& v) { return EGG::Math<f32>::sqrt(v.squaredLength()); }
static inline f32 lerp(f32 from, f32 to, f32 rate) { return from + rate * (to - from); }
static inline f32 maximum(f32 a, f32 b) { return a < b ? b : a; }
static inline f32 minimumOf(f32 a, f32 b) { return a > b ? b : a; }
static inline f32 clamp(f32 x, f32 low, f32 high) { return x > high ? high : (x < low ? low : x); }
static inline f32 atan2Rad(f32 y, f32 x) { return 0.024543693f * nw4r::math::Atan2FIdx(y, x); }

/// Angle between a direction and the vertical
static inline f32 getTiltAngle(const EGG::Vector3f& v) {
  f32 y = v.y;
  return atan2Rad(checkedSqrt(v.x * v.x + v.z * v.z), y);
}
static inline void makeAxisRotation(EGG::Matrix34f& mtx, const EGG::Vector3f& axis, f32 angle) {
  mtx.setBase(3, lbl_802A4100);
  mtx.setAxisRotation(axis, angle);
}
static inline void multiply(const EGG::Matrix34f& mtx, const EGG::Vector3f& v, EGG::Vector3f& result) {
  PSMTXMultVec(mtx.mtx, (const Vec*)&v, (Vec*)&result);
}
static inline void scaleVector(const EGG::Vector3f& v, f32 scale, EGG::Vector3f& result) {
  result.x = v.x * scale;
  result.y = v.y * scale;
  result.z = v.z * scale;
}
static inline const ObjBattleBalloon* getBalloon(const Battle::BalloonManager* manager, u8 playerId, u8 index) {
  return (const ObjBattleBalloon*)manager->getBalloon(playerId, index);
}
static inline Util::Random* getRandom() { return System::RaceManager::spInstance->random2; }

ObjBattleBalloon::ObjBattleBalloon(u8 idx, u8 team)
    : ObjectCollidable("\x83\x6f\x83\x8b\x81\x5b\x83\x93" /* "balloon" in Japanese */, lbl_802A4100, lbl_802A4148,
                       EGG::Vector3f(1.0f, 1.0f, 1.0f), 0),
      mIdx(idx), mTeam(team), mStates(this, STATE_COUNT, ARGUMENT_COUNT, sCatchUpRate), mEffects(EFFECT_COUNT) {
  mPlayerCount = Kart::KartObjectManager::spInstance->getCount();
  mIsGameOver = false;

  mStates.setState(STATE_INVALID, &ObjBattleBalloon::enterInvalid, &ObjBattleBalloon::calcInvalid, "Invalid");
  mStates.setState(STATE_APPEAR, &ObjBattleBalloon::enterAppear, &ObjBattleBalloon::calcAppear, "Appear");
  mStates.setState(STATE_CHANGE, &ObjBattleBalloon::enterChange, &ObjBattleBalloon::calcChange, "Change");
  mStates.setState(STATE_HOLD, &ObjBattleBalloon::enterHold, &ObjBattleBalloon::calcHold, "Hold");
  mStates.setState(STATE_DISAPPEAR, &ObjBattleBalloon::enterDisappear, &ObjBattleBalloon::calcDisappear,
                   "Disappear");

  mStates.allow(STATE_INVALID, STATE_APPEAR);
  mStates.allow(STATE_APPEAR, STATE_HOLD);
  mStates.allow(STATE_CHANGE, STATE_HOLD);
  mStates.allow(STATE_HOLD, STATE_CHANGE);
  mStates.allow(STATE_CHANGE, STATE_CHANGE);
  mStates.allow(STATE_CHANGE, STATE_DISAPPEAR);
  mStates.allow(STATE_HOLD, STATE_DISAPPEAR);
  mStates.allow(STATE_DISAPPEAR, STATE_INVALID);

  if (mTeam == 0) {
    mModelName = "ballon";
  } else if (mTeam == 1) {
    mModelName = "ballon_b";
  }
  if (mTeam == 0) {
    mEffects.create(EFFECT_POP, "rk_baloonR", false);
  } else if (mTeam == 1) {
    mEffects.create(EFFECT_POP, "rk_baloonB", false);
  }
  mSound = new Audio::ObjectActor();
}

inline EGG::Vector3f::~Vector3f() {}

ObjBattleBalloon::~ObjBattleBalloon() {}

void ObjBattleBalloon::onStart() {
  mPreviousSize = sHiddenSize;
  copyVector(lbl_802A4100, mPreviousVelocity);
  copyVector(lbl_802A4100, mPreviousCenter);
  setPosition(lbl_802A4100);
  mIsGameOver = false;
  setVisible(false);
  mArgumentIdx = 0;
  mStates.start(STATE_INVALID);
  mIsSnapped = false;
  mSound->link(this, 0x219a);
}

void ObjBattleBalloon::setVisible(bool visible) { Object::setVisible(visible && !mIsGameOver); }

void ObjBattleBalloon::appear(u32 frame, u8 playerId, u8 index, bool isAnimated) {
  pushArgument();
  getNextArgument<HoldArgument>().playerId = playerId;
  getNextArgument<HoldArgument>().index = index;
  getNextArgument<HoldArgument>().isAnimated = isAnimated;
  mStates.force(STATE_APPEAR, &mArguments[mArgumentIdx], frame);
  hold(playerId, index);
}

void ObjBattleBalloon::change(u32 frame, u8 playerId, u8 index) {
  pushArgument();
  getNextArgument<HoldArgument>().playerId = playerId;
  getNextArgument<HoldArgument>().index = index;
  mStates.request(STATE_CHANGE, &mArguments[mArgumentIdx], frame);
}

void ObjBattleBalloon::hold(u8 playerId, u8 index) {
  pushArgument();
  getNextArgument<HoldArgument>().playerId = playerId;
  getNextArgument<HoldArgument>().index = index;
  mStates.request(STATE_HOLD, &mArguments[mArgumentIdx]);
}

void ObjBattleBalloon::disappear(u32 frame, bool isReleased, bool isPopped) {
  pushArgument();
  getNextArgument<DisappearArgument>().isReleased = isReleased;
  getNextArgument<DisappearArgument>().isPopped = isPopped;
  mStates.request(STATE_DISAPPEAR, &mArguments[mArgumentIdx], frame);
  mStates.request(STATE_INVALID, nullptr);
}

void ObjBattleBalloon::hide() { mStates.request(STATE_INVALID, nullptr); }

EGG::Vector3f ObjBattleBalloon::getRootPosition(Kart::KartObjectProxy* kart) {
  if (!kart) {
    return getPositionVector();
  }
  const EGG::Vector2f* tie = KartObjectProxy_getBalloonsPosition(kart);
  EGG::Vector3f position(0.0f, tie->x, tie->y);
  EGG::Vector3f scale = Vec3_scale(kart->getScale(), sRootScale / *(f32*)((u8*)kart->kartStats() + 0x184));
  if (1.0f < scale.x && 1.0f < scale.y && 1.0f < scale.z) {
    position.set(position.x * scale.x, position.y * scale.y, position.z * scale.z);
  }
  EGG::Vector3f string(0.0f, sStringLength, 0.0f);
  EGG::Vector3f uphill(0.0f, 0.0f, 0.0f);
  f32 rise = RKSystem_ey.dot(PlayerPointers_getMalCol2(kart));
  if (0.0f < rise) {
    uphill.y = rise * sUphillOffset;
  }
  const EGG::Matrix34f& rotation = kart->getBodyRot();
  return Vec3_add(rotation.multVector(VEC3_sub(position, string)), uphill);
}

EGG::Vector3f ObjBattleBalloon::getUp(Kart::KartObjectProxy* kart, u8 index) const {
  if (!kart) {
    return RKSystem_ey;
  }
  EGG::Vector3f up = RKSystem_ey;
  // The balloons of a player stand like a fan.
  const Battle::BalloonManager* manager = lbl_1_bss_7068;
  u8 count = manager->getBalloonCount(kart->getPlayerIdx());
  EGG::Matrix34f spread;
  spread.makeR(EGG::Vector3f(0.0f, 0.0f, sSpreadAngle * ((f32)index - 0.5f * (f32)(count - 1))));
  multiply(spread, up, up);
  EGG::Matrix34f rotation = kart->getBodyRot();
  rotation.setBase(3, lbl_802A4100);
  multiply(rotation, up, up);
  const EGG::Vector3f& kartUp = KartObjectProxy_getBodyMatCol1_80590CD0(kart);
  EGG::Vector3f axis = VEC3_fromCross(RKSystem_ey, kartUp);
  if (!axis.isSmall()) {
    axis.normalise2();
    EGG::Matrix34f upright;
    makeAxisRotation(upright, axis, -getTiltAngle(kartUp));
    multiply(upright, up, up);
  }
  return up;
}

void ObjBattleBalloon::snapTo(u8 playerId, u8 index) {
  Kart::KartObjectProxy* kart = nullptr;
  if (playerId < Kart::KartObjectManager::spInstance->getCount()) {
    kart = Kart::KartObjectManager::spInstance->getObject(playerId);
  }
  f32 scale = mSize / sSize;
  copyVector(getRootPosition(kart), mRoot);
  copyVector(PlayerPointers_getMalCol2(kart), mForward);
  copyVector(getUp(kart, index), mUp);
  copyVector(lbl_802A4100, mStringVelocity);
  copyVector(Vec3_add(mRoot, Vec3_scale(mUp, sStringLength)), mStringEnd);
  copyVector(lbl_802A4100, mImpulse);
  copyVector(lbl_802A4100, mVelocity);
  copyVector(Vec3_add(mStringEnd, Vec3_scale(mUp, sBalloonLength * scale)), mCenter);
  mMatrix.makeIdentity();
  updateModel();
}

void ObjBattleBalloon::calcPhysics(u8 playerId, u8 index, bool isLimited) {
  retainObjBattleBalloonDiagnostics();
  Kart::KartObjectProxy* kart = nullptr;
  if (playerId < Kart::KartObjectManager::spInstance->getCount()) {
    kart = Kart::KartObjectManager::spInstance->getObject(playerId);
  }
  // After a jump to another place the balloons start again above the player.
  if (kart && (kart->kartState()->on(0x4d) || kart->kartState()->on(Kart::KART_FLAG_VANISH_TRIGGERED) ||
               lbl_1_bss_7068->mIsMoved[playerId])) {
    if (!mIsSnapped) {
      snapTo(playerId, index);
      mIsSnapped = true;
    }
  } else {
    mIsSnapped = false;
  }

  bool isFree = kart == nullptr;
  f32 step = 1.0f / (f32)sStepCount;
  EGG::Vector3f previousRoot = mRoot;
  EGG::Vector3f root = getRootPosition(kart);
  EGG::Vector3f up = getUp(kart, index);

  // The balloons lean back when the player moves.
  if (!isFree) {
    const EGG::Vector3f& speed = *playerPointers_getSpeed(kart);
    EGG::Vector3f right = VEC3_fromCross(RKSystem_ey, PlayerPointers_getMalCol2(kart));
    if (!right.isSmall()) {
      right.normalise2();
      EGG::Vector3f tilt = Vec3_add(Vec3_scale(projectOnto(speed, EGG::Vector3f(right)), sSideTilt),
                                    Vec3_scale(rejectFrom(speed, EGG::Vector3f(right)), sForwardTilt));
      EGG::Vector3f target = Vec3_add(RKSystem_ey, tilt);
      EGG::Vector3f axis = VEC3_fromCross(RKSystem_ey, tilt);
      if (!target.isSmall() && !axis.isSmall()) {
        target.normalise2();
        axis.normalise2();
        EGG::Matrix34f mtx;
        makeAxisRotation(mtx, axis, getTiltAngle(target));
        multiply(mtx, up, up);
      }
    }
  }

  // They follow a turn slowly.
  EGG::Vector3f forward = lbl_802A4148;
  if (!isFree) {
    EGG::Vector3f kartForward = PlayerPointers_getMalCol2(kart);
    kartForward.y = 0.0f;
    if (!kartForward.isSmall()) {
      kartForward.normalise2();
      EGG::Matrix34f mtx;
      f32 cosine = mForward.dot(kartForward);
      f32 sine = VEC3_fromCross(RKSystem_ey, mForward).dot(kartForward);
      makeAxisRotation(mtx, RKSystem_ey, lerp(0.0f, atan2Rad(sine, cosine), sTurnRate));
      multiply(mtx, mForward, forward);
      cosine = kartForward.dot(forward);
      sine = VEC3_fromCross(RKSystem_ey, kartForward).dot(forward);
      makeAxisRotation(mtx, RKSystem_ey, atan2Rad(sine, cosine));
      multiply(mtx, up, up);
    }
  }
  copyVector(interpolate(EGG::Vector3f(mUp), EGG::Vector3f(up), sUpRate), up);
  if (up.isSmall()) {
    copyVector(RKSystem_ey, up);
  } else {
    up.normalise2();
  }

  f32 scale = mPreviousSize / sSize;
  EGG::Vector3f gravity = Vec3_scale(Vec3_scale(sGravity, step), step);
  EGG::Vector3f buoyancy = Vec3_scale(Vec3_scale(Vec3_scale(sBuoyancy, scale), step), step);

  EGG::Vector3f growth = lbl_802A4100;
  f32 growRate = (mSize - mPreviousSize) * lerp(1.0f, sGrownRate, mSize / sSize);
  if (0.0f < growRate) {
    EGG::Vector3f direction = Vec3_add(
        up, rejectFrom(EGG::Vector3f(getRandom()->nextF32() - 0.5f, getRandom()->nextF32() - 0.5f,
                                     getRandom()->nextF32() - 0.5f),
                       EGG::Vector3f(up)));
    if (!direction.isSmall()) {
      direction.normalise2();
      scaleVector(Vec3_scale(Vec3_scale(direction, growRate), sGrowSpeed), step, growth);
    }
  }

  // Balloons of the same player push each other away.
  EGG::Vector3f unused = lbl_802A4100;
  EGG::Vector3f separation = lbl_802A4100;
  EGG::Vector3f impulse = lbl_802A4100;
  if (kart) {
    const Battle::BalloonManager* manager = lbl_1_bss_7068;
    for (u8 i = 0; i < manager->getBalloonCount(kart->getPlayerIdx()); i++) {
      if (i != index) {
        const ObjBattleBalloon* other = getBalloon(manager, kart->getPlayerIdx(), i);
        f32 distance = sRadius * (scale + other->mPreviousSize / sSize);
        EGG::Vector3f offset = VEC3_sub(mPreviousCenter, other->mPreviousCenter);
        EGG::Vector3f push = getMissingLength(offset, distance);
        separation += Vec3_scale(Vec3_scale(push, 0.5f), sSeparationRate);
        if (0.0f < EGG::Math<f32>::sqrt(push.squaredLength()) && !offset.isSmall()) {
          EGG::Vector3f normal = offset;
          normal.normalise2();
          f32 speed = normal.dot(VEC3_sub(other->mPreviousVelocity, mPreviousVelocity));
          if (sMinBounceSpeed < speed) {
            impulse += Vec3_scale(Vec3_scale(normal, speed), sBounceRate);
          }
        }
      }
    }
    separation *= step;
    impulse *= step;
    impulse += mImpulse;
  }

  // Air pushes a fast balloon aside.
  EGG::Vector3f drag = lbl_802A4100;
  if (!mPreviousVelocity.isSmall()) {
    EGG::Vector3f direction = mPreviousVelocity;
    direction.normalise2();
    EGG::Vector3f random(getRandom()->nextF32() - 0.5f, getRandom()->nextF32() - 0.5f,
                         getRandom()->nextF32() - 0.5f);
    copyVector(rejectFrom(random, EGG::Vector3f(direction)), random);
    if (random.isSmall()) {
      copyVector(VEC3_fromNeg(RKSystem_ey), random);
    } else {
      random.normalise2();
    }
    f32 speed = 0.1f * EGG::Math<f32>::sqrt(mPreviousVelocity.squaredLength());
    scaleVector(Vec3_scale(random, minimumOf(sDragRate * (speed * speed), sRadius)), step, drag);
  }

  for (u32 i = 0; i < sStepCount; i++) {
    EGG::Vector3f endOffset = lbl_802A4100;
    EGG::Vector3f centerOffset = lbl_802A4100;
    EGG::Vector3f unusedOffset = lbl_802A4100;
    centerOffset += separation;
    EGG::Vector3f endForce = lbl_802A4100;
    if (isFree) {
      EGG::Vector3f string = VEC3_sub(mRoot, mStringEnd);
      if (!string.isSmall()) {
        EGG::Vector3f excess = getExcessLength(string, sStringLength);
        endOffset += excess;
        endForce += Vec3_scale(excess, sStringForce);
      }
    }

    EGG::Vector3f centerForce = lbl_802A4100;
    EGG::Vector3f neck = VEC3_sub(mStringEnd, mCenter);
    if (!neck.isSmall()) {
      EGG::Vector3f excess = getExcessLength(neck, sBalloonLength * scale);
      EGG::Vector3f missing = VEC3_fromNeg(getMissingLength(neck, sBalloonLength * scale));
      EGG::Vector3f push = Vec3_add(excess, missing);
      centerOffset += push;
      centerForce += Vec3_scale(push, sCenterForce);
      push *= -sEndPushRate;
      endOffset += push;
      endForce += Vec3_scale(push, sCenterForce);
      centerOffset += push;
      centerForce += Vec3_scale(push, sCenterForce);
    }

    EGG::Vector3f endPull = lbl_802A4100;
    if (!isFree) {
      EGG::Vector3f target = Vec3_add(mRoot, Vec3_scale(mUp, sStringLength));
      EGG::Vector3f pull = interpolate(EGG::Vector3f(lbl_802A4100), VEC3_sub(target, mStringEnd), sEndPullRate);
      endOffset += pull;
      copyVector(Vec3_scale(pull, sEndPullForce), endPull);
    }
    endPull.isSmall();
    if (!isFree) {
      f32 height = mStringEnd.y - mCenter.y;
      if (0.0f < height) {
        EGG::Vector3f lift(0.0f, lerp(0.0f, height, sLiftRate), 0.0f);
        centerOffset += lift;
      }
    }

    EGG::Vector3f nextRoot = interpolate(EGG::Vector3f(previousRoot), EGG::Vector3f(root), (f32)(i + 1) * step);
    EGG::Vector3f end = Vec3_add(Vec3_add(nextRoot, Vec3_scale(up, sStringLength)), endOffset);
    EGG::Vector3f endVelocity = VEC3_sub(VEC3_sub(end, mStringEnd), endOffset);
    EGG::Vector3f endAcceleration = VEC3_sub(endVelocity, mStringVelocity);
    if (isFree) {
      copyVector(Vec3_add(gravity, endForce), endAcceleration);
      copyVector(Vec3_add(Vec3_scale(mStringVelocity, sStringSpeedRate), endAcceleration), endVelocity);
      copyVector(Vec3_add(Vec3_add(mStringEnd, endVelocity), endOffset), end);
    }
    // On the way to another player it is only somewhat faster than that one.
    if (!isFree && isLimited && !endVelocity.isSmall()) {
      f32 length = getLength(endVelocity);
      f32 limit = lerp(0.0f, length, sStringCatchUpRate);
      limit = clamp(limit, sMinStringSpeed * step, sMaxStringSpeed * step);
      const EGG::Vector3f& kartSpeed = *playerPointers_getSpeed(kart);
      limit += maximum(0.0f, Vec3_div(endVelocity, length).dot(kartSpeed));
      if (limit < length) {
        endVelocity *= limit / length;
        copyVector(Vec3_add(mStringEnd, endVelocity), end);
      }
    }

    EGG::Vector3f acceleration =
        Vec3_add(Vec3_add(Vec3_add(Vec3_add(Vec3_add(gravity, buoyancy), growth), drag), centerForce),
                 Vec3_scale(impulse, sImpulseRate));
    EGG::Vector3f velocity = Vec3_add(Vec3_scale(mVelocity, sSpeedRate), acceleration);
    EGG::Vector3f center = Vec3_add(Vec3_add(mCenter, velocity), centerOffset);

    copyVector(nextRoot, mRoot);
    copyVector(forward, mForward);
    copyVector(up, mUp);
    copyVector(endVelocity, mStringVelocity);
    copyVector(end, mStringEnd);
    copyVector(Vec3_scale(impulse, 1.0f - sImpulseRate), mImpulse);
    copyVector(velocity, mVelocity);
    copyVector(center, mCenter);

    EGG::Vector3f axis = VEC3_sub(mCenter, mStringEnd);
    if (!axis.isSmall()) {
      mMatrix.copyFrom(withAxis(getTransform(), 1, axis));
    }
  }
}

void ObjBattleBalloon::enterInvalid() {
  mSize = sHiddenSize;
  setVisible(false);
  mStates.setReady();
}

void ObjBattleBalloon::calcInvalid() {
  mEffects.calcAll();
  mStates.setReady();
}

void ObjBattleBalloon::enterAppear() {
  const HoldArgument* argument = (const HoldArgument*)mStates.getArgument();
  mSize = argument->isAnimated ? sHiddenSize : sSize;
  snapTo(argument->playerId, argument->index);
  setVisible(true);
  if (argument->isAnimated &&
      Kart::KartObjectManager::spInstance->getObject(argument->playerId)->kartSnd()->mIsLocal) {
    startSound(0x1f5, 0.0f);
  }
  mFrames = 0;
  if (!argument->isAnimated) {
    mStates.setReady();
    if (mStates.isIdle()) {
      hold(argument->playerId, argument->index);
    }
  }
}

void ObjBattleBalloon::startSound(u32 soundId, f32 volume) {
  if (!mIsGameOver) {
    startSoundLimited(soundId, volume);
  }
}

void ObjBattleBalloon::calcAppear() {
  const HoldArgument* argument = (const HoldArgument*)mStates.getArgument();
  if (argument->isAnimated && mFrames < sAppearFrames) {
    mSize = lerp(sHiddenSize, sSize, (f32)mFrames / (f32)sAppearFrames);
  }
  calcPhysics(argument->playerId, argument->index, false);
  setVisible(true);
  mFrames++;
  if (sAppearFrames <= mFrames) {
    mStates.setReady();
    if (mStates.isIdle()) {
      hold(argument->playerId, argument->index);
    }
  }
}

void ObjBattleBalloon::enterChange() {
  mSize = sSize;
  setVisible(true);
  mStates.setReady();
}

void ObjBattleBalloon::calcChange() {
  const HoldArgument* argument = (const HoldArgument*)mStates.getArgument();
  calcPhysics(argument->playerId, argument->index, true);
  setVisible(true);
  mStates.setReady();
  if (EGG::Math<f32>::sqrt(mStringVelocity.squaredLength()) <= sMinStringSpeed / (f32)sStepCount) {
    if (mStates.isIdle()) {
      hold(argument->playerId, argument->index);
    }
  }
}

void ObjBattleBalloon::enterHold() {
  mSize = sSize;
  setVisible(true);
  mStates.setReady();
}

void ObjBattleBalloon::calcHold() {
  const HoldArgument* argument = (const HoldArgument*)mStates.getArgument();
  calcPhysics(argument->playerId, argument->index, false);
  setVisible(true);
  mStates.setReady();
}

inline void ObjBattleBalloon::pop() {
  mEffects.start(EFFECT_POP);
  mEffects.setPosition(EFFECT_POP, getPositionVector());
  mEffects.setScale(EFFECT_POP, getScale());
  mEffects.calc(EFFECT_POP);
  startSound(0x1f7, 0.0f);
}

void ObjBattleBalloon::enterDisappear() {
  const DisappearArgument* argument = (const DisappearArgument*)mStates.getArgument();
  mSize = sSize;
  setVisible(true);
  if (argument->isReleased) {
    startSound(0x1f6, 0.0f);
  }
  mFrames = 0;
  if (!argument->isReleased) {
    mStates.setReady();
    if (argument->isPopped) {
      pop();
    }
    if (mStates.isIdle()) {
      hide();
    }
  }
}

void ObjBattleBalloon::calcDisappear() {
  const DisappearArgument* argument = (const DisappearArgument*)mStates.getArgument();
  // No player holds it any more.
  calcPhysics(Kart::KartObjectManager::spInstance->getCount(), 0, false);
  setVisible(true);
  mFrames++;
  if (sDisappearFrames <= mFrames) {
    mStates.setReady();
    if (argument->isReleased && argument->isPopped) {
      pop();
    }
    if (mStates.isIdle()) {
      hide();
    }
  }
}

void ObjBattleBalloon::vf18() { mStates.calc(); }

void ObjBattleBalloon::loadModels() {
  char path[0x20];
  snprintf(path, sizeof(path), "%s.brres", getBrresName());
  if (ModelDirector::resFileExists(0, path) || ModelDirector::resFileExists(0, path)) {
    nw4r::g3d::ResFile file(nullptr);
    ModelDirector::bindResFile(file, 0, path);
    mModel = new ModelDirector(getDrawPriority(), 0);
    mModel->load(getSubFileName(), file, nullptr);
  }
}

void ObjBattleBalloon::doNothing() {}
