// Adapted from Kinoko (MIT): source/game/field/Rail.hh & source/game/field/RailInterpolator.hh
#pragma once

#include "Rail.hpp"

namespace Field {

struct RailLineTransition {
  RailLineTransition() {}
  ~RailLineTransition() {}

  f32 mLength;        // 0x00
  f32 mLengthInv;     // 0x04
  EGG::Vector3f mDir; // 0x08
};

class RailLine : public Rail {
public:
  RailLine(s16 idx, const System::MapdataPointInfo* info);
  RailLine(s16 idx, const EGG::Vector3f* points, s32 count, s32 type,
           bool isOscillating, f32 tension);
  virtual ~RailLine();

  virtual f32 getPathLength() const { return mPathLength; }
  virtual RailLineTransition* getLinearTransitions() const { return mTransitions; }
  virtual RailSplineTransition* getSplineTransitions() const { return nullptr; }
  virtual s32 getEstimatorSampleCount() const { return 0; }
  virtual f32 getEstimatorStep() const { return 0.0f; }
  virtual f32* getPathPercentages() const { return nullptr; }
  virtual void updateTransitions() {}
  virtual void updateLastTransition() {}

private:
  u16 _28;                          // 0x28
  u16 mTransitionCount;             // 0x2a
  RailLineTransition* mTransitions; // 0x2c
  f32 mPathLength;                  // 0x30
};

class RailLinearInterpolator : public RailInterpolator {
public:
  RailLinearInterpolator(f32 speed, s16 railIdx);
  virtual ~RailLinearInterpolator() {}

  virtual void refreshRail();
  virtual void init(s32 idx, f32 t);
  virtual Status calc();
  virtual void setSpeed(f32 speed);
  virtual f32 getCurrSpeed() const { return mCurrSpeed; }
  virtual void evalPositionAndTangentBehind(f32 dist, EGG::Vector3f& currPos,
                                            EGG::Vector3f& curTangentDir) const;
  virtual void getPathLocation(f32 dist, u16& idx, f32& t) const;
  virtual f32 getCurrSegmentLength() const;

  void lerp(f32 t, s32 currIdx, s32 nextIdx, EGG::Vector3f& out) const;
  bool isSegmentFinished() const;
  void calcNextSegment();
  bool hasReachedEndOfRail() const;
  void calcDirectionChange();
  f32 getCurrDist() const;

private:
  EGG::Vector3f mCurrVel;           // 0x4c
  RailLineTransition* mTransitions; // 0x58
};

} // namespace Field
