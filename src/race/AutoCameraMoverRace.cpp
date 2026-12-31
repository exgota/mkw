// Class and state names from Pulsar (MIT, Copyright (c) 2023 MelgMKW),
// MarioKartWii/3D/Camera/RaceCamera.hpp

#define EGG_VECTOR3F_DESTRUCTOR

#include "camera/AutoCameraMover.hpp"

#include "audio/RaceAmbience.hpp"
#include "field/KCollision.hpp"
#include "field/CollisionEntries.hpp"
#include "field/CollisionInfo.hpp"
#include "field/CourseModel.hpp"
#include "field/RailManager.hpp"
#include "kart/KartMove.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartState.hpp"
#include "kart/RKGeom.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"

#include <kart/RKGeom.hpp>

extern "C" {
EGG::Vector3f VEC3_fromCross(const EGG::Vector3f& a, const EGG::Vector3f& b);

extern const EGG::Vector3f lbl_802A4100; // zero vector
extern const EGG::Vector3f RKSystem_ey;
extern void* lbl_1_bss_5118;

Util::StateSequencer<Enemy::AIControlBase>* KartAIBase_construct(void* self);
f32 KartObjectProxy_getCameraVerticalDistance(const Kart::KartObjectProxy* player);
void startWeakShake__10RaceCameraFf(RaceCamera* camera, f32 strength);
void resetShake__10RaceCameraFv(RaceCamera* camera);
void fn_1_9E400(EGG::Matrix34f& mtx, const EGG::Vector3f& forward, const EGG::Vector3f& up);
void AudioRaceAmbienceMgr_playIntroAmbience(RaceAmbience* self);
void fn_1_200F48(void* self);
const EGG::Vector3f& PlayerPointers_getPlayerPhysicsHolderPosition(const Kart::KartObjectProxy*);
}

extern "C" {
EGG::Vector3f lbl_1_bss_42EC(30.0f, 3.0f, 650.0f);
EGG::Vector3f lbl_1_bss_4304(3.0f, 1.0f, 0.0f);
}
inline EGG::Vector3f::~Vector3f() {}

static f32 sTargetHeight = 100.0f;
static s16 sGoalCameraDelay = 300;
static f32 sDemoEndTime = 30.0f;
static f32 sShakeMinSpeed = 20.0f;
static f32 sShakeMaxSpeed = 50.0f;
static s16 sShakeDuration = 1;

static inline void clamp(f32& x, f32 min, f32 max) {
  if (min > x) {
    x = min;
  } else if (max < x) {
    x = max;
  }
}

static inline bool clampMax(f32& x, f32 max) {
  if (max < x) {
    x = max;
    return true;
  }
  return false;
}

static inline void approach(f32& x, f32 target, f32 rate) { x += rate * (target - x); }

static inline void approach(EGG::Vector3f& v, const EGG::Vector3f& target, f32 rate) {
  EGG::Vector3f step;
  step.x = target.x - v.x;
  step.y = target.y - v.y;
  step.z = target.z - v.z;
  step *= rate;
  v += step;
}

static inline void rotate(EGG::Vector3f& v, const EGG::Matrix34f& mtx) {
  f32 z = mtx.mtx[2][0] * v.x + mtx.mtx[2][1] * v.y + mtx.mtx[2][2] * v.z;
  f32 y = mtx.mtx[1][0] * v.x + mtx.mtx[1][1] * v.y + mtx.mtx[1][2] * v.z;
  f32 x = mtx.mtx[0][0] * v.x + mtx.mtx[0][1] * v.y + mtx.mtx[0][2] * v.z;
  v.z = z;
  v.y = y;
  v.x = x;
}

