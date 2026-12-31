// The Shy Guy ship on GBA Shy Guy Beach. It follows its route, rocks on the waves, turns its side to the
// beach and leans back with every shot.
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectHeyhoShip.cc
// Class layout from Pulsar (MIT): GameSource/MarioKartWii/Objects/Collidable/HeyHoGBA.hpp

#include "geo/obj/HeyhoShip.hpp"
#include "geo/obj/ObjectUtil.hpp"

#include <float.h>

/// Turns a vector around the vertical axis, angle in radians.
extern "C" void rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(const EGG::Vector3f& v, EGG::Vector3f& result, f32 angle);

static nw4r::math::VEC3 lerp(f32 rate, const EGG::Vector3f& from, const EGG::Vector3f& to) NEVER_INLINE;
static inline bool isTooShort(const EGG::Vector3f& v) { return v.squaredLength() <= FLT_EPSILON; }

static inline void normaliseOrDefault(EGG::Vector3f& v) {
  if (isTooShort(v)) {
    v.set(0.0f, 0.0f, 1.0f);
  } else {
    v.normalise2();
  }
}

static inline f32 toRadians(f32 degrees) { f32 r = degrees; r *= 0.017453292f; return r; }
ObjHeyhoShipGBA::ObjHeyhoShipGBA(const System::MapdataGeoObj& gobj)
    : MapObjShooter(gobj, "\x8a\x43\x91\xaf\x91\x44"), mBobHeight(gobj.getSetting(1)) {
  0.0f; // left over from a header function
}

void ObjHeyhoShipGBA::onStart() {
  mRail->init(0, 0.0f);
  mRail->enablePerPointVelocities();
  setPosition(mRail->mCurPos);

  EGG::Vector3f direction = mRail->mCurTangentDir;
  direction.y = 0.0f;
  direction.normalise2();
  EGG::Vector3f forward;
  rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(direction, forward, 1.5707964f);
  if (__fabsf(forward.y) > 0.1f) {
    forward.y = 0.01f;
  }
  mForward = forward;
  normaliseOrDefault(mForward);
  mUp = RKSystem_ey;
  mFramesSinceShot = 1000;
  mRoll = 0.0f;
  mRollAtShot = 0.0f;
  setUpAndForward(mUp, mForward);
  updateModelMatrix();
  mStartForward = mForward;
  mBobPeriod = 100.0f;
  linkSound(0);
}

void ObjHeyhoShipGBA::update() {
  if (mRail->calc() == Field::RailInterpolator::STATUS_SEGMENT_END) {
    mFramesSinceShot = 0;
    mRollAtShot = mRoll;
  } else {
    mFramesSinceShot++;
  }
  calcRotation();
  calcPosition();
}

s32 ObjHeyhoShipGBA::getShotPoint() {
  s32 pointIdx = -1;
  if (mFramesSinceShot == 0) {
    pointIdx = mRail->mCurrPointIdx;
  }
  return pointIdx;
}

const EGG::Vector3f& ObjHeyhoShipGBA::goToPoint(u16 pointIdx) {
  mRail->init(pointIdx, 0.0f);
  return mRail->mCurTangentDir;
}

void ObjHeyhoShipGBA::calcPosition() {
  setPosition(mRail->mCurPos);
  f32 bob = mBobHeight * sinDeg(360.0f * mFrame / mBobPeriod);
  f32 y = bob + getPositionY();
  setPositionY(y);
  mFrame++;
}

void ObjHeyhoShipGBA::calcRotation() {
  bool isShotNext = mAngles[mRail->mNextPointIdx] != 0.0f;
  EGG::Vector3f direction = mRail->mCurTangentDir;
  direction.y = 0.0f;
  direction.normalise2();
  if (mRail->mSegmentT >= 0.7f && isShotNext) {
    // Point the guns at the next target
    EGG::Vector3f forward;
    EGG::Vector3f toTarget = VEC3_sub(mTargets[mRail->mNextPointIdx], mPosition);
    toTarget.y = 0.0f;
    toTarget.normalise2();
    rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(toTarget, forward, -0.7853982f);
    assign(mForward, lerp(0.01f, mForward, forward));
    normaliseOrDefault(mForward);
    rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(mForward, direction, -1.5707964f);
  } else {
    EGG::Vector3f forward;
    rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(direction, forward, 1.5707964f);
    if (__fabsf(forward.y) > 0.1f) {
      forward.y = 0.01f;
    }
    assign(mForward, lerp(0.01f, mForward, forward));
    normaliseOrDefault(mForward);
  }
  calcRoll();
  f32 angle = toRadians(mRoll);
  mUp = RKSystem_ey;
  rotateAroundAxis__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(direction, mUp, angle);
  setUpAndForward(mUp, mForward);
}

static nw4r::math::VEC3 lerp(f32 rate, const EGG::Vector3f& from, const EGG::Vector3f& to) {
  return Vec3_add(from, Vec3_scale(VEC3_sub(to, from), rate));
}

void ObjHeyhoShipGBA::calcRoll() {
  f32 peakFrame = 30.0f;
  f32 height = 20.0f;
  f32 top = mRollAtShot + height;
  f32 accel = height / peakFrame / peakFrame;
  if (top <= 0.0f) {
    top = 0.0f;
  }
  if (accel <= 0.0f) {
    accel = 0.1f;
  }
  f32 duration = peakFrame + checkedSqrt(top / accel);
  bool isShot = mAngles[mRail->mCurrPointIdx] != 0.0f;
  const f32& nextAngle = mAngles[mRail->mNextPointIdx];
  if (mRail->mSegmentT >= 0.8f) {
    mRoll += 0.05f * (nextAngle - mRoll);
  } else if (mFramesSinceShot < duration && isShot) {
    mRoll = top + -accel * (mFramesSinceShot - peakFrame) * (mFramesSinceShot - peakFrame);
    startNewSoundLimited(0x331, 0.0f);
    startNewSoundLimited(0x332, 0.0f);
  } else if (mFramesSinceShot >= duration && mFramesSinceShot < 1.4f * duration && isShot) {
    mRoll -= 0.5f;
  } else {
    mRoll += 0.01f * -mRoll;
  }
}

ObjHeyhoShipGBA::~ObjHeyhoShipGBA() {}
