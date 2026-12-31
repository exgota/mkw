// Swoopers (bats) that fly along a route in groups. ObjBasabasa spawns them.
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectBasabasa.cc
#include "egg/math/eggVector.hpp"
#include "field/RailManager.hpp"
#include "geo/GeoHitTable.hpp"
#include "geo/MapObjManager.hpp"
#include "geo/course/CourseRace.hpp"
#include "geo/obj/ObjectUtil.hpp"
#include "geo/obj/SphereTest.hpp"
#include "geo/obj/StatePtmfTrigger.hpp"
#include "item/ItemObj.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"

class ObjBasabasa;
static inline f32 toRadians(f32 degrees) { f32 r = degrees; r *= 0.017453292f; return r; }

/// One Swooper. Spawned and owned by ObjBasabasa.
class Basabasa : public ObjectCollidable, public StatePtmfTrigger<Basabasa> {
public:
  Basabasa(const System::MapdataGeoObj& gobj, ObjBasabasa* mgr);
  ~Basabasa() override {}

  void onStart() override;
  void drawDebug() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE | PROPERTY_DEBUG_DRAW; }
  const char* getSubFileName() const override { return "basabasa"; }
  const char* getName() const override { return "basabasa"; }
  void loadAnimations() override {
    const char* names[1] = {"fly"};
    AnmType types[1] = {ANM_TYPE_CHR};
    linkAnimations(names, types, 1, nullptr);
  }
  virtual u32 getAnimationCount() { return 1; }
  void updateShadow() override;
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                           ObjectReaction objectReaction, EGG::Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                               EGG::Vector3f& itemSpeed) override;

  void enterFly();
  void calcFly();
  void enterHit();
  void calcHit();

  static s32 sCurIdx;
  static Entry sEntries[2];

  ObjBasabasa* mMgr;        // 0xd0
  f32 mFlySpeed;            // 0xd4
  s32 mIdx;                 // 0xd8
  u16 mDummyObjId;          // 0xdc
  bool mBigBump;            // 0xde
  u8 _e0[0xe4 - 0xe0];
  EGG::Vector3f mPosOffset; // 0xe4
  bool mActive;             // 0xf0
  EGG::Vector3f mVelocity;  // 0xf4
  f32 mHitSpeed;            // 0x100
  EGG::Vector3f mForward;   // 0x104
  EGG::Vector3f mUp;        // 0x110
  EGG::Vector3f mHitPos;    // 0x11c
  EGG::Vector3f mHitVel;    // 0x128
  EGG::Vector3f mHitDir;    // 0x134
  EGG::Vector3f mSpinAxis;  // 0x140
  bool mIsAboveGround;      // 0x14c
  bool _14d;
  bool mIsLanded;           // 0x14e
  f32 mSpinAngle;           // 0x150
  u32 mLandedFrame;         // 0x154
  f32 mShadowHeight;        // 0x158

private:
  void hitByKart(Kart::KartObjectProxy* kart);
  void setHitVel(const EGG::Vector3f& direction) { mHitVel = Vec3_scale(direction, 80.0f); }
  void hitBack() { mHitVel = Vec3_scale(VEC3_fromNeg(getAxis(this, 2)), 80.0f); }
  void setShadowPosition(const EGG::Vector3f& position);
};

/// Spawns Swoopers in groups along a route.
class ObjBasabasa : public ObjectCollidable {
public:
  explicit ObjBasabasa(const System::MapdataGeoObj& gobj);
  ~ObjBasabasa() override;

  void onStart() override;
  void drawDebug() override;
  void update() override;
  u32 getPropertiesBitfield() override;
  void loadModels() override;
  void loadClipInfo() override;
  void loadCollision() override;
  void loadRoute() override;

  static f32 sBatSpacing;
  static f32 sInitialXRange;
  static f32 sInitialYRange;

  Basabasa** mBats;  // 0xb0
  s32 mInitialTimer; // 0xb4
  s32 mBatsPerGroup; // 0xb8
  s32 mStartFrame;   // 0xbc
  s32 mBatCount;     // 0xc0
  s32 mBatInterval;  // 0xc4
  s32 mCycleTimer;   // 0xc8
  s32 mFrame;        // 0xcc
  s32 mBatsActive;   // 0xd0
};

Basabasa::Entry Basabasa::sEntries[2] = {
    {0, &Basabasa::enterFly, &Basabasa::calcFly},
    {1, &Basabasa::enterHit, &Basabasa::calcHit},
};