static inline f32 length(const EGG::Vector3f& v) {
  return EGG::Mathf::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

AutoCameraMover::AutoCameraMover(RaceCamera* camera)
    : mCamera(camera), mCourseCamera(nullptr), mTime(0.0f), _14(0.0f), mIsFree(false),
      mCameraType(0xff), mPlayer(nullptr), mAreaIdx(-1), mTargetOffset(lbl_802A4100),
      mTargetDistance(0.0f), mMode(-1), mIsLastCamera(false), mIsFovMoving(true) {
  void* sequencer = ::operator new(0x38);
  if (sequencer != nullptr) {
    sequencer = KartAIBase_construct(sequencer);
  }
  mSequencer = static_cast<Sequencer*>(sequencer);
}

void AutoCameraMover::startCourseCamera() {
  initFov();
  _14 = 0.0f;
  mIsFovMoving = true;
  fn_1_200F48(lbl_1_bss_5118);
  initDirection(false);
}

System::MapdataCamera* AutoCameraMover::getGoalCamera() {
  return System::CourseMap::instance()->getGoalCamera();
}

System::MapdataCamera* AutoCameraMover::getOpeningCamera() {
  return System::CourseMap::instance()->getOpeningPanCamera();
}

void AutoCameraMover::calcFov() {
  System::MapdataCamera* courseCamera = getCamera();
  if (mIsFovMoving && courseCamera->data()->fovYSpeed != 0) {
    f32 start = courseCamera->data()->fovYStart;
    f32 end = courseCamera->data()->fovVYEnd;
    f32 direction = 1.0f;
    f32 min = start;
    f32 max = end;
    if (end < start) {
      min = end;
      direction = -1.0f;
      max = start;
    }
    mFov += 0.01f * (direction * courseCamera->data()->fovYSpeed);
    clamp(mFov, min, max);
    if (mCamera->mIsFocused) {
      mCamera->mScreen->setFovY(mFov);
    }
  } else if (mCamera->mIsFocused) {
    mCamera->mScreen->setFovY(courseCamera->data()->fovYStart);
  }
}

void AutoCameraMover::lookAtPlayer() {
  mCamera->mCamera->mTarget = mPlayer->getPos();
  EGG::LookAtCamera* lookAt = mCamera->mCamera;
  lookAt->mTarget.y += sTargetHeight - KartObjectProxy_getCameraVerticalDistance(mPlayer);
}

// The original compares the camera's type as an enum. The names are guesses. The constructor sets
// mCameraType to 0xff.
enum CameraType {
  CAMERA_TYPE_NONE = 0xff,
};

void AutoCameraMover::initDirection(bool force) {
  if (mPlayer == nullptr) {
    return;
  }
  if (!force && getCamera() != nullptr && !isFree()) {
    if (getCamera() == nullptr) {
      return;
    }
    CameraType type = (CameraType)getCamera()->getType();
    if (mCameraType == type) {
      return;
    }
  }
  {
    mDirection = mPlayer->kartMove()->smoothedForward();
    if (force) {
      f32 angle = -65.0f;
      if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0x22) {
        angle = -25.0f;
      }
      EGG::Matrix34f mtx;
      mtx.setAxisRotation(mPlayer->kartMove()->smoothedUp(), DEG2RAD(angle));
      rotate(mDirection, mtx);
    }
    mLastPosition = mCamera->mCamera->mPosition;
    mPitch = 0.0f;
  }
}

bool AutoCameraMover::isFree() { return false; }

void AutoCameraMover::followPlayer(const EGG::Vector3f& offset) {
  lookAtPlayer();
  System::MapdataCamera* courseCamera = getCamera();
  EGG::Vector3f positionAngles = courseCamera->getViewStart();
  EGG::Vector3f targetAngles = courseCamera->getViewEnd();
  calcFollow(positionAngles, targetAngles, offset);
}

