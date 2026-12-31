// The menu of the Mario Kart Channel and the two pages behind it: the choice between a ghost race and the list of
// downloaded ghosts, and the choice between the rankings of the time trials and those of the competitions.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/page/Other/Channel.hpp>

#include <system/ChannelInstaller.hpp>
#include <system/GhostFile.hpp>
#include <system/Nwc24Manager.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/page/Other/Message.hpp>
#include <ui/section/Section.hpp>
#include <ui/section/SectionMgr.hpp>
#include <util/Random.hpp>

using System::ChannelInstaller;
using System::CompetitionWrapper;
using System::ptr_Nwc24Manager;
using System::SaveDataManager;

//! A ghost that everybody can download for a while.
struct SpecialGhost {
  s32 mCourseId; // 0x00
  u8 _04[0x70 - 0x04];
};

struct SpecialGhostList {
  s32 mCount;
  SpecialGhost mGhosts[1];
};

extern "C" {
u64 DWC_CreateFriendKey(const void* userData);
const SpecialGhostList* ServerMgr_getSpecialGhostInfo(void* nwc24Manager);
bool SaveDataManager_getLongitude(SaveDataManager* manager, u16* latitude); // false if the location is not known
}

namespace UI {

enum {
  MESSAGE_ID_GHOST_RACE_WINS = 0x13a1,
  MESSAGE_ID_FRIEND_CODE = 0x83e,
  MESSAGE_ID_GHOST_RACE_HELP = 0x10d9,
  MESSAGE_ID_TITLE = 0x1388,
  MESSAGE_ID_RANKING_TITLE = 0x138a,
  MESSAGE_ID_GHOST_TITLE = 0x13bb,
  MESSAGE_ID_FRIENDS_HELP = 0x13c4,
  MESSAGE_ID_RANKING_HELP = 0x13c5,
  MESSAGE_ID_GHOST_LIST_HELP = 0x13c6,
  MESSAGE_ID_COMPETITION_HELP = 0x13c7,
  MESSAGE_ID_GHOST_HELP = 0x13c8,
  MESSAGE_ID_TIME_TRIAL_RANKING_HELP = 0x13ca,
  MESSAGE_ID_COMPETITION_RANKING_HELP = 0x13cc,
  MESSAGE_ID_NO_COMPETITION_RANKING = 0x1996,
  MESSAGE_ID_FIRST_COMPETITION_NOT_OVER = 0x1999,
  MESSAGE_ID_NO_COMPETITION = 0x19c8,
  MESSAGE_ID_COMPETITION_OVER = 0x19c9,
};

enum {
  NOTIFY_ANIMATION_HIDDEN,
  NOTIFY_ANIMATION_SHOW,
  NOTIFY_ANIMATION_VISIBLE,
  NOTIFY_ANIMATION_HIDE,
};

enum { RANKING_AREA_LICENSE, RANKING_AREA_WORLD = 2 };

enum { COURSE_COUNT = 32 };

NW4R_UT_RTTI_DEF_DERIVED(NotifyButton, PushButton);

namespace Pages {
NW4R_UT_RTTI_DEF_DERIVED(Channel, Page);
NW4R_UT_RTTI_DEF_DERIVED(ChannelGhostChoice, Page);
NW4R_UT_RTTI_DEF_DERIVED(ChannelRankingChoice, Page);

static inline MessageBoxTransparent* getMessagePage() {
  return castPage<MessageBoxTransparent>(
      SectionMgr::sInstance->mCurSection->mPages[PAGE_MESSAGE_BOX_TRANSPARENT]);
}

static inline SectionId getPrevSectionId() { return SectionMgr::sInstance->mPrevSectionId; }

static inline ChannelGhostChoice* getGhostChoicePage() {
  return castPage<ChannelGhostChoice>(
      SectionMgr::sInstance->mCurSection->mPages[PAGE_CHANNEL_GHOST_CHOICE]);
}
} // namespace Pages

const char* NotifyButton::getTypeName() const { return "NotifyButton"; }

NotifyButton::NotifyButton() {}

NotifyButton::~NotifyButton() {}

void NotifyButton::load() {
  const char* animations[] = {"Visible", "Hide", "HideToShow", "Show", "ShowToHide", nullptr, nullptr};
  loadWithAnims(animations, "button", "NotifyButton", "Notify", 1, false);
  getAnimationGroup().playAnimationAtFrame(NOTIFY_ANIMATION_HIDDEN, 0.0f);
}

void NotifyButton::initSelf() {
  checkNotices();
  mNotice = NOTICE_NONE;
  for (s32 i = 0; i < NOTICE_COUNT; i++) {
    if (mHasNotice[i]) {
      mNotice = i;
      break;
    }
  }
  if (mNotice < 0) {
    mIsHidden = true;
    getAnimationGroup().playAnimationAtFrame(NOTIFY_ANIMATION_HIDDEN, 0.0f);
  } else {
    mIsHidden = false;
    updateText();
    mTimer = SHOW_DURATION;
    getAnimationGroup().playAnimationAtFrame(NOTIFY_ANIMATION_SHOW, 0.0f);
  }
  setPlayerBitfield(0);
}

void NotifyButton::onUpdate() {
  switch (getAnimationGroup().mCurAnimation) {
  case NOTIFY_ANIMATION_VISIBLE:
    if (--mTimer < 0 && !isSelected()) {
      s32 next = mNotice;
      for (s32 i = 1; i < NOTICE_COUNT; i++) {
        s32 notice = (i + mNotice) % NOTICE_COUNT;
        if (mHasNotice[notice]) {
          next = notice;
          break;
        }
      }
      if (next != mNotice) {
        getAnimationGroup().playAnimationAtFrame(NOTIFY_ANIMATION_HIDE, 0.0f);
        setPlayerBitfield(0);
      } else {
        mTimer = SHOW_DURATION;
        setPlayerBitfield(1);
      }
    } else {
      setPlayerBitfield(1);
    }
    break;
  case NOTIFY_ANIMATION_HIDDEN:
    if (mNotice >= 0) {
      s32 next = mNotice;
      for (s32 i = 1; i < NOTICE_COUNT; i++) {
        s32 notice = (i + mNotice) % NOTICE_COUNT;
        if (mHasNotice[notice]) {
          next = notice;
          break;
        }
      }
      mNotice = next;
      updateText();
      getAnimationGroup().playAnimationAtFrame(NOTIFY_ANIMATION_SHOW, 0.0f);
      mTimer = SHOW_DURATION;
      setPlayerBitfield(0);
    }
    break;
  case NOTIFY_ANIMATION_HIDE:
  case NOTIFY_ANIMATION_SHOW:
    setPlayerBitfield(0);
    break;
  }
}

void NotifyButton::onClick(u32 hudSlotId, u32 r5) {
  SectionId sectionId = SECTION_NONE;
  switch (mNotice) {
  case NOTICE_DATA_OUTDATED:
    sectionId = SECTION_DOWNLOAD_LATEST_DATA;
    break;
  case NOTICE_FRIEND_CHALLENGE:
    sectionId = SECTION_DOWNLOADED_GHOST_DATA;
    break;
  case NOTICE_SPECIAL_GHOST:
  case NOTICE_WORLD_RECORDS:
  case NOTICE_FRIEND_RECORDS:
    sectionId = SECTION_TIME_TRIAL_LEADERBOARDS;
    switch (mNotice) {
    case NOTICE_SPECIAL_GHOST: {
      const SpecialGhostList* list = ServerMgr_getSpecialGhostInfo(ptr_Nwc24Manager);
      Util::Random random;
      s32 courseId = list->mGhosts[random.nextU32(list->mCount)].mCourseId;
      SectionMgr::sInstance->mSectionParams->mRankingCourseId = (CourseId)courseId;
      SectionMgr::sInstance->mSectionParams->mRankingArea = RANKING_AREA_WORLD;
      break;
    }
    case NOTICE_WORLD_RECORDS:
      SectionMgr::sInstance->mSectionParams->mRankingCourseId = (CourseId)0;
      SectionMgr::sInstance->mSectionParams->mRankingArea = RANKING_AREA_WORLD;
      break;
    case NOTICE_FRIEND_RECORDS: {
      Util::Random random;
      s32 courseId;
      do {
        courseId = random.nextU32(COURSE_COUNT);
      } while (!ptr_Nwc24Manager->hasNewRecord(courseId));
      SectionMgr::sInstance->mSectionParams->mRankingCourseId = (CourseId)courseId;
      SectionMgr::sInstance->mSectionParams->mRankingArea = RANKING_AREA_LICENSE;
      break;
    }
    }
    break;
  case NOTICE_COMPETITION:
    sectionId = SECTION_TOURNAMENT_2;
    break;
  case NOTICE_GHOST_RACE:
    sectionId = SECTION_GHOST_RACE_WITH_DATA;
    break;
  case NOTICE_ADD_CHANNEL:
    sectionId = SECTION_INSTALL_CHANNEL;
    break;
  case NOTICE_MESSAGE_SERVICE:
    sectionId = SECTION_JOIN_MESSAGE_SERVICE;
    break;
  case NOTICE_CHOOSE_REGION:
    sectionId = SECTION_CHOOSE_REGION;
    break;
  case NOTICE_INVITE_FRIENDS:
    sectionId = SECTION_INVITE_FRIENDS_MSG_BOARD;
    break;
  }
  Page* page = getPage();
  page->changeSectionBySceneChange(sectionId, 0, getAnimationFrameSize());
}

u32 NotifyButton::getDescription() const {
  switch (mNotice) {
  case NOTICE_DATA_OUTDATED:
    return 0x196e;
  case NOTICE_FRIEND_CHALLENGE:
    return 0x1964;
  case NOTICE_SPECIAL_GHOST:
    return 0x1965;
  case NOTICE_COMPETITION:
    return 0x1966;
  case NOTICE_WORLD_RECORDS:
    return 0x1967;
  case NOTICE_GHOST_RACE:
    return 0x1968;
  case NOTICE_FRIEND_RECORDS:
    return 0x1969;
  case NOTICE_ADD_CHANNEL:
    return 0x196a;
  case NOTICE_MESSAGE_SERVICE:
    return 0x196b;
  case NOTICE_CHOOSE_REGION:
    return 0x196c;
  case NOTICE_INVITE_FRIENDS:
    return 0x196d;
  }
  return 0;
}

static inline bool isLocationKnown() {
  u16 latitude;
  return SaveDataManager_getLongitude(SaveDataManager::spInstance, &latitude);
}

void NotifyButton::checkNotices() {
  mHasNotice[NOTICE_DATA_OUTDATED] = ptr_Nwc24Manager->isDataOutdated();
  mHasNotice[NOTICE_FRIEND_CHALLENGE] =
      SectionMgr::sInstance->mSectionParams
          ->mHasNewFriendChallenge[SaveDataManager::spInstance->getCurrentLicenseId()];
  mHasNotice[NOTICE_SPECIAL_GHOST] =
      ServerMgr_getSpecialGhostInfo(ptr_Nwc24Manager) && ServerMgr_getSpecialGhostInfo(ptr_Nwc24Manager)->mCount > 0;
  CompetitionWrapper competition;
  mHasNotice[NOTICE_COMPETITION] =
      getCompetitionWrapper(ptr_Nwc24Manager, &competition) == true &&
      competition.state == CompetitionWrapper::STATE_OPEN;
  mHasNotice[NOTICE_WORLD_RECORDS] = false;
  Pages::ChannelGhostChoice* page = Pages::getGhostChoicePage();
  if (page) {
    mHasNotice[NOTICE_GHOST_RACE] = page->hasOpponentGhost();
  } else {
    mHasNotice[NOTICE_GHOST_RACE] = false;
  }
  for (s32 i = 0; i < COURSE_COUNT; i++) {
    if (ptr_Nwc24Manager->hasNewRecord(i)) {
      mHasNotice[NOTICE_FRIEND_RECORDS] = true;
      break;
    }
  }
  mHasNotice[NOTICE_ADD_CHANNEL] =
      ChannelInstaller::sInstance->getState(ChannelInstaller::CHANNEL_MARIO_KART) ==
      ChannelInstaller::STATE_CAN_INSTALL;
  mHasNotice[NOTICE_MESSAGE_SERVICE] = SaveDataManager::spInstance->getMessageServiceFlag() == 0;
  mHasNotice[NOTICE_CHOOSE_REGION] = SaveDataManager::spInstance->isLocationShared() && !isLocationKnown();
  mHasNotice[NOTICE_INVITE_FRIENDS] = ptr_Nwc24Manager->canInviteFriends();
}

void NotifyButton::updateText() {
  u32 messageId;
  switch (mNotice) {
  case NOTICE_DATA_OUTDATED:
    messageId = 0x190a;
    break;
  case NOTICE_FRIEND_CHALLENGE:
    messageId = 0x1900;
    break;
  case NOTICE_SPECIAL_GHOST:
    messageId = 0x1901;
    break;
  case NOTICE_COMPETITION:
    messageId = 0x1902;
    break;
  case NOTICE_WORLD_RECORDS:
    messageId = 0x1903;
    break;
  case NOTICE_GHOST_RACE:
    messageId = 0x1904;
    break;
  case NOTICE_FRIEND_RECORDS:
    messageId = 0x1905;
    break;
  case NOTICE_ADD_CHANNEL:
    messageId = 0x1906;
    break;
  case NOTICE_MESSAGE_SERVICE:
    messageId = 0x1907;
    break;
  case NOTICE_CHOOSE_REGION:
    messageId = 0x1908;
    break;
  case NOTICE_INVITE_FRIENDS:
    messageId = 0x1909;
    break;
  default:
    messageId = 0;
    break;
  }
  setTextBoxMessage("text", messageId);
  setTextBoxMessage("text_light_01", messageId);
  setTextBoxMessage("text_light_02", messageId);
}

namespace Pages {

enum {
  CHANNEL_BUTTON_FRIENDS = 1,
  CHANNEL_BUTTON_RANKING,
  CHANNEL_BUTTON_GHOST,
  CHANNEL_BUTTON_COMPETITION,
  CHANNEL_BUTTON_NOTIFY,
  CHANNEL_BUTTON_BACK,
};

Channel::Channel()
    : mOnButtonClickHandler(this, &Channel::onButtonClick),
      mOnButtonSelectHandler(this, &Channel::onButtonSelect),
      mOnBackPressHandler(this, &Channel::onBackPress) {}

Channel::~Channel() {}

void Channel::onInit() {
  mNextPage = PAGE_NONE;
  mLicenseCount = 0;
  for (u8 i = 0; i < 4; i++) {
    if (SaveDataManager::spInstance->hasLicense(i)) {
      mLicenseCount++;
    }
  }

  mManipulatorManager.init(1, false);
  setManipulatorManager(&mManipulatorManager);
  mManipulatorManager.setDistanceFunc(1);
  mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);

