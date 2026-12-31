#pragma once

#include <egg/core/eggDisposer.hpp>
#include <nw4r/g3d/g3d_resanm.hpp>

#include "camera/AutoCameraMover.hpp"

namespace nw4r {
namespace g3d {

struct ResAnmScnInfoData {
  u16 numFrame; // 0x00
};

struct ResAnmScnData {
  ResBlockHeaderData header; // 0x00
  u8 _08[0x34 - 0x08];
  ResAnmScnInfoData info;    // 0x34
};

class ResAnmScn : public ResCommon<ResAnmScnData> {
public:
  explicit ResAnmScn(void* data = nullptr) : ResCommon<ResAnmScnData>(data) {
    if ((u32)data & 0x3) {
      Panic("g3d_resanmscn_ac.h", 0x28, "NW4R:Failed assertion !((u32)p & 0x3)");
    }
  }

  static const char* className() { return "ResAnmScn"; }

  const ResAnmScnData& ref() const {
    if (!IsValid()) {
      const char* function = functionName();
      Panic("g3d_resanmscn_ac.h", 0x28, "%s::%s: Object not valid.", className(), function);
    }
    return *ptr();
  }
  // Declared after ref() because this order decides where the texts end up in .data.
  static const char* functionName() { return "ref"; }

  int GetNumFrame() const { return ref().info.numFrame; }
};

} // namespace g3d
} // namespace nw4r

//! Follows the winner, then plays the animations of the award ceremony.
class AutoCameraMoverAwardWin : public AutoCameraMoverRace {
public:
  AutoCameraMoverAwardWin(RaceCamera* camera);
  ~AutoCameraMoverAwardWin() override {}
  void init() override;
  void calc() override;

private:
  u8 mAnimationIdx;    // 0x200
  bool mIsRunFinished; // 0x201
};
static_assert(sizeof(AutoCameraMoverAwardWin) == 0x204);

//! The camera for players who did not win a trophy
class AutoCameraMoverAwardLoss : public AutoCameraMoverRace {
public:
  AutoCameraMoverAwardLoss(RaceCamera* camera);
  ~AutoCameraMoverAwardLoss() override {}
  void init() override;
  void calc() override;
};
static_assert(sizeof(AutoCameraMoverAwardLoss) == 0x200);

//! Plays the camera animations of the winning run and of the award ceremony.
class RKAwardDemoCamera {
public:
  static RKAwardDemoCamera* spInstance;

  static RKAwardDemoCamera* createInstance();
  static void destroyInstance();

  RKAwardDemoCamera();
  ~RKAwardDemoCamera();

  void load(bool isWin);
  void loadWin();
  void loadLoss();
  void calc(bool isPaused);
  void calcWin(bool isPaused);
  void calcLoss();
  void showPlayers();
  bool isEnding() const;

  bool isPlaying() const { return mAnimation != nullptr; }
  bool isFinished() const { return mIsFinished; }
  void setStarted(bool isStarted) { mIsStarted = isStarted; }

  void play(u8 idx) {
    mIdx = idx;
    mAnimation = &mAnimations[idx];
    mFrame = 0.0f;
    mIsFinished = false;
    showPlayers();
  }

private:
  enum { ANIMATION_COUNT = 3 };

  bool clampFrame();

  EGG::TDisposer<RKAwardDemoCamera> mDisposer; // 0x00
  nw4r::g3d::ResAnmScn mAnimations[ANIMATION_COUNT]; // 0x10
  nw4r::g3d::ResAnmScn* mAnimation;                  // 0x1c
  f32 mFrame;                                        // 0x20
  bool mIsFinished;                                  // 0x24
  bool mIsStarted;                                   // 0x25
  bool mIsWin;                                       // 0x26
  s32 mIdx;                                          // 0x28
};
static_assert(sizeof(RKAwardDemoCamera) == 0x2c);
