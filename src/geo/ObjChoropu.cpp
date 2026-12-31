// Monty Moles of Moo Moo Meadows and DS Peach Gardens, the trail of loose earth behind them and their holes.
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectChoropu.cc

#define VEC3_DTOR_INLINE
#include "geo/obj/SphereTest.hpp"

#include "field/ObjectCollisionSphere.hpp"
#include "field/RailManager.hpp"
#include "geo/obj/EffectUtil.hpp"
#include "geo/obj/KartSoundView.hpp"
#include "geo/obj/ObjectUtil.hpp"
#include "geo/obj/StatePtmfTrigger.hpp"

extern "C" {
int strcmp(const char* a, const char* b);
int PlayerPointers_isBike(Kart::KartObjectProxy* kart);
/// Dust or splashes of one wheel, depending on the ground.
void EffectMgr_updatePlayerFromWheelCollision(void* effectsMgr, u8 playerIdx, u32 wheelIdx, u32 kclType, u32 kclFlags);
void EffectPlayer_createSandEffect(PlayerEffectsView* effects, u32 colorType); // starts the sand effect
void fn_1_19DFF0(PlayerEffectsView* effects, u32 colorType); // ends the sand effect
/// Position and direction of a route as a matrix.
void makeRailMatrix__7ObjectsFPCQ25Field16RailInterpolatorRQ23EGG9Matrix34f(const Field::RailInterpolator* rail, EGG::Matrix34f& mtx);
/// The same for the point `distance` behind the current one.
void makeRailMatrixBehind__7ObjectsFPCQ25Field16RailInterpolatorRQ23EGG9Matrix34ff(const Field::RailInterpolator* rail, EGG::Matrix34f& mtx, f32 distance);
}

#define getColumn getColumn__5FieldFRCQ23EGG9Matrix34fi

static inline s32 getPlayerCount() { return System::RaceConfig::spInstance->mRaceScenario.mPlayerCount; }

static inline void copy(EGG::Vector3f& to, const EGG::Vector3f& from) {
  to.x = from.x;
  to.y = from.y;
  to.z = from.z;
}

static inline void copy(EGG::Matrix34f& to, const EGG::Matrix34f& from) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 4; j++) {
      to.mtx[i][j] = from.mtx[i][j];
    }
  }
}

/// In the "hit the objects" mission, counts a hit on an object.
static inline void countHit(MissionRaceView* race, s32 objId) {
  System::RaceConfig* config = System::RaceConfig::spInstance;
  if (config->mRaceScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
      (s32)*(const u16*)((const u8*)config + 0xb9e) == 5) {
    MissionModeView* mode = race->mMode;
    if (objId < 1 || mode->countsHit(objId)) {
      mode->mHits++;
    }
  }
}

/// A piece of the trail that a moving mole leaves behind.
class ObjChoropuGround : public ObjectCollidable {
public:
  ObjChoropuGround(const EGG::Vector3f& position, const EGG::Vector3f& rotation, const EGG::Vector3f& scale);
  ~ObjChoropuGround() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction,
                           EGG::Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                               EGG::Vector3f& itemSpeed) override;
  void onNormalCollision(Kart::KartObjectProxy* kart) override {}

  void setPose(f32 height, const EGG::Matrix34f& mtx) NEVER_INLINE;

  f32 mHeight;     // 0xb0
  bool* mIsTouched; // 0xb4, one for each player
};

/// The hole a mole comes out of.
class ObjChoropuHoll : public ObjectCollidable {
public:
  explicit ObjChoropuHoll(const System::MapdataGeoObj& gobj);

  void onStart() override;
  void update() override;
  ~ObjChoropuHoll() override {}
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  const char* getSubFileName() const override { return "holl"; }
  const char* getName() const override { return "holl"; }
  bool isMat1Shp1() override { return true; }
  void loadRoute() override {}
  void onNormalCollision(Kart::KartObjectProxy* kart) override {}
  void loadCollision() override;
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction,
                           EGG::Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                               EGG::Vector3f& itemSpeed) override;

  bool* mIsTouched; // 0xb0, one for each player
};

class ObjChoropu : public ObjectCollidable, public StatePtmfTrigger<ObjChoropu> {
public:
  enum State {
    STATE_DIG,
    STATE_PEEK,
    STATE_2,
    STATE_JUMP,
    STATE_4,
  };

