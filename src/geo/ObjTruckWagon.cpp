// Mine carts on Wario's Gold Mine.
// Class layouts adapted from Pulsar (MIT, Copyright (c) 2023 MelgMKW)
#define VEC2_DTOR_INLINE
#define EGG_VECTOR3F_DESTRUCTOR
#include "field/CourseModel.hpp"
#include "field/Rail.hpp"
#include "field/RailManager.hpp"
#include "geo/ObjectCollidable.hpp"
#include "geo/obj/EffectUtil.hpp"
#include "geo/obj/ObjectUtil.hpp"
#include "geo/obj/StatePtmfTrigger.hpp"
#include "item/ItemObj.hpp"
#include "model/AnmDirector.hpp"
#include "model/ModelDirector.hpp"

extern "C" {
extern const EGG::Vector3f lbl_802A4148;
extern EGG::Vector3f VEC_INFINITY;
extern u32* lbl_1_rodata_16FAC;
void makeT__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(EGG::Matrix34f& mtx, const EGG::Vector3f& t);
}

inline EGG::Vector2f::~Vector2f() {}
inline EGG::Vector3f::~Vector3f() {}

static inline f32 toRadians(f32 degrees) {
  f32 r = degrees;
  r *= 0.017453292f;
  return r;
}

static inline f32 cosRad(f32 angle) { return nw4r::math::CosFIdx(40.743664f * angle); }
static inline f32 sinRad(f32 angle) { return nw4r::math::SinFIdx(40.743664f * angle); }

static inline f32 cross2D(const EGG::Vector2f& p0, const EGG::Vector2f& p1, const EGG::Vector2f& p2) {
  return (p1.x - p0.x) * (p2.y - p0.y) - (p2.x - p0.x) * (p1.y - p0.y);
}

static inline f32 length2D(const EGG::Vector2f& v) { return EGG::Math<f32>::sqrt(v.x * v.x + v.y * v.y); }

static inline bool hasFloor(const Field::ColInfo& colInfo) { return colInfo.floorDist > -FLT_MIN; }

static nw4r::math::VEC3 interpolateVec3(const EGG::Vector3f& from, const EGG::Vector3f& to, f32 rate) NEVER_INLINE;

// Tuning data (.data: 0x808C67E8..0x808C6840)
#pragma force_active on
static f32 sFallGravity = 2.0f;
static f32 sPendulumGravity = 3.9f;
static f32 sUnused08 = 2.0f;
static f32 sSphereRadius = 50.0f;
static f32 sSphereOffsetY = 50.0f;
static f32 sPivotHeight = 710.0f;
static f32 sPendulumLength = 1300.0f;
static f32 sUnused1c = 160.0f;
static f32 sUnused20 = 30.0f;
static f32 sUnused24 = 1.0f;
static f32 sUnused28 = 10.0f;
static f32 sHitSwayImpulse = 15.0f;
static f32 sSwayRestore = 0.5f;
static f32 sSwayDamping = 0.996f;
static f32 sCollisionOffsetY = 100.0f;
static f32 sUnused3c = 2000.0f;
static f32 sShadowLiftScale = 20.0f;
static f32 sLodDistance = 8000.0f;
static f32 sJumpSpeed = 90.0f;
static f32 sJumpGravity = 3.0f;
static f32 sMinSpeedRatio = 0.5f;
#pragma force_active reset

class TruckWagonDeco : public ObjectCollidable {
public:
  TruckWagonDeco(const System::MapdataGeoObj& gobj, const char* debugName) : ObjectCollidable(gobj, debugName) {}
  ~TruckWagonDeco() override {}

  void onStart() override;
  void update() override;

  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void drawDebug() override {}
  const char* getSubFileName() const override { return "TruckWagon_LOD"; }
  const char* getName() const override { return "TruckWagon_LOD"; }
  void loadShadow() override {}
  void loadCollision() override {}

