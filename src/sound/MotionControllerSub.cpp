#include "MotionControllerSub.hpp"

#include <egg/math/eggVector.hpp>
#include <math.h>

namespace nw4r {
namespace math {
f32 AtanFIdx(f32 tangent);
} // namespace math
} // namespace nw4r

extern "C" {
MotionBuffer* fn_1_20D1EC(void* self, s32 sensitive);
void fn_1_20D2EC(MotionBuffer* self);
void fn_1_20D3E8(MotionBuffer* self, const EGG::Vector3f& sample);
f32& fn_1_20D754(MotionBuffer* self, s32 index, s32 axis);
f32 fn_1_20D788(MotionBuffer* self, s32 index, s32 axis, s32 step);
f32 fn_1_20D7EC(MotionBuffer* self, s32 index, s32 axis, s32 step);
}

// Reversals are looked for in the value and in its change
static const s32 sOrderCount = 2;

static s32 sMaxSteps = 10;
static f32 sDownLimit = 4.0f;
static f32 sUpLimit = 2.5f;
static f32 sTriggerThreshold = 0.5f;
static f32 sDownThreshold = 0.6f;
static f32 sDownScale = 2.4f;
static f32 sUpThreshold = 1.0f;
static f32 sUpScale = 1.5f;
static f32 sMinTilt = 30.0f;
static f32 sMaxTilt = 60.0f;
static f32 sMinDepth = 0.3f;

static inline f32 clamp(f32 value, f32 min, f32 max) {
  if (value > max) {
    value = max;
  } else if (value < min) {
    value = min;
  }
  return value;
}

MotionControllerSub::MotionControllerSub() {
  void* buffer = operator new(0x28);
  if (buffer != nullptr) {
    buffer = fn_1_20D1EC(buffer, 0);
  }
  mBuffer = (MotionBuffer*)buffer;
  mSlots[0] = new SwingSlot(mBuffer, 0);
  mSlots[1] = new SwingSlot(mBuffer, 1);
  mAngle = new AngleAverage();
}

MotionControllerSub::~MotionControllerSub() {
  delete mBuffer;
  mBuffer = nullptr;
  delete mSlots[0];
  mSlots[0] = nullptr;
  delete mSlots[1];
  mSlots[1] = nullptr;
  delete mAngle;
  mAngle = nullptr;
}

void MotionControllerSub::reset() {
  fn_1_20D2EC(mBuffer);
  mSlots[0]->reset();
  mSlots[1]->reset();
  mAngle->reset();
}

void MotionControllerSub::update(const EGG::Vector3f& acceleration,
                                 const EGG::Vector3f& direction) {
  fn_1_20D3E8(mBuffer, acceleration);
  for (s32 i = 0; i < 2; i++) {
    mSlots[i]->update();
  }
  mAngle->update(direction);
}

bool MotionControllerSub::getTrigger(s32 idx, f32* peak) {
  SwingSlot* slot = mSlots[idx];
  *peak = slot->mDetector->mPeak;
  return slot->mIsTriggered;
}

void MotionControllerSub::setAxis(s32 idx, s32 axis) {
  mSlots[idx]->mDetector->mAxis = axis;
  mSlots[idx]->mPair->mAxis = axis;
}

void MotionControllerSub::setBase(s32 idx, f32 base) {
  SwingPair* pair = mSlots[idx]->mPair;
  pair->mChannels[0]->setBase(base);
  pair->mChannels[1]->setBase(-base);
}

void MotionControllerSub::setTimes(s32 idx, s32 upTime, s32 downTime) {
  SwingPair* pair = mSlots[idx]->mPair;
  pair->setUpTime(upTime);
  pair->setDownTime(downTime);
}

f32 MotionControllerSub::getTilt() {
  f32 offset = mAngle->mOffset;
  f32 sign = offset < 0.0f ? -1.0f : 1.0f;
  f32 min = sMinTilt;
  f32 max = sMaxTilt;
  offset = fabsf(offset);
  if (offset > max) {
    offset = max;
  } else if (offset < min) {
    offset = min;
  }
  return sign * ((offset - sMinTilt) / (sMaxTilt - sMinTilt));
}

f32 MotionControllerSub::getAverageAngle() {
  return mAngle->mAverage;
}

f32 MotionControllerSub::getUpValue(s32 idx) {
  return mSlots[idx]->mPair->mChannels[0]->mValue;
}

f32 MotionControllerSub::getDownValue(s32 idx) {
  return mSlots[idx]->mPair->mChannels[1]->mValue;
}