  explicit ObjChoropu(const System::MapdataGeoObj& gobj);
  ~ObjChoropu() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void loadAnimations() override {
    const char* names[2] = {"start", "jump"};
    AnmType types[2] = {ANM_TYPE_CHR, ANM_TYPE_CHR};
    linkAnimations(names, types, 2, nullptr);
  }
  virtual u32 getAnimationCount() { return 2; }
  void playAnimation(u16 idx) { mModel->getAnmDirector()->play(idx, 0.0f, 1.0f); }
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction,
                           EGG::Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                               EGG::Vector3f& itemSpeed) override;

  void enterDig();
  void calcDig();
  void enterPeek();
  void calcPeek();
  void enter2();
  void calc2();
  void enterJump();
  void calcJump();
  void enter4();
  void calc4();

  void placeGrounds();
  void growTrail();
  void shrinkTrail();
  f32 getJumpHeight(u32 frame) const;
  void calcClip();
  void calcDigEffects();

  void setHollScale(f32 scale) {
    mHoll->setScaleX(scale);
    mHoll->setScaleZ(scale);
  }
  void appear() {
    mIsOut = true;
    enableCollision();
  }
  void disappear() {
    mIsOut = false;
    disableCollision();
  }

  static Entry sStates[5];

  EGG::Effect* mEarthEffect;     // 0xd0
  EGG::Effect* mTrailEffect;     // 0xd4
  ObjChoropuGround** mGrounds;   // 0xd8
  ObjChoropuHoll* mHoll;         // 0xdc
  s16 mStartFrame;               // 0xe0
  s16 mDigFrames;                // 0xe2, only for moles that stay in one place
  f32 mJumpSpeed;                // 0xe4
  f32 mJumpGravity;              // 0xe8
  s32 mGroundCount;              // 0xec
  f32 mGroundHeight;             // 0xf0
  f32 mMaxTrailLength;           // 0xf4
  BOOL mIsStationary;            // 0xf8
  EGG::Matrix34f mStartMatrix;   // 0xfc
  EGG::Matrix34f mRailMatrix;    // 0x12c
  bool mIsHit;                   // 0x15c
  f32 mAngle;                    // 0x160, degrees
  f32 mTrailLength;              // 0x164
  s32 mUsedGroundCount;          // 0x168
  EGG::Vector3f mClipPosition;   // 0x16c
  bool mIsHidden;                // 0x178
  s32 mHitFrames;                // 0x17c
  bool mIsOut;                   // 0x180
  u16 mTrailLife;                // 0x182
};
static_assert(sizeof(ObjChoropu) == 0x184);

static s16 sPeekFrames = 60;
static f32 sHollScale = 1.0f;
static f32 sJumpSpeed = 65.0f;
static f32 sJumpGravity = 2.7f;
static f32 sSpinSpeed = 10.0f;
static f32 sTrailLifeDistance = 3000.0f;
f32 sChoropuUnused = 200.0f;
static f32 sHollHeight;

StatePtmfTrigger<ObjChoropu>::Entry ObjChoropu::sStates[5] = {
    {STATE_DIG, &ObjChoropu::enterDig, &ObjChoropu::calcDig},
    {STATE_PEEK, &ObjChoropu::enterPeek, &ObjChoropu::calcPeek},
    {STATE_2, &ObjChoropu::enter2, &ObjChoropu::calc2},
    {STATE_JUMP, &ObjChoropu::enterJump, &ObjChoropu::calcJump},
    {STATE_4, &ObjChoropu::enter4, &ObjChoropu::calc4},
};

static inline void startWheelEffect(void* effectsMgr, Kart::KartObjectProxy* kart, int wheelIdx) {
  EffectMgr_updatePlayerFromWheelCollision(effectsMgr, kart->getPlayerIdx(), wheelIdx, 8, 0);
}

static inline s32 getGroundSize() {
  u16 objId = MapObjManager::spInstance->mObjFlow->getObjectIdByName("choropu_ground");
  return MapObjManager::spInstance->mObjFlow->getParameter(objId)->data.P6;
}

ObjChoropuGround::ObjChoropuGround(const EGG::Vector3f& position, const EGG::Vector3f& rotation,
                                   const EGG::Vector3f& scale)
    : ObjectCollidable("choropu_ground", position, rotation, scale, 0) {
  1.0f;
  mHeight = 2.0f * getGroundSize();
  mIsTouched = new bool[getPlayerCount()];
}