  virtual void setActive(bool active);        // 0xec
  virtual void appear();                      // 0xf0
  virtual void disappear();                   // 0xf4
  virtual void initRail(s32 idx);             // 0xf8
  virtual ModelDirectorPair* getLodModelPair() { return nullptr; } // 0xfc

  bool mActive; // 0xb0
};
static_assert(sizeof(TruckWagonDeco) == 0xb4);

class TruckWagonLod : public ObjectCollidable {
public:
  explicit TruckWagonLod(const System::MapdataGeoObj& gobj)
      : ObjectCollidable(gobj, "\x83\x67\x83\x8d\x83\x62\x83\x52" "LOD") {}
  ~TruckWagonLod() override {}

  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void loadRoute() override {}
  void loadCollision() override {}
  const char* getSubFileName() const override { return "TruckWagon_LOD"; }
  const char* getName() const override { return "TruckWagon_LOD"; }
  void loadAnimations() override;
  virtual u32 getAnimationCount() { return 3; }
  virtual void appear() {
    onStart();
    mActive = true;
    setVisible(true);
  }
  virtual void disappear() {
    onStart();
    mActive = false;
    setVisible(false);
  }

  bool mActive; // 0xb0
};
static_assert(sizeof(TruckWagonLod) == 0xb4);

class TruckWagonMain : public TruckWagonDeco, public StatePtmfTrigger<TruckWagonMain> {
public:
  explicit TruckWagonMain(const System::MapdataGeoObj& gobj);
  ~TruckWagonMain() override;

  void onStart() override;
  void drawDebug() override;
  void update() override;
  void updateShadow() override;
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                           ObjectReaction objectReaction, EGG::Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                               EGG::Vector3f& itemSpeed) override;

  void setActive(bool active) override;
  void disappear() override;
  void initRail(s32 idx) override;

  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void updateCollision() override {
    if (!getCollision()) {
      return;
    }
    if (!mActive) {
      return;
    }
    EGG::Vector3f offset(0.0f, sCollisionOffsetY, 0.0f);
    if (mCurrentState == 1) {
      offset = EGG::Vector3f(0.0f, 500.0f, 0.0f);
    }
    EGG::Matrix34f trans;
    trans.makeZero();
    makeT__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(trans, offset);
    EGG::Matrix34f mtx;
    getTransform().multiplyTo(trans, mtx);
    getCollision()->transform(mtx, mScale, mVel);
  }
  const char* getSubFileName() const override { return "TruckWagon"; }
  const char* getName() const override { return "TruckWagon"; }
  void loadShadow() override { Object::loadShadow(); }
  void loadCollision() override { ObjectCollidable::loadCollision(); }
  void loadAnimations() override;
  virtual u32 getAnimationCount() { return 4; }
  void appear() override {
    initRail(0);
    setActive(true);
    initEntity(0.0f);
  }
  ModelDirectorPair* getLodModelPair() override { return mLodModelPair; }

  void playState3();
  void calcState0();
  void playState2();
  void calcState1();
  void playState1();
  void calcState2();
  void startTimer();
  void calcJump();
  void syncRailState();
  void calcRail();
  void syncChildTransform();

  inline void setPositionX(f32 x) {
    mDirtyFlags |= DIRTY_POSITION;
    mPosition.x = x;
  }
  inline void setPositionZ(f32 z) {
    mDirtyFlags |= DIRTY_POSITION;
    mPosition.z = z;
  }
  inline void subPositionY(f32 offset) { setPositionY(getPositionY() - offset); }
  inline bool checkFloorSphere(const EGG::Vector3f& pos, Field::ColInfo* colInfo) {
    f32 radius = sSphereRadius;
    return Field::CourseModel::spInstance->checkSphereFull(
        pos, VEC_INFINITY, 0x20e80fff, colInfo, lbl_1_rodata_16FAC, radius, 0);
  }

  inline void startJumpInline() {
    disableCollision();
    mJumpFrame = 0;
    mJumpAngle = 0.0f;
    mJumpDuration = 2.0f * sJumpSpeed / sJumpGravity;
    mJumpSpin = 420.0f / mJumpDuration;
    mJumpUp = mUp;
    mJumpBaseHeight = getPositionY();
    mJumpBounced = false;
  }

  static Entry sStates[4];

  TruckWagonLod* mChild;           // 0xd4
  ModelDirectorPair* mLodModelPair;// 0xd8
  EGG::Effect* mEffect;            // 0xdc
  EGG::Vector3f mVel;              // 0xe0
  f32 mRailSpeed;                  // 0xec
  EGG::Vector3f mPrevVel;          // 0xf0
  f32 mFC;                         // 0xfc
  EGG::Vector3f mUp;               // 0x100
  EGG::Vector3f mForward;          // 0x10c
  u8 _118[4];                      // 0x118
  f32 mPendulumAngle;              // 0x11c
  f32 mPendulumVel;                // 0x120
  s32 mJumpFrame;                  // 0x124
  EGG::Vector3f mV128;             // 0x128
  EGG::Vector3f mV134;             // 0x134
  bool mHitSway;                   // 0x140
  f32 mHitSwayVel;                 // 0x144
  bool mB148;                      // 0x148
  f32 mJumpBaseHeight;             // 0x14c
  f32 mJumpAngle;                  // 0x150
  f32 mJumpSpin;                   // 0x154
  f32 mJumpDuration;               // 0x158
  EGG::Vector3f mJumpUp;           // 0x15c
  bool mJumpBounced;               // 0x168
};
static_assert(sizeof(TruckWagonMain) == 0x16c);

