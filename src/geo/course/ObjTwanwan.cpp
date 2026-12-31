#define EGG_VECTOR3F_DESTRUCTOR
#include "field/KCollision.hpp"

#include <nw4r/math/mathTriangular.hpp>

#include "driver/DriverManager.hpp"
#include "field/CollisionInfo.hpp"
#include "field/CourseModel.hpp"
#include "field/MatrixUtil.hpp"
#include "field/VectorDivide.hpp"
#include "field/VectorUtil.hpp"
#include "geo/ObjectCollidable.hpp"
#include "model/Light.hpp"

using namespace Field;

extern "C" {
Light* ScnMgr_acquireLight();
extern const EGG::Vector3f lbl_802A4100; // zero
/// Every driver near `center`, except the given one, looks at `target` for some frames.
void fn_1_27D8B8(DriverManager* self, const EGG::Vector3f* target, const EGG::Vector3f& center, u32 frames,
                 s32 priority, s32 unused, s32 exceptPlayerIdx, f32 radius);
}
extern EGG::Vector3f VEC_INFINITY;
extern EGG::Vector3f RKSystem_ey;

// The compiler writes these values straight into the code, but the game stores them as well.
namespace Twanwan {
extern const f32 sRadius = 296.0f;
extern const f32 sFloorRadius = 200.0f; // after the start animation
extern const f32 sMaxSpeed = 70.0f;
extern const f32 sLoudSpeedChange = 30.0f;
} // namespace Twanwan
using namespace Twanwan;

s16 sTwanwanUnused[2] = {0x7fff, 0};

/// The giant Chain Chomp. It rolls along its route after a point that runs ahead of it.
class ObjTwanwan : public ObjectCollidable {
public:
  explicit ObjTwanwan(const System::MapdataGeoObj& gobj);
  virtual ~ObjTwanwan();

  virtual void onStart();
  virtual void update();
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void updateShadowScale() {
    if (mShadowModel) {
      EGG::Vector3f scale(sShadowWidth * mScale.x, sShadowHeight * mScale.y, sShadowWidth * mScale.z);
      mShadowModel->setScale(scale);
    }
  }
  virtual ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                                       EGG::Vector3f& itemSpeed);
  virtual KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                   ObjectReaction objectReaction, EGG::Vector3f& push);
  virtual void loadModels();

private:
  void startRoute();
  void updateTarget();
  void updateBall();
  f32 getRadius() const { return mRadius; }
  const EGG::Vector3f* getLookTarget() const { return &mPosition; }
  void setState(s32 state);

  void hit(ObjectReaction objectReaction);

  static const f32 sShadowWidth;
  static const f32 sShadowHeight;
  static u32 sCount;

  u32 mIndex;                  // 0xb0
  f32 mRadius;                 // 0xb4
  f32 mRouteSpeed;             // 0xb8
  s32 mStartsAtObject;         // 0xbc, not at the start of the route
  f32 mSwayWidth;              // 0xc0
  u32 mSwayFrames;             // 0xc4
  f32 mSwayRate;               // 0xc8
  u32 mFrame;                  // 0xcc
  u32 mBallStartFrame;         // 0xd0
  u32 mRouteStartFrame;        // 0xd4
  EGG::Vector3f mBallPosition; // 0xd8
  EGG::Vector3f mVelocity;     // 0xe4
  EGG::Vector3f mUp;           // 0xf0
  EGG::Vector3f mRollAxis;     // 0xfc
  f32 mRollAngle;              // 0x108
  EGG::Vector3f mSpinAxis;     // 0x10c
  f32 mSpinAngle;              // 0x118
  ColInfo mColInfo;            // 0x11c
  EGG::Vector3f mTarget;       // 0x178
  bool mTouchesCourse;         // 0x184
  f32 mBounceSpeed;            // 0x188
  f32 mBounceHeight;           // 0x18c
  u32 mFramesSinceHit;         // 0x190
  bool mIsRoundBelow;          // 0x194
  s32 mState;                  // 0x198
  bool mIsStateStarted;        // 0x19c
  u32 mStateFrame;             // 0x1a0
  bool mIsRunning;             // 0x1a4
};
static_assert(sizeof(ObjTwanwan) == 0x1a8);

