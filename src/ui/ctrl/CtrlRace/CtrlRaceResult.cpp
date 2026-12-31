#include <ui/ctrl/CtrlRace/CtrlRaceResult.hpp>

#include <ui/ctrl/CtrlRace/RaceAccess.hpp>

extern "C" int snprintf(char* str, size_t n, const char* format, ...);
extern "C" u32 GetPositionBMGId(u32 position);
extern "C" u32 fn_1_3233C0(s32 characterId, BOOL isShort);
extern "C" const char* getCharacterPane(s32 characterId);
extern "C" u32 getCurrentID__Q22UI10SectionPadCFUl(void* padManager, u32 hudSlotId);

namespace UI {

NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceResult, LayoutUIControl);

static const char PLAYER_NAME_PANE[] = "player_name";

static Text::Info sScoreInfo;

enum {
  GROUP_FADE,
  GROUP_LOOP,
  GROUP_SELECT,
  GROUP_TEAM,
  GROUP_PLAYER
};

enum {
  MESSAGE_PLAYER_NAME = 0x251d,
  MESSAGE_WHEEL = 0x25f2,
  MESSAGE_SCORE = 0x522,
  MESSAGE_POINTS = 0x523,
  MESSAGE_TIME = 0x578
};

enum { FIRST_MII_CHARACTER = 24 };

template <typename T>
static inline T* findPane(const MainLayout& layout, const char* name) {
  nw4r::lyt::Pane* pane = layout.getPaneByName(name);
  if (pane == nullptr) {
    return nullptr;
  }
  return nw4r::ut::DynamicCast<T*>(pane);
}

const char* CtrlRaceResult::getTypeName() const { return "CtrlRaceResult"; }

void CtrlRaceResult::load() {
  ControlLoader loader(this);
  char* row = new char[8];
  snprintf(row, 8, "rank%d", mRow);
  const char* groups[] = {
      "Fade",      "Fadein",    "Main",    nullptr,
      "Loop",      "loop",      nullptr,
      "Select",    "selectOff", "selectOn", nullptr,
      "Team",      "off",       "red",     "blue",
      "red_other", "blue_other", nullptr,
      "Player",    "1P",        "2P",      "3P",
      "4P",        "Other",     "TeamBlue", "TeamRed",
      nullptr,     nullptr};
  loader.load("result", getControlName(), row, groups);
  playAnimation(GROUP_FADE, 1);
  playAnimation(GROUP_LOOP, 0);
  playAnimation(GROUP_SELECT, 0);
  playAnimation(GROUP_TEAM, 0);
  playAnimation(GROUP_PLAYER, 4);
  setSoundIds(0xdf, 0xe0);
  mScoreMessageId = 0x521;
}

void CtrlRaceResult::fillCharacter(u8 playerId) {
  s32 characterId =
      getRaceConfig()->mRaceScenario.mPlayers[playerId].mCharacterId;
  const MiiGroup& miis = getSectionParams()->mPlayerMiis;
  if (isOnline(getRaceConfig()) || characterId >= FIRST_MII_CHARACTER) {
    setMiiPane("chara_icon", miis, playerId, 2);
    setMiiPane("chara_icon_sha", miis, playerId, 2);
  } else {
    const char* picture = getCharacterPane(characterId);
    setPicturePane("chara_icon_sha", picture);
    setPicturePane("chara_icon", picture);
    findPane<nw4r::lyt::Picture>(mLayout, "chara_icon_sha")->SetVisible(true);
    findPane<nw4r::lyt::Picture>(mLayout, "chara_icon")->SetVisible(true);
  }
}

// Loads the race config itself: fillController needs this order of loads.
static inline bool isCurrentRaceOnline() {
  bool isOnlineRace = false;
  System::RaceConfig* raceConfig = System::RaceConfig::spInstance;
  if (System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS <=
          raceConfig->mRaceScenario.mSettings.mGameMode &&
      raceConfig->mRaceScenario.mSettings.mGameMode <=
          System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE) {
    isOnlineRace = true;
  }
  return isOnlineRace;
}

