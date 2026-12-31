// The results of a match with friends.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/page/Other/WifiVSResults.hpp>

#include <net/NetManager.hpp>
#include <stdio.h>
#include <system/RaceConfig.hpp>
#include <ui/Sound.hpp>
#include <ui/ctrl/ManipulatorHandlers.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/section/SectionMgr.hpp>
#include <ui/text/Text.hpp>

typedef System::RaceConfig RaceConfig;
typedef RaceConfig::Player Player;
typedef RaceConfig::Settings Settings;

extern "C" u32 GetPositionBMGId(u32 position); // message with a position

namespace UI {
namespace Pages {

enum {
  ANIMATION_GROUP_FADE = 0,
};

enum {
  FADE_ANIMATION_HIDE = 0,
  FADE_ANIMATION_FADE_IN = 1,
  FADE_ANIMATION_FADE_OUT = 3,
};

enum {
  RESULT_ANIMATION_GROUP_LOOP = 0,
  RESULT_ANIMATION_GROUP_PLAYER = 1,
  RESULT_ANIMATION_GROUP_COLOR_ON = 2,
  RESULT_ANIMATION_GROUP_COLOR = 3,
  RESULT_ANIMATION_GROUP_CPU_COLOR = 4,
  RESULT_ANIMATION_GROUP_FLASH = 5,
};

enum {
  COLOR_ANIMATION_1P = 0,
  COLOR_ANIMATION_2P = 1,
  COLOR_ANIMATION_RED = 4,
  COLOR_ANIMATION_BLUE = 5,
};

enum {
  CPU_COLOR_ANIMATION_OFF = 0,
  CPU_COLOR_ANIMATION_RED = 1,
  CPU_COLOR_ANIMATION_BLUE = 2,
};

enum {
  SOUND_ID_GOOD = 0xee,
  SOUND_ID_WIN = 0xef,
  SOUND_ID_LOSE = 0xf0,
};

enum {
  MESSAGE_ID_DRAW = 0x4c2,
  MESSAGE_ID_RED_WINS = 0x4c0,
  MESSAGE_ID_BLUE_WINS = 0x4c1,
  MESSAGE_ID_FIRST = 0x4c3,
  MESSAGE_ID_SECOND = 0x4c4,
  MESSAGE_ID_THIRD = 0x4c5,
  MESSAGE_ID_OTHER_POSITION = 0x4c6,
  MESSAGE_ID_BLUE_LOSES = 0x4c9,
  MESSAGE_ID_RED_LOSES = 0x4ca,
  MESSAGE_ID_POINTS_UNIT = 0x521,
  MESSAGE_ID_POINTS = 0x522,
  MESSAGE_ID_RED_TEAM = 0x534,
  MESSAGE_ID_BLUE_TEAM = 0x535,
  MESSAGE_ID_BALLOON_BATTLE = 0x587,
  MESSAGE_ID_COIN_RUNNERS = 0x588,
  MESSAGE_ID_100CC = 0x58a,
  MESSAGE_ID_150CC = 0x58b,
  MESSAGE_ID_MIRROR = 0x58c,
  MESSAGE_ID_VS_RACE = 0x599, // followed by the one for team races
  MESSAGE_ID_MII_NAME = 0x251d,
};

NW4R_UT_RTTI_DEF_DERIVED(WifiAwardCongratulations, LayoutUIControl);

const char* WifiAwardCongratulations::getTypeName() const { return "WifiAwardCongratulations"; }

WifiAwardCongratulations::WifiAwardCongratulations() {}

WifiAwardCongratulations::~WifiAwardCongratulations() {}

void WifiAwardCongratulations::load() {
  ControlLoader loader(this);
  const char* animations[] = {
      "Fade", "Hide", "Fadein", "Show", "Fadeout", nullptr,
      nullptr,
  };
  loader.load("game_image", "WifiAwardCongratulations", "Congratulations", animations);
}

void WifiAwardCongratulations::initSelf() {
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE).playAnimationAtFrame(FADE_ANIMATION_HIDE, 0.0f);
}

void WifiAwardCongratulations::fadeIn() {
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE).playAnimationAtFrame(FADE_ANIMATION_FADE_IN, 0.0f);
}

void WifiAwardCongratulations::fadeOut() {
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE).playAnimationAtFrame(FADE_ANIMATION_FADE_OUT, 0.0f);
}