const f32 ObjTwanwan::sShadowWidth = 18.0f;
const f32 ObjTwanwan::sShadowHeight = 45.0f;

namespace Twanwan {
extern const f32 sVelocityRate = 0.08f;
extern const f32 sPositionRate = 0.7f;
extern const f32 sRoadVelocityRate = 0.01f;
extern const f32 sUpRate = 0.05f;
extern const f32 sRestitution = 0.6f;
extern const f32 sUnused1 = 1.0f;
extern const f32 sRollAxisRate = 0.35f;
extern const f32 sRollAngleRate = 0.9f;
extern const f32 sRollAnglePerUnit = 0.0007f;
extern const f32 sSpinAxisRate = 0.04f;
extern const f32 sSpinAngleRate = 0.04f;
extern const f32 sSpinAnglePerUnit = -0.0012f;
extern const f32 sSteeringRate = 0.04f;
extern const f32 sSpeedRate = 0.1f;
extern const f32 sSpeedPerUnit = 0.3f;
extern const f32 sTargetRate = 0.05f;
extern const f32 sBounceGravity = 5.0f;
extern const f32 sBounceRestitution = 0.3f;
extern const f32 sHitBounceSpeed = 170.0f;
extern const f32 sBounceSpeedRate = 0.99f;
extern const f32 sBounceHeightRate = 0.99f;
extern const u32 sMinHitInterval = 65;
extern const f32 sUnused2 = 200.0f;
extern const f32 sUnused3 = 0.0f;
extern const f32 sUnused4 = 0.0f;
extern const u32 sDropFrames = 300;
extern const f32 sLookAhead[2] = {10.0f, 75.0f};
extern const f32 sLookRadius[2] = {2200.0f, 3500.0f};
extern const u32 sLookFrames[2] = {90, 180};
extern const s32 sLookPriority[2] = {30, 60};
} // namespace Twanwan

u32 ObjTwanwan::sCount;
static EGG::Vector3f sGravity(0.0f, -103.0f, 0.0f);
inline EGG::Vector3f::~Vector3f() {}

static inline f32 getLength(const EGG::Vector3f& v) { return EGG::Mathf::sqrt(v.squaredLength()); }
static inline f32 getAngle(const EGG::Vector3f& from, const EGG::Vector3f& to) {
  f32 dot = from.dot(to);
  return EGG::Mathf::atan2(getLength(VEC3_fromCross(from, to)), dot);
}
static inline bool isShort(const EGG::Vector3f& v) { return v.squaredLength() <= FLT_EPSILON; }
static inline bool touchesMovingRoad(const ColInfo& colInfo) { return colInfo._50 > -FLT_MIN; }
static inline f32 approach(f32 from, f32 to, f32 t) { return from + t * (to - from); }

ObjTwanwan::ObjTwanwan(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "\x93\x53\x8b\x85\x83\x8f\x83\x93\x83\x8f\x83\x93"), // "iron ball Wanwan"
      mIndex(sCount) {
  mRadius = sRadius * getScaleX();
  loadSound();
  mIsRoundBelow = true;
  sCount++;
}

ObjTwanwan::~ObjTwanwan() { sCount--; }

void ObjTwanwan::onStart() {
  mRouteSpeed = mGobj->getSetting(0);
  mStartsAtObject = mGobj->getSetting(1);
  mSwayWidth = mGobj->getSetting(2);
  mSwayFrames = mGobj->getSetting(3);
  mBallStartFrame = mGobj->getSetting(4);
  mRouteStartFrame = mGobj->getSetting(5);
  mSwayRate = mSwayFrames == 0 ? 0.0f : 1.0f / mSwayFrames;

  mRail->init(0, 0.0f);
  mUp = getColumn(getTransform(), 1);
  mRollAxis = getColumn(getTransform(), 0);
  mSpinAxis = lbl_802A4100;
  mVelocity = lbl_802A4100;
  mFramesSinceHit = sMinHitInterval;
  mBounceSpeed = 0.0f;
  mBounceHeight = 0.0f;

  if (mIsRoundBelow) {
    mTarget = Vec3_add(mRail->getCurPos(), Vec3_scale(RKSystem_ey, mRadius));
    mBallPosition = mStartsAtObject == 0
                        ? mTarget
                        : Vec3_add(getColumn(getTransform(), 3), Vec3_scale(RKSystem_ey, mRadius));
    setPosition(mBallPosition.x, mBallPosition.y + mBounceHeight, mBallPosition.z);
  } else {
    mTarget = Vec3_add(mRail->getCurPos(), Vec3_scale(RKSystem_ey, sFloorRadius));
    mBallPosition =
        mStartsAtObject == 0 ? mTarget : Vec3_add(getColumn(getTransform(), 3), Vec3_scale(mUp, sFloorRadius));
    setPosition(Vec3_add(Vec3_add(mBallPosition, Vec3_scale(mUp, mRadius - sFloorRadius)),
                         Vec3_scale(RKSystem_ey, mBounceHeight)));
  }

  setVisible(true);
  linkSound(0);
  mTouchesCourse = false;
  mFrame = System::RaceManager::spInstance->timer;
  setState(0);
}

