// Leaves that fly up when a kart drives through a bush. Karts shot from a cannon get another effect.

#include "geo/ObjEffectSpawner.hpp"
#include "kart/KartState.hpp"

extern "C" int strcmp(const char* a, const char* b);


class ObjLeafEffect : public ObjEffectSpawner {
public:
  ObjLeafEffect(const System::MapdataGeoObj& gobj, u32 unused);
  ~ObjLeafEffect() override {}

  void update() override;
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction,
                           EGG::Vector3f& push) override;

  u32 _b8;
  EGG::Effect** mDashEffects; // 0xbc, one per player
  s32 mKind;                  // 0xc0, 0 for leaves
};
static_assert(sizeof(ObjLeafEffect) == 0xc4);

ObjLeafEffect::ObjLeafEffect(const System::MapdataGeoObj& gobj, u32 unused)
    : ObjEffectSpawner(gobj, "\x83\x47\x83\x74\x83\x46\x83\x4e\x83\x67\x97\x74\x82\xc1\x82\xcf") {
  0.0f; // left over from a header function
  1.0f;
  if (strcmp(getName(), "leaf_effect") == 0) {
    loadSound();
    linkSound(0);
    mKind = 0;
    mDashEffects = new EGG::Effect*[System::RaceConfig::spInstance->mRaceScenario.mPlayerCount];
  }
  for (int i = 0; i < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount; i++) {
    if (mKind == 0) {
      mEffects[i] = new EGG::Effect("rk_leaf_effect", 0);
      mDashEffects[i] = new EGG::Effect("rk_leaf_effectDash", 0);
      _b8 = 0;
    }
  }
}

KartReaction ObjLeafEffect::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                        ObjectReaction objectReaction, EGG::Vector3f& push) {
  mIsHit = true;
  push.setZero();
  if (wasJustHit()) {
    if (!isHiddenOnAllScreens(this)) {
      u8 playerIdx = kart->getPlayerIdx();
      u8 isInCannon = kart->kartState()->on(Kart::KART_FLAG_IN_CANNON);
      if ((s8)System::RaceConfig::spInstance->getLocalPlayerCount(playerIdx) != -1) {
        if (isInCannon) {
          mEffects[playerIdx]->create();
        } else {
          mDashEffects[playerIdx]->create();
        }
      }
    }
    if (strcmp(getName(), "leaf_effect") == 0) {
      startSoundLimited(0x2e4, 0.0f);
    } else if (strcmp(getName(), "truckChimSmkW") == 0) {
    }
  }
  return kartReaction;
}

void ObjLeafEffect::update() {
  for (int i = 0; i < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount; i++) {
    if (mEffects[i]) {
      if (mEffects[i]->isAlive()) {
        mEffects[i]->setPos(Kart::KartObjectManager::spInstance->getObject(i)->getPos());
        mEffects[i]->calc();
      }
      if (mDashEffects[i] && mDashEffects[i]->isAlive()) {
        mDashEffects[i]->setPos(Kart::KartObjectManager::spInstance->getObject(i)->getPos());
        mDashEffects[i]->calc();
      }
    }
  }
  endFrame();
}