ObjChoropuGround::~ObjChoropuGround() {}

void ObjChoropuGround::onStart() {
  for (int i = 0; i < getPlayerCount(); i++) {
    mIsTouched[i] = false;
  }
}

void ObjChoropuGround::update() {
  for (int i = 0; i < getPlayerCount(); i++) {
    if (!mIsTouched[i]) {
      fn_1_19DFF0(getPlayerEffects(i), 0);
    }
    mIsTouched[i] = false;
  }
}

KartReaction ObjChoropuGround::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                           ObjectReaction objectReaction, EGG::Vector3f& push) {
  ((KartSoundView*)kart->kartSnd())->holdSound(0x267, 0.0f);
  push.setZero();
  int wheelCount = 4;
  if (PlayerPointers_isBike(kart) == 1) {
    wheelCount = 2;
  }
  for (int i = 0; i < wheelCount; i++) {
    startWheelEffect(sInstance__Q27Effects3Mgr, kart, i);
  }
  EffectPlayer_createSandEffect(getPlayerEffects(kart->getPlayerIdx()), 0);
  mIsTouched[kart->getPlayerIdx()] = true;
  return kartReaction;
}

ItemReaction ObjChoropuGround::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction,
                                               ObjectReaction objectReaction, EGG::Vector3f& itemSpeed) {
  return itemReaction;
}

void ObjChoropuGround::setPose(f32 height, const EGG::Matrix34f& mtx) {
  f32 scale = height / mHeight;
  EGG::Matrix34f pose;
  makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(getColumn(mtx, 2), RKSystem_ey, pose);
  setColumn(pose, 1, Vec3_scale(getColumn(pose, 1), scale));
  setColumn(pose, 3, getColumn(mtx, 3));
  setTransformAndPosition(pose);
}

ObjChoropuHoll::ObjChoropuHoll(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "\x82\xbf\x82\xe5\x82\xeb\x82\xd5\x81\x5b\x82\xcc\x8c\x8a") {
  mIsTouched = new bool[getPlayerCount()];
}

void ObjChoropuHoll::loadCollision() {
  mCollision = new Field::ObjectCollisionSphere(300.0f, getSolidityCenter());
}

void ObjChoropuHoll::onStart() {
  resizeEntity(300.0f, 0.0f);
  for (int i = 0; i < getPlayerCount(); i++) {
    mIsTouched[i] = false;
  }
}

void ObjChoropuHoll::update() {
  for (int i = 0; i < getPlayerCount(); i++) {
    if (!mIsTouched[i]) {
      fn_1_19DFF0(getPlayerEffects(i), 0);
    }
    mIsTouched[i] = false;
  }
}

KartReaction ObjChoropuHoll::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                         ObjectReaction objectReaction, EGG::Vector3f& push) {
  push.setZero();
  int wheelCount = 4;
  if (PlayerPointers_isBike(kart) == 1) {
    wheelCount = 2;
  }
  for (int i = 0; i < wheelCount; i++) {
    startWheelEffect(sInstance__Q27Effects3Mgr, kart, i);
  }
  EffectPlayer_createSandEffect(getPlayerEffects(kart->getPlayerIdx()), 0);
  mIsTouched[kart->getPlayerIdx()] = true;
  return KART_REACTION_18;
}

ItemReaction ObjChoropuHoll::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction,
                                             ObjectReaction objectReaction, EGG::Vector3f& itemSpeed) {
  if (item == nullptr) {
    return itemReaction;
  }
  itemSpeed.setZero();
  return ITEM_REACTION_NONE;
}

ObjChoropu::ObjChoropu(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "\x82\xe0\x82\xb1\x82\xe0\x82\xb1\x83\x60\x83\x87\x83\x8d\x83\x76\x81\x5b"),
      mStartFrame(gobj.getSetting(1)), mDigFrames(gobj.getSetting(0)), mMaxTrailLength(3000.0f) {
  mIsStationary = strcmp(getName(), "choropu") != 0;
  if (mGobj->getPathId() != -1) {
    Field::RailManager::sInstance->getRail(mGobj->getPathId())->checkSphereFull();
  }
  if (!mIsStationary) {
    mEarthEffect = new EGG::Effect("rk_choropuMoko1", 0);
    mTrailEffect = new EGG::Effect("rk_choropuMoko0", 0);
    mGroundCount = (s32)(mMaxTrailLength / (getGroundSize() * 2)) + 1;
    mGrounds = new ObjChoropuGround*[mGroundCount];
    for (int i = 0; i < mGroundCount; i++) {
      mGrounds[i] = new ObjChoropuGround(getPositionVector(), getRotation(), getScale());
      mGrounds[i]->init();
      mGrounds[i]->resizeEntity(300.0f, 20.0f);
    }
    mGroundHeight = mGrounds[0]->mHeight;
  }
  mHoll = new ObjChoropuHoll(gobj);
  mHoll->mClipInfo = getClipInfo();
  mHoll->init();
  initStates(this, sStates);
}