SwingChannel::SwingChannel()
    : mSign(1.0f), mBase(0.0f), mValue(0.0f), mPrevValue(0.0f), mPeak(0.0f),
      mDirection(0), mTimer(0), mUpTime(0), mDownTime(0), mIsTriggered(false) {}

SwingChannel::~SwingChannel() {}

void SwingChannel::setBase(f32 base) {
  mBase = base;
  mSign = base > 0.0f ? 1.0f : -1.0f;
}

void SwingChannel::trigger(s32 direction) {
  mPeak = 0.0f;
  mDirection = direction;
  mIsTriggered = true;
  mTimer = direction > 0 ? mUpTime : mDownTime;
}

void SwingChannel::reset() {
  mValue = mBase;
  mPrevValue = mBase;
  mDirection = 0;
  mPeak = 0.0f;
  mTimer = 0;
  mIsTriggered = false;
}

void SwingChannel::update(f32 input) {
  f32 magnitude = fabsf(input);
  mPrevValue = mValue;
  if (magnitude > mPeak) {
    mPeak = magnitude;
  }
  mValue = mBase;
  if (mTimer > 0 && !mIsTriggered) {
    f32 change;
    f32 limit;
    if (mDirection > 0) {
      f32 over = mPeak - sUpThreshold;
      change = sUpScale * over;
      limit = sUpLimit * mSign;
    } else {
      f32 over = mPeak - sDownThreshold;
      change = sDownScale * over;
      limit = sDownLimit * mSign;
    }
    if (change < 0.0f) {
      change = 0.0f;
    }
    mValue += change * mSign;
    if (mSign > 0.0f) {
      mValue = clamp(mValue, 0.0f, limit);
    } else {
      mValue = clamp(mValue, limit, 0.0f);
    }
    mTimer--;
  }
  mIsTriggered = false;
}

SwingPair::SwingPair(MotionBuffer* buffer, s32 axis)
    : mBuffer(buffer), mAxis(axis) {
  mChannels[0] = new SwingChannel();
  mChannels[1] = new SwingChannel();
}

SwingPair::~SwingPair() {
  delete mChannels[0];
  mChannels[0] = nullptr;
  delete mChannels[1];
  mChannels[1] = nullptr;
}

void SwingPair::reset() {
  mChannels[0]->reset();
  mChannels[1]->reset();
}

void SwingPair::update() {
  const f32& value = fn_1_20D754(mBuffer, mBuffer->mCurrent, mAxis);
  mChannels[0]->update(value);
  mChannels[1]->update(value);
}

f32 SwingPair::getValue(s32 idx) {
  return mChannels[idx]->mValue;
}

void SwingPair::setBase(f32 base) {
  mChannels[0]->setBase(base);
  mChannels[1]->setBase(-base);
}

void SwingPair::setUpTime(s32 time) {
  mChannels[0]->mUpTime = time;
  mChannels[1]->mUpTime = time;
}

void SwingPair::setDownTime(s32 time) {
  mChannels[0]->mDownTime = time;
  mChannels[1]->mDownTime = time;
}

void SwingPair::trigger(s32 direction) {
  if (direction > 0) {
    mChannels[0]->trigger(1);
    mChannels[1]->trigger(-1);
  } else {
    mChannels[0]->trigger(-1);
    mChannels[1]->trigger(1);
  }
}

s32 SwingPair::getDirection(f32 current, f32 previous) {
  f32 prev0 = mChannels[0]->getPrevValue();
  f32 prev1 = mChannels[1]->getPrevValue();
  f32 value0 = mChannels[0]->getValue();
  f32 value1 = mChannels[1]->getValue();
  s32 direction = 0;
  if (previous >= prev1 && current < value1) {
    direction = -1;
  } else if (previous <= prev0 && current > value0) {
    direction = 1;
  }
  return direction;
}

SwingDetector::SwingDetector(MotionBuffer* buffer, SwingPair* pair, s32 axis)
    : mBuffer(buffer), mPair(pair), mAxis(axis), mPeak(0.0f) {}

SwingDetector::~SwingDetector() {}

void SwingDetector::reset() {
  mPeak = 0.0f;
}

static inline s32 getMinSteps(const s32* steps, const s32& count) {
  s32 minSteps = steps[0];
  for (s32 i = 0; i < count; i++) {
    if (steps[i] < minSteps) {
      minSteps = steps[i];
    }
  }
  return minSteps;
}

