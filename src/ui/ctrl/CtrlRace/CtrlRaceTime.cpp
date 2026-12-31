#include <ui/ctrl/CtrlRace/CtrlRaceTime.hpp>

namespace UI {

NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceTime, LayoutUIControl);

enum {
  GROUP_MINUTES_TENS,
  GROUP_MINUTES_ONES,
  GROUP_SECONDS_TENS,
  GROUP_SECONDS_ONES,
  GROUP_MILLISECONDS_HUNDREDS,
  GROUP_MILLISECONDS_TENS,
  GROUP_MILLISECONDS_ONES,
  GROUP_COLOR
};

enum { FLASH_DURATION = 180 };

const char* CtrlRaceTime::getTypeName() const { return "CtrlRaceTime"; }

CtrlRaceTime::CtrlRaceTime(u8 row, s32 type)
    : mFocusState(FOCUS_STATE_NONE), mFocusDelay(row * 3 + 1),
      mHasFlashedLastMinute(false), mHasFlashedLastSeconds(false),
      mIsFinal(true), mType(type) {}

void CtrlRaceTime::initSelf() {
  CtrlRaceBase::initSelf();
  switch (mType) {
  case TYPE_FINAL:
  case TYPE_FINAL_SPLIT:
    setPanePosition(0.0f);
    break;
  }
  mAnimator.getAnimationGroupById(GROUP_MINUTES_TENS)
      .playAnimationAtFrameAndDisable(0, 0.0f);
  mAnimator.getAnimationGroupById(GROUP_MINUTES_ONES)
      .playAnimationAtFrameAndDisable(0, 0.0f);
  mAnimator.getAnimationGroupById(GROUP_SECONDS_TENS)
      .playAnimationAtFrameAndDisable(0, 0.0f);
  mAnimator.getAnimationGroupById(GROUP_SECONDS_ONES)
      .playAnimationAtFrameAndDisable(0, 0.0f);
  mAnimator.getAnimationGroupById(GROUP_MILLISECONDS_HUNDREDS)
      .playAnimationAtFrameAndDisable(0, 0.0f);
  mAnimator.getAnimationGroupById(GROUP_MILLISECONDS_TENS)
      .playAnimationAtFrameAndDisable(0, 0.0f);
  mAnimator.getAnimationGroupById(GROUP_MILLISECONDS_ONES)
      .playAnimationAtFrameAndDisable(0, 0.0f);
  mAnimator.getAnimationGroupById(GROUP_COLOR).playAnimationAtFrame(0, 0.0f);

  mMaxLap = getPlayerMaxLap(getPlayerId());
  const char* panes[] = {"race_null", "time_01", "time_01", "time_02",
                         "time_03",   "time_04", "time_05", "time_06",
                         "coron00",   "coron01", "set_p"};
  for (int i = 0; i < 11; i++) {
    hudSlotColorEnable(panes[i], false);
  }
  mPlayerId = getPlayerId();
}

// Every helper is called out of line here, even the one-liners.
#pragma dont_inline on
void CtrlRaceTime::onUpdate() {
  s32 playerId = getPlayerId();
  if (mPlayerId != playerId) {
    mPlayerId = playerId;
    mIsFinal = false;
  }
  if (getPage()->getId() != PAGE_TT_SPLITS) {
    updatePausePosition();
  }
  if (isPaused(getSection())) {
    return;
  }

  SectionId sectionId = getSectionId();
  if (sectionId >= SECTION_P1_WIFI_VS_LIVEVIEW &&
          sectionId <= SECTION_P2_WIFI_VS_LIVEVIEW ||
      sectionId >= SECTION_P1_WIFI_BT_LIVEVIEW &&
          sectionId <= SECTION_P2_WIFI_BT_LIVEVIEW) {
    getRaceTime(&mTimer);
    disableFlashingAnimation();
    setTimer(mTimer);
    return;
  }

  if (mType == TYPE_LAP_SPLIT) {
    if (mFlashFrames++ >= FLASH_DURATION) {
      mType = TYPE_RUNNING;
      disableFlashingAnimation();
    }
    return;
  }
  if (mType == TYPE_FIRST_MINUTE) {
    if (mFlashFrames++ >= FLASH_DURATION) {
      mType = TYPE_RUNNING;
      disableFlashingAnimation();
    }
    return;
  }

  if (!hasPlayerFinished(playerId)) {
    if (mMaxLap != getPlayerMaxLap(playerId)) {
      mType = TYPE_LAP_SPLIT;
      mFlashFrames = 0;
      getLapSplit(getPlayerId(), mMaxLap, &mTimer);
      setTimer(mTimer);
      enableFlashingAnimation();
      mMaxLap = getPlayerMaxLap(playerId);
      return;
    }

    getRaceTime(&mTimer);
    mIsFinal = false;
    setTimer(mTimer);
    if (isBattle(getRaceConfig())) {
      u8 minutes;
      u8 seconds;
      u16 milliseconds;
      getClampedTime(mTimer, &minutes, &seconds, &milliseconds);
      if (hasOverflowed(mTimer)) {
        setTimer(Timer(0, 0, 0));
      } else if (!mHasFlashedLastMinute && minutes == 0) {
        setTimer(Timer(1, 0, 0));
        mHasFlashedLastMinute = true;
        mType = TYPE_FIRST_MINUTE;
        enableFlashingAnimation();
      } else if (!mHasFlashedLastSeconds && minutes == 0 &&
                 (seconds < 10 || seconds == 10 && milliseconds == 0)) {
        mHasFlashedLastSeconds = true;
        enableFlashingAnimation();
      }
    }
  } else if (!mIsFinal) {
    if (isOnlineVersus(getRaceConfig()) ||
        !isCompetition(getRaceConfig()) && !isBattle(getRaceConfig()) &&
            isPlayerComingLast(getPlayerId())) {
      getRaceTime(&mTimer);
      mIsFinal = true;
      setTimer(mTimer);
    } else if (!isBattle(getRaceConfig())) {
      getFinishTime(getPlayerId(), &mTimer);
      mIsFinal = true;
      setTimer(mTimer);
    } else {
      mIsFinal = true;
      setTimer(Timer(0, 0, 0));
    }
  }
}
#pragma dont_inline reset

