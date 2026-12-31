// Thwomps: the ones that stay in one place, that follow a route, that come in pairs, and that slide over the ground.
// Behaviour and member names adapted from Kinoko (MIT), source/game/field/obj/ObjectDossun*.cc
#pragma legacy_struct_alignment off
#define EGG_VECTOR3F_DESTRUCTOR
#include <egg/core/eggBuffer.hpp>
#include <egg/math/eggMath.hpp>
#include <float.h>
#include <nw4r/math/mathTriangular.hpp>

#include "field/KCollision.hpp"
#include "field/CollisionInfo.hpp"
#include "field/CourseModel.hpp"
#include "geo/ObjectCollidable.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartObjectProxy.hpp"

inline EGG::Vector3f::~Vector3f() {}

class CameraManager {
public:
  static CameraManager* spInstance;
};

class DriverManager {
public:
  static DriverManager* spInstance;
};

extern "C" {
extern const EGG::Vector3f lbl_802A4100; // zero
extern const EGG::Vector3f VEC_INFINITY;
extern u32* const lbl_1_rodata_16FAC; // null, for callers that do not need the type mask
void fn_1_800C4(Kart::KartObjectProxy* kart, bool strong); // shakes the controller
/// Shakes the cameras that show the object.
void startShake__13CameraManagerFP8ClipInfolll(CameraManager* cameraManager, ClipInfo* clipInfo, s32, s32, s32 type);
/// The player next to the position, or -1 if nobody is within the distance.
s32 fn_1_272678(const EGG::Vector3f& position, f32 distance);
/// Every driver near `center`, except the given one, looks at `target` for some frames.
void fn_1_27D8B8(DriverManager* driverManager, const EGG::Vector3f& target, const EGG::Vector3f& center, s32 frames,
                 s32 priority, s32, s32 exceptPlayerIdx, f32 radius);
}

namespace Field {

// Defined in a header of the original, so its constant comes first in this file
__declspec(weak) EGG::Vector3f getColumn(const EGG::Matrix34f& mtx, int column) __attribute__((never_inline));
__declspec(weak) EGG::Vector3f getColumn(const EGG::Matrix34f& mtx, int column) {
  0.0f;
  return EGG::Vector3f(mtx.mtx[0][column], mtx.mtx[1][column], mtx.mtx[2][column]);
}

} // namespace Field

/// Builds the kind of Thwomp that the second setting asks for.
class ObjDossunc : public ObjectCollidable {
public:
  explicit ObjDossunc(const System::MapdataGeoObj& gobj);

  virtual void init() {}

  ObjectCollidable* mDossun; // 0xb0
  s32 mKind;                 // 0xb4
};

// After getColumn, because the names in it are constants too
#include "geo/ObjDossun.hpp"
#include "geo/obj/EffectUtil.hpp"

using namespace Field;

f32 sFallAcceleration = 17.0f;
f32 sRiseSpeed = 10.0f;
f32 sUpwardSpeed = 50.0f;
s32 sJumpDuration = 10;
s32 sShakeStep = 30;
f32 sLookRadius = 3000.0f;
f32 sLookDuration = 100.0f;
f32 sPairLookDuration = 300.0f;
f32 sLookPriority = 60.0f;
f32 sLookParameter = 30.0f;
f32 sLookDistance = 5000.0f;
f32 _2c = 0.7f;
f32 sPairStartDistance = 6000.0f;
s32 _34 = 240;
s32 sPairMoveDelay = 45;
f32 sPairSpeedFactor = 1.73f;
s32 _40 = 150;
s32 sPairSwingWidth = 1500;
f32 sPairLead = 3400.0f;
f32 sPairDistance = 500.0f;

#define DEGREE 0.017453292f
#define PI 3.1415927f
#define TWO_PI 6.2831855f

/// GeoHitTable with its members in reach
struct HitTableRows {
  void* vtable;
  const s16* mFields;
  s16 mFieldCount;
  s16 mRowCount;
  const s16** mRows;
  const s16* mRowIndices;
};

/// GeoHitTable::getReaction without its conversion of the object id to 16 bits
static inline s16 getTableReaction(GeoHitTable* table, s32 objId, s32 column) {
  HitTableRows* rows = (HitTableRows*)table;
  return rows->mRows[rows->mRowIndices[objId]][static_cast<s16>(column)];
}

static inline f32 add(f32 a, f32 b) { return a + b; }
static inline f32 addLocal(f32 a, f32 b) {
  f32 sum = a + b;
  return sum;
}
static inline f32 toRadians(f32 degrees) {
  degrees *= DEGREE;
  return degrees;
}

static inline f32 wrapAngle(f32 angle) { return angle < PI ? angle : angle - TWO_PI; }

static inline f32 toPositive(f32 angle) {
  if (angle < 0.0f) {
    angle += TWO_PI;
  } else if (angle >= TWO_PI) {
    angle -= TWO_PI;
  }
  return angle;
}

