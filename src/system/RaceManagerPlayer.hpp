#pragma once

#include <rk_types.h>

#include <decomp.h>

#include "KPadDirector.hpp"
#include "GhostFile.hpp"
#include "RaceConfig.hpp"
#include "util/Random.hpp"

// RaceManager.cpp has to see these classes before the ones in RaceMode.hpp: the virtual tables are
// laid out in the opposite order of the class definitions.

namespace System {
// TODO: Maybe defines/bitfield and not enum?
enum RaceManagerPlayerFlags {
  IN_RACE=1,
  FINISHED=2,
  DRIVING_WRONG_WAY=4,
  DISCONNECTED=16,
  //! The connection was lost, but the race does not know yet.
  DISCONNECTING=32,
  COMING_LAST_ANIMATION=64
};

struct KmgFileRaw {
  char magic[4]; /* RKMG in ASCII */
  u32 fileSize; /* in bytes */
  s32 field2_0x8;
  void* coinRunnersOff; /* relative to 0x10 */
  s16 balloonBattleTimeLimits[10][11];
  u16 field5_0xec[10][11];
  s16 enemyHitScore;
  s16 enemyDefeatScore;
  s16 allBalloonLossScore;
  s16 hitByEnemyScore;
  s16 teammateHitScore;
  s16 hitByTeammateScore;
  s16 balloonFirstWait; //!< Seconds until a player without balloons gets new ones
  s16 balloonExtraWait; //!< Added each time
  s16 balloonMaxWait;
  s16 field15_0x1da;
  s16 coinRunnersTimeLimits[10][11];
  s16 field17_0x2b8[10][11];
  s16 startCoinCounts[10][11];
  s16 maxCoinCounts[10][11];
  s16 coinGroupSizes[10][11];
  s16 minAvailableCoinCounts[10][11];
  unk8 unk[0x70a-0x704];
  s16 coinFirstWait; //!< Seconds that a player has to wait
  s16 coinExtraWait; //!< Added each time
  s16 coinMaxWait;
  unk8 _710[0x712-0x710];
  s16 fallOffCoinLoss;
  s16 hitCoinLoss;
  s16 coinLossPercent; /* ?? Copied from wiki */
};
static_assert(sizeof(KmgFileRaw) == 0x718);

class KmgFile {
public:
  KmgFile(void* file) { fromRaw(file); }
  void fromRaw(void* file);
  virtual ~KmgFile();
  s16 getBattleCourseId(CourseId courseId);

  s16 getMaxCoinCount(CourseId courseId, u8 playerCount) {
    s16 idx = getBattleCourseId(courseId);
    return data->maxCoinCounts[idx][playerCount - 2];
  }
  s16 getStartCoinCount(CourseId courseId, u8 playerCount) {
    s16 idx = getBattleCourseId(courseId);
    return data->startCoinCounts[idx][playerCount - 2];
  }
  s16 getMinAvailableCoinCount(CourseId courseId, u8 playerCount) {
    s16 idx = getBattleCourseId(courseId);
    return data->minAvailableCoinCounts[idx][playerCount - 2];
  }
  s16 getCoinGroupSize(CourseId courseId, u8 playerCount) {
    s16 idx = getBattleCourseId(courseId);
    return data->coinGroupSizes[idx][playerCount - 2];
  }

  KmgFileRaw* data;
};
static_assert(sizeof(KmgFile) == 0x8);

// Maybe its own header file
class TimerManagerBase {
public:
  TimerManagerBase() { reset(); }
  virtual ~TimerManagerBase();
  virtual void reset();
  virtual void update();
  //! @return The time since the start of the race
  const Time& getTime() const { return timer1; }
  bool isTimeUp() const { return hasOverflowed; }

  Time timer1;
  Time timer2;
  Time timer3;
  Util::Random random;
  bool hasOverflowed; //!< The clock has gone past raceDurationMillis.
  bool raceHasStarted;
  bool timerIsReversed;
  u32 raceDurationMillis;
};
static_assert(sizeof(TimerManagerBase) == 0x48);

class TimerManager : public TimerManagerBase {
public:
  TimerManager() : TimerManagerBase() {}
  virtual void reset() override;
  virtual void update() override;
  inline void setLimit(u16 minutes, u8 seconds) {
    this->timer3.set2(minutes, seconds, 0, true);
    this->timerIsReversed = true;
    this->timer2.set2(minutes, seconds, 0, true);
    this->raceDurationMillis = (seconds+60*minutes)*1000;
  }

  u32 frameCounter;
};
static_assert(sizeof(TimerManager) == 0x50);

/** 
 * currentBit is a 1 that rotates arounds the region defined by mask every frame. Could be slipstream related?
 * Overall a weird timer which rotates a single bit around a u32
 * */
class MovingMask {
public:
    int mask;
    int currentBit;
};

class RaceManagerPlayer {
public:
  RaceManagerPlayer(u8 idx, u8 lapCount);
  void updateGpRankScore();
  void getLapSplit(u8 lap, Time* split) const;
  virtual ~RaceManagerPlayer();
  bool hasFinished() const { return (flags & FINISHED) != 0; }
  bool isDisconnected() const { return (flags & DISCONNECTED) != 0; }
  bool isComingLast() const { return (flags & COMING_LAST_ANIMATION) != 0; }
  s8 getPosition() const { return position; }
  u16 getBattleScore() { return battleScore; }
  //! @param time The race time of the player
  //! @param isEarly Whether the player was stopped before the goal
  //! @param reason Why the race ended for the player
  void endRace(const Time& time, bool isEarly, u32 reason);
  //! Stops a player who is still driving.
  //! @param estimateTime Whether to work out the time the player would have needed, instead of
  //!                     using the current one
  void endRaceEarly(u32 reason, bool estimateTime);

  unk32 field_0x4;
  s8 idx;
  u16 checkpointId;
  float raceCompletion;
  float raceCompletionMax;
  float checkpointFactor;
  float checkpointStartLapCompletion;
  float lapCompletion;
  s8 position;
  s8 respawn;
  u16 battleScore;
  s16 currentLap;
  u8 maxLap;
  s8 currentKcp;
  s8 maxKcp;
  u32 frameCounter;
  u32 framesInFirstPlace;
  s32 unk34;
  RaceManagerPlayerFlags flags;
  Time* lapFinishTimes;
  Time* raceFinishTime;
  u32 somethingRaceEndMessageOnline;
  KPadPlayer* kpadPlayer;
  unk8 unk_4c_50[0x50-0x4c];
  u16 playersAheadFlags;
  s8 field36_0x52;
  s8 finishingPosition;
};
static_assert(sizeof(RaceManagerPlayer) == 0x54);
} // namespace System