ObjChoropu::~ObjChoropu() {}

void ObjChoropu::onStart() {
  if (!mIsStationary) {
    if (mGobj->getPathId() == -1) {
      return;
    }
    mRail->init(0, 0.0f);
    mRail->enablePerPointVelocities();
    makeRailMatrix__7ObjectsFPCQ25Field16RailInterpolatorRQ23EGG9Matrix34f(mRail, mRailMatrix);
    setPosition(getColumn(mRailMatrix, 3));
    setVisible(false);
    disappear();
    mHoll->setVisible(false);
    mHoll->disableCollision();
    mNextState = STATE_DIG;
    mJumpSpeed = 60.0f;
    mJumpGravity = 2.0f;
    mIsHit = false;
    mTrailLength = 0.0f;
    mUsedGroundCount = 0;
    copy(mClipPosition, getColumn(mRailMatrix, 3));
    mIsHidden = false;
  } else {
    setVisible(false);
    disappear();
    setHollScale(sHollScale);
    mNextState = STATE_DIG;
    mJumpSpeed = 60.0f;
    mJumpGravity = 2.0f;
    mIsHit = false;
    copy(mStartMatrix, getTransform());
  }
  linkSound(0);
}

void ObjChoropu::update() {
  if (System::RaceManager::spInstance->timer < mStartFrame + 300) {
    return;
  }
  if (!mIsStationary) {
    if (mGobj->getPathId() == -1) {
      return;
    }
    makeRailMatrix__7ObjectsFPCQ25Field16RailInterpolatorRQ23EGG9Matrix34f(mRail, mRailMatrix);
    calcState();
    calcClip();
  } else {
    calcState();
  }
  setHollScale(sHollScale);
}

KartReaction ObjChoropu::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                     ObjectReaction objectReaction, EGG::Vector3f& push) {
  bool isNormalKart = MapObjManager::getHitTableColumn(kart) == 0;
  if (mCurrentState == STATE_PEEK && isNormalKart) {
    return KART_REACTION_OFFROAD;
  }
  switch (objectReaction) {
  case OBJECT_REACTION_3:
    if (!mIsHit && !kart->isGhost()) {
      countHit((MissionRaceView*)System::RaceManager::spInstance, getId());
      mIsHit = true;
      fn_1_800C4(kart, false);
      if (mCurrentState == STATE_PEEK) {
        playAnimation(1);
      }
    }
    break;
  case OBJECT_REACTION_5:
    if (!mIsHit && !kart->isGhost()) {
      countHit((MissionRaceView*)System::RaceManager::spInstance, getId());
      mIsHit = true;
      fn_1_800C4(kart, false);
      if (mCurrentState == STATE_PEEK) {
        playAnimation(1);
      }
    }
    break;
  }
  return kartReaction;
}

ItemReaction ObjChoropu::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                                         EGG::Vector3f& itemSpeed) {
  switch (objectReaction) {
  case OBJECT_REACTION_3:
    if (!mIsHit && mIsOut) {
      countHit((MissionRaceView*)System::RaceManager::spInstance, getId());
      mIsHit = true;
      if (mCurrentState == STATE_PEEK) {
        playAnimation(1);
      }
    }
    break;
  case OBJECT_REACTION_4:
    if (!mIsHit && mIsOut) {
      countHit((MissionRaceView*)System::RaceManager::spInstance, getId());
      mIsHit = true;
      if (mCurrentState == STATE_PEEK) {
        playAnimation(1);
      }
    }
    break;
  case OBJECT_REACTION_5:
    if (!mIsHit && mIsOut) {
      countHit((MissionRaceView*)System::RaceManager::spInstance, getId());
      mIsHit = true;
      if (mCurrentState == STATE_PEEK) {
        playAnimation(1);
      }
    }
    break;
  case OBJECT_REACTION_6:
    if (!mIsHit && mIsOut) {
      countHit((MissionRaceView*)System::RaceManager::spInstance, getId());
      mIsHit = true;
      if (mCurrentState == STATE_PEEK) {
        playAnimation(1);
      }
    }
    break;
  }
  return itemReaction;
}