  initControlGroup(8);
  addControl(0, &mTitleText, 0);
  mTitleText.load(0);
  mTitleText.setMessage(MESSAGE_ID_TITLE);

  addControl(CHANNEL_BUTTON_FRIENDS, &mFriendsButton, 0);
  mFriendsButton.load("button", "ChannelMenuFriendList", "FriendList", 1, false, false);
  mFriendsButton.mButtonId = CHANNEL_BUTTON_FRIENDS;
  mFriendsButton.setOnClickHandler(mOnButtonClickHandler, false);
  mFriendsButton.setOnSelectHandler(mOnButtonSelectHandler);
  mMiiGroup.init(1, 0x10, nullptr);
  mMiiGroup.copyMiiFrom(SectionMgr::sInstance->mSectionParams->mLocalPlayerMiis, 0, 0);
  mFriendsButton.setMiiPane("mii", mMiiGroup, 0, 4);
  mFriendsButton.setMiiPane("mii_c_down", mMiiGroup, 0, 4);
  u64 friendCode = DWC_CreateFriendKey(&SaveDataManager::spInstance->getCurrentLicense()->dwcUserData());
  if (friendCode == 0) {
    mFriendsButton.resetTextBoxMessage("id");
    mFriendsButton.resetTextBoxMessage("id_c_down");
  } else {
    Text::Info info;
    info.mIntToPass[0] = friendCode / 10000 / 10000 % 10000;
    info.mIntToPass[1] = friendCode / 10000 % 10000;
    info.mIntToPass[2] = friendCode % 10000;
    mFriendsButton.setTextBoxMessage("id", MESSAGE_ID_FRIEND_CODE, &info);
    mFriendsButton.setTextBoxMessage("id_c_down", MESSAGE_ID_FRIEND_CODE, &info);
  }