f32 sBasabasaGravity = 2.0f;
f32 sBasabasaHitSpeed = 150.0f;
f32 sBasabasaHitAngle = 20.0f;
f32 sBasabasaSpin = 30.0f;
f32 sBasabasaSinkSpeed = 3.0f;
u8 sBasabasaSinkDelay = 30;

s32 Basabasa::sCurIdx;
f32 ObjBasabasa::sBatSpacing;
f32 ObjBasabasa::sInitialXRange;
f32 ObjBasabasa::sInitialYRange;
f32 sBasabasaUnused;
f32 sBasabasaRoll;

void Basabasa::enterFly() {}

Basabasa::Basabasa(const System::MapdataGeoObj& gobj, ObjBasabasa* mgr)
    : ObjectCollidable(gobj, "\x83\x6f\x83\x54\x83\x6f\x83\x54"), mMgr(mgr), mFlySpeed(gobj.getSetting(0)),
      mBigBump(gobj.getSetting(7) == 1) {
  if (sCurIdx == gobj.getSetting(2)) {
    sCurIdx = 0;
  }
  mIdx = sCurIdx;
  sCurIdx++;
  initStates(this, sEntries);
  mActive = true;
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == System::DRY_DRY_RUINS) {
    mDummyObjId = MapObjManager::spInstance->mObjFlow->getObjectIdByName("basabasa_dummy");
  }
}

void Basabasa::onStart() {
  mRail->init(0, 0.0f);
  setPosition(mRail->getCurPos());
  linkSound(0);
  f32 frame = System::RaceManager::spInstance->random1->nextF32(30.0f);
  mModel->getAnmDirector()->play(0, frame, 1.0f);
  getAnm(this, ANM_TYPE_CHR)->setUpdateRate(2.0f);
  f32 y = System::RaceManager::spInstance->random1->nextF32(ObjBasabasa::sInitialYRange);
  f32 x = System::RaceManager::spInstance->random1->nextF32(ObjBasabasa::sInitialXRange);
  mPosOffset = EGG::Vector3f(x - ObjBasabasa::sInitialXRange / 2.0f, y, 0.0f);
  mNextState = 0;
  mHitPos.setZero();
  mHitVel.setZero();
  mHitSpeed = 0.0f;
  mVelocity.setZero();
  mForward.setZero();
  mUp.setZero();
  mSpinAngle = 0.0f;
  mIsLanded = false;
  mIsAboveGround = false;
  _14d = false;
  mLandedFrame = 0;
  mShadowHeight = 0.0f;
}

void Basabasa::drawDebug() {}

void Basabasa::update() { calcState(); }

void Basabasa::calcFly() {
  if (!mActive) {
    return;
  }
  if (mRail->calc() == Field::RailInterpolator::STATUS_RAIL_END) {
    mActive = false;
    setVisible(false);
    removeEntity();
  } else {
    setUpVector(mRail->getCurTangentDir());
    updateMatrix();
    EGG::Matrix34f mtx = mTransform;
    setColumn(mtx, 3, lbl_802A4100);
    EGG::Vector3f offset = mtx.multVector(mPosOffset);
    setPosition(Vec3_add(mRail->mCurPos, offset));
    holdSoundLimited(0x23b, 0.0f);
    startSound(0x23e);
  }
}

void Basabasa::enterHit() {
  removeEntity();
  mHitDir = VEC3_sub(mPosition, mHitPos);
  mHitDir = mHitVel;
  f32 speed = checkedSqrt(mHitDir.x * mHitDir.x + mHitDir.z * mHitDir.z);
  f32 sine = sinDeg(sBasabasaHitAngle);
  f32 cosine = cosDeg(sBasabasaHitAngle);
  mHitDir.y = speed * sine / cosine;
  mHitDir.normalise2();
  mHitSpeed = sBasabasaHitSpeed;
  mVelocity = Vec3_scale(mHitDir, mHitSpeed);
  mForward = getColumn__5FieldFRCQ23EGG9Matrix34fi(getTransform(), 2);
  mUp = getColumn__5FieldFRCQ23EGG9Matrix34fi(getTransform(), 1);
  mSpinAxis = mForward;
  mIsAboveGround = false;
  _14d = false;
  mSpinAngle = 0.0f;
  mIsLanded = false;
  mLandedFrame = 0;
  mShadowHeight = getPositionY();
  getAnm(this, ANM_TYPE_CHR)->setFrameAndUpdateRate(7.0f);
  ((RaceManagerView*)System::RaceManager::spInstance)->addMissionObjectHit(getId());
  startSound(0x23f);
}

