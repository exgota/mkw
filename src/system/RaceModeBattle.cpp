// The members and most virtual functions were first described by Pulsar (MIT license,
// Copyright (c) 2023 MelgMKW, GameModeData.hpp).

#define VEC3_DTOR_INLINE

#include <rk_types.h>
#include <egg/math/eggVector.hpp>

extern "C" {
inline EGG::Vector3f VEC3_fromCross(const EGG::Vector3f& a, const EGG::Vector3f& b) NEVER_INLINE;
inline EGG::Vector3f VEC3_fromCross(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 x = a.y * b.z - a.z * b.y;
  f32 y = a.z * b.x - a.x * b.z;
  f32 z = a.x * b.y - a.y * b.x;
  return EGG::Vector3f(x, y, z);
}
}

#include "field/VectorUtil.hpp"
#include "RaceModeBattle.hpp"

#include "CourseMap.hpp"
#include "GameScene.hpp"
#include "KPadDirector.hpp"
#include "RaceConfig.hpp"
#include "RaceManager.hpp"
#include "battle/BalloonManager.hpp"
#include "battle/CoinManager.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartState.hpp"
#include "net/MiscPacketHandler.hpp"
#include "net/NetManager.hpp"

extern "C" {
//! Gets where a player is put down by Lakitu.
void Holder_JGPT_getPosition(System::MapdataJugemPoint* self, EGG::Vector3f* position, u8 playerId);
//! Called when a player has lost the last balloon.
void fn_1_713C4(Kart::KartMove* self);

void MiscPacketHandler_exportRH2(Net::MiscPacketHandler* self, const void* packet, u32 size);
const void* MiscPacketHandler_getRH2(Net::MiscPacketHandler* self, u32 playerId);
u32 MiscPacketHandler_getPlayerRH1Timer(Net::MiscPacketHandler* self, u32 playerId);
}

