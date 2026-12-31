// Chimney smoke of the trucks on Toad's Factory.
#define VEC2_DTOR_INLINE
#include <nw4r/math/mathCast.hpp>

#include "geo/ObjectCollidable.hpp"
#include "geo/course/EggEffect.hpp"
#include "geo/obj/EffectUtil.hpp"
#include "geo/obj/ObjectUtil.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartObjectProxy.hpp"
#include "model/AnmDirector.hpp"
#include "system/RaceConfig.hpp"

extern "C" {
extern u16 lbl_1_bss_4BAA;
}

inline EGG::Vector2f::~Vector2f() {}

class ObjEggEffect : public EGG::Effect {
public:
  explicit ObjEggEffect(const char* name) : EGG::Effect(name, 0) {}
  ~ObjEggEffect() override;
};

static f32 sSmokeDist = 23000.0f;
static f32 sColOffsetY = 2000.0f;

/// Chimney smoke of the trucks on Toad's Factory.
class ObjTruckChimSmk : public ObjectCollidable {
public:
  explicit ObjTruckChimSmk(const System::MapdataGeoObj& gobj);
  ~ObjTruckChimSmk() override;

  void onStart() override;
  void drawDebug() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  virtual u32 vfEC() { return 1; }
  void loadAnimations() override;
  void updateCollision() override;
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                           ObjectReaction objectReaction, EGG::Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction,
                               ObjectReaction objectReaction, EGG::Vector3f& itemSpeed) override;
  void onNormalCollision(Kart::KartObjectProxy* kart) override {}

  bool checkNearbyKart();

  EGG::Effect* mEffA;         // 0xb0
  EGG::Effect* mEffB;         // 0xb4
  ObjEggEffect** mPlayerEffs; // 0xb8
  s32 mDelayFrames;           // 0xbc
  u8 mVariant;                // 0xc0
  u8 _c1[3];
  u32 mFrameCounter;          // 0xc4
  u8 mC8;                     // 0xc8
  bool mActive;               // 0xc9
  bool mPrevActive;           // 0xca
  u8 _cb;
  u32 mHitTimer;              // 0xcc
};
static_assert(sizeof(ObjTruckChimSmk) == 0xd0);

#pragma opt_common_subs off
ObjTruckChimSmk::ObjTruckChimSmk(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "\x89\x8C\x93\xCB\x82\xCC\x89\x8C") {
  0.0f;
  mDelayFrames = gobj.getSetting(0) * 60;
  u8 variant = gobj.getSetting(1);
  mVariant = variant;
  mEffB = nullptr;
  mEffA = nullptr;
  switch ((u32)variant) {
  case 1:
    mEffB = new EGG::Effect("rk_truckChimSmkWCalc", 0);
    break;
  case 2:
    mEffA = new EGG::Effect("rk_truckChimSmkW_A", 0);
    break;
  case 3:
    mEffB = new EGG::Effect("rk_truckChimSmkWCalc", 0);
    break;
  case 4:
    mEffA = new EGG::Effect("rk_truckChimSmkW_B", 0);
    break;
  }

  mPlayerEffs = new ObjEggEffect*[System::RaceConfig::spInstance->mRaceScenario.mPlayerCount];
  for (s32 i = 0; i < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount; i++) {
    if ((s8)System::RaceConfig::spInstance->getLocalPlayerCount((u8)i) != -1) {
      mPlayerEffs[i] = new ObjEggEffect("rk_truckChimSmkW1T");
    } else {
      mPlayerEffs[i] = new ObjEggEffect("rk_truckChimSmkW1TS");
    }
  }
}
#pragma opt_common_subs reset

ObjTruckChimSmk::~ObjTruckChimSmk() {}

inline void ObjTruckChimSmk::loadAnimations() {
  const char* names[] = {"truckChimSmk"};
  AnmType types[] = {ANM_TYPE_TEX_SRT};
  linkAnimations(names, types, 1, nullptr);
}

void ObjTruckChimSmk::onStart() {
  mFrameCounter = 0;
  mC8 = 0;
  mModel->setVisible(false);
  mActive = false;
  mPrevActive = false;
  mHitTimer = 10;
  u8 variant = mVariant;
  if (variant == 0) {
    mModel->setVisible(true);
    mModel->mAnmDirector->play(0, 0.0f, 1.0f);
  } else if (variant == 1) {
    mModel->mAnmDirector->play(0, 0.0f, 1.0f);
    mEffB->create();
    mEffB->setPos(mPosition);
    mEffB->calc();
  } else if (variant == 2 || variant == 4) {
    mEffA->kill();
    mModel = nullptr;
    disableCollision();
    mEffA->setAnimStop(1, false);
  } else if (variant == 3) {
    mEffB->kill();
    mModel = nullptr;
  }
}

