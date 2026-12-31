// Cows of Moo Moo Meadows: a leader that walks along a route and the herd around it.
// Partly adapted from Kinoko (MIT): source/game/field/obj/ObjectCow.cc

#define VEC3_DTOR_INLINE
#include "geo/obj/SphereTest.hpp"

#include "field/CourseModel.hpp"
#include "field/RailManager.hpp"
#include "geo/obj/ObjectUtil.hpp"
#include "geo/obj/StatePtmfTrigger.hpp"

extern "C" {
/// Member function of the course model. The order of its arguments differs from the header.
bool checkSpherePartial__Q25Field11CourseModelFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUlfUl(
    Field::CourseModel* model, const EGG::Vector3f& position, const EGG::Vector3f& lastPosition, f32 radius,
    u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);
}

extern "C" {
extern const EGG::Vector3f lbl_802A4148; // ez
/// Which side of the line from `p0` to `p1` the point `p2` is on, seen from above.
f32 crossXZ__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRCQ23EGG8Vector3f(const EGG::Vector3f& p0, const EGG::Vector3f& p1, const EGG::Vector3f& p2);
/// Turns `v` around the vertical axis, angle in radians.
void rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(const EGG::Vector3f& v, EGG::Vector3f& out, f32 angle);
}
extern EGG::Vector3f VEC_INFINITY;
extern Field::ColInfo* const gColInfo;
extern u32* const lbl_1_rodata_16FAC;

static EGG::Vector3f interpolateCowDirection(const EGG::Vector3f& from, const EGG::Vector3f& to, f32 ratio) NEVER_INLINE;

static inline void copy(EGG::Vector3f& to, const EGG::Vector3f& from) {
  to.x = from.x;
  to.y = from.y;
  to.z = from.z;
}

#pragma legacy_struct_alignment on

class CowBase : public ObjectCollidable {
public:
  enum Animation {
    ANM_WAIT,
    ANM_WALK,
    ANM_EAT_START,
    ANM_EAT,
    ANM_EAT_END,
    ANM_SURPRISE,
    ANM_COUNT,
  };

  CowBase(const System::MapdataGeoObj& gobj, const char* debugName);
  ~CowBase() override;

  void setup();
  void updateModelMatrix() override;
  void loadAnimations() override {
    const char* names[ANM_COUNT] = {"wait", "walk", "eat_st", "eat", "eat_ed", "surprise"};
    AnmType types[ANM_COUNT] __attribute__((aligned(8))) = {ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR};
    bool blends[ANM_COUNT] = {true, true, true, true, true, true};
    linkAnimations(names, types, ANM_COUNT, (const u8*)blends);
  }
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                           ObjectReaction objectReaction, EGG::Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                               EGG::Vector3f& itemSpeed) override;
  virtual u32 getAnimationCount() { return 6; }
  virtual void calcFloor();

  void calcMovement();
  void calcPos();
  void calcOrientation();
  void startJump();
  void calcJump() NEVER_INLINE;
  void setJumpMatrix();
  f32 setTarget(const EGG::Vector3f& target) NEVER_INLINE;
  void calcForward(f32 rate);
  void calcUp(f32 rate);

  /// Fades to an animation unless it is already active or the cow is jumping.
  void changeAnimation(u32 idx) {
    if (getAnm(this, ANM_TYPE_CHR)->mIdx != idx && mJumpFrame == -1) {
      blendAnimation(idx);
    }
  }
  void blendAnimation(u32 idx) { mModel->getAnmDirector()->playBlend(idx, true, 0.0f, 1.0f); }

  u32 mStartFrame;             // 0xb0
  EGG::Vector3f mForward;      // 0xb4
  EGG::Vector3f mLastForward;  // 0xc0
  EGG::Vector3f mUp;           // 0xcc
  EGG::Vector3f mVelocity;     // 0xd8
  f32 mSpeed;                  // 0xe4, horizontal
  f32 mAccel;                  // 0xe8
  EGG::Vector3f mFloorNormal;  // 0xec
  EGG::Vector3f mTargetPos;    // 0xf8
  EGG::Vector3f mTargetDir;    // 0x104
  EGG::Vector3f mFloorForce;   // 0x110, cancels gravity on the ground
  f32 mTurnRate;               // 0x11c
  s32 mJumpFrame;              // 0x120, -1 while not jumping
  f32 mJumpHeight;             // 0x124
};

