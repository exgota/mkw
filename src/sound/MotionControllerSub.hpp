#pragma once

#include <rk_types.h>

namespace EGG {
struct Vector3f;
}

// Ring buffer of the last 128 motion samples, see MotionBuffer.cpp
class MotionBuffer {
public:
  virtual ~MotionBuffer();

  s32 mCurrent;
};

// One direction of a swing: follows the angle and counts a trigger down
class SwingChannel {
public:
  SwingChannel();
  virtual ~SwingChannel();

  f32 getValue() { return mValue; }
  f32 getPrevValue() { return mPrevValue; }
  void setBase(f32 base);
  void trigger(s32 direction);
  void reset();
  void update(f32 input);

  f32 mSign;
  f32 mBase;
  f32 mValue;
  f32 mPrevValue;
  f32 mPeak;
  s32 mDirection;
  s32 mTimer;
  s32 mUpTime;
  s32 mDownTime;
  bool mIsTriggered;
};

class SwingPair {
public:
  SwingPair(MotionBuffer* buffer, s32 axis);
  virtual ~SwingPair();

  void reset();
  void update();
  f32 getValue(s32 idx);
  void setBase(f32 base);
  void setUpTime(s32 time);
  void setDownTime(s32 time);
  void trigger(s32 direction);
  s32 getDirection(f32 current, f32 previous);

  SwingChannel* mChannels[2];
  MotionBuffer* mBuffer;
  s32 mAxis;
};

class SwingDetector {
public:
  SwingDetector(MotionBuffer* buffer, SwingPair* pair, s32 axis);
  virtual ~SwingDetector();

  void reset();
  bool detect();
  s32 findReversal(s32 order, s32 axis, s32 start, f32* value, f32 sign);

  MotionBuffer* mBuffer;
  SwingPair* mPair;
  s32 mAxis;
  f32 mPeak;
};

class SwingSlot {
public:
  SwingSlot(MotionBuffer* buffer, s32 axis);
  virtual ~SwingSlot();

  void reset();
  void update();

  SwingPair* mPair;
  SwingDetector* mDetector;
  bool mIsTriggered;
};

// Tilt angle relative to its running average
class AngleAverage {
public:
  AngleAverage();
  virtual ~AngleAverage();

  void reset();
  void update(const EGG::Vector3f& direction);

  f32 mOffset;
  f32 mAverage;
  f32 mSum;
  s32 mIndex;
  f32 mSamples[180];
};

class MotionControllerSub {
public:
  MotionControllerSub();
  virtual ~MotionControllerSub();

  void reset();
  void update(const EGG::Vector3f& acceleration, const EGG::Vector3f& direction);
  bool getTrigger(s32 idx, f32* peak);
  void setAxis(s32 idx, s32 axis);
  void setBase(s32 idx, f32 base);
  void setTimes(s32 idx, s32 upTime, s32 downTime);
  f32 getTilt();
  f32 getAverageAngle();
  f32 getUpValue(s32 idx);
  f32 getDownValue(s32 idx);

  MotionBuffer* mBuffer;
  u32 _08;
  SwingSlot* mSlots[2];
  AngleAverage* mAngle;
};