void ObjTwanwan::startRoute() {
  mRail->setSpeed(mRouteSpeed);
  if (mIsRoundBelow) {
    mTarget = Vec3_add(mRail->getCurPos(), Vec3_scale(RKSystem_ey, mRadius));
  } else {
    mTarget = Vec3_add(mRail->getCurPos(), Vec3_scale(RKSystem_ey, sFloorRadius));
  }
}

/// Moves the point that the ball follows. It sways from side to side on its way along the route.
void ObjTwanwan::updateTarget() {
  mRail->calc();
  f32 frame = mFrame < mBallStartFrame ? 0.0f : (f32)((mFrame - mBallStartFrame) % mSwayFrames);
  f32 phase = mSwayFrames == 0 ? 0.0f : frame * mSwayRate;
  f32 angle = 6.2831855f * phase;
  f32 offset = mSwayWidth * nw4r::math::SinFIdx(40.743664f * angle);
  EGG::Vector3f side = VEC3_fromCross(RKSystem_ey, mRail->getCurTangentDir());
  side.normalise2();
  EGG::Vector3f target = Vec3_add(mRail->getCurPos(), Vec3_scale(side, offset));
  target = interpolate(EGG::Vector3f(mTarget), EGG::Vector3f(target), sTargetRate);
  mTarget = target;
}