class CowLeader : public CowBase, public StatePtmfTrigger<CowLeader> {
public:
  enum EatState {
    EAT_START,
    EAT_LOOP,
    EAT_END,
  };

  CowLeader(const System::MapdataGeoObj& gobj, const char* debugName);
  ~CowLeader() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void calcFloor() override;

  void enterWait();
  void calcWait();
  void enterEat();
  void calcEat();
  void enterWalk();
  void calcWalk();

  static Entry sEntries[3];

  f32 mRailSpeed;     // 0x148
  bool mIsStopping;   // 0x14c
  u8 mEatState;       // 0x14d
  u16 mEatFrames;     // 0x14e
  u16 mEatStartFrame; // 0x150
};

class CowVassal : public CowBase, public StatePtmfTrigger<CowVassal> {
public:
  CowVassal(const System::MapdataGeoObj& gobj, const char* debugName, const EGG::Vector3f& offset, f32 yaw);
  ~CowVassal() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void loadRoute() override {}

  void enterWait();
  void calcWait();
  void enterRoam();
  void calcRoam();
  void enterFollow();
  void calcFollow();

  static Entry sEntries[3];

  EGG::Vector3f mOffset;                 // 0x148, from the leader
  Field::RailInterpolator* mLeaderRail;  // 0x154
  u16 mWaitFrames;                       // 0x158
  f32 mTopSpeed;                         // 0x15c
  bool _160;
  EGG::Vector3f _164;
  EGG::Vector3f _170;
  bool mIsStopping;                      // 0x17c
  f32 mFollowRailT;                      // 0x180
};

class ObjCow : public ObjectCollidable {
public:
  explicit ObjCow(const System::MapdataGeoObj& gobj);
  ~ObjCow() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void loadModels() override {}
  void loadRoute() override {}
  void loadCollision() override {}
  void loadClipInfo() override {}

  void separateCows();

  CowLeader* mLeader;  // 0xb0
  CowVassal** mVassals; // 0xb4
  u8 mVassalCount;     // 0xb8
};

f32 sCowGravity = 2.0f;
f32 sCowUpRate = 0.1f;
f32 sCowUnused = 0.97f;
f32 sCowJumpSpeed = 45.0f;
f32 sCowJumpGravity = 3.0f;
f32 sCowRailAccel = 0.1f;
f32 sCowRailMaxSpeed = 4.0f;
f32 sCowWalkAccel = 0.1f;
f32 sCowTopSpeedMax = 4.0f;
f32 sCowTopSpeedMin = 2.0f;
f32 sCowStopDistance = 200.0f;

CowLeader::Entry CowLeader::sEntries[3] = {
    {0, &CowLeader::enterWait, &CowLeader::calcWait},
    {1, &CowLeader::enterEat, &CowLeader::calcEat},
    {2, &CowLeader::enterWalk, &CowLeader::calcWalk},
};

CowVassal::Entry CowVassal::sEntries[3] = {
    {0, &CowVassal::enterWait, &CowVassal::calcWait},
    {1, &CowVassal::enterRoam, &CowVassal::calcRoam},
    {2, &CowVassal::enterFollow, &CowVassal::calcFollow},
};

#pragma legacy_struct_alignment off

CowBase::CowBase(const System::MapdataGeoObj& gobj, const char* debugName)
    : ObjectCollidable(gobj, debugName), mStartFrame(gobj.getSetting(2)) {
  if (mStartFrame == 0) {
    mStartFrame = 600;
  }
}

CowBase::~CowBase() {}

static inline f32 multiply(f32 a, f32 b) { return a * b; }
static inline f32 radians(f32 degrees) { return multiply(degrees, 0.017453292f); }