void Basabasa::calcHit() {
  if (!mIsLanded) {
    mVelocity.y -= sBasabasaGravity;
    setPosition(Vec3_add(mPosition, mVelocity));
    rotateAroundAxis__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(mSpinAxis, mUp, toRadians(sBasabasaSpin));
    mSpinAngle += sBasabasaSpin;
    rotateAroundAxis__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(mUp, mForward, toRadians(sBasabasaRoll));
    EGG::Matrix34f mtx;
    EGG::Vector3f right = VEC3_fromCross(mUp, mForward);
    setColumn(mtx, 0, right);
    setColumn(mtx, 1, mUp);
    setColumn(mtx, 2, mForward);
    setTransform(mtx);
  }
  if (mIsLanded && mStateFrames > mLandedFrame + sBasabasaSinkDelay) {
    setPositionY(mPosition.y - sBasabasaSinkSpeed);
  }
  if (mStateFrames > 130) {
    if (mStateFrames % 5 != 0) {
      setVisible(false);
    } else {
      setVisible(true);
    }
  } else if (mStateFrames > 110) {
    if (mStateFrames % 3 == 0) {
      setVisible(false);
    } else {
      setVisible(true);
    }
  } else if (mStateFrames > 90) {
    if (mStateFrames % 10 == 0) {
      setVisible(false);
    } else {
      setVisible(true);
    }
  }
  if (mStateFrames > 130) {
    onStart();
    mActive = false;
    setVisible(false);
  }
}

inline void Basabasa::hitByKart(Kart::KartObjectProxy* kart) {
  if (mCurrentState != 1) {
    fn_1_800C4(kart, false);
    mNextState = 1;
    mHitPos = kart->getPos();
    mHitVel = *playerPointers_getSpeed(kart);
  }
}

KartReaction Basabasa::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                   ObjectReaction objectReaction, EGG::Vector3f& push) {
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == System::DRY_DRY_RUINS && mBigBump) {
    s32 column = MapObjManager::getHitTableColumn(kart);
    kartReaction = static_cast<KartReaction>(MapObjManager::spInstance->mHitTableKart->getReaction(mDummyObjId, column));
    objectReaction = static_cast<ObjectReaction>(MapObjManager::spInstance->mHitTableKartObj->getReaction(mDummyObjId, column));
  }
  switch (objectReaction) {
  case OBJECT_REACTION_NONE:
    return kartReaction;
  case OBJECT_REACTION_3:
    hitByKart(kart);
    break;
  case OBJECT_REACTION_5:
    hitByKart(kart);
    break;
  }
  return kartReaction;
}

ItemReaction Basabasa::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                                       EGG::Vector3f& itemSpeed) {
  switch (objectReaction) {
  case OBJECT_REACTION_3:
    if (mCurrentState != 1) {
      mNextState = 1;
      mHitPos = mPosition;
      if (item) {
        mHitVel = item->mSpeed;
        if (EGG::Math<f32>::sqrt(mHitVel.squaredLength()) < 30.0f) {
          EGG::Vector3f direction = VEC3_sub(mPosition, item->mPos);
          direction.normalise2();
          setHitVel(direction);
        }
      } else {
        hitBack();
      }
    }
    break;
  case OBJECT_REACTION_4:
    if (mCurrentState != 1) {
      mNextState = 1;
      mHitPos = mPosition;
      if (item) {
        mHitVel = item->mSpeed;
        if (EGG::Math<f32>::sqrt(mHitVel.squaredLength()) < 30.0f) {
          EGG::Vector3f direction = VEC3_sub(mPosition, item->mPos);
          direction.normalise2();
          setHitVel(direction);
        }
      } else {
        hitBack();
      }
    }
    break;
  case OBJECT_REACTION_5:
    if (mCurrentState != 1) {
      mNextState = 1;
      mHitPos = mPosition;
      if (item) {
        mHitVel = item->mSpeed;
        if (EGG::Math<f32>::sqrt(mHitVel.squaredLength()) < 30.0f) {
          EGG::Vector3f direction = VEC3_sub(mPosition, item->mPos);
          direction.normalise2();
          setHitVel(direction);
        }
      } else {
        hitBack();
      }
    }
    break;
  case OBJECT_REACTION_6:
    if (mCurrentState != 1) {
      mNextState = 1;
      mHitPos = mPosition;
      if (item) {
        mHitVel = item->mSpeed;
        if (EGG::Math<f32>::sqrt(mHitVel.squaredLength()) < 30.0f) {
          EGG::Vector3f direction = VEC3_sub(mPosition, item->mPos);
          direction.normalise2();
          setHitVel(direction);
        }
      } else {
        hitBack();
      }
    }
    break;
  }
  return itemReaction;
}