void ObjTruckChimSmk::update() {
  bool active = isHiddenOnAllScreens(this);
  mActive = active;
  bool rising = active && !mPrevActive;
  bool falling = !active && mPrevActive;

  if (mVariant == 0) {
    if (active) goto L_after;
  } else if (mVariant == 1) {
    setVisible(false);
    if (mActive) {
      if (mFrameCounter == 1) {
        mEffB->setDisableCalcDraw(true);
      }
    } else {
      if (falling) {
        mEffB->setDisableCalcDraw(false);
      }
      mEffB->create();
      mEffB->setPos(mPosition);
      mEffB->calc();
      if (rising) {
        mEffB->setDisableCalcDraw(true);
      }
    }
  } else if (mVariant == 2 || mVariant == 4) {
    if (mFrameCounter == (u32)mDelayFrames) {
      enableCollision();
    }
    if (falling) {
      mEffA->setDisableDraw(false);
    } else if (rising) {
      mEffA->setDisableDraw(true);
    }
    if (lbl_1_bss_4BAA == 0) {
      if (mFrameCounter == (u32)mDelayFrames) {
        mEffA->create();
        mEffA->setPos(mPosition);
      } else if (mFrameCounter > (u32)mDelayFrames) {
        if (mHitTimer == 0) {
          mEffA->setAnimStop(1, true);
        } else if (mHitTimer == 6) {
          mEffA->setAnimStop(1, false);
        }
        mEffA->calc();
      }
    } else {
      enableCollision();
      mEffA->create();
      mEffA->setPos(mPosition);
      if (mHitTimer == 0) {
        mEffA->setAnimStop(1, true);
      } else if (mHitTimer == 6) {
        mEffA->setAnimStop(1, false);
      }
      mEffA->calc();
    }
  } else if (mVariant == 3) {
    if (!active) {
      if (falling) {
        mEffB->setDisableCalcDraw(false);
      }
      mEffB->create();
      mEffB->setPos(mPosition);
      mEffB->calc();
    }
    if (rising) {
      mEffB->setDisableCalcDraw(true);
    }
  }
L_after:
  mFrameCounter += 1;
  if (mFrameCounter > 2000000u) {
    mFrameCounter = 2000000u;
  }
  mPrevActive = mActive;
  for (s32 i = 0; i < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount; i++) {
    if (mPlayerEffs[i]->isAlive()) {
      mPlayerEffs[i]->setMtx(&Kart::KartObjectManager::spInstance->getObject(i)->getPose());
      mPlayerEffs[i]->calc();
    }
  }
  if (mHitTimer <= 6u) {
    mHitTimer += 1;
  }
}

KartReaction ObjTruckChimSmk::onCollision(Kart::KartObjectProxy* kart, KartReaction defaultHit,
                                          ObjectReaction kartToObj, EGG::Vector3f& outVec) {
  outVec.setZero();
  if (kart->isGhost()) {
    return defaultHit;
  }
  bool active = isHiddenOnAllScreens(this);
  bool fast = nw4r::math::FAbs(kart->getVehicleSpeed()) > 10.0f;
  if (!active && fast) {
    u8 idx = kart->getPlayerIdx();
    mPlayerEffs[idx]->create();
    mPlayerEffs[idx]->setPos(Kart::KartObjectManager::spInstance->getObject(idx)->getPos());
    mPlayerEffs[idx]->calc();
    mHitTimer = 0;
  }
  return defaultHit;
}

ItemReaction ObjTruckChimSmk::onItemCollision(Item::ItemObj* item, ItemReaction defaultHit,
                                              ObjectReaction itemToObj, EGG::Vector3f& outVec) {
  if (item == nullptr) {
    return defaultHit;
  }
  outVec.setZero();
  return defaultHit;
}

void ObjTruckChimSmk::updateCollision() {
  updateMatrix();
  EGG::Matrix34f mtx = mTransform;
  EGG::Vector3f scaled = Vec3_scale(RKSystem_ey, sColOffsetY);
  EGG::Vector3f pos = Vec3_add(mPosition, scaled);
  mtx(0, 3) = pos.x;
  mtx(1, 3) = pos.y;
  mtx(2, 3) = pos.z;
  getCollision()->transform(mtx, mScale);
}

void ObjTruckChimSmk::drawDebug() {}

bool ObjTruckChimSmk::checkNearbyKart() {
  u8 count = System::RaceConfig::spInstance->mRaceScenario.mLocalPlayerCount;
  bool hit = false;
  for (s32 i = 0; i < count; i++) {
    EGG::Vector2f myPos(mPosition.x, mPosition.z);
    f32 kz = Kart::KartObjectManager::spInstance->getObject(i)->getPos().z;
    f32 kx = Kart::KartObjectManager::spInstance->getObject(i)->getPos().x;
    EGG::Vector2f kPos(kx, kz);
    EGG::Vector2f diff = myPos - kPos;
    f32 dx = diff.x;
    f32 dy = diff.y;
    f32 r = sSmokeDist;
    bool closer = (dx * dx + dy * dy < r * r);
    if (closer) {
      hit = true;
    }
  }
  return hit;
}