void CowBase::setup() {
  EGG::Vector3f rotation = mGobj->getRotation();
  EGG::Vector3f position = mGobj->getTranslation();
  EGG::Vector3f scale = mGobj->getScale();
  f32 x = radians(rotation.x);
  f32 y = radians(rotation.y);
  f32 z = radians(rotation.z);
  rotation.set(x, y, z);
  setPosition(position);
  setRotation(rotation);
  setScale(scale);
  mForward = lbl_802A4148;
  mLastForward = lbl_802A4148;
  mUp = RKSystem_ey;
  mVelocity.setZero();
  mSpeed = 0.0f;
  mAccel = 0.0f;
  mFloorNormal = RKSystem_ey;
  mTargetPos = mPosition;
  mTargetDir = lbl_802A4148;
  mFloorForce.setZero();
  mTurnRate = 0.05f;
  mJumpFrame = -1;
  mJumpHeight = 0.0f;
  mModel->getAnmDirector()->play(ANM_WALK, 0.0f, 1.0f);
  linkSound(0);
}

void CowBase::calcMovement() {
  calcPos();
  calcFloor();
  calcOrientation();
  if (mJumpFrame != -1) {
    mJumpFrame++;
    calcJump();
  }
}

KartReaction CowBase::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                  ObjectReaction objectReaction, EGG::Vector3f& push) {
  switch (objectReaction) {
  case OBJECT_REACTION_NONE:
    if (kart->getSpeedRatioCapped() < 0.5f) {
      kartReaction = KART_REACTION_WALL_ALL_SPEED;
    }
    break;
  case OBJECT_REACTION_3:
    if (mJumpFrame == -1) {
      fn_1_800C4(kart, false);
      startJump();
    }
    break;
  case OBJECT_REACTION_5:
    if (mJumpFrame == -1) {
      fn_1_800C4(kart, false);
      startJump();
    }
    break;
  }
  return kartReaction;
}

ItemReaction CowBase::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                                      EGG::Vector3f& itemSpeed) {
  switch (objectReaction) {
  case OBJECT_REACTION_3:
    if (mJumpFrame == -1) {
      startJump();
    }
    break;
  case OBJECT_REACTION_4:
    if (mJumpFrame == -1) {
      startJump();
    }
    break;
  case OBJECT_REACTION_5:
    if (mJumpFrame == -1) {
      startJump();
    }
    break;
  case OBJECT_REACTION_6:
    if (mJumpFrame == -1) {
      startJump();
    }
    break;
  }
  return itemReaction;
}

void CowBase::updateModelMatrix() {
  if (mJumpFrame == -1) {
    Object::updateModelMatrix();
  } else {
    setJumpMatrix();
  }
}

void CowBase::calcPos() {
  EGG::Vector3f accel = Vec3_scale(mForward, mAccel);
  EGG::Vector3f turnAccel = Vec3_scale(VEC3_sub(mForward, mLastForward), mSpeed);
  mVelocity += VEC3_sub(Vec3_add(Vec3_add(accel, turnAccel), mFloorForce), EGG::Vector3f(0.0f, sCowGravity, 0.0f));
  mSpeed = EGG::Math<f32>::sqrt(mVelocity.x * mVelocity.x + mVelocity.z * mVelocity.z);
  EGG::Vector3f forward = mForward;
  forward.y = 0.0f;
  EGG::Vector3f velocity = mVelocity;
  velocity.y = 0.0f;
  if (forward.dot(velocity) < 0.0f) {
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mSpeed = 0.0f;
  }
  setPosition(Vec3_add(mPosition, mVelocity));
  mAccel = 0.0f;
}

static inline bool hasFloor(const Field::ColInfo& colInfo) { return colInfo.floorDist > -FLT_MIN; }