class ObjTruckWagon : public ObjectCollidable {
public:
  explicit ObjTruckWagon(const System::MapdataGeoObj& gobj);
  ~ObjTruckWagon() override;

  void onStart() override;
  void drawDebug() override;
  void update() override;

  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE | PROPERTY_DEBUG_DRAW; }
  void loadModels() override {}
  void loadRoute() override {}
  void loadCollision() override {}
  void loadClipInfo() override {}

  TruckWagonDeco** mWagons; // 0xb0
  s32 mSetting1;            // 0xb4
  s32 mSetting2;            // 0xb8
  bool mHasLink;            // 0xbc
  s32 mWagonCount;          // 0xc0
  s32 mTick;                // 0xc4
  s32 mWagonIdx;            // 0xc8
};
static_assert(sizeof(ObjTruckWagon) == 0xcc);

TruckWagonMain::Entry TruckWagonMain::sStates[4] = {
    {0, &TruckWagonMain::playState3, &TruckWagonMain::calcState0},
    {1, &TruckWagonMain::playState2, &TruckWagonMain::calcState1},
    {2, &TruckWagonMain::playState1, &TruckWagonMain::calcState2},
    {3, &TruckWagonMain::startTimer, &TruckWagonMain::calcJump},
};

void TruckWagonDeco::onStart() {
  mRail->init(0, 0.0f);
  setUpVector(mRail->getCurTangentDir());
  setPosition(mRail->getCurPos());
}

inline void TruckWagonLod::loadAnimations() {
  const char* names[3] = {"TruckWagon_run", "TruckWagon_lane", "TruckWagon_change"};
  AnmType types[3] = {ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR};
  linkAnimations(names, types, 3, nullptr);
}

inline void TruckWagonMain::loadAnimations() {
  const char* names[4] = {"TruckWagon_run", "TruckWagon_lane", "TruckWagon_change", "TruckWagon_tire"};
  AnmType types[4] = {ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_TEX_SRT};
  linkAnimations(names, types, 4, nullptr);
}

void TruckWagonDeco::update() {
  if (!mActive) {
    return;
  }
  if (mRail->calc() == Field::RailInterpolator::STATUS_RAIL_END) {
    disappear();
  } else {
    setUpVector(mRail->getCurTangentDir());
    setPosition(mRail->getCurPos());
  }
}