  addControl(CHANNEL_BUTTON_RANKING, &mRankingButton, 0);
  mRankingButton.load("button", "ChannelMenu", "Ranking", 1, false, false);
  mRankingButton.mButtonId = CHANNEL_BUTTON_RANKING;
  mRankingButton.setOnClickHandler(mOnButtonClickHandler, false);
  mRankingButton.setOnSelectHandler(mOnButtonSelectHandler);

  addControl(CHANNEL_BUTTON_GHOST, &mGhostButton, 0);
  mGhostButton.load("button", "ChannelMenu", "Ghost", 1, false, false);
  mGhostButton.mButtonId = CHANNEL_BUTTON_GHOST;
  mGhostButton.setOnClickHandler(mOnButtonClickHandler, false);
  mGhostButton.setOnSelectHandler(mOnButtonSelectHandler);

  addControl(CHANNEL_BUTTON_COMPETITION, &mCompetitionButton, 0);
  mCompetitionButton.load("button", "ChannelMenu", "TrialEvent", 1, false, false);
  mCompetitionButton.mButtonId = CHANNEL_BUTTON_COMPETITION;
  mCompetitionButton.setOnClickHandler(mOnButtonClickHandler, false);
  mCompetitionButton.setOnSelectHandler(mOnButtonSelectHandler);