void CtrlRaceTime::load(const char* variant, u8 hudSlotId) {
  mHudSlotId = hudSlotId;
  ControlLoader loader(this);
  const char* groups[] = {
      "eAFMin0",      "texture_pattern_0_9_0", nullptr,
      "eAFMin1",      "texture_pattern_0_9_1", nullptr,
      "eAFSec0",      "texture_pattern_0_9_2", nullptr,
      "eAFSec1",      "texture_pattern_0_9_3", nullptr,
      "eAFMilliSec0", "texture_pattern_0_9_4", nullptr,
      "eAFMilliSec1", "texture_pattern_0_9_5", nullptr,
      "eAFMilliSec2", "texture_pattern_0_9_6", nullptr,
      "eAFColor",     "normal",                "best",
      nullptr,        nullptr};
  loader.load("game_image", "time_number", variant, groups);
}

inline void CtrlRaceTime::setDigits(u8 minutes, u8 seconds, u16 milliseconds) {
  if (minutes > 99) {
    minutes = 99;
  }
  if (seconds > 99) {
    seconds = 99;
  }
  if (milliseconds > 999) {
    milliseconds = 999;
  }
  mAnimator.getAnimationGroupById(GROUP_MINUTES_TENS)
      .playAnimationAtFrameAndDisable(0, minutes / 10);
  mAnimator.getAnimationGroupById(GROUP_MINUTES_ONES)
      .playAnimationAtFrameAndDisable(0, minutes % 10);
  mAnimator.getAnimationGroupById(GROUP_SECONDS_TENS)
      .playAnimationAtFrameAndDisable(0, seconds / 10);
  mAnimator.getAnimationGroupById(GROUP_SECONDS_ONES)
      .playAnimationAtFrameAndDisable(0, seconds % 10);
  mAnimator.getAnimationGroupById(GROUP_MILLISECONDS_HUNDREDS)
      .playAnimationAtFrameAndDisable(0, milliseconds / 100);
  mAnimator.getAnimationGroupById(GROUP_MILLISECONDS_TENS)
      .playAnimationAtFrameAndDisable(0, milliseconds / 10 % 10);
  mAnimator.getAnimationGroupById(GROUP_MILLISECONDS_ONES)
      .playAnimationAtFrameAndDisable(0, milliseconds % 10);
}

void CtrlRaceTime::setTimer(const Timer& timer) {
  if (!timer.mIsValid) {
    return;
  }
  mTimer = timer;
  u8 minutes;
  u8 seconds;
  u16 milliseconds;
  getClampedTime(timer, &minutes, &seconds, &milliseconds);
  setDigits(minutes, seconds, milliseconds);
}

void CtrlRaceTime::setPositionAnim(Element& element, f32 frame) {
  f32 ratio = 0.35f;
  switch (mType) {
  case TYPE_FINAL:
    frame = frame <= 0.0f ? (1.5f + frame) * ratio
                          : ratio + frame * (1.5f - ratio);
    UIControl::setPositionAnim(element, frame);
    element.trans.z = 50.0f;
    break;
  case TYPE_FINAL_SPLIT:
    UIControl::setPositionAnim(element, frame);
    element.trans.z = 50.0f;
    break;
  default:
    if (getRaceConfig()->mRaceScenario.mSettings.mGameMode ==
            System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL &&
        0.0f <= frame) {
      frame = 0.0f;
    }
    UIControl::setPositionAnim(element, frame);
    break;
  }
}

void CtrlRaceTime::disableFlashingAnimation() {
  mAnimator.getAnimationGroupById(GROUP_COLOR).playAnimationAtFrame(0, 0.0f);
}

void CtrlRaceTime::enableFlashingAnimation() {
  mAnimator.getAnimationGroupById(GROUP_COLOR).playAnimationAtFrame(1, 0.0f);
}

} // namespace UI