void CowBase::calcFloor() {
  EGG::Vector3f offset(0.0f, 50.0f, 0.0f);
  Field::ColInfo colInfo;
  if (Field::CourseModel::spInstance->checkSphereFull(Vec3_add(mPosition, offset), VEC_INFINITY, 0x64ebdfff, &colInfo,
                                                      lbl_1_rodata_16FAC, 50.0f, 0)) {
    setPosition(Vec3_add(mPosition, colInfo.tangentOff));
    if (hasFloor(colInfo)) {
      mFloorNormal = colInfo.floorNrm;
    }
    mVelocity.y = 0.0f;
    mFloorForce = EGG::Vector3f(0.0f, sCowGravity, 0.0f);
  } else {
    mFloorForce.setZero();
  }
}

void CowBase::calcOrientation() {
  calcForward(mTurnRate);
  calcUp(sCowUpRate);
  setUpAndForward(mUp, mForward);
}

void CowBase::startJump() {
  mJumpFrame = 0;
  mJumpHeight = 0.0f;
  disableCollision();
  mModel->getAnmDirector()->play(ANM_SURPRISE, 0.0f, 1.0f);
  startSound(0x293);
}

void CowBase::calcJump() {
  mJumpHeight = calcParabola__7ObjectsFUlff(sCowJumpSpeed, mJumpFrame, sCowJumpGravity);
  EGG::Vector3f offset(0.0f, 50.0f, 0.0f);
  EGG::Vector3f position = Vec3_add(mPosition, Vec3_scale(RKSystem_ey, mJumpHeight));
  bool hasLanded = false;
  if (mJumpFrame > 5) {
    if (checkSpherePartial__Q25Field11CourseModelFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUlfUl(
            Field::CourseModel::spInstance, Vec3_add(position, offset), VEC_INFINITY, 50.0f, 0x64ebdfff, gColInfo,
            lbl_1_rodata_16FAC, 0)) {
      hasLanded = true;
    }
  }
  if (hasLanded) {
    mJumpFrame = -1;
    enableCollision();
  }
}

void CowBase::setJumpMatrix() {
  updateMatrix();
  EGG::Matrix34f mtx = mTransform;
  EGG::Vector3f offset = Vec3_scale(RKSystem_ey, mJumpHeight);
  setColumn(mtx, 3, Vec3_add(mPosition, offset));
  mModel->setMtx(mtx);
}

f32 CowBase::setTarget(const EGG::Vector3f& target) {
  mTargetPos = target;
  EGG::Vector3f direction = VEC3_sub(mTargetPos, mPosition);
  f32 distance = direction.normalise();
  EGG::Vector3f farTarget = Vec3_add(mTargetPos, Vec3_scale(direction, 1000.0f));
  EGG::Vector3f targetDir = VEC3_sub(farTarget, mPosition);
  targetDir.normalise2();
  mTargetDir = targetDir;
  return distance;
}

static inline bool isTooShort(const EGG::Vector3f& v) { return v.squaredLength() <= FLT_EPSILON; }

void CowBase::calcForward(f32 rate) {
  copy(mLastForward, mForward);
  copy(mForward, interpolateCowDirection(mForward, mTargetDir, rate));
  if (isTooShort(mForward)) {
    mForward.set(0.0f, 0.0f, 1.0f);
  } else {
    mForward.normalise2();
  }
}

EGG::Vector3f interpolateCowDirection(const EGG::Vector3f& from, const EGG::Vector3f& to, f32 ratio) {
  EGG::Vector3f difference = VEC3_sub(to, from);
  EGG::Vector3f offset = Vec3_scale(difference, ratio);
  const EGG::Vector3f& result = Vec3_add(from, offset);
  return result;
}

void CowBase::calcUp(f32 rate) {
  copy(mUp, interpolateCowDirection(mUp, mFloorNormal, rate));
  if (isTooShort(mUp)) {
    mUp.set(0.0f, 1.0f, 0.0f);
  } else {
    mUp.normalise2();
  }
}

CowLeader::CowLeader(const System::MapdataGeoObj& gobj, const char* debugName) : CowBase(gobj, debugName) {
  initStates(this, sEntries);
}

CowLeader::~CowLeader() {}

