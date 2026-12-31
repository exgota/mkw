// Wario's Gold Mine / Toad's Factory chimney smoke variant with effect spawner base.
#include "geo/ObjEffectSpawner.hpp"
#include "geo/course/EggEffect.hpp"
#include "geo/obj/EffectUtil.hpp"
#include "model/AnmDirector.hpp"
#include "system/RaceConfig.hpp"

class ObjTruckChimSmkW : public ObjEffectSpawner {
public:
  ObjTruckChimSmkW(const System::MapdataGeoObj& gobj, u32 arg);
  ~ObjTruckChimSmkW() override;

  void onStart() override;
  void update() override;
  void loadModels() override;
  void loadAnimations() override;
  void loadCollision() override;
  u32 getDrawPriority() const override { return 17; }
  EGG::Vector3f getSolidityCenter() const override;

  EGG::Effect* mSmokeEffect; // 0xb8
  s32 mMode;                 // 0xbc (0 = model, 1 = smoke effect)
  bool mWasHidden;           // 0xc0
  u8 _c1[3];
  u32 mHitTimer;             // 0xc4
};
static_assert(sizeof(ObjTruckChimSmkW) == 0xc8);

#pragma opt_common_subs off
ObjTruckChimSmkW::ObjTruckChimSmkW(const System::MapdataGeoObj& gobj, u32 arg)
    : ObjEffectSpawner(gobj, "\x89\x8C\x93\xCB\x82\xCC\x89\x8C") {
  0.0f;
  1.0f;
  s16 setting = gobj.getSetting(1);
  if (setting == 0) {
    mMode = 0;
    mSmokeEffect = nullptr;
  } else if (setting == 1) {
    mMode = 1;
    mSmokeEffect = new EGG::Effect("rk_truckChimSmkW_A", 0);
    for (s32 i = 0; i < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount; i++) {
      mEffects[i] = new EGG::Effect("rk_truckChimSmkW1T", 0);
    }
  } else if (setting == 2) {
    mMode = 1;
    mSmokeEffect = new EGG::Effect("rk_truckChimSmkW_B", 0);
    for (s32 i = 0; i < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount; i++) {
      mEffects[i] = new EGG::Effect("rk_truckChimSmkW1T", 0);
    }
  }
}
#pragma opt_common_subs reset

void ObjTruckChimSmkW::loadModels() {
  if (mMode != 0) return;
  Object::loadModels();
}

void ObjTruckChimSmkW::loadAnimations() {
  if (mMode != 0) return;
  const char* names[] = {"truckChimSmkW"};
  AnmType types[] = {ANM_TYPE_TEX_SRT};
  linkAnimations(names, types, 1, nullptr);
}

void ObjTruckChimSmkW::loadCollision() {
  if (mMode != 1) return;
  ObjectCollidable::loadCollision();
}

EGG::Vector3f ObjTruckChimSmkW::getSolidityCenter() const {
  return EGG::Vector3f(0.0f, getCollisionSizeY(), 0.0f);
}

void ObjTruckChimSmkW::onStart() {
  mWasHidden = false;
  mHitTimer = 0;
  if (mMode == 0) {
    mModel->mAnmDirector->play(0, 0.0f, 1.0f);
  } else if (mMode == 1) {
    mSmokeEffect->create();
    mSmokeEffect->setPos(mPosition);
    mSmokeEffect->setAnimStop(1, false);
  }
}

void ObjTruckChimSmkW::update() {
  if (wasJustHit()) {
    mHitTimer = 0;
  }
  if (mMode == 1) {
    ObjEffectSpawner::update();
  }
  if (mMode == 1) {
    bool hidden = isHiddenOnAllScreens(this);
    bool turnOn = hidden && !mWasHidden;
    bool turnOff = !hidden && mWasHidden;
    if (turnOff) {
      mSmokeEffect->setDisableDraw(false);
    } else if (turnOn) {
      mSmokeEffect->setDisableDraw(true);
    }
    if (mHitTimer == 0) {
      mSmokeEffect->setAnimStop(1, true);
    } else if (mHitTimer == 6) {
      mSmokeEffect->setAnimStop(1, false);
    }
    mSmokeEffect->calc();
    mWasHidden = hidden;
    mHitTimer++;
  }
}

ObjTruckChimSmkW::~ObjTruckChimSmkW() {}
