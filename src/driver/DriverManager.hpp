#pragma once

#include <egg/core/eggDisposer.hpp>
#include <egg/math/eggVector.hpp>

#include "kart/KartObjectProxy.hpp"
#include "system/GhostFile.hpp"

namespace Item {
class ItemObj;
}

// Drawn driver of one kart.
class Driver : public Kart::KartObjectProxy {
public:
  enum LookState { LOOK_STATE_NONE = 0, LOOK_STATE_POINT = 2 };

  void throwObj(Item::ItemObj* obj);

  void setLookAtPos(const Vec& pos) {
    if (mLookAtState == LOOK_STATE_POINT) {
      mLookAtPos.x = pos.x;
      mLookAtPos.y = pos.y;
      mLookAtPos.z = pos.z;
    }
  }
  void startLookAt(const Vec& pos) {
    if (mLookAtState == LOOK_STATE_NONE || mLookAtState == LOOK_STATE_POINT) {
      mLookAtBlend = 0.7f;
      mLookAtState = LOOK_STATE_POINT;
    }
    setLookAtPos(pos);
  }
  void stopLookAt() {
    if (mLookAtState == LOOK_STATE_POINT) {
      mLookAtState = LOOK_STATE_NONE;
    }
  }
  bool isLookAtActive() const { return mLookAtState != LOOK_STATE_NONE ? mLookAtActive : false; }

  u8 _00c[0x2a8 - 0x00c];
  Vec mLookAtPos;            // 0x2a8
  bool mLookAtActive;        // 0x2b4
  f32 mLookAtBlend;          // 0x2b8
  s32 mLookAtState;          // 0x2bc
  u8 _2c0[0x6dc - 0x2c0];
  s32 mThrowTimer;           // 0x6dc
  Item::ItemObj* mThrownObj; // 0x6e0
};

class DriverManager {
public:
  enum { DRIVER_COUNT = 12, RECORD_COUNT = 5 };

  // How well a player did. It selects the animations and voices after the race.
  enum Result { RESULT_WIN, RESULT_GOOD, RESULT_LOSS, RESULT_DRAW, RESULT_NONE };

  // Winning team of a battle, after the values of System::BattleTeam
  enum { TEAM_DRAW = 2, TEAM_UNKNOWN = 3 };

  static void destroyInstance() {
    if (spInstance != nullptr) {
      DriverManager* instance = spInstance;
      spInstance = nullptr;
      delete instance;
    }
  }

  DriverManager();
  ~DriverManager();

  Driver* getDriver(u8 playerIdx) { return mDrivers[playerIdx]; }

  // How well the player did, computed once
  s32 getResult(u32 playerIdx);

  // The driver looks at the point for some frames if it has not looked at anything for minIdle frames.
  // The point is not copied, it has to stay valid.
  bool lookAt(const EGG::Vector3f& pos, s32 playerIdx, s32 frames, s32 minIdle);

  // True during the throw animation until the given number of frames is left. Without an object,
  // any object counts.
  static bool isThrowing(u8 playerIdx, const Item::ItemObj* obj, s32 framesLeft = 0) {
    const Driver* driver = spInstance->mDrivers[playerIdx];
    return driver->mThrowTimer > framesLeft && (!obj || obj == driver->mThrownObj);
  }

  static DriverManager* spInstance;

  EGG::TDisposer<DriverManager> mDisposer;           // 0x000
  Driver* mDrivers[DRIVER_COUNT];                    // 0x010
  EGG::Vector3f mLookAtPositions[DRIVER_COUNT];      // 0x040, copies of points that do not stay valid
  const EGG::Vector3f* mLookAtTargets[DRIVER_COUNT]; // 0x0d0
  s32 mIdleTimers[DRIVER_COUNT];                     // 0x100
  s32 mLookAtTimers[DRIVER_COUNT];                   // 0x130
  bool mIsAwards;                                    // 0x160
  u8 mPositions[DRIVER_COUNT];                       // 0x161, in the race, until a player has finished
  u32 mWinningTeam;                                  // 0x170
  u16 mBestScore;                                    // 0x174, in the winning team
  s32 mResults[DRIVER_COUNT];                        // 0x178
  bool mHasRecord[RECORD_COUNT];                     // 0x1a8
  System::Time mRecords[RECORD_COUNT];               // 0x1b0, of the current license on this course
  u8 mFocusedPlayer;                                 // 0x1ec
};
static_assert(sizeof(DriverManager) == 0x1f0);