void CowLeader::onStart() {
  CowBase::setup();
  mRail->init(0, 0.0f);
  setPosition(mRail->mCurPos);
  setTarget(Vec3_add(mRail->mCurPos, Vec3_scale(mRail->mCurTangentDir, 10.0f)));
  mRail->setSpeed(mGobj->getSetting(1));
  mRailSpeed = 0.0f;
  mIsStopping = false;
  mEatState = EAT_START;
  mEatFrames = 0;
  mEatStartFrame = 0;
  mTurnRate = 1.0f;
  mNextState = 2;
  linkSound(0);
}

void CowLeader::update() {
  u32 timer = System::RaceManager::spInstance->timer;
  const u32& frame = timer;
  if (frame < mStartFrame - 60) {
    blendAnimation(ANM_EAT);
    changeAnimation(ANM_EAT);
  } else if (frame >= mStartFrame - 60 && frame < mStartFrame) {
    blendAnimation(ANM_EAT_END);
    changeAnimation(ANM_EAT_END);
  } else {
    calcState();
  }
  calcMovement();
}

void CowLeader::enterWait() {
  setTarget(Vec3_add(mRail->mCurPos, Vec3_scale(mRail->mCurTangentDir, 10.0f)));
  blendAnimation(ANM_WAIT);
}

void CowLeader::calcWait() {
  if (mStateFrames > mRail->getCurPoint().settings[0]) {
    mNextState = 2;
  }
  changeAnimation(ANM_WAIT);
}

void CowLeader::enterEat() {
  mEatState = EAT_START;
  u16 extraFrames = System::RaceManager::spInstance->random1->nextU32(120);
  mEatFrames = extraFrames + 120;
  blendAnimation(ANM_EAT_START);
}

void CowLeader::calcEat() {
  switch (mEatState) {
  case EAT_START:
    changeAnimation(ANM_EAT_START);
    if (mStateFrames == 40) {
      mEatState = EAT_LOOP;
      mEatStartFrame = mStateFrames;
      blendAnimation(ANM_EAT);
    }
    break;
  case EAT_LOOP:
    changeAnimation(ANM_EAT);
    if (mStateFrames > mEatFrames + mEatStartFrame) {
      mEatState = EAT_END;
      blendAnimation(ANM_EAT_END);
    }
    break;
  case EAT_END:
    changeAnimation(ANM_EAT_END);
    if (mEatFrames + 100 == mStateFrames) {
      mNextState = 2;
    }
    break;
  }
}

void CowLeader::enterWalk() {
  blendAnimation(ANM_WALK);
  mIsStopping = false;
}

void CowLeader::calcWalk() {
  if (!mIsStopping) {
    if (mRailSpeed < sCowRailMaxSpeed) {
      mRailSpeed += sCowRailAccel;
    } else {
      mRailSpeed = sCowRailMaxSpeed;
    }
  } else {
    mRailSpeed -= sCowRailAccel;
    if (mRailSpeed < 0.0f) {
      mRailSpeed = 0.0f;
      if (mRail->getCurPoint().settings[1] == 0) {
        mNextState = 0;
      } else {
        mNextState = 1;
      }
    }
  }
  mRail->setSpeed(mRailSpeed);
  if (mRail->calc() == Field::RailInterpolator::STATUS_SEGMENT_END) {
    const Field::RailPoint& point = mRail->getCurPoint();
    if (point.settings[0] != 0 || point.settings[1] != 0) {
      mIsStopping = true;
    }
  }
  setPosition(VEC3_sub(mRail->mCurPos, Vec3_scale(RKSystem_ey, 10.0f)));
  setTarget(Vec3_add(mRail->mCurPos, Vec3_scale(mRail->mCurTangentDir, 10.0f)));
  changeAnimation(ANM_WALK);
  f32 rate = 0.3f * mRailSpeed;
  getAnm(this, ANM_TYPE_CHR)->setUpdateRate(rate);
  if (mStateFrames % 100 == 0) {
    startSoundLimited(0x28f, 0.0f);
  }
}

void CowLeader::calcFloor() {
  mVelocity.y = 0.0f;
  mFloorForce.y = sCowGravity;
  EGG::Vector3f normal;
  mRail->getFloorNrm(mRail->getNextPointIdx(), normal);
  mFloorNormal = normal;
}

