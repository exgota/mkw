#include <ui/ctrl/CtrlRace/CtrlRaceWifi.hpp>

#include <stdio.h>

#include <nw4r/math/mathCast.hpp>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>
#include <ui/section/SectionParams.hpp>
#include <ui/text/Text.hpp>

namespace UI {

NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceWifiStartMessage, CtrlRaceBase);
NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceWifiFinishMessage, CtrlRaceBase);
NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceWaitSymbol, CtrlRaceBase);

enum {
  MESSAGE_FINISH = 1340,
  MESSAGE_FINISH_LOSS = 1341,
  MESSAGE_FINISH_WIN = 1342,
  MESSAGE_FIRST_ENGINE_CLASS = 1417,
  MESSAGE_MIRROR = 1420,
  MESSAGE_START_WORLDWIDE = 1440,
  MESSAGE_START_FIRST_RACE = 1441,
  MESSAGE_START_BALLOON_BATTLE = 1445,
  MESSAGE_START_COIN_RUNNERS = 1446,
  MESSAGE_PLAYER_COUNT = 1447,
  MESSAGE_RED_TEAM = 1449,
  MESSAGE_BLUE_TEAM = 1450
};

// Reads the section manager again instead of reusing an earlier read of it.
inline const SectionMgr* const& getSectionMgr() {
  return SectionMgr::sInstance;
}

inline s32 getOnlineRaceNumber() {
  return getSectionMgr()->mSectionParams->mOnlineParams.mCurrentRaceNumber;
}

const char* CtrlRaceWifiStartMessage::getTypeName() const {
  return "CtrlRaceWifiStartMessage";
}

void CtrlRaceWifiStartMessage::load(u32 variant, u8 hudSlotId) {
  mHudSlotId = hudSlotId;
  char variantName[0x20];
  snprintf(variantName, sizeof(variantName), "StartMessage_%d_%d", variant,
           hudSlotId);
  ControlLoader loader(this);
  loader.load("game_image", "WifiMessage", variantName, nullptr);
  mTextBox = getPaneByName("TextBox_00");

  Text::Info info;
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
      System::RaceConfig::Settings::MODE_FLAG_MIRROR) {
    info.mBmgToPass[0] = MESSAGE_MIRROR;
  } else {
    info.mBmgToPass[0] =
        System::RaceConfig::spInstance->mRaceScenario.mSettings.mEngineClass +
        MESSAGE_FIRST_ENGINE_CLASS;
  }
  info.mBmgToPass[1] = MESSAGE_PLAYER_COUNT;
  info.mIntToPass[0] =
      System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
      System::RaceConfig::Settings::MODE_FLAG_TEAMS) {
    if (System::RaceConfig::spInstance->mRaceScenario.getPlayerTeam(
            getPlayerId()) == System::BATTLE_TEAM_RED) {
      info.mBmgToPass[2] = MESSAGE_RED_TEAM;
    } else if (System::RaceConfig::spInstance->mRaceScenario.getPlayerTeam(
                   getPlayerId()) == System::BATTLE_TEAM_BLUE) {
      info.mBmgToPass[2] = MESSAGE_BLUE_TEAM;
    }
  }

  u32 messageId = MESSAGE_START_WORLDWIDE;
  switch (getSectionId()) {
  case SECTION_P1VS:
  case SECTION_P2VS:
  case SECTION_P1TEAM_VS:
  case SECTION_P2TEAM_VS:
  case SECTION_P1_WIFI_FRIEND_VS:
  case SECTION_P1_WIFI_FRIEND_TEAMVS:
  case SECTION_P2_WIFI_FRIEND_VS:
  case SECTION_P2_WIFI_FRIEND_TEAMVS:
    messageId = getOnlineRaceNumber() + MESSAGE_START_FIRST_RACE;
    break;
  case SECTION_P1BATTLE:
  case SECTION_P2BATTLE:
  case SECTION_P1_WIFI_BT:
  case SECTION_P2_WIFI_BT:
  case SECTION_P1_WIFI_FRIEND_BALLOON:
  case SECTION_P1_WIFI_FRIEND_COIN:
  case SECTION_P2_WIFI_FRIEND_BALLOON:
  case SECTION_P2_WIFI_FRIEND_COIN:
    messageId = !System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType ? 1445 : 1446;
    break;
  }
  setMessage(messageId, &info);
}

