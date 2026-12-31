#include <ui/ctrl/ManipulatorHandlers.hpp> // first, so that the holder vtables are in the right order
#include <ui/page/Other/ChannelGhostManager.hpp>

#include <net/NetManager.hpp>
#include <string.h>
#include <system/Friend.hpp>
#include <system/RaceConfig.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/FriendList.hpp>
#include <ui/page/Other/ActionLess.hpp>
#include <ui/page/Other/Approve.hpp>
#include <ui/page/Other/GhostManager.hpp>
#include <ui/page/Other/Message.hpp>
#include <ui/page/Other/WFCConnect.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/section/SectionMgr.hpp>
#include <ui/text/Text.hpp>

namespace System {
// Keeps the local ghosts at multiples of 8 in saveRecord() too, where legacy_struct_alignment is on.
class GhostFile __attribute__((aligned(8)));

extern void* ptr_Nwc24Manager;
}

struct ChannelCompetition {
  System::CourseId mCourseId; // 0x00
  System::Time mTime;         // 0x04
  u8 _10[0x70 - 0x10];
};

struct ChannelCompetitionList {
  s32 mCount;
  ChannelCompetition mEntries[1];
};

// Functions of the WiiConnect24 manager, whose class is not known yet.
extern "C" {
s32 ServerMgr_getServerState(void* nwc24Manager); // state, 1 while a request is running
s32 ServerMgr_getState(void* nwc24Manager); // result of the last request
s32 fn_1_158C00(void* nwc24Manager); // error code for the user
s32 fn_1_158C1C(void* nwc24Manager); // error code of a download
u32 ServerMgr_getError(void* nwc24Manager); // reason why a ghost request failed
const ChannelCompetitionList* ServerMgr_getSpecialGhostInfo(void* nwc24Manager);
bool fn_1_15D9E0(void* nwc24Manager, const void* friendCode, const System::RawGhostFile* ghost);
bool fn_1_163AD8(void* nwc24Manager, System::CourseId courseId, bool isWorldwide, System::RawGhostFile* ghost);
bool fn_1_163C4C(void* nwc24Manager, s32 competition, System::RawGhostFile* ghost);
bool fn_1_163DA0(void* nwc24Manager, System::CourseId courseId, const System::Time* time, System::RawGhostFile* ghost);
s32 fn_1_1664AC(void* nwc24Manager); // number of ghosts that were sent today
}