void drawCowDebug() {}

CowVassal::CowVassal(const System::MapdataGeoObj& gobj, const char* debugName, const EGG::Vector3f& offset, f32 yaw)
    : CowBase(gobj, debugName), mOffset(offset) {
  setPosition(Vec3_add(mPosition, mOffset));
  setRotationY(yaw);
  initStates(this, sEntries);
}

CowVassal::~CowVassal() {}

void CowVassal::onStart() {
  CowBase::setup();
  setPosition(Vec3_add(mPosition, mOffset));
  EGG::Vector3f forward = mOffset;
  forward.normalise2();
  setUpAndForward(RKSystem_ey, forward);
  mNextState = 0;
  enterWait();
  mWaitFrames = 0;
  _164.setZero();
  _170.setZero();
  mIsStopping = false;
  mFollowRailT = 0.0f;
  linkSound(0);
}

void CowVassal::update() {
  if (System::RaceManager::spInstance->timer < mStartFrame) {
    calcWait();
    changeAnimation(ANM_WAIT);
    setTarget(Vec3_add(mPosition, Vec3_scale(mOffset, 2.0f)));
  } else {
    calcState();
  }
  calcMovement();
}

void CowVassal::enterWait() {
  u16 extraFrames = System::RaceManager::spInstance->random1->nextU32(60);
  mWaitFrames = extraFrames + 100;
  f32 followRailT = System::RaceManager::spInstance->random1->nextF32(0.8f);
  mFollowRailT = 0.2f + followRailT;
  blendAnimation(ANM_WAIT);
}

void CowVassal::calcWait() {
  if (mStateFrames > mWaitFrames) {
    mNextState = 1;
    _160 = true;
  }
  changeAnimation(ANM_WAIT);
  if (mLeaderRail->getSegmentT() > mFollowRailT) {
    mNextState = 2;
  }
}

void CowVassal::enterRoam() {
  mIsStopping = false;
  f32 speed = System::RaceManager::spInstance->random1->nextF32(sCowTopSpeedMax - sCowTopSpeedMin);
  mTopSpeed = sCowTopSpeedMin + speed;
  f32 angle = 0.34906584f;
  angle += System::RaceManager::spInstance->random1->nextF32(angle);
  EGG::Vector3f direction;
  if (crossXZ__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRCQ23EGG8Vector3f(mPosition, mLeaderRail->getCurPoint().pos, mLeaderRail->mCurPos) > 0.0f) {
    rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(mForward, direction, -angle);
  } else {
    rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(mForward, direction, angle);
  }
  direction.y = 0.0f;
  direction.normalise2();
  f32 distance = System::RaceManager::spInstance->random1->nextF32(300.0f);
  distance = 400.0f + distance;
  setTarget(Vec3_add(mPosition, Vec3_scale(direction, distance)));
  blendAnimation(ANM_WALK);
}

void CowVassal::calcRoam() {
  if (!mIsStopping) {
    if (mSpeed < mTopSpeed) {
      mAccel = sCowWalkAccel;
    }
  } else {
    f32 speed = mSpeed;
    mAccel = -sCowWalkAccel;
    if (speed == 0.0f) {
      mNextState = 0;
    }
  }
  EGG::Vector3f difference = VEC3_sub(mTargetPos, mPosition);
  if (difference.x * difference.x + difference.z * difference.z < sCowStopDistance * sCowStopDistance) {
    mIsStopping = true;
  }
  if (mLeaderRail->getSegmentT() > mFollowRailT) {
    mNextState = 2;
  }
  changeAnimation(ANM_WALK);
  f32 speed = mSpeed;
  f32 rate = 0.3f * speed;
  getAnm(this, ANM_TYPE_CHR)->setUpdateRate(rate);
  if (mStateFrames % 100 == 0) {
    startSoundLimited(0x28f, 0.0f);
  }
}

