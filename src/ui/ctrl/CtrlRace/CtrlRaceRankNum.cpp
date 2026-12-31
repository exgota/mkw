#include <ui/ctrl/CtrlRace/CtrlRaceRankNum.hpp>

#include <kart/KartObjectManager.hpp>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>

namespace UI {

NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceRankNum, LayoutUIControl);

enum { GROUP_RANK, GROUP_TRANSITION, GROUP_COLOR };
enum { TRANSITION_CLOSE, TRANSITION_OPEN, TRANSITION_WAIT };

const char* CtrlRaceRankNum::getTypeName() const { return "CtrlRaceRankNum"; }

void CtrlRaceRankNum::init() {
  mAnimator.getAnimationGroupById(GROUP_TRANSITION)
      .playAnimationAtFrame(TRANSITION_OPEN, 0.0f);
  mAnimator.getAnimationGroupById(GROUP_RANK)
      .playAnimationAtFrameAndDisable(0, (f32)mPosition - 1.0f);
  mPlayerId = getPlayerId();
  if ((System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
       System::RaceConfig::Settings::MODE_FLAG_TEAMS) ||
      System::RaceConfig::spInstance->mRaceScenario.mHudCount != 1) {
    hudSlotColorEnable("position", true);
  } else {
    mAnimator.getAnimationGroupById(GROUP_COLOR)
        .playAnimationAtFrameAndDisable(0, 0.0f);
  }
  mPositionPane = mLayout.getPaneByName("position_l_00");
  LayoutUIControl::init();
}

void CtrlRaceRankNum::onUpdate() {
  updatePausePosition();
  u8 position =
      System::RaceManager::spInstance->getPlayer(getPlayerId())->position;
  if (position != mPosition && mPlayerId == getPlayerId()) {
    switch ((s32)mAnimator.getAnimationGroupById(GROUP_TRANSITION).mCurAnimation) {
    case TRANSITION_WAIT:
      mAnimator.getAnimationGroupById(GROUP_TRANSITION)
          .playAnimationAtFrame(TRANSITION_CLOSE, 0.0f);
      break;
    case TRANSITION_OPEN:
      if (!isInactive() && position < mPosition) {
        playSound(0xe5, mHudSlotId);
      } else if (!isInactive()) {
        playSound(0xe6, mHudSlotId);
      }
      mPosition = position;
      mAnimator.getAnimationGroupById(GROUP_RANK)
          .playAnimationAtFrameAndDisable(0, (f32)mPosition - 1.0f);
      break;
    }
  }
  mPlayerId = getPlayerId();
  mPositionPane->SetVisible(Kart::KartObjectManager::spInstance
                                ->getObject(mPlayerId)
                                ->getOobWipeState() == -1);
}

void CtrlRaceRankNum::load(const char* variant, u8 hudSlotId) {
  mHudSlotId = hudSlotId;
  mPosition =
      System::RaceManager::spInstance->getPlayer(getPlayerId())->position;
  ControlLoader loader(this);
  if ((System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
       System::RaceConfig::Settings::MODE_FLAG_TEAMS) ||
      System::RaceConfig::spInstance->mRaceScenario.mHudCount != 1) {
    const char* groups[] = {"eRank",
                            "texure_patten_rank",
                            nullptr,
                            "eRankTransition",
                            "eClose",
                            "eOpen",
                            "eWait",
                            nullptr,
                            nullptr};
    loader.load("game_image", "position_multi", variant, groups);
  } else {
    const char* groups[] = {"eRank",
                            "texure_patten_rank",
                            nullptr,
                            "eRankTransition",
                            "eClose",
                            "eOpen",
                            "eWait",
                            nullptr,
                            "eColor",
                            "default",
                            "blue",
                            "red",
                            nullptr,
                            nullptr};
    loader.load("game_image", "position", variant, groups);
  }
}

bool CtrlRaceRankNum::isInactive() {
  if (isPaused(getSection())) {
    return true;
  }

  bool hasFinished = false;
  if (isOnline(getRaceConfig()) &&
      (System::RaceManager::spInstance->getPlayer(getPlayerId())->flags &
       System::FINISHED)) {
    hasFinished = true;
  }
  return hasFinished;
}

} // namespace UI