/// The drivers near the Thwomp look at the place in front of it.
static inline void attractDrivers(ObjDossunBase* dossun) {
  EGG::Vector3f center = Vec3_add(dossun->mPosition, Vec3_scale(dossun->mForward, sLookDistance));
  s32 parameter = sLookParameter;
  s32 priority = sLookPriority;
  s32 frames = sLookDuration;
  fn_1_27D8B8(DriverManager::spInstance, dossun->getPositionVector(), center, frames, priority, parameter, 12, sLookRadius);
}

/// The drivers near a pair of Thwomps look at it.
static inline void attractDrivers(const EGG::Vector3f& target, const EGG::Vector3f& center, f32 radius) {
  s32 parameter = sLookParameter;
  s32 priority = sLookPriority;
  s32 frames = sPairLookDuration;
  fn_1_27D8B8(DriverManager::spInstance, target, center, frames, priority, parameter, 12, radius);
}

static inline AnmDirector* getAnmDirector(Object* object) { return object->mModel->getAnmDirector(); }

/// Follows a route and falls where the route has a point.
class ObjDossunSyuukai : public ObjDossunBase {
public:
  explicit ObjDossunSyuukai(const System::MapdataGeoObj& gobj);

  virtual void onStart();
  virtual void update();
  virtual void vf100();

  void updateMovement();
  void updateRotation();

  f32 getRotationY() { return getRotation().y; }

  enum State { STATE_MOVE, STATE_TURN_BEFORE_STOMP, STATE_STOMP, STATE_TURN_BEFORE_MOVE };

  s32 mRouteState; // 0x124
  f32 mStompYaw;   // 0x128
  bool mIsTurning; // 0x12c, only in the first frame of a turn
};
static_assert(sizeof(ObjDossunSyuukai) == 0x130);

class ObjDossunTsuibi;

/// Moves a pair of Thwomps that chase a player and fall at the same time.
class ObjDossunTsuibiHolder : public ObjectCollidable {
public:
  explicit ObjDossunTsuibiHolder(const System::MapdataGeoObj& gobj);

  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void loadModels() {}
  virtual void loadAnimations() {}
  virtual void loadCollision() {}
  virtual void loadClipInfo() {}
  virtual void updateModel() {}

  virtual void onStart();
  virtual void update();

  void setPairPosition(const EGG::Vector3f& position);
  void setPairRotation(f32 yaw);
  void updateWait();
  void updateForward();
  void updateRotation();
  void updateBackward();
  void updateReturn();
  void moveAlongRoute();
  void swing();
  void startStomp();
  void startBackward();

  enum State { STATE_WAIT, STATE_FORWARD, STATE_START_STOMP, STATE_STOMP, STATE_BACKWARD, STATE_RETURN };
  enum { TURN_DURATION = 36 };

  EGG::TBuffer<ObjDossunTsuibi*> mDossuns; // 0xb0
  s32 mState;                              // 0xbc
  EGG::Vector3f mInitialPosition;          // 0xc0
  s32 mWaitTime;                           // 0xcc
  bool mUsesTimer;                         // 0xd0, online and in time trials, instead of the distance to a player
  bool mIsMoving;                          // 0xd1
  s32 mForwardTime;                        // 0xd4
  bool mIsSwinging;                        // 0xd8
  s32 mSwingDirection;                     // 0xdc
  s32 mSwingPhase;                         // 0xe0, degrees
  bool mIsTurned;                          // 0xe4
  f32 mStompZ;                             // 0xe8
  f32 mReturnSpeed;                        // 0xec
  Kart::KartObjectProxy* mTarget;          // 0xf0
  f32 mSpeed;                              // 0xf4
  f32 mInitialYaw;                         // 0xf8
  f32 mReturnTurnSpeed;                    // 0xfc, degrees per frame
  s32 mTurnTime;                           // 0x100
};
static_assert(sizeof(ObjDossunTsuibiHolder) == 0x104);

/// One of the pair.
class ObjDossunTsuibi : public ObjDossunBase {
public:
  ObjDossunTsuibi(const System::MapdataGeoObj& gobj, ObjDossunTsuibiHolder* holder);

  virtual void onStart();
  virtual void update();
  virtual void vf100();

  int hasRotation() const { return mUsesRotation; }
  bool isRotationSet() const { return hasRotation(); }
  /// Same as getRotation() and setRotationY(). The original has a second copy of them for the pair.
  const EGG::Vector3f& getPairRotation() {
    if (isRotationSet()) {
      return mRotation;
    }
    mUsesRotation = true;
    mRotation = getMatrixRotation(mTransform);
    return mRotation;
  }
  void turnTo(f32 yaw) {
    mDirtyFlags |= DIRTY_ROTATION;
    if (!hasRotation()) {
      f32 x = getPairRotation().x;
      f32 z = getPairRotation().z;
      setRotation(x, yaw, z);
    }
    mRotation.y = yaw;
  }

  ObjDossunTsuibiHolder* mHolder; // 0x124
};
static_assert(sizeof(ObjDossunTsuibi) == 0x128);

/// Slides over the ground along a route and wakes up when a player comes close.
class ObjDossunYokoMove : public ObjDossunBase {
public:
  explicit ObjDossunYokoMove(const System::MapdataGeoObj& gobj);

