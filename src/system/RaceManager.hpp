#pragma once

#include <rk_types.h>

#include <decomp.h>

#include "KPadDirector.hpp"
#include "GhostFile.hpp"
#include "CourseMap.hpp"
#include "RaceConfig.hpp"
#include "ElineControlManager.hpp"
#include "util/Random.hpp"
#include "ResourceManager.hpp"
#include "RaceManagerPlayer.hpp"
#include "RaceMode.hpp"

// TODO: rename to RaceManager::getCountdown once the files that use it by address do.
extern "C" s32 RaceInfo_getCountdown(void*);
extern "C" const void* getPacket__Q26System24RaceModeOnlineCoinBattleFUlPUs(void* raceMode, u8 playerId, u16* size);

namespace System {
enum RaceStage {
  INTRO_CAMERA=0 /* Course preview */,
  COUNTDOWN=1    /* Includes starting pan */,
  RACE=2,
  FINISHED_RACE=3
};

struct KrtFile {
    u32 magic;
    u32 rankTimeDeltaFactor;
    u16 numEntries;
    u16 headerSize;
    u16 entries[32][4];
};

class RaceManager {
public:
  virtual ~RaceManager();
  RaceManager();

  static RaceManager* createInstance();
  static void destroyInstance();
  static RaceManager* spInstance;
  u8 getLapCount();
  // Frames until the race starts
  s32 getCountdown() { return RaceInfo_getCountdown(this); }

  RaceMode* initGamemode(RaceConfig::Settings::GameMode mode);
  RaceMode* createCompetitionMode();
  u16 getBattleTimeLimit();
  KrtFile** getKrtFile();
  RaceManagerPlayer* getPlayer(u8 playerId) { return players[playerId]; }
  void getLapSplit(u8 playerId, u8 lap, Time* split) {
    players[playerId]->getLapSplit(lap, split);
  }
  bool isAtLeastStage(RaceStage minimumStage);
  //! Ends the race for all players if this is the objective of the mission.
  void endMission(s32 objective, s32 rank);
  inline void endMissionInline(s32 objective, s32 rank);
  //! Marks the mission as lost if this is its objective.
  inline void failMission(s32 objective);
  //! Called when a player has lost the connection.
  void disconnectPlayer(u8 playerId); // 80533dd4
  //! Adds one point if this is the objective of the mission.
  void addMissionScore(s32 objective) {
    RaceConfig* raceConfig = RaceConfig::spInstance;
    if (raceConfig->mRaceScenario.mSettings.mGameMode == RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
        raceConfig->mRaceScenario.mCompetitionSettings.objective == objective) {
      ((RaceModeMission*)raceMode)->mScore++;
    }
  }
  //! The last packet of a player in an online coin battle, or null
  const void* getCoinPacket(u8 playerId, u16* size) const {
    const RaceConfig* raceConfig = RaceConfig::spInstance;
    if ((raceConfig->mRaceScenario.mSettings.getGameMode() == RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE ||
         raceConfig->mRaceScenario.mSettings.getGameMode() == RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE) &&
        (s32)raceConfig->mRaceScenario.mSettings.mBattleType == 1) {
      return getPacket__Q26System24RaceModeOnlineCoinBattleFUlPUs(raceMode, playerId, size);
    }
    return nullptr;
  }
  //! Copies the race clock, or 65535 minutes once it has overflowed.
  void getTime(Time* time) const; // 80535ca0

  Util::Random* random1;
  Util::Random* random2;
  RaceManagerPlayer** players;
  RaceMode* raceMode;
  TimerManager* timerManager;
  u8* player_id_in_each_position;
  u8 finished_player_count;
  s8 disconnectedPlayerCount;
  s16 introTimer;
  u32 timer; /* Begins counting when race countdown starts */
  s8 battleKtptStart;
  s8 field12_0x25;
  RaceStage stage;
  bool introWasSkipped;
  bool spectatorMode;
  bool canCountdownStart;
  bool cutSceneMode;
  bool lapCountingIsEnabled;
  MovingMask movingMask;
  KmgFile* kmgFile;
  ElineControlManager* eline_control_manager;
  float dpWaterHeightCheck;
  bool dpDisableLowerRespawns;
};
static_assert(sizeof(RaceManager) == 0x4c);

//! Inline form of endMission().
inline void RaceManager::endMissionInline(s32 objective, s32 rank) {
  if (RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
          RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
      objective == RaceConfig::spInstance->mRaceScenario.mCompetitionSettings.objective) {
    RaceModeMission* mission = (RaceModeMission*)raceMode;
    mission->mRank = rank;
    mission->mState = RaceModeMission::STATE_CLEARED;
    if (objective == OBJECTIVE_LAPRUN01 || objective == OBJECTIVE_LAPRUN02) {
      raceMode->endRace();
    }
    for (u8 i = 0; i < RaceConfig::spInstance->mRaceScenario.mPlayerCount; i++) {
      if (!RaceManager::spInstance->players[i]->hasFinished()) {
        players[i]->endRaceEarly(1, false);
      }
    }
  }
}

inline void RaceManager::failMission(s32 objective) {
  if (RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
          RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
      objective == RaceConfig::spInstance->mRaceScenario.mCompetitionSettings.objective) {
    ((RaceModeMission*)raceMode)->mState = RaceModeMission::STATE_FAILED;
  }
}
}