  addControl(CHANNEL_BUTTON_NOTIFY, &mNotifyButton, 0);
  mNotifyButton.load();
  mNotifyButton.mButtonId = CHANNEL_BUTTON_NOTIFY;
  mNotifyButton.setOnSelectHandler(mOnButtonSelectHandler);

  addControl(CHANNEL_BUTTON_BACK, &mBackButton, 0);
  mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
  mBackButton.mButtonId = CHANNEL_BUTTON_BACK;
  mBackButton.setOnClickHandler(mOnButtonClickHandler, false);
  mBackButton.setOnSelectHandler(mOnButtonSelectHandler);

  addControl(7, &mInstructionText, 0);
  mInstructionText.load();

  // Start at the button that leads to the previous section.
  switch (getPrevSectionId()) {
  case SECTION_FRIENDS_LIST_1:
  case SECTION_FRIENDS_LIST_2:
  case SECTION_WII_MENU_FRIENDS_LIST:
    mFriendsButton.selectInitial(0);
    mInstructionText.setMessage(MESSAGE_ID_FRIENDS_HELP);
    break;
  case SECTION_GHOST_RACE_WITH_DATA:
  case SECTION_GHOST_RACE_WITHOUT_DATA:
  case SECTION_GHOST_RACE_NEXT_RACE:
  case SECTION_DOWNLOADED_GHOST_DATA:
  case SECTION_WII_MENU_GHOST_RACE:
  case SECTION_WII_MENU_DOWNLOADED_GHOSTS:
    mGhostButton.selectInitial(0);
    mInstructionText.setMessage(MESSAGE_ID_GHOST_HELP);
    break;
  case SECTION_TIME_TRIAL_LEADERBOARDS:
  case SECTION_TOURNAMENT_LEADERBOARDS:
  case SECTION_WII_MENU_TIME_TRIAL_LEADERBOARDS:
  case SECTION_WII_MENU_TOURNAMENT_LEADERBOARDS:
    mRankingButton.selectInitial(0);
    mInstructionText.setMessage(MESSAGE_ID_RANKING_HELP);
    break;
  case SECTION_TOURNAMENT_2:
  case SECTION_TOURNAMENT_CHANGE_CHARA:
  case SECTION_TOURNAMENT_SUBMIT_RECORD:
  case SECTION_WII_MENU_TOURNAMENT:
    mCompetitionButton.selectInitial(0);
    mInstructionText.setMessage(MESSAGE_ID_COMPETITION_HELP);
    break;
  default:
    mFriendsButton.selectInitial(0);
    mInstructionText.setMessage(MESSAGE_ID_FRIENDS_HELP);
    break;
  }
}

void Channel::onDispose() {}

void Channel::onActivate() {
  mNextPage = PAGE_NONE;
  if (mAnimDirection == ANIM_NEXT) {
    mFriendsButton.selectInitial(0);
    mInstructionText.setMessage(MESSAGE_ID_FRIENDS_HELP);
  }
}

void Channel::onButtonClick(PushButton& button, u32 hudSlotId) {
  switch (button.mButtonId) {
  case CHANNEL_BUTTON_FRIENDS:
    switch (Section::func_80631c10(SectionMgr::sInstance->getSectionId())) {
    case 1:
      changeSectionBySceneChange(SECTION_FRIENDS_LIST_1, 0, button.getAnimationFrameSize());
      break;
    case 2:
      changeSectionBySceneChange(SECTION_WII_MENU_FRIENDS_LIST, 0, button.getAnimationFrameSize());
      break;
    }
    break;
  case CHANNEL_BUTTON_RANKING:
    mNextPage = PAGE_CHANNEL_RANKING_CHOICE;
    endStateAnimated(0, button.getAnimationFrameSize());
    break;
  case CHANNEL_BUTTON_GHOST:
    mNextPage = PAGE_CHANNEL_GHOST_CHOICE;
    endStateAnimated(0, button.getAnimationFrameSize());
    break;
  case CHANNEL_BUTTON_COMPETITION: {
    CompetitionWrapper competition;
    bool isKnown = ptr_Nwc24Manager->getCompetition(&competition);
    if (isKnown == true && competition.state == CompetitionWrapper::STATE_OPEN) {
      changeSectionBySceneChange(SECTION_TOURNAMENT_2, 0, button.getAnimationFrameSize());
    } else {
      MessageBoxTransparent* page = getMessagePage();
      page->reset();
      if (isKnown == true && competition.state == CompetitionWrapper::STATE_CLOSED) {
        page->setMessageWindowText(MESSAGE_ID_COMPETITION_OVER);
      } else {
        page->setMessageWindowText(MESSAGE_ID_NO_COMPETITION);
      }
      addPageLayer(PAGE_MESSAGE_BOX_TRANSPARENT, 0);
      button.setClickSoundId(0);
    }
    break;
  }
  case CHANNEL_BUTTON_BACK:
    changeSectionBySceneChange(SECTION_MAIN_MENU_FROM_MENU, 1, button.getAnimationFrameSize());
    break;
  }
}

void Channel::onButtonSelect(PushButton& button, u32 hudSlotId) {
  switch (button.mButtonId) {
  case CHANNEL_BUTTON_FRIENDS:
    mInstructionText.setMessage(MESSAGE_ID_FRIENDS_HELP);
    break;
  case CHANNEL_BUTTON_RANKING:
    mInstructionText.setMessage(MESSAGE_ID_RANKING_HELP);
    break;
  case CHANNEL_BUTTON_GHOST:
    mInstructionText.setMessage(MESSAGE_ID_GHOST_HELP);
    break;
  case CHANNEL_BUTTON_COMPETITION:
    mInstructionText.setMessage(MESSAGE_ID_COMPETITION_HELP);
    break;
  case CHANNEL_BUTTON_BACK:
    mInstructionText.setMessage(0);
    break;
  case CHANNEL_BUTTON_NOTIFY:
    mInstructionText.setMessage(mNotifyButton.getDescription());
    break;
  }
}

void Channel::onBackPress(u32 hudSlotId) { changeSectionBySceneChange(SECTION_MAIN_MENU_FROM_MENU, 1, 0.0f); }

void Channel::leave(f32 delay) { changeSectionBySceneChange(SECTION_MAIN_MENU_FROM_MENU, 1, delay); }

enum { GHOST_BUTTON_RACE = 1, GHOST_BUTTON_LIST, GHOST_BUTTON_BACK };

ChannelGhostChoice::ChannelGhostChoice()
    : mOnButtonClickHandler(this, &ChannelGhostChoice::onButtonClick),
      mOnButtonSelectHandler(this, &ChannelGhostChoice::onButtonSelect),
      mOnBackPressHandler(this, &ChannelGhostChoice::onBackPress) {}

ChannelGhostChoice::~ChannelGhostChoice() {}

void ChannelGhostChoice::onInit() {
  mManipulatorManager.init(1, false);
  setManipulatorManager(&mManipulatorManager);
  mManipulatorManager.setDistanceFunc(2);
  mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);