  virtual void onStart();
  virtual void update();
  virtual void vff8();
  virtual void vffc();
  virtual void vf108();
  virtual void vf10c(); // 0x10c, moves asleep or awake
  virtual void vf110(); // 0x110, wakes up
  virtual void vf114(); // 0x114, starts to wake up
  virtual void vf118(); // 0x118, falls asleep

  void startMove();

  void reverseWakeUp() {
    AnmHolder* wakeUp = mModel->getAnmDirector()->getActive(ANM_TYPE_TEX_PAT);
    wakeUp->setUpdateRate(-nw4r::math::FAbs(wakeUp->getUpdateRate()));
  }

  enum State { STATE_MOVE, STATE_WAKE_UP, STATE_HIT };

  s32 mMoveState;           // 0x124
  s32 _128;                 // 0x128
  bool mIsAwake;            // 0x12c
  EGG::Vector3f mHitSpeed;  // 0x130
  s32 mHitTime;             // 0x13c
  f32 mInitialPitch;        // 0x140
  EGG::Vector3f mUp;        // 0x144
};
static_assert(sizeof(ObjDossunYokoMove) == 0x150);

/// The same without a route.
class ObjDossun : public ObjDossunYokoMove {
public:
  explicit ObjDossun(const System::MapdataGeoObj& gobj);

  virtual void onStart();
  virtual void update();
  virtual void vf10c();
  virtual void vf110();
  virtual void vf114();
};

