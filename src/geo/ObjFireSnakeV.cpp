// The fire snakes of Grumble Volcano, thrown out of a pipe at fixed times.
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectFireSnakeV.cc
// Class layout from Pulsar (MIT): GameSource/MarioKartWii/Objects/Collidable/FireSnake.hpp

#include "geo/obj/SphereTest.hpp"

#include "geo/obj/ObjFireSnake.hpp"

class ObjFireSnakeV : public ObjFireSnake {
public:
  explicit ObjFireSnakeV(const System::MapdataGeoObj& gobj);
  ~ObjFireSnakeV() override;

  void onStart() override;
  void update() override;

  void enterHidden() override;
  void calcHidden() override;
  void enterFall() override;
  void calcFall() override;
  void enterHighBounce() override;
  void calcHighBounce() override;

  void calc();

  u16 mDelay;           // 0x54a, frames before the first one
  u16 mCycle;           // 0x54c, frames between two
  f32 mPipeDistance;    // 0x550, from the pipe to the first landing
  f32 mPipeSpeedXZ;     // 0x554
  s32 mFrame;           // 0x558, used outside of races
};
static_assert(sizeof(ObjFireSnakeV) == 0x55c);

static inline void copy(EGG::Vector3f& to, const EGG::Vector3f& from) {
  to.x = from.x;
  to.y = from.y;
  to.z = from.z;
}

static inline void add(EGG::Vector3f& to, const EGG::Vector3f& offset) {
  to.x += offset.x;
  to.y += offset.y;
  to.z += offset.z;
}

ObjFireSnakeV::ObjFireSnakeV(const System::MapdataGeoObj& gobj)
    : ObjFireSnake(gobj, "\x93\x79\x8a\xc7\x83\x74\x83\x40\x83\x43\x83\x84\x83\x58\x83\x6c\x81\x5b\x83\x4e"),
      mDelay(gobj.getSetting(0)), mCycle(gobj.getSetting(1)), mPipeDistance(gobj.getSetting(2)) {
  1.0f; // left over from a header function
  copy(mStart, mPosition);
  const EGG::Vector3f& forward = getColumn__5FieldFRCQ23EGG9Matrix34fi(getTransform(), 2);
  copy(mStartForward, forward);
  const EGG::Vector3f& right = getColumn__5FieldFRCQ23EGG9Matrix34fi(getTransform(), 0);
  copy(mStartRight, right);
  const EGG::Vector3f& offset = Vec3_scale(mStartRight, mPipeDistance);
  copy(mTarget, Vec3_add(mStart, offset));
}

void ObjFireSnakeV::onStart() {
  mNextState = STATE_FALL;
  ObjFireSnake::enterHidden();
  copy(mPathPosition, mStart);
  copy(mBounceDirection, mStartRight);
  mFrame = 0;
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  linkSound(0);
}

void ObjFireSnakeV::update() {
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode == 5) {
    mFrame++;
    if (mFrame >= mDelay) {
      calc();
    }
  } else if (System::RaceManager::spInstance->timer >= mDelay) {
    calc();
  }
}

void ObjFireSnakeV::calc() {
  calcState();
  u32 frame = System::RaceManager::spInstance->timer - mDelay;
  if (frame % mCycle == 0) {
    mNextState = STATE_FALL;
  }
  u16 state = mCurrentState;
  if (state >= STATE_FALL && state <= STATE_BOUNCE) {
    mAge++;
    if (mAge >= 600 && state == STATE_REST) {
      mNextState = STATE_HIDDEN;
    }
  }
  bool isOffScreen = isHiddenOnAllScreens(this);
  bool isShown = mCurrentState >= STATE_FALL;
  bool isGone = mCurrentState == STATE_HIDDEN;
  if (mCurrentState >= STATE_FALL && !isOffScreen) {
    mEffect->create();
  }
  if (isGone || isOffScreen) {
    mEffect->fade();
  }
  if (mEffect->isAlive()) {
    mEffect->setPos(mPosition);
    mEffect->calc();
  }
  if (isShown) {
    mEye->setVisible(true);
    mEye->setTransformAndPosition(getTransform());
  } else {
    mEye->setVisible(false);
  }
  calcBalls();
}

void ObjFireSnakeV::enterHidden() { ObjFireSnake::enterHidden(); }

void ObjFireSnakeV::calcHidden() {}

void ObjFireSnakeV::enterFall() {
  ObjFireSnake::enterFall();
  if (getEntity()) {
    removeEntity();
  }
  mAge = 0;
  copy(mPathPosition, mStart);
  copy(mBounceDirection, mStartRight);
  const EGG::Vector3f& offset = Vec3_scale(mStartRight, mPipeDistance);
  copy(mTarget, Vec3_add(mStart, offset));
  mPipeSpeedXZ = mPipeDistance / (7.0f * sBounceSpeedY / sGravity);
}

void ObjFireSnakeV::calcFall() {
  if (mStateFrames > 5 && !getEntity()) {
    initEntity(0.0f);
  }
  f32 speedY = 2.0f * sBounceSpeedY - sGravity * mStateFrames;
  mPathPosition.x += mBounceDirection.x * mPipeSpeedXZ;
  mPathPosition.z += mBounceDirection.z * mPipeSpeedXZ;
  mPathPosition.y += speedY;
  Field::ColInfo colInfo;
  if (mStateFrames > 10) {
    f32 radius = sRadius;
    if (Field::CourseModel::spInstance->checkSphereFull(mPathPosition, VEC_INFINITY, 0x20e80fff, &colInfo,
                                                        lbl_1_rodata_16FAC, radius, 0)) {
      add(mPathPosition, colInfo.tangentOff);
      mNextState = STATE_HIGH_BOUNCE;
    }
  }
  setUpAndForward(RKSystem_ey, mBounceDirection);
  setPosition(mPathPosition);
}

void ObjFireSnakeV::enterHighBounce() { startSoundLimited(0x257, 0.0f); }

void ObjFireSnakeV::calcHighBounce() {
  f32 speedY = 1.5f * sBounceSpeedY - sGravity * mStateFrames;
  mPathPosition.x += mBounceDirection.x * mPipeSpeedXZ;
  mPathPosition.z += mBounceDirection.z * mPipeSpeedXZ;
  mPathPosition.y += speedY;
  Field::ColInfo colInfo;
  if (mStateFrames > 10) {
    f32 radius = sRadius;
    if (Field::CourseModel::spInstance->checkSphereFull(mPathPosition, VEC_INFINITY, 0x20e80fff, &colInfo,
                                                        lbl_1_rodata_16FAC, radius, 0)) {
      add(mPathPosition, colInfo.tangentOff);
      mNextState = STATE_REST;
    }
  }
  setUpAndForward(RKSystem_ey, mBounceDirection);
  setPosition(mPathPosition);
}

ObjFireSnakeV::~ObjFireSnakeV() {}