bool CtrlRaceWifiStartMessage::hasStarted() {
  return !System::RaceManager::spInstance->isAtLeastStage(System::COUNTDOWN);
}

bool CtrlRaceWifiStartMessage::isInactive() {
  return System::RaceManager::spInstance->isAtLeastStage(System::COUNTDOWN);
}

void CtrlRaceWifiStartMessage::setPanePosition(f32 distance) {
  mTextBox->mAlpha = 255.0f * (1.0f - nw4r::math::FAbs(distance));
  mIsHidden = 1.0f == nw4r::math::FAbs(distance);
}

void CtrlRaceWifiStartMessage::onUpdate() { updatePausePosition(); }

const char* CtrlRaceWifiFinishMessage::getTypeName() const {
  return "CtrlRaceWifiFinishMessage";
}

void CtrlRaceWifiFinishMessage::load(u32 variant, u8 hudSlotId) {
  char variantName[0x20];
  snprintf(variantName, sizeof(variantName), "FinishMessage_%d_%d", variant,
           hudSlotId);
  ControlLoader loader(this);
  loader.load("game_image", "WifiMessage", variantName, nullptr);
  mTextBox = getPaneByName("TextBox_00");
  mMessageId = 0;
  resetMsg();
  mHudSlotId = hudSlotId;
}

bool CtrlRaceWifiFinishMessage::hasStarted() {
  return System::RaceManager::spInstance->isAtLeastStage(
             (System::RaceStage)4) ||
         (System::RaceManager::spInstance->getPlayer(getPlayerId())->flags &
          System::FINISHED);
}

bool CtrlRaceWifiFinishMessage::isInactive() { return false; }

void CtrlRaceWifiFinishMessage::setPanePosition(f32 distance) {
  mTextBox->mAlpha = 255.0f * (1.0f - nw4r::math::FAbs(distance));
  if (!isBattle(getRaceConfig()) &&
      -1.0f != distance && mMessageId == 0) {
    switch ((s32)System::RaceManager::spInstance->getPlayer(getPlayerId())
                ->somethingRaceEndMessageOnline) {
    case 2:
      mMessageId = MESSAGE_FINISH;
      break;
    case 3:
      mMessageId = MESSAGE_FINISH_WIN;
      break;
    case 4:
      mMessageId = MESSAGE_FINISH_LOSS;
      break;
    }
    if (mMessageId == MESSAGE_FINISH && mHudSlotId == 1) {
      switch (
          (s32)System::RaceManager::spInstance->getPlayer(getPlayerId() - 1)
              ->somethingRaceEndMessageOnline) {
      case 3:
        mMessageId = MESSAGE_FINISH_WIN;
        break;
      case 4:
        mMessageId = MESSAGE_FINISH_LOSS;
        break;
      }
    }
    if (mMessageId != 0) {
      setMessage(mMessageId);
    }
  }

  mIsHidden =
      isBattle(getRaceConfig()) || 1.0f == nw4r::math::FAbs(distance);
}

void CtrlRaceWifiFinishMessage::onUpdate() { updatePausePosition(); }

const char* CtrlRaceWaitSymbol::getTypeName() const {
  return "CtrlRaceWaitSymbol";
}

void CtrlRaceWaitSymbol::load(u32, u8 hudSlotId) {
  mHudSlotId = hudSlotId;
  ControlLoader loader(this);
  const char* groups[] = {"Loop", "Loop", nullptr, nullptr};
  loader.load("message_window", "RaceBusySymbol", "RaceBusySymbol", groups);
  mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
  mPartsNull = getPaneByName("parts_null");
}

bool CtrlRaceWaitSymbol::hasStarted() {
  return !System::RaceManager::spInstance->isAtLeastStage(System::COUNTDOWN);
}

bool CtrlRaceWaitSymbol::isInactive() {
  return System::RaceManager::spInstance->isAtLeastStage(System::COUNTDOWN);
}

void CtrlRaceWaitSymbol::setPanePosition(f32 distance) {
  mPartsNull->mAlpha = 255.0f * (1.0f - nw4r::math::FAbs(distance));
  mIsHidden = 1.0f == nw4r::math::FAbs(distance);
}

void CtrlRaceWaitSymbol::onUpdate() { updatePausePosition(); }

} // namespace UI