ObjDossunc::ObjDossunc(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {
  mKind = gobj.getSetting(1);
  switch (mKind) {
  case 0:
    mDossun = new ObjDossunNormal(gobj);
    mDossun->init();
    break;
  case 1:
    mDossun = new ObjDossunSyuukai(gobj);
    mDossun->init();
    break;
  case 2:
    (new ObjDossunTsuibiHolder(gobj))->init();
    break;
  case 3:
    mDossun = new ObjDossunYokoMove(gobj);
    mDossun->init();
    break;
  }
}

ObjDossunBase::ObjDossunBase(const System::MapdataGeoObj& gobj, const char* debugName)
    : ObjectCollidable(gobj, debugName) {
  mEffect = new EGG::Effect("rk_dossun", 0);
  mHitTableId = (u16)MapObjManager::spInstance->mObjFlow->getObjectIdByName("dossunc") + 1;
  mGroundDuration = 60;
  mShakeDuration = 30;
  1.0f;
}

ObjDossunBase::~ObjDossunBase() {}

void ObjDossunBase::onStart() {
  mPhase = PHASE_STILL;
  vff0();
  if (mRail != nullptr) {
    mRail->init(0, 0.0f);
  }
  mInitialHeight = getPositionY();
  mInitialYaw = getRotation().y;
  mVelocity = lbl_802A4100;
  for (s32 i = 0; i < 10; i++) {
    setPositionY(30.0f + getPositionY());
  }

  s32 duration = 0;
  while (true) {
    mVelocity.y -= sFallAcceleration;
    duration++;
    setPositionY(mVelocity.y + getPositionY());
    ColInfo colInfo;
    f32 radius = 20.0f;
    if (CourseModel::spInstance->checkSphereFull(Vec3_add(mPosition, EGG::Vector3f(0.0f, radius, 0.0f)), VEC_INFINITY,
                                                 0x20e80fff, &colInfo, lbl_1_rodata_16FAC, radius, 0)) {
      setPosition(Vec3_add(mPosition, colInfo.tangentOff));
      mVelocity = lbl_802A4100;
      mGroundHeight = mPosition.y;
      mFallDuration = duration;
      break;
    } else {
      f32 height = 0.0f;
    }
  }

  s32 riseDuration = 0;
  while (true) {
    f32 height = 10.0f + getPositionY();
    riseDuration++;
    bool isDone = height >= mInitialHeight;
    if (isDone) {
      setPositionY(mInitialHeight);
      mRiseDuration = riseDuration;
      break;
    }
    setPositionY(height);
  }

  mStompDuration = mGroundDuration;
  mStompDuration = mFallDuration + mStompDuration + mRiseDuration + 10;
  mIsSpinning = false;
  linkSound(0);
  mCanRumble = true;
  EGG::Matrix34f mtx;
  mtx.makeR(getRotation());
  mForward = Field::getColumn(mtx, 2);
  mForward.normalise();
  mIsOnGround = false;
}

void ObjDossunBase::vff0() {
  s16 waitTime = mGobj->getSetting(2) != 0 ? mGobj->getSetting(2) : mGobj->getSetting(3);
  mWaitTime = waitTime;
  mGroundTime = 0;
  mJumpTime = 0;
  mShakePhase = 0;
}

void ObjDossunBase::vff4() {
  switch (mPhase) {
  case PHASE_JUMP:
    updateJump();
    break;
  case PHASE_FALL:
    updateFall();
    break;
  case PHASE_GROUND:
    updateGround();
    break;
  case PHASE_RISE:
    updateRise();
    break;
  case PHASE_HIT:
    vff8();
    break;
  }
  if (mStompTime == 0) {
    vf100();
  }
  mStompTime--;
}

void ObjDossunBase::updateJump() {
  setPositionY(sUpwardSpeed + getPositionY());
  if (--mJumpTime == 0) {
    startFall();
  }
}

void ObjDossunBase::updateFall() {
  mVelocity.y -= sFallAcceleration;
  setPositionY(mVelocity.y + getPositionY());
  checkGround();
}

void ObjDossunBase::updateGround() {
  if (--mGroundTime == 0) {
    startRise();
  }
}

void ObjDossunBase::updateRise() {
  f32 height = 10.0f + getPositionY();
  if (height >= mInitialHeight) {
    setPositionY(mInitialHeight);
  } else {
    setPositionY(height);
  }
}

void ObjDossunBase::vff8() {
  f32 height = 30.0f + getPositionY();
  if (height >= mInitialHeight) {
    setPositionY(mInitialHeight);
  } else {
    setPositionY(height);
  }
  if (mIsSpinning) {
    vffc();
  }
}

void ObjDossunBase::vffc() {
  mSpinSpeed -= 1.0f;
  if (mSpinSpeed < 12.0f) {
    mSpinSpeed += 1.0f;
  }
  f32 yaw = wrapAngle(getRotation().y + toRadians(mSpinSpeed));
  if (mStompTime < 30) {
    f32 difference = mYaw - yaw;
    if (-PI / 10.0f < difference && difference < PI / 10.0f) {
      yaw = mYaw;
      mIsSpinning = false;
    }
  }
  setRotationY(yaw);
}

void ObjDossunBase::checkGround() {
  f32 radius = 20.0f;
  ColInfo colInfo;
  if (CourseModel::spInstance->checkSphereFull(Vec3_add(mPosition, EGG::Vector3f(0.0f, radius, 0.0f)), VEC_INFINITY,
                                               0x20e80fff, &colInfo, lbl_1_rodata_16FAC, radius, 0)) {
    mVelocity.y = 0.0f;
    setPosition(Vec3_add(mPosition, colInfo.tangentOff));
    if (getClipInfo() != nullptr) {
      startShake__13CameraManagerFP8ClipInfolll(CameraManager::spInstance, getClipInfo(), 0, 0, 0x21);
    }
    startEffect();
    startSoundLimited(0x243, 0.0f);
    vf104();
    mIsOnGround = true;
  }
}

static inline void playEffect(ObjDossunBase* dossun) {
  dossun->mEffect->create();
  dossun->mEffect->setPos(dossun->mPosition);
  dossun->mEffect->setScale(dossun->mScale);
  dossun->mEffect->calc();
}

void ObjDossunBase::startEffect() {
  if (getClipInfo() == nullptr) {
    playEffect(this);
  } else if (!isHiddenOnAllScreens(this)) {
    playEffect(this);
  }
}

void ObjDossunBase::vf100() {
  mPhase = PHASE_STILL;
  mShakePhase = 0;
  mCanRumble = true;
  mVelocity.y = 0.0f;
  setRotationY(mYaw);
}

void ObjDossunBase::startStomp() {
  startJump();
  playAnger();
  mYaw = getRotation().y;
  mYaw = mYaw < PI ? mYaw : mYaw - TWO_PI;
  mStompTime = mStompDuration;
}

void ObjDossunBase::startJump() {
  mPhase = PHASE_JUMP;
  mJumpTime = sJumpDuration;
  attractDrivers(this);
}

void ObjDossunBase::startFall() { mPhase = PHASE_FALL; }

void ObjDossunBase::vf104() {
  mPhase = PHASE_GROUND;
  mGroundTime = mGroundDuration;
}

static inline void playBackwards(Object* object) {
  f32 frame = getAnmDirector(object)->getActive(ANM_TYPE_TEX_PAT)->getFrameCount();
  getAnmDirector(object)->play(0, frame, -1.0f);
}

void ObjDossunBase::startRise() {
  mPhase = PHASE_RISE;
  playBackwards(this);
}

void ObjDossunBase::vf108() {
  if (mPhase != PHASE_HIT && mPhase != PHASE_STILL) {
    mPhase = PHASE_HIT;
    mSpinSpeed = 60.0f;
    playBackwards(this);
    mIsSpinning = true;
  }
}

KartReaction ObjDossunBase::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                        ObjectReaction objectReaction, EGG::Vector3f& push) {
  switch (objectReaction) {
  case OBJECT_REACTION_NONE: {
    bool isBelow = false;
    EGG::Vector3f distance = VEC3_sub(kart->getPos(), mPosition);
    distance.y = 0.0f;
    if (EGG::Mathf::sqrt(distance.squaredLength()) < 375.0f * mScale.x) {
      isBelow = true;
    }
    if (isBelow && (mPhase == PHASE_FALL || mIsOnGround)) {
      s32 column = MapObjManager::getHitTableColumn(kart);
      kartReaction = (KartReaction)getTableReaction(MapObjManager::spInstance->mHitTableKart, mHitTableId, column);
      if (!(((u32*)kart->kartState())[5] & 0x40)) {
        startSound(0x245);
      }
    }
    break;
  }
  case OBJECT_REACTION_3:
  case OBJECT_REACTION_5:
    vf108();
    if (mCanRumble) {
      fn_1_800C4(kart, false);
      mCanRumble = false;
    }
    break;
  }
  return kartReaction;
}

