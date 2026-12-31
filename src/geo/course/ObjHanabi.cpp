// Fireworks. Grand Prix intro only: fires once after the delay in setting 0.

#include "CourseRace.hpp"
#include "EggEffect.hpp"
#include "geo/ObjectCollidable.hpp"

#pragma opt_common_subs off

class ObjHanabi : public ObjectCollidable {
public:
  ObjHanabi(const System::MapdataGeoObj& gobj);
  virtual ~ObjHanabi();
  virtual void onStart();
  virtual void update();
  virtual u32 getPropertiesBitfield();
  virtual void loadModels();
  virtual void loadClipInfo();
  virtual void loadAnimations();
  virtual void loadCollision();

  void LoadDelay();
  void Fire();

  s32 mDelay;           // _b0
  EGG::Effect* mEffect; // _b4
};

ObjHanabi::ObjHanabi(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj) {
  0.0f; // left over from a header function
  mEffect = new EGG::Effect("rk_stHanabi", 0);
}

ObjHanabi::~ObjHanabi() {}

void ObjHanabi::onStart() {
  LoadDelay();
  loadSound();
  linkSound(0);
}

void ObjHanabi::LoadDelay() { mDelay = mGobj->getSetting(0); }

void ObjHanabi::update() {
  const System::RaceConfig::Scenario& race =
      System::RaceConfig::spInstance->mRaceScenario;
  if (race.mSettings.mCameraMode ==
          System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO &&
      race.mSettings.mGameMode ==
          System::RaceConfig::Settings::GAMEMODE_GRAND_PRIX) {
    if (--mDelay == 0) {
      Fire();
    }
  }
}

void ObjHanabi::Fire() {
  mEffect->create();
  mEffect->setPos(mPosition);
  mEffect->calc();
  startSoundLimited(0x1d2, 0.0f);
  for (int i = 0; i < Kart::KartObjectManager::spInstance->getCount(); i++) {
    u8 playerIdx = Kart::KartObjectManager::spInstance->getObject(i)->getPlayerIdx();
    System::RaceManager::spInstance->players[playerIdx]
        ->kpadPlayer->requestRumble(0x23, true, 1.0f);
  }
}

void ObjHanabi::loadClipInfo() {}
void ObjHanabi::loadCollision() {}
void ObjHanabi::loadAnimations() {}
void ObjHanabi::loadModels() {}
u32 ObjHanabi::getPropertiesBitfield() { return PROPERTY_UPDATE; }