  initControlGroup(5);
  addControl(0, &mTitleText, 0);
  mTitleText.load(0);
  mTitleText.setMessage(MESSAGE_ID_GHOST_TITLE);

  addControl(GHOST_BUTTON_RACE, &mGhostRaceButton, 0);
  mGhostRaceButton.load("button", "GhostMenuGhostBattle", "ButtonGhostBattle", 1, false, false);
  mGhostRaceButton.mButtonId = GHOST_BUTTON_RACE;
  mGhostRaceButton.setOnClickHandler(mOnButtonClickHandler, false);
  mGhostRaceButton.setOnSelectHandler(mOnButtonSelectHandler);
  Text::Info info;
  info.mIntToPass[0] = SaveDataManager::spInstance->getCurrentLicense()->ghostRaceWins();
  mGhostRaceButton.setTextBoxMessage("go", MESSAGE_ID_GHOST_RACE_WINS, &info);

  addControl(GHOST_BUTTON_LIST, &mGhostListButton, 0);
  mGhostListButton.load("button", "GhostMenu", "ButtonGhostList", 1, false, false);
  mGhostListButton.mButtonId = GHOST_BUTTON_LIST;
  mGhostListButton.setOnClickHandler(mOnButtonClickHandler, false);
  mGhostListButton.setOnSelectHandler(mOnButtonSelectHandler);

