#include <ui/ctrl/CtrlRace/CtrlRaceGhostDiffTime.hpp>

#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>
#include <ui/text/Text.hpp>

void TimerToTextInfo(const System::Time& time, UI::Text::Info& info);

namespace UI {

NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceGhostDiffTime, LayoutUIControl);

enum { ANIMATION_GOOD, ANIMATION_BAD, ANIMATION_INVISIBLE };
enum { MESSAGE_AHEAD = 9651, MESSAGE_BEHIND = 9652 };

const char* CtrlRaceGhostDiffTime::getTypeName() const {
  return "CtrlRaceGhostDiffTime";
}

void CtrlRaceGhostDiffTime::init() {
  mMaxLap = System::RaceManager::spInstance->getPlayer(getPlayerId())->maxLap;
  mPlayerTime.set(0, 0, 0);
  mGhostTime.set(0, 0, 0);
  System::RaceConfig* raceConfig = System::RaceConfig::spInstance;
  if (raceConfig->mRaceScenario.mPlayers[1].mPlayerType ==
      System::RaceConfig::Player::TYPE_GHOST) {
    mGhostFile.read(*raceConfig->mRaceScenario.mGhost);
  }
  mAnimator.getAnimationGroupById(0).playAnimationAtFrame(ANIMATION_INVISIBLE,
                                                          0.0f);
  LayoutUIControl::init();
}

void CtrlRaceGhostDiffTime::onUpdate() {
  updatePausePosition();
  u8 maxLap =
      System::RaceManager::spInstance->getPlayer(getPlayerId())->maxLap;
  if (mGhostFile.hasInputs() && mMaxLap != maxLap) {
    mGhostTime = addTimers(mGhostTime, mGhostFile.mLapTimes[mMaxLap - 1]);
    Timer lapSplit;
    System::RaceManager::spInstance->getLapSplit(getPlayerId(), mMaxLap,
                                                 &lapSplit);
    mPlayerTime = addTimers(mPlayerTime, lapSplit);

    Text::Info info;
    if (mPlayerTime < mGhostTime) {
      mAnimator.getAnimationGroupById(0).playAnimationAtFrame(ANIMATION_GOOD,
                                                              0.0f);
      TimerToTextInfo(subtractTimers(mGhostTime, mPlayerTime), info);
      setMessage(MESSAGE_AHEAD, &info);
    } else {
      TimerToTextInfo(subtractTimers(mPlayerTime, mGhostTime), info);
      mAnimator.getAnimationGroupById(0).playAnimationAtFrame(ANIMATION_BAD,
                                                              0.0f);
      setMessage(MESSAGE_BEHIND, &info);
    }
    mMaxLap = maxLap;
  }
}

Timer CtrlRaceGhostDiffTime::addTimers(const Timer& first,
                                       const Timer& second) {
  u16 minutes = 0;
  u8 seconds = 0;
  u16 milliseconds = first.mMilliseconds + second.mMilliseconds;
  if (milliseconds > 999) {
    seconds = 1;
    milliseconds -= 1000;
  }
  seconds += first.mSeconds + second.mSeconds;
  if (seconds > 59) {
    minutes = 1;
    seconds -= 60;
  }
  minutes += first.mMinutes + second.mMinutes;
  if (minutes > 999) {
    minutes = 999;
    seconds = 59;
    milliseconds = 999;
  }
  Timer sum;
  sum.set(minutes, seconds, milliseconds);
  return sum;
}

Timer CtrlRaceGhostDiffTime::subtractTimers(const Timer& minuend,
                                            const Timer& subtrahend) {
  s32 minutes = 0;
  s32 seconds = 0;
  s32 milliseconds = minuend.mMilliseconds - subtrahend.mMilliseconds;
  if (milliseconds < 0) {
    seconds = -1;
    milliseconds += 1000;
  }
  seconds += minuend.mSeconds - subtrahend.mSeconds;
  if (seconds < 0) {
    minutes = -1;
    seconds += 60;
  }
  minutes += minuend.mMinutes - subtrahend.mMinutes;
  if (minutes < 0) {
    minutes = 0;
    seconds = 0;
    milliseconds = 0;
  }
  Timer difference;
  difference.set(minutes, seconds, milliseconds);
  return difference;
}

void CtrlRaceGhostDiffTime::load(const char* variant) {
  ControlLoader loader(this);
  const char* groups[] = {"flash_c_change", "good_score", "bad_score",
                          "invisible",      nullptr,      nullptr};
  loader.load("game_image", "TextTime", variant, groups);
  mHudSlotId = 0;
}

} // namespace UI
