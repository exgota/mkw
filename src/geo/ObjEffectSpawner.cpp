#include "geo/ObjEffectSpawner.hpp"

#pragma opt_common_subs off

extern "C" int strcmp(const char* a, const char* b);


ObjEffectSpawner::ObjEffectSpawner(const System::MapdataGeoObj& gobj, const char* debugName)
    : ObjectCollidable(gobj, debugName) {
  0.0f; // left over from a header function
  1.0f;
  mEffects = new EGG::Effect*[System::RaceConfig::spInstance->mRaceScenario.mPlayerCount];
}

void ObjEffectSpawner::onStart() {
  mIsHit = false;
  mWasHit = false;
}

KartReaction ObjEffectSpawner::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                           ObjectReaction objectReaction, EGG::Vector3f& push) {
  mIsHit = true;
  push.setZero();
  if (wasJustHit()) {
    if (!isHiddenOnAllScreens(this)) {
      u8 playerIdx = kart->getPlayerIdx();
      if ((s8)System::RaceConfig::spInstance->getLocalPlayerCount(playerIdx) != -1) {
        mEffects[playerIdx]->create();
      }
    }
    if (strcmp(getName(), "leaf_effect") == 0) {
      startSoundLimited(0x2e4, 0.0f);
    } else if (strcmp(getName(), "truckChimSmkW") == 0) {
    }
  }
  return kartReaction;
}

void ObjEffectSpawner::update() {
  for (int i = 0; i < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount; i++) {
    if (mEffects[i] && mEffects[i]->isAlive()) {
      mEffects[i]->setPos(Kart::KartObjectManager::spInstance->getObject(i)->getPos());
      mEffects[i]->calc();
    }
  }
  endFrame();
}