void ObjChoropu::enterDig() {
  if (!mIsStationary) {
    for (int i = 0; i < mGroundCount; i++) {
      mGrounds[i]->enableCollision();
    }
    setVisible(false);
    disappear();
    mHoll->setVisible(false);
    mHoll->disableCollision();
    mIsHit = false;
    mTrailLength = 0.0f;
  } else {
    setVisible(false);
    disappear();
    mIsHit = false;
  }
}

void ObjChoropu::calcDig() {
  if (!mIsStationary) {
    setPosition(mRail->getCurPos());
    if (mRail->calc() == Field::RailInterpolator::STATUS_SEGMENT_END) {
      if (mRail->getCurPoint().settings[1] == 1) {
        mNextState = STATE_PEEK;
      } else {
        calcDigEffects();
        growTrail();
      }
    } else {
      bool isNearEnd = false;
      if (mRail->getNextPoint().settings[1] == 1) {
        if ((1.0f - mRail->getSegmentT()) * mRail->getCurrSegmentLength() < 250.0f) {
          isNearEnd = true;
        }
      }
      if (!isNearEnd) {
        calcDigEffects();
        growTrail();
      }
    }
    holdSoundLimited(0x264, 0.0f);
  } else if (mStateFrames > mDigFrames) {
    mNextState = STATE_PEEK;
  }
}

void ObjChoropu::enterPeek() {
  if (!mIsStationary) {
    mEarthEffect->fade();
    mTrailEffect->fade();
    setVisible(true);
    setPosition(getColumn(mRailMatrix, 3));
    setRotationZ(0.0f);
    setRotationY(0.0f);
    appear();
    EGG::Matrix34f mtx;
    EGG::Vector3f direction = mRail->getCurTangentDir();
    EGG::Vector3f normal;
    mRail->getFloorNrm(mRail->getCurPointIdx(), normal);
    makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(normal, direction, mtx);
    setColumn(mtx, 3, Vec3_add(mRail->getCurPos(), EGG::Vector3f(0.0f, sHollHeight, 0.0f)));
    mHoll->setVisible(true);
    mHoll->setTransformAndPosition(mtx);
    mHoll->enableCollision();
    mAngle = 0.0f;
    mIsHit = false;
    playAnimation(0);
    startSoundLimited(0x265, 0.0f);
  } else {
    setVisible(true);
    setPosition(getColumn(mStartMatrix, 3));
    setRotationZ(0.0f);
    appear();
    mAngle = 0.0f;
    mIsHit = false;
    mHitFrames = 0;
    playAnimation(0);
    startSoundLimited(0x265, 0.0f);
  }
}

void ObjChoropu::calcPeek() {
  if (!mIsStationary) {
    shrinkTrail();
  }
  if (mStateFrames > sPeekFrames + 40) {
    mNextState = STATE_JUMP;
  }
  if (mStateFrames > 40) {
    disappear();
  }
  if (mIsHit) {
    f32 height = calcParabola__7ObjectsFUlff(0.7f * sJumpSpeed, mHitFrames, sJumpGravity);
    if (!mIsStationary) {
      setPositionY(height + mRail->getCurPos().y);
    } else {
      setPositionY(height + getColumn(mStartMatrix, 3).y);
    }
    mAngle += 0.3f * sSpinSpeed;
    f32 angle = mAngle;
    angle *= 0.017453292f;
    setRotationZ(angle);
    mHitFrames++;
  }
}

void ObjChoropu::enter2() {}

void ObjChoropu::calc2() {}

void ObjChoropu::enterJump() {
  mJumpSpeed = sJumpSpeed;
  mJumpGravity = sJumpGravity;
  mAngle = 0.0f;
  if (!mIsHidden) {
    EGG::Effect effect("rk_choropuJump", 0);
    effect.create();
    effect.setPos(mHoll->mPosition);
    effect.calc();
  }
  appear();
  mIsHit = false;
  playAnimation(1);
  if (!mIsStationary) {
    setPosition(getColumn(mRailMatrix, 3));
  } else {
    setPosition(getColumn(mStartMatrix, 3));
  }
  setRotationZ(0.0f);
  startSoundLimited(0x268, 0.0f);
  startSound(0x269);
}

