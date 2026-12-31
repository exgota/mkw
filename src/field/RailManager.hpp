// Adapted from Kinoko (MIT): source/game/field/RailManager.hh
#pragma once

#include "Rail.hpp"

namespace Field {

class RailManager {
public:
  static void createInstance();
  static void destroyInstance();

  RailManager();
  virtual ~RailManager();

  void createPaths();
  s16 addRail(const EGG::Vector3f* points, s32 count, s32 type,
              bool isOscillating, f32 tension);
  void setRailPoints(s32 railIdx, const EGG::Vector3f* points, u16 count, f32 tension);
  void setRailLastPoint(s32 railIdx, const EGG::Vector3f& pos, f32 tension);
  Rail* getRail(s32 idx) const;
  RailInterpolator* getRailInterpolator(s32 railIdx, s32 playerIdx) const;
  void calc();
  s16 getInterpolatorIdx(s32 railIdx, s32 playerIdx) const;

  static RailManager* sInstance;

private:
  Rail** mRails;                    // 0x04
  RailInterpolator** mInterpolators; // 0x08
  s16 mMaxRailCount;                // 0x0c
  s16 mMaxInterpolatorCount;        // 0x0e
  u8 mExtraCapacity;                // 0x10
  s16 mRailCount;                   // 0x12
  s16 mInterpolatorCount;           // 0x14
  bool mIsLiveView;                 // 0x16
  u8 mPlayerCount;                  // 0x17
};

} // namespace Field
