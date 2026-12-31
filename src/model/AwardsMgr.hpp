#pragma once

// Class layout adapted from Pulsar (GameSource/MarioKartWii/3D/Model/Awards.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include "model/ModelDirector.hpp"
#include "system/RaceConfig.hpp"

#include <egg/core/eggDisposer.hpp>
#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>

#include <rk_types.h>

class MiiHeadsModel;
class ShadowModelDirector;

//! @brief The stand and the players of the award ceremony.
class AwardsMgr {
public:
  enum { PLAYER_COUNT = 12, CHARACTER_COUNT = 42, SLOT_NONE = CHARACTER_COUNT };
  enum { STAND_COUNT = 4, VARIANT_COUNT = 2 };

  enum Mode {
    MODE_SOLO,       ///< The first three players on the stand
    MODE_TEAM_SMALL, ///< A team of one or two
    MODE_TEAM_3,     ///< A team of three
    MODE_TEAM_LARGE, ///< A team of four to six
  };

  static AwardsMgr* sInstance;

  static AwardsMgr* createInstance();
  static void destroyInstance();

  AwardsMgr();
  ~AwardsMgr();

  void init();
  void loadStand();
  void loadPlayers(System::RaceConfig::Scenario* scenario, s32* slots);
  void startAnimations();
  void playAnimation(ModelDirector* model, u32 idx);
  void calc();
  void setParams(bool isTeam, s32 playerCount, s32 humanCount, s32 winnerCount);
  void setVariant(s32 slot);
  void setPlayers(const s32* winners, const s32* losers);
  void place(bool startsAnimations);
  void placeSoloWinners();
  void placeSmallTeam();
  void placeTeamOf3();
  void placeLargeTeam();
  void placeLosers();

private:
  /// A file that starts empty. It uses the constructor with the alignment check.
  struct StandFile : public nw4r::g3d::ResFile {
    StandFile() : nw4r::g3d::ResFile(nullptr) {}
  };

  /// The first of the three animations of a winner
  u32 getWinnerAnimation() const {
    u32 idx = 3;
    if (mMode == MODE_SOLO) {
      idx = 0;
    }
    return idx;
  }

  EGG::TDisposer<AwardsMgr> mDisposer;                            // 0x000
  StandFile mStandFiles[STAND_COUNT];                             // 0x010
  ModelDirector* mStands[STAND_COUNT];                            // 0x020, by Mode
  bool mHasFile[CHARACTER_COUNT][VARIANT_COUNT];                  // 0x030
  ModelDirector* mModels[CHARACTER_COUNT][VARIANT_COUNT];         // 0x084
  ShadowModelDirector* mShadows[CHARACTER_COUNT][VARIANT_COUNT];  // 0x1d4
  MiiHeadsModel* mMiiHeads[CHARACTER_COUNT][VARIANT_COUNT];       // 0x324
  u8 mVariants[CHARACTER_COUNT];                                  // 0x474, set for bike riders with another suit
  s32 mWinners[PLAYER_COUNT];                                     // 0x4a0
  s32 mLosers[PLAYER_COUNT];                                      // 0x4d0, sorted by weight
  s32 mLosersByPosition[PLAYER_COUNT];                            // 0x500
  s32 mMode;                                                      // 0x530
  s32 mPlayerCount;                                               // 0x534
  s32 mHumanCount;                                                // 0x538
  s32 mWinnerCount;                                               // 0x53c
};
static_assert(sizeof(AwardsMgr) == 0x540);