NW4R_UT_RTTI_DEF_DERIVED(WifiAwardResultItem, LayoutUIControl);

const char* WifiAwardResultItem::getTypeName() const { return "WifiAwardResultItem"; }

WifiAwardResultItem::WifiAwardResultItem() {}

WifiAwardResultItem::~WifiAwardResultItem() {}

void WifiAwardResultItem::load(s32 row, bool isSingleColumn) {
  ControlLoader loader(this);
  char variant[0x10];
  snprintf(variant, sizeof(variant) - 1, "Pos%d%s", row, (isSingleColumn && row < 6) ? "C" : "");
  const char* animations[] = {
      "Loop", "Loop", nullptr,
      "Player", "Player", "NetOther", nullptr,
      "PlayerColorOn", "PlayerColorOn", "PlayerColorOff", nullptr,
      "PlayerColorType", "PlayerColor1P", "PlayerColor2P", "PlayerColor3P", "PlayerColor4P",
      "PlayerColorRed", "PlayerColorBlue", nullptr,
      "CPUColorType", "CPUColorOff", "CPUColorRed", "CPUColorBlue", nullptr,
      "PlayerFlash", "FlashPlayer", "FlashNetOther", nullptr,
      nullptr,
  };
  loader.load("result", "WifiAwardItem", variant, animations);
  mAnimator.getAnimationGroupById(RESULT_ANIMATION_GROUP_PLAYER).playAnimationAtFrame(1, 0.0f);
  mAnimator.getAnimationGroupById(RESULT_ANIMATION_GROUP_COLOR_ON).playAnimationAtFrame(1, 0.0f);
  mAnimator.getAnimationGroupById(RESULT_ANIMATION_GROUP_COLOR).playAnimationAtFrame(COLOR_ANIMATION_1P, 0.0f);
  mAnimator.getAnimationGroupById(RESULT_ANIMATION_GROUP_CPU_COLOR).playAnimationAtFrame(CPU_COLOR_ANIMATION_OFF, 0.0f);
  mAnimator.getAnimationGroupById(RESULT_ANIMATION_GROUP_FLASH).playAnimationAtFrame(1, 0.0f);
}

void WifiAwardResultItem::initSelf() {
  mAnimator.getAnimationGroupById(RESULT_ANIMATION_GROUP_LOOP).playAnimationAtFrame(0, 0.0f);
}

