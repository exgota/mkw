// Car that drives back and forth on a route (Coconut Mall).
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectCarA.cc
#include "egg/math/eggVector.hpp"
#include "field/ObjectCollisionCylinder.hpp"
#include "geo/obj/MiiTexture.hpp"
#include "geo/obj/ObjectUtil.hpp"
#include "geo/obj/SphereTest.hpp"
#include "geo/obj/StatePtmfTrigger.hpp"

static inline f32 toRadians(f32 degrees) { f32 r = degrees; r *= 0.017453292f; return r; }

/// Moves `from` towards `to` by the fraction `rate`.
static nw4r::math::VEC3 interpolateUp(f32 rate, const EGG::Vector3f& from, const EGG::Vector3f& to) NEVER_INLINE;

class ObjCarA : public ObjectCollidable, public StatePtmfTrigger<ObjCarA> {
public:
  enum Motion {
    MOTION_ACCELERATE,
    MOTION_CRUISE,
    MOTION_DECELERATE,
  };

  explicit ObjCarA(const System::MapdataGeoObj& gobj);
  ~ObjCarA() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void loadModels() override;
  void loadAnimations() override {
    const char* names[1] = {getSubFileName()};
    AnmType types[1] = {ANM_TYPE_TEX_SRT};
    linkAnimations(names, types, 1, nullptr);
  }
  virtual u32 getAnimationCount() { return 1; }
  void loadCollision() override;
  void updateCollision() override;
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                           ObjectReaction objectReaction, EGG::Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                               EGG::Vector3f& itemSpeed) override;

  void enterStop();
  void calcStop();
  void enterAccel();
  void calcAccel();
  void enterCruise();
  void calcCruise();

  void setCollisionPosition(EGG::Matrix34f& mtx, const EGG::Vector3f& offset) {
    setColumn(mtx, 3, Vec3_add(getColumn__5FieldFRCQ23EGG9Matrix34fi(getTransform(), 3), offset));
  }
  EGG::Vector3f velocityAlong(const EGG::Vector3f& direction) { return Vec3_scale(direction, mRail->getSpeedPerFrame()); }
  void transformCollision(const EGG::Matrix34f& mtx) {
    mCollision->transform(mtx, mScale, velocityAlong(VEC3_fromNeg(mRail->getCurTangentDir())));
  }

  void startJump();
  void calcJump();
  void calcRail();
  void calcPos();
  void holdEngineSound();

  static bool sHasRenderedMiis;
  static GXTexObj sMiiTexture;
  static Entry sEntries[3];

  f32 mCruiseSpeed;         // 0xd0
  f32 mAccel;               // 0xd4
  u32 mStopFrames;          // 0xd8
  f32 mCruiseFrames;        // 0xdc
  EGG::Vector3f mForward;   // 0xe0
  EGG::Vector3f mRight;     // 0xec
  EGG::Vector3f mUp;        // 0xf8
  f32 mSpeed;               // 0x104
  Motion mMotion;           // 0x108
  bool mReachedEnd;         // 0x10c
  u32 mJumpFrame;           // 0x110, 0xffffffff on the ground
  f32 mJumpBaseHeight;      // 0x114
  f32 mJumpDuration;        // 0x118
  EGG::Vector3f mJumpUp;    // 0x11c
  bool mJumpBounced;        // 0x128
  f32 mJumpAngle;           // 0x12c
  f32 mJumpSpin;            // 0x130
  bool mIsHit;              // 0x134
};

f32 sCarAAnmRate = 0.1f;
f32 sCarAJumpSpeed = 90.0f;
f32 sCarAGravity = 3.0f;

ObjCarA::Entry ObjCarA::sEntries[3] = {
    {0, &ObjCarA::enterStop, &ObjCarA::calcStop},
    {1, &ObjCarA::enterAccel, &ObjCarA::calcAccel},
    {2, &ObjCarA::enterCruise, &ObjCarA::calcCruise},
};

bool ObjCarA::sHasRenderedMiis;
GXTexObj ObjCarA::sMiiTexture;

ObjCarA::ObjCarA(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "\x92\x93\x8e\xd4\x8f\xea\x82\xcc\x8e\xd4"), mCruiseSpeed(gobj.getSetting(0)), mAccel(gobj.getSetting(1) / 10.0f),
      mStopFrames(gobj.getSetting(2)), mIsHit(false) {
  initStates(this, sEntries);
}

ObjCarA::~ObjCarA() { sHasRenderedMiis = false; }