void ObjTwanwan::updateBall() {
  f32 y = mVelocity.y + sGravity.y;
  EGG::Vector3f velocity(mVelocity.x, y, mVelocity.z);
  velocity = interpolate(EGG::Vector3f(mVelocity), EGG::Vector3f(velocity), sVelocityRate);
  EGG::Vector3f position = Vec3_add(mBallPosition, velocity);
  position = interpolate(EGG::Vector3f(mBallPosition), EGG::Vector3f(position), sPositionRate);

  f32 rollAngle;
  f32 spinAngle;
  f32 bounceSpeed = approach(mBounceSpeed, mBounceSpeed - sBounceGravity, sBounceSpeedRate);
  f32 bounceHeight = approach(mBounceHeight, mBounceHeight + bounceSpeed, sBounceHeightRate);
  if (bounceHeight < 0.0f) {
    bounceHeight = 0.0f;
    if (bounceSpeed < 0.0f) {
      bounceSpeed = sBounceRestitution * -bounceSpeed;
    }
  }
  f32 bounceChange = bounceSpeed - mBounceSpeed;

  EGG::Vector3f up = mUp;
  EGG::Vector3f rollAxis = mRollAxis;
  rollAngle = mRollAngle;
  EGG::Vector3f spinAxis = mSpinAxis;
  spinAngle = mSpinAngle;

  mTouchesCourse = false;
  ColInfo colInfo;
  u32 typeMaskOut = 0;
  if (mIsRoundBelow) {
    CourseModel::spInstance->narrowScopeLocal(position, 0.1f + mRadius, 0x64ebdfff, 1);
    mTouchesCourse = CourseModel::spInstance->checkSphereCachedFullPush(position, VEC_INFINITY, 0x64ebdfff, &colInfo,
                                                                        &typeMaskOut, getRadius(), 0);
  } else {
    mTouchesCourse = CourseModel::spInstance->checkSphereFullPush(position, VEC_INFINITY, 0x64ebdfff, &colInfo,
                                                                  &typeMaskOut, sFloorRadius, 0);
  }

  if (mTouchesCourse) {
    position += colInfo.tangentOff;
    if (!isShort(colInfo.tangentOff)) {
      EGG::Vector3f normal = colInfo.tangentOff;
      normal.normalise2();
      velocity = reflect(EGG::Vector3f(velocity), EGG::Vector3f(normal), sRestitution);
      up = interpolate(EGG::Vector3f(mUp), EGG::Vector3f(normal), sUpRate);
      up.normalise2();
    }

    EGG::Vector3f movement = VEC3_sub(position, mBallPosition);
    if (!movement.isSmall()) {
      rollAxis = VEC3_fromCross(mUp, movement);
      if (rollAxis.isSmall()) {
        rollAxis = mRollAxis;
      } else {
        rollAxis.normalise2();
      }
      rollAxis = interpolate(EGG::Vector3f(mRollAxis), EGG::Vector3f(rollAxis), sRollAxisRate);
      rollAxis.normalise2();
    }

    if (isNonNegative(colInfo.floorDist)) {
      const EGG::Vector3f& ground = up;
      EGG::Vector3f toTarget = rejectFrom(VEC3_sub(mTarget, position), EGG::Vector3f(up));
      if (!toTarget.isSmall()) {
        EGG::Vector3f direction = toTarget;
        direction.normalise2();
        EGG::Vector3f flatVelocity = rejectFrom(velocity, EGG::Vector3f(up));
        EGG::Vector3f flatDirection = flatVelocity.isSmall() ? direction : flatVelocity;
        flatDirection.normalise2();

        // Turns the velocity a little towards the target
        f32 angle = getAngle(direction, flatDirection);
        angle = angle > 0.0f ? angle : -angle;
        angle = sSteeringRate * -angle;
        EGG::Vector3f axis = VEC3_fromCross(direction, flatDirection);
        if (axis.isSmall()) {
          axis = up;
        } else {
          axis.normalise2();
        }
        EGG::Matrix34f mtx;
        setColumn(mtx, 3, lbl_802A4100);
        mtx.setAxisRotation(axis, angle);

        f32 maxSpeed = sSpeedPerUnit * getLength(toTarget);
        maxSpeed = maxSpeed > sMaxSpeed ? sMaxSpeed : maxSpeed;
        f32 speed = getLength(flatVelocity);
        speed = approach(speed, maxSpeed, sSpeedRate);
        velocity += VEC3_sub(Vec3_scale(mtx.multVector(flatDirection), speed), flatVelocity);
      }

      EGG::Vector3f flatMovement = rejectFrom(movement, EGG::Vector3f(up));
      rollAngle = approach(mRollAngle, sRollAnglePerUnit * getLength(flatMovement), sRollAngleRate);

      if (touchesMovingRoad(colInfo)) {
        const EGG::Vector3f& roadVelocity = colInfo._3c;
        // A moving road carries the ball along
        velocity += Vec3_scale(roadVelocity, sRoadVelocityRate);
        if (!roadVelocity.isSmall()) {
          EGG::Vector3f roadDirection = roadVelocity;
          roadDirection.normalise2();
          spinAxis = VEC3_fromCross(ground, roadDirection);
          spinAxis = interpolate(EGG::Vector3f(mSpinAxis), EGG::Vector3f(spinAxis), sSpinAxisRate);
        }
        spinAngle = approach(mSpinAngle, sSpinAnglePerUnit * getLength(roadVelocity), sSpinAngleRate);
      }

      bool isLoud = sLoudSpeedChange <= getLength(VEC3_sub(velocity, mVelocity));
      if (!isLoud) {
        isLoud = sLoudSpeedChange <= fabsf(bounceChange);
      }
      if (isLoud) {
        startSoundLimited(0x239, 0.0f);
      } else if (bounceHeight < 5.0f) {
        holdSoundLimited(0x238, 0.0f);
      }
    }

    if (mModel) {
      if (typeMaskOut != 0) {
        findClosestCollisionEntry(&typeMaskOut, 0xffffffff);
      }
      mModel->mLight->mShade = closestCollisionEntry->attribute >> 8 & 7;
    }
  }

  mUp = up;
  mRollAxis = rollAxis;
  mRollAngle = rollAngle;
  mSpinAxis = spinAxis;
  mSpinAngle = spinAngle;
  mVelocity = velocity;
  mBallPosition = position;
  mBounceSpeed = bounceSpeed;
  mBounceHeight = bounceHeight;
  if (mFramesSinceHit < sMinHitInterval) {
    mFramesSinceHit++;
  }
  if (mIsRoundBelow) {
    setPosition(mBallPosition.x, mBallPosition.y + mBounceHeight, mBallPosition.z);
  } else {
    setPosition(Vec3_add(Vec3_add(mBallPosition, Vec3_scale(mUp, mRadius - sFloorRadius)),
                         Vec3_scale(RKSystem_ey, mBounceHeight)));
  }

  EGG::Matrix34f mtx;
  EGG::Matrix34f rotation;
  setColumn(rotation, 3, lbl_802A4100);
  rotation.setAxisRotation(mRollAxis, mRollAngle);
  rotation.multiplyTo(getTransform(), mtx);
  rotation.setAxisRotation(mSpinAxis, mSpinAngle);
  rotation.multiplyTo(mtx, mtx);
  setTransform(mtx);
}