void WifiAwardResultItem::setPlayer(u8 playerId, bool isTeamVS, bool hasTwoLocalPlayers) {
  if (RaceConfig::spInstance->mRaceScenario.mPlayers[playerId].mPlayerType ==
      Player::TYPE_NONE) {
    mIsHidden = true;
    return;
  }
  mIsHidden = false;
  if (!isTeamVS) {
    setTextBoxMessage("position",
        GetPositionBMGId(RaceConfig::spInstance->mMenuScenario.mPlayers[playerId]._e0));
  } else {
    setTextBoxMessage("position", 0);
  }
  setMiiPane("chara_icon", SectionMgr::getSectionParams()->mPlayerMiis, playerId, 2);
  setMiiPane("chara_icon_sha", SectionMgr::getSectionParams()->mPlayerMiis, playerId, 2);
  Text::Info nameInfo;
  nameInfo.mMiis[0] = SectionMgr::getSectionParams()->mPlayerMiis.getMii(playerId);
  setTextBoxMessage("mii_name", MESSAGE_ID_MII_NAME, &nameInfo);
  const u16 score = RaceConfig::spInstance->mMenuScenario.mPlayers[playerId].mGpScore;
  Text::Info pointsInfo;
  pointsInfo.mIntToPass[0] = score;
  setTextBoxMessage("point", MESSAGE_ID_POINTS, &pointsInfo);
  setTextBoxMessage("pts", MESSAGE_ID_POINTS_UNIT, &pointsInfo);

  Player* players = RaceConfig::spInstance->mRaceScenario.mPlayers;
  Player& player = players[playerId];
  if (player.mPlayerType == Player::TYPE_REAL_LOCAL) {
    if (isTeamVS) {
      switch (player.mTeam) {
      case ::System::BATTLE_TEAM_RED:
        mAnimator.getAnimationGroupById(RESULT_ANIMATION_GROUP_COLOR).playAnimationAtFrame(COLOR_ANIMATION_RED, 0.0f);
        break;
      case ::System::BATTLE_TEAM_BLUE:
        mAnimator.getAnimationGroupById(RESULT_ANIMATION_GROUP_COLOR).playAnimationAtFrame(COLOR_ANIMATION_BLUE, 0.0f);
        break;
      }
    } else if (playerId != 0 &&
               players[(u8)(playerId - 1)].mPlayerType == Player::TYPE_REAL_LOCAL) {
      mAnimator.getAnimationGroupById(RESULT_ANIMATION_GROUP_COLOR).playAnimationAtFrame(COLOR_ANIMATION_2P, 0.0f);
    } else {
      mAnimator.getAnimationGroupById(RESULT_ANIMATION_GROUP_COLOR).playAnimationAtFrame(COLOR_ANIMATION_1P, 0.0f);
    }
    mAnimator.getAnimationGroupById(RESULT_ANIMATION_GROUP_COLOR_ON).playAnimationAtFrame(0, 0.0f);
    mAnimator.getAnimationGroupById(RESULT_ANIMATION_GROUP_CPU_COLOR).playAnimationAtFrame(CPU_COLOR_ANIMATION_OFF, 0.0f);
  } else {
    if (isTeamVS) {
      switch (player.mTeam) {
      case ::System::BATTLE_TEAM_RED:
        mAnimator.getAnimationGroupById(RESULT_ANIMATION_GROUP_CPU_COLOR).playAnimationAtFrame(CPU_COLOR_ANIMATION_RED, 0.0f);
        break;
      case ::System::BATTLE_TEAM_BLUE:
        mAnimator.getAnimationGroupById(RESULT_ANIMATION_GROUP_CPU_COLOR).playAnimationAtFrame(CPU_COLOR_ANIMATION_BLUE, 0.0f);
        break;
      }
    } else {
      mAnimator.getAnimationGroupById(RESULT_ANIMATION_GROUP_CPU_COLOR).playAnimationAtFrame(CPU_COLOR_ANIMATION_OFF, 0.0f);
    }
    mAnimator.getAnimationGroupById(RESULT_ANIMATION_GROUP_COLOR_ON).playAnimationAtFrame(1, 0.0f);
  }

  if (RaceConfig::spInstance->mRaceScenario.mPlayers[playerId].mPlayerType ==
      Player::TYPE_REAL_LOCAL) {
    mAnimator.getAnimationGroupById(RESULT_ANIMATION_GROUP_PLAYER).playAnimationAtFrame(0, 0.0f);
    mAnimator.getAnimationGroupById(RESULT_ANIMATION_GROUP_FLASH).playAnimationAtFrame(0, 0.0f);
  } else {
    mAnimator.getAnimationGroupById(RESULT_ANIMATION_GROUP_PLAYER).playAnimationAtFrame(1, 0.0f);
    mAnimator.getAnimationGroupById(RESULT_ANIMATION_GROUP_FLASH).playAnimationAtFrame(1, 0.0f);
  }
}

NW4R_UT_RTTI_DEF_DERIVED(WiFiVSResults, Page);

WiFiVSResults::WiFiVSResults() : mOnClickHandler(this, &WiFiVSResults::onClick) {}

WiFiVSResults::~WiFiVSResults() {}

void WiFiVSResults::onInit() {
  initPlayerCounts();
  mPageManipulatorManager.init(1, false);
  setManipulatorManager(&mPageManipulatorManager);
  mPageManipulatorManager.setGlobalHandler(FORWARD_PRESS, mOnClickHandler, false);
  mPageManipulatorManager.updatePlayerBitfield2(0);
  initControlGroup(14);
  addControl(0, &mModeName, 0);
  {
    ControlLoader loader(&mModeName);
    loader.load("demo", "WifiAwardType", "Type", nullptr);
  }
  addControl(1, &mCongratulations, 0);
  mCongratulations.load();
  bool isSingleColumn = false;
  if (mPlayerCount <= 6 && !mIsTeamVS) {
    isSingleColumn = true;
  }
  for (u8 i = 0; i < 12; i++) {
    addControl(i + 2, &mResults[i], 0);
    mResults[i].load(i, isSingleColumn);
  }
}