void TruckWagonDeco::disappear() {
  onStart();
  setActive(false);
}

void TruckWagonDeco::setActive(bool active) {
  mActive = active;
  mModel->setVisible(active);
}

TruckWagonMain::TruckWagonMain(const System::MapdataGeoObj& gobj)
    : TruckWagonDeco(gobj, "\x83\x67\x83\x8d\x83\x62\x83\x52\x95\x57\x8f\x80") {
  mChild = new TruckWagonLod(gobj);
  mChild->_99 = true;
  mChild->init();
  initStates(this, sStates);
  mActive = true;
  mClipInfo = mChild->getClipInfo();
  _9a = true;
  mEffect = new EGG::Effect("rk_truck", 0);
}

TruckWagonMain::~TruckWagonMain() {}

void TruckWagonMain::onStart() {
  mLodModelPair = new ModelDirectorPair(mModel, mChild->mModel, sLodDistance);
  linkSound(0);
}

void TruckWagonMain::initRail(s32 idx) {
  mRail->init(idx, 0.0f);
  mRail->enablePerPointVelocities();
  setPosition(mRail->getCurPos());
  mRailSpeed = mRail->getBaseSpeed();
  mVel = Vec3_fromScale(mRail->getCurTangentDir(), mRailSpeed);
  mPrevVel.x = mPrevVel.y = mPrevVel.z = mFC = 0.0f;

  if (mCurrentState != 1) {
    switch (mRail->getCurPoint().settings[1]) {
    case 0:
      mNextState = 0;
      break;
    case 1:
      mNextState = 1;
      break;
    case 2:
      mNextState = 2;
      break;
    }
  }

  mUp = RKSystem_ey;
  mForward = lbl_802A4148;
  mPendulumAngle = 0.0f;
  mPendulumVel = 0.0f;
  mJumpFrame = -1;
  mV128 = RKSystem_ey;
  mV134 = lbl_802A4148;
  mHitSway = false;
  mHitSwayVel = 0.0f;
  mB148 = false;

  mModel->getAnmDirector()->play(3, 0.0f, 1.0f);
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  f32 frame = mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->getFrame();
  mChild->mModel->getAnmDirector()->play(0, frame, 1.0f);
}

void TruckWagonMain::drawDebug() {}

void TruckWagonMain::update() {
  if (!mActive) {
    return;
  }
  switch (mRail->calc()) {
  case Field::RailInterpolator::STATUS_SEGMENT_END:
    if (mCurrentState != 1) {
      switch (mRail->getCurPoint().settings[1]) {
      case 0:
        mNextState = 0;
        break;
      case 1:
        mNextState = 1;
        break;
      case 2:
        mNextState = 2;
        break;
      }
    }
    break;
  case Field::RailInterpolator::STATUS_RAIL_END:
    disappear();
    break;
  }

  mVel.x = mRail->getSpeedPerFrame() * mRail->getCurTangentDir().x;
  mVel.z = mRail->getSpeedPerFrame() * mRail->getCurTangentDir().z;

  if (mJumpFrame == -1) {
    calcState();
  } else {
    calcJump();
  }

  mChild->setTransformAndPosition(getTransform());
  mLodModelPair->setMtx(getTransform());
}

KartReaction TruckWagonMain::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                         ObjectReaction objectReaction, EGG::Vector3f& push) {
  switch (objectReaction) {
  case OBJECT_REACTION_NONE:
    if (kart->getSpeedRatioCapped() < sMinSpeedRatio) {
      kartReaction = KART_REACTION_WALL_ALL_SPEED;
    }
    break;
  case OBJECT_REACTION_3:
    if (mCurrentState == 1) {
      mHitSway = true;
      mHitSwayVel = sHitSwayImpulse;
      return kartReaction;
    }
    if (mJumpFrame == -1) {
      fn_1_800C4(kart, true);
      startJumpInline();
    }
    break;
  case OBJECT_REACTION_5:
    if (mCurrentState == 1) {
      mHitSway = true;
      mHitSwayVel = sHitSwayImpulse;
      return kartReaction;
    }
    if (mJumpFrame == -1) {
      fn_1_800C4(kart, true);
      startJumpInline();
    }
    break;
  }
  return kartReaction;
}