namespace UI {

namespace Pages {

namespace {

enum {
  BMG_NAME_WITH_ERROR = 0x815,
  BMG_TITLE_OWN_GHOST = 0x1398,
  BMG_REQUESTS_LEFT = 0x151c,
  BMG_NO_REQUESTS_LEFT = 0x151d,
  BMG_LOADING = 0x157c,
  BMG_SEARCH_BUTTON = 0x177a,
  BMG_TITLE_CONTINENTAL_GHOST = 0x17a6,
  BMG_TITLE_WORLD_GHOST = 0x17a7,
  BMG_TITLE_FLAG_GHOST = 0x17a8,
  BMG_TITLE_LICENSE_GHOST = 0x17ad,
  BMG_TITLE_FRIEND_GHOST = 0x17ae,
  BMG_TITLE_SPECIAL_GHOST = 0x17af,
  BMG_TITLE_STAFF_GHOST = 0x17b0,
  BMG_NO_OWN_GHOST = 0x17d4,
  BMG_NO_LICENSE_GHOST = 0x17d5,
  BMG_DOWNLOADING = 0x17de,
  BMG_STORAGE_FULL = 0x17df,
  BMG_DOWNLOAD_FAILED = 0x17e0,
  BMG_CONFIRM_LICENSE = 0x17e8,
  BMG_CONFIRM_BUTTON = 0x17e9,
  BMG_CONFIRM_CONNECTION = 0x17eb,
  BMG_SEND_BUTTON = 0x189c,
  BMG_FRIEND_NO_OWN_GHOST = 0x189d,
  BMG_FRIEND_NO_OWN_GHOST_TIME = 0x189e,
  BMG_FRIEND_CONFIRM = 0x189f,
  BMG_FRIEND_CONFIRM_TIME = 0x18a0,
  BMG_REQUESTING_GHOST = 0x18a1,
  BMG_REQUEST_ERROR_1 = 0x18a6,
  BMG_REQUEST_ERROR_2 = 0x18a7,
  BMG_REQUEST_ERROR_3 = 0x18a8,
  BMG_REQUEST_ERROR_4 = 0x18a9,
  BMG_REQUEST_ERROR_5 = 0x18aa,
  BMG_REQUEST_ERROR_6 = 0x18ab,
  BMG_REQUEST_ERROR_7 = 0x18ad,
  BMG_COURSE_NAME = 0x2490,
};

enum { SOUND_GHOST_FOUND = 0x50 };

template <class T> inline T* getPage(PageId pageId) {
  return dynamicCast<T>(SectionMgr::sInstance->mCurSection->get<Page>(pageId));
}

} // namespace

ChannelGhostMenu::ChannelGhostMenu()
    : mOnRaceButtonClickHandler(this, &ChannelGhostMenu::onRaceButtonClick),
      mOnWatchButtonClickHandler(this, &ChannelGhostMenu::onWatchButtonClick),
      mOnBackButtonClickHandler(this, &ChannelGhostMenu::onBackButtonClick),
      mOnBackPressHandler(this, &ChannelGhostMenu::onBackPress) {}

ChannelGhostMenu::~ChannelGhostMenu() {}

void ChannelGhostMenu::onInit() {
  mManipulatorManager.init(1, false);
  setManipulatorManager(&mManipulatorManager);
  mManipulatorManager.setDistanceFunc(2);

  initControlGroup(5);
  addControl(0, &mTitle, 0);
  addControl(1, &mGhostInfo, 0);
  addControl(2, &mRaceButton, 0);
  addControl(3, &mWatchButton, 0);
  addControl(4, &mBackButton, 0);

  {
    ControlLoader loader(&mTitle);
    loader.load("ranking", "RankingDetailTitle", "Title", nullptr);
  }
  mGhostInfo.load("RankingGhostInfo");
  mRaceButton.load("button", "GhostSelectFixed", "Run", 1, 0, false);
  mWatchButton.load("button", "GhostSelectFixed", "Watch", 1, 0, false);
  mBackButton.load("button", "Back", "ButtonBackPopup", 1, 0, true);

  mRaceButton.setOnClickHandler(mOnRaceButtonClickHandler, 0);
  mWatchButton.setOnClickHandler(mOnWatchButtonClickHandler, 0);
  mBackButton.setOnClickHandler(mOnBackButtonClickHandler, 0);
  mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
  mRaceButton.selectInitial(0);

  mResult = RESULT_NONE;
  ::System::RaceConfig::spInstance->clear();
}

void ChannelGhostMenu::onActivate() {
  mResult = RESULT_NONE;
  mRaceButton.selectInitial(0);
}

void ChannelGhostMenu::beforeExitAnimations() {}

void ChannelGhostMenu::setGhost(GhostData* ghost, u8 licenseId) {
  mGhostInfo.updateInfo(*ghost, false);
  u32 bmgId = 0;
  switch (static_cast<GhostType>(ghost->mType)) {
  case GHOST_BEST_TIME:
    if (licenseId == ::System::SaveDataManager::spInstance->getCurrentLicenseId()) {
      bmgId = BMG_TITLE_OWN_GHOST;
    } else {
      bmgId = BMG_TITLE_LICENSE_GHOST;
    }
    break;
  case GHOST_WORLD_RECORD:
    bmgId = BMG_TITLE_WORLD_GHOST;
    break;
  case GHOST_CONTINENTAL_RECORD:
    bmgId = BMG_TITLE_CONTINENTAL_GHOST;
    break;
  case GHOST_FLAG:
    bmgId = BMG_TITLE_FLAG_GHOST;
    break;
  case GHOST_SPECIAL:
    bmgId = BMG_TITLE_SPECIAL_GHOST;
    break;
  case GHOST_FRIEND_FIRST ... GHOST_FRIEND:
    bmgId = BMG_TITLE_FRIEND_GHOST;
    break;
  case GHOST_EASY_STAFF:
  case GHOST_EXPERT_STAFF:
    bmgId = BMG_TITLE_STAFF_GHOST;
    break;
  }
  mTitle.setMessage(bmgId, nullptr);
}

void ChannelGhostMenu::onRaceButtonClick(PushButton& button, u32 hudSlotId) {
  mResult = RESULT_RACE;
  changeSectionBySceneChange(SECTION_SINGLE_P_CHAN_RACE_GHOST, 0, button.getAnimationFrameSize());
}

void ChannelGhostMenu::onWatchButtonClick(PushButton& button, u32 hudSlotId) {
  mResult = RESULT_WATCH;
  prepareReplay();
  changeSectionBySceneChange(SECTION_WATCH_GHOST_FROM_CHANNEL, 0, button.getAnimationFrameSize());
}

void ChannelGhostMenu::onBackButtonClick(PushButton& button, u32 hudSlotId) {
  mResult = RESULT_BACK;
  endStateAnimated(1, button.getAnimationFrameSize());
}

void ChannelGhostMenu::onBackPress(u32 hudSlotId) {
  mResult = RESULT_BACK;
  endStateAnimated(1, 0.0f);
}

void ChannelGhostMenu::prepareReplay() {
  getPage<GhostManager>(PAGE_GHOST_MANAGER)->prepareReplayState();
  for (s32 i = 1; i < MAX_PLAYER_COUNT; i++) {
    ::System::RaceConfig::spInstance->mMenuScenario.playerAt(i).mPlayerType =
        ::System::RaceConfig::Player::TYPE_NONE;
  }
  ::System::RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = 2;
  ::System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
      static_cast< ::System::RaceConfig::Settings::ModeFlags>(
          ::System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
          ~::System::RaceConfig::Settings::MODE_FLAG_MIRROR);
  ::System::RaceConfig::spInstance->mMenuScenario.mSettings.mCameraMode =
      ::System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_NO_INTRO;
  ::System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode =
      ::System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL;
  ::System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
      static_cast< ::System::RaceConfig::Settings::ModeFlags>(
          ::System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
          ~::System::RaceConfig::Settings::MODE_FLAG_TEAMS);
}

ChannelGhostManager::ChannelGhostManager()
    : mOnApproveHandler(this, &ChannelGhostManager::onApprove) {
  mRawGhostFile.reset();
}

ChannelGhostManager::~ChannelGhostManager() {}

void ChannelGhostManager::onInit() {
  mManipulatorManager.init(0, false);
  setManipulatorManager(&mManipulatorManager);
  initControlGroup(0);
  setTransitionSound(0, 0);
}

void ChannelGhostManager::onDispose() {
  SectionMgr::sInstance->mCurSection->scheduleDisconnection();
}

void ChannelGhostManager::onActivate() {
  mNextPageId = PAGE_NONE;
  start();
}

void ChannelGhostManager::setFriendMii(Mii* friendMii) { mFriendMii = friendMii; }

void ChannelGhostManager::afterControlUpdate() {
  if (mCurrentState != STATE_ACTIVE) {
    return;
  }
  switch (mState) {
  case STATE_START:
    if (getPage<GhostManager>(PAGE_GHOST_MANAGER)->mState == 0) {
      getPage<AutoEnding>(PAGE_AUTO_ENDING2)->requestEnd();
    }
    break;
  case STATE_RESTART:
    if (ServerMgr_getServerState(::System::ptr_Nwc24Manager) != 1) {
      switch (ServerMgr_getState(::System::ptr_Nwc24Manager)) {
      case 1: {
        GhostData ghost(mRawGhostFile);
        if (ghost.hasInputs() &&
            ghost.mCourseId == SectionMgr::sInstance->mSectionParams->mCourseId) {
          switch (SectionMgr::sInstance->mSectionParams->mGhostType) {
          case GHOST_WORLD_RECORD:
          case GHOST_CONTINENTAL_RECORD:
            saveRecord();
            break;
          }
          saveGhost();
        } else {
          getPage<AutoEnding>(PAGE_AUTO_ENDING2)->requestEnd();
          mState = STATE_DOWNLOAD_FAILED;
        }
        break;
      }
      case 3:
      case 4:
        getPage<AutoEnding>(PAGE_AUTO_ENDING2)->requestEnd();
        mState = STATE_DOWNLOAD_FAILED;
        break;
      case 5:
        getPage<AutoEnding>(PAGE_AUTO_ENDING2)->requestEnd();
        mState = STATE_DOWNLOAD_FAILED;
        break;
      }
    }
    break;
  case STATE_SHOW_GHOST:
    if (getPage<GhostManager>(PAGE_GHOST_MANAGER)->mState == 0) {
      getPage<AutoEnding>(PAGE_AUTO_ENDING2)->requestEnd();
    }
    break;
  case STATE_WAIT_REQUEST:
    if (getPage<GhostManager>(PAGE_GHOST_MANAGER)->mState == 0) {
      ::System::SaveDataManager* saveDataManager = ::System::SaveDataManager::spInstance;
      if (fn_1_15D9E0(::System::ptr_Nwc24Manager, mFriendCode, saveDataManager->getRawGhostFile())) {
        mState = STATE_WAIT_DOWNLOAD;
      } else {
        getPage<AutoEnding>(PAGE_AUTO_ENDING2)->requestEnd();
        mState = STATE_REQUEST_FAILED;
      }
    }
    break;
  case STATE_WAIT_DOWNLOAD:
    if (ServerMgr_getServerState(::System::ptr_Nwc24Manager) != 1) {
      switch (ServerMgr_getState(::System::ptr_Nwc24Manager)) {
      case 1:
        mState = STATE_REQUEST_SENT;
        break;
      case 6:
        mState = STATE_REQUEST_FAILED;
        break;
      default:
        leave(PAGE_COURSE_RANKING_GRAPH, 1);
        break;
      }
      getPage<AutoEnding>(PAGE_AUTO_ENDING2)->requestEnd();
    }
    break;
  }
}

void ChannelGhostManager::onResume() {
  switch (mState) {
  case STATE_START:
    start();
    break;
  case STATE_CONFIRM_CONNECTION: {
    Approve* approve = getPage<Approve>(PAGE_APPROVE);
    switch (approve->mResult) {
    case Approve::RESULT_APPROVED: {
      connect();
      break;
    }
    case Approve::RESULT_DECLINED:
      leave(PAGE_COURSE_RANKING_GRAPH, 1);
      break;
    }
    break;
  }
  case STATE_CONFIRM_LICENSE: {
    Approve* approve = getPage<Approve>(PAGE_APPROVE);
    switch (approve->mResult) {
    case Approve::RESULT_APPROVED:
      mState = STATE_CONNECT;
      addPageLayer(PAGE_WFC_CONNECT, 0);
      break;
    case Approve::RESULT_DECLINED:
      leave(PAGE_COURSE_RANKING_GRAPH, 1);
      break;
    }
    break;
  }
  case STATE_CONNECT: {
    WFCConnect* connect = getPage<WFCConnect>(PAGE_WFC_CONNECT);
    if (connect->mIsConnected) {
      download();
    } else {
      mNextPageId = PAGE_COURSE_RANKING_GRAPH;
      endStateAnimated(connect->mAnimDirection, 0.0f);
    }
    break;
  }
  case STATE_RESTART:
    start();
    break;
  case STATE_DOWNLOAD_FAILED: {
    showDownloadError();
    break;
  }
  case STATE_SHOW_GHOST: {
    GhostManager* ghostManager = getPage<GhostManager>(PAGE_GHOST_MANAGER);
    SectionParams* params = SectionMgr::sInstance->mSectionParams;
    u32 licenseId = params->mLicenseId;
    GhostData* ghost = ghostManager->getGhostData(params->mGhostType, licenseId, params->mCourseId);
    openGhostMenu(ghost, licenseId, 0);
    playSound(SOUND_GHOST_FOUND, -1);
    break;
  }
  case STATE_GHOST_MENU: {
    ChannelGhostMenu* menu = getPage<ChannelGhostMenu>(PAGE_MKCHANNEL_GHOST_CHALLENGEWATCH);
    switch (menu->mResult) {
    case 0:
      leave(PAGE_NONE, 0);
      break;
    case 1:
      leave(PAGE_NONE, 0);
      break;
    case 2:
      leave(PAGE_COURSE_RANKING_GRAPH, 1);
      break;
    }
    break;
  }
  case STATE_CONFIRM_FRIEND_GHOST: {
    Approve* approve = getPage<Approve>(PAGE_APPROVE);
    switch (approve->mResult) {
    case Approve::RESULT_APPROVED: {
      SectionMgr* sectionMgr = SectionMgr::sInstance;
      const Friend* ghostOwner = sectionMgr->mCurSection->mFriendList->getFriend(
          sectionMgr->mSectionParams->mGhostType - GHOST_FRIEND_FIRST);
      memcpy(mFriendCode, &ghostOwner->mData, sizeof(mFriendCode));
      SectionMgr::sInstance->mSectionParams->mGhostType = GHOST_BEST_TIME;
      SectionMgr::sInstance->mSectionParams->mLicenseId =
          ::System::SaveDataManager::spInstance->getCurrentLicenseId();
      getPage<GhostManager>(PAGE_GHOST_MANAGER)->prepareLoadState(1);
      AutoEnding* waiting = getPage<AutoEnding>(PAGE_AUTO_ENDING2);
      waiting->resetText();
      waiting->setMessageWindowText(BMG_REQUESTING_GHOST);
      addPageLayer(PAGE_AUTO_ENDING2, 0);
      mState = STATE_WAIT_REQUEST;
      break;
    }
    case Approve::RESULT_DECLINED:
      leave(PAGE_COURSE_RANKING_GRAPH, 1);
      break;
    }
    break;
  }
  case STATE_REQUEST_SENT:
    showRequestSent();
    break;
  case STATE_REQUEST_FAILED:
    showRequestError();
    break;
  case STATE_CONFIRM_LEAVE: {
    Approve* approve = getPage<Approve>(PAGE_APPROVE);
    switch (approve->mResult) {
    case Approve::RESULT_APPROVED:
      leave(PAGE_NONE, 0);
      break;
    case Approve::RESULT_DECLINED:
      leave(PAGE_COURSE_RANKING_GRAPH, 1);
      break;
    }
    break;
  }
  case STATE_NO_GHOST:
  case STATE_STORAGE_FULL:
  case STATE_SHOW_DOWNLOAD_ERROR:
  case STATE_SHOW_REQUEST_SENT:
  case STATE_SHOW_REQUEST_ERROR:
    leave(PAGE_COURSE_RANKING_GRAPH, 0);
    break;
  case STATE_WAIT_REQUEST:
  case STATE_WAIT_DOWNLOAD:
    break;
  }
}

void ChannelGhostManager::start() {
  GhostManager* ghostManager = getPage<GhostManager>(PAGE_GHOST_MANAGER);
  if (ghostManager->mState != 0) {
    mState = STATE_START;
    AutoEnding* waiting = getPage<AutoEnding>(PAGE_AUTO_ENDING2);
    waiting->resetText();
    waiting->setMessageWindowText(BMG_LOADING);
    addPageLayer(PAGE_AUTO_ENDING2, 0);
    return;
  }

  SectionParams* params = SectionMgr::sInstance->mSectionParams;
  u32 licenseId = params->mLicenseId;
  CourseId courseId = params->mCourseId;
  GhostType type = params->mGhostType;
  GhostData* ghost = ghostManager->getGhostData(type, licenseId, courseId);
  if (type == GHOST_BEST_TIME) {
    if (ghost) {
      openGhostMenu(ghost, licenseId, 0);
    } else if (static_cast<s32>(licenseId) == ::System::SaveDataManager::spInstance->getCurrentLicenseId()) {
      Approve* approve = getPage<Approve>(PAGE_APPROVE);
      approve->reset();
      Text::Info info;
      info.mBmgToPass[0] = BMG_COURSE_NAME + courseId;
      approve->setMessageWindowMessage(BMG_NO_OWN_GHOST, &info);
      approve->setApproveButtonMessage(BMG_SEARCH_BUTTON);
      approve->mOnApproveHandler = &mOnApproveHandler;
      addPageLayer(PAGE_APPROVE, 0);
      mState = STATE_CONFIRM_LEAVE;
    } else {
      MessageBox* messageBox = getPage<MessageBox>(PAGE_MESSAGEBOX);
      messageBox->reset();
      Text::Info info;
      info.mLicenseId[0] = licenseId;
      messageBox->setMessageWindowText(BMG_NO_LICENSE_GHOST, &info);
      addPageLayer(PAGE_MESSAGEBOX, 0);
      mState = STATE_NO_GHOST;
    }
  } else if (type >= GHOST_WORLD_RECORD && type <= GHOST_CONTINENTAL_RECORD) {
    if (ghost) {
      u32 region;
      switch (SectionMgr::sInstance->mSectionParams->mGhostType) {
      case GHOST_WORLD_RECORD:
        region = 1;
        break;
      case GHOST_CONTINENTAL_RECORD:
        region = 0;
        break;
      }
      ::System::Time time;
      if (!::System::SaveDataManager::spInstance->getGlobalSave().getRecord(
              static_cast< ::System::CourseId>(courseId), region, &time) ||
          time < ghost->mRaceTime) {
        askForConnection();
      } else {
        openGhostMenu(ghost, licenseId, 0);
      }
    } else if (ghostManager->areDownloadSlotsFull()) {
      showStorageFull();
    } else {
      connect();
    }
  } else if (type >= GHOST_FRIEND_FIRST && type <= GHOST_FRIEND) {
    if (ghost) {
      openGhostMenu(ghost, licenseId, 0);
    } else {
      Text::Info info;
      info.mBmgToPass[0] = BMG_COURSE_NAME + courseId;
      info.mMiis[0] = mFriendMii;
      ::System::License::LeaderboardEntry friendEntry;
      const Friend* ghostOwner =
          SectionMgr::sInstance->mCurSection->mFriendList->getFriend(type - GHOST_FRIEND_FIRST);
      ghostOwner->getCourseTime(&friendEntry, static_cast< ::System::CourseId>(courseId));
      if (friendEntry.mTime.mIsValid) {
        info.mIntToPass[0] = static_cast<u8>(friendEntry.mTime.getClampedMinutes());
        info.mIntToPass[1] = friendEntry.mTime.getClampedSeconds();
        info.mIntToPass[2] = friendEntry.mTime.getClampedMilliseconds();
      }
      GhostData* ownGhost = ghostManager->getGhostData(GHOST_BEST_TIME,
          ::System::SaveDataManager::spInstance->getCurrentLicenseId(), courseId);
      if (ownGhost) {
        Approve* approve = getPage<Approve>(PAGE_APPROVE);
        approve->reset();
        approve->setMessageWindowMessage(friendEntry.mTime.mIsValid
            ? static_cast<u32>(BMG_FRIEND_CONFIRM_TIME)
            : static_cast<u32>(BMG_FRIEND_CONFIRM),
            &info);
        approve->setApproveButtonMessage(BMG_SEND_BUTTON);
        approve->mOnApproveHandler = nullptr;
        addPageLayer(PAGE_APPROVE, 0);
        mState = STATE_CONFIRM_FRIEND_GHOST;
      } else {
        MessageBox* messageBox = getPage<MessageBox>(PAGE_MESSAGEBOX);
        messageBox->reset();
        messageBox->setMessageWindowText(friendEntry.mTime.mIsValid
            ? static_cast<u32>(BMG_FRIEND_NO_OWN_GHOST_TIME)
            : static_cast<u32>(BMG_FRIEND_NO_OWN_GHOST),
            &info);
        addPageLayer(PAGE_MESSAGEBOX, 0);
        mState = STATE_NO_GHOST;
      }
    }
  } else if (type == GHOST_FLAG) {
    if (ghost) {
      if (::System::SaveDataManager::spInstance->getCurrentLicense()
              ->getCourseLeaderboardEntry(0, static_cast< ::System::CourseId>(courseId))
              ->mTime <= ghost->mRaceTime) {
        askForConnection();
      } else {
        openGhostMenu(ghost, licenseId, 0);
      }
    } else if (ghostManager->areDownloadSlotsFull()) {
      showStorageFull();
    } else {
      connect();
    }
  } else if (type == GHOST_SPECIAL) {
    const ChannelCompetitionList* list = ServerMgr_getSpecialGhostInfo(::System::ptr_Nwc24Manager);
    const ChannelCompetition* competition = nullptr;
    for (s32 i = 0; i < list->mCount; i++) {
      if (courseId == list->mEntries[i].mCourseId) {
        competition = &list->mEntries[i];
        break;
      }
    }
    if (ghost) {
      if (ghost->mRaceTime == competition->mTime) {
        openGhostMenu(ghost, licenseId, 0);
      } else {
        askForConnection();
      }
    } else if (ghostManager->areDownloadSlotsFull()) {
      showStorageFull();
    } else {
      connect();
    }
  } else if (type >= GHOST_EASY_STAFF && type <= GHOST_EXPERT_STAFF) {
    openGhostMenu(ghost, licenseId, 0);
  }
}

void ChannelGhostManager::openGhostMenu(GhostData* ghost, u8 licenseId, u32 animDirection) {
  ChannelGhostMenu* menu = getPage<ChannelGhostMenu>(PAGE_MKCHANNEL_GHOST_CHALLENGEWATCH);
  menu->setGhost(ghost, licenseId);
  addPageLayer(PAGE_MKCHANNEL_GHOST_CHALLENGEWATCH, animDirection);
  mState = STATE_GHOST_MENU;
}

void ChannelGhostManager::askForConnection() {
  Approve* approve = getPage<Approve>(PAGE_APPROVE);
  approve->reset();
  approve->setMessageWindowMessage(BMG_CONFIRM_CONNECTION);
  approve->setApproveButtonMessage(BMG_CONFIRM_BUTTON);
  approve->mOnApproveHandler = nullptr;
  addPageLayer(PAGE_APPROVE, 0);
  mState = STATE_CONFIRM_CONNECTION;
}

void ChannelGhostManager::connect() {
  if (Net::NetManager::spInstance->isConnectionStateIdleOrInMM()) {
    download();
    return;
  }
  Approve* approve = getPage<Approve>(PAGE_APPROVE);
  approve->reset();
  approve->setMessageWindowMessage(BMG_CONFIRM_LICENSE);
  approve->setApproveButtonMessage(BMG_CONFIRM_BUTTON);
  approve->mOnApproveHandler = nullptr;
  addPageLayer(PAGE_APPROVE, 0);
  mState = STATE_CONFIRM_LICENSE;
}

void ChannelGhostManager::download() {
  SectionParams* params = SectionMgr::sInstance->mSectionParams;
  ::System::CourseId courseId = static_cast< ::System::CourseId>(params->mCourseId);
  switch (params->mGhostType) {
  case GHOST_WORLD_RECORD:
    if (!fn_1_163AD8(::System::ptr_Nwc24Manager, courseId, true, &mRawGhostFile)) {
      showDownloadError();
      return;
    }
    break;
  case GHOST_CONTINENTAL_RECORD:
    if (!fn_1_163AD8(::System::ptr_Nwc24Manager, courseId, false, &mRawGhostFile)) {
      showDownloadError();
      return;
    }
    break;
  case GHOST_FLAG: {
    // The ghost has to be a bit faster than the own best time.
    ::System::Time time = ::System::SaveDataManager::spInstance->getCurrentLicense()
                              ->getCourseLeaderboardEntry(0, courseId)
                              ->mTime * 0.99f;
    if (!fn_1_163DA0(::System::ptr_Nwc24Manager, courseId, &time, &mRawGhostFile)) {
      showDownloadError();
      return;
    }
    break;
  }
  case GHOST_SPECIAL: {
    const ChannelCompetitionList* list = ServerMgr_getSpecialGhostInfo(::System::ptr_Nwc24Manager);
    s32 competition = -1;
    for (s32 i = 0; i < list->mCount; i++) {
      if (courseId == list->mEntries[i].mCourseId) {
        competition = i;
        break;
      }
    }
    if (!fn_1_163C4C(::System::ptr_Nwc24Manager, competition, &mRawGhostFile)) {
      showDownloadError();
      return;
    }
    break;
  }
  }

  mState = STATE_RESTART;
  AutoEnding* waiting = getPage<AutoEnding>(PAGE_AUTO_ENDING2);
  waiting->resetText();
  waiting->setMessageWindowText(BMG_DOWNLOADING);
  addPageLayer(PAGE_AUTO_ENDING2, 0);
}

#pragma push
#pragma legacy_struct_alignment on // copies the Mii byte by byte
void ChannelGhostManager::saveRecord() {
  u32 region;
  switch (SectionMgr::sInstance->mSectionParams->mGhostType) {
  case GHOST_WORLD_RECORD:
    region = 1;
    break;
  case GHOST_CONTINENTAL_RECORD:
    region = 0;
    break;
  }
  GhostData ghost(mRawGhostFile);
  ::System::CourseId courseId = static_cast< ::System::CourseId>(ghost.mCourseId);
  ::System::SaveDataManager::spInstance->getGlobalSave().setRecord(courseId, region, ghost.mRaceTime, ghost.mMii);
  if (SectionMgr::sInstance->mSectionParams->mGhostType == GHOST_CONTINENTAL_RECORD) {
    // The best ghost of the own region can also be the best one of the world.
    ::System::Time time;
    bool hasRecord = ::System::SaveDataManager::spInstance->getGlobalSave().getRecord(courseId, 1, &time);
    hasRecord &= ::System::SaveDataManager::spInstance->getGlobalSave().hasRecord(courseId, 1);
    if (!hasRecord || ghost.mRaceTime < time) {
      ::System::SaveDataManager::spInstance->getGlobalSave().setRecord(courseId, 1, ghost.mRaceTime, ghost.mMii);
    }
  }
  SectionMgr::sInstance->mRksysRequester->notifyNewLicenseContent();
}
#pragma pop

void ChannelGhostManager::saveGhost() {
  GhostManager* ghostManager = getPage<GhostManager>(PAGE_GHOST_MANAGER);
  GhostData ghost(mRawGhostFile);
  if (static_cast<GhostType>(ghost.mType) == GHOST_SPECIAL) {
    SectionMgr::sInstance->mRksysRequester->notifyNewLicenseContent();
  }
  ghostManager->setRawGhost(mRawGhostFile, false);
  mState = STATE_SHOW_GHOST;
}

inline void ChannelGhostManager::showStorageFull() {
  MessageBox* messageBox = getPage<MessageBox>(PAGE_MESSAGEBOX);
  messageBox->reset();
  messageBox->setMessageWindowText(BMG_STORAGE_FULL);
  addPageLayer(PAGE_MESSAGEBOX, 0);
  mState = STATE_STORAGE_FULL;
}

void ChannelGhostManager::showDownloadError() {
  MessageBox* messageBox = getPage<MessageBox>(PAGE_MESSAGEBOX);
  Text::Info info;
  info.mIntToPass[0] = fn_1_158C1C(::System::ptr_Nwc24Manager);
  messageBox->reset();
  messageBox->setMessageWindowText(BMG_DOWNLOAD_FAILED, &info);
  addPageLayer(PAGE_MESSAGEBOX, 0);
  mState = STATE_SHOW_DOWNLOAD_ERROR;
}

void ChannelGhostManager::showRequestSent() {
  MessageBox* messageBox = getPage<MessageBox>(PAGE_MESSAGEBOX);
  messageBox->reset();
  s32 sentCount = fn_1_1664AC(::System::ptr_Nwc24Manager);
  Text::Info info;
  info.mMiis[0] = mFriendMii;
  if (sentCount < 5) {
    info.mIntToPass[0] = sentCount;
    messageBox->setMessageWindowText(BMG_REQUESTS_LEFT, &info);
  } else {
    messageBox->setMessageWindowText(BMG_NO_REQUESTS_LEFT, &info);
  }
  addPageLayer(PAGE_MESSAGEBOX, 0);
  mState = STATE_SHOW_REQUEST_SENT;
  ::System::SaveDataManager::spInstance->getCurrentLicense()->addSentChallenge();
  SectionMgr::sInstance->mRksysRequester->notifyNewLicenseContent();
  playSound(SOUND_GHOST_FOUND, -1);
}

void ChannelGhostManager::showRequestError() {
  MessageBox* messageBox = getPage<MessageBox>(PAGE_MESSAGEBOX);
  messageBox->reset();
  u32 bmgId = 0;
  switch (ServerMgr_getError(::System::ptr_Nwc24Manager)) {
  case 0:
    break;
  case 1:
    bmgId = BMG_REQUEST_ERROR_1;
    break;
  case 2:
    bmgId = BMG_REQUEST_ERROR_2;
    break;
  case 3:
    bmgId = BMG_REQUEST_ERROR_3;
    break;
  case 4:
    bmgId = BMG_REQUEST_ERROR_4;
    break;
  case 5:
    bmgId = BMG_REQUEST_ERROR_5;
    break;
  case 6:
    bmgId = BMG_REQUEST_ERROR_6;
    break;
  case 8:
    bmgId = BMG_REQUEST_ERROR_7;
    break;
  case 9:
    bmgId = BMG_NAME_WITH_ERROR;
    break;
  case 7:
    SectionMgr::sInstance->mRksysRequester->showMemoryError();
    leave(PAGE_COURSE_RANKING_GRAPH, 1);
    return;
  }
  Text::Info info;
  info.mIntToPass[0] = fn_1_158C00(::System::ptr_Nwc24Manager);
  messageBox->setMessageWindowText(bmgId, &info);
  addPageLayer(PAGE_MESSAGEBOX, 0);
  mState = STATE_SHOW_REQUEST_ERROR;
}

void ChannelGhostManager::onApprove(Approve& approve, f32 delay) {
  ::System::RaceConfig::spInstance->mMenuScenario.mPlayers[0].mPlayerType =
      ::System::RaceConfig::Player::TYPE_REAL_LOCAL;
  SectionMgr::sInstance->setNextSection(SECTION_SINGLE_P_LB_RACE_GHOST, 0);
  SectionMgr::sInstance->requestSceneChange(delay, 0xff);
}

PageId ChannelGhostManager::getNextPage() const { return mNextPageId; }

NW4R_UT_RTTI_DEF_DERIVED(ChannelGhostMenu, Page);
NW4R_UT_RTTI_DEF_DERIVED(ChannelGhostManager, Page);

} // namespace Pages

} // namespace UI