void WiFiVSResults::onActivate() {
  mIsClicked = false;
  switch (SectionMgr::sInstance->getSectionId()) {
  case SECTION_P1_WIFI_FRIEND_VS:
  case SECTION_P1_WIFI_FRIEND_TEAMVS:
  case SECTION_P2_WIFI_FRIEND_VS:
  case SECTION_P2_WIFI_FRIEND_TEAMVS:
    mIsShown = SectionMgr::getSectionParams()->mOnlineParams.mCurrentRaceNumber >= 3;
    break;
  case SECTION_P1_WIFI_FRIEND_BALLOON:
  case SECTION_P1_WIFI_FRIEND_COIN:
  case SECTION_P2_WIFI_FRIEND_BALLOON:
  case SECTION_P2_WIFI_FRIEND_COIN:
    mIsShown = SectionMgr::getSectionParams()->mBattleWins[0] >= 2 ||
               SectionMgr::getSectionParams()->mBattleWins[1] >= 2;
    break;
  }
  if (mIsShown) {
    updateModeName();
    updateCongratulations();
    updateResults();
  }
}

void WiFiVSResults::beforeEntranceAnimations() {
  if (!mIsShown) {
    endState();
  }
}

void WiFiVSResults::afterEntranceAnimations() {
  if (!mIsShown) {
    endStateAnimated(0, 0.0f);
  } else {
    mCongratulations.fadeIn();
  }
}

void WiFiVSResults::beforeExitAnimations() {
  if (!mIsShown) {
    endExitState();
  }
}

void WiFiVSResults::afterControlUpdate() {
  if (getState() == STATE_ACTIVE && (mIsClicked || mCurStateDuration >= 300)) {
    endStateAnimated(0, 0.0f);
  }
}

void WiFiVSResults::onClick(u32 hudSlotId) { mIsClicked = true; }

void WiFiVSResults::initPlayerCounts() {
  mIsTeamVS = (RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
               Settings::MODE_FLAG_TEAMS) != 0;
  mPlayerCount = RaceConfig::spInstance->mRaceScenario.mPlayerCount;
  switch (SectionMgr::sInstance->getSectionId()) {
  case SECTION_P1_WIFI_FRIEND_VS ... SECTION_P1_WIFI_FRIEND_COIN:
    mLocalPlayerCount = 1;
    break;
  case SECTION_P2_WIFI_FRIEND_VS ... SECTION_P2_WIFI_FRIEND_COIN:
    mLocalPlayerCount = 2;
    break;
  }
}

void WiFiVSResults::updateModeName() {
  u32 bmgId = 0;
  Text::Info info;
  const char* icon = nullptr;
  Settings& settings = RaceConfig::spInstance->mRaceScenario.mSettings;
  switch (settings.mGameMode) {
  case Settings::GAMEMODE_PRIVATE_VS:
    icon = "icon_11_flag";
    bmgId = ((settings.mModeFlags >> 1) & 1) + MESSAGE_ID_VS_RACE;
    switch ((s32)settings.mEngineClass) {
    case 1:
      info.mBmgToPass[0] = MESSAGE_ID_100CC;
      break;
    case 2:
      if (settings.mModeFlags & Settings::MODE_FLAG_MIRROR) {
        info.mBmgToPass[0] = MESSAGE_ID_MIRROR;
      } else {
        info.mBmgToPass[0] = MESSAGE_ID_150CC;
      }
      break;
    }
    break;
  case Settings::GAMEMODE_PRIVATE_BATTLE:
    switch ((s32)settings.mBattleType) {
    case 0:
      icon = "icon_09_balloon";
      bmgId = MESSAGE_ID_BALLOON_BATTLE;
      break;
    case 1:
      icon = "icon_10_coin";
      bmgId = MESSAGE_ID_COIN_RUNNERS;
      break;
    }
    break;
  }
  mModeName.setPicturePane("cup_icon", icon);
  mModeName.setTextBoxMessage("cup_name", bmgId, &info);
}