ItemReaction TruckWagonMain::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction,
                                             ObjectReaction objectReaction, EGG::Vector3f& itemSpeed) {
  switch (objectReaction) {
  case OBJECT_REACTION_3:
    if (mCurrentState == 1) {
      mHitSway = true;
      mHitSwayVel = sHitSwayImpulse;
      return itemReaction;
    }
    if (mJumpFrame == -1) {
      startJumpInline();
      if (item && (item->mFlags7c & 0x40)) {
        startNewSoundLimited(0x276, 0.0f);
      }
    }
    break;
  case OBJECT_REACTION_4:
    if (mCurrentState == 1) {
      mHitSway = true;
      mHitSwayVel = sHitSwayImpulse;
      return itemReaction;
    }
    if (mJumpFrame == -1) {
      startJumpInline();
    }
    break;
  case OBJECT_REACTION_5:
    if (mCurrentState == 1) {
      mHitSway = true;
      mHitSwayVel = sHitSwayImpulse;
      return itemReaction;
    }
    if (mJumpFrame == -1) {
      startJumpInline();
    }
    break;
  case OBJECT_REACTION_6:
    if (mCurrentState == 1) {
      mHitSway = true;
      mHitSwayVel = sHitSwayImpulse;
      return itemReaction;
    }
    if (mJumpFrame == -1) {
      startJumpInline();
    }
    break;
  }
  return itemReaction;
}

void TruckWagonMain::updateShadow() {
  if (mShadowModel && mActive && mCurrentState == 1) {
    EGG::Matrix34f mtx;
    EGG::Vector3f right = VEC3_fromCross(RKSystem_ey, mForward);
    setColumn(mtx, 0, right);
    setColumn(mtx, 1, RKSystem_ey);
    setColumn(mtx, 2, mForward);
    setColumn(mtx, 3, VEC3_sub(mPosition, EGG::Vector3f(0.0f, 100.0f * sShadowLiftScale, 0.0f)));
    mtx.mtx[1][0] *= sShadowLiftScale;
    mtx.mtx[1][1] *= sShadowLiftScale;
    mtx.mtx[1][2] *= sShadowLiftScale;
    mShadowModel->setMtx(mtx);
  } else {
    EGG::Matrix34f mtx;
    EGG::Vector3f right = VEC3_fromCross(RKSystem_ey, mForward);
    setColumn(mtx, 0, right);
    setColumn(mtx, 1, RKSystem_ey);
    setColumn(mtx, 2, mForward);
    setColumn(mtx, 3, mPosition);
    mShadowModel->setMtx(mtx);
  }
}

void TruckWagonMain::playState3() {
  mModel->getAnmDirector()->play(3, 0.0f, 1.0f);
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  f32 frame = mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->getFrame();
  mChild->mModel->getAnmDirector()->play(0, frame, 1.0f);
}

