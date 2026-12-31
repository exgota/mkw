#pragma once

#include "item/ItemObjBreak.hpp"

namespace Item {

class ItemObjPow : public ItemObjBreak {
public:
  static ItemObj** create(s32 count);
  virtual void loadModel();

  static ItemObjParam sParam;
};
static_assert(sizeof(ItemObjPow) == 0x1a0);

// The block that shows up in front of the camera of a player, once for each of the three shakes.
class PowBlock {
public:
  enum { SCREEN_COUNT = 4 };

  explicit PowBlock(s32 screenIdx);
  void remove();
  void init();
  void playFirst(s32 playerIdx, bool isUser);
  void playSecond(s32 playerIdx, bool isUser);
  void playThird(s32 playerIdx, bool isUser);
  void calc();
  void initColor();

private:
  void reset() {
    mPlayerIdx = 12;
    mIsUser = false;
  }

  ModelDirector* mModel; // 0x00
  s32 mScreenIdx;        // 0x04
  s32 mPlayerIdx;        // 0x08
  bool mIsUser;          // 0x0c
};
static_assert(sizeof(PowBlock) == 0x10);

// Runs the POW block that hits all players ahead.
class PowManager {
public:
  PowManager();

  static void createInstance();
  static void vf_807b1c74();
  static void destroyInstance();
  static void init();

  void vf_807b1db0();
  void calc();
  void start(u8 playerIdx);
  void removeAll();
  void reset();
  void initColors();

  static bool isActive();
  // Frames until the last shake
  static s32 getTimeLeft();
  static u8 getPlayerIdx();

  static PowManager* spInstance;

private:
  // The block shakes three times.
  enum Shake {
    SHAKE_FIRST = 1,
    SHAKE_SECOND,
    SHAKE_THIRD,
  };

  void showBlocks(s32 shake);
  void shakePlayers(s32 shake);

  s32 mTimer;                                // 0x00
  s32 mScreenCount;                          // 0x04
  u8 mPlayerIdx;                             // 0x08, who used the item
  u8 mIsTarget[12];                          // 0x09
  bool mIsHitCounted;                        // 0x15
  PowBlock* mBlocks[PowBlock::SCREEN_COUNT]; // 0x18
};
static_assert(sizeof(PowManager) == 0x28);

} // namespace Item