void AutoCameraMover::calcFollow(const EGG::Vector3f& positionAngles,
                                 const EGG::Vector3f& targetAngles, const EGG::Vector3f& offset) {
  Kart::KartObjectProxy* player = mPlayer;
  EGG::LookAtCamera* lookAt = mCamera->mCamera;
  EGG::Vector3f up, direction;
  const Kart::KartMove* move = player->kartMove();
  direction.x = move->smoothedForward().x;
  direction.y = move->smoothedForward().y;
  direction.z = move->smoothedForward().z;
  approach(mDirection, direction, player->kartState()->on(0x4d) ? 1.0f : 0.1f);
  up = RKSystem_ey;
  VEC3_perpInPlane(up, up, mDirection, true);
  direction.x = mDirection.x;
  direction.y = mDirection.y;
  direction.z = mDirection.z;
  EGG::Vector3f forward;
  EGG::Vector3f position = lbl_802A4100;
  if (!offset.isSmall()) {
    EGG::Matrix34f mtx;
    fn_1_9E400(mtx, direction, up);
    position = mtx.multVector33(offset);
    mDistance = position.normalise();
    position *= mCurrentDistance;
  } else {
    EGG::Matrix34f pitch, yaw, mtx;
    forward.x = direction.x;
    forward.y = direction.y;
    EGG::Vector3f right = up.cross(direction);
    forward.z = direction.z;
    yaw.setAxisRotation(up, DEG2RAD(-positionAngles.x));
    f32 angle = -positionAngles.y - mPitch;
    clamp(angle, -89.0f, 89.0f);
    pitch.setAxisRotation(right, DEG2RAD(angle));
    yaw.multiplyTo(pitch, mtx);
    rotate(forward, mtx);
    f32 distance = mCurrentDistance;
    position.x = distance * forward.x;
    position.y = distance * forward.y;
    position.z = distance * forward.z;
  }
  lookAt->mPosition.x = lookAt->mTarget.x + position.x;
  lookAt->mPosition.y = lookAt->mTarget.y + position.y;
  lookAt->mPosition.z = lookAt->mTarget.z + position.z;

  EGG::Vector3f view;
  view.x = lookAt->mTarget.x - lookAt->mPosition.x;
  view.y = lookAt->mTarget.y - lookAt->mPosition.y;
  view.z = lookAt->mTarget.z - lookAt->mPosition.z;
  EGG::Vector3f viewForward = view;
  viewForward.normalise();
  EGG::Vector3f viewRight, viewUp;
  VEC3_perpInPlane(viewUp, RKSystem_ey, viewForward, true);
  viewRight = VEC3_fromCross(viewUp, viewForward);
  EGG::Matrix34f pitch, yaw, mtx;
  yaw.setAxisRotation(viewUp, DEG2RAD(-targetAngles.x));
  pitch.setAxisRotation(viewRight, DEG2RAD(-targetAngles.y));
  yaw.multiplyTo(pitch, mtx);
  rotate(view, mtx);
  lookAt->mTarget.x = lookAt->mPosition.x + view.x;
  lookAt->mTarget.y = lookAt->mPosition.y + view.y;
  lookAt->mTarget.z = lookAt->mPosition.z + view.z;
}

void AutoCameraMover::initRail() {
  System::MapdataCamera* courseCamera = getCamera();
  u8 idx = CameraManager::spInstance->isLiveView() ? mPlayer->getPlayerIdx()
                                                     : mCamera->mScreen->mIdx;
  mRail = Field::RailManager::sInstance->getRailInterpolator(
      courseCamera->getRailIdx(), idx);
  mRail->init(0, 0.0f);
  mRail->setSpeed(10.0f);
  mRail->mStopAtEnd = true;
}

static inline u16 getCurSetting(Field::RailInterpolator* r) {
  return r->mPoints[r->getCurPointIdx()].settings[0];
}

static inline u16 getNextSetting(Field::RailInterpolator* r) {
  return r->mPoints[r->getNextPointIdx()].settings[0];
}

void AutoCameraMover::calcRail() {
  f32 speed = getCurSetting(mRail);
  f32 nextSpeed = getNextSetting(mRail);
  mRail->setSpeed(speed + (nextSpeed - speed) * mRail->getSegmentT());
  mRail->calc();
}

void AutoCameraMover::initFov() {
  System::MapdataCamera* courseCamera = getCamera();
  if (courseCamera != nullptr) {
    mFov = courseCamera->data()->fovYStart;
  }
}

void AutoCameraMover::setFixedPosition() {
  System::MapdataCamera* courseCamera = getCamera();
  EGG::LookAtCamera* lookAt = mCamera->mCamera;
  f32 z = courseCamera->data()->position.z;
  f32 y = courseCamera->data()->position.y;
  f32 x = courseCamera->data()->position.x;
  lookAt->mPosition.x = x;
  lookAt->mPosition.y = y;
  lookAt->mPosition.z = z;
}

void AutoCameraMover::initTarget() {
  System::MapdataCamera* courseCamera = getCamera();
  EGG::Vector3f start = courseCamera->getViewStart();
  EGG::Vector3f end = courseCamera->getViewEnd();
  mTargetDistance = length(VEC3_sub(end, start));
  mTargetOffset.setZero();
}