void TruckWagonMain::calcState0() {
  if (mRail->getCurPointIdx() != 3) {
    setPosition(mRail->getCurPos());
    EGG::Vector3f floorNrm;
    mRail->getFloorNrm(mRail->getNextPointIdx(), floorNrm);
    EGG::Vector3f forward;
    forward = mRail->getCurTangentDir();
    assign(mUp, interpolateVec3(mUp, floorNrm, 0.1f));
    assign(mForward, interpolateVec3(mForward, forward, 0.1f));
    mUp.normalise2();
    mForward.normalise2();
    setUpAndForward(mUp, mForward);
    holdSoundLimited(0x2bc, 0.0f);
  } else {
    setPositionX(mRail->getCurPos().x);
    setPositionZ(mRail->getCurPos().z);
    subPositionY(15.0f);
    Field::ColInfo colInfo;
    EGG::Vector3f targetUp = mUp;
    EGG::Vector3f targetFwd = mForward;
    if (checkFloorSphere(Vec3_add(mPosition, EGG::Vector3f(0.0f, sSphereOffsetY, 0.0f)), &colInfo)) {
      if (mRail->getSegmentT() > 0.5f && mVel.y < 0.0f) {
        startSoundLimited(0x2be, 0.0f);
        if (!isHiddenOnAllScreens(this)) {
          mEffect->create();
        }
      } else {
        holdSoundLimited(0x2bc, 0.0f);
      }
      mVel.y = 0.0f;
      setPosition(Vec3_add(mPosition, colInfo.tangentOff));
      if (hasFloor(colInfo)) {
        targetUp = colInfo.floorNrm;
      }
      targetFwd = mRail->getCurTangentDir();
    } else {
      mVel.y -= sFallGravity;
      setPositionY(mVel.y + getPositionY());
    }
    assign(mUp, interpolateVec3(mUp, targetUp, 0.1f));
    assign(mForward, interpolateVec3(mForward, targetFwd, 0.1f));
    mUp.normalise2();
    mForward.normalise2();
    setUpAndForward(mUp, mForward);
  }

  if (mEffect->isAlive()) {
    mEffect->setMtx(&getTransform());
    mEffect->calc();
  }
}

static nw4r::math::VEC3 interpolateVec3(const EGG::Vector3f& from, const EGG::Vector3f& to, f32 rate) {
  EGG::Vector3f delta = VEC3_sub(to, from);
  EGG::Vector3f scaled = Vec3_scale(delta, rate);
  return Vec3_add(from, scaled);
}

void TruckWagonMain::playState2() {
  mModel->getAnmDirector()->play(2, 0.0f, 1.0f);
  f32 frame = mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->getFrame();
  mChild->mModel->getAnmDirector()->play(2, frame, 1.0f);
  startSoundLimited(0x2c2, 0.0f);
}

void TruckWagonMain::calcState1() {
  EGG::Vector2f prevVel(mPrevVel.x, mPrevVel.z);
  EGG::Vector2f curVel(mVel.x, mVel.z);
  EGG::Vector2f accel = curVel - prevVel;
  EGG::Vector2f origin(0.0f, 0.0f);
  f32 force;
  if (cross2D(origin, curVel, prevVel) > 0.0f) {
    force = -length2D(accel) * cosRad(mPendulumAngle);
  } else {
    force = length2D(accel) * cosRad(mPendulumAngle);
  }
  f32 s = sinRad(mPendulumAngle);
  mPendulumVel += (force + (-sPendulumGravity) * s) / sPendulumLength;
  mPendulumVel *= 0.998f;
  if (!mHitSway) {
    mPendulumAngle += mPendulumVel;
  } else {
    mHitSwayVel -= sSwayRestore * sinRad(mPendulumAngle);
    mHitSwayVel *= sSwayDamping;
    mPendulumAngle += toRadians(mHitSwayVel);
  }
  EGG::Vector3f forward = mRail->getCurTangentDir();
  forward.y = 0.0f;
  forward.normalise2();
  EGG::Matrix34f rot;
  rot.setAxisRotation(forward, mPendulumAngle);
  rot.setBase(3, lbl_802A4100);
  EGG::Vector3f up = rot.multVector(RKSystem_ey);
  if (!mHitSway) {
    assign(mUp, interpolateVec3(mUp, up, 0.1f));
    assign(mForward, interpolateVec3(mForward, forward, 0.1f));
  } else {
    mUp = up;
    mForward = forward;
  }
  mForward.y = 0.0f;
  mUp.normalise2();
  mForward.normalise2();
  EGG::Vector3f right = VEC3_fromCross(mUp, mForward);
  right.normalise2();
  EGG::Matrix34f mtx;
  setColumn(mtx, 0, right);
  setColumn(mtx, 1, mUp);
  setColumn(mtx, 2, mForward);
  setColumn(mtx, 3, lbl_802A4100);
  setTransform(mtx);
  EGG::Vector3f pivot(0.0f, sPivotHeight, 0.0f);
  EGG::Vector3f offset = mtx.multVector(pivot);
  setPosition(VEC3_sub(Vec3_add(mRail->getCurPos(), pivot), offset));
  mPrevVel = mVel;
  holdSoundLimited(0x2bd, 0.0f);
}