  addControl(GHOST_BUTTON_BACK, &mBackButton, 0);
  mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
  mBackButton.mButtonId = GHOST_BUTTON_BACK;
  mBackButton.setOnClickHandler(mOnButtonClickHandler, false);
  mBackButton.setOnSelectHandler(mOnButtonSelectHandler);

  addControl(4, &mInstructionText, 0);
  mInstructionText.load();

  SectionMgr::sInstance->mRksysRequester->requestGetDLdGhost(GROUP_GHOST_RACE, 0, (CourseId)-1, false);
  SectionMgr::sInstance->mRksysRequester->handleAllRequests();
  mHasOpponentGhost = SaveDataManager::spInstance->hasRawGhostFile();

  // Start at the button that leads to the previous section.
  switch (getPrevSectionId()) {
  case SECTION_GHOST_RACE_WITH_DATA:
  case SECTION_GHOST_RACE_WITHOUT_DATA:
  case SECTION_GHOST_RACE_NEXT_RACE:
  case SECTION_WII_MENU_GHOST_RACE:
    mGhostRaceButton.selectInitial(0);
    mInstructionText.setMessage(MESSAGE_ID_GHOST_RACE_HELP);
    break;
  case SECTION_DOWNLOADED_GHOST_DATA:
  case SECTION_WII_MENU_DOWNLOADED_GHOSTS:
    mGhostListButton.selectInitial(0);
    mInstructionText.setMessage(MESSAGE_ID_GHOST_LIST_HELP);
    break;
  default:
    mGhostRaceButton.selectInitial(0);
    mInstructionText.setMessage(MESSAGE_ID_GHOST_RACE_HELP);
    break;
  }
}

