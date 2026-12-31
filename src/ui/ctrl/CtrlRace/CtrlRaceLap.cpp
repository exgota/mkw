#include <ui/ctrl/CtrlRace/CtrlRaceLap.hpp>

#include <system/RaceManager.hpp>

namespace UI {

NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceLap, CtrlRaceLap);

const char* CtrlRaceLap::getTypeName() const { return "CtrlRaceLap"; }

void CtrlRaceLap::init() {
  mMaxLap =
      System::RaceManager::spInstance->getPlayer(getPlayerId())->maxLap;
  mAnimator.getAnimationGroupById(0).playAnimationAtFrameAndDisable(
      0, System::RaceManager::spInstance->players[0]->maxLap);
  u8 lapCount = System::RaceManager::spInstance->getLapCount();
  mAnimator.getAnimationGroupById(1).playAnimationAtFrameAndDisable(0,
                                                                    lapCount);
  hudSlotColorEnable("race_null", true);
  hudSlotColorEnable("slash", true);
  hudSlotColorEnable("lap_riight", true);
  hudSlotColorEnable("lap_text", true);
  LayoutUIControl::init();
}

void CtrlRaceLap::onUpdate() {
  updatePausePosition();
  if (mMaxLap != System::RaceManager::spInstance->getPlayer(getPlayerId())->maxLap) {
    mMaxLap =
        System::RaceManager::spInstance->getPlayer(getPlayerId())->maxLap;
    mAnimator.getAnimationGroupById(0).playAnimationAtFrameAndDisable(0,
                                                                      mMaxLap);
  }
}

void CtrlRaceLap::load(const char* variant, u8 hudSlotId) {
  mHudSlotId = hudSlotId;
  ControlLoader loader(this);
  const char* groups[] = {"eAFKartLap", "texture_pattern_0_9_0", nullptr,
                          "eAFGoalLap", "texture_pattern_0_9_1", nullptr,
                          nullptr};
  loader.load("game_image", "lap_number", variant, groups);
}

} // namespace UI