void ObjCarA::loadModels() {
  Object::loadModels();
  if (!sHasRenderedMiis) {
    void* image = new (getGameScene()->mObjectHeap, 32) u8[0x8000];
    memset(image, 0, 0x8000);
    initTexture(&sMiiTexture, image, 128, 128, true);
    System::MiiRandomParam* params = getMiiRandomParam();
    params->init(100, true, false, false, true, RFLSex_All, false);
    lbl_1_bss_5710->setMiiSize(64, 64);
    MiiRenderParams render(&sMiiTexture);
    render.mParams = params;
    render._08 = 0;
    render.mLights = 1;
    render.mColumns = 2;
    render.mRows = 2;
    lbl_1_bss_5710->render(render);
    sHasRenderedMiis = true;
  }
  mModel->replaceTexture("Mii_Faces_dummy", &sMiiTexture);
}

void ObjCarA::loadCollision() { mCollision = new Field::ObjectCollisionCylinder(210.0f, 200.0f, getSolidityCenter()); }

void ObjCarA::updateCollision() {
  if (!getCollision()) {
    return;
  }
  EGG::Matrix34f mtx;
  makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(getColumn__5FieldFRCQ23EGG9Matrix34fi(getTransform(), 2), RKSystem_ey, mtx);
  EGG::Vector3f offset = Vec3_scale(getColumn__5FieldFRCQ23EGG9Matrix34fi(getTransform(), 1), 50.0f);
  setCollisionPosition(mtx, offset);
  transformCollision(mtx);
}

void ObjCarA::onStart() {
  mRail->init(0, 0.0f);
  f32 length = mRail->getRailLength();
  f32 accelFrames = mCruiseSpeed / mAccel;
  mCruiseFrames = (length - accelFrames * (mAccel * accelFrames)) / mCruiseSpeed;
  setUpVector(mRail->getCurTangentDir());
  setPosition(mRail->getCurPos());
  mSpeed = 0.0f;
  mMotion = MOTION_ACCELERATE;
  mReachedEnd = false;
  mJumpFrame = 0xffffffff;
  mUp = RKSystem_ey;
  mForward = mRail->getCurTangentDir();
  mRight = VEC3_fromCross(RKSystem_ey, mForward);
  mRight.normalise2();
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  resizeEntity(400.0f, 0.0f);
  mNextState = 0;
  linkSound(0);
}

KartReaction ObjCarA::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                               ObjectReaction objectReaction, EGG::Vector3f& push) {
  switch (objectReaction) {
  case OBJECT_REACTION_NONE:
    if (kart->getSpeedRatioCapped() < 0.5f) {
      kartReaction = KART_REACTION_WALL_ALL_SPEED;
    }
    break;
  case OBJECT_REACTION_3:
    if (mJumpFrame == 0xffffffff) {
      fn_1_800C4(kart, true);
      startJump();
    }
    break;
  case OBJECT_REACTION_5:
    if (mJumpFrame == 0xffffffff) {
      fn_1_800C4(kart, true);
      startJump();
    }
    break;
  }
  return kartReaction;
}

ItemReaction ObjCarA::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                                   EGG::Vector3f& itemSpeed) {
  switch (objectReaction) {
  case OBJECT_REACTION_3:
    if (mJumpFrame == 0xffffffff) {
      startJump();
    }
    break;
  case OBJECT_REACTION_4:
    if (mJumpFrame == 0xffffffff) {
      startJump();
    }
    break;
  case OBJECT_REACTION_5:
    if (mJumpFrame == 0xffffffff) {
      startJump();
    }
    break;
  case OBJECT_REACTION_6:
    if (mJumpFrame == 0xffffffff) {
      startJump();
    }
    break;
  }
  return itemReaction;
}

void ObjCarA::update() {
  calcState();
  calcRail();
  if (mJumpFrame == 0xffffffff) {
    calcPos();
  } else {
    calcJump();
  }
}

void ObjCarA::enterStop() {
  mSpeed = 0.0f;
  f32 frame = getAnm(this, ANM_TYPE_TEX_SRT)->getFrame();
  getAnm(this, ANM_TYPE_TEX_SRT)->setFrameAndUpdateRate(frame);
}

void ObjCarA::calcStop() {
  if (mStateFrames > mStopFrames) {
    mMotion = MOTION_ACCELERATE;
    mNextState = 1;
  }
}

void ObjCarA::enterAccel() {
  if (mMotion == MOTION_ACCELERATE) {
    if (mRail->isMovementDirectionForward()) {
      f32 frame = getAnm(this, ANM_TYPE_TEX_SRT)->getFrame();
      mModel->getAnmDirector()->play(0, frame, 1.0f);
      AnmHolder* anm = getAnm(this, ANM_TYPE_TEX_SRT);
      anm->setUpdateRate(__fabsf(anm->getUpdateRate()));
    } else {
      f32 frame = getAnm(this, ANM_TYPE_TEX_SRT)->getFrame();
      mModel->getAnmDirector()->play(0, frame, 1.0f);
      AnmHolder* anm = getAnm(this, ANM_TYPE_TEX_SRT);
      anm->setUpdateRate(-__fabsf(anm->getUpdateRate()));
    }
  }
  mIsHit = false;
}

