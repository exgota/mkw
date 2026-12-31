// Dead leaves that whirl up around local players inside an AREA with setting 1.

#include "geo/ObjectCollidable.hpp"
#include "geo/obj/EffectUtil.hpp"

/// First area of the type after `startIdx` that contains the position, -1 for none.


class ObjEnvKarehaUp : public ObjectCollidable {
public:
  ObjEnvKarehaUp(const System::MapdataGeoObj& gobj, u32 unused);
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void loadCollision() override {}
  ~ObjEnvKarehaUp() override {}

  EGG::Effect** mEffects; // 0xb0, null for remote players
  u8 mPlayerCount;        // 0xb4
};
static_assert(sizeof(ObjEnvKarehaUp) == 0xb8);

ObjEnvKarehaUp::ObjEnvKarehaUp(const System::MapdataGeoObj& gobj, u32 unused)
    : ObjectCollidable(gobj, "\x8c\xcd\x97\x74\x8f\xe3\x8f\xb8") {
  0.0f; // left over from a header function
  1.0f;
  mPlayerCount = System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
  mEffects = new EGG::Effect*[mPlayerCount];
  for (u8 i = 0; i < mPlayerCount; i++) {
    if (Kart::KartObjectManager::spInstance->getObject(i)->isLocal()) {
      mEffects[i] = new EGG::Effect("rk_EnvKarehaUp", 0);
    } else {
      mEffects[i] = nullptr;
    }
  }
}

void ObjEnvKarehaUp::update() {
  for (u8 i = 0; i < mPlayerCount; i++) {
    if (Kart::KartObjectManager::spInstance->getObject(i)->isLocal()) {
      const EGG::Vector3f& kartPos = Kart::KartObjectManager::spInstance->getObject(i)->getPos();
      s16 areaIdx = System::CourseMap::instance()->findArea(kartPos, -1, 1);
      s16 setting = 0;
      if (areaIdx != -1) {
        setting = System::CourseMap::instance()->getArea(areaIdx)->getData()->parameters[0];
      }
      if (areaIdx != -1 && setting == 1) {
        mEffects[i]->create();
        mEffects[i]->setPos(mPosition);
        ((EffectMgrView*)sInstance__Q27Effects3Mgr)->mPlayers[i]->mIsInLeaves = true;
      } else {
        mEffects[i]->fade();
      }
      mEffects[i]->calc();
    }
  }
}