void AutoCameraMover::calcTarget() {
  System::MapdataCamera* courseCamera = getCamera();
  if (courseCamera->data()->viewSpeed != 0) {
    EGG::Vector3f start = courseCamera->getViewStart();
    EGG::Vector3f target = start;
    if (mTargetDistance > 0.0f) {
      EGG::Vector3f end = courseCamera->getViewEnd();
      EGG::Vector3f diff;
      diff.x = end.x - start.x;
      diff.y = end.y - start.y;
      diff.z = end.z - start.z;
      EGG::Vector3f direction = diff;
      direction.normalise();
      f32 speed = 0.01f * courseCamera->data()->viewSpeed;
      mTargetOffset.x += speed * direction.x;
      mTargetOffset.y += speed * direction.y;
      mTargetOffset.z += speed * direction.z;
      f32 distance = length(mTargetOffset);
      if (clampMax(distance, mTargetDistance)) {
        mTargetOffset = diff;
      }
    }
    target += mTargetOffset;
    mCamera->mCamera->mTarget = target;
  }
}

bool AutoCameraMover::calcTime() {
  bool isOver = false;
  f32 duration = getCamera()->data()->time;
  mTime += 1.0f;
  if (mTime >= duration) {
    isOver = true;
    mTime = 0.0f;
  }
  return isOver;
}

void AutoCameraMover::changeCourseCamera(s16 areaIdx) {
  if (mMode == MODE_SEQUENCE) {
    if (!mIsLastCamera) {
      mMode = MODE_SEQUENCE;
      System::MapdataCamera* next = getCamera()->getNextCamera();
      if (next != nullptr) {
        mCourseCamera = next;
      } else {
        mIsLastCamera = true;
      }
    }
  } else {
    mAreaIdx = areaIdx;
    if (mAreaIdx != -1) {
      mCourseCamera = System::CourseMap::instance()->getAreaCamera(areaIdx);
    }
    mMode = MODE_AREA;
  }
}

void AutoCameraMover::calcCollision() {
  if (isFree() || getCamera()->getType() == 3 || getCamera()->getType() == 6) {
    EGG::LookAtCamera* lookAt = mCamera->mCamera;
    Field::ColInfo colInfo;
    u32 typeMask = 0;
    f32 radius = 65.0f;
    if (Field::CourseModel::spInstance->checkSphereFullPush(lookAt->mPosition, mLastPosition,
                                                            0x62f8bdff, &colInfo, &typeMask, radius,
                                                            0)) {
      lookAt->mPosition.x += colInfo.tangentOff.x;
      lookAt->mPosition.y += colInfo.tangentOff.y;
      lookAt->mPosition.z += colInfo.tangentOff.z;
      EGG::Vector3f diff;
      diff.x = lookAt->mPosition.x - lookAt->mTarget.x;
      diff.y = lookAt->mPosition.y - lookAt->mTarget.y;
      diff.z = lookAt->mPosition.z - lookAt->mTarget.z;
      mCurrentDistance = length(diff);
      if (Field::lookupCollisionEntry(&typeMask, 0xd010f000) && mCurrentDistance < 300.0f) {
        mPitch += 0.5f;
        clampMax(mPitch, 60.0f);
      }
    }
    approach(mPitch, 0.0f, 0.03f);
    if (mCurrentDistance > 2.0f * mDistance) {
      mCurrentDistance = mDistance;
    } else {
      approach(mCurrentDistance, mDistance, 0.05f);
    }
    if (300.0f > mCurrentDistance) {
      mCurrentDistance = 300.0f;
    }
    mLastPosition = lookAt->mPosition;
  }
}