ItemReaction ObjDossunBase::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction,
                                            ObjectReaction objectReaction, EGG::Vector3f& itemSpeed) {
  switch (objectReaction) {
  case OBJECT_REACTION_3:
  case OBJECT_REACTION_5:
    vf108();
    break;
  }
  if (mPhase == PHASE_STILL) {
    return ITEM_REACTION_BOUNCE;
  }
  return itemReaction;
}

ObjDossunNormal::ObjDossunNormal(const System::MapdataGeoObj& gobj) : ObjDossunBase(gobj, "dossun_normal") {}

void ObjDossunNormal::onStart() {
  ObjDossunBase::onStart();
  mState = STATE_WAIT;
  mYaw = getRotation().y;
  mYaw = wrapAngle(mYaw);
}

void ObjDossunNormal::update() {
  mIsOnGround = false;
  switch (mState) {
  case STATE_WAIT:
    updateWait();
    break;
  case STATE_STOMP:
    vff4();
    break;
  }
  if (mIsSpinning) {
    vffc();
  }
}

void ObjDossunNormal::updateWait() {
  if (--mWaitTime == 0) {
    vf10c();
  }
  if (mWaitTime <= mShakeDuration) {
    mShakePhase += sShakeStep;
    setPositionY(mInitialHeight + 30.0f * EGG::Mathf::sin(toRadians(mShakePhase)));
    startNewSoundLimited(0x242, 0.0f);
    if (mShakePhase == mShakeDuration) {
      attractDrivers(this);
    }
  }
}

void ObjDossunNormal::vff8() {
  f32 height = 30.0f + getPositionY();
  if (height >= mInitialHeight) {
    setPositionY(mInitialHeight);
  } else {
    setPositionY(height);
  }
}

void ObjDossunNormal::vffc() {
  mSpinSpeed -= 1.0f;
  if (mSpinSpeed < 12.0f) {
    mSpinSpeed += 1.0f;
  }
  f32 yaw = wrapAngle(getRotation().y + toRadians(mSpinSpeed));
  if (--mSpinTime < 0) {
    f32 difference = mYaw - yaw;
    if (-PI / 10.0f < difference && difference < PI / 10.0f) {
      yaw = mYaw;
      mIsSpinning = false;
    }
  }
  setRotationY(yaw);
}

void ObjDossunNormal::vf100() {
  ObjDossunBase::vf100();
  mState = STATE_WAIT;
  mWaitTime = mGobj->getSetting(3);
}

void ObjDossunNormal::vf10c() {
  mState = STATE_STOMP;
  startJump();
  playAnger();
  mStompTime = mStompDuration;
}

void ObjDossunNormal::vf108() {
  if (!mIsSpinning) {
    mPhase = PHASE_HIT;
    mSpinSpeed = 60.0f;
    playBackwards(this);
    mIsSpinning = true;
    mSpinTime = 60;
  }
}

ItemReaction ObjDossunNormal::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction,
                                              ObjectReaction objectReaction, EGG::Vector3f& itemSpeed) {
  switch (objectReaction) {
  case OBJECT_REACTION_3:
  case OBJECT_REACTION_5:
    vf108();
    break;
  }
  return itemReaction;
}

ObjDossunSyuukai::ObjDossunSyuukai(const System::MapdataGeoObj& gobj) : ObjDossunBase(gobj, "dossun_syuukai") {}

void ObjDossunSyuukai::onStart() {
  ObjDossunBase::onStart();
  mRouteState = STATE_MOVE;
  mStompYaw = getRotation().y;
  mIsTurning = true;
}

void ObjDossunSyuukai::update() {
  mIsOnGround = false;
  switch (mRouteState) {
  case STATE_MOVE:
    updateMovement();
    break;
  case STATE_TURN_BEFORE_STOMP:
    updateRotation();
    break;
  case STATE_STOMP:
    ObjDossunBase::vff4();
    break;
  case STATE_TURN_BEFORE_MOVE:
    updateRotation();
    break;
  }
}

void ObjDossunSyuukai::updateMovement() {
  if (mRail->calc() == RailInterpolator::STATUS_SEGMENT_END) {
    mRouteState = STATE_TURN_BEFORE_STOMP;
  }
  moveToRail();
}

