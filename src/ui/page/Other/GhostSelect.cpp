// The pages of the time trials that list the ghosts of a course.

#include <ui/page/Other/GhostSelect.hpp>

#include <system/RaceConfig.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/page/Menu/StartRace.hpp>
#include <ui/page/Other/ActionLess.hpp>
#include <ui/page/Other/Approve.hpp>
#include <ui/section/SectionMgr.hpp>

using System::RaceConfig;
using System::SaveDataManager;

namespace UI {

enum {
  MESSAGE_ID_PAGE_NUMBER = 0x7d9,
  MESSAGE_ID_NO_GHOSTS = 0xc1d,
  MESSAGE_ID_TITLE = 0xd4f,
  MESSAGE_ID_LOADING = 0x157c,
};

namespace Pages {

NW4R_UT_RTTI_DEF_DERIVED(GhostSelectSupporting, Page);
NW4R_UT_RTTI_DEF_DERIVED(GhostSelect, Page);

static inline AutoEnding* getWaitingPage() {
  return castPage<AutoEnding>(SectionMgr::sInstance->mCurSection->mPages[PAGE_AUTO_ENDING]);
}

static inline Approve* getApprovePage() {
  return castPage<Approve>(SectionMgr::sInstance->mCurSection->mPages[PAGE_APPROVE]);
}

static inline GhostManager* getGhostManager() {
  return castPage<GhostManager>(SectionMgr::sInstance->mCurSection->mPages[PAGE_GHOST_MANAGER]);
}

//! Takes everyone from firstPlayer on out of the race.
static inline void removePlayers(u8 firstPlayer) {
  for (u8 i = firstPlayer; i < 12; i++) {
    RaceConfig::spInstance->mMenuScenario.playerAt(i).mPlayerType = RaceConfig::Player::TYPE_NONE;
  }
}

//! Sets up a race on the chosen course against the ghost that ghostType names.
static inline void setupRace(GhostType ghostType) {
  SectionMgr::sInstance->mSectionParams->mGhostType = ghostType;
  SectionMgr::sInstance->mSectionParams->mCourseId =
      (CourseId)RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId;
  SectionMgr::sInstance->mSectionParams->mLicenseId =
      SaveDataManager::spInstance->getCurrentLicenseId();
  RaceConfig::spInstance->mMenuScenario.mPlayers[1].mPlayerType = RaceConfig::Player::TYPE_NONE;
}

GhostSelectSupporting::GhostSelectSupporting() {}

GhostSelectSupporting::~GhostSelectSupporting() {}

void GhostSelectSupporting::onInit() {
  mManipulatorManager.init(0, false);
  setManipulatorManager(&mManipulatorManager);
  initControlGroup(0);
  setTransitionSound(0, 0);
}

void GhostSelectSupporting::onActivate() {
  mState = SUPPORT_STATE_START;
  mNextPageId = PAGE_NONE;
  if (getGhostManager()->mState != GhostManager::STATE_IDLE) {
    AutoEnding* page = castPage<AutoEnding>(SectionMgr::sInstance->mCurSection->mPages[PAGE_AUTO_ENDING]);
    page->resetText();
    page->setMessageWindowText(MESSAGE_ID_LOADING);
    page->mNextPageId = PAGE_NONE;
    addPageLayer(PAGE_AUTO_ENDING, 0);
    mState = SUPPORT_STATE_LOAD;
  } else {
    showGhosts();
  }
}

void GhostSelectSupporting::beforeEntranceAnimations() { endState(); }

void GhostSelectSupporting::beforeExitAnimations() { endExitState(); }

void GhostSelectSupporting::afterControlUpdate() {
  if (getState() != STATE_ACTIVE) {
    return;
  }
  switch (mState) {
  case SUPPORT_STATE_LOAD:
    if (getGhostManager()->mState == GhostManager::STATE_IDLE) {
      showGhosts();
    }
    break;
  case SUPPORT_STATE_NEXT:
    endStateAnimated(ANIM_NEXT, 0.0f);
    break;
  case SUPPORT_STATE_BACK:
    endStateAnimated(ANIM_BACK, 0.0f);
    break;
  }
}

void GhostSelectSupporting::onResume() {
  if (mState != SUPPORT_STATE_ASK_SOLO) {
    return;
  }
  switch (getApprovePage()->mResult) {
  case Approve::RESULT_APPROVED:
    setupRace(GHOST_BEST_TIME);
    mNextPageId = PAGE_NONE;
    changeSectionBySceneChange(SECTION_TT, ANIM_NEXT, 0.0f);
    mState = SUPPORT_STATE_NEXT;
    break;
  case Approve::RESULT_DECLINED:
    mNextPageId = PAGE_COURSE_SELECT;
    mState = SUPPORT_STATE_BACK;
    break;
  }
}

__declspec(noinline) void GhostSelectSupporting::showGhosts() {
  if (mState == SUPPORT_STATE_LOAD) {
    getWaitingPage()->requestEnd();
  }
  GhostManager* ghostManager = castPage<GhostManager>(SectionMgr::sInstance->mCurSection->mPages[PAGE_GHOST_MANAGER]);
  ghostManager->mList.init((CourseId)RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId);
  if (ghostManager->mList.getCount() > 0) {
    mNextPageId = PAGE_GHOST_SELECT;
    mState = SUPPORT_STATE_NEXT;
  } else {
    Approve* page = castPage<Approve>(SectionMgr::sInstance->mCurSection->mPages[PAGE_APPROVE]);
    page->reset();
    page->setMessageWindowMessage(MESSAGE_ID_NO_GHOSTS);
    addPageLayer(PAGE_APPROVE, 0);
    mState = SUPPORT_STATE_ASK_SOLO;
  }
}

GhostSelect::GhostSelect()
    : mOnRightArrowPressHandler(this, &GhostSelect::onRightArrowPress),
      mOnLeftArrowPressHandler(this, &GhostSelect::onLeftArrowPress),
      mOnChallengeButtonClickHandler(this, &GhostSelect::onChallengeButtonClick),
      mOnWatchButtonClickHandler(this, &GhostSelect::onWatchButtonClick),
      mOnSoloButtonClickHandler(this, &GhostSelect::onSoloButtonClick),
      mOnBackButtonClickHandler(this, &GhostSelect::onBackButtonClick),
      mOnBackPressHandler(this, &GhostSelect::onBackPress) {}

GhostSelect::~GhostSelect() {}

void GhostSelect::onInit() {
  mManipulatorManager.init(1, false);
  setManipulatorManager(&mManipulatorManager);
  mManipulatorManager.setDistanceFunc(1);
  initControlGroup(CONTROL_COUNT);
  addControl(CONTROL_TITLE, &mTitleText, 0);
  addControl(CONTROL_GHOST_INFO, &mGhostInfo, 0);
  addControl(CONTROL_OTHER_GHOST_INFO, &mOtherGhostInfo, 0);
  addControl(CONTROL_ARROWS, &mArrows, 0);
  addControl(CONTROL_PAGE_NUMBER, &mPageNumber, 0);
  addControl(CONTROL_CHALLENGE_BUTTON, &mChallengeButton, 0);
  addControl(CONTROL_WATCH_BUTTON, &mWatchButton, 0);
  addControl(CONTROL_SOLO_BUTTON, &mSoloButton, 0);
  addControl(CONTROL_BACK_BUTTON, &mBackButton, 0);

  mTitleText.load(0);
  mGhostInfo.load("TimeAttackGhostList");
  mOtherGhostInfo.load("TimeAttackGhostList");
  mArrows.load("button", "TimeAttackGhostListArrowRight", "ButtonArrowRight",
               "TimeAttackGhostListArrowLeft", "ButtonArrowLeft", 1, false, false);
  {
    ControlLoader loader(&mPageNumber);
    loader.load("control", "TimeAttackGhostListPageNum", "TimeAttackGhostListPageNum", nullptr);
  }
  mChallengeButton.load("button", "TimeAttackGhostList", "Run", 1, false, false);
  mWatchButton.load("button", "TimeAttackGhostList", "Watch", 1, false, false);
  mSoloButton.load("button", "TimeAttackGhostList", "Alone", 1, false, false);
  mBackButton.load("button", "Back", "ButtonBackPopup", 1, false, true);

  mShownGhostInfo = &mGhostInfo;
  mHiddenGhostInfo = &mOtherGhostInfo;
  mArrows.setRightArrowHandler(mOnRightArrowPressHandler);
  mArrows.setLeftArrowHandler(mOnLeftArrowPressHandler);
  mChallengeButton.setOnClickHandler(mOnChallengeButtonClickHandler, false);
  mWatchButton.setOnClickHandler(mOnWatchButtonClickHandler, false);
  mSoloButton.setOnClickHandler(mOnSoloButtonClickHandler, false);
  mBackButton.setOnClickHandler(mOnBackButtonClickHandler, false);
  mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
  mChallengeButton.selectInitial(0);
  mTitleText.setMessage(MESSAGE_ID_TITLE);
}

void GhostSelect::onActivate() {
  mSelectedControl = CONTROL_CHALLENGE_BUTTON;
  mChallengeButton.selectInitial(0);
  GhostManager* ghostManager = getGhostManager();
  mGhostList = ghostManager->getList();
  if (mGhostList->getCount() > 1) {
    mArrows.setArrowsEnabled(true, true);
  } else {
    mArrows.setArrowsEnabled(false, false);
  }
  mGhostIdx = 0;
  mShownGhostInfo->updateInfo(*mGhostList->getGhostData(mGhostIdx), mGhostList->isNew(mGhostIdx));
  mNextPageId = PAGE_NONE;
  updatePageNumber();
}

inline void GhostSelect::updatePageNumber() {
  Text::Info info;
  info.mIntToPass[0] = mGhostIdx + 1;
  info.mIntToPass[1] = mGhostList->getCount();
  mPageNumber.setMessage(MESSAGE_ID_PAGE_NUMBER, &info);
}

void GhostSelect::beforeEntranceAnimations() {
  mShownGhostInfo->show();
  mHiddenGhostInfo->hide();
}

void GhostSelect::onResume() {
  if (!static_cast<StartRace*>(StartRace::getPageById(PAGE_START_RACE))->mHasButtonBeenPressed) {
    return;
  }
  switch (mSelectedControl) {
  case CONTROL_CHALLENGE_BUTTON:
    removePlayers(2);
    mGhostList->setSectionParamsGhostValues(mGhostIdx);
    getGhostManager()->prepareRaceState(false, false);
    changeSectionBySceneChange(SECTION_TT, ANIM_NEXT, 0.0f);
    break;
  case CONTROL_WATCH_BUTTON:
    removePlayers(1);
    mGhostList->setSectionParamsGhostValues(mGhostIdx);
    castPage<GhostManager>(SectionMgr::sInstance->mCurSection->mPages[PAGE_GHOST_MANAGER])->prepareReplayState();
    SectionMgr::sInstance->mSectionParams->mPlayerMiis.copyMiiFrom(
        SectionMgr::sInstance->mSectionParams->mLocalPlayerMiis, 0, 2);
    changeSectionBySceneChange(SECTION_WATCH_GHOST_FROM_MENU, ANIM_NEXT, 0.0f);
    break;
  case CONTROL_SOLO_BUTTON:
    removePlayers(1);
    setupRace(GHOST_NONE);
    changeSectionBySceneChange(SECTION_TT, ANIM_NEXT, 0.0f);
    break;
  }
}

//! The shown ghost moves out of the way of the next one, which uses the other control.
inline void GhostSelect::swapGhostInfos() {
  GhostInfoControl* shown = mShownGhostInfo;
  mShownGhostInfo = mHiddenGhostInfo;
  mHiddenGhostInfo = shown;
}

void GhostSelect::onRightArrowPress(SheetSelectControl&, u32) {
  if (!areGhostInfosStill()) {
    return;
  }
  mGhostIdx++;
  if (mGhostIdx >= mGhostList->getCount()) {
    mGhostIdx = 0;
  }
  mShownGhostInfo->slideOut(true);
  swapGhostInfos();
  bool isNew = mGhostList->isNew(mGhostIdx);
  mShownGhostInfo->slideIn(*mGhostList->getGhostData(mGhostIdx), isNew, true);
  updatePageNumber();
}

void GhostSelect::onLeftArrowPress(SheetSelectControl&, u32) {
  if (!areGhostInfosStill()) {
    return;
  }
  mGhostIdx--;
  if (mGhostIdx < 0) {
    mGhostIdx = mGhostList->getCount() - 1;
  }
  mShownGhostInfo->slideOut(false);
  swapGhostInfos();
  bool isNew = mGhostList->isNew(mGhostIdx);
  mShownGhostInfo->slideIn(*mGhostList->getGhostData(mGhostIdx), isNew, false);
  updatePageNumber();
}

void GhostSelect::onChallengeButtonClick(PushButton&, u32) {
  mSelectedControl = CONTROL_CHALLENGE_BUTTON;
  addPageLayer(PAGE_START_RACE, 0);
}

void GhostSelect::onWatchButtonClick(PushButton&, u32) {
  mSelectedControl = CONTROL_WATCH_BUTTON;
  addPageLayer(PAGE_START_RACE, 0);
}

void GhostSelect::onSoloButtonClick(PushButton&, u32) {
  mSelectedControl = CONTROL_SOLO_BUTTON;
  addPageLayer(PAGE_START_RACE, 0);
}

void GhostSelect::onBackButtonClick(PushButton& button, u32) {
  mNextPageId = PAGE_COURSE_SELECT;
  endStateAnimated(ANIM_BACK, button.getAnimationFrameSize());
}

void GhostSelect::onBackPress(u32) {
  mNextPageId = PAGE_COURSE_SELECT;
  endStateAnimated(ANIM_BACK, 0.0f);
}

bool GhostSelect::areGhostInfosStill() {
  return mShownGhostInfo->isShown() && mHiddenGhostInfo->isHidden();
}

} // namespace Pages
} // namespace UI