void WiFiVSResults::updateCongratulations() {
  if (mIsTeamVS) {
    u32 teamBmgId = 0;
    u32 bmgId = 0;
    s32 winningTeam = SectionMgr::getSectionParams()->mLastBattleWinningTeam;
    if (winningTeam == 2) {
      bmgId = MESSAGE_ID_DRAW;
      teamBmgId = 0;
      Audio::RSARPlayer::playSoundById(SOUND_ID_LOSE, 0, nullptr);
    } else {
      bool isWinner = false;
      for (u8 i = 0; i < mLocalPlayerCount; i++) {
        u8 playerId = Net::NetManager::spInstance->getLocalPlayerId(i);
        if (winningTeam ==
            RaceConfig::spInstance->mRaceScenario.mPlayers[playerId].mTeam) {
          isWinner = true;
          break;
        }
      }
      if (isWinner) {
        switch (winningTeam) {
        case ::System::BATTLE_TEAM_RED:
          teamBmgId = MESSAGE_ID_RED_WINS;
          bmgId = MESSAGE_ID_RED_TEAM;
          break;
        case ::System::BATTLE_TEAM_BLUE:
          teamBmgId = MESSAGE_ID_BLUE_WINS;
          bmgId = MESSAGE_ID_BLUE_TEAM;
          break;
        }
        Audio::RSARPlayer::playSoundById(SOUND_ID_WIN, 0, nullptr);
      } else {
        switch (winningTeam) {
        case ::System::BATTLE_TEAM_RED:
          teamBmgId = MESSAGE_ID_RED_LOSES;
          bmgId = MESSAGE_ID_BLUE_TEAM;
          break;
        case ::System::BATTLE_TEAM_BLUE:
          teamBmgId = MESSAGE_ID_BLUE_LOSES;
          bmgId = MESSAGE_ID_RED_TEAM;
          break;
        }
        Audio::RSARPlayer::playSoundById(SOUND_ID_LOSE, 0, nullptr);
      }
    }
    Text::Info info;
    info.mBmgToPass[0] = teamBmgId;
    mCongratulations.setTextBoxMessage("text_00", bmgId, &info);
    mCongratulations.setTextBoxMessage("text_light", teamBmgId);
  } else {
    u8 bestPosition = 12;
    for (u8 i = 0; i < mLocalPlayerCount; i++) {
      u8 playerId = Net::NetManager::spInstance->getLocalPlayerId(i);
      u8 position = RaceConfig::spInstance->mMenuScenario.mPlayers[playerId]._e0;
      if (position < bestPosition) {
        bestPosition = position;
      }
    }
    u32 bmgId;
    u32 soundId = SOUND_ID_GOOD;
    switch (bestPosition) {
    case 1:
      bmgId = MESSAGE_ID_FIRST;
      soundId = SOUND_ID_WIN;
      break;
    case 2:
      bmgId = MESSAGE_ID_SECOND;
      break;
    case 3:
      bmgId = MESSAGE_ID_THIRD;
      break;
    default:
      bmgId = MESSAGE_ID_OTHER_POSITION;
      soundId = SOUND_ID_LOSE;
      break;
    }
    mCongratulations.setMessage(bmgId);
    Audio::RSARPlayer::playSoundById(soundId, 0, nullptr);
  }
}

void WiFiVSResults::updateResults() {
  bool hasTwoLocalPlayers = mLocalPlayerCount >= 2;
  if (mIsTeamVS) {
    for (u8 i = 0; i < 12; i++) {
      mResults[i].setPlayer(11, mIsTeamVS, hasTwoLocalPlayers);
    }
    // the red team is on the left, the blue team on the right
    for (u8 i = 0; i < mPlayerCount; i++) {
      u8 row = RaceConfig::spInstance->mMenuScenario.mPlayers[i]._e0 - 1;
      if (RaceConfig::spInstance->mRaceScenario.mPlayers[i].mTeam == ::System::BATTLE_TEAM_BLUE) {
        row += 6;
      }
      mResults[row].setPlayer(i, mIsTeamVS, hasTwoLocalPlayers);
    }
  } else {
    for (u8 i = 0; i < mPlayerCount; i++) {
      s32 row = RaceConfig::spInstance->mMenuScenario.mPlayers[i]._e0 - 1;
      mResults[row].setPlayer(i, mIsTeamVS, hasTwoLocalPlayers);
    }
    for (u8 i = mPlayerCount; i < 12; i++) {
      mResults[i].setPlayer(i, mIsTeamVS, hasTwoLocalPlayers);
    }
  }
}

} // namespace Pages
} // namespace UI