void ObjDossunSyuukai::updateRotation() {
  f32 previousYaw = getRotation().y;
  f32 yaw = previousYaw;
  yaw += 5.0f * DEGREE;
  setRotationY(yaw);
  if (mRouteState == STATE_TURN_BEFORE_STOMP) {
    f32 target = toPositive(mStompYaw);
    if (target < yaw) {
      if (mIsTurning) {
        setRotationY(getRotationY() - TWO_PI);
      } else {
        setRotationY(mStompYaw);
        startStomp();
        mRouteState = STATE_STOMP;
      }
    }
    mIsTurning = false;
  } else if (mRouteState == STATE_TURN_BEFORE_MOVE) {
    EGG::Vector3f direction = mRail->getCurTangentDir();
    f32 z = direction.z;
    f32 x = direction.x;
    f32 target = nw4r::math::Atan2FIdx(x, z) * 0.024543693f;
    if (target < 0.0f) {
      target += TWO_PI;
    } else if (target >= TWO_PI) {
      target -= TWO_PI;
    }
    if (target < yaw) {
      setRotationY(target);
      mRouteState = STATE_MOVE;
      mIsTurning = true;
    }
  }
}

void ObjDossunSyuukai::vf100() {
  ObjDossunBase::vf100();
  mRouteState = STATE_TURN_BEFORE_MOVE;
}

ObjDossunTsuibiHolder::ObjDossunTsuibiHolder(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "dossun_tsuibi") {
  mDossuns.allocate(2, 0);
  for (s32 i = 0; i < 2; i++) {
    ObjDossunTsuibi* dossun = new ObjDossunTsuibi(gobj, this);
    mDossuns(i) = dossun;
    mDossuns(i)->init();
  }
  if (MapObjManager::spInstance->mIsTimeTrial || MapObjManager::spInstance->mIsOnline) {
    mUsesTimer = true;
    mWaitTime = mGobj->getSetting(2);
  } else {
    mUsesTimer = false;
  }
}

namespace EGG {
template <> void TBuffer<ObjDossunTsuibi*>::errRangeOver() {}
} // namespace EGG

void ObjDossunTsuibiHolder::onStart() {
  for (s32 i = 0; i < 2; i++) {
    mDossuns(i)->onStart();
  }
  mInitialPosition = mPosition;
  mInitialYaw = getRotation().y;
  mState = STATE_WAIT;
  mRail->init(0, 0.0f);
  mSpeed = mRail->getSpeedPerFrame();
  mForwardTime = 0;
  mIsMoving = false;
  mIsSwinging = false;
  setPairPosition(mPosition);
  mStompZ = mPosition.z;
  mSwingDirection = 1;
}

void ObjDossunTsuibiHolder::update() {
  for (s32 i = 0; i < 2; i++) {
    mDossuns(i)->update();
  }
  switch (mState) {
  case STATE_WAIT:
    updateWait();
    break;
  case STATE_FORWARD:
    updateForward();
    updateRotation();
    break;
  case STATE_START_STOMP:
    for (s32 i = 0; i < 2; i++) {
      mDossuns(i)->startStomp();
    }
    mState = STATE_STOMP;
    break;
  case STATE_STOMP:
    for (s32 i = 0; i < 2; i++) {
      mDossuns(i)->ObjDossunBase::vff4();
    }
    updateRotation();
    break;
  case STATE_BACKWARD:
    updateBackward();
    updateRotation();
    break;
  case STATE_RETURN:
    updateReturn();
    updateRotation();
    break;
  }
}

void ObjDossunTsuibiHolder::setPairPosition(const EGG::Vector3f& position) {
  setPosition(position);
  EGG::Vector3f dossunPosition = position;
  dossunPosition.z += sPairDistance;
  mDossuns(0)->setPosition(dossunPosition);
  dossunPosition = position;
  dossunPosition.z -= sPairDistance;
  mDossuns(1)->setPosition(dossunPosition);
}

void ObjDossunTsuibiHolder::setPairRotation(f32 yaw) {
  setRotationY(yaw);
  for (s32 i = 0; i < 2; i++) {
    mDossuns(i)->turnTo(yaw);
  }
}

void ObjDossunTsuibiHolder::updateWait() {
  if (mUsesTimer) {
    if (--mWaitTime == 0) {
      mState = STATE_FORWARD;
      mIsSwinging = false;
    }
  } else {
    s32 playerIdx = fn_1_272678(mPosition, sPairStartDistance);
    if (playerIdx >= 0) {
      mTarget = (Kart::KartObjectProxy*)Kart::KartObjectManager::spInstance->getObject(playerIdx);
      mState = STATE_FORWARD;
      mIsSwinging = false;
      attractDrivers(mDossuns(0)->getPositionVector(), mDossuns(0)->getPositionVector(), sPairStartDistance);
    }
  }
}

void ObjDossunTsuibiHolder::updateForward() {
  mForwardTime++;
  if (mIsMoving) {
    moveAlongRoute();
  } else if (mForwardTime == sPairMoveDelay) {
    mIsMoving = true;
  }
  if (mIsSwinging) {
    swing();
  }
  if (mUsesTimer) {
    if (mRail->getCurPoint().settings[1] == 1 && !mIsTurned) {
      mIsTurned = true;
      mTurnTime = 0;
    }
  } else {
    const EGG::Vector3f& targetPosition = mTarget->getPos();
    if (mPosition.x > sPairLead + targetPosition.x && !mIsTurned) {
      mIsTurned = true;
      mTurnTime = 0;
    }
  }
}