void ObjChoropu::calcJump() {
  if (!mIsStationary) {
    shrinkTrail();
  }
  f32 height = getJumpHeight(mStateFrames);
  if (height < 0.0f && mStateFrames > 1) {
    mNextState = STATE_DIG;
  }
  if (!mIsStationary) {
    setPositionY(height + mRail->getCurPos().y);
  } else {
    setPositionY(height + getColumn(mStartMatrix, 3).y);
  }
  if (mIsHit) {
    mAngle += sSpinSpeed;
    f32 angle = mAngle;
    angle *= 0.017453292f;
    setRotationZ(angle);
  }
}

void ObjChoropu::enter4() {}

void ObjChoropu::calc4() {}

void ObjChoropu::placeGrounds() {
  s32 count = (s32)(mTrailLength / mGroundHeight) + 1;
  if (count >= mGroundCount) {
    count = mGroundCount;
  }
  mUsedGroundCount = count;
  for (int i = 0; i < count; i++) {
    mGrounds[i]->enableCollision();
  }
  for (int i = count; i < mGroundCount; i++) {
    mGrounds[i]->disableCollision();
  }
  f32 length = mTrailLength;
  f32 start = 300.0f;
  if (length > start) {
    f32 height = length - start;
    if (length >= mGroundHeight) {
      height = mGroundHeight - start;
    }
    EGG::Matrix34f mtx;
    makeRailMatrixBehind__7ObjectsFPCQ25Field16RailInterpolatorRQ23EGG9Matrix34ff(mRail, mtx, start + 0.5f * height);
    mGrounds[0]->setPose(height, mtx);
  }
  for (int i = 1; i < count - 1; i++) {
    EGG::Matrix34f mtx;
    makeRailMatrixBehind__7ObjectsFPCQ25Field16RailInterpolatorRQ23EGG9Matrix34ff(mRail, mtx, 0.5f * mGroundHeight + mGroundHeight * i);
    mGrounds[i]->setPose(mGroundHeight, mtx);
  }
  f32 height = mTrailLength - mGroundHeight * (count - 1);
  EGG::Matrix34f mtx;
  makeRailMatrixBehind__7ObjectsFPCQ25Field16RailInterpolatorRQ23EGG9Matrix34ff(mRail, mtx, 0.5f * height + mGroundHeight * (count - 1));
  s32 last = count - 1;
  mGrounds[last]->setPose(height, mtx);
}

void ObjChoropu::growTrail() {
  mTrailLength += mRail->getCurrSpeed();
  if (mTrailLength > mMaxTrailLength) {
    mTrailLength = mMaxTrailLength - 1.0f;
  }
  placeGrounds();
}

void ObjChoropu::shrinkTrail() {
  mTrailLength = mTrailLength - mRail->getBaseSpeed();
  if (mTrailLength < 0.0f) {
    mTrailLength = 0.0f;
  }
  placeGrounds();
}

f32 ObjChoropu::getJumpHeight(u32 frame) const {
  return mJumpSpeed * frame - frame * (0.5f * mJumpGravity * frame);
}

void ObjChoropu::calcClip() {
  ObjChoropuGround* middle = mGrounds[mUsedGroundCount / 2];
  mClipPosition.x = middle->mPosition.x;
  mClipPosition.y = middle->mPosition.y;
  mClipPosition.z = middle->mPosition.z;
  ClipInfo* info = getClipInfo();
  info->mPos = &mClipPosition;
  getClipInfo()->mRadius = mTrailLength;
  mIsHidden = isHiddenOnAllScreens(this);
  if (mIsHidden) {
    mEarthEffect->fade();
    mTrailEffect->fade();
  }
}

void ObjChoropu::calcDigEffects() {
  mEarthEffect->create();
  mEarthEffect->setMtx(&mRailMatrix);
  mEarthEffect->calc();
  f32 speed = mRail->getCurrSpeed();
  if (speed < 0.1f) {
    speed = mRail->getSpeedPerFrame();
  }
  mTrailLife = sTrailLifeDistance / speed;
  mTrailEffect->create();
  mTrailEffect->setMtx(&mRailMatrix);
  mTrailEffect->setLife(1.5f * mTrailLife);
  mTrailEffect->calc();
}
