// The countdown of the menu pages and the control that shows it.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/ctrl/CountDown.hpp>

#include <ui/layout/ControlLoader.hpp>

namespace UI {

enum {
  ANIMATION_GROUP_FADE = 0,
  ANIMATION_GROUP_10S = 1,
  ANIMATION_GROUP_1S = 2,
  ANIMATION_GROUP_100MS = 3,
  ANIMATION_GROUP_10MS = 4,
  ANIMATION_GROUP_1MS = 5,
  ANIMATION_GROUP_ALERT = 6,
};

enum {
  FADE_ANIMATION_HIDE = 0,
  FADE_ANIMATION_FADE_IN = 1,
  FADE_ANIMATION_MAIN = 2,
  FADE_ANIMATION_FADE_OUT = 3,
};

enum {
  SOUND_ID_TICK = 0x41,
  SOUND_ID_LAST_TICKS = 0x42,
  SOUND_ID_TIME_UP = 0x43,
};

const f32 CountDown::FRAME_TIME = 1.0f / 60.0f;

CountDown::CountDown() {
  mCountdown = 0.0f;
  mIsActive = false;
  mSeconds = -1;
}

CountDown::~CountDown() {}

void CountDown::setInitial(f32 countdown) {
  mCountdown = countdown;
  mIsActive = false;
  mSeconds = -1;
}

void CountDown::update() {
  mSeconds = -1;
  if (mIsActive) {
    f32 previous = mCountdown;
    f32 next = previous - FRAME_TIME;
    mCountdown = next;
    if ((s32)previous != (s32)next) {
      mSeconds = (s32)next;
    }
    if (mCountdown <= 0.0f) {
      mCountdown = 0.0f;
      mIsActive = false;
    }
  }
}

const char* CountDownTimerControl::getTypeName() const { return "CountDownTimerControl"; }

CountDownTimerControl::CountDownTimerControl() : mCountdown(nullptr) {}

CountDownTimerControl::~CountDownTimerControl() {}

void CountDownTimerControl::load(CountDown& countdown) {
  mCountdown = &countdown;
  ControlLoader loader(this);
  const char* animations[] = {
      "Fade",        "Hide",        "Fadein", "Main", "Fadeout", nullptr,
      "Number10s",   "Number10s",   nullptr,
      "Number1s",    "Number1s",    nullptr,
      "Number100ms", "Number100ms", nullptr,
      "Number10ms",  "Number10ms",  nullptr,
      "Number1ms",   "Number1ms",   nullptr,
      "Alert",       "Alert",       nullptr,
      nullptr,
  };
  loader.load("control", "CountDownTimer", "CountDownTimer", animations);
}

void CountDownTimerControl::initSelf() {
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE)
      .playAnimationAtFrame(FADE_ANIMATION_HIDE, 0.0f);
  updateDigits();
}

void CountDownTimerControl::onUpdate() {
  AnimationGroup& fade = mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE);
  if (fade.mCurAnimation == FADE_ANIMATION_HIDE) {
    return;
  }

  updateDigits();
  CountDown* countdown = mCountdown;
  bool isDone = countdown->mCountdown <= 0.0f;
  if (isDone == true) {
    if (!mIsTimerDone) {
      playSound(SOUND_ID_TIME_UP, -1);
    }
  } else {
    switch (countdown->mSeconds) {
    case 0:
    case 1:
    case 2:
      playSound(SOUND_ID_LAST_TICKS, -1);
      break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
      playSound(SOUND_ID_TICK, -1);
      break;
    }
  }
  mIsTimerDone = isDone;
}

void CountDownTimerControl::fadeIn() {
  AnimationGroup& fade = mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE);
  switch (fade.mCurAnimation) {
  case FADE_ANIMATION_HIDE:
    fade.playAnimationAtFrame(FADE_ANIMATION_FADE_IN, 0.0f);
    break;
  case FADE_ANIMATION_FADE_OUT:
    fade.playAnimationAtPercent(FADE_ANIMATION_FADE_IN, 1.0f - fade.getPercent(fade.mCurAnimation));
    break;
  }
}

void CountDownTimerControl::fadeOut() {
  AnimationGroup& fade = mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE);
  switch (fade.mCurAnimation) {
  case FADE_ANIMATION_FADE_IN:
    fade.playAnimationAtPercent(FADE_ANIMATION_FADE_OUT, 1.0f - fade.getPercent(fade.mCurAnimation));
    break;
  case FADE_ANIMATION_MAIN:
    fade.playAnimationAtFrame(FADE_ANIMATION_FADE_OUT, 0.0f);
    break;
  }
}

//! Show the last digit of a number.
inline void CountDownTimerControl::setDigit(u32 groupId, f32 value) {
  s32 digit = (s32)value % 10;
  mAnimator.getAnimationGroupById(groupId).playAnimationAtFrameAndDisable(0, digit);
}

void CountDownTimerControl::updateDigits() {
  f32 countdown = mCountdown->mCountdown;
  setDigit(ANIMATION_GROUP_10S, 0.1f * countdown);
  setDigit(ANIMATION_GROUP_1S, countdown);
  setDigit(ANIMATION_GROUP_100MS, 10.0f * countdown);
  setDigit(ANIMATION_GROUP_10MS, 100.0f * countdown);
  setDigit(ANIMATION_GROUP_1MS, 1000.0f * countdown);

  f32 alertFrame = 600.0f - 60.0f * countdown;
  if (alertFrame < 0.0f) {
    alertFrame = 0.0f;
  } else if (alertFrame > 600.0f) {
    alertFrame = 600.0f;
  }
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_ALERT)
      .playAnimationAtFrameAndDisable(0, alertFrame);
}

NW4R_UT_RTTI_DEF_DERIVED(CountDownTimerControl, LayoutUIControl);

} // namespace UI
