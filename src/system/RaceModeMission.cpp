#include "RaceMode.hpp"

#include "CourseMap.hpp"
#include "RaceConfig.hpp"
#include "RaceManager.hpp"

namespace System {

//! A mission that is about collecting points
class RaceModeScoreMission : public RaceModeMission {
public:
  RaceModeScoreMission(RaceManager* raceManager_) : RaceModeMission(raceManager_) {}

  void checkGoal() override;
  void decideResult() override;
  virtual ~RaceModeScoreMission() {}
};

//! A mission that only counts one kind of map object
class RaceModeObjectMission : public RaceModeScoreMission {
public:
  RaceModeObjectMission(RaceManager* raceManager_) : RaceModeScoreMission(raceManager_) {}

  bool isTargetObject(s32 objectId) override;
};

//! A mission that is about finishing the laps
class RaceModeLapMission : public RaceModeMission {
public:
  RaceModeLapMission(RaceManager* raceManager_) : RaceModeMission(raceManager_) {}

  bool canEndRace() override;
  void checkGoal() override;
  virtual ~RaceModeLapMission() {}
};

RaceMode* RaceManager::createCompetitionMode() {
  switch (RaceConfig::spInstance->mRaceScenario.mCompetitionSettings.objective) {
  case OBJECTIVE_MINITURBO:
  case OBJECTIVE_DRIFT:
  case OBJECTIVE_ITEMBOX:
  case OBJECTIVE_ENEMYDOWN01:
  case OBJECTIVE_ENEMYDOWN02:
  case OBJECTIVE_COINGET01:
  case OBJECTIVE_ITEMHIT:
  case OBJECTIVE_WHEELIE:
  case OBJECTIVE_SLIPSTREAM:
    return new RaceModeScoreMission(this);
  case OBJECTIVE_LAPRUN01:
  case OBJECTIVE_LAPRUN02:
    return new RaceModeLapMission(this);
  case OBJECTIVE_ENEMYDOWN03:
  case OBJECTIVE_TOGATE01:
  case OBJECTIVE_ROCKETSTART:
  default:
    return new RaceModeMission(this);
  }
}

static const char MINI_TURBO_OBJECTIVE_NAME[] = "MiniTurbo";
static const char LAP_RUN_01_OBJECTIVE_NAME[] = "LapRun01";
static const char LAP_RUN_02_OBJECTIVE_NAME[] = "LapRun02";
static const char DRIFT_OBJECTIVE_NAME[] = "Drift";
static const char ITEM_BOX_OBJECTIVE_NAME[] = "ItemBox";
static const char ENEMY_DOWN_01_OBJECTIVE_NAME[] = "EnemyDown01";
static const char ENEMY_DOWN_02_OBJECTIVE_NAME[] = "EnemyDown02";
static const char ENEMY_DOWN_03_OBJECTIVE_NAME[] = "EnemyDown03";
static const char COIN_GET_01_OBJECTIVE_NAME[] = "CoinGet01";
static const char TO_GATE_01_OBJECTIVE_NAME[] = "ToGate01";
static const char ROCKET_START_OBJECTIVE_NAME[] = "RocketStart";
static const char ITEM_HIT_OBJECTIVE_NAME[] = "ItemHit";
static const char WHEELIE_OBJECTIVE_NAME[] = "Wheelie";
static const char SLIPSTREAM_OBJECTIVE_NAME[] = "Slipstream";
static const char BALLOON_BATTLE_OBJECTIVE_NAME[] = "BalloonBattle";
static const char COIN_BATTLE_OBJECTIVE_NAME[] = "CoinBattle";
static const char JUMP_HALFPIPE_01_OBJECTIVE_NAME[] = "Jump+Halfpipe01";
static const char JUMP_HALFPIPE_02_OBJECTIVE_NAME[] = "Jump+Halfpipe02";

const char* MISSION_OBJECTIVE_NAMES[] = {
    MINI_TURBO_OBJECTIVE_NAME,
    LAP_RUN_01_OBJECTIVE_NAME,
    LAP_RUN_02_OBJECTIVE_NAME,
    DRIFT_OBJECTIVE_NAME,
    ITEM_BOX_OBJECTIVE_NAME,
    ENEMY_DOWN_01_OBJECTIVE_NAME,
    ENEMY_DOWN_02_OBJECTIVE_NAME,
    ENEMY_DOWN_03_OBJECTIVE_NAME,
    COIN_GET_01_OBJECTIVE_NAME,
    TO_GATE_01_OBJECTIVE_NAME,
    ROCKET_START_OBJECTIVE_NAME,
    ITEM_HIT_OBJECTIVE_NAME,
    WHEELIE_OBJECTIVE_NAME,
    SLIPSTREAM_OBJECTIVE_NAME,
    BALLOON_BATTLE_OBJECTIVE_NAME,
    COIN_BATTLE_OBJECTIVE_NAME,
    JUMP_HALFPIPE_01_OBJECTIVE_NAME,
    JUMP_HALFPIPE_02_OBJECTIVE_NAME,
};

static const char STAR_3_RANK_NAME[] = "Star3";
static const char STAR_2_RANK_NAME[] = "Star2";
static const char STAR_1_RANK_NAME[] = "Star1";
static const char A_RANK_NAME[] = "A";
static const char B_RANK_NAME[] = "B";
static const char C_RANK_NAME[] = "C";
static const char D_RANK_NAME[] = "D";
static const char E_RANK_NAME[] = "E";

const char* MISSION_RANK_NAMES[] = {
    STAR_3_RANK_NAME,
    STAR_2_RANK_NAME,
    STAR_1_RANK_NAME,
    A_RANK_NAME,
    B_RANK_NAME,
    C_RANK_NAME,
    D_RANK_NAME,
    E_RANK_NAME,
};

void RaceModeMission::calc() {
  if (RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
      RaceConfig::Settings::MODE_FLAG_COMPETITION) {
    checkGoal();
  } else if (raceManager->timerManager->isTimeUp()) {
    endByTimeUp();
  } else {
    checkGoal();
  }
}

void RaceModeMission::checkGoal() {}

void RaceModeMission::endByTimeUp() {
  decideResult();
  endRace();
}

void RaceModeMission::decideResult() {}

bool RaceModeMission::canEndRace() { return mState != STATE_RUNNING; }

void RaceModeScoreMission::decideResult() { decideRank(mScore); }

bool RaceModeObjectMission::isTargetObject(s32 objectId) {
  return objectId == RaceConfig::spInstance->mRaceScenario.mCompetitionSettings.minimapObject;
}

void RaceModeMission::decideRank(s32 score) {
  RaceConfig* raceConfig = RaceConfig::spInstance;
  CompetitionSettings settings = raceConfig->mRaceScenario.mCompetitionSettings;
  s32 objective = raceConfig->mRaceScenario.mCompetitionSettings.objective;

  if (score >= (s32)settings.rankScores[4]) {
    raceManager->endMissionInline(objective, 0);
  } else if (score >= (s32)settings.rankScores[3]) {
    raceManager->endMissionInline(objective, 1);
  } else if (score >= (s32)settings.rankScores[2]) {
    raceManager->endMissionInline(objective, 2);
  } else if (score >= (s32)settings.rankScores[1]) {
    raceManager->endMissionInline(objective, 3);
  } else if (score >= (s32)settings.rankScores[0]) {
    raceManager->endMissionInline(objective, 4);
  } else if (score >= (s32)settings.scoreRequired) {
    raceManager->endMissionInline(objective, 5);
  } else {
    raceManager->failMission(objective);
  }
}

void RaceModeScoreMission::checkGoal() {
  if (mScore >= (s32)RaceConfig::spInstance->mRaceScenario.mCompetitionSettings.scoreRequired) {
    decideRank(mScore);
  }
}

void RaceModeLapMission::checkGoal() {
  if (CourseMap::instance()->hasCheckPoints()) {
    calcPosition();
  }
  if (RaceManager::spInstance->players[0]->hasFinished()) {
    raceManager->endMissionInline(
        RaceConfig::spInstance->mRaceScenario.mCompetitionSettings.objective, 0);
  }
}

void RaceManager::endMission(s32 objective, s32 rank) { endMissionInline(objective, rank); }

bool RaceModeLapMission::canEndRace() {
  return RaceManager::spInstance->players[0]->hasFinished();
}

} // namespace System
