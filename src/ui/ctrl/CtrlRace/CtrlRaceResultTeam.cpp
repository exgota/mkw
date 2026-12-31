#include <ui/ctrl/CtrlRace/CtrlRaceResultTeam.hpp>

#include <ui/ctrl/CtrlRace/CtrlRaceBattleSetPoint.hpp>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>

extern "C" void qsort(void* base, size_t count, size_t size,
                      int (*compare)(const void*, const void*));
extern "C" int snprintf(char* str, size_t n, const char* format, ...);
extern "C" u32 fn_1_3233C0(s32 characterId, BOOL isShort);
extern "C" s32 TeamVSLeaderboardBasePage_calcTeamScoreDiff();
extern "C" const char* getCharacterPane(s32 characterId);

namespace UI {

NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceResultTeam, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(CtrlResultAddPoint, CtrlRaceBase);

enum {
  MESSAGE_PLAYER_NAME = 0x251d,
  MESSAGE_POINTS_UNIT = 0x521,
  MESSAGE_POINTS = 0x522,
  MESSAGE_TOTAL_RED = 0x76c,
  MESSAGE_TOTAL_BLUE = 0x76d
};

enum { FIRST_MII_CHARACTER = 24 };

static inline void playAnimation(LayoutUIControl* control, u32 groupId,
                                 u32 animation) {
  control->mAnimator.getAnimationGroupById(groupId).playAnimationAtFrame(
      animation, 0.0f);
}

static inline const System::RaceConfig::Player* getPlayer(u8 playerId) {
  const System::RaceConfig::Player* player =
      getRaceConfig()->mRaceScenario.mPlayers;
  player += playerId;
  return player;
}

static inline s32 getCharacterId(u8 playerId) {
  return getPlayer(playerId)->mCharacterId;
}

static inline System::BattleTeam getPlayerTeam(u8 playerId) {
  return getRaceConfig()->mRaceScenario.mPlayers[playerId].mTeam;
}

static inline bool isSameTeam(s32 team, System::BattleTeam playerTeam) {
  return team == playerTeam;
}

const char* CtrlRaceResultTeam::getTypeName() const {
  return "CtrlRaceResultTeam";
}

void CtrlRaceResultTeam::load(s32 team) {
  mTeam = team;
  char variant[20];
  snprintf(variant, sizeof(variant), "ResultVSTeamNULL%d", team);
  s32 controlCount;
  if (getPage()->getId() == PAGE_BATTLE_TOTAL_LEADERBOARDS) {
    controlCount = getSectionParams()->mVsRaceCount + ROW_COUNT;
  } else {
    controlCount = ROW_COUNT + 1;
  }
  if (getPage()->getNextPage() == PAGE_WW_LEADERBOARDS_UPDATE) {
    controlCount += ROW_COUNT;
  }

  ControlLoader loader(this);
  if (getPage()->getId() == PAGE_BATTLE_LEADERBOARDS_UPDATE) {
    loader.load("result", "ResultBTTeamNULL", variant, nullptr);
  } else {
    loader.load("result", "ResultVSTeamNULL", variant, nullptr);
  }
  initControlGroup(controlCount);

  s32 controlId = 0;
  const char* rowGroups[] = {
      "Loop",    "Loop",      nullptr,      "Select", "SelectOn", "SelectOff",
      nullptr,   "Select2",   "Select2On",  "Select2Off", nullptr, nullptr};
  for (s32 i = 0; i < ROW_COUNT; i++) {
    snprintf(variant, sizeof(variant), "BlueRed%d", i);
    addControl(controlId++, &mRows[i]);
    ControlLoader rowLoader(&mRows[i]);
    rowLoader.load("result", "ResultVSTeam", variant, rowGroups);
    switch (mTeam) {
    case TEAM_RED:
      mRows[i].setPaneVisibility("blue_null", false);
      break;
    case TEAM_BLUE:
      mRows[i].setPaneVisibility("red_null", false);
      break;
    }
    playAnimation(&mRows[i], 0, 0);
    playAnimation(&mRows[i], 1, 1);
    playAnimation(&mRows[i], 2, 1);
    mRows[i].setSoundIds(0xe1, 0xe0);
    mTextInfo.mIntToPass[0] = 0;
    mRows[i].setTextBoxMessage("pts", MESSAGE_POINTS_UNIT, &mTextInfo);
  }

  if (getPage()->getId() == PAGE_BATTLE_TOTAL_LEADERBOARDS) {
    for (s32 i = 0; i < (s32)getSectionParams()->mVsRaceCount; i++) {
      CtrlRaceBattleSetPoint* setPoint = new CtrlRaceBattleSetPoint;
      addControl(controlId++, setPoint);
      setPoint->load(mTeam, i);
    }
  } else {
    mTotal = new LayoutUIControl;
    addControl(controlId++, mTotal);
    ControlLoader totalLoader(mTotal);
    const char* totalGroups[] = {"team", "blue", "red", nullptr, nullptr};
    switch (mTeam) {
    case TEAM_RED:
      totalLoader.load("result", "ResultTeamPoint", "red", totalGroups);
      mTotal->mAnimator.getAnimationGroupById(0)
          .playAnimationAtFrameAndDisable(1, 0.0f);
      break;
    case TEAM_BLUE:
      totalLoader.load("result", "ResultTeamPoint", "blue", totalGroups);
      mTotal->mAnimator.getAnimationGroupById(0)
          .playAnimationAtFrameAndDisable(0, 0.0f);
      break;
    }
  }

  if (getPage()->getNextPage() == PAGE_WW_LEADERBOARDS_UPDATE) {
    for (u8 i = 0; i < ROW_COUNT; i++) {
      mAddPoints[i] = new CtrlResultAddPoint;
      addControl(controlId++, mAddPoints[i]);
      mAddPoints[i]->load(mTeam, i);
    }
  }
}

void CtrlRaceResultTeam::initSelf() {
  mTeamScore = 0;
  mDisplayedTeamScore = 0.0f;
  s32 playerCount = 0;
  if (!System::RaceManager::spInstance->isAtLeastStage(
          (System::RaceStage)4)) {
    return;
  }

  for (u8 i = 0; i < getRaceConfig()->mRaceScenario.mPlayerCount; i++) {
    mTextInfo.reset();
    if (!isSameTeam(mTeam, getPlayerTeam(i))) {
      continue;
    }
    mPlayers[playerCount].mPlayerId = i;
    switch (getPage()->getId()) {
    case PAGE_TEAMVS_TOTAL_LEADERBOARDS:
      mPlayers[playerCount].mDisplayedScore =
          getRaceConfig()->mRaceScenario.mPlayers[i].mPreviousScore;
      mPlayers[playerCount].mScore =
          getRaceConfig()->mMenuScenario.mPlayers[i].mGpScore;
      mPlayers[playerCount].mPreviousScore =
          getRaceConfig()->mRaceScenario.mPlayers[i].mPreviousScore;
      mDisplayedTeamScore +=
          getRaceConfig()->mRaceScenario.mPlayers[i].mPreviousScore;
      mTeamScore += getRaceConfig()->mMenuScenario.mPlayers[i].mGpScore;
      break;
    case PAGE_BATTLE_LEADERBOARDS_UPDATE:
      mPlayers[playerCount].mDisplayedScore = 0.0f;
      mPlayers[playerCount].mScore =
          System::RaceManager::spInstance->players[i]->battleScore;
      mPlayers[playerCount].mPreviousScore =
          getRaceConfig()->mRaceScenario.mPlayers[i].mPreviousScore;
      mTeamScore += System::RaceManager::spInstance->players[i]->battleScore;
      break;
    case PAGE_BATTLE_TOTAL_LEADERBOARDS:
      mPlayers[playerCount].mDisplayedScore =
          getRaceConfig()->mRaceScenario.mPlayers[i].mPreviousScore;
      mPlayers[playerCount].mScore =
          getRaceConfig()->mMenuScenario.mPlayers[i].mGpScore;
      mPlayers[playerCount].mPreviousScore =
          getRaceConfig()->mRaceScenario.mPlayers[i].mPreviousScore;
      break;
    }
    playerCount++;
  }
  qsort(mPlayers, playerCount, sizeof(Player), comparePlayers);
  for (; playerCount < ROW_COUNT; playerCount++) {
    mPlayers[playerCount].mPlayerId = -1;
    mPlayers[playerCount].mScore = 0;
  }

  for (s32 i = 0; i < ROW_COUNT; i++) {
    Text::Info info;
    if (mPlayers[i].mPlayerId == -1) {
      mRows[i].mIsHidden = true;
      if (mAddPoints[i]) {
        mAddPoints[i]->mIsHidden = true;
      }
      continue;
    }

    mRows[i].mIsHidden = false;
    u8 playerId = mPlayers[i].mPlayerId;
    getRaceConfig()->mMenuScenario.mPlayers[playerId]._e0 = i + 1;
    const System::RaceConfig::Player* player = getPlayer(playerId);
    s32 characterId = getCharacterId(playerId);
    MiiGroup& miis = getSectionParams()->mPlayerMiis;
    s32 playerType = player->mPlayerType;
    bool isMultiplayer =
        (u32)getRaceConfig()->mRaceScenario.mLocalPlayerCount >= 2;
    if (playerType == System::RaceConfig::Player::TYPE_REAL_LOCAL) {
      playAnimation(&mRows[i], 0, 0);
      playAnimation(&mRows[i], 1, 0);
      playAnimation(&mRows[i], 2, 0);
    }
    if (characterId >= FIRST_MII_CHARACTER) {
      info.mMiis[0] = miis.getMii(playerId);
      mRows[i].setTextBoxMessage("mii_name", MESSAGE_PLAYER_NAME, &info);
    } else if (!isOnline(getRaceConfig()) && isMultiplayer ||
               playerType == System::RaceConfig::Player::TYPE_CPU) {
      mRows[i].setTextBoxMessage("mii_name", fn_1_3233C0(characterId, true));
    } else {
      info.mMiis[0] = miis.getMii(playerId);
      mRows[i].setTextBoxMessage("mii_name", MESSAGE_PLAYER_NAME, &info);
    }
    if (isOnline(getRaceConfig()) || characterId >= FIRST_MII_CHARACTER) {
      mRows[i].setMiiPane("chara_icon", miis, playerId, 2);
      mRows[i].setMiiPane("chara_icon_sha", miis, playerId, 2);
    } else {
      const char* picture = getCharacterPane(characterId);
      mRows[i].setPicturePane("chara_icon", picture);
      mRows[i].setPicturePane("chara_icon_sha", picture);
    }
    mTextInfo.mIntToPass[0] = (s32)mPlayers[i].mDisplayedScore;
    mRows[i].setTextBoxMessage("point", MESSAGE_POINTS, &mTextInfo);
    mRows[i].setTextBoxMessage("pts", MESSAGE_POINTS_UNIT, &mTextInfo);
  }

  if (mTotal) {
    mTextInfo.reset();
    mTotal->resetMsg();
    mTextInfo.mIntToPass[0] = (s32)mDisplayedTeamScore;
    mTextInfo.reset();
    mTextInfo.mIntToPass[0] = 0;
    mTotal->setTextBoxMessage(
        "point", mTeam == TEAM_RED ? MESSAGE_TOTAL_RED : MESSAGE_TOTAL_BLUE,
        &mTextInfo);
  }
}

void CtrlRaceResultTeam::onUpdate() {
  if (getPage()->mCurrentState != 4) {
    return;
  }

  for (s32 i = 0; i < ROW_COUNT; i++) {
    if (mPlayers[i].mPlayerId == -1) {
      continue;
    }
    if (mPlayers[i].mScore - mPlayers[i].mDisplayedScore > 0.0f) {
      mPlayers[i].mDisplayedScore += 0.5f;
      mTextInfo.mIntToPass[0] = (s32)mPlayers[i].mDisplayedScore;
      mRows[i].setTextBoxMessage("point", MESSAGE_POINTS, &mTextInfo);
      mRows[i].setTextBoxMessage("pts", MESSAGE_POINTS_UNIT, &mTextInfo);
      break;
    }
    mTextInfo.mIntToPass[0] = mPlayers[i].mScore;
    mRows[i].setTextBoxMessage("pts", MESSAGE_POINTS_UNIT, &mTextInfo);
  }

  if (mTotal) {
    mTextInfo.reset();
    if (mTeamScore - mDisplayedTeamScore > 0.0f) {
      mDisplayedTeamScore += 1.0f;
      mTextInfo.mIntToPass[0] = (s32)mDisplayedTeamScore;
      playSound(0xde, -1);
      mTotal->setTextBoxMessage(
          "point", mTeam == TEAM_RED ? MESSAGE_TOTAL_RED : MESSAGE_TOTAL_BLUE,
          &mTextInfo);
    }
  }

  for (s32 i = 0; i < ROW_COUNT; i++) {
    if (mPlayers[i].mScore - mPlayers[i].mDisplayedScore > 0.0f) {
      return;
    }
    if (mAddPoints[i] && !mAddPoints[i]->mHasStarted) {
      mAddPoints[i]->start(TeamVSLeaderboardBasePage_calcTeamScoreDiff());
    }
  }
}

bool CtrlRaceResultTeam::isAnimating() {
  for (s32 i = 0; i < ROW_COUNT; i++) {
    if (mPlayers[i].mScore - mPlayers[i].mDisplayedScore > 0.0f) {
      return true;
    }
  }
  if (mTeamScore - mDisplayedTeamScore > 0.0f) {
    return true;
  }
  for (s32 i = 0; i < ROW_COUNT; i++) {
    if (mAddPoints[i] && mAddPoints[i]->isAnimating()) {
      return true;
    }
  }
  return false;
}

int CtrlRaceResultTeam::comparePlayers(const void* first, const void* second) {
  const Player* firstPlayer = (const Player*)first;
  const Player* secondPlayer = (const Player*)second;
  s32 firstScore = firstPlayer->mScore;
  s32 secondScore = secondPlayer->mScore;
  if (secondScore != firstScore) {
    return secondScore - firstScore;
  }
  if (getPlayer(firstPlayer->mPlayerId)->mPlayerType == System::RaceConfig::Player::TYPE_REAL_LOCAL) {
    firstScore++;
  }
  if (getPlayer(secondPlayer->mPlayerId)->mPlayerType == System::RaceConfig::Player::TYPE_REAL_LOCAL) {
    secondScore++;
  }
  if (secondScore != firstScore) {
    return secondScore - firstScore;
  }
  firstScore += firstPlayer->mPreviousScore;
  secondScore += secondPlayer->mPreviousScore;
  if (secondScore != firstScore) {
    return secondScore - firstScore;
  }
  return firstPlayer->mPlayerId - secondPlayer->mPlayerId;
}

const char* CtrlResultAddPoint::getTypeName() const {
  return "CtrlResultAddPoint";
}

void CtrlResultAddPoint::load(s32 team, u32 row) {
  mHasStarted = false;
  mHudSlotId = 0;
  ControlLoader loader(this);
  const char* groups[] = {"OnOff", "Off", "On", "Stop", nullptr, nullptr};
  char variant[40];
  snprintf(variant, sizeof(variant), "BattleResultAddPoint%d", row);
  loader.load("game_image", "BattleResultAddPoint", variant, groups);
  mPoints = 5;
  if (getRaceConfig()->mRaceScenario.mSettings.mBattleType == 0) {
    mPoints = 3;
  }
  Text::Info info;
  info.mIntToPass[0] = mPoints;
  u32 messageId = team == TEAM_RED ? 0x76e : 0x76f;
  setMessage(messageId, &info);
}

void CtrlResultAddPoint::initSelf() {
  mHasStarted = false;
  mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
  CtrlRaceBase::initSelf();
}

void CtrlResultAddPoint::onUpdate() { updatePausePosition(); }

void CtrlResultAddPoint::start(s32 scoreDifference) { mHasStarted = true; }

bool CtrlResultAddPoint::isAnimating() {
  bool isAnimating = true;
  if (mHasStarted &&
      (s32)mAnimator.getAnimationGroupById(0).mCurAnimation != 1) {
    isAnimating = false;
  }
  return isAnimating;
}

} // namespace UI
