// The pages that notice and explain a lost connection.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/page/Other/Disconnect.hpp>

#include <host_system/RKSystem.hpp>
#include <net/MiscPacketHandler.hpp>
#include <net/NetManager.hpp>
#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>
#include <system/RaceModeBattle.hpp>
#include <system/RaceModeOnlineVs.hpp>
#include <ui/ctrl/ManipulatorHandlers.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/page/Other/WWRaceSupporting.hpp>
#include <ui/page/System/RecognizePad.hpp>
#include <ui/section/SectionMgr.hpp>

using System::RaceConfig;
using System::RaceManager;
using System::RaceModeBattle;
using System::RaceModeOnlineVs;
using System::RKSystem;

namespace UI {

enum { SOUND_ID_ENTER = 5, SOUND_ID_OPEN = 0x1e };

enum {
  MESSAGE_ID_RESTART = 0x804,
  MESSAGE_ID_DISC_EJECTED = 0x818,
  MESSAGE_ID_BAD_MII_NAME = 0xfb0,
  MESSAGE_ID_INACTIVE = 0xfb2,
  MESSAGE_ID_UNKNOWN_ERROR = 0x11f8,
  MESSAGE_ID_A_BUTTON = 0x2520,
};

namespace Pages {

NW4R_UT_RTTI_DEF_DERIVED(DisconnectMgr, Page);
NW4R_UT_RTTI_DEF_DERIVED(DisconnectError, Page);

DisconnectMgr::DisconnectMgr() : mIsDisabled(false) {}

DisconnectMgr::~DisconnectMgr() {}

void DisconnectMgr::onInit() {
  mManipulatorManager.init(0, false);
  setManipulatorManager(&mManipulatorManager);
  initControlGroup(0);
  setTransitionSound(0, 0);
}

static inline bool isOnlineVs(RaceConfig::Settings::GameMode mode, const RaceConfig::Settings& settings) {
  return mode == RaceConfig::Settings::GAMEMODE_PRIVATE_VS ||
         settings.getGameMode() == RaceConfig::Settings::GAMEMODE_PUBLIC_VS;
}

//! @return Whether a player of this console has not moved for too long.
static inline BOOL isPlayerIdle() {
  RaceManager* raceManager = RaceManager::spInstance;
  RaceConfig* raceConfig = RaceConfig::spInstance;
  RaceConfig::Settings::GameMode mode = raceConfig->mRaceScenario.mSettings.mGameMode;
  if (raceConfig->mRaceScenario.isOnline(mode)) {
    if (isOnlineVs(mode, raceConfig->mRaceScenario.mSettings)) {
      return ((RaceModeOnlineVs*)raceManager->raceMode)->mIsPlayerIdle;
    }
    return ((RaceModeBattle*)raceManager->raceMode)->mIsPlayerIdle;
  }
  return FALSE;
}

static inline RecognizePad* getRecognizePad() {
  return castPage<RecognizePad>(SectionMgr::sInstance->mCurSection->mSystemPages[0]);
}

static inline WWRaceEndWait* getWaitPage() {
  return castPage<WWRaceEndWait>(SectionMgr::sInstance->mCurSection->mPages[PAGE_WWRACEEND_WAIT]);
}

void DisconnectMgr::onUpdate() {
  if (mIsDisabled) {
    return;
  }
  if (getState() != STATE_ACTIVE) {
    return;
  }
  if (RKSystem::spInstance->mSceneMgr->getCurrentSceneID() == SCENE_ID_RACE &&
      RaceManager::spInstance->spectatorMode) {
    return;
  }

  Net::DisconnectInfo info = Net::NetManager::spInstance->getDisconnectInfo();
  switch (info.type) {
  case Net::DISCONNECT_TYPE_NONE:
    break;
  case Net::DISCONNECT_TYPE_ERROR_CODE:
  case Net::DISCONNECT_TYPE_DISK_EJECTED:
  case Net::DISCONNECT_TYPE_UNRECOVERABLE_ERROR:
    SectionMgr::sInstance->mSectionParams->mDisconnectInfo = info;
    changeSectionBySceneChange(SECTION_WIFI_DISCONNECT_ERROR, 0, 0.0f);
    break;
  case Net::DISCONNECT_TYPE_CANT_JOIN_FRIEND:
    break;
  default:
    SectionMgr::sInstance->mSectionParams->mDisconnectInfo = info;
    changeSectionBySceneChange(SECTION_WIFI_DISCONNECT_ERROR, 0, 0.0f);
    break;
  }

  if (Section::getSceneId(SectionMgr::sInstance->getSectionId()) != SCENE_ID_RACE) {
    return;
  }
  bool isIdle = isPlayerIdle();
  isIdle |= Net::MiscPacketHandler::spInstance->m_unk1;
  switch (SectionMgr::sInstance->getSectionId()) {
  case SECTION_P1_WIFI_VS:
  case SECTION_P2_WIFI_VS:
  case SECTION_P1_WIFI_BT:
  case SECTION_P2_WIFI_BT:
  case SECTION_P1_WIFI_FRIEND_VS:
  case SECTION_P1_WIFI_FRIEND_TEAMVS:
  case SECTION_P1_WIFI_FRIEND_BALLOON:
  case SECTION_P1_WIFI_FRIEND_COIN:
  case SECTION_P2_WIFI_FRIEND_VS:
  case SECTION_P2_WIFI_FRIEND_TEAMVS:
  case SECTION_P2_WIFI_FRIEND_BALLOON:
  case SECTION_P2_WIFI_FRIEND_COIN: {
    RecognizePadWifiRace* page = castPage<RecognizePadWifiRace, Page>(getRecognizePad());
    if (page != nullptr && page->getState() == STATE_ACTIVE && page->mDuration > 3600) {
      isIdle = true;
    }
    break;
  }
  }
  WWRaceEndWait* waitPage = getWaitPage();
  if (waitPage != nullptr && waitPage->getState() == STATE_ACTIVE &&
      waitPage->mDuration > 10800) {
    isIdle = true;
  }
  if (isIdle) {
    SectionMgr::sInstance->mCurSection->scheduleDisconnection();
    changeSectionBySceneChange(SECTION_WIFI_DISCONNECT_GENERAL, 0, 0.0f);
  }
}

DisconnectError::DisconnectError() : mOnClickHandler(this, &DisconnectError::onClick) {}

DisconnectError::~DisconnectError() {}

void DisconnectError::onInit() {
  mManipulatorManager.init(1, false);
  setManipulatorManager(&mManipulatorManager);
  mManipulatorManager.setGlobalHandler(FORWARD_PRESS, mOnClickHandler, false);

  initControlGroup(2);
  addControl(0, &mMessageWindow, 0);
  mMessageWindow.load("message_window", "MessageWindow", "MessageWindow");
  addControl(1, &mAButton, 0);
  {
    ControlLoader loader(&mAButton);
    loader.load("message_window", "OKKey", "OKKey", nullptr);
  }

  setTransitionSound(SOUND_ID_ENTER, 0);
}

void DisconnectError::onActivate() {
  mAButton.mIsHidden = false;
  if (SectionMgr::sInstance->getSectionId() == SECTION_WIFI_DISCONNECT_GENERAL) {
    SectionMgr::sInstance->mCurSection->scheduleDisconnection();
    mMessageWindow.setMessage(MESSAGE_ID_INACTIVE);
    return;
  }

  if (SectionMgr::sInstance->getSectionId() == SECTION_WIFI_DISCONNECT_ERROR ||
      SectionMgr::sInstance->getSectionId() == SECTION_CHANNEL_DISCONNECT_ERROR) {
    mInfo = SectionMgr::sInstance->mSectionParams->mDisconnectInfo;
    SectionMgr::sInstance->mSectionParams->mDisconnectInfo.reset();
  } else {
    mInfo = Net::NetManager::spInstance->getDisconnectInfo();
  }

  switch (mInfo.type) {
  case Net::DISCONNECT_TYPE_ERROR_CODE: {
    Text::Info info;
    info.mIntToPass[0] = mInfo.code;
    mMessageWindow.setMessage(getErrorMessageId(mInfo.code), &info);
    SectionMgr::sInstance->mCurSection->scheduleDisconnection();
    break;
  }
  case Net::DISCONNECT_TYPE_BAD_MII_NAME:
    mMessageWindow.setMessage(MESSAGE_ID_BAD_MII_NAME);
    SectionMgr::sInstance->mCurSection->scheduleDisconnection();
    break;
  case Net::DISCONNECT_TYPE_DISK_EJECTED:
    mMessageWindow.setMessage(MESSAGE_ID_DISC_EJECTED);
    SectionMgr::sInstance->mCurSection->scheduleDisconnection();
    break;
  case Net::DISCONNECT_TYPE_UNRECOVERABLE_ERROR:
    mMessageWindow.setMessage(MESSAGE_ID_RESTART);
    mAButton.mIsHidden = true;
    mManipulatorManager.updatePlayerBitfield2(0);
    break;
  }
}

// The button of the message shows the controller of the first player.
void DisconnectError::afterControlUpdate() {
  Text::Info info;
  info.mPlayerId[0] = 0;
  mAButton.setMessage(MESSAGE_ID_A_BUTTON, &info);
}

void DisconnectError::beforeEntranceAnimations() { playSound(SOUND_ID_OPEN, -1); }

int DisconnectError::isHomeMenuWorking() const {
  if (SectionMgr::sInstance->getSectionId() == SECTION_WIFI_DISCONNECT_GENERAL) {
    return 0;
  }
  int result = 7;
  switch (mInfo.type) {
  case Net::DISCONNECT_TYPE_NONE:
  case Net::DISCONNECT_TYPE_ERROR_CODE:
  case Net::DISCONNECT_TYPE_BAD_MII_NAME:
  case Net::DISCONNECT_TYPE_CANT_JOIN_FRIEND:
  case Net::DISCONNECT_TYPE_DISK_EJECTED:
    result = 0;
    break;
  }
  return result;
}

//! The messages explain the error codes of Nintendo Wi-Fi Connection.
u32 DisconnectError::getErrorMessageId(s32 code) {
  if (code == 20100) {
    return 0x11f9;
  }
  if (code == 20101) {
    return 0x11fa;
  }
  if (code >= 20102 && code <= 20109) {
    return 0x11fb;
  }
  if (code == 20110) {
    return 0x11fc;
  }
  if (code >= 20111 && code <= 20999) {
    return 0x11fd;
  }
  if (code >= 23000 && code <= 23999) {
    return 0x11fe;
  }
  if (code == 29000) {
    return 0x11ff;
  }
  if (code == 29001) {
    return 0x1200;
  }
  if (code >= 31000 && code <= 31999) {
    return 0x1201;
  }
  if (code >= 33000 && code <= 33999) {
    return 0x1201;
  }
  if (code == 32001) {
    return 0x1203;
  }
  if (code == 32002) {
    return 0x1204;
  }
  if (code == 32003) {
    return 0x1205;
  }
  if (code == 32004) {
    return 0x1206;
  }
  if (code >= 33000 && code <= 33999) {
    return 0x1207;
  }
  if (code >= 50100 && code <= 50199) {
    return 0x1208;
  }
  if (code >= 50200 && code <= 50299) {
    return 0x1209;
  }
  if (code >= 50300 && code <= 50399) {
    return 0x120a;
  }
  if (code >= 50400 && code <= 50499) {
    return 0x120b;
  }
  if (code >= 51040 && code <= 51049) {
    return 0x120d;
  }
  if (code >= 51000 && code <= 51099) {
    return 0x120c;
  }
  if (code >= 51300 && code <= 51399) {
    return 0x120e;
  }
  if (code >= 51400 && code <= 51499) {
    return 0x120f;
  }
  if (code >= 52000 && code <= 52199) {
    return 0x120f;
  }
  if (code >= 52200 && code <= 52299) {
    return 0x1210;
  }
  if (code >= 52400 && code <= 52499) {
    return 0x1211;
  }
  if (code >= 52500 && code <= 52599) {
    return 0x1212;
  }
  if (code >= 52700 && code <= 52799) {
    return 0x1213;
  }
  if (code >= 54000 && code <= 54099) {
    return 0x1214;
  }
  if (code >= 60000 && code <= 99999) {
    return 0x1215;
  }
  return MESSAGE_ID_UNKNOWN_ERROR;
}

void DisconnectError::onClick(u32 hudSlotId) {
  if (SectionMgr::sInstance->getSectionId() == SECTION_WIFI_DISCONNECT_GENERAL) {
    changeSectionBySceneChange(SECTION_MAIN_MENU_FROM_MENU, 0, 0.0f);
    return;
  }
  switch (mInfo.type) {
  case Net::DISCONNECT_TYPE_ERROR_CODE:
  case Net::DISCONNECT_TYPE_BAD_MII_NAME:
  case Net::DISCONNECT_TYPE_DISK_EJECTED:
    changeSectionBySceneChange(SECTION_MAIN_MENU_FROM_MENU, 0, 0.0f);
    break;
  }
}

} // namespace Pages
} // namespace UI
