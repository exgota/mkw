#pragma once

#include <rk_types.h>

// The virtual functions of the game modes were first described by Pulsar (MIT license, Copyright
// (c) 2023 MelgMKW, GameModeData.hpp) and mkw-sp (RaceMode.hh).

namespace System {
class RaceManager;
class MapdataJugemPoint;

//! The rules of one kind of race: how it is ranked, when it ends and where Lakitu puts you back.
class RaceMode {
public:
  RaceMode() {}
  RaceMode(RaceManager* raceManager_) : raceManager(raceManager_) {}

#ifdef __MWERKS__
  // Never defined, so that no file emits the virtual table of this class. The game has none.
  virtual bool canEndRace();
#else
  virtual bool canEndRace() = 0;
#endif
  //! Finishes the race for everybody who is still driving.
  virtual void endRace(); // 80535de8
  virtual void calc();    // 80535e84
  //! Ranks the players.
  virtual void calcPosition();                             // 805336d8
  virtual MapdataJugemPoint* getJugemPoint(u8 playerId);   // 80535ef4
  virtual void init();
  virtual void vf20(); // 80533be8
  //! Called when a player has left.
  //! @return Whether the race is over.
  virtual bool tryEndRace(u32 doneCount, u32 playerCount); // 80533c34
  virtual void vf28();                                     // 805371a4

  RaceManager* raceManager;
};
static_assert(sizeof(RaceMode) == 0x8);

class KrtFile;

class RaceModeTimeAttack : public RaceMode {
public:
  RaceModeTimeAttack(RaceManager* raceManager_) { raceManager = raceManager_; }

  bool canEndRace() override;
};

class RaceModeGrandPrix : public RaceMode {
public:
  RaceModeGrandPrix(RaceManager* raceManager_);

  bool canEndRace() override;
  void calc() override;

  KrtFile* krtFile[1];
};

//! A race with items against others. Everybody has to reach the goal.
class RaceModeVs : public RaceMode {
public:
  RaceModeVs(RaceManager* raceManager_) : RaceMode(raceManager_) {}

  bool canEndRace() override;
};

//! A mission or a competition: collects points, and the points decide the rank.
class RaceModeMission : public RaceMode {
public:
  enum State {
    STATE_RUNNING,
    STATE_CLEARED,
    STATE_FAILED,
  };

  RaceModeMission(RaceManager* raceManager_) : RaceMode(raceManager_) { mScore = 0; }

  bool canEndRace() override;
  void calc() override;
  void init() override {
    mScore = 0;
    mState = STATE_RUNNING;
  }
  //! Called once the time is up.
  virtual void endByTimeUp();
  //! Ends the mission as soon as its goal is reached.
  virtual void checkGoal();
  //! Turns the points into a rank.
  virtual void decideResult();
  //! @return Whether this map object counts for the mission.
  virtual bool isTargetObject(s32 objectId) { return true; }

  //! Clears the mission with the rank for this score, or fails it.
  void decideRank(s32 score);

  s32 mScore;
  s32 mState;
  s32 mRank; //!< 0 is the best one, three stars.
};
}