inline void Basabasa::setShadowPosition(const EGG::Vector3f& position) {
  ShadowModelDirector* shadow = mShadowModel;
  EGG::Matrix34f mtx;
  shadow->getMtx(mtx);
  setColumn(mtx, 3, position);
  shadow->setMtx(mtx);
}

void Basabasa::updateShadow() {
  if (mCurrentState == 0) {
    setShadowPosition(mPosition);
  } else if (mCurrentState == 1) {
    if (mIsAboveGround && !mIsLanded) {
      setShadowPosition(mPosition);
    } else if (mIsAboveGround && mIsLanded) {
      mShadowModel->setVisible(false);
    } else {
      f32 height = mPosition.y - mShadowHeight;
      EGG::Vector3f drop = Vec3_scale(RKSystem_ey, height);
      setShadowPosition(VEC3_sub(mPosition, drop));
    }
  }
}

ObjBasabasa::ObjBasabasa(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "\x83\x6f\x83\x54\x83\x6f\x83\x54strat"), mInitialTimer(gobj.getSetting(1)),
      mBatsPerGroup(gobj.getSetting(2)), mStartFrame(gobj.getSetting(6)) {
  s16 speed = getGobj()->getSetting(0);
  f32 length = Field::RailManager::sInstance->getRail(getGobj()->getPathId())->getPathLength();
  s32 groups = length / speed / mInitialTimer;
  mBatCount = (groups + 1) * mBatsPerGroup;
  mBats = new Basabasa*[mBatCount];
  for (int i = 0; i < mBatCount; i++) {
    mBats[i] = new Basabasa(*mGobj, this);
    mBats[i]->init();
  }
  sBatSpacing = mGobj->getSetting(5);
  sInitialXRange = mGobj->getSetting(3);
  sInitialYRange = mGobj->getSetting(4);
  mBatInterval = sBatSpacing / mGobj->getSetting(0) / mBatsPerGroup;
}

ObjBasabasa::~ObjBasabasa() {}

void ObjBasabasa::onStart() {
  Basabasa* bat;
  int i;
  for (i = 0; i < mBatCount; i++) {
    bat = mBats[i];
    if (bat->mActive) {
      bat->mActive = false;
      bat->setVisible(false);
      bat->removeEntity();
    }
  }

  mCycleTimer = mInitialTimer;
  mBatsActive = 0;
  mFrame = 0;

  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
      System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO) {
    for (int i = 0; i < 0.5f * (mBatInterval * mBatsPerGroup); i++) {
      update();
      for (int j = 0; j < mBatCount; j++) {
        mBats[j]->update();
      }
    }
  }
}

void ObjBasabasa::drawDebug() {}

void ObjBasabasa::update() {
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode !=
      System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO) {
    if (System::RaceManager::spInstance->timer <= mStartFrame) {
      return;
    }
  } else {
    if (mFrame < mStartFrame) {
      return;
    }
    mFrame++;
  }

  if (mCycleTimer == mInitialTimer + mBatInterval * (mBatsActive % mBatsPerGroup)) {
    Basabasa* bat = mBats[mBatsActive];
    bat->onStart();
    bat->mActive = true;
    bat->setVisible(true);
    bat->initEntity(0.0f);
    mBatsActive++;
    if (mBatsActive % mBatsPerGroup == 0) {
      mCycleTimer = mBatInterval * mBatsPerGroup;
    }
  }

  if (mBatsActive == mBatCount) {
    mBatsActive = 0;
  }
  mCycleTimer++;
}

void ObjBasabasa::loadClipInfo() {}

void ObjBasabasa::loadCollision() {}

void ObjBasabasa::loadRoute() {}

void ObjBasabasa::loadModels() {}

u32 ObjBasabasa::getPropertiesBitfield() { return 3; }