AutoCameraMoverRace::AutoCameraMoverRace(RaceCamera* camera)
    : AutoCameraMover(camera), mIsGoalDone(false), mIsGoalActive(false), mHasGoalCamera(false),
      mIsRespawnActive(false), mIsDefaultActive(false), mGoalFrame(0), mFixedTarget(lbl_802A4100) {
  mMode = MODE_AREA;
  mStateFollow.setFunctions(this, &AutoCameraMoverRace::enterFollow,
                            &AutoCameraMoverRace::calcFollowState, nullptr);
  mStateFixed.setFunctions(this, &AutoCameraMoverRace::enterFixed, &AutoCameraMoverRace::calcFixed,
                           nullptr);
  mStateRail.setFunctions(this, &AutoCameraMoverRace::enterRail,
                          &AutoCameraMoverRace::calcRailState, nullptr);
  mStateGoal.setFunctions(this, &AutoCameraMoverRace::enterGoal, &AutoCameraMoverRace::calcGoal,
                          nullptr);
  mStateTarget.setFunctions(this, &AutoCameraMoverRace::enterTarget,
                            &AutoCameraMoverRace::calcTargetState, nullptr);
  mStateRailFollow.setFunctions(this, &AutoCameraMoverRace::enterRailFollow,
                                &AutoCameraMoverRace::calcRailFollow, nullptr);
  mStateRailTarget.setFunctions(this, &AutoCameraMoverRace::enterRailTarget,
                                &AutoCameraMoverRace::calcRailTarget, nullptr);
}

void AutoCameraMoverRace::init() { mSequencer->reset(); }

void AutoCameraMoverRace::calc() {
  bool isRespawning = (mPlayer != nullptr && ((mPlayer->kartState()->field(4) & 0x4400) != 0));
  if (isRespawning && !mIsRespawnActive) {
    System::MapdataCamera* courseCamera = System::CourseMap::instance()->getType9Camera();
    if (courseCamera != nullptr) {
      mCourseCamera = courseCamera;
      startState();
    } else {
      resetShake__10RaceCameraFv(mCamera);
      resetShakes();
      mIsDefaultActive = true;
    }
    initDirection(true);
    mIsRespawnActive = true;
  }
  if (isRespawning && !mIsRespawnActive) {
    return;
  }
  if (mIsDefaultActive) {
    calcDefault();
    return;
  }
  if ((mPlayer->kartState()->field(4) & 0x400) != 0 && getCamera() == nullptr && mPlayer != nullptr) {
    if (!mIsRespawnActive) {
      mCourseCamera = System::CourseMap::instance()->getType9Camera();
      startState();
      mIsRespawnActive = true;
    }
  } else {
    calcGoalCamera();
    calcMode();
  }
  if (getCamera() != nullptr) {
    mSequencer->calc();
    calcFov();
    calcCollision();
  }
}

static inline s16 findArea(const EGG::Vector3f& position, s32 areaIdx) {
  return System::CourseMap::instance()->findArea(position, areaIdx, 0);
}

void AutoCameraMoverRace::calcArea() {
  s16 areaIdx = findArea(mPlayer->getPos(), mAreaIdx);
  if (areaIdx != -1 && areaIdx != mAreaIdx) {
    mAreaIdx = areaIdx;
    if (!isFree()) {
      changeCourseCamera(mAreaIdx);
      resetShake__10RaceCameraFv(mCamera);
      resetShakes();
      startState();
    }
  } else if (mIsGoalDone && (mPlayer->kartState()->field(4) & 0x8000) != 0) {
    mCourseCamera = nullptr;
    mIsFree = true;
  }
}

void AutoCameraMoverRace::calcSequence() {
  bool over = calcTime();
  if (over) {
    changeCourseCamera(-1);
    if (!mIsLastCamera) {
      startState();
    }
  }
}

void AutoCameraMoverRace::startState() {
  System::MapdataCamera* courseCamera = getCamera();
  startCourseCamera();
  switch (courseCamera->data()->cameraType) {
  case 0:
    setState(mStateFollow);
    break;
  case 1:
    setState(mStateFixed);
    break;
  case 2:
    setState(mStateRail);
    break;
  case 3:
  case 9:
    setState(mStateGoal);
    break;
  case 4:
    setState(mStateTarget);
    break;
  case 6:
    setState(mStateRailFollow);
    break;
  case 5:
    setState(mStateRailTarget);
    break;
  }
  mCameraType = courseCamera->data()->cameraType;
}

void AutoCameraMoverRace::enterFollow() {}

void AutoCameraMoverRace::calcFollowState() { followPlayer(lbl_802A4100); }

void AutoCameraMoverRace::enterFixed() {
  mFrame = 0;
  mFixedTarget = lbl_802A4100;
}

