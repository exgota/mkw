// The pages that check the battery of the controller and tell the player when it is low.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/page/Other/Battery.hpp>

#include <system/KPadDirector.hpp>
#include <ui/ctrl/ManipulatorHandlers.hpp>
#include <ui/section/SectionMgr.hpp>

class AudioManager;
extern "C" AudioManager* lbl_1_bss_4C4C;
// Fades the volume of the game within a number of frames.
extern "C" void fn_1_1E9AC4(AudioManager* manager, u32 r4, f32 volume, u32 frames);

namespace UI {
namespace Pages {

enum {
  SOUND_ID_CLICK = 8,
  SOUND_ID_OPEN = 0x1e,
  SOUND_ID_CLOSE = 0x1f,
};

NW4R_UT_RTTI_DEF_DERIVED(BatteryMgr, Page);

BatteryMgr::BatteryMgr() {}

BatteryMgr::~BatteryMgr() {}

void BatteryMgr::onInit() {
  mManipulatorManager.init(0, false);
  setManipulatorManager(&mManipulatorManager);
  initControlGroup(0);
}

void BatteryMgr::onActivate() {
  ::System::KPadDirector::spInstance->mPlayers[0].mController->updateBatteryStatus();
  mNextPage = PAGE_NONE;
}

void BatteryMgr::beforeEntranceAnimations() { endState(); }

void BatteryMgr::afterEntranceAnimations() {}

void BatteryMgr::beforeExitAnimations() { endExitState(); }

void BatteryMgr::afterControlUpdate() {
  if (getState() != STATE_ACTIVE) {
    return;
  }

  s32 battery = ::System::KPadDirector::spInstance->mPlayers[0].mController->mBattery;
  switch (battery) {
  case 0:
  case 1:
  case 2:
  case 3:
  case 4:
    if (battery <= 1) {
      mNextPage = PAGE_LOW_BATTERY;
    }
    endStateAnimated(0, 0.0f);
    break;
  case 6: // the controller has not answered yet
    if (mCurStateDuration > 10) {
      endStateAnimated(0, 0.0f);
    }
    break;
  case 7: // the controller could not be asked
    endStateAnimated(0, 0.0f);
    break;
  }
}

NW4R_UT_RTTI_DEF_DERIVED(LowBattery, Page);

LowBattery::LowBattery() : mOnClickHandler(this, &LowBattery::onClick) {}

LowBattery::~LowBattery() {}

void LowBattery::onInit() {
  mManipulatorManager.init(1, false);
  setManipulatorManager(&mManipulatorManager);
  mManipulatorManager.setGlobalHandler(FORWARD_PRESS, mOnClickHandler, false);
  initControlGroup(2);

  addControl(0, &mRecognizePadWindow, 0);
  mRecognizePadWindow.load("pad_recognize", "ControllerBatteryWindow", "ControllerBatteryWindow");
  addControl(1, &mBackground, 0);
  mBackground.load("message_window", "BlackBack", "BlackBack");
  mBackground.mDrawPriority = -1.0f;

  mRecognizePadWindow.initControlGroup(1);
  mRecognizePadWindow.addControl(0, &mPadControl);
  mPadControl.load("pad_recognize", "RecognizePad", "RecognizePad", 0, false,
                   PadControl::PAD_FIXED, 0);
  mPadControl.setRootPane("icon_set_null");
}

void LowBattery::onActivate() {
  mPadControl.setParams(0, false, PadControl::PAD_FIXED);
  mPadControl.setPadID(SectionMgr::sInstance->pad.getCurrentID(0));
  mIsClicked = false;
}

void LowBattery::afterControlUpdate() {
  if (getState() == STATE_ACTIVE) {
    if (mIsClicked || mCurStateDuration >= 120) {
      endStateAnimated(0, 0.0f);
    }
  }
}

void LowBattery::onClick(u32 hudSlotId) {
  mIsClicked = true;
  playSound(SOUND_ID_CLICK, -1);
}

void LowBattery::beforeEntranceAnimations() {
  playSound(SOUND_ID_OPEN, -1);
  fn_1_1E9AC4(lbl_1_bss_4C4C, 0, 0.4f, 30);
}

void LowBattery::afterExitAnimations() {
  playSound(SOUND_ID_CLOSE, -1);
  fn_1_1E9AC4(lbl_1_bss_4C4C, 0, 1.0f, 10);
}

} // namespace Pages
} // namespace UI