void CtrlRaceResult::fillController(u8 playerId) {
  if (isCurrentRaceOnline()) {
    setTextBoxMessage("handle_text",
                      getSectionParams()->mOnlineParams.mRankBMG[playerId]);
    return;
  }
  const System::RaceConfig::Player& player =
      getRaceConfig()->mRaceScenario.mPlayers[playerId];
  if (player.mPlayerType == System::RaceConfig::Player::TYPE_GHOST &&
      player.mControllerId == WHEEL) {
    setTextBoxMessage("handle_text", MESSAGE_WHEEL);
  } else if (player.mPlayerType ==
                 System::RaceConfig::Player::TYPE_REAL_LOCAL &&
             SectionPad::getType(getCurrentID__Q22UI10SectionPadCFUl(
                 &SectionMgr::sInstance->pad, playerId)) == WHEEL) {
    setTextBoxMessage("handle_text", MESSAGE_WHEEL);
  } else {
    resetTextBoxMessage("handle_text");
  }
}

void CtrlRaceResult::fillName(u8 playerId) {
  Text::Info info;
  MiiGroup& miis = getSectionParams()->mPlayerMiis;
  const System::RaceConfig::Player* players =
      getRaceConfig()->mRaceScenario.mPlayers;
  const System::RaceConfig::Player* player = players;
  player += playerId;
  s32 playerType = players[playerId].mPlayerType;
  bool isMultiplayer = (u32)getRaceConfig()->mRaceScenario.mLocalPlayerCount >= 2;
  if (player->mCharacterId >= FIRST_MII_CHARACTER) {
    info.mMiis[0] = miis.getMii(playerId);
    setTextBoxMessage(PLAYER_NAME_PANE, MESSAGE_PLAYER_NAME, &info);
  } else if (!isOnline(getRaceConfig()) && isMultiplayer ||
             playerType == System::RaceConfig::Player::TYPE_CPU) {
    setTextBoxMessage("player_name", fn_1_3233C0(player->mCharacterId, true));
  } else {
    info.mMiis[0] = miis.getMii(playerId);
    setTextBoxMessage(PLAYER_NAME_PANE, MESSAGE_PLAYER_NAME, &info);
  }
  resetTextBoxMessage("time");
}

void CtrlRaceResult::clearName() { resetTextBoxMessage(PLAYER_NAME_PANE); }

void CtrlRaceResult::setCharacter(s32 characterId) {
  const char* picture = getCharacterPane(characterId);
  if (picture) {
    setPicturePane("chara_icon_sha", picture);
    setPicturePane("chara_icon", picture);
    findPane<nw4r::lyt::Picture>(mLayout, "chara_icon_sha")->SetVisible(true);
    findPane<nw4r::lyt::Picture>(mLayout, "chara_icon")->SetVisible(true);
  } else {
    findPane<nw4r::lyt::Picture>(mLayout, "chara_icon_sha")->SetVisible(false);
    findPane<nw4r::lyt::Picture>(mLayout, "chara_icon")->SetVisible(false);
  }
}

void CtrlRaceResult::fillScore(s32 score, u32 messageId) {
  Text::Info info;
  mScoreMessageId = messageId;
  mDisplayedScore = score * 10;
  mFinalScore = mRemaining + mDisplayedScore;
  info.mIntToPass[0] = score;
  setTextBoxMessage("total_score", MESSAGE_SCORE, &info);
  setTextBoxMessage("total_point", mScoreMessageId, &info);
}

void CtrlRaceResult::addPoints(s32 points, bool hasSound) {
  Text::Info info;
  mRemaining = 10.0f * points;
  mFinalScore = mRemaining + mDisplayedScore;
  if (isOnline(getRaceConfig())) {
    mStep = (f32)points > 0.0f
                ? (2.0f > points / 10.0f ? 2.0f : points / 10.0f)
                : (-2.0f < points / 10.0f ? -2.0f : points / 10.0f);
  } else {
    mStep = (f32)points > 0.0f ? 2.0f : -2.0f;
  }
  mHasSound = hasSound;
  mIsGain = points > 0;
  info.mIntToPass[0] = points;
  setTextBoxMessage("get_point", MESSAGE_POINTS, &info);
}

void CtrlRaceResult::fillFinishTime(u8 playerId) {
  Text::Info info;
  System::Time time;
  getFinishTime(playerId, &time);
  u8 minutes;
  u8 seconds;
  u16 milliseconds;
  getClampedTime(time, &minutes, &seconds, &milliseconds);
  info.mIntToPass[0] = minutes;
  info.mIntToPass[1] = seconds;
  info.mIntToPass[2] = milliseconds;
  setTextBoxMessage("time", MESSAGE_TIME, &info);
  resetTextBoxMessage(PLAYER_NAME_PANE);
}