void ChannelGhostChoice::onActivate() {
  mNextPage = PAGE_NONE;
  if (mAnimDirection == ANIM_NEXT) {
    mGhostRaceButton.selectInitial(0);
    mInstructionText.setMessage(MESSAGE_ID_GHOST_RACE_HELP);
  }
}

void ChannelGhostChoice::onButtonClick(PushButton& button, u32 hudSlotId) {
  switch (button.mButtonId) {
  case GHOST_BUTTON_RACE:
    if (mHasOpponentGhost) {
      changeSectionBySceneChange(SECTION_GHOST_RACE_WITH_DATA, 0, button.getAnimationFrameSize());
    } else {
      changeSectionBySceneChange(SECTION_GHOST_RACE_WITHOUT_DATA, 0, button.getAnimationFrameSize());
    }
    break;
  case GHOST_BUTTON_LIST:
    changeSectionBySceneChange(SECTION_DOWNLOADED_GHOST_DATA, 0, button.getAnimationFrameSize());
    break;
  case GHOST_BUTTON_BACK:
    mNextPage = PAGE_MKCHANNEL;
    endStateAnimated(1, button.getAnimationFrameSize());
    break;
  }
}

void ChannelGhostChoice::onButtonSelect(PushButton& button, u32 hudSlotId) {
  switch (button.mButtonId) {
  case GHOST_BUTTON_RACE:
    mInstructionText.setMessage(MESSAGE_ID_GHOST_RACE_HELP);
    break;
  case GHOST_BUTTON_LIST:
    mInstructionText.setMessage(MESSAGE_ID_GHOST_LIST_HELP);
    break;
  case GHOST_BUTTON_BACK:
    mInstructionText.setMessage(0);
    break;
  }
}

void ChannelGhostChoice::onBackPress(u32 hudSlotId) {
  mNextPage = PAGE_MKCHANNEL;
  endStateAnimated(1, 0.0f);
}

enum { RANKING_BUTTON_TIME_TRIAL = 1, RANKING_BUTTON_COMPETITION, RANKING_BUTTON_BACK };

ChannelRankingChoice::ChannelRankingChoice()
    : mOnButtonClickHandler(this, &ChannelRankingChoice::onButtonClick),
      mOnButtonSelectHandler(this, &ChannelRankingChoice::onButtonSelect),
      mOnBackPressHandler(this, &ChannelRankingChoice::onBackPress) {}

ChannelRankingChoice::~ChannelRankingChoice() {}