void CowVassal::enterFollow() {
  mIsStopping = false;
  f32 speed = System::RaceManager::spInstance->random1->nextF32(sCowTopSpeedMax - sCowTopSpeedMin);
  mTopSpeed = sCowTopSpeedMin + speed;
  mTurnRate = 0.01f;
  blendAnimation(ANM_WALK);
}

void CowVassal::calcFollow() {
  f32 distance = 0.0f;
  if (!mIsStopping) {
    distance = setTarget(Vec3_add(mLeaderRail->mCurPos, mOffset));
    if (mSpeed < mTopSpeed) {
      mTurnRate = 0.05f;
      mAccel = sCowWalkAccel;
    }
  } else {
    f32 speed = mSpeed;
    mAccel = -sCowWalkAccel;
    if (speed == 0.0f) {
      mTurnRate = 0.05f;
      mNextState = 0;
    }
  }
  if (distance < sCowStopDistance) {
    mIsStopping = true;
  }
  changeAnimation(ANM_WALK);
  f32 speed = mSpeed;
  f32 rate = 0.3f * speed;
  getAnm(this, ANM_TYPE_CHR)->setUpdateRate(rate);
  if (mStateFrames % 100 == 0) {
    startSoundLimited(0x28f, 0.0f);
  }
}

ObjCow::ObjCow(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "\x8b\x8d\x82\xcc\x8c\x51\x82\xea"), mVassalCount(gobj.getSetting(0)) {
  mLeader = new CowLeader(gobj, "\x90\x65\x8b\x8d");
  mLeader->init();
  mVassals = new CowVassal*[mVassalCount];
  for (u8 i = 0; i < mVassalCount; i++) {
    f32 angle = 6.2831855f / mVassalCount * i;
    EGG::Vector3f offset = Vec3_fromScale(EGG::Vector3f(nw4r::math::CosFIdx(40.743664f * angle), 0.0f, nw4r::math::SinFIdx(40.743664f * angle)), 600.0f);
    mVassals[i] = new CowVassal(gobj, "\x8e\x71\x8b\x8d", offset, angle);
    mVassals[i]->init();
  }
  Field::RailManager::sInstance->getRail(mGobj->getPathId())->checkSphereFull();
}

ObjCow::~ObjCow() {}

void ObjCow::onStart() {
  for (u8 i = 0; i < mVassalCount; i++) {
    mVassals[i]->mLeaderRail = mLeader->mRail;
  }
}

static inline bool isFartherThan(const EGG::Vector3f& a, const EGG::Vector3f& b, f32 distance) {
  f32 x = a.x - b.x;
  f32 y = a.y - b.y;
  f32 z = a.z - b.z;
  return x * x + y * y + z * z > distance * distance;
}

void ObjCow::update() {
  separateCows();
  for (u8 i = 0; i < mVassalCount; i++) {
    if (isFartherThan(mVassals[i]->mPosition, mLeader->mPosition, 4000.0f)) {
      mVassals[i]->mNextState = 2;
    }
  }
}

void ObjCow::separateCows() {
  for (int i = 0; i < mVassalCount - 1; i++) {
    for (int j = i + 1; j < mVassalCount; j++) {
      EGG::Vector3f difference = VEC3_sub(mVassals[j]->mPosition, mVassals[i]->mPosition);
      f32 distance = difference.normalise();
      if (distance < 400.0f) {
        EGG::Vector3f push = Vec3_scale(difference, 400.0f - distance);
        mVassals[j]->setPosition(Vec3_add(mVassals[j]->mPosition, Vec3_scale(push, 1.5f)));
        mVassals[i]->setPosition(VEC3_sub(mVassals[i]->mPosition, Vec3_scale(push, 1.5f)));
      }
    }
  }
  for (int i = 0; i < mVassalCount; i++) {
    EGG::Vector3f difference = VEC3_sub(mLeader->mPosition, mVassals[i]->mPosition);
    f32 distance = difference.normalise();
    if (distance < 400.0f) {
      EGG::Vector3f push = Vec3_scale(difference, 400.0f - distance);
      mVassals[i]->setPosition(VEC3_sub(mVassals[i]->mPosition, Vec3_scale(push, 1.5f)));
    }
  }
}
