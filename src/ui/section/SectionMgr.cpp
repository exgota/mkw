// The section manager: loads the sections, switches between them and keeps an eye on the power button, the HOME
// button and the disc drive.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#define NW4R_UT_COLOR_NO_DESTRUCTOR

#include <ui/section/SectionMgr.hpp>

#include <host_system/RKSystem.hpp>
#include <host_system/SystemManager.hpp>
#include <host_system/eggAsyncDvdStatus.hpp>
#include <net/NetManager.hpp>
#include <nw4r/lyt/lyt_init.hpp>
#include <rvl/os/os.h>
#include <rvl/os/osThread.h>
#include <sound/AudioManager.hpp>
#include <system/ChannelInstaller.hpp>
#include <system/GameScene.hpp>
#include <system/HomeMenuMgr.hpp>
#include <system/InitScene.hpp>
#include <system/MiiManager.hpp>
#include <system/Nwc24Manager.hpp>
#include <ui/NdevArgsExtractor.hpp>

extern "C" {
void NandManager_init(void* nandManager);
extern void* lbl_1_bss_40; // the NandManager
//! Draws the Miis that are still waiting.
void MiiRenderMgr_processAllAddRequests(void* miiRenderMgr);
extern void* lbl_1_bss_5710; // the MiiRenderMgr
}

