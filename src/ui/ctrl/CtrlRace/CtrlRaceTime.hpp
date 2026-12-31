#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/CtrlRace/CtrlRaceTime.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceBase.hpp>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>

namespace UI {

//! The race clock, and the lap and finish times listed on the total time page.
class CtrlRaceTime : public CtrlRaceBase {
public:
  enum Type {
    TYPE_RUNNING = 0,
    TYPE_FIRST_MINUTE = 1, //!< flashing because a battle has a minute left
    TYPE_LAP_SPLIT = 3,    //!< flashing the time of the lap that just ended
    TYPE_FINAL = 4,
    TYPE_FINAL_SPLIT = 5
  };

  enum FocusState {
    FOCUS_STATE_NONE = 0,
    FOCUS_STATE_FOCUSED = 1,
    FOCUS_STATE_DEFOCUSED = 2
  };

  CtrlRaceTime(u8 row, s32 type); // 807f7bd0
  NW4R_UT_RTTI_DECL(CtrlRaceTime); // 807f8968
  ~CtrlRaceTime() override {} // 807f890c
  void initSelf() override; // 807f7c6c
  void onUpdate() override; // 807f7ec0
  void setPositionAnim(Element& element, f32 frame) override; // 807f8768
  const char* getTypeName() const override; // 807f7bc4

  virtual void onFocus() { // 807f88e8
    mFocusFrame = mFocusDelay + getPage()->mDuration;
    mFocusState = FOCUS_STATE_FOCUSED;
  }
  virtual void onDefocus() { // 807f88c0
    mFocusFrame = getPage()->mDuration + 20 - mFocusDelay;
    mFocusState = FOCUS_STATE_DEFOCUSED;
  }
  virtual int vf58() { return 1; } // 807f88b8
  virtual int vf5c() { return 1; } // 807f88b0

  void load(const char* variant, u8 hudSlotId); // 807f842c
  void setTimer(const Timer& timer); // 807f84c0
  void setDigits(u8 minutes, u8 seconds, u16 milliseconds);
  void disableFlashingAnimation(); // 807f8840
  void enableFlashingAnimation(); // 807f8878

  u8 getPlayerId() const { // 807f7e80
    return getRaceConfig()->getHudPlayerId(mHudSlot);
  }

  s32 mFocusState; // 0x198
  Timer mTimer; // 0x19c
  u8 mHudSlot; // 0x1a8
  u8 mPlayerId; // 0x1a9
  s32 mFocusDelay; // 0x1ac three frames per row
  s32 mFocusFrame; // 0x1b0
  bool mHasFlashedLastMinute; // 0x1b4
  bool mHasFlashedLastSeconds; // 0x1b5
  bool mIsFinal; // 0x1b6 the shown time will not change any more
  s32 mType; // 0x1b8
  s32 mFlashFrames; // 0x1bc
  s32 mMaxLap; // 0x1c0
};
static_assert(sizeof(CtrlRaceTime) == 0x1c4);

} // namespace UI
