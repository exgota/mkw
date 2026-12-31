// Adapted from Kinoko (MIT): source/game/field/Rail.hh & source/game/field/RailInterpolator.hh
#pragma once

#include "Rail.hpp"

namespace Field {

struct RailSplineTransition {
  RailSplineTransition() {}
  ~RailSplineTransition() {}

  EGG::Vector3f mP0; // 0x00
  EGG::Vector3f mP1; // 0x0c
  EGG::Vector3f mP2; // 0x18
  EGG::Vector3f mP3; // 0x24
  f32 mLength;       // 0x30
  f32 mLengthInv;    // 0x34
};

class RailSpline : public Rail {
public:
  RailSpline(s16 idx, const System::MapdataPointInfo* info);
  RailSpline(s16 idx, const EGG::Vector3f* points, s32 count, s32 type,
             bool isOscillating, f32 tension);
  virtual ~RailSpline();

  virtual f32 getPathLength() const { return mPathLength; }
  virtual RailLineTransition* getLinearTransitions() const { return nullptr; }
  virtual RailSplineTransition* getSplineTransitions() const { return mTransitions; }
  virtual s32 getEstimatorSampleCount() const { return mEstimatorSampleCount; }
  virtual f32 getEstimatorStep() const { return mEstimatorStep; }
  virtual f32* getPathPercentages() const { return mPathPercentages; }
  virtual void updateTransitions();
  virtual void updateLastTransition();

private:
  void invalidateTransitions(bool lastOnly);
  void calcCubicBezierControlPoints(const EGG::Vector3f& p0, const EGG::Vector3f& p1,
                                    const EGG::Vector3f& p2, const EGG::Vector3f& p3,
                                    s32 count, RailSplineTransition& transition);
  EGG::Vector3f calcCubicBezierP1(EGG::Vector3f p0, EGG::Vector3f p1, EGG::Vector3f p2) const __attribute__((never_inline));
  EGG::Vector3f calcCubicBezierP2(EGG::Vector3f p0, EGG::Vector3f p1, EGG::Vector3f p2) const __attribute__((never_inline));
  f32 estimateLength(const RailSplineTransition& transition, s32 count);
  EGG::Vector3f cubicBezier(f32 t, const RailSplineTransition& transition) const __attribute__((never_inline));

  u16 _28;                            // 0x28
  u16 mTransitionCount;               // 0x2a
  RailSplineTransition* mTransitions; // 0x2c
  s32 mEstimatorSampleCount;          // 0x30
  f32 mEstimatorStep;                 // 0x34
  f32* mPathPercentages;              // 0x38
  s32 mPathPercentageCount;           // 0x3c
  f32 mPathLength;                    // 0x40
  bool mHasAllocatedPercentages;      // 0x44
};

class RailSmoothInterpolator : public RailInterpolator {
public:
  RailSmoothInterpolator(f32 speed, s16 railIdx);
  virtual ~RailSmoothInterpolator() {}

  virtual void refreshRail();
  virtual void init(s32 idx, f32 t);
  virtual Status calc();
  virtual void setSpeed(f32 speed);
  virtual f32 getCurrSpeed() const { return mVelocity; }
  virtual void evalPositionAndTangentBehind(f32 dist, EGG::Vector3f& currPos,
                                            EGG::Vector3f& curTangentDir) const;
  virtual void getPathLocation(f32 dist, u16& idx, f32& t) const;
  virtual f32 getCurrSegmentLength() const;

  f32 unused_1DED24(f32 t) const;
  f32 calcT(f32 t) const;
  void calcCubicBezier(f32 t, s32 currIdx, s32 nextIdx, EGG::Vector3f& pos,
                       EGG::Vector3f& dir) const __attribute__((never_inline));
  EGG::Vector3f calcCubicBezierPos(f32 t, const RailSplineTransition& trans) const __attribute__((never_inline));
  EGG::Vector3f calcCubicBezierTangentDir(f32 t, const RailSplineTransition& trans) const;
  bool isSegmentFinished() const;
  void calcNextSegment();
  bool hasReachedEndOfRail() const;
  void calcDirectionChange();
  f32 getCurrDist() const;

private:
  RailSplineTransition* mTransitions; // 0x4c
  s32 mEstimatorSampleCount;          // 0x50
  f32 mEstimatorStep;                 // 0x54
  f32* mPathPercentages;              // 0x58
  EGG::Vector3f mPrevPos;             // 0x5c
  f32 mVelocity;                      // 0x68
};

} // namespace Field