namespace UI {

SectionMgr* SectionMgr::sInstance;

enum {
  DRIVE_STATUS_PAUSED = 8,
  //! How long to wait for the disc drive and the Miis before a scene changes.
  TRANSITION_FRAMES = 23,
  WAIT_MILLISECONDS = 10,
};

static inline EGG::ColorFader* getFader() {
  return System::RKSystem::spInstance->mSceneMgr->getCurrentFader();
}

static inline bool isFading() { return getFader()->getStatus() != EGG::Fader::ESTATUS_HIDDEN; }

Pages::System* SectionMgr::createSystemPages(s32 idx, SectionId id) {
  switch (idx) {
  case 0:
    if (Section::getSceneId(id) == SCENE_ID_RACE) {
      switch (id) {
      case SECTION_TEST_D:
      case SECTION_TEST_F:
      case SECTION_GP_INTRO:
      case SECTION_VS_RACE_INTRO:
      case SECTION_BALLOON_BATTLE_INTRO:
      case SECTION_MISSION_BOSS_INTRO:
      case SECTION_COMPETITON_BOSS_INTRO:
      case SECTION_GP:
      case SECTION_TT:
      case SECTION_P1VS:
      case SECTION_P2VS:
      case SECTION_P3VS:
      case SECTION_P4VS:
      case SECTION_P1TEAM_VS:
      case SECTION_P2TEAM_VS:
      case SECTION_P3TEAM_VS:
      case SECTION_P4TEAM_VS:
      case SECTION_P1BATTLE:
      case SECTION_P2BATTLE:
      case SECTION_P3BATTLE:
      case SECTION_P4BATTLE:
      case SECTION_MISSION_MODE:
      case SECTION_TOURNAMENT:
      case SECTION_GP_REPLAY:
      case SECTION_TT_REPLAY:
      case SECTION_GHOST_RACE_1:
      case SECTION_GHOST_RACE_2:
      case SECTION_WATCH_GHOST_FROM_CHANNEL:
      case SECTION_WATCH_GHOST_FROM_DOWNLOADS:
      case SECTION_WATCH_GHOST_FROM_MENU:
      case SECTION_GP_AWARD:
      case SECTION_VS_RACE_AWARD:
      case SECTION_AWARD_37:
      case SECTION_AWARD_38:
      case SECTION_ENDING_NORMAL_A:
      case SECTION_ENDING_TRUE_A:
        return new Pages::RecognizePadLocalRace;
      case SECTION_DEMO:
      case SECTION_P1_WIFI_VS:
      case SECTION_P2_WIFI_VS:
      case SECTION_P1_WIFI_VS_LIVEVIEW:
      case SECTION_P2_WIFI_VS_LIVEVIEW:
      case SECTION_P1_WIFI_BT:
      case SECTION_P2_WIFI_BT:
      case SECTION_P1_WIFI_BT_LIVEVIEW:
      case SECTION_P2_WIFI_BT_LIVEVIEW:
      case SECTION_P1_WIFI_FRIEND_VS:
      case SECTION_P1_WIFI_FRIEND_TEAMVS:
      case SECTION_P1_WIFI_FRIEND_BALLOON:
      case SECTION_P1_WIFI_FRIEND_COIN:
      case SECTION_P2_WIFI_FRIEND_VS:
      case SECTION_P2_WIFI_FRIEND_TEAMVS:
      case SECTION_P2_WIFI_FRIEND_BALLOON:
      case SECTION_P2_WIFI_FRIEND_COIN:
        return new Pages::RecognizePadWifiRace;
      }
      return nullptr;
    }
    switch (id) {
    case SECTION_P1_WIFI_VS_VOTING:
    case SECTION_P1_WIFI_BATTLE_VOTING:
    case SECTION_P2_WIFI_VS_VOTING:
    case SECTION_P2_WIFI_BATTLE_VOTING:
    case SECTION_P1_WIFI_FROOM_VS_VOTING:
    case SECTION_P1_WIFI_FROOM_TEAMVS_VOTING:
    case SECTION_P1_WIFI_FROOM_BALLOON_VOTING:
    case SECTION_P1_WIFI_FROOM_COIN_VOTING:
    case SECTION_P2_WIFI_FROOM_VS_VOTING:
    case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
    case SECTION_P2_WIFI_FROOM_BALLOON_VOTING:
    case SECTION_P2_WIFI_FROOM_COIN_VOTING:
      return new Pages::RecognizePadWifiRace;
    }
    return new Pages::RecognizePadMenu;
  case 1:
    return new Pages::DpdPointer;
  }
  return nullptr;
}

int SectionMgr::getSectionPriority(SectionId id) {
  if (id >= 0 && id <= SECTION_LAST) {
    switch (id) {
    case SECTION_TEST_6:
    case SECTION_TEST_7:
    case SECTION_AD:
      return 0;
      break;
    case SECTION_WIFI_DISCONNECT_GENERAL:
      return 2;
      break;
    case SECTION_WIFI_DISCONNECT_ERROR:
    case SECTION_CHANNEL_DISCONNECT_ERROR:
      return 3;
      break;
    case SECTION_1:
    case SECTION_ID_INSTALL_CHANNEL:
    case SECTION_LAUNCH_TITLE:
      return 4;
      break;
    case SECTION_MAIN_MENU_FROM_RESET:
    case SECTION_9B:
      return 5;
      break;
    case SECTION_CREATE_NEW_SAVE:
    case SECTION_CORRUPT_SAVE:
    case SECTION_COUNTRY_CHANGED:
    case SECTION_GAME_CANNOT_BE_SAVED:
    case SECTION_95:
      return 6;
      break;
    case SECTION_RETURN_TO_WIIMENU_2:
      return 7;
      break;
    case SECTION_RETURN_TO_WIIMENU_1:
      return 8;
      break;
    case SECTION_POWER_OFF_WII:
      return 9;
      break;
    case SECTION_CANNOT_ACCESS_SYSTEM_MEMORY:
    case SECTION_96:
      return 10;
      break;
    default:
      return 1;
      break;
    }
  }
  return -1;
}

SectionMgr* SectionMgr::createInstance() {
  sInstance = new SectionMgr;
  return sInstance;
}

void SectionMgr::destroyInstance() {
  delete sInstance;
  sInstance = nullptr;
}

SectionMgr::SectionMgr()
    : mCurSection(nullptr), mBootSectionId(SECTION_NONE), mUnknownSectionId(SECTION_NONE),
      mNextSectionId(SECTION_NONE), mPrevSectionId(SECTION_NONE), mOpeningFadeAnimIdx(0), mFadeAnimIdx(0),
      mFadeDelay(0), mFirstLoad(false), mStatusBitfield(7), mFadeOutColor(0xff), mTransitionFrame(-1),
      mFadeSceneAction(SCENE_ACTION_NONE), mSectionParams(nullptr) {}

SectionMgr::~SectionMgr() {
  delete mSectionParams;
  delete mRksysRequester;
  delete mSystemBMG;
}

void SectionMgr::init() {
  mCurSection = nullptr;
  mSystemBMG = new (System::InitScene::spInstance->getB(), 4) SystemBMGHolder;
  mSystemBMG->init();
  NandManager_init(lbl_1_bss_40);
  mRksysRequester = new (System::InitScene::spInstance->getB(), 4) RKSYSRequester;
  mRksysRequester->reset();
  mBootSectionId = mRksysRequester->init();
  mSectionParams = new SectionParams;
  nw4r::lyt::LytInit();
  pad.init();
  if (System::MiiManager::getStatus() != 0 && mBootSectionId != SECTION_CANNOT_ACCESS_SYSTEM_MEMORY) {
    mBootSectionId = SECTION_CANNOT_ACCESS_MII_DATA;
  }

  NdevArgsExtractor args;
  SectionId argsSectionId = args.extractAllArgs();
  if (mBootSectionId == SECTION_NONE) {
    mBootSectionId = argsSectionId;
  }
  if (mBootSectionId == SECTION_NONE) {
    mBootSectionId = SECTION_MAIN_MENU_FROM_BOOT;
  }
  if (mUnknownSectionId != SECTION_NONE) {
    mNextSectionId = mUnknownSectionId;
  } else {
    mNextSectionId = mBootSectionId;
  }
  mFadeAnimIdx = 0;
  mFirstLoad = true;
  EGG::AsyncDvdStatus::sInstance->mIsEnabled = true;
}

SceneId SectionMgr::getBootSectionSceneId() {
  if (mUnknownSectionId != SECTION_NONE) {
    return Section::getSceneId(mUnknownSectionId);
  }
  return Section::getSceneId(mBootSectionId);
}

void SectionMgr::loadSection() {
  if (mFirstLoad && (s32)System::SystemManager::sInstance->mLaunchType == 1) {
    pad.applyPads();
  }
  SectionId id = mNextSectionId;
  mOpeningFadeAnimIdx = mFadeAnimIdx;
  mNextSectionId = SECTION_NONE;
  mFadeDelay = 0;
  mFadeAnimIdx = 0;
  mTransitionFrame = -1;
  mFadeSceneAction = SCENE_ACTION_NONE;
  bool isRace = Section::getSceneId(id) == SCENE_ID_RACE;
  pad.resetPadsStatusAndSet0x54(!isRace);
  mCurSection = new Section;
  mCurSection->init(id);
}

void SectionMgr::enterSection() {
  mCurSection->enter(mOpeningFadeAnimIdx);
  updateStatusBitfield();
}

void SectionMgr::exitSection() {
  DVDResume();
  EGG::AsyncDvdStatus::sInstance->mIsEnabled = true;
  mRksysRequester->handleAllRequests();
  mPrevSectionId = mCurSection->mSectionId;
  mCurSection->exit();
  delete mCurSection;
  mCurSection = nullptr;
  mRksysRequester->requestSaveLicenseIfNewContent();
  mRksysRequester->handleAllRequests();

  if (System::ptr_Nwc24Manager->getJobState() == System::Nwc24Manager::JOB_STATE_RUNNING) {
    System::ptr_Nwc24Manager->stopJob();
    do {
      System::ptr_Nwc24Manager->update();
      OSSleepMilliseconds(WAIT_MILLISECONDS);
    } while (System::ptr_Nwc24Manager->getJobState() == System::Nwc24Manager::JOB_STATE_RUNNING);
  }
  if (getSectionPriority(mNextSectionId) > 3) {
    Net::NetManager::spInstance->scheduleShutdown();
    while (!Net::NetManager::spInstance->isTaskThreadIdle()) {
      OSSleepMilliseconds(WAIT_MILLISECONDS);
    }
  }
  updateStatusBitfield();

  switch (mNextSectionId) {
  case SECTION_POWER_OFF_WII:
    System::SystemManager::sInstance->shutdownSystem();
    break;
  case SECTION_ID_INSTALL_CHANNEL:
    System::ChannelInstaller::sInstance->installChannel(System::ChannelInstaller::CHANNEL_MARIO_KART, 0);
    break;
  case SECTION_LAUNCH_TITLE:
    System::ChannelInstaller::sInstance->launchTitleOrDisk(3, 0, nullptr);
    break;
  case SECTION_RETURN_TO_WIIMENU_1:
    System::SystemManager::sInstance->returnToMenu();
    break;
  case SECTION_RETURN_TO_WIIMENU_2:
    System::SystemManager::sInstance->restart();
    break;
  default:
    switch (mFadeSceneAction) {
    case SCENE_ACTION_CHANGING: {
      SceneId sceneId = Section::getSceneId(mNextSectionId);
      System::RKSystem::getStaticInstance()->getSceneMgr()->setNextSceneID(sceneId);
      break;
    }
    case SCENE_ACTION_CHANGE_AFTER_REINIT: {
      SceneId sceneId = Section::getSceneId(mNextSectionId);
      getGameScene()->mNextSceneId = sceneId;
      break;
    }
    }
    break;
  }
  if (mFirstLoad) {
    mFirstLoad = false;
  }
}

void SectionMgr::raceUpdate() {
  if (mFirstLoad) {
    mFirstLoad = false;
  }
  pad.update();
  mCurSection->updateSystemPages();
}

void SectionMgr::update() {
  if (mFadeSceneAction != SCENE_ACTION_NONE) {
    mRksysRequester->requestSaveLicenseIfNewContent();
  }
  mCurSection->update();
  mRksysRequester->update();

  switch (mFadeSceneAction) {
  case SCENE_ACTION_REINIT:
    if (mFadeDelay <= 0 && !isFading()) {
      getFader()->setColor(mFadeOutColor);
      getGameScene()->reinitAfterFadeOut();
      mTransitionFrame = 0;
      mFadeSceneAction = SCENE_ACTION_REINITIALIZING;
    }
    mFadeDelay--;
    break;
  case SCENE_ACTION_CHANGE:
    if (mFadeDelay <= 0 && !isFading()) {
      getFader()->setColor(mFadeOutColor);
      SceneId sceneId = Section::getSceneId(mNextSectionId);
      getGameScene()->changeScene(sceneId);
      mTransitionFrame = 0;
      mFadeSceneAction = SCENE_ACTION_CHANGING;
    }
    mFadeDelay--;
    break;
  }

  bool isTransitionOver = false;
  if (mTransitionFrame >= 0 && ++mTransitionFrame >= TRANSITION_FRAMES) {
    isTransitionOver = true;
  }
  if (isTransitionOver) {
    mCurSection->onTransition();
    if (lbl_1_bss_5710 != nullptr) {
      MiiRenderMgr_processAllAddRequests(lbl_1_bss_5710);
    }
  }
  updateStatusBitfield();
  updateDVDStatus(isTransitionOver);
}

void SectionMgr::menuUpdate() {
  if (mFirstLoad) {
    mFirstLoad = false;
  }
  pad.update();
  mCurSection->updateSystemPages();
  update();
}

void SectionMgr::calcSpectating() {
  pad.update();
  mCurSection->updateSystemPages();
  mCurSection->update();
  mRksysRequester->update();
  updateStatusBitfield();
  updateDVDStatus(false);
}

void SectionMgr::pause() { mCurSection->pause(); }

void SectionMgr::resume() { mCurSection->resume(); }

__declspec(noinline) void SectionMgr::setNextSection(SectionId id, u32 animDirection) {
  if (mNextSectionId == id) {
    return;
  }
  int curPriority = getSectionPriority(mNextSectionId);
  int priority = getSectionPriority(id);
  if (priority > curPriority) {
    mNextSectionId = id;
    mFadeAnimIdx = animDirection;
  } else {
    // The results are not used. They were probably printed.
    curPriority = getSectionPriority(mNextSectionId);
    priority = getSectionPriority(id);
  }
}

__declspec(noinline) void SectionMgr::requestSceneChange(s32 delay, u32 fadeOutColor) {
  switch (mFadeSceneAction) {
  case SCENE_ACTION_NONE:
    mFadeSceneAction = SCENE_ACTION_CHANGE;
    mFadeDelay = delay;
    mFadeOutColor = fadeOutColor;
    break;
  case SCENE_ACTION_REINIT:
  case SCENE_ACTION_CHANGE:
    mFadeSceneAction = SCENE_ACTION_CHANGE;
    if (delay < mFadeDelay) {
      mFadeDelay = delay;
      mFadeOutColor = fadeOutColor;
    }
    break;
  case SCENE_ACTION_REINITIALIZING:
    mFadeSceneAction = SCENE_ACTION_CHANGE_AFTER_REINIT;
    break;
  }
}

void SectionMgr::requestSceneReinit(s32 delay, u32 fadeOutColor) {
  switch (mFadeSceneAction) {
  case SCENE_ACTION_NONE:
    mFadeSceneAction = SCENE_ACTION_REINIT;
    mFadeDelay = delay;
    mFadeOutColor = fadeOutColor;
    break;
  case SCENE_ACTION_REINIT:
    if (delay < mFadeDelay) {
      mFadeDelay = delay;
      mFadeOutColor = fadeOutColor;
    }
    break;
  }
}

static inline void prepareToLeaveGame() {
  System::SystemManager::sInstance->setSystemPowerCallbacks();
  System::SystemManager::sInstance->_B6 = false;
  Audio::Manager::sInstance->lock();
}

void SectionMgr::handleHomeAction() {
  if ((mStatusBitfield & STATUS_4) == 0) {
    if ((mStatusBitfield & STATUS_SAVE_ERROR) != 0) {
      setNextSection(SECTION_RETURN_TO_WIIMENU_2, 0);
      requestSceneChange(0, 0xff);
    } else {
      setNextSection(SECTION_MAIN_MENU_FROM_RESET, 0);
      requestSceneChange(0, 0xff);
    }
  }
  prepareToLeaveGame();
}

void SectionMgr::requestGoToWiiMenu() {
  setNextSection(SECTION_RETURN_TO_WIIMENU_1, 0);
  requestSceneChange(0, 0xff);
  prepareToLeaveGame();
}

void SectionMgr::requestPowerOff() {
  setNextSection(SECTION_POWER_OFF_WII, 0);
  requestSceneChange(0, 0xff);
  prepareToLeaveGame();
}

const char* SectionMgr::getNextSectionArchiveName() { return Section::getArchiveName(mNextSectionId); }

bool SectionMgr::nextSectionHasBackModel() { return Section::hasBackModel(mNextSectionId); }

bool SectionMgr::nextSectionHasDriverModel() { return Section::hasDriverModel(mNextSectionId); }

void SectionMgr::updateStatusBitfield() {
  mStatusBitfield = 0;
  if (mCurSection != nullptr) {
    mStatusBitfield = mCurSection->isHomeMenuWorking();
  }
  if (mRksysRequester->hasError()) {
    mStatusBitfield |= STATUS_SAVE_ERROR;
  }

  bool isAllowed = true;
  isAllowed &= (mStatusBitfield & STATUS_HOME_MENU_FORBIDDEN) == 0;
  isAllowed &= isFading() ^ 1;
  isAllowed &= mFadeSceneAction == SCENE_ACTION_NONE;
  if (isAllowed != System::HomeMenuMgr::sInstance->mIsAllowed) {
    System::HomeMenuMgr::sInstance->mIsAllowed = isAllowed;
  }

  if ((mStatusBitfield & STATUS_SAVE_ERROR) != 0 && getSectionPriority(mNextSectionId) == 5) {
    mNextSectionId = SECTION_RETURN_TO_WIIMENU_2;
  }
}

void SectionMgr::updateDVDStatus(bool forceResume) {
  bool isNeeded = mCurSection->isDvdEnabled() || forceResume;
  if (isNeeded == true && DVDGetDriveStatus() == DRIVE_STATUS_PAUSED) {
    DVDResume();
    if (DVDGetDriveStatus() != DRIVE_STATUS_PAUSED) {
      EGG::AsyncDvdStatus::sInstance->mIsEnabled = true;
    }
  } else if (!isNeeded && DVDGetDriveStatus() != DRIVE_STATUS_PAUSED) {
    EGG::AsyncDvdStatus::sInstance->mIsEnabled = false;
    DVDPause();
  }
}

} // namespace UI
