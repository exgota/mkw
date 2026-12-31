// Adapted from Kinoko (MIT): source/game/field/Rail.hh & source/game/field/RailInterpolator.hh
#pragma once

#define VEC3_DTOR_INLINE
#include <egg/math/eggMath.hpp>
#include <egg/math/eggVector.hpp>
#include <system/CourseMap.hpp>

extern "C" {
EGG::Vector3f VEC3_fromNeg(const EGG::Vector3f& v);
EGG::Vector3f Vec3_scale(const EGG::Vector3f& v, f32 s);
EGG::Vector3f Vec3_add(const EGG::Vector3f& a, const EGG::Vector3f& b);
EGG::Vector3f VEC3_sub(const EGG::Vector3f& a, const EGG::Vector3f& b);
EGG::Vector3f Vec3_fromScale(const EGG::Vector3f& v, f32 s);
EGG::Vector3f Vec3_div(const EGG::Vector3f& v, f32 s);
}

namespace Field {

struct RailLineTransition;
struct RailSplineTransition;

struct RailPoint {
  RailPoint() {}
  ~RailPoint() {}

  EGG::Vector3f pos; // 0x00
  u16 settings[2];   // 0x0c
};

class Rail {
public:
  Rail(s16 idx, const System::MapdataPointInfo* info);
  Rail(s16 idx, const EGG::Vector3f* points, s32 count, s32 type,
       bool isOscillating, f32 tension);
  virtual ~Rail();

  virtual f32 getPathLength() const = 0;
  virtual RailLineTransition* getLinearTransitions() const = 0;
  virtual RailSplineTransition* getSplineTransitions() const = 0;
  virtual s32 getEstimatorSampleCount() const = 0;
  virtual f32 getEstimatorStep() const = 0;
  virtual f32* getPathPercentages() const = 0;
  virtual void updateTransitions() = 0;
  virtual void updateLastTransition() = 0;

  void checkSphereFull();
  void checkSpherePartialPush();
  void setPoints(const EGG::Vector3f* points, u16 count, f32 tension);
  void setLastPoint(const EGG::Vector3f& pos, f32 tension);
  const EGG::Vector3f& getPointPos(u16 idx) const;

  const RailPoint& getPoint(u16 idx) const { return *(const RailPoint*)&getPointPos(idx); }
  inline u16 getPointCount() const { return mPointCount; }
  inline RailPoint* getPoints() const { return mPoints; }
  inline bool isOscillating() const { return mIsOscillating; }
  inline const EGG::Vector3f& getFloorNrm(s32 idx) const { return mFloorNrms[idx]; }
  inline s32 getFloorVariant(s32 idx) const { return mFloorVariants[idx]; }

protected:
  s16 mIdx;                  // 0x04
  u16 mMaxPointCount;        // 0x06
  u16 mPointCount;           // 0x08
  bool mIsOscillating;       // 0x0a
  RailPoint* mPoints;        // 0x0c
  bool mHasFloorNrms;        // 0x10
  EGG::Vector3f* mFloorNrms; // 0x14
  bool mHasFloorVariants;    // 0x18
  s32* mFloorVariants;       // 0x1c
  f32 mTension;              // 0x20
  s32 mType;                 // 0x24
};

class RailInterpolator {
public:
  enum Status {
    STATUS_IN_PROGRESS = 0,
    STATUS_SEGMENT_END = 1,
    STATUS_RAIL_END = 2,
  };

  RailInterpolator(f32 speed, s16 railIdx);
  virtual ~RailInterpolator() {}

  virtual void refreshRail() = 0;
  virtual void init(s32 idx, f32 t) = 0;
  virtual Status calc() = 0;
  virtual void setSpeed(f32 speed) = 0;
  virtual void setT(f32 t) { mSegmentT = t; }
  virtual f32 getCurrSpeed() const = 0;
  virtual void evalPositionAndTangentBehind(f32 dist, EGG::Vector3f& currPos,
                                            EGG::Vector3f& curTangentDir) const = 0;
  virtual void getPathLocation(f32 dist, u16& idx, f32& t) const = 0;
  virtual f32 getCurrSegmentLength() const = 0;

  void reverseDirection();
  void getFloorNrm(s32 idx, EGG::Vector3f& out) const;
  void getFloorVariant(s32 idx, s32& out) const;
  f32 getRailLength() const;
  void calcVelocities();
  void updateVel();
  void clearStopAtEnd();
  bool isInRange(u32 startIdx, f32 startT, u32 endIdx, f32 endT) const;

  const EGG::Vector3f& getCurPos() const { return mCurPos; }
  const EGG::Vector3f& getCurTangentDir() const { return mCurTangentDir; }
  void enablePerPointVelocities() { mUsePerPointVelocities = true; }
  f32 getBaseSpeed() const { return mBaseSpeed; }
  f32 getSpeedPerFrame() const { return mCurrSpeed; }
  bool isMovementDirectionForward() const { return mForward; }
  const RailPoint& getCurPoint() const { return mPoints[mCurrPointIdx]; }
  const RailPoint& getNextPoint() const { return mPoints[mNextPointIdx]; }
  s16 getCurPointIdx() const { return mCurrPointIdx; }
  s16 getNextPointIdx() const { return mNextPointIdx; }
  f32 getSegmentT() const { return mSegmentT; }

public:
  s16 mRailIdx;                  // 0x04
  u16 mPointCount;               // 0x06
  RailPoint* mPoints;            // 0x08
  bool mIsOscillating;           // 0x0c
  f32 mBaseSpeed;                // 0x10
  bool mInitialized;             // 0x14
  u8 _15;                        // 0x15
  bool mStopAtEnd;               // 0x16
  bool mUsePerPointVelocities;   // 0x17
  EGG::Vector3f mCurPos;         // 0x18
  EGG::Vector3f mCurTangentDir;  // 0x24
  f32 mCurrSpeed;                // 0x30
  f32 mCurrPointVel;             // 0x34
  f32 mNextPointVel;             // 0x38
  f32 mCurrSegmentVel;           // 0x3c
  f32 mSegmentT;                 // 0x40
  bool mForward;                 // 0x44
  s16 mCurrPointIdx;             // 0x46
  s16 mNextPointIdx;             // 0x48
  bool mIsStopped;               // 0x4a
};

} // namespace Field