static inline void lookAt(const EGG::Vector3f* target, const EGG::Vector3f& center, u32 frames, s32 priority, f32 radius) {
  fn_1_27D8B8(DriverManager::spInstance, target, center, frames, priority, 15, 12, radius);
}

void ObjTwanwan::update() {
  for (; mFrame <= System::RaceManager::spInstance->timer; mFrame++) {
    if (mState == 0) {
      if (!mIsStateStarted) {
        mRail->setSpeed(0.0f);
        mIsStateStarted = true;
        mStateFrame = 0;
        mIsRunning = true;
      }
      if (mStateFrame == mBallStartFrame + sDropFrames &&
          System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == System::CHAIN_CHOMP_ROULETTE) {
        mIsRoundBelow = false;
        mTarget = Vec3_add(mRail->getCurPos(), Vec3_scale(RKSystem_ey, sFloorRadius));
        mBallPosition = VEC3_sub(mPosition, Vec3_add(Vec3_scale(mUp, mRadius - sFloorRadius),
                                                     Vec3_scale(RKSystem_ey, mBounceHeight)));
      }
      if (mRouteStartFrame <= mStateFrame) {
        if (mRouteStartFrame == mStateFrame) {
          startRoute();
        }
        updateTarget();
      }
      if (mBallStartFrame <= mStateFrame) {
        if (mBallStartFrame == mStateFrame) {
          startSoundLimited(0x23a, 0.0f);
        }
        updateBall();
        for (u32 i = 0; i < 2; i++) {
          lookAt(getLookTarget(), Vec3_add(mPosition, Vec3_scale(mVelocity, sLookAhead[i])),
                 sLookFrames[i], sLookPriority[i], sLookRadius[i]);
        }
        holdSoundLimited(0x237, 0.0f);
      }
      mStateFrame++;
    }
  }
}

void ObjTwanwan::setState(s32 state) {
  mState = state;
  mIsStateStarted = false;
  mStateFrame = 0;
  mIsRunning = false;
}

void ObjTwanwan::loadModels() { Object::loadModels(ScnMgr_acquireLight()); }

/// Bounces when something strong hits it.
inline void ObjTwanwan::hit(ObjectReaction objectReaction) {
  if (objectReaction == OBJECT_REACTION_3 || objectReaction == OBJECT_REACTION_5) {
    if (mTouchesCourse && mFramesSinceHit >= sMinHitInterval) {
      mFramesSinceHit = 0;
      mBounceSpeed = sHitBounceSpeed;
    }
  }
}

KartReaction ObjTwanwan::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                     ObjectReaction objectReaction, EGG::Vector3f& push) {
  hit(objectReaction);
  bool isAboveGround =
      !mTouchesCourse || sFloorRadius - mRadius < mUp.dot(VEC3_sub(kart->getPos(), mPosition));
  if (isAboveGround) {
    s32 column = MapObjManager::getHitTableColumn(kart);
    kartReaction = static_cast<KartReaction>(MapObjManager::spInstance->mHitTableKart->getReaction(0xef, column));
  }
  return kartReaction;
}

ItemReaction ObjTwanwan::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                                         EGG::Vector3f& itemSpeed) {
  hit(objectReaction);
  return itemReaction;
}