bool SwingDetector::detect() {
  MotionBuffer* buffer = mBuffer;
  SwingPair* pair = mPair;
  bool isDetected = false;
  s32 index = buffer->mCurrent;
  f32 current = fn_1_20D788(buffer, index, mAxis, 4);
  f32 previous = fn_1_20D788(buffer, index - 1, mAxis, 4);
  s32 direction = pair->getDirection(current, previous);
  if (direction != 0) {
    s32 steps[3] = {99, 99, 99};
    f32 sign = direction > 0 ? -1.0f : 1.0f;
    f32 peaks[3] = {0.0f, 0.0f, 0.0f};
    for (s32 i = 0; i < sOrderCount; i++) {
      steps[i] = findReversal(i, mAxis, index, &peaks[i], sign);
    }
    s32 minSteps = getMinSteps(steps, sOrderCount);
    const f32& value = fn_1_20D754(buffer, index - minSteps, mAxis);
    if (direction > 0) {
      if (value < -sTriggerThreshold) {
        isDetected = true;
        mPeak = peaks[0];
      }
    } else {
      if (value > sTriggerThreshold) {
        isDetected = true;
        mPeak = peaks[0];
      }
    }
    if (isDetected) {
      pair->trigger(direction);
    }
  }
  return isDetected;
}

s32 SwingDetector::findReversal(s32 order, s32 axis, s32 start, f32* value,
                                f32 sign) {
  MotionBuffer* buffer = mBuffer;
  f32 current = 0.0f;
  f32 previous = 0.0f;
  f32 lastChange = 0.0f;
  s32 index = start;
  s32 steps = 0;
  for (s32 i = 0; i < sMaxSteps; i++) {
    switch (order) {
    case 0:
      current = fn_1_20D754(buffer, index, axis);
      previous = fn_1_20D754(buffer, index - 1, axis);
      break;
    case 1:
      current = fn_1_20D788(buffer, index, axis, 4);
      previous = fn_1_20D788(buffer, index - 1, axis, 4);
      break;
    case 2:
      current = fn_1_20D7EC(buffer, index, axis, 4);
      previous = fn_1_20D7EC(buffer, index - 1, axis, 4);
      break;
    }
    f32 change = current - previous;
    bool isReversed = change * lastChange < 0.0f;
    if (sign > 0.0f) {
      if (isReversed && change > 0.0f) {
        *value = current;
        break;
      }
    } else {
      if (isReversed && change < 0.0f) {
        *value = current;
        break;
      }
    }
    if (0.0f != change) {
      lastChange = change;
    }
    index--;
    steps++;
  }
  return steps;
}

SwingSlot::SwingSlot(MotionBuffer* buffer, s32 axis)
    : mPair(nullptr), mDetector(nullptr), mIsTriggered(false) {
  mPair = new SwingPair(buffer, axis);
  mDetector = new SwingDetector(buffer, mPair, axis);
}

SwingSlot::~SwingSlot() {
  delete mDetector;
  mDetector = nullptr;
  delete mPair;
  mPair = nullptr;
}

void SwingSlot::reset() {
  mPair->reset();
  mDetector->reset();
}

void SwingSlot::update() {
  mPair->update();
  mIsTriggered = mDetector->detect();
}

AngleAverage::AngleAverage() : mOffset(0.0f), mAverage(-20.0f), mIndex(0) {
  reset();
}

AngleAverage::~AngleAverage() {}

void AngleAverage::reset() {
  mSum = 0.0f;
  for (s32 i = 0; i < 180; i++) {
    mSamples[i] = -20.0f;
    mSum += -20.0f;
  }
  mAverage = mSum / 180.0f;
  mOffset = 0.0f;
  mIndex = 0;
}

void AngleAverage::update(const EGG::Vector3f& direction) {
  EGG::Vector3f normal(direction.x, direction.y, 0.0f);
  normal.normalise2();
  f32 x = normal.x;
  f32 y = normal.y;
  f32 angle;
  if (0.0f != x) {
    angle = 1.40625f * nw4r::math::AtanFIdx(y / x);
    if (x < 0.0f) {
      if (angle < 0.0f) {
        angle = 180.0f + angle;
      } else {
        angle = angle - 180.0f;
      }
    }
  } else {
    if (y > 0.0f) {
      angle = 90.0f;
    } else {
      angle = -90.0f;
    }
  }
  if (fabsf(direction.z) > sMinDepth) {
    mSum -= mSamples[mIndex];
    mSamples[mIndex] = angle;
    mSum += angle;
    mIndex = (mIndex + 1) % 180;
    mAverage = mSum / 180.0f;
  }
  mOffset = angle - mAverage;
}