void CtrlRaceResult::init() { LayoutUIControl::init(); }

void CtrlRaceResult::onUpdate() {
  if (getPage()->mCurrentState != 4) {
    return;
  }
  s32 previousScore = (s32)mDisplayedScore / 10;
  if (mIsGain && mRemaining > 0.05f) {
    mRemaining -= mStep;
    mDisplayedScore += mStep;
    if ((s32)mDisplayedScore / 10 > previousScore - 0.05f) {
      s32 score = (s32)mDisplayedScore / 10 + 1;
      if (mHasSound) {
        playSound(0xde, -1);
      }
      s32 finalScore = mFinalScore / 10;
      if (finalScore < score) {
        mRemaining = 0.0f;
        score = finalScore;
      }
      sScoreInfo.mIntToPass[0] = score;
      setTextBoxMessage("total_score", MESSAGE_SCORE, &sScoreInfo);
      setTextBoxMessage("total_point", mScoreMessageId, &sScoreInfo);
    }
  } else if (!mIsGain && mRemaining < -0.05f) {
    mRemaining -= mStep;
    mDisplayedScore += mStep;
    if ((s32)mDisplayedScore / 10 < previousScore + 0.05f) {
      s32 score = (s32)mDisplayedScore / 10 - 1;
      if (mHasSound) {
        playSound(0xde, -1);
      }
      s32 finalScore = mFinalScore / 10;
      if (finalScore > score) {
        mRemaining = 0.0f;
        score = finalScore;
      }
      sScoreInfo.mIntToPass[0] = score;
      setTextBoxMessage("total_score", MESSAGE_SCORE, &sScoreInfo);
      setTextBoxMessage("total_point", mScoreMessageId, &sScoreInfo);
    }
  }
}

void CtrlRaceResult::highlightLocalPlayer(u32 playerId) {
  playAnimation(GROUP_TEAM, 0);
  playAnimation(GROUP_SELECT, 1);
  if (isTeamMode(getRaceConfig())) {
    playAnimation(
        GROUP_PLAYER,
        getRaceConfig()->mRaceScenario.mPlayers[(u8)playerId].mTeam == 1 ? 5 : 6);
  } else {
    s32 localPlayerNumber = getRaceConfig()->getLocalPlayerCount(playerId);
    mAnimator.getAnimationGroupById(GROUP_PLAYER)
        .playAnimationAtFrame((s8)localPlayerNumber, 0.0f);
  }
  playAnimation(GROUP_TEAM, 0);
}

void CtrlRaceResult::showOtherPlayer(u32 playerId) {
  playAnimation(GROUP_SELECT, 0);
  playAnimation(GROUP_PLAYER, 4);
  playAnimation(GROUP_TEAM, 0);
  if (isTeamMode(getRaceConfig())) {
    switch (getRaceConfig()->mRaceScenario.mPlayers[(u8)playerId].mTeam) {
    case 1:
      playAnimation(GROUP_TEAM, 4);
      break;
    case 0:
      playAnimation(GROUP_TEAM, 3);
      break;
    }
  }
}

const char* CtrlRaceResult::getControlName() const {
  switch (getSectionId()) {
  case SECTION_P1_WIFI_FRIEND_VS ... SECTION_P1_WIFI_FRIEND_TEAMVS:
  case SECTION_GP:
    return "ResultGP";
  case SECTION_GHOST_RACE_1 ... SECTION_GHOST_RACE_2:
  case SECTION_TT:
  case SECTION_TOURNAMENT:
    return "ResultTA";
  default:
    return "ResultVS";
  }
}

bool CtrlRaceResult::isCounting() {
  if (getSectionId() == SECTION_TT) {
    return false;
  }
  return mRemaining < -0.05f || 0.05f < mRemaining;
}

void CtrlRaceResult::fill(u8 position, u8 playerId) {
  setTextBoxMessage("position", GetPositionBMGId(position));
  fillCharacter(playerId);
  fillController(playerId);
  if (getRaceConfig()->mRaceScenario.mPlayers[playerId].mPlayerType ==
      System::RaceConfig::Player::TYPE_REAL_LOCAL) {
    highlightLocalPlayer(playerId);
  } else {
    showOtherPlayer(playerId);
  }
}

} // namespace UI