void ObjDossunTsuibiHolder::updateRotation() {
  if (mIsTurned) {
    mTurnTime++;
    if (mTurnTime == TURN_DURATION) {
      setPairRotation(addLocal(mInitialYaw, PI));
      mIsSwinging = true;
      mSwingPhase = 0;
      if (mUsesTimer) {
        if (mSwingDirection == 0) {
          mSwingDirection = 1;
        } else {
          mSwingDirection = 0;
        }
      } else {
        const EGG::Vector3f& targetPosition = mTarget->getPos();
        if (mPosition.z < targetPosition.z) {
          mSwingDirection = 0;
        } else {
          mSwingDirection = 1;
        }
      }
    } else if (mTurnTime < TURN_DURATION) {
      setPairRotation(add(getRotation().y, 5.0f * DEGREE));
    }
  } else if (mState == STATE_RETURN) {
    f32 yaw = getRotation().y + toRadians(mReturnTurnSpeed);
    setPairRotation(yaw);
    if (++mTurnTime == TURN_DURATION) {
      setPairRotation(mInitialYaw);
      mState = STATE_WAIT;
      if (mUsesTimer) {
        mWaitTime = mGobj->getSetting(3);
      }
    }
  }
}

void ObjDossunTsuibiHolder::updateBackward() {
  if (mRail->calc() == RailInterpolator::STATUS_RAIL_END) {
    mReturnSpeed = (mStompZ - mRail->getCurPos().z) / 36.0f;
    if (mIsTurned) {
      mReturnTurnSpeed = 5.0f;
    } else {
      mReturnTurnSpeed = 10.0f;
    }
    mTurnTime = 0;
    mState = STATE_RETURN;
    mIsTurned = false;
    mRail->init(0, 0.0f);
  }
  EGG::Vector3f position = mRail->getCurPos();
  position.z = mStompZ;
  setPairPosition(position);
}

void ObjDossunTsuibiHolder::updateReturn() {
  EGG::Vector3f position = mPosition;
  position.z -= mReturnSpeed;
  setPairPosition(position);
}

void ObjDossunTsuibiHolder::moveAlongRoute() {
  if (mUsesTimer) {
    mRail->setSpeed(mGobj->getSetting(0));
  } else {
    EGG::Vector3f position = mRail->getCurPos();
    f32 speed = mTarget->getVehicleSpeed();
    const EGG::Vector3f& targetPosition = mTarget->getPos();
    if (position.x > sPairLead + targetPosition.x) {
      if (speed < 0.0f) {
        speed *= -1.0f;
      }
      mRail->setSpeed(speed);
    } else if (speed > 20.0f) {
      mRail->setSpeed(speed * sPairSpeedFactor);
    } else {
      mRail->setSpeed(20.0f * sPairSpeedFactor);
    }
  }
  if (mRail->calc() == RailInterpolator::STATUS_RAIL_END) {
    startStomp();
  }
  setPairPosition(mRail->getCurPos());
}

void ObjDossunTsuibiHolder::swing() {
  mSwingPhase += 2;
  if (mSwingDirection == 0) {
    EGG::Vector3f position = mPosition;
    position.z += sPairSwingWidth * EGG::Mathf::sin(toRadians(mSwingPhase));
    setPairPosition(position);
  } else {
    EGG::Vector3f position = mPosition;
    position.z += sPairSwingWidth * EGG::Mathf::sin(toRadians(mSwingPhase + 180));
    setPairPosition(position);
  }

  bool stomps = false;
  if (mUsesTimer) {
    if (mSwingPhase == 170) {
      stomps = true;
    }
  } else if (mSwingPhase > 90 && mSwingDirection == 0) {
    const EGG::Vector3f& targetPosition = mTarget->getPos();
    if (mPosition.z < 500.0f + targetPosition.z || mSwingPhase == 180) {
      stomps = true;
    }
  } else if (mSwingPhase > 90 && mSwingDirection == 1) {
    const EGG::Vector3f& targetPosition = mTarget->getPos();
    if (mPosition.z > targetPosition.z - 500.0f || mSwingPhase == 180) {
      stomps = true;
    }
  }
  if (stomps) {
    if (mState != STATE_START_STOMP) {
      mRail->reverseDirection();
    }
    startStomp();
  }
}

void ObjDossunTsuibiHolder::startStomp() {
  mState = STATE_START_STOMP;
  mForwardTime = 0;
  mIsMoving = false;
  mStompZ = mPosition.z;
}

void ObjDossunTsuibiHolder::startBackward() {
  mState = STATE_BACKWARD;
  mRail->setSpeed(mSpeed);
}

ObjDossunTsuibi::ObjDossunTsuibi(const System::MapdataGeoObj& gobj, ObjDossunTsuibiHolder* holder)
    : ObjDossunBase(gobj, "dossun_tsuibi"), mHolder(holder) {}

void ObjDossunTsuibi::onStart() { ObjDossunBase::onStart(); }

void ObjDossunTsuibi::update() { mIsOnGround = false; }

void ObjDossunTsuibi::vf100() {
  ObjDossunBase::vf100();
  mHolder->startBackward();
}

