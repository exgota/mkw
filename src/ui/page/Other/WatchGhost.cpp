// The pages that load a ghost and then ask whether to watch it.

#include <ui/page/Other/PageB1.hpp>
#include <ui/page/Other/WatchGhost.hpp>

#include <system/RaceConfig.hpp>
#include <ui/page/Other/ActionLess.hpp>
#include <ui/page/Other/GhostManager.hpp>
#include <ui/section/SectionMgr.hpp>

typedef System::RaceConfig RaceConfig;

namespace UI {

enum { ENGINE_CLASS_150CC = 2 };

enum {
  MESSAGE_ID_LOADING = 0x10cd,
  MESSAGE_ID_WATCH_GHOST = 0x177c,
};

namespace Pages {

NW4R_UT_RTTI_DEF_DERIVED(PageB1, Page);
NW4R_UT_RTTI_DEF_DERIVED(PageB2, Page);

static inline AutoEnding* getWaitingPage() {
  return castPage<AutoEnding>(SectionMgr::sInstance->mCurSection->mPages[PAGE_AUTO_ENDING]);
}

static inline GhostManager* getGhostManager() {
  return dynamicCast<GhostManager>(SectionMgr::sInstance->mCurSection->mPages[PAGE_GHOST_MANAGER]);
}

PageB1::PageB1() {}

PageB1::~PageB1() {}

void PageB1::onInit() {
  mManipulatorManager.init(0, false);
  setManipulatorManager(&mManipulatorManager);
  initControlGroup(0);
}

void PageB1::onActivate() {
  AutoEnding* page = getWaitingPage();
  page->resetText();
  page->setMessageWindowText(MESSAGE_ID_LOADING);
  addPageLayer(PAGE_AUTO_ENDING, 0);
}

void PageB1::beforeEntranceAnimations() { endState(); }

void PageB1::beforeExitAnimations() { endExitState(); }

void PageB1::afterControlUpdate() {
  if (getGhostManager()->mState == GhostManager::STATE_IDLE) {
    castPage<AutoEnding>(SectionMgr::sInstance->mCurSection->mPages[PAGE_AUTO_ENDING])
        ->requestEnd();
  }
}

void PageB1::onResume() { endStateAnimated(0, 0.0f); }

PageB2::PageB2()
    : mOnOkButtonClick(this, &PageB2::onOkButtonClick),
      mOnBackButtonClick(this, &PageB2::onBackButtonClick),
      mOnBackPress(this, &PageB2::onBackPress) {}

PageB2::~PageB2() {}

void PageB2::onInit() {
  mManipulatorManager.init(1, false);
  setManipulatorManager(&mManipulatorManager);

  initControlGroup(4);
  addControl(0, &mTitleText, 0);
  addControl(1, &mGhostInfo, 0);
  addControl(2, &mOkButton, 0);
  addControl(3, &mBackButton, 0);

  mTitleText.load(0);
  mGhostInfo.load("WatchGhostConfirm");
  mOkButton.load("button", "WatchGhostConfirm", "OK", 1, false, false);
  mBackButton.load("button", "Back", "ButtonBack", 1, false, true);

  mOkButton.setOnClickHandler(mOnOkButtonClick, 0);
  mBackButton.setOnClickHandler(mOnBackButtonClick, 0);
  mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPress, false, false);
  mTitleText.setMessage(MESSAGE_ID_WATCH_GHOST);
  mOkButton.selectInitial(0);
}

void PageB2::onActivate() {
  mOkButton.selectInitial(0);
  GhostManager* ghostManager = getGhostManager();
  const SectionParams* params = SectionMgr::sInstance->mSectionParams;
  mGhostInfo.updateInfo(
      *ghostManager->getGhostData(params->mGhostType, params->mLicenseId, params->mCourseId),
      false);
}

void PageB2::onOkButtonClick(PushButton& button, u32) {
  prepareReplay();
  switch (SectionMgr::sInstance->getSectionId()) {
  case SECTION_RACE_GHOST_FROM_CHAN_BOOT:
    changeSectionBySceneChange(SECTION_WATCH_GHOST_FROM_CHANNEL, 0,
                               button.getAnimationFrameSize());
    break;
  case SECTION_WATCH_REPLAY_FROM_CHAN_BOOT:
    changeSectionBySceneChange(SECTION_WATCH_GHOST_FROM_DOWNLOADS, 0,
                               button.getAnimationFrameSize());
    break;
  }
}

void PageB2::onBackButtonClick(PushButton& button, u32) {
  switch (SectionMgr::sInstance->getSectionId()) {
  case SECTION_RACE_GHOST_FROM_CHAN_BOOT:
    changeSectionBySceneChange(SECTION_TIME_TRIAL_LEADERBOARDS, 1,
                               button.getAnimationFrameSize());
    break;
  case SECTION_WATCH_REPLAY_FROM_CHAN_BOOT:
    changeSectionBySceneChange(SECTION_DOWNLOADED_GHOST_DATA, 1, button.getAnimationFrameSize());
    break;
  }
}

void PageB2::onBackPress(u32) {
  switch (SectionMgr::sInstance->getSectionId()) {
  case SECTION_RACE_GHOST_FROM_CHAN_BOOT:
    changeSectionBySceneChange(SECTION_TIME_TRIAL_LEADERBOARDS, 1, 0.0f);
    break;
  case SECTION_WATCH_REPLAY_FROM_CHAN_BOOT:
    changeSectionBySceneChange(SECTION_DOWNLOADED_GHOST_DATA, 1, 0.0f);
    break;
  }
}

static inline void setPlayerType(RaceConfig::Player& player, RaceConfig::Player::Type type) {
  player.mPlayerType = type;
}

static inline void clearModeFlag(RaceConfig::Settings::ModeFlags flag) {
  RaceConfig::Settings& settings = RaceConfig::spInstance->mMenuScenario.mSettings;
  settings.mModeFlags = (RaceConfig::Settings::ModeFlags)(settings.mModeFlags & ~flag);
}

void PageB2::prepareReplay() {
  getGhostManager()->prepareReplayState();
  for (int i = 1; i < 12; i++) {
    setPlayerType(RaceConfig::spInstance->mMenuScenario.playerAt(i),
                  RaceConfig::Player::TYPE_NONE);
  }
  RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = ENGINE_CLASS_150CC;
  clearModeFlag(RaceConfig::Settings::MODE_FLAG_MIRROR);
  RaceConfig::spInstance->mMenuScenario.mSettings.mCameraMode =
      RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_NO_INTRO;
  RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode =
      RaceConfig::Settings::GAMEMODE_TIME_TRIAL;
  clearModeFlag(RaceConfig::Settings::MODE_FLAG_TEAMS);
}

} // namespace Pages
} // namespace UI
