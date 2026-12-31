#include "RaceModeOnlineVs.hpp"

#include "CourseMap.hpp"
#include "KPadDirector.hpp"
#include "RaceConfig.hpp"
#include "RaceManager.hpp"
#include "kart/KartDynamics.hpp"
#include "kart/KartObjectManager.hpp"
#include "net/MiscPacketHandler.hpp"
#include "net/NetManager.hpp"

extern "C" {
void MiscPacketHandler_exportRH2(Net::MiscPacketHandler* self, const void* packet, u32 size);
const void* MiscPacketHandler_getRH2(Net::MiscPacketHandler* self, u32 playerId);
void MiscPacketHandler_clearSentRH2(Net::MiscPacketHandler* self);
}

namespace System {

// The zeros are stored in .data like the other values.
#pragma explicit_zero_data on

// What is sent for a player who has not reached the goal
static u8 NO_TIME_MINUTES = 0;
static u8 NO_TIME_SECONDS = 0;
static u16 NO_TIME_MILLISECONDS = 0;

// What is sent for a time that does not fit into the packet
static u8 TOO_LONG_MINUTES = 63;
static u8 TOO_LONG_SECONDS = 0;

#pragma explicit_zero_data off

static inline u8 getPlayerCount() { return RaceConfig::spInstance->mRaceScenario.mPlayerCount; }

static inline bool isLiveView() {
  return RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
         RaceConfig::Settings::CAMERA_MODE_LIVE_VIEW;
}

static u32 getTimeLimit(u32 courseId);

void RaceModeOnlineVs::init() {
  for (s32 i = 0; i < LOCAL_PLAYER_COUNT; i++) {
    mLocalPlayerIds[i] = NO_PLAYER;
    mSlowFrames[i] = 0;
    mStoppedFrames[i] = 0;
    mBestCompletion[i] = 0.0f;
    mNoProgressFrames[i] = 0;
  }

  u8 localPlayerCount = 0;
  mRemotePlayers = 0;
  for (u8 i = 0; i < getPlayerCount(); i++) {
    if (RaceConfig::spInstance->mRaceScenario.getPlayerType(i) ==
        RaceConfig::Player::TYPE_REAL_LOCAL) {
      mLocalPlayerIds[localPlayerCount++] = i;
      if (localPlayerCount >= LOCAL_PLAYER_COUNT) {
        break;
      }
    }
    mRemotePlayers |= 1 << i;
    mStates[i].finishTime.setIsValid(false);
    mStates[i].finishedPlayers = 0;
    mStates[i].confirmedPlayers = 0;
  }
  mLocalPlayerCount = localPlayerCount;
  mWaitFrames = 0;
  mIsPlayerIdle = false;

  mTimeLimit = getTimeLimit(RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId);

  MiscPacketHandler_clearSentRH2(Net::MiscPacketHandler::getInstance());
}

// How long a race on each course goes on after somebody has finished
static const u32 TIME_LIMITS[] = {
    99220,  92950,  129250, 141130, 135960, 143880, 147290, 133650, 85360,  110440, 128920,
    169620, 175230, 177760, 144210, 174680, 89760,  114510, 144540, 169950, 73150,  120890,
    147950, 154660, 94050,  63470,  128480, 161150, 186890, 169620, 171490, 99880,  120000,
};

static u32 getTimeLimit(u32 courseId) {
  if (courseId >= 32) {
    courseId = 32;
  }
  return TIME_LIMITS[courseId];
}

void RaceModeOnlineVs::readPacket(u32 playerId) {
  if (RaceConfig::spInstance->mRaceScenario.mPlayers[playerId].mPlayerType ==
      RaceConfig::Player::TYPE_REAL_LOCAL) {
    return;
  }

  const void* packet = MiscPacketHandler_getRH2(Net::MiscPacketHandler::getInstance(), playerId);
  s32 bitPosition = mFinishedPlayers.unpack(packet, 0);
  bitPosition = mConfirmedPlayers.unpack(packet, bitPosition);
  bitPosition = mDisconnectedPlayers.unpack(packet, bitPosition);
  bitPosition = mPlayerCount.unpack(packet, bitPosition);

  PlayerState& state = mStates[playerId];
  state.finishedPlayers = mFinishedPlayers.value;
  state.confirmedPlayers = mConfirmedPlayers.value;
  state.disconnectedPlayers = mDisconnectedPlayers.value;
  state.finishTime.setIsValid(false);

  for (u8 i = 0; i < mPlayerCount.value; i++) {
    bitPosition = mPlayerId.unpack(packet, bitPosition);
    bitPosition = mMinutes.unpack(packet, bitPosition);
    bitPosition = mSeconds.unpack(packet, bitPosition);
    bitPosition = mMilliseconds.unpack(packet, bitPosition);
    if (playerId == mPlayerId.value) {
      if (mMinutes.value == 0 && mSeconds.value == 0 && mMilliseconds.value == 0) {
        state.finishTime.setIsValid(false);
      } else {
        state.finishTime.set(mMinutes.value, mSeconds.value, mMilliseconds.value);
      }
    }
    bitPosition = mPlayersAhead.unpack(packet, bitPosition);
    if (playerId == mPlayerId.value) {
      state.playersAhead = mPlayersAhead.value;
    }
  }
}

void RaceModeOnlineVs::finishConfirmedPlayers() {
  u32 confirmedPlayers = 0;
  RaceConfig* raceConfig = RaceConfig::spInstance;
  u8 playerCount = raceConfig->mRaceScenario.mPlayerCount;
  const RaceConfig::Player* players = raceConfig->mRaceScenario.mPlayers;
  for (u8 i = 0; i < getPlayerCount(); i++) {
    if (players[i].mPlayerType != RaceConfig::Player::TYPE_REAL_LOCAL) {
      confirmedPlayers |= (u16)(mStates[i].confirmedPlayers & ~mStates[i].disconnectedPlayers);
    }
  }

  for (u8 i = 0; i < getPlayerCount(); i++) {
    if (!raceManager->players[i]->hasFinished() && ((u16)confirmedPlayers & (1 << i))) {
      if (mLocalPlayerCount == 0) {
        if (mStates[i].finishTime.mIsValid) {
          raceManager->players[i]->endRace(mStates[i].finishTime, false, 5);
        }
      } else {
        raceManager->players[i]->endRace(mStates[i].finishTime, false, 5);
      }
    }
  }
}

//! @return The size of the packet in bytes
s32 RaceModeOnlineVs::writePacket() {
  u16 finishedPlayers = 0;
  u16 confirmedPlayers = 0;
  u16 disconnectedPlayers = 0;

  for (u8 i = 0; i < RaceConfig::spInstance->mRaceScenario.getPlayerCount(); i++) {
    if (RaceConfig::spInstance->mRaceScenario.playerAt(i).mPlayerType ==
        RaceConfig::Player::TYPE_REAL_LOCAL) {
      bool isConfirmed = true;
      for (u8 j = 0; isConfirmed && j < getPlayerCount(); j++) {
        if (mLocalPlayerIds[0] != j && mLocalPlayerIds[1] != j &&
            !RaceManager::spInstance->players[j]->isDisconnected() &&
            !(mStates[j].finishedPlayers & (1 << i))) {
          isConfirmed = false;
        }
      }
      if (isConfirmed) {
        confirmedPlayers |= 1 << i;
      }
    } else {
      if (mStates[i].finishTime.mIsValid) {
        finishedPlayers |= 1 << i;
      }
      if (mStates[i].finishedPlayers & (1 << i)) {
        confirmedPlayers |= 1 << i;
      }
      if (RaceManager::spInstance->players[i]->isDisconnected()) {
        disconnectedPlayers |= 1 << i;
      }
    }
  }

  mFinishedPlayers.value = finishedPlayers;
  mConfirmedPlayers.value = confirmedPlayers;
  mDisconnectedPlayers.value = disconnectedPlayers;

  u8 localPlayerCount = 0;
  for (s32 i = 0; i < LOCAL_PLAYER_COUNT; i++) {
    if (mLocalPlayerIds[i] != NO_PLAYER) {
      localPlayerCount++;
    }
  }
  mPlayerCount.value = localPlayerCount;

  s32 bitPosition = mFinishedPlayers.pack(mPacket, 0);
  bitPosition = mConfirmedPlayers.pack(mPacket, bitPosition);
  bitPosition = mDisconnectedPlayers.pack(mPacket, bitPosition);
  bitPosition = mPlayerCount.pack(mPacket, bitPosition);

  for (u8 i = 0; i < localPlayerCount; i++) {
    Time time;
    time = *raceManager->players[mLocalPlayerIds[i]]->raceFinishTime;

    mPlayerId.value = getLocalPlayerId(i);
    mMinutes.value = NO_TIME_MINUTES;
    mSeconds.value = NO_TIME_SECONDS;
    mMilliseconds.value = NO_TIME_MILLISECONDS;
    if (raceManager->players[mLocalPlayerIds[i]]->hasFinished() && time.mIsValid) {
      if ((u8)time.getClampedMinutes() > 62) {
        mMinutes.value = TOO_LONG_MINUTES;
        mSeconds.value = TOO_LONG_SECONDS;
        mMilliseconds.value = mLocalPlayerIds[i];
      } else {
        mMinutes.value = time.getClampedMinutes();
        mSeconds.value = time.getClampedSeconds();
        mMilliseconds.value = time.getClampedMilliseconds();
      }
    }
    mPlayersAhead.value =
        RaceManager::spInstance->players[mLocalPlayerIds[i]]->playersAheadFlags;

    bitPosition = mPlayerId.pack(mPacket, bitPosition);
    bitPosition = mMinutes.pack(mPacket, bitPosition);
    bitPosition = mSeconds.pack(mPacket, bitPosition);
    bitPosition = mMilliseconds.pack(mPacket, bitPosition);
    bitPosition = mPlayersAhead.pack(mPacket, bitPosition);
  }

  return ((bitPosition + 31) >> 5) * sizeof(u32);
}

void RaceModeOnlineVs::endLocalPlayers(u32 reason) {
  for (s32 i = 0; i < LOCAL_PLAYER_COUNT; i++) {
    u8 playerId = mLocalPlayerIds[i];
    if (playerId != NO_PLAYER && !raceManager->players[playerId]->hasFinished()) {
      raceManager->players[playerId]->endRaceEarly(reason, true);
    }
  }
}

//! Stops the race once the winner has waited long enough.
bool RaceModeOnlineVs::checkRemainingTime() {
  bool isOver = false;
  if (isLiveView()) {
    return false;
  }

  if (raceManager->finished_player_count != 0) {
    if (mWaitFrames <= 1800) {
      mWaitFrames++;
    } else {
      Time time;
      RaceManager::spInstance->getTime(&time);
      u32 milliseconds = time.toMilliseconds();
      if (milliseconds > 60000 && milliseconds > mTimeLimit) {
        for (s32 i = 0; i < LOCAL_PLAYER_COUNT; i++) {
          u8 playerId = mLocalPlayerIds[i];
          if (playerId != NO_PLAYER && !raceManager->players[playerId]->hasFinished()) {
            raceManager->players[playerId]->endRaceEarly(3, true);
          }
        }
        isOver = true;
      }
    }
  }
  return isOver;
}

//! Stops every race after five minutes.
bool RaceModeOnlineVs::checkTimeUp() {
  bool isOver = false;
  if (isLiveView()) {
    return false;
  }

  if (raceManager->timerManager->getTime().toMilliseconds() > 300000) {
    for (s32 i = 0; i < LOCAL_PLAYER_COUNT; i++) {
      u8 playerId = mLocalPlayerIds[i];
      if (playerId != NO_PLAYER && !raceManager->players[playerId]->hasFinished()) {
        raceManager->players[playerId]->endRaceEarly(4, true);
      }
    }
    isOver = true;
  }
  return isOver;
}

//! Looks for players of this console who hardly move.
bool RaceModeOnlineVs::checkSlowPlayers() {
  static const f32 SLOW_SPEED = 30.0f;
  static const u16 SLOW_FRAMES = 300;

  bool isIdle = false;
  if (isLiveView()) {
    return false;
  }
  if (!raceManager->isAtLeastStage(RACE)) {
    return false;
  }
  if (raceManager->isAtLeastStage((RaceStage)4)) {
    return false;
  }
  if (RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
          RaceConfig::Settings::GAMEMODE_PRIVATE_VS ||
      RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
          RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE) {
    return false;
  }
  if (mIsPlayerIdle) {
    return false;
  }

  for (s32 i = 0; i < LOCAL_PLAYER_COUNT; i++) {
    if (mLocalPlayerIds[i] == NO_PLAYER) {
      continue;
    }
    Kart::KartDynamics* dynamics =
        Kart::KartObjectManager::spInstance->getObject(mLocalPlayerIds[i])->kartDynamics();
    if (dynamics->speedNorm < SLOW_SPEED) {
      if (mSlowFrames[i] < SLOW_FRAMES) {
        mSlowFrames[i]++;
      }
    } else {
      mSlowFrames[i] = 0;
    }
    if (mSlowFrames[i] >= SLOW_FRAMES) {
      mStoppedFrames[i]++;
      if (mStoppedFrames[i] > 3600) {
        mIsPlayerIdle = true;
        isIdle = true;
      }
    } else if (mStoppedFrames[i] != 0) {
      mStoppedFrames[i]--;
    }
  }
  return isIdle;
}

//! Looks for players of this console who do not get any further.
bool RaceModeOnlineVs::checkPlayersWithoutProgress() {
  bool isIdle = false;
  if (isLiveView()) {
    return false;
  }
  if (!raceManager->isAtLeastStage(RACE)) {
    return false;
  }
  if (raceManager->isAtLeastStage((RaceStage)4)) {
    return false;
  }
  if (RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
          RaceConfig::Settings::GAMEMODE_PRIVATE_VS ||
      RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
          RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE) {
    return false;
  }
  if (mIsPlayerIdle) {
    return false;
  }

  for (s32 i = 0; i < LOCAL_PLAYER_COUNT; i++) {
    if (mLocalPlayerIds[i] == NO_PLAYER) {
      continue;
    }
    if (raceManager->players[mLocalPlayerIds[i]]->raceCompletion < mBestCompletion[i]) {
      mNoProgressFrames[i]++;
      if (mNoProgressFrames[i] > 3600) {
        mIsPlayerIdle = true;
        isIdle = true;
      }
    } else {
      mNoProgressFrames[i] = 0;
    }
    mBestCompletion[i] = raceManager->players[mLocalPlayerIds[i]]->raceCompletionMax;
  }
  return isIdle;
}

//! Looks for players of this console who do not press anything.
bool RaceModeOnlineVs::checkInactivePads() {
  if (isLiveView()) {
    return false;
  }
  if (!raceManager->isAtLeastStage(RACE)) {
    return false;
  }
  if (raceManager->isAtLeastStage((RaceStage)4)) {
    return false;
  }
  if (mIsPlayerIdle) {
    return false;
  }

  u8 rawPadIdx;
  s8 padIdx;
  s32 i;
  for (i = 0; i < LOCAL_PLAYER_COUNT; i++) {
    if (mLocalPlayerIds[i] == NO_PLAYER) {
      continue;
    }
    rawPadIdx = RaceConfig::spInstance->mRaceScenario.mPlayers[mLocalPlayerIds[i]].mPlayerInputIdx;
    padIdx = rawPadIdx;
    if (rawPadIdx > 3) {
      continue;
    }
    if (KPadDirector::spInstance->checkPlayerActivityStatus(padIdx, 1800, 3600) &&
        !raceManager->players[mLocalPlayerIds[i]]->hasFinished()) {
      mIsPlayerIdle = true;
      return true;
    }
  }
  return false;
}

void RaceModeOnlineVs::calc() {
  for (u8 i = 0; i < getPlayerCount(); i++) {
    readPacket(i);
  }
  finishConfirmedPlayers();
  if (mLocalPlayerCount != 0) {
    s32 size = writePacket();
    MiscPacketHandler_exportRH2(Net::MiscPacketHandler::getInstance(), mPacket, size);
  }

  calcPosition();

  if (raceManager->isAtLeastStage(RACE)) {
    for (u8 i = 0; i < getPlayerCount(); i++) {
      u32 flags = raceManager->players[i]->flags;
      if ((flags & DISCONNECTING) && !(flags & DISCONNECTED)) {
        raceManager->disconnectPlayer(i);
      }
    }
  }

  checkRemainingTime();
  checkTimeUp();
  checkSlowPlayers();
  checkPlayersWithoutProgress();
  checkInactivePads();
  if (!mIsPlayerIdle && RaceManager::spInstance->timer > 21605) {
    mIsPlayerIdle = true;
  }
}

//! Ranks the finished players by their time, then the others by how far they are. Players who have
//! lost the connection come last.
void RaceModeOnlineVs::calcPosition() {
  static const f64 COMPLETION_LIMIT = 100.0;
  static const f64 COMPLETION_AT_GOAL = 100.0;
  static const f64 COMPLETION_WEIGHT = 0.009f;
  static const f64 PLAYER_ID_WEIGHT = 0.00008f;

  s32 playerCount = getPlayerCount();
  f64 scores[12] = {0.0};
  u8 playerIds[12] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
  Time times[12];
  f32 unused[3] = {0.0f};

  for (u8 i = 0; i < playerCount; i++) {
    times[i].setIsValid(false);
    if (RaceManager::spInstance->players[i]->hasFinished()) {
      Time time;
      time = *RaceManager::spInstance->players[i]->raceFinishTime;
      times[i] = time;
    }
  }

  for (u8 i = 0; i < playerCount; i++) {
    RaceManagerPlayer* player = raceManager->players[i];
    s32 rank = player->position - 1;
    if (RaceManager::spInstance->players[i]->hasFinished()) {
      u32 milliseconds =
          (times[i].mMinutes * 60 + times[i].mSeconds) * 1000 + times[i].mMilliseconds;
      f64 timeScore = 6000099.0 - milliseconds;
      f64 completionScore = (COMPLETION_LIMIT - COMPLETION_AT_GOAL) * COMPLETION_WEIGHT;
      // Two players with the same time must not get the same score.
      f64 idScore = PLAYER_ID_WEIGHT * i;
      scores[rank] = idScore + (timeScore + completionScore);
    } else if (RaceManager::spInstance->players[i]->isDisconnected() ||
               (player->flags & DISCONNECTING)) {
      scores[rank] = -1.0f * (i + 1);
    } else {
      scores[rank] = player->raceCompletion;
    }
    playerIds[rank] = i;
  }

  // The highest score comes first.
  for (s32 i = 1; i < playerCount; i++) {
    s32 j = i;
    f64 score = scores[i];
    u8 playerId = playerIds[i];
    while (j > 0 && scores[j - 1] < score) {
      scores[j] = scores[j - 1];
      playerIds[j] = playerIds[j - 1];
      j--;
    }
    scores[j] = score;
    playerIds[j] = playerId;
  }

  for (u8 i = 0; i < playerCount; i++) {
    u8 position = i + 1;
    raceManager->getPlayer(playerIds[i])->position = position;
    raceManager->player_id_in_each_position[(u8)(i + 1) - 1] = playerIds[i];
  }
}

bool RaceModeOnlineVs::canEndRace() {
  if (!CourseMap::instance()->hasCheckPoints()) {
    return false;
  }
  if (!Net::NetManager::getInstance()->hasFoundMatch()) {
    return true;
  }
  if (!RaceManager::spInstance->isAtLeastStage(RACE)) {
    return false;
  }

  s32 racingCount = 0;
  for (u8 i = 0; i < getPlayerCount(); i++) {
    RaceManagerPlayer* player = RaceManager::spInstance->players[i];
    if (!player->hasFinished() && !player->isDisconnected()) {
      racingCount++;
      if (racingCount > 1) {
        return false;
      }
    }
  }
  return true;
}

bool RaceModeOnlineVs::tryEndRace(u32 doneCount, u32 playerCount) {
  if (doneCount < playerCount) {
    endRace();
  }
  return doneCount >= playerCount;
}

void RaceModeOnlineVs::endRace() {
  for (u8 i = 0; i < getPlayerCount(); i++) {
    if (!RaceManager::spInstance->players[i]->hasFinished() &&
        RaceConfig::spInstance->mRaceScenario.getPlayerType(i) ==
            RaceConfig::Player::TYPE_REAL_LOCAL) {
      raceManager->players[i]->endRaceEarly(2, true);
    }
  }
}

} // namespace System