ObjDossunYokoMove::ObjDossunYokoMove(const System::MapdataGeoObj& gobj) : ObjDossunBase(gobj, "dossun_yokomove") {}

void ObjDossunYokoMove::onStart() {
  mMoveState = STATE_MOVE;
  mIsAwake = false;
  mCanRumble = true;
  mInitialPitch = getRotation().x;
  mInitialYaw = getRotation().y;
  mIsSpinning = false;
  mCanStopSpinning = false;
  EGG::Matrix34f mtx;
  mtx.makeR(getRotation());
  mUp = Field::getColumn(mtx, 1);
  mUp.normalise();
  playAnger();
  reverseWakeUp();
  linkSound(0);
  if (mRail != nullptr) {
    mRail->init(0, 0.0f);
  }
}

void ObjDossunYokoMove::update() {
  switch (mMoveState) {
  case STATE_MOVE:
    vf10c();
    break;
  case STATE_WAKE_UP:
    vf110();
    break;
  case STATE_HIT:
    vff8();
    break;
  }
  if (mIsSpinning) {
    vffc();
  }
}

void ObjDossunYokoMove::vf10c() {
  mRail->calc();
  moveToRail();
  if (fn_1_272678(mPosition, 5000.0f) >= 0) {
    if (!mIsAwake) {
      vf114();
    }
  } else if (mIsAwake) {
    vf118();
  }
}

void ObjDossunYokoMove::vf110() {
  mRail->calc();
  holdSoundLimited(0x241, 0.0f);
  moveToRail();
  if (getAnmDirector(this)->getActive(ANM_TYPE_CHR)->isDone()) {
    mMoveState = STATE_MOVE;
  }
}

void ObjDossunYokoMove::vff8() {
  if (mRail->calc() == RailInterpolator::STATUS_RAIL_END) {
    startMove();
  }
  if (mHitTime++ < 15) {
    setPosition(Vec3_add(mPosition, mHitSpeed));
  }
}

void ObjDossunYokoMove::vffc() {
  mSpinSpeed -= 1.0f;
  if (mSpinSpeed < 9.0f) {
    mSpinSpeed += 1.0f;
  }
  f32 yaw = wrapAngle(getRotation().y + toRadians(mSpinSpeed));
  if (mCanStopSpinning) {
    f32 difference = mInitialYaw - yaw;
    if (-PI / 10.0f < difference && difference < PI / 10.0f) {
      yaw = mInitialYaw;
      mIsSpinning = false;
      mCanStopSpinning = false;
      mCanRumble = true;
    }
  }
  setRotationY(yaw);
}

void ObjDossunYokoMove::startMove() {
  mMoveState = STATE_MOVE;
  mCanStopSpinning = true;
}

void ObjDossunYokoMove::vf108() {
  if (mMoveState != STATE_HIT) {
    mMoveState = STATE_HIT;
    mHitSpeed = Vec3_div(VEC3_sub(mRail->getNextPoint().pos, mPosition), 15.0f);
    mHitTime = 0;
    mSpinSpeed = 60.0f;
    mIsSpinning = true;
    mCanStopSpinning = false;
  }
}

void ObjDossunYokoMove::vf114() {
  playAnger();
  getAnmDirector(this)->play(1, 0.0f, 1.0f);
  mIsAwake = true;
  mMoveState = STATE_WAKE_UP;
  attractDrivers(this);
}

void ObjDossunYokoMove::vf118() {
  reverseWakeUp();
  mIsAwake = false;
}

ObjDossun::ObjDossun(const System::MapdataGeoObj& gobj) : ObjDossunYokoMove(gobj) {}

void ObjDossun::onStart() { ObjDossunYokoMove::onStart(); }

void ObjDossun::update() {
  switch (mMoveState) {
  case STATE_MOVE:
    vf10c();
    break;
  case STATE_WAKE_UP:
    vf110();
    break;
  }
}

void ObjDossun::vf10c() {
  if (fn_1_272678(mPosition, 3000.0f) >= 0 && !mIsAwake) {
    vf114();
  }
}

void ObjDossun::vf110() {
  holdSoundLimited(0x241, 0.0f);
  if (getAnmDirector(this)->getActive(ANM_TYPE_CHR)->isDone()) {
    if (fn_1_272678(mPosition, 3000.0f) >= 0) {
      getAnmDirector(this)->play(1, 0.0f, 1.0f);
    } else {
      vf118();
      mMoveState = STATE_MOVE;
    }
  }
}

void ObjDossun::vf114() {
  ObjDossunYokoMove::vf114();
  startSoundLimited(0x245, 0.0f);
}

void ObjDossunBase::updateCollision() {
  if (mCollision != nullptr) {
    EGG::Matrix34f mtx = getTransform();
    EGG::Vector3f position(mtx.mtx[0][3], mtx.mtx[1][3], mtx.mtx[2][3]);
    volatile f32& y = position.y;
    y = position.y + 400.0f * mScale.x;
    mtx.mtx[0][3] = position.x;
    mtx.mtx[1][3] = position.y;
    mtx.mtx[2][3] = position.z;
    getCollision()->transform(mtx, mScale);
  }
}