void TruckWagonMain::playState1() {
  mModel->getAnmDirector()->play(1, 0.0f, 1.0f);
  f32 frame = mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->getFrame();
  mChild->mModel->getAnmDirector()->play(1, frame, 1.0f);
  startSoundLimited(0x2c1, 0.0f);
}

void TruckWagonMain::calcState2() { calcState0(); }

void TruckWagonMain::startTimer() { startJumpInline(); }

void TruckWagonMain::calcJump() {
  f32 height;
  if (!mJumpBounced) {
    height = calcParabola__7ObjectsFUlff(sJumpSpeed, mJumpFrame, sJumpGravity);
    mJumpAngle = mJumpSpin * mJumpFrame;
  } else {
    height = calcParabola__7ObjectsFUlff(0.6f * sJumpSpeed, mJumpFrame - mJumpDuration, sJumpGravity);
    mJumpAngle -= 60.0f / (0.6f * mJumpDuration);
  }
  if (mJumpBaseHeight + height < mRail->getCurPos().y && mJumpFrame > 5 && !mJumpBounced) {
    mJumpBaseHeight = mRail->getCurPos().y;
    mJumpBounced = true;
    mJumpDuration = mJumpFrame;
    height = 0.0f;
    startNewSoundLimited(0x2bf, 0.0f);
  } else if (mJumpBaseHeight + height < mRail->getCurPos().y && mJumpFrame > 1.0f + mJumpDuration && mJumpBounced) {
    mJumpFrame = -1;
    enableCollision();
    mUp = getColumn__5FieldFRCQ23EGG9Matrix34fi(getTransform(), 1);
    startNewSoundLimited(0x2be, 0.0f);
    return;
  }
  f32 x = mRail->getCurPos().x;
  f32 y = mJumpBaseHeight + height;
  mDirtyFlags |= DIRTY_POSITION;
  mPosition.x = x;
  mPosition.z = mRail->getCurPos().z;
  setPositionY(y);
  EGG::Vector3f forward = mRail->getCurTangentDir();
  forward.y = 0.0f;
  forward.normalise2();
  EGG::Vector3f unusedRight = VEC3_fromCross(RKSystem_ey, forward);
  assign(mForward, interpolateVec3(mForward, forward, 0.1f));
  EGG::Matrix34f mtx;
  mtx.makeIdentity();
  makeForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRQ23EGG9Matrix34f(mForward, mtx);
  EGG::Matrix34f rot;
  rot.makeRT(EGG::Vector3f(toRadians(mJumpAngle), 0.0f, 0.0f), lbl_802A4100);
  mtx.multiplyTo(rot, mtx);
  setTransform(mtx);
  EGG::Matrix34f rotOnly = getTransform();
  rotOnly.setBase(3, lbl_802A4100);
  EGG::Vector3f center(0.0f, 200.0f, 0.0f);
  EGG::Vector3f rotated = rotOnly.multVector(center);
  setPosition(VEC3_sub(Vec3_add(mPosition, center), rotated));
  mJumpFrame++;
}

void TruckWagonMain::syncRailState() {
  if (mCurrentState == 1) {
    return;
  }
  switch (mRail->getCurPoint().settings[1]) {
  case 0:
    mNextState = 0;
    break;
  case 1:
    mNextState = 1;
    break;
  case 2:
    mNextState = 2;
    break;
  }
}