void AutoCameraMoverRace::calcFixed() {
  System::MapdataCamera* courseCamera = getCamera();
  EGG::LookAtCamera* lookAt = mCamera->mCamera;
  f32 z = courseCamera->data()->position.z;
  f32 y = courseCamera->data()->position.y;
  f32 x = courseCamera->data()->position.x;
  lookAt->mPosition.x = x;
  lookAt->mPosition.y = y;
  lookAt->mPosition.z = z;
  bool isDone = false;
  if (courseCamera->data()->pathSpeed != 0 && ++mFrame >= courseCamera->data()->pathSpeed) {
    isDone = true;
    mFrame = courseCamera->data()->pathSpeed;
  }
  if (!isDone) {
    lookAtPlayer();
    mFixedTarget = mCamera->mCamera->mTarget;
  } else {
    mCamera->mCamera->mTarget = mFixedTarget;
  }
}

void AutoCameraMoverRace::enterRail() { initRail(); }

void AutoCameraMoverRace::calcRailState() {
  calcRail();
  getCamera();
  mCamera->mCamera->mPosition = mRail->mCurPos;
  lookAtPlayer();
}

void AutoCameraMoverRace::enterGoal() {
  EGG::Vector3f viewStart = getCamera()->getViewStart();
  mDistance = viewStart.z;
  mCurrentDistance = viewStart.z;
}

void AutoCameraMoverRace::calcGoal() {
  followPlayer(lbl_802A4100);
  _14 = getCamera()->data()->pathSpeed;
}

void AutoCameraMoverRace::enterTarget() { initTarget(); }

void AutoCameraMoverRace::calcTargetState() {
  calcTarget();
  setFixedPosition();
  calcShakes();
}

void AutoCameraMoverRace::enterRailFollow() { initRail(); }

void AutoCameraMoverRace::calcRailFollow() {
  calcRail();
  followPlayer(mRail->mCurPos);
}

void AutoCameraMoverRace::enterRailTarget() {
  initTarget();
  initRail();
}

void AutoCameraMoverRace::calcRailTarget() {
  calcRail();
  getCamera();
  calcTarget();
  mCamera->mCamera->mPosition = mRail->mCurPos;
}

void AutoCameraMoverRace::calcDefault() {
  lookAtPlayer();
  getCamera();
  mCurrentDistance = mDistance = lbl_1_bss_42EC.z;
  calcFollow(lbl_1_bss_42EC, lbl_1_bss_4304, lbl_802A4100);
  mCamera->mScreen->setFovY(35.0f);
}

void AutoCameraMoverRace::calcGoalCamera() {
  mHasGoalCamera = getGoalCamera() != nullptr;
  if (!mIsGoalDone && mHasGoalCamera) {
    if (System::RaceManager::spInstance->getPlayer(mPlayer->getPlayerIdx())->hasFinished() &&
        !System::RaceManager::spInstance->getPlayer(mPlayer->getPlayerIdx())->isComingLast()) {
      if (mGoalFrame >= sGoalCameraDelay) {
        mIsGoalDone = true;
        mIsGoalActive = false;
      } else {
        mIsGoalActive = true;
      }
      if (mGoalFrame == 0) {
        mCourseCamera = getGoalCamera();
        setState(mStateGoal);
        startCourseCamera();
        resetShake__10RaceCameraFv(mCamera);
        resetShakes();
      }
      if (!System::RaceConfig::spInstance->isTimeAttackReplay()) {
        mGoalFrame++;
      }
    }
  }
}

void AutoCameraMoverRace::resetShakes() {
  for (u16 i = 0; i < MAX_PLAYERS; i++) {
    mShakeTimers[i] = 0;
    mShakeStrengths[i] = 0.0f;
  }
}

void AutoCameraMoverRace::calcShakes() {
  applyShakes();
  for (u8 i = 0; i < Kart::KartObjectManager::spInstance->getCount(); i++) {
    if (mShakeTimers[i] <= 0) {
      calcPlayerShake(reinterpret_cast<Kart::KartObjectProxy*>(
          Kart::KartObjectManager::spInstance->getObject(i)));
    }
  }
}

