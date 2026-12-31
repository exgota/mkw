// The white clouds of Mushroom Gorge: one "rk_kinokoClouds" effect at the world origin.
#include <effect/WhiteFog.hpp>
#include <system/RaceConfig.hpp>

extern "C" const EGG::Vector3f lbl_802A4100;

namespace Effects {

WhiteFog::WhiteFog() {
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId ==
      System::MUSHROOM_GORGE) {
    mEffect = new EGG::Effect("rk_kinokoClouds", 0);
  }
}

WhiteFog::~WhiteFog() {}

// Keeps the fog alive during a race that has it
void WhiteFog::update() {
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId ==
      System::MUSHROOM_GORGE) {
    mEffect->create();
    mEffect->setPos(lbl_802A4100);
    mEffect->calc();
  }
}

void WhiteFog::updateEffect() {
  mEffect->create();
  mEffect->setPos(lbl_802A4100);
  mEffect->calc();
}

void WhiteFog::kill() {
  mEffect->kill();
}

} // namespace Effects