inline void ObjCarA::holdEngineSound() {
  if (mRail->isMovementDirectionForward()) {
    if (!mIsHit) {
      holdSoundLimited(0x2ab, mSpeed);
    }
  } else if (!mIsHit) {
    holdSoundLimited(0x2ac, mSpeed);
    holdSoundLimited(0x2b1, 0.0f);
  }
}

void ObjCarA::calcAccel() {
  if (mMotion == MOTION_ACCELERATE) {
    mSpeed += mAccel;
    if (mSpeed > mCruiseSpeed) {
      mSpeed = mCruiseSpeed;
      mMotion = MOTION_CRUISE;
      mNextState = 2;
    }
  } else if (mMotion == MOTION_DECELERATE) {
    mSpeed -= mAccel;
    if (mSpeed < 0.01) {
      mSpeed = 0.01f;
    }
    if (mReachedEnd) {
      mSpeed = 0.0f;
      if (mRail->isMovementDirectionForward()) {
        mRail->init(0, 0.0f);
      }
      mMotion = MOTION_CRUISE;
      mNextState = 0;
    }
  }
  holdEngineSound();
}

void ObjCarA::enterCruise() { mSpeed = mCruiseSpeed; }

void ObjCarA::calcCruise() {
  if (mStateFrames > mCruiseFrames - 1.0f) {
    mMotion = MOTION_DECELERATE;
    mNextState = 1;
  }
  holdEngineSound();
}

void ObjCarA::startJump() {
  mJumpFrame = 0;
  mJumpAngle = 0.0f;
  mJumpDuration = 2.0f * sCarAJumpSpeed / sCarAGravity;
  mJumpSpin = 390.0f / mJumpDuration;
  mJumpUp = mUp;
  mJumpBaseHeight = getPositionY();
  mJumpBounced = false;
  mUp = RKSystem_ey;
  mIsHit = true;
}

void ObjCarA::calcJump() {
  f32 height;
  if (!mJumpBounced) {
    height = calcParabola__7ObjectsFUlff(sCarAJumpSpeed, mJumpFrame, sCarAGravity);
    mJumpAngle = mJumpSpin * mJumpFrame;
  } else {
    height = calcParabola__7ObjectsFUlff(0.3f * sCarAJumpSpeed, mJumpFrame - mJumpDuration, sCarAGravity);
    mJumpAngle -= 30.0f / (0.3f * mJumpDuration);
  }
  if (mJumpBaseHeight + height < mRail->getCurPos().y && mJumpFrame > 5 && !mJumpBounced) {
    mJumpBaseHeight = mRail->getCurPos().y;
    mJumpBounced = true;
    mJumpDuration = mJumpFrame;
    height = 0.0f;
    startNewSoundLimited(0x2ae, 0.0f);
  } else if (mJumpBaseHeight + height < mRail->getCurPos().y && mJumpFrame > 1.0f + mJumpDuration && mJumpBounced) {
    mJumpFrame = 0xffffffff;
    enableCollision();
    mUp = getAxis(this, 1);
    startNewSoundLimited(0x2af, 0.0f);
    return;
  }
  f32 x = mRail->getCurPos().x;
  f32 y = mJumpBaseHeight + height;
  mDirtyFlags |= DIRTY_POSITION;
  mPosition.x = x;
  mPosition.z = mRail->getCurPos().z;
  setPositionY(y);
  EGG::Matrix34f mtx;
  mtx.makeIdentity();
  makeForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRQ23EGG9Matrix34f(mForward, mtx);
  EGG::Matrix34f rot;
  rot.makeRT(EGG::Vector3f(0.0f, 0.0f, toRadians(mJumpAngle)), lbl_802A4100);
  mtx.multiplyTo(rot, mtx);
  setTransform(mtx);
  mJumpFrame++;
}

void ObjCarA::calcRail() {
  mRail->setSpeed(mSpeed);
  if (mRail->calc() == Field::RailInterpolator::STATUS_RAIL_END) {
    mReachedEnd = true;
  } else {
    mReachedEnd = false;
  }
}

void ObjCarA::calcPos() {
  assign(mUp, interpolateUp(0.1f, mUp, RKSystem_ey));
  mUp.normalise2();
  setUpAndForward(mUp, mForward);
  setPosition(mRail->getCurPos());
  useFirstConstants();
  f32 rate = mSpeed * sCarAAnmRate;
  if (!mRail->isMovementDirectionForward()) {
    getAnm(this, ANM_TYPE_TEX_SRT)->setUpdateRate(-rate);
  } else {
    getAnm(this, ANM_TYPE_TEX_SRT)->setUpdateRate(rate);
  }
}

static nw4r::math::VEC3 interpolateUp(f32 rate, const EGG::Vector3f& from, const EGG::Vector3f& to) {
  EGG::Vector3f difference = VEC3_sub(to, from);
  EGG::Vector3f step = Vec3_scale(difference, rate);
  return Vec3_add(from, step);
}