void TruckWagonMain::calcRail() {
  switch (mRail->calc()) {
  case Field::RailInterpolator::STATUS_SEGMENT_END:
    if (mCurrentState != 1) {
      switch (mRail->getCurPoint().settings[1]) {
      case 0:
        mNextState = 0;
        break;
      case 1:
        mNextState = 1;
        break;
      case 2:
        mNextState = 2;
        break;
      }
    }
    break;
  case Field::RailInterpolator::STATUS_RAIL_END:
    disappear();
    break;
  }
  mVel.x = mRail->getSpeedPerFrame() * mRail->getCurTangentDir().x;
  mVel.z = mRail->getSpeedPerFrame() * mRail->getCurTangentDir().z;
}

void TruckWagonMain::disappear() {
  initRail(0);
  setActive(false);
  removeEntity();
  mNextState = 0;
}

void TruckWagonMain::syncChildTransform() {
  mChild->setTransformAndPosition(getTransform());
  mLodModelPair->setMtx(getTransform());
}

void TruckWagonMain::setActive(bool active) {
  mActive = active;
  mLodModelPair->setVisible(active);
}

ObjTruckWagon::ObjTruckWagon(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "\x83\x67\x83\x8d\x83\x62\x83\x52" "strat") {
  mSetting1 = gobj.getSetting(1);
  mSetting2 = gobj.getSetting(2);
  mHasLink = gobj.getSetting(3) != 0;
  if (mHasLink) {
    mWagonCount = 3;
  } else {
    mWagonCount = 12;
  }
  mWagons = new TruckWagonDeco*[mWagonCount];
  for (s32 i = 0; i < mWagonCount; i++) {
    if (!mHasLink) {
      mWagons[i] = new TruckWagonMain(gobj);
    } else {
      mWagons[i] = new TruckWagonDeco(gobj, "\x83\x67\x83\x8d\x83\x62\x83\x52" "DEC");
    }
    mWagons[i]->init();
  }
  s16 railIdx = getGobj()->getPathId();
  if (Field::RailManager::sInstance->getRail(railIdx)->getPointCount() > 40) {
    Field::RailManager::sInstance->getRail(railIdx)->checkSphereFull();
  }
}

ObjTruckWagon::~ObjTruckWagon() {}

void ObjTruckWagon::onStart() {
  if (!mHasLink) {
    u16 pointCount = mWagons[0]->mRail->mPointCount;
    for (s32 i = 0; i < mWagonCount; i++) {
      if (mWagons[i]->mActive) {
        mWagons[i]->disappear();
      }
    }
    for (s32 i = mWagonCount / 2; i < mWagonCount; i++) {
      mWagons[i]->initRail((pointCount / (mWagonCount / 2)) * (mWagonCount - i));
      mWagons[i]->setActive(true);
      mWagons[i]->initEntity(0.0f);
    }
  } else {
    for (s32 i = 0; i < mWagonCount; i++) {
      mWagons[i]->setActive(false);
    }
  }
  mTick = 0;
  mWagonIdx = 0;
}

void TruckWagonDeco::initRail(s32) {}

void ObjTruckWagon::drawDebug() {}

void ObjTruckWagon::update() {
  if (mTick == mSetting1) {
    mWagons[mWagonIdx]->appear();
    mWagonIdx++;
    if (mWagonIdx == mWagonCount) {
      mWagonIdx = 0;
    }
  }
  if (mTick == mSetting1 + mSetting2) {
    mTick = 0;
    mWagons[mWagonIdx]->appear();
    mWagonIdx++;
    if (mWagonIdx == mWagonCount) {
      mWagonIdx = 0;
    }
  }
  mTick++;
}

void TruckWagonDeco::appear() {
  onStart();
  setActive(true);
}