void AutoCameraMoverRace::calcPlayerShake(Kart::KartObjectProxy* player) {
  // The game copies the position here and never reads it.
  volatile Vec playerPos = reinterpret_cast<const Vec&>(player->getPos());
  System::MapdataCamera* courseCamera = getCamera();
  EGG::Vector3f position = courseCamera->getPosition();
  EGG::Vector3f viewStart = courseCamera->getViewStart();
  EGG::Vector3f normal = viewStart - position;
  normal.y = 0.0f;
  normal.normalise();
  RKPlane plane(position, normal);
  EGG::Vector3f hit;
  const EGG::Vector3f& physicsPos = PlayerPointers_getPlayerPhysicsHolderPosition(player);
  if (plane.intersectSegment(hit, player->getPos(), physicsPos)) {
    EGG::Vector3f diff(hit.x - position.x, 0.0f, hit.z - position.z);
    f32 distance = length(diff);
    f32 range = 100.0f * (0.5f * courseCamera->data()->pathSpeed);
    if (distance < range) {
      f32 strength = 1.0f - distance / range;
      clamp(strength, 0.0f, 1.0f);
      f32 speed = (player->getVehicleSpeed() - sShakeMinSpeed) / (sShakeMaxSpeed - sShakeMinSpeed);
      clamp(speed, 0.0f, 1.0f);
      strength *= speed;
      setShake(player->getPlayerIdx(), strength);
    }
  }
}

void AutoCameraMoverRace::setShake(u8 playerIdx, f32 strength) {
  mShakeTimers[playerIdx] = sShakeDuration;
  mShakeStrengths[playerIdx] = strength;
}

void AutoCameraMoverRace::applyShakes() {
  for (u16 i = 0; i < MAX_PLAYERS; i++) {
    if (mShakeTimers[i] > 0) {
      mShakeTimers[i]--;
      if (mShakeTimers[i] <= 0) {
        startWeakShake__10RaceCameraFf(mCamera, mShakeStrengths[i]);
      }
    }
  }
}

AutoCameraMoverDemo::AutoCameraMoverDemo(RaceCamera* camera)
    : AutoCameraMover(camera), mIsFinished(false) {
  mMode = MODE_SEQUENCE;
  mStateTarget.setFunctions(this, &AutoCameraMoverDemo::enterTarget,
                            &AutoCameraMoverDemo::calcTargetState, nullptr);
  mStateRail.setFunctions(this, &AutoCameraMoverDemo::enterRail,
                          &AutoCameraMoverDemo::calcRailState, nullptr);
}

void AutoCameraMoverDemo::init() {
  mSequencer->reset();
  initCourseCamera();
  if (getCamera() == nullptr) {
    mIsFinished = true;
    CameraManager::spInstance->mHasDemoEnded = true;
  }
  startState();
}

void AutoCameraMoverDemo::initCourseCamera() { mCourseCamera = getOpeningCamera(); }

void AutoCameraMoverDemo::calc() {
  if (getCamera() != nullptr) {
    mSequencer->calc();
    calcFov();
    calcTarget();
    if (calcTime()) {
      nextCourseCamera();
      startState();
    }
    checkEnd();
  }
}

void AutoCameraMoverDemo::checkEnd() {
  if (mIsFinished && getCamera() != nullptr &&
      getCamera()->data()->time - mTime < sDemoEndTime) {
    CameraManager::spInstance->mHasDemoEnded = true;
  }
}

void AutoCameraMoverDemo::nextCourseCamera() {
  System::MapdataCamera* next = getCamera()->getNextCamera();
  AudioRaceAmbienceMgr_playIntroAmbience(RaceAmbience::spInstance);
  if (next != nullptr) {
    mCourseCamera = next;
  } else {
    mIsFinished = true;
    CameraManager::spInstance->mHasDemoEnded = true;
  }
}

void AutoCameraMoverDemo::startState() {
  if (getCamera() != nullptr && !mIsFinished) {
    System::MapdataCamera* courseCamera = getCamera();
    switch (courseCamera->data()->cameraType) {
    case 4:
      setState(mStateTarget);
      break;
    case 5:
      setState(mStateRail);
      break;
    }
    startCourseCamera();
    mCameraType = courseCamera->data()->cameraType;
  }
}

void AutoCameraMoverDemo::enterTarget() { initTarget(); }

void AutoCameraMoverDemo::calcTargetState() { setFixedPosition(); }

void AutoCameraMoverDemo::enterRail() {
  initTarget();
  initRail();
}

void AutoCameraMoverDemo::calcRailState() {
  calcRail();
  getCamera();
  mCamera->mCamera->mPosition = mRail->mCurPos;
}