namespace System {

void KmgFile::fromRaw(void* file) {
  data = static_cast<KmgFileRaw*>(file);
  if (file == nullptr || *static_cast<u32*>(file) != 'RKMG') {
    data = nullptr;
  }
}

extern const s32 BATTLE_COURSE_IDS[10];
const s32 BATTLE_COURSE_IDS[10] = {
    0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29,
};

//! @return Which battle course this is, or -1 for a race course
s16 KmgFile::getBattleCourseId(CourseId courseId) {
  for (s32 i = 0; i < 10; i++) {
    if (courseId == BATTLE_COURSE_IDS[i]) {
      return i;
    }
  }
  return -1;
}

extern const u8 NO_PLAYER;
const u8 NO_PLAYER = 12;

// What the fields of the packet hold before they are used.
extern u8 INITIAL_COUNT;
extern u8 INITIAL_PLAYER_ID;
extern u8 INITIAL_SCORE;
extern u16 INITIAL_EVENT_MASK;
extern u32 INITIAL_EVENT_TYPE;
extern u16 INITIAL_EVENT_FRAME;
extern u8 INITIAL_PLAYER;
extern s8 INITIAL_CLOCK_STEP;

// The stage after the end of the race
static const RaceStage RACE_OVER = (RaceStage)4;

static inline u8 getPlayerCount() { return RaceConfig::spInstance->mRaceScenario.mPlayerCount; }

static inline bool isLocal(u8 playerId) {
  return RaceConfig::spInstance->mRaceScenario.mPlayers[playerId].mPlayerType ==
         RaceConfig::Player::TYPE_REAL_LOCAL;
}

static inline bool isOnline() { return RaceConfig::spInstance->mRaceScenario.mSettings.isOnline(); }

//! @return Whether a player is in the given team. False if one of them has no team.
static inline bool isInTeam(BattleTeam team, const RaceConfig::Player* players, u8 playerId) {
  if (team == BATTLE_TEAM_NONE) {
    return false;
  }
  BattleTeam otherTeam = players[playerId].mTeam;
  if (otherTeam == BATTLE_TEAM_NONE) {
    return false;
  }
  return team == otherTeam;
}

//! @return Whether both players are in the same team. False for players without a team.
static inline bool isSameTeam(const RaceConfig* raceConfig, u8 playerId, u8 otherPlayerId) {
  BattleTeam team = raceConfig->mRaceScenario.mPlayers[playerId].mTeam;
  if (team == BATTLE_TEAM_NONE) {
    return false;
  }
  BattleTeam otherTeam = raceConfig->mRaceScenario.mPlayers[otherPlayerId].mTeam;
  if (otherTeam == BATTLE_TEAM_NONE) {
    return false;
  }
  return team == otherTeam;
}

static inline void addScore(RaceManagerPlayer* player, s16 difference) {
  s32 score = difference + player->battleScore;
  if (score < 0) {
    score = 0;
  }
  player->battleScore = score;
}

static inline void onLastBalloonLost(u8 playerId) {
  fn_1_713C4(Kart::KartObjectManager::spInstance->getObject(playerId)->kartMove());
}

//! Takes a balloon away because of a hit by another player.
inline void RaceModeBattle::popBalloon(const RaceConfig* config, u8 attackerId, u8 victimId) {
  // The order and the form of these variables decide the registers.
  u32 raceConfig;
  RaceManagerPlayer* victim;
  RaceManagerPlayer* attacker;
  RaceManagerPlayer** players;
  BattleTeam team;
  u32 offset;
  offset = 0;
  offset += attackerId * sizeof(RaceConfig::Player);
  players = raceManager->players;
  raceConfig = 0;
  raceConfig += (u32)config;
  attacker = players[attackerId];
  victim = players[victimId];
  team = ((const RaceConfig::Player*)((u8*)((const RaceConfig*)raceConfig)->mRaceScenario.mPlayers + offset))->mTeam;
  bool isTeammate = isInTeam(team, ((const RaceConfig*)raceConfig)->mRaceScenario.mPlayers, victimId);
  fn_1_359C1C(lbl_1_bss_7068, victimId, TRUE, TRUE, lbl_1_rodata_228F0, 1, lbl_1_rodata_228F4);
  if (lbl_1_bss_7068->getBalloonCount(victimId) == 0) {
    onLastBalloonLost(victimId);
  }

  if (isTeammate) {
    addScore(attacker, raceManager->kmgFile->data->teammateHitScore);
    addScore(victim, raceManager->kmgFile->data->hitByTeammateScore);
  } else {
    addScore(attacker, raceManager->kmgFile->data->enemyHitScore);
    addScore(victim, raceManager->kmgFile->data->hitByEnemyScore);
  }
  if (lbl_1_bss_7068->getBalloonCount(victimId) == 0 && !isTeammate) {
    addScore(attacker, raceManager->kmgFile->data->enemyDefeatScore);
    addScore(victim, raceManager->kmgFile->data->allBalloonLossScore);
  }
}

//! Moves a balloon from one player to another one.
inline void RaceModeBattle::stealBalloon(const RaceConfig* config, u8 thiefId, u8 victimId) {
  // The order and the form of these variables decide the registers.
  u32 raceConfig;
  RaceManagerPlayer* victim;
  RaceManagerPlayer* thief;
  RaceManagerPlayer** players;
  BattleTeam team;
  u32 offset;
  offset = 0;
  offset += thiefId * sizeof(RaceConfig::Player);
  players = raceManager->players;
  raceConfig = 0;
  raceConfig += (u32)config;
  thief = players[thiefId];
  victim = players[victimId];
  team = ((const RaceConfig::Player*)((u8*)((const RaceConfig*)raceConfig)->mRaceScenario.mPlayers + offset))->mTeam;
  bool isTeammate = isInTeam(team, ((const RaceConfig*)raceConfig)->mRaceScenario.mPlayers, victimId);
  if (isTeammate) {
    return;
  }
  fn_1_359D28(lbl_1_bss_7068, victimId, thiefId, lbl_1_rodata_22900, 1, lbl_1_rodata_22904);
  if (lbl_1_bss_7068->getBalloonCount(thiefId) == 0) {
    onLastBalloonLost(thiefId);
  }

  if (isTeammate) {
    addScore(thief, raceManager->kmgFile->data->hitByTeammateScore);
    addScore(victim, raceManager->kmgFile->data->teammateHitScore);
  } else {
    addScore(thief, raceManager->kmgFile->data->hitByEnemyScore);
    addScore(victim, raceManager->kmgFile->data->enemyHitScore);
  }
  if (lbl_1_bss_7068->getBalloonCount(thiefId) == 0 && !isTeammate) {
    addScore(thief, raceManager->kmgFile->data->allBalloonLossScore);
    addScore(victim, raceManager->kmgFile->data->enemyDefeatScore);
  }
}

//! Takes a balloon away, but not because of another player.
inline void RaceModeBattle::popBalloon(u8 playerId) {
  RaceManagerPlayer* player = raceManager->players[playerId];
  fn_1_359C1C(lbl_1_bss_7068, playerId, TRUE, TRUE, lbl_1_rodata_228F0, 1, lbl_1_rodata_228F4);
  if (lbl_1_bss_7068->getBalloonCount(playerId) == 0) {
    onLastBalloonLost(playerId);
  }

  addScore(player, raceManager->kmgFile->data->hitByEnemyScore);
  if (lbl_1_bss_7068->getBalloonCount(playerId) == 0) {
    addScore(player, raceManager->kmgFile->data->allBalloonLossScore);
  }
}

//! Takes a balloon away because of a fall.
inline void RaceModeBattle::dropBalloon(u8 playerId) {
  RaceManagerPlayer* player = raceManager->players[playerId];
  fn_1_359C1C(lbl_1_bss_7068, playerId, FALSE, TRUE, lbl_1_rodata_228F8, 1, lbl_1_rodata_228FC);
  if (lbl_1_bss_7068->getBalloonCount(playerId) == 0) {
    onLastBalloonLost(playerId);
  }

  addScore(player, raceManager->kmgFile->data->hitByEnemyScore);
  if (lbl_1_bss_7068->getBalloonCount(playerId) == 0) {
    addScore(player, raceManager->kmgFile->data->allBalloonLossScore);
  }
}

//! Gives a player three new balloons.
inline void RaceModeBattle::replaceBalloons(u8 playerId) {
  Battle::BalloonManager* balloonManager = lbl_1_bss_7068;
  fn_1_359C1C(balloonManager, playerId, FALSE, TRUE, 0, balloonManager->getBalloonCount(playerId),
              0);
  BattleTeam team = RaceConfig::spInstance->mRaceScenario.mPlayers[playerId].mTeam;
  fn_1_359A40(balloonManager, playerId, team, TRUE, lbl_1_rodata_228E8, 3, lbl_1_rodata_228EC);
}

void RaceModeBattle::calcPosition() {
  s32 playerCount = getPlayerCount();
  u8 playerIds[12];
  f32 scores[12];

  for (u8 i = 0; i < playerCount; i++) {
    RaceManagerPlayer** players = raceManager->players;
    s32 rank = players[i]->getPosition() - 1;
    scores[rank] = players[i]->getBattleScore();
    playerIds[rank] = i;
  }

  // The highest score comes first.
  for (s32 i = 1; i < playerCount; i++) {
    s32 j = i;
    f32 score = scores[i];
    u8 playerId = playerIds[i];
    while (j > 0 && scores[j - 1] < score) {
      scores[j] = scores[j - 1];
      playerIds[j] = playerIds[j - 1];
      j--;
    }
    scores[j] = score;
    playerIds[j] = playerId;
  }

  const u8* order = playerIds;
  for (u8 i = 0; i < playerCount; i++) {
    u8 playerId = order[i];
    if (playerId < playerCount) {
      u8 position = i + 1;
      raceManager->players[playerId]->position = position;
      raceManager->player_id_in_each_position[(u8)(i + 1) - 1] = playerId;
    }
  }
}

void RaceModeBalloonBattle::onHit(u8 attackerId, u8 victimId) {
  if (RaceManager::spInstance->isAtLeastStage(RACE_OVER)) {
    return;
  }
  if (lbl_1_bss_7068->getBalloonCount(victimId) == 0) {
    return;
  }

  popBalloon(RaceConfig::spInstance, attackerId, victimId);
}

void RaceModeBalloonBattle::onSteal(u8 thiefId, u8 victimId) {
  if (RaceManager::spInstance->isAtLeastStage(RACE_OVER)) {
    return;
  }
  if (lbl_1_bss_7068->getBalloonCount(victimId) == 0) {
    return;
  }

  stealBalloon(RaceConfig::spInstance, thiefId, victimId);
}

void RaceModeBalloonBattle::onAccident(u8 playerId) {
  if (RaceManager::spInstance->isAtLeastStage(RACE_OVER)) {
    return;
  }
  if (lbl_1_bss_7068->getBalloonCount(playerId) == 0) {
    return;
  }

  popBalloon(playerId);
}

void RaceModeBalloonBattle::onFall(u8 playerId) {
  if (RaceManager::spInstance->isAtLeastStage(RACE_OVER)) {
    return;
  }
  if (lbl_1_bss_7068->getBalloonCount(playerId) == 0) {
    return;
  }

  dropBalloon(playerId);
}

void RaceModeBalloonBattle::refillBalloons(u8 playerId) {
  if (RaceManager::spInstance->isAtLeastStage(RACE_OVER)) {
    return;
  }

  replaceBalloons(playerId);
}

s16 RaceModeBattle::increaseWaitFrames(u8 playerId) {
  s16 frames = mWaitFrames[playerId] + getExtraWaitFrames();
  if (frames > getMaxWaitFrames()) {
    frames = getMaxWaitFrames();
  }
  mWaitFrames[playerId] = frames;
  return mWaitFrames[playerId];
}

bool RaceModeBattle::isOneTeamLeft() {
  u8 playerCount = RaceConfig::spInstance->mRaceScenario.getPlayerCount();
  const RaceConfig::Player* players = RaceConfig::spInstance->mRaceScenario.mPlayers;
  BattleTeam team = BATTLE_TEAM_NONE;
  for (u8 i = 0; i < playerCount; i++) {
    if (raceManager->players[i]->isDisconnected()) {
      continue;
    }
    if (team == BATTLE_TEAM_NONE) {
      team = players[i].mTeam;
    } else if (team != players[i].mTeam) {
      return false;
    }
  }
  return true;
}

void RaceModeBattle::init() {
  mJugemPointId = 0;
  mRespawnGroups.mBits = 0;
  mRespawnGroups.set(0);
  mIsPlayerIdle = false;

  mLastRespawnGroup = 0;
  for (u16 i = 0; i < CourseMap::instance()->countJugemPoints(); i++) {
    if (mLastRespawnGroup < CourseMap::instance()->getJugemPoint(i)->getRespawnGroup()) {
      mLastRespawnGroup = CourseMap::instance()->getJugemPoint(i)->getRespawnGroup();
    }
  }

  for (u8 i = 0; i < 12; i++) {
    mWaitFrames[i] = getFirstWaitFrames();
  }

  if (mLastRespawnGroup != 0) {
    mMaxHeights = new f32[mLastRespawnGroup + 1];
    mMinHeights = new f32[mLastRespawnGroup + 1];
    mCheckedGroup = 0;
    for (u16 group = 0; group <= mLastRespawnGroup; group++) {
      f32 minHeight = 1e8f;
      f32 maxHeight = -9999999.0f;
      for (u16 i = 0; i < CourseMap::instance()->countJugemPoints(); i++) {
        MapdataJugemPoint* point = CourseMap::instance()->getJugemPoint(i);
        if (group == point->getRespawnGroup()) {
          EGG::Vector3f position;
          Holder_JGPT_getPosition(point, &position, 0xff);
          if (position.y < minHeight) {
            minHeight = position.y;
          }
          if (maxHeight < position.y) {
            maxHeight = position.y;
          }
        }
      }
      mMinHeights[group] = minHeight;
      mMaxHeights[group] = maxHeight;
    }
  }
}

MapdataJugemPoint* RaceModeBattle::getJugemPoint(u8 playerId) {
  MapdataJugemPoint* result = nullptr;
  u16 pointCount = CourseMap::instance()->countJugemPoints();
  for (u16 i = 1; i <= pointCount; i++) {
    u16 pointId = i + mJugemPointId;
    if (pointId >= pointCount) {
      pointId -= pointCount;
    }
    MapdataJugemPoint* point = CourseMap::instance()->getJugemPoint(pointId);
    if (point->getRespawnGroup() == -1 || mRespawnGroups.isSet(point->getRespawnGroup())) {
      mJugemPointId = pointId;
      result = point;
      break;
    }
  }
  if (result == nullptr) {
    result = CourseMap::instance()->getJugemPoint(0);
  }
  return result;
}

void RaceModeBattle::calcRespawnGroups() {
  f32 height = raceManager->dpWaterHeightCheck;
  if (height >= 0.0f) {
    if (mCheckedGroup <= mLastRespawnGroup) {
      if (height < mMinHeights[mCheckedGroup]) {
        if (!mRespawnGroups.isSet(mCheckedGroup)) {
          mRespawnGroups.set(mCheckedGroup);
        }
      } else if (height > mMaxHeights[mCheckedGroup]) {
        if (mRespawnGroups.isSet(mCheckedGroup)) {
          mRespawnGroups.clear(mCheckedGroup);
        }
      }
    }
    mCheckedGroup++;
    if (mCheckedGroup > mLastRespawnGroup + 15) {
      mCheckedGroup = 0;
    }
  }
}

bool RaceModeBattle::checkInactivePads() {
  if (!isOnline()) {
    return false;
  }
  if (RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
      RaceConfig::Settings::CAMERA_MODE_LIVE_VIEW) {
    return false;
  }
  if (!raceManager->isAtLeastStage(RACE)) {
    return false;
  }
  if (raceManager->isAtLeastStage(RACE_OVER)) {
    return false;
  }
  if (mIsPlayerIdle) {
    return false;
  }

  u8 rawPadIdx;
  s8 padIdx;
  u8 i;
  for (i = 0; i < getPlayerCount(); i++) {
    const RaceConfig::Player& player = RaceConfig::spInstance->mRaceScenario.mPlayers[i];
    if (player.mPlayerType != RaceConfig::Player::TYPE_REAL_LOCAL) {
      continue;
    }
    rawPadIdx = player.mPlayerInputIdx;
    padIdx = rawPadIdx;
    if (rawPadIdx > 3) {
      continue;
    }
    if (KPadDirector::spInstance->checkPlayerActivityStatus(padIdx, 7200, 3600) &&
        !raceManager->players[i]->hasFinished()) {
      mIsPlayerIdle = true;
      return true;
    }
  }
  return false;
}

void RaceModeBattle::calc() {
  calcPosition();
  if (!checkInactivePads() && RaceManager::spInstance->timer > 14405) {
    mIsPlayerIdle = true;
  }
  if (raceManager->timerManager->isTimeUp() ||
      getPlayerCount() - (u8)raceManager->disconnectedPlayerCount <= 1 ||
      (isOnline() && !Net::NetManager::getInstance()->hasFoundMatch())) {
    endRace();
  }
  calcRespawnGroups();
}

bool RaceModeBattle::canEndRace() {
  if (isOnline() && !Net::NetManager::getInstance()->hasFoundMatch()) {
    return true;
  }
  u8 playerCount = getPlayerCount();
  for (u8 i = 0; i < playerCount; i++) {
    if (!RaceManager::spInstance->players[i]->hasFinished()) {
      return false;
    }
  }
  return true;
}

void RaceModeCoinBattle::calc() {
  for (u8 i = 0; i < getPlayerCount(); i++) {
    raceManager->players[i]->battleScore = Battle::CoinManager::spInstance->mCoinCounts[i];
  }
  calcPosition();
  if (raceManager->timerManager->isTimeUp()) {
    for (u8 i = 0; i < getPlayerCount(); i++) {
      if (!RaceManager::spInstance->players[i]->hasFinished()) {
        raceManager->players[i]->endRaceEarly(1, true);
      }
    }
  }
  if (Battle::CoinManager::spInstance->isSettled()) {
    endRace();
    raceManager->stage = RACE_OVER;
  }
  calcRespawnGroups();
}

bool RaceModeCoinBattle::canEndRace() { return Battle::CoinManager::spInstance->isSettled(); }

static inline u8 max(u8 a, u8 b) { return a < b ? b : a; }

void RaceModeCoinBattle::onHit(u8 attackerId, u8 victimId) {
  if (RaceManager::spInstance->isAtLeastStage(RACE_OVER)) {
    return;
  }
  Battle::CoinManager* coinManager = Battle::CoinManager::spInstance;
  // Always round up.
  u32 hundredths = coinManager->mHitLossPercent * coinManager->mCoinCounts[victimId];
  u8 count = hundredths / 100 + (hundredths % 100 != 0);
  coinManager->dropCoins(victimId, max(count, coinManager->mMinHitLoss));
}

void RaceModeCoinBattle::onSteal(u8 thiefId, u8 victimId) {
  if (RaceManager::spInstance->isAtLeastStage(RACE_OVER)) {
    return;
  }
  if (!isSameTeam(RaceConfig::spInstance, thiefId, victimId)) {
    Battle::CoinManager* coinManager = Battle::CoinManager::spInstance;
    coinManager->stealCoins(victimId, thiefId, coinManager->mStealCount);
  }
}

void RaceModeCoinBattle::onAccident(u8 playerId) {
  if (RaceManager::spInstance->isAtLeastStage(RACE_OVER)) {
    return;
  }
  Battle::CoinManager* coinManager = Battle::CoinManager::spInstance;
  coinManager->dropCoins(playerId, coinManager->mAccidentLoss);
}

// The original copies structs with 1-byte members byte by byte here, and only here and in
// readPacket().
#pragma push
#pragma legacy_struct_alignment on
void RaceModeOnlineBalloonBattle::init() {
  RaceModeBattle::init();

  mPacket->playerIds[0] = NO_PLAYER;
  mPacket->playerIds[1] = NO_PLAYER;
  mPacket->disconnectedPlayers = 0;
  mFirstLocalPlayerId = -1;
  mClockOffset = 0;
  mHasEnded = false;

  u16 timeLimit = RaceManager::spInstance->getBattleTimeLimit();
  // One second less than what the clock shows
  u16 seconds = 179;
  if (timeLimit >= 1) {
    seconds = timeLimit - 1;
  }
  u16 minutes = seconds / 60;
  mEndTime.set(minutes, seconds - minutes * 60, 0);

  s32 localPlayerCount = 0;
  for (u8 i = 0; i < 12; i++) {
    _a4[i] = -1;
    mClockWaitFrames[i] = -1;
    mBalloonStates[i] = raceManager->spectatorMode ? BALLOONS_NONE : BALLOONS_READY;
    mStates[i]->disconnectedPlayers = 0;
    for (s32 j = 0; j < 12; j++) {
      mStates[i]->clockSteps[j] = 0;
      mStates[i]->clockToggles[j] = 1;
    }
    mPacket->clockSteps[i] = 0;
    mPacket->clockToggles[i] = 1;
    if (isLocal(i)) {
      mPacket->playerIds[localPlayerCount] = i;
      if (mFirstLocalPlayerId < 0) {
        mFirstLocalPlayerId = i;
      }
      localPlayerCount++;
    }
    *mPreviousStates[i] = *mStates[i];
  }
}
#pragma pop

RaceModeOnlineBalloonBattle::RaceModeOnlineBalloonBattle(RaceManager* raceManager_)
    : RaceModeBattle(raceManager_), mPlayerId(INITIAL_PLAYER_ID), mScore(INITIAL_SCORE),
      mBalloon(INITIAL_COUNT), mEventMask(INITIAL_EVENT_MASK), mEventType(INITIAL_EVENT_TYPE),
      mEventFrame(INITIAL_EVENT_FRAME), mEventPlayerId(INITIAL_PLAYER),
      mEventOtherPlayerId(INITIAL_PLAYER), mDisconnected(INITIAL_PLAYER),
      mClockToggle(INITIAL_COUNT), mClockStep(INITIAL_CLOCK_STEP) {
  mSendBuffer = getGameScene()->getStructHeap(0)->alloc(SEND_BUFFER_SIZE, 4);
  mSendSize = 0;
  mPacket = new Packet;
  for (u8 i = 0; i < 12; i++) {
    mStates[i] = new PlayerState;
    mPreviousStates[i] = new PlayerState;
  }
}

// The zeros are stored in .data.
#pragma explicit_zero_data on
u8 INITIAL_COUNT = 0;
u8 INITIAL_PLAYER_ID = 0;
u8 INITIAL_SCORE = 0;
u16 INITIAL_EVENT_MASK = 0;
u32 INITIAL_EVENT_TYPE = 0;
u16 INITIAL_EVENT_FRAME = 0;
u8 INITIAL_PLAYER = 0;
s8 INITIAL_CLOCK_STEP = 0;
#pragma explicit_zero_data off

void RaceModeOnlineBalloonBattle::writePacket(void* buffer) {
  s32 bitPosition = 0;
  for (s32 i = 0; i < LOCAL_PLAYER_COUNT; i++) {
    mPlayerId.value = mPacket->playerIds[i];
    bitPosition = mPlayerId.pack(buffer, bitPosition);
  }
  for (s32 i = 0; i < LOCAL_PLAYER_COUNT; i++) {
    if (mPacket->playerIds[i] != NO_PLAYER) {
      mScore.value = mPacket->scores[i];
      bitPosition = mScore.pack(buffer, bitPosition);
    }
  }
  for (s32 i = 0; i < getPlayerCount(); i++) {
    mClockToggle.value = mPacket->clockToggles[i];
    mClockStep.value = mPacket->clockSteps[i];
    bitPosition = mClockToggle.pack(buffer, bitPosition);
    bitPosition = mClockStep.pack(buffer, bitPosition);
  }
  mDisconnected.value = mPacket->disconnectedPlayers;
  bitPosition = mDisconnected.pack(buffer, bitPosition);
  for (s32 i = 0; i < LOCAL_PLAYER_COUNT; i++) {
    if (mPacket->playerIds[i] != NO_PLAYER) {
      for (s32 j = 0; j < MAX_BALLOON_COUNT; j++) {
        mBalloon.value = mPacket->balloons[j][i];
        bitPosition = mBalloon.pack(buffer, bitPosition);
      }
    }
  }

  u16 eventMask = 0;
  for (s32 i = 0; i < SENT_EVENT_COUNT; i++) {
    if (mPacket->events[i].type != EVENT_NONE) {
      eventMask |= 1 << i;
    }
  }
  mEventMask.value = eventMask;
  bitPosition = mEventMask.pack(buffer, bitPosition);
  for (s32 i = 0; i < SENT_EVENT_COUNT; i++) {
    const Event& event = mPacket->events[i];
    if (event.type != EVENT_NONE) {
      mEventType.value = event.type;
      mEventFrame.value = event.frame;
      mEventPlayerId.value = event.playerId;
      mEventOtherPlayerId.value = event.otherPlayerId;
      bitPosition = mEventType.pack(buffer, bitPosition);
      bitPosition = mEventFrame.pack(buffer, bitPosition);
      bitPosition = mEventPlayerId.pack(buffer, bitPosition);
      bitPosition = mEventOtherPlayerId.pack(buffer, bitPosition);
    }
  }

  mSendSize = ((bitPosition + 31) >> 5) * sizeof(u32);
}

//! Adds an event to a list, unless it is there already.
void RaceModeOnlineBalloonBattle::addEvent(Event* events, s32 type, u16 frame, u8 playerId,
                                           u8 otherPlayerId, s16 owner) {
  if (type == EVENT_NONE) {
    return;
  }

  bool isKnown = false;
  for (s16 i = 0; i < EVENT_COUNT; i++) {
    if (frame == events[i].frame && type == events[i].type && playerId == events[i].playerId &&
        otherPlayerId == events[i].otherPlayerId) {
      isKnown = true;
      break;
    }
  }
  if (type == EVENT_END) {
    // There is only one end. The last one counts.
    for (s16 i = 0; i < EVENT_COUNT; i++) {
      if (type == events[i].type) {
        isKnown = true;
        events[i].type = type;
        events[i].frame = frame;
        events[i].playerId = playerId;
        events[i].otherPlayerId = otherPlayerId;
        break;
      }
    }
  }
  if (isKnown) {
    return;
  }

  for (s16 i = 0; i < EVENT_COUNT; i++) {
    if (events[i].type == EVENT_NONE) {
      events[i].type = type;
      events[i].frame = frame;
      events[i].playerId = playerId;
      events[i].otherPlayerId = otherPlayerId;
      return;
    }
  }
}

bool RaceModeOnlineBalloonBattle::isBefore(u16 a, u16 b) { return a < b || a - b > 0x7fff; }

bool RaceModeOnlineBalloonBattle::isAfter(u16 a, u16 b) { return a > b || b - a > 0x7fff; }

#pragma push
#pragma legacy_struct_alignment on
void RaceModeOnlineBalloonBattle::readPacket(u8 playerId, const void* buffer) {
  u8 playerIds[LOCAL_PLAYER_COUNT] = {NO_PLAYER, NO_PLAYER};
  s32 bitPosition = 0;
  for (s32 i = 0; i < LOCAL_PLAYER_COUNT; i++) {
    bitPosition = mPlayerId.unpack(buffer, bitPosition);
    playerIds[i] = mPlayerId.value;
  }
  if (playerIds[0] != playerId) {
    return;
  }

  for (s32 i = 0; i < LOCAL_PLAYER_COUNT; i++) {
    if (playerIds[i] != NO_PLAYER) {
      *mPreviousStates[playerIds[i]] = *mStates[playerIds[i]];
    }
  }
  for (s32 i = 0; i < LOCAL_PLAYER_COUNT; i++) {
    if (playerIds[i] != NO_PLAYER) {
      bitPosition = mScore.unpack(buffer, bitPosition);
      u8 score = mScore.value;
      if (score > 99) {
        score = 99;
      }
      mStates[playerIds[i]]->score = score;
    }
  }
  for (s32 i = 0; i < getPlayerCount(); i++) {
    bitPosition = mClockToggle.unpack(buffer, bitPosition);
    bitPosition = mClockStep.unpack(buffer, bitPosition);
    mStates[playerIds[0]]->clockToggles[i] = mClockToggle.value != 0;
    mStates[playerIds[0]]->clockSteps[i] = mClockStep.value;
  }
  bitPosition = mDisconnected.unpack(buffer, bitPosition);
  for (s32 i = 0; i < LOCAL_PLAYER_COUNT; i++) {
    if (playerIds[i] != NO_PLAYER) {
      mStates[playerIds[i]]->disconnectedPlayers = mDisconnected.value;
    }
  }
  for (s32 i = 0; i < LOCAL_PLAYER_COUNT; i++) {
    if (playerIds[i] != NO_PLAYER) {
      for (s32 j = 0; j < MAX_BALLOON_COUNT; j++) {
        bitPosition = mBalloon.unpack(buffer, bitPosition);
        mStates[playerIds[i]]->balloons[j] = mBalloon.value;
      }
    }
  }

  bitPosition = mEventMask.unpack(buffer, bitPosition);
  u16 eventMask = mEventMask.value;
  for (s32 i = 0; i < SENT_EVENT_COUNT; i++) {
    if (eventMask & (1 << i)) {
      bitPosition = mEventType.unpack(buffer, bitPosition);
      bitPosition = mEventFrame.unpack(buffer, bitPosition);
      bitPosition = mEventPlayerId.unpack(buffer, bitPosition);
      bitPosition = mEventOtherPlayerId.unpack(buffer, bitPosition);
      addEvent(mStates[playerIds[0]]->events, mEventType.value, mEventFrame.value,
               mEventPlayerId.value, mEventOtherPlayerId.value, playerIds[0]);
    }
  }
}
#pragma pop

const s16 RaceModeOnlineBalloonBattle::UNUSED_8089027A = 60;
const s16 RaceModeOnlineBalloonBattle::MAX_CLOCK_STEP = 3;
const s16 RaceModeOnlineBalloonBattle::MIN_CLOCK_OFFSET = -30;
const s16 RaceModeOnlineBalloonBattle::MAX_CLOCK_OFFSET = 240;
const s32 RaceModeOnlineBalloonBattle::MIN_EVENT_DELAY = 70;
const s32 RaceModeOnlineBalloonBattle::MAX_EVENT_DELAY = 130;
const s16 RaceModeOnlineBalloonBattle::UNUSED_8089028C = 15;
const s16 RaceModeOnlineBalloonBattle::UNUSED_8089028E = 60;
const s16 RaceModeOnlineBalloonBattle::UNUSED_80890290 = 3;

u16 RaceModeOnlineBalloonBattle::getFrame() { return RaceManager::spInstance->timer % 0xffff; }

//! Tells the other consoles about an event, which then takes effect everywhere at the same time.
bool RaceModeOnlineBalloonBattle::sendEvent(s32 type, u8 playerId, u8 otherPlayerId) {
  u16 now = getFrame();
  s32 offset = mClockOffset;
  u16 frame = offset + EVENT_DELAY + now;
  if (mFirstLocalPlayerId < 0) {
    return false;
  }
  for (s32 i = 0; i < SENT_EVENT_COUNT; i++) {
    if (mPacket->events[i].type == EVENT_NONE) {
      mPacket->events[i].type = type;
      mPacket->events[i].frame = frame;
      mPacket->events[i].playerId = playerId;
      mPacket->events[i].otherPlayerId = otherPlayerId;
      addEvent(mStates[mFirstLocalPlayerId]->events, type, frame, playerId, otherPlayerId,
               mFirstLocalPlayerId);
      return true;
    }
  }
  return false;
}

//! @return Whether a player belongs to another console.
static inline bool isRemote(u8 playerId) {
  return Kart::KartObjectManager::spInstance->getObject(playerId)->accessor()->mKartState->on(
      Kart::KART_FLAG_ONLINE_REMOTE);
}

void RaceModeOnlineBalloonBattle::onHit(u8 attackerId, u8 victimId) {
  if (!RaceManager::spInstance->isAtLeastStage(RACE_OVER) &&
      !raceManager->players[victimId]->isDisconnected() && !mHasEnded &&
      !isRemote(victimId)) {
    sendEvent(EVENT_HIT, attackerId, victimId);
  }
}

void RaceModeOnlineBalloonBattle::onSteal(u8 thiefId, u8 victimId) {
  if (!RaceManager::spInstance->isAtLeastStage(RACE_OVER) &&
      !raceManager->players[victimId]->isDisconnected() && !mHasEnded && !isRemote(thiefId)) {
    sendEvent(EVENT_STEAL, thiefId, victimId);
  }
}

void RaceModeOnlineBalloonBattle::onAccident(u8 playerId) {
  if (!RaceManager::spInstance->isAtLeastStage(RACE_OVER) &&
      !raceManager->players[playerId]->isDisconnected() && !mHasEnded && !isRemote(playerId)) {
    sendEvent(EVENT_ACCIDENT, playerId, NO_PLAYER);
  }
}

void RaceModeOnlineBalloonBattle::onDisconnect(u8 playerId) {
  sendEvent(EVENT_DISCONNECT, playerId, NO_PLAYER);
}

void RaceModeOnlineBalloonBattle::sendRefill(u8 playerId) {
  if (!RaceManager::spInstance->isAtLeastStage(RACE_OVER) &&
      !raceManager->players[playerId]->isDisconnected() && !mHasEnded && !isRemote(playerId)) {
    sendEvent(EVENT_REFILL, playerId, NO_PLAYER);
  }
}

void RaceModeOnlineBalloonBattle::onFall(u8 playerId) {
  if (!RaceManager::spInstance->isAtLeastStage(RACE_OVER) &&
      !raceManager->players[playerId]->isDisconnected() && !mHasEnded && !isRemote(playerId)) {
    sendEvent(EVENT_FALL, playerId, NO_PLAYER);
  }
}

void RaceModeOnlineBalloonBattle::sendEnd(u8 playerId) {
  if (!raceManager->players[playerId]->isDisconnected()) {
    sendEvent(EVENT_END, mPacket->playerIds[0], mPacket->playerIds[1]);
  }
}

void RaceModeOnlineBalloonBattle::finishPlayer(u8 playerId, u16 score) {
  RaceManagerPlayer* player = raceManager->players[playerId];
  if (!raceManager->isAtLeastStage(RACE_OVER)) {
    player->battleScore = score;
    player->endRace(Time(0, 0, 0), true, 5);
  }
}

bool RaceModeOnlineBalloonBattle::isNewEvent(u8 playerId, u8 index) {
  if (mStates[playerId]->events[index].type == EVENT_NONE) {
    return false;
  }
  if (mPreviousStates[playerId]->events[index].type != mStates[playerId]->events[index].type ||
      mPreviousStates[playerId]->events[index].frame != mStates[playerId]->events[index].frame ||
      mPreviousStates[playerId]->events[index].playerId != mStates[playerId]->events[index].playerId ||
      mPreviousStates[playerId]->events[index].otherPlayerId != mStates[playerId]->events[index].otherPlayerId) {
    return true;
  }
  return false;
}

static inline s32 getClockStep(s32 frames) {
  s32 step = (frames + 9) / 10;
  if (step > 3) {
    step = 3;
  }
  return step;
}

//! Tells the console of a player to change its clock when its events come too early or too late.
void RaceModeOnlineBalloonBattle::updateClock(u8 playerId, u8 index) {
  if (mClockWaitFrames[playerId] > 0) {
    return;
  }

  s32 delay = mStates[playerId]->events[index].frame - getFrame();
  if (mClockOffset < 0) {
    delay -= mClockOffset;
  }
  s32 step;
  if (delay < MIN_EVENT_DELAY) {
    step = getClockStep(MIN_EVENT_DELAY - delay);
  } else if (delay > MAX_EVENT_DELAY) {
    step = -getClockStep(delay - MAX_EVENT_DELAY);
  } else {
    step = 0;
  }
  mPacket->clockSteps[playerId] = step;
  mPacket->clockToggles[playerId] = !mPacket->clockToggles[playerId];
  mClockWaitFrames[playerId] = 90;
}

void RaceModeOnlineBalloonBattle::removePlayer(u8 playerId) {
  RaceManagerPlayer* player = raceManager->players[playerId];
  if (isLocal(playerId)) {
    for (u8 i = 0; i < getPlayerCount(); i++) {
      u32 flags = player->flags;
      if (flags & FINISHED) {
        continue;
      }
      if (isLocal(i)) {
        player->endRace(Time(0, 0, 0), true, 2);
      } else if (!(flags & DISCONNECTED)) {
        if (!raceManager->isAtLeastStage(RACE_OVER)) {
          raceManager->players[playerId]->battleScore = 0;
        }
        raceManager->disconnectPlayer(playerId);
      }
    }
  } else if (!player->isDisconnected()) {
    if (!raceManager->isAtLeastStage(RACE_OVER)) {
      raceManager->players[playerId]->battleScore = 0;
    }
    raceManager->disconnectPlayer(playerId);
  }
}

//! Carries out an event.
//! @return Whether the event is done
inline void RaceModeOnlineBalloonBattle::applyEvent(u8 playerId, s32 index, bool& isDone) {
  switch (mStates[playerId]->events[index].type) {
  case EVENT_STEAL:
    applySteal(mStates[playerId]->events[index].playerId, mStates[playerId]->events[index].otherPlayerId);
    break;
  case EVENT_ACCIDENT:
    applyAccident(mStates[playerId]->events[index].playerId);
    break;
  case EVENT_HIT:
    applyHit(mStates[playerId]->events[index].playerId, mStates[playerId]->events[index].otherPlayerId);
    break;
  case EVENT_REFILL:
    applyRefill(mStates[playerId]->events[index].playerId);
    break;
  case EVENT_FALL:
    applyFall(mStates[playerId]->events[index].playerId);
    break;
  case EVENT_DISCONNECT:
    if (mStates[playerId]->events[index].playerId < getPlayerCount() &&
        !raceManager->players[mStates[playerId]->events[index].playerId]->isDisconnected() &&
        !raceManager->players[mStates[playerId]->events[index].playerId]->hasFinished()) {
      removePlayer(mStates[playerId]->events[index].playerId);
    }
    break;
  case EVENT_KEEP_ALIVE:
    break;
  case EVENT_END:
    isDone = false;
    break;
  default:
    isDone = false;
    break;
  }
}

inline void RaceModeOnlineBalloonBattle::getDisconnectedPlayers(u16* playerMask) {
  for (u8 i = 0, playerCount = getPlayerCount(); i < playerCount; i++) {
    if (raceManager->players[i]->isDisconnected()) {
      *playerMask |= 1 << i;
    }
  }
}

//! @return Whether all players have finished or are disconnected
inline bool RaceModeOnlineBalloonBattle::isEverybodyDone(u16 disconnectedPlayers) {
  u8 i;
  bool isDone = true;
  u8 playerCount = getPlayerCount();
  for (i = 0; i < playerCount; i++) {
    if ((disconnectedPlayers & (1 << i)) && !raceManager->players[i]->isDisconnected()) {
      isDone = false;
      break;
    }
    if (!raceManager->players[i]->isDisconnected() && !raceManager->players[i]->hasFinished()) {
      isDone = false;
      break;
    }
  }
  return isDone;
}

inline bool RaceModeOnlineBalloonBattle::isEverybodyDisconnecting() {
  u8 i;
  bool isDisconnecting;
  u8 playerCount;
  isDisconnecting = true;
  playerCount = getPlayerCount();
  for (i = 0; i < playerCount; i++) {
    if (!(raceManager->players[i]->flags & DISCONNECTING)) {
      isDisconnecting = false;
      break;
    }
  }
  return isDisconnecting;
}

void RaceModeOnlineBalloonBattle::calc() {
  u16 disconnectedPlayers = 0;
  if (!RaceManager::spInstance->isAtLeastStage(RACE_OVER)) {
    getDisconnectedPlayers(&disconnectedPlayers);
    mPacket->disconnectedPlayers = disconnectedPlayers;
  }

  for (u8 i = 0; i < getPlayerCount(); i++) {
    disconnectedPlayers |= mStates[i]->disconnectedPlayers;
    for (s32 j = 0; j < EVENT_COUNT; j++) {
      if (mStates[i]->events[j].type != EVENT_NONE) {
        bool isApplied = true;
        bool isDone = false;
        enum TimerVal { TV_0 = 0 };
        TimerVal timer;
        u16 frame = mStates[i]->events[j].frame;
        timer = (TimerVal)RaceManager::spInstance->timer;
        u16 now = (u32)timer % 0xffff;
        if (frame == now) {
          applyEvent(i, j, isApplied);
          if (isApplied) {
            isDone = true;
          }
        } else if (frame < now) {
          isDone = true;
        }

        if (mStates[i]->events[j].type == EVENT_END &&
            mStates[i]->events[j].frame <= getFrame()) {
          u8 playerId = mStates[i]->events[j].playerId;
          if (playerId != NO_PLAYER && !raceManager->players[playerId]->hasFinished()) {
            finishPlayer(playerId, mStates[playerId]->score);
          }
          u8 otherPlayerId = mStates[i]->events[j].otherPlayerId;
          if (otherPlayerId != NO_PLAYER && !raceManager->players[otherPlayerId]->hasFinished()) {
            finishPlayer(otherPlayerId, mStates[otherPlayerId]->score);
          }
        }

        if (isDone) {
          mStates[i]->events[j].type = EVENT_NONE;
          mStates[i]->events[j].frame = 0;
          mStates[i]->events[j].playerId = 0;
          mStates[i]->events[j].otherPlayerId = 0;
        }
      }
      if (RaceConfig::spInstance->mRaceScenario.playerAt(i).mPlayerType !=
              RaceConfig::Player::TYPE_REAL_LOCAL &&
          isNewEvent(i, j)) {
        updateClock(i, j);
      }
    }
    if (mClockWaitFrames[i] >= 0) {
      mClockWaitFrames[i]--;
    }
    if (_a4[i] >= 0) {
      _a4[i]--;
    }
  }

  for (u8 i = 0; i < getPlayerCount(); i++) {
    if (!isLocal(i)) {
      readPacket(i, MiscPacketHandler_getRH2(Net::MiscPacketHandler::getInstance(), i));
    }
  }

  s16 clockSteps = 0;
  for (u8 i = 0; i < getPlayerCount(); i++) {
    u32 flags = raceManager->players[i]->flags;
    if (flags & DISCONNECTED) {
      continue;
    }
    if (mBalloonStates[i] == BALLOONS_READY && (flags & DISCONNECTING)) {
      onDisconnect(i);
      mBalloonStates[i] = BALLOONS_DISCONNECTED;
    }
    if (!raceManager->isAtLeastStage(RACE_OVER) && (disconnectedPlayers & (1 << i)) &&
        !isLocal(i)) {
      raceManager->players[i]->battleScore = 0;
      raceManager->disconnectPlayer(i);
    }
    if (mFirstLocalPlayerId >= 0) {
      if (mPreviousStates[i]->clockToggles[mPacket->playerIds[0]] !=
          mStates[i]->clockToggles[mPacket->playerIds[0]]) {
        clockSteps += mStates[i]->clockSteps[mPacket->playerIds[0]];
      }
    }
    if (mBalloonStates[i] == BALLOONS_REMOVED) {
      for (s32 j = 0; j < MAX_BALLOON_COUNT; j++) {
        s32 balloon = mStates[i]->balloons[j];
        if (balloon == 0) {
          break;
        }
        if (balloon == 1) {
          fn_1_359A40(lbl_1_bss_7068, i, BATTLE_TEAM_RED, FALSE, 0, 1, 0);
        } else {
          fn_1_359A40(lbl_1_bss_7068, i, BATTLE_TEAM_BLUE, FALSE, 0, 1, 0);
        }
      }
      mBalloonStates[i] = BALLOONS_READY;
    }
  }

  s16 clockChange = clockSteps * 10 / getPlayerCount();
  if (clockChange > 0) {
    mClockOffset += clockChange;
    if (mClockOffset < MIN_CLOCK_OFFSET) {
      mClockOffset = MIN_CLOCK_OFFSET;
    }
    if (mClockOffset > MAX_CLOCK_OFFSET) {
      mClockOffset = MAX_CLOCK_OFFSET;
    }
  }

  if (!raceManager->isAtLeastStage(RACE_OVER) && isEverybodyDone(disconnectedPlayers)) {
    raceManager->stage = RACE_OVER;
  }

  for (s32 i = 0; i < LOCAL_PLAYER_COUNT; i++) {
    if (mPacket->playerIds[i] != NO_PLAYER) {
      for (s32 j = 0; j < MAX_BALLOON_COUNT; j++) {
        mPacket->balloons[j][i] = 0;
        if (j < lbl_1_bss_7068->mPlayers[mPacket->playerIds[i]].count) {
          if (lbl_1_bss_7068->mPlayers[mPacket->playerIds[i]].getBalloon(j)->mTeam == BATTLE_TEAM_BLUE) {
            mPacket->balloons[j][i] = 2;
          } else {
            mPacket->balloons[j][i] = 1;
          }
        }
      }
    }
  }
  for (s32 i = 0; i < SENT_EVENT_COUNT; i++) {
    if (mPacket->events[i].type != EVENT_NONE && mPacket->events[i].type != EVENT_END &&
        isBefore(mPacket->events[i].frame, getFrame())) {
      mPacket->events[i].type = EVENT_NONE;
      mPacket->events[i].frame = 0;
      mPacket->events[i].playerId = 0;
      mPacket->events[i].otherPlayerId = 0;
    }
  }
  writePacket(mSendBuffer);
  MiscPacketHandler_exportRH2(Net::MiscPacketHandler::getInstance(), mSendBuffer, mSendSize);

  if (mFirstLocalPlayerId >= 0) {
    calcPosition();
    if (RaceManager::spInstance->timer % 256 == 1) {
      sendEvent(EVENT_KEEP_ALIVE, NO_PLAYER, NO_PLAYER);
    }
    if (!mHasEnded &&
        (isTimeOver() ||
         getPlayerCount() - (u8)raceManager->disconnectedPlayerCount <= 1 ||
         checkInactivePads() || isOneTeamLeft() ||
         (isOnline() && !Net::NetManager::getInstance()->hasFoundMatch()))) {
      sendEnd(mFirstLocalPlayerId);
      mHasEnded = true;
    }
  } else if (!raceManager->isAtLeastStage(RACE_OVER)) {
    bool isOver = true;
    for (u8 i = 0; i < getPlayerCount(); i++) {
      if (!(raceManager->players[i]->flags & DISCONNECTING)) {
        isOver = false;
        break;
      }
    }
    if (!isOver && RaceManager::spInstance->timer > 11700) {
      isOver = true;
    }
    if (isOver) {
      for (u8 i = 0; i < getPlayerCount(); i++) {
        if (!raceManager->players[i]->isDisconnected() &&
            !raceManager->players[i]->hasFinished()) {
          removePlayer(i);
        }
      }
    } else if (!raceManager->isAtLeastStage(RACE_OVER)) {
      for (u8 i = 0; i < getPlayerCount(); i++) {
        RaceManagerPlayer* player = raceManager->players[i];
        u32 flags = player->flags;
        if ((flags & DISCONNECTING) && !(flags & DISCONNECTED)) {
          player->battleScore = 0;
          raceManager->disconnectPlayer(i);
        }
      }
    }
  }

  if (!raceManager->isAtLeastStage(RACE_OVER)) {
    for (u8 i = 0; i < getPlayerCount(); i++) {
      if (!isLocal(i)) {
        if (!raceManager->players[i]->isDisconnected()) {
          raceManager->players[i]->battleScore = mStates[i]->score;
        } else {
          raceManager->players[i]->battleScore = 0;
        }
      }
    }
  }
  for (s32 i = 0; i < LOCAL_PLAYER_COUNT; i++) {
    if (mPacket->playerIds[i] != NO_PLAYER) {
      mPacket->scores[i] = raceManager->players[mPacket->playerIds[i]]->battleScore;
      mStates[mPacket->playerIds[i]]->score = mPacket->scores[i];
    }
  }

  calcRespawnGroups();
}

bool RaceModeOnlineBalloonBattle::isTimeOver() {
  if (raceManager->timerManager->isTimeUp()) {
    return true;
  }
  return mEndTime <= raceManager->timerManager->getTime();
}

void RaceModeOnlineBalloonBattle::applyHit(u8 attackerId, u8 victimId) {
  if (mHasEnded) {
    return;
  }
  if (RaceManager::spInstance->isAtLeastStage(RACE_OVER)) {
    return;
  }
  if (lbl_1_bss_7068->getBalloonCount(victimId) == 0) {
    return;
  }
  u32 config = 0;
  config += (u32)RaceConfig::spInstance;
  u8 playerCount = ((const RaceConfig*)config)->mRaceScenario.mPlayerCount;
  if (attackerId >= playerCount || victimId >= playerCount) {
    return;
  }

  popBalloon((const RaceConfig*)config, attackerId, victimId);
}

void RaceModeOnlineBalloonBattle::applySteal(u8 thiefId, u8 victimId) {
  if (mHasEnded) {
    return;
  }
  if (RaceManager::spInstance->isAtLeastStage(RACE_OVER)) {
    return;
  }
  if (lbl_1_bss_7068->getBalloonCount(victimId) == 0) {
    return;
  }
  u32 config = 0;
  config += (u32)RaceConfig::spInstance;
  u8 playerCount = ((const RaceConfig*)config)->mRaceScenario.mPlayerCount;
  if (thiefId >= playerCount || victimId >= playerCount) {
    return;
  }

  stealBalloon((const RaceConfig*)config, thiefId, victimId);
}

void RaceModeOnlineBalloonBattle::applyAccident(u8 playerId) {
  if (mHasEnded) {
    return;
  }
  if (RaceManager::spInstance->isAtLeastStage(RACE_OVER)) {
    return;
  }
  if (lbl_1_bss_7068->getBalloonCount(playerId) == 0) {
    return;
  }
  if (playerId >= getPlayerCount()) {
    return;
  }

  popBalloon(playerId);
}

void RaceModeOnlineBalloonBattle::applyRefill(u8 playerId) {
  if (mHasEnded) {
    return;
  }
  if (RaceManager::spInstance->isAtLeastStage(RACE_OVER)) {
    return;
  }

  replaceBalloons(playerId);
}

void RaceModeOnlineBalloonBattle::applyFall(u8 playerId) {
  if (mHasEnded) {
    return;
  }
  if (RaceManager::spInstance->isAtLeastStage(RACE_OVER)) {
    return;
  }
  if (lbl_1_bss_7068->getBalloonCount(playerId) == 0) {
    return;
  }
  if (playerId >= getPlayerCount()) {
    return;
  }

  dropBalloon(playerId);
}

//! Removes all balloons. They come back as soon as the consoles of the players send them.
void RaceModeOnlineBalloonBattle::vf28() {
  for (u8 i = 0; i < getPlayerCount(); i++) {
    fn_1_359C1C(lbl_1_bss_7068, i, FALSE, TRUE, 0, lbl_1_bss_7068->getBalloonCount(i), 0);
    mBalloonStates[i] = BALLOONS_REMOVED;
  }
}

void RaceModeOnlineCoinBattle::calc() {
  const void* packet = nullptr;
  u32 size = 0;
  Battle::CoinManager::spInstance->getSendPacket(&packet, &size);
  if (size != 0 && packet != nullptr) {
    MiscPacketHandler_exportRH2(Net::MiscPacketHandler::getInstance(), packet, size);
  }

  if (!RaceManager::spInstance->isAtLeastStage(RACE_OVER)) {
    for (u8 i = 0; i < getPlayerCount(); i++) {
      raceManager->players[i]->battleScore = Battle::CoinManager::spInstance->mCoinCounts[i];
    }
  }
  calcPosition();

  for (u8 i = 0; i < getPlayerCount(); i++) {
    u32 flags = raceManager->players[i]->flags;
    if ((flags & DISCONNECTING) && !(flags & DISCONNECTED)) {
      raceManager->disconnectPlayer(i);
    }
  }
  if (raceManager->timerManager->isTimeUp()) {
    for (u8 i = 0; i < getPlayerCount(); i++) {
      if (isLocal(i) && !RaceManager::spInstance->players[i]->hasFinished()) {
        raceManager->players[i]->endRaceEarly(5, true);
      }
    }
  }
  if (RaceConfig::spInstance->mRaceScenario.getPlayerCount() - (u8)raceManager->disconnectedPlayerCount <= 1 ||
      isOneTeamLeft() ||
      checkInactivePads() || !Net::NetManager::getInstance()->hasFoundMatch()) {
    endRace();
  }
  if (Battle::CoinManager::spInstance->isSettled() &&
      !RaceManager::spInstance->isAtLeastStage(RACE_OVER)) {
    endRace();
    raceManager->stage = RACE_OVER;
  }
  calcRespawnGroups();
}

const void* RaceModeOnlineCoinBattle::getPacket(u32 playerId, u16* size) {
  const void* packet = MiscPacketHandler_getRH2(Net::MiscPacketHandler::getInstance(), playerId);
  if (size != nullptr) {
    *size = MiscPacketHandler_getPlayerRH1Timer(Net::MiscPacketHandler::getInstance(), playerId);
  }
  return packet;
}

} // namespace System