void ChannelRankingChoice::onInit() {
  mManipulatorManager.init(1, false);
  setManipulatorManager(&mManipulatorManager);
  mManipulatorManager.setDistanceFunc(2);
  mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);

  initControlGroup(5);
  addControl(0, &mTitleText, 0);
  mTitleText.load(0);
  mTitleText.setMessage(MESSAGE_ID_RANKING_TITLE);

  addControl(RANKING_BUTTON_TIME_TRIAL, &mTimeTrialButton, 0);
  mTimeTrialButton.load("button", "RankingMenu", "ButtonTARanking", 1, false, false);
  mTimeTrialButton.mButtonId = RANKING_BUTTON_TIME_TRIAL;
  mTimeTrialButton.setOnClickHandler(mOnButtonClickHandler, false);
  mTimeTrialButton.setOnSelectHandler(mOnButtonSelectHandler);

  addControl(RANKING_BUTTON_COMPETITION, &mCompetitionButton, 0);
  mCompetitionButton.load("button", "RankingMenu", "ButtonEventRanking", 1, false, false);
  mCompetitionButton.mButtonId = RANKING_BUTTON_COMPETITION;
  mCompetitionButton.setOnClickHandler(mOnButtonClickHandler, false);
  mCompetitionButton.setOnSelectHandler(mOnButtonSelectHandler);

  addControl(RANKING_BUTTON_BACK, &mBackButton, 0);
  mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
  mBackButton.mButtonId = RANKING_BUTTON_BACK;
  mBackButton.setOnClickHandler(mOnButtonClickHandler, false);
  mBackButton.setOnSelectHandler(mOnButtonSelectHandler);

  addControl(4, &mInstructionText, 0);
  mInstructionText.load();

  // Start at the button that leads to the previous section.
  switch (getPrevSectionId()) {
  case SECTION_TIME_TRIAL_LEADERBOARDS:
  case SECTION_WII_MENU_TIME_TRIAL_LEADERBOARDS:
    mTimeTrialButton.selectInitial(0);
    mInstructionText.setMessage(MESSAGE_ID_TIME_TRIAL_RANKING_HELP);
    break;
  case SECTION_TOURNAMENT_LEADERBOARDS:
  case SECTION_WII_MENU_TOURNAMENT_LEADERBOARDS:
    mCompetitionButton.selectInitial(0);
    mInstructionText.setMessage(MESSAGE_ID_COMPETITION_RANKING_HELP);
    break;
  default:
    mTimeTrialButton.selectInitial(0);
    mInstructionText.setMessage(MESSAGE_ID_TIME_TRIAL_RANKING_HELP);
    break;
  }
}

void ChannelRankingChoice::onActivate() {
  if (mAnimDirection == ANIM_NEXT) {
    mTimeTrialButton.selectInitial(0);
    mInstructionText.setMessage(MESSAGE_ID_TIME_TRIAL_RANKING_HELP);
  }
}

PageId ChannelRankingChoice::getNextPage() const {
  return mAnimDirection == ANIM_NEXT ? PAGE_NONE : PAGE_MKCHANNEL;
}

void ChannelRankingChoice::onButtonClick(PushButton& button, u32 hudSlotId) {
  switch (button.mButtonId) {
  case RANKING_BUTTON_TIME_TRIAL:
    changeSectionBySceneChange(SECTION_TIME_TRIAL_LEADERBOARDS, 0, button.getAnimationFrameSize());
    break;
  case RANKING_BUTTON_COMPETITION: {
    CompetitionWrapper competition;
    bool isKnown = ptr_Nwc24Manager->getCompetition(&competition);
    // There is a ranking if an earlier competition was held or if the player took part in the first one.
    if (isKnown == true &&
        (competition.state == CompetitionWrapper::STATE_OPEN ||
         competition.state == CompetitionWrapper::STATE_CLOSED) &&
        (competition.competitionId > ptr_Nwc24Manager->getFirstCompetition() ||
         (competition.competitionId == ptr_Nwc24Manager->getFirstCompetition() &&
          !competition.competitionUnavailable))) {
      changeSectionBySceneChange(SECTION_TOURNAMENT_LEADERBOARDS, 0, button.getAnimationFrameSize());
    } else {
      MessageBoxTransparent* page = getMessagePage();
      page->reset();
      if (isKnown && competition.competitionId == 1 && competition.competitionUnavailable == true) {
        page->setMessageWindowText(MESSAGE_ID_FIRST_COMPETITION_NOT_OVER);
      } else {
        page->setMessageWindowText(MESSAGE_ID_NO_COMPETITION_RANKING);
      }
      addPageLayer(PAGE_MESSAGE_BOX_TRANSPARENT, 0);
      button.setClickSoundId(0);
    }
    break;
  }
  case RANKING_BUTTON_BACK:
    endStateAnimated(1, button.getAnimationFrameSize());
    break;
  }
}

void ChannelRankingChoice::onButtonSelect(PushButton& button, u32 hudSlotId) {
  switch (button.mButtonId) {
  case RANKING_BUTTON_TIME_TRIAL:
    mInstructionText.setMessage(MESSAGE_ID_TIME_TRIAL_RANKING_HELP);
    break;
  case RANKING_BUTTON_COMPETITION:
    mInstructionText.setMessage(MESSAGE_ID_COMPETITION_RANKING_HELP);
    break;
  case RANKING_BUTTON_BACK:
    mInstructionText.setMessage(0);
    break;
  }
}

void ChannelRankingChoice::onBackPress(u32 hudSlotId) { endStateAnimated(1, 0.0f); }

} // namespace Pages
} // namespace UI
