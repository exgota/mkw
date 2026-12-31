// Names informed by Kinoko (MIT, Copyright (c) 2022-2026 vabold).

#include "KPadController.hpp"

#include <host_system/RKSystem.hpp>
#include <system/KPadDirector.hpp>
#include <system/MotionController.hpp>
#include <system/Rumble.hpp>
#include <system/SaveDataManager.hpp>

extern "C" {
void fn_801CB364(s32 chan, WPADCLStatus* status, u32 type);
void alf_8b7ad3f5(s32 chan, u32 unk);
void alf_239d82da(s32 chan, u32 unk);
}

namespace System {
float rawStickToFloat(u8 stick);

struct StickRange {
  f32 mMax;
  f32 mNeutral;
};

//! @brief Range of the quantized sticks.
extern const StickRange STICK_RANGE_X = {14.0f, 7.0f};
extern const StickRange STICK_RANGE_Y = {14.0f, 7.0f};

static const f32 sGCStickScale = STICK_RANGE_X.mMax / 124.0f;
static const f32 sClassicStickScale = STICK_RANGE_X.mMax / 508.0f;

void KPadRaceInputState::reset() {
  mButtons = 0;
  mButtonsRaw = 0;
  mStick.y = 0.f;
  mStick.x = 0.f;
  mStickXRaw = 7;
  mStickYRaw = 7;
  mTrick = 0;
  mTrickRaw = 0;
  mIsValid = 0;
}

bool KPadRaceInputState::operator==(const KPadRaceInputState& rhs) const {
  if (!mIsValid || !rhs.mIsValid) {
      return false;
  }

  if (getStickX() != rhs.getStickX()) {
    return false;
  }

  if (getStickY() != rhs.getStickY()) {
    return false;
  }

  return mButtons == rhs.mButtons;
}

void KPadUIInputState::reset() {
  // volatile feels like a hack...
  init<volatile KPadUIInputState>();
}

void KPadRaceInputState::setStickXMirrored(u8 x) {
  mStickXRaw = x;
  mStick.x = KPadDirector::spInstance->mIsMirror ?
              -rawStickToFloat(x) : rawStickToFloat(x);
}

void KPadRaceInputState::setStickXUnmirrored(u8 x) {
  mStickXRaw = x;
  mStick.x = rawStickToFloat(x);
}

float rawStickToFloat(u8 stick) {
  return (stick - 7.f) / 7.f;
}

void KPadRaceInputState::setStickY(u8 y) {
  mStickYRaw = y;
  mStick.y = rawStickToFloat(y);
}

void KPadUIInputState::setStickXMirrored(u8 x) {
  mStickXRaw = x;
  mStick.x = KPadDirector::spInstance->mIsMirror ?
              -rawStickToFloat(x) : rawStickToFloat(x);
}

void KPadUIInputState::setStickY(u8 y) {
  mStickYRaw = y;
  mStick.y = rawStickToFloat(y);
}

void KPadRaceInputState::setTrick(eTrick trick) {
  mTrickRaw = trick;
  if (KPadDirector::spInstance->mIsMirror) {
    switch (trick) {
    case LEFT_TRICK:
      trick = RIGHT_TRICK;
      break;
    case RIGHT_TRICK:
      trick = LEFT_TRICK;
      break;
    }
  }
  mTrick = trick;
}

KPadController::KPadController()
    : mIsConnected(false), mBattery(7), mOutOfBattery(false) {}

void KPadController::calc() {
  KPadRaceInputState raceInputState = mRaceInputState;
  KPadUIInputState uiInputState = mUIInputState;
  u8 wasConnected = mIsConnected;

  mRaceInputState.reset();
  mUIInputState.reset();
  calcInner(&mRaceInputState, &mUIInputState);

  if (!wasConnected && mIsConnected) {
    stopMotorHard();
  }

  if (!mRaceInputState.mIsValid) {
    mRaceInputState = raceInputState;
  }

  mPrevUIInputState = uiInputState;
  if (!mUIInputState.mFlags_0) {
    mUIInputState = mPrevUIInputState;
  }
}

u32 KPadController::updateBatteryStatus() {
  u32 result = getBatteryLevelAsync();
  mBattery = 6;
  mOutOfBattery = false;
  if (result == 0) {
    mOutOfBattery = true;
  } else {
    mBattery = 7;
  }
  return result;
}

extern const u32 sUnk8088FD08[2];

const void* KPadController::vf_3c() { return sUnk8088FD08; }

KPadWiiController::KPadWiiController() : mKpadStatusCount(-1), mChan(-1) {
  mMotionController = new MotionController;
  reset(false);
}

void KPadWiiController::reset(bool driftIsAuto) {
  KPadController::reset(driftIsAuto);
  memset(mKpadStatuses, 0, sizeof(mKpadStatuses));
  mType = 4;
  mControlSource = CONTROL_SOURCE_UNKNOWN;
  mPrevClassicButtons = 0;
  _8fa = 0;
  mClassicIsInDrift = false;
  mBusyFrames = 0;
  mPointerLostFrames = 4;
  mPointerPos.x = 0.0f;
  mPointerPos.y = 0.0f;
  mPointerHorizontal.y = 0.0f;
  mPointerHorizontal.x = 0.0f;
  mPointerDist = 0.0f;
  mMotionController->reset(mDriftIsAuto);
}

void KPadWiiController::updateBatteryCallback(s32 chan, s32 result) {
  KPadDirector::spInstance->mWiiControllers[(u8)chan].updateBattery(result);
}

void KPadWiiController::updateBattery(int result) {
  mOutOfBattery = false;
  if (result == 0) {
    mBattery = mWpadInfo.battery;
  }
}

u32 KPadWiiController::getBatteryLevelAsync() {
  return WPADGetInfoAsync(mChan, &mWpadInfo, updateBatteryCallback) != 0;
}

// The status is copied in halfwords, while the vtables of this file are 8 byte
// aligned: only this function has the old struct alignment.
#pragma legacy_struct_alignment on
void KPadWiiController::calcClassic(const KPADUnifiedWpadStatus* status,
                                    KPadRaceInputState* raceInputState,
                                    KPadUIInputState* uiInputState) {
  WPADCLStatus classic = status->u.cl;

  if (status->u.cl.err == 0 && status->u.cl.dev == WPAD_DEV_CLASSIC &&
      status->fmt >= 6 && status->fmt <= 8) {
    fn_801CB364(mChan, &classic, 2);
  } else {
    classic.clLStickX = 0;
    classic.clLStickY = 0;
    classic.clButton = mPrevClassicButtons;
    classic.clTriggerL = 0;
    classic.clTriggerR = 0;
  }

  u16 held = classic.clButton;
  if (classic.button & 0x8000) {
    held |= CLASSIC_BUTTON_HOME;
  }
  if (classic.clTriggerL >= 150) {
    held |= CLASSIC_TRIGGER_L;
  }
  if (classic.clTriggerR >= 150) {
    held |= CLASSIC_TRIGGER_R;
  }

  u16 raceButtons = 0;
  u16 pressed = held & ~mPrevClassicButtons;
  if (held & CLASSIC_BUTTON_A) {
    raceButtons |= 0x1;
  }
  if (held & (CLASSIC_BUTTON_B | CLASSIC_TRIGGER_R)) {
    raceButtons |= 0x2;
  }
  if (held & CLASSIC_TRIGGER_L) {
    raceButtons |= 0x4;
  }
  if ((held & CLASSIC_BUTTON_A) &&
      (held & (CLASSIC_BUTTON_B | CLASSIC_TRIGGER_R))) {
    if (pressed & (CLASSIC_BUTTON_B | CLASSIC_TRIGGER_R)) {
      mClassicIsInDrift = true;
    }
    if (mClassicIsInDrift) {
      raceButtons |= 0x8;
    }
  } else {
    mClassicIsInDrift = false;
  }
  if (held & (CLASSIC_BUTTON_X | CLASSIC_TRIGGER_ZR)) {
    raceButtons |= 0x20;
  }
  raceInputState->mButtons = raceButtons;
  raceInputState->mButtonsRaw = held;

  if (pressed & CLASSIC_BUTTON_UP) {
    raceInputState->setTrick(KPadRaceInputState::UP_TRICK);
  } else if (pressed & CLASSIC_BUTTON_DOWN) {
    raceInputState->setTrick(KPadRaceInputState::DOWN_TRICK);
  } else if (pressed & CLASSIC_BUTTON_RIGHT) {
    raceInputState->setTrick(KPadRaceInputState::RIGHT_TRICK);
  } else if (pressed & CLASSIC_BUTTON_LEFT) {
    raceInputState->setTrick(KPadRaceInputState::LEFT_TRICK);
  }

  if (classic.err == 0) {
    f32 x = classic.clLStickX < -254.0f ? -254.0f : classic.clLStickX;
    if (x > 254.0f) {
      x = 254.0f;
    }
    f32 y = classic.clLStickY < -254.0f ? -254.0f : classic.clLStickY;
    if (y > 254.0f) {
      y = 254.0f;
    }
    f32 stickX = sClassicStickScale * (254.0f + x);
    raceInputState->setStickXMirrored(stickX);
    f32 stickY = sClassicStickScale * (254.0f + y);
    raceInputState->setStickY(stickY);
  }
  raceInputState->mIsValid = true;

  u16 uiButtons = 0;
  if (held & CLASSIC_BUTTON_A) {
    uiButtons |= 0x1;
  }
  if (held & CLASSIC_BUTTON_B) {
    uiButtons |= 0x2;
  }
  if (held & CLASSIC_BUTTON_PLUS) {
    uiButtons |= 0x4;
  }
  if (held & CLASSIC_BUTTON_UP) {
    uiButtons |= 0x8;
  }
  if (held & CLASSIC_BUTTON_DOWN) {
    uiButtons |= 0x10;
  }
  if (held & CLASSIC_BUTTON_LEFT) {
    uiButtons |= 0x20;
  }
  if (held & CLASSIC_BUTTON_RIGHT) {
    uiButtons |= 0x40;
  }
  if (held & CLASSIC_BUTTON_HOME) {
    uiButtons |= 0x80;
  }
  if (held & (CLASSIC_BUTTON_MINUS | CLASSIC_BUTTON_X | CLASSIC_TRIGGER_ZR)) {
    uiButtons |= 0x100;
  }
  uiInputState->mButtons = uiButtons;
  uiInputState->mButtonsRaw = raceInputState->mButtonsRaw;
  if (classic.err == 0) {
    uiInputState->setStickXMirrored(raceInputState->mStickXRaw);
    uiInputState->setStickY(raceInputState->mStickYRaw);
  }

  mPrevClassicButtons = classic.clButton;
}
#pragma legacy_struct_alignment reset

void KPadWiiController::raceToUIInputFreestyle(KPadUIInputState* dst,
                                               KPadRaceInputState* src) {
  u16 raw = src->mButtonsRaw;
  u16 buttons = 0;
  if (raw & (CORE_BUTTON_A | CORE_BUTTON_2)) {
    buttons |= 0x1;
  }
  if (raw & (CORE_BUTTON_B | CORE_BUTTON_1)) {
    buttons |= 0x2;
  }
  if (raw & CORE_BUTTON_PLUS) {
    buttons |= 0x4;
  }
  if (raw & CORE_BUTTON_UP) {
    buttons |= 0x8;
  }
  if (raw & CORE_BUTTON_DOWN) {
    buttons |= 0x10;
  }
  if (raw & CORE_BUTTON_LEFT) {
    buttons |= 0x20;
  }
  if (raw & CORE_BUTTON_RIGHT) {
    buttons |= 0x40;
  }
  if (raw & CORE_BUTTON_HOME) {
    buttons |= 0x80;
  }
  if (raw & (CORE_BUTTON_MINUS | FREESTYLE_BUTTON_C)) {
    buttons |= 0x100;
  }
  dst->mButtons = buttons;
  dst->mButtonsRaw = src->mButtonsRaw;
  dst->setStickXMirrored(src->mStickXRaw);
  dst->setStickY(src->mStickYRaw);
}

void KPadWiiController::raceToUIInputCore(KPadUIInputState* dst,
                                          KPadRaceInputState* src) {
  u16 raw = src->mButtonsRaw;
  u16 buttons = 0;
  if (raw & (CORE_BUTTON_A | CORE_BUTTON_2)) {
    buttons |= 0x1;
  }
  if (raw & (CORE_BUTTON_B | CORE_BUTTON_1)) {
    buttons |= 0x2;
  }
  if (raw & CORE_BUTTON_PLUS) {
    buttons |= 0x4;
  }
  // The Wii Remote is held sideways.
  if (raw & CORE_BUTTON_RIGHT) {
    buttons |= 0x8;
  }
  if (raw & CORE_BUTTON_LEFT) {
    buttons |= 0x10;
  }
  if (raw & CORE_BUTTON_UP) {
    buttons |= 0x20;
  }
  if (raw & CORE_BUTTON_DOWN) {
    buttons |= 0x40;
  }
  if (raw & CORE_BUTTON_HOME) {
    buttons |= 0x80;
  }
  if (raw & CORE_BUTTON_MINUS) {
    buttons |= 0x100;
  }
  dst->mButtons = buttons;
  dst->mButtonsRaw = src->mButtonsRaw;
}

void KPadWiiController::calcInner(KPadRaceInputState* raceInputState,
                                  KPadUIInputState* uiInputState) {
  raceInputState->mIsValid = false;
  if ((u32)mChan > 3) {
    return;
  }

  u32 wpadType = WPAD_DEV_NOT_FOUND;
  s32 probeResult = WPADProbe(mChan, &wpadType);
  KPADUnifiedWpadStatus unifiedStatus;
  KPADGetUnifiedWpadStatus(mChan, &unifiedStatus, 1);

  bool isConnected = mIsConnected;
  bool typeIsValid = true;
  if (!isConnected) {
    mType = 4;
    mControlSource = CONTROL_SOURCE_UNKNOWN;
    if (probeResult == 0) {
      isConnected = true;
      alf_8b7ad3f5(mChan, 0);
    }
  }

  if (mIsConnected) {
    mKpadStatusCount = KPADRead(mChan, mKpadStatuses, 16);
    if (mKpadStatusCount > 0) {
      if (wpadType == WPAD_DEV_CORE) {
        if (mUnknownTypeFrames < 10) {
          mUnknownTypeFrames++;
          wpadType = mWpadType;
          typeIsValid = false;
        }
      } else {
        mUnknownTypeFrames = 0;
      }

      if (wpadType == WPAD_DEV_UNKNOWN) {
        if (mBusyFrames < 20) {
          mBusyFrames++;
          wpadType = mWpadType;
          typeIsValid = false;
        }
      } else {
        mBusyFrames = 0;
      }

      int type;
      eControlSource controlSource;
      switch (wpadType) {
      case WPAD_DEV_FREESTYLE:
        type = 1;
        controlSource = CONTROL_SOURCE_FREESTYLE;
        mMotionController->calcFreestyle(raceInputState, mKpadStatuses, 0);
        mPrevClassicButtons = 0;
        raceToUIInputFreestyle(uiInputState, raceInputState);
        break;
      case WPAD_DEV_CORE:
      case WPAD_DEV_FUTURE:
      case WPAD_DEV_NOT_SUPPORTED:
      case WPAD_DEV_UNKNOWN:
        type = 0;
        controlSource = CONTROL_SOURCE_CORE;
        mMotionController->calcCore(raceInputState, mKpadStatuses, 0);
        mPrevClassicButtons = 0;
        raceToUIInputCore(uiInputState, raceInputState);
        break;
      case WPAD_DEV_CLASSIC:
        type = 2;
        controlSource = CONTROL_SOURCE_CLASSIC;
        calcClassic(&unifiedStatus, raceInputState, uiInputState);
        break;
      default:
        mPrevClassicButtons = 0;
        type = 4;
        controlSource = CONTROL_SOURCE_UNKNOWN;
        isConnected = false;
        break;
      }

      mType = type;
      mControlSource = controlSource;

      if (type != 4) {
        bool pointerIsValid = mKpadStatuses[0].dpd_valid_fg > 0;
        EGG::Vector2f horizontal =
            reinterpret_cast<const EGG::Vector2f&>(mKpadStatuses[0].horizon);
        f32 posX = mKpadStatuses[0].pos.x;
        f32 posY = mKpadStatuses[0].pos.y;
        f32 dist = mKpadStatuses[0].dist;
        if (pointerIsValid) {
          mPointerPos.x = posX;
          mPointerPos.y = posY;
          mPointerHorizontal.x = horizontal.x;
          mPointerHorizontal.y = horizontal.y;
          mPointerDist = dist;
          mPointerLostFrames = 0;
        } else if (mPointerLostFrames < 3) {
          posX = mPointerPos.x;
          posY = mPointerPos.y;
          horizontal.x = mPointerHorizontal.x;
          horizontal.y = mPointerHorizontal.y;
          dist = mPointerDist;
          mPointerLostFrames++;
          pointerIsValid = true;
        }

        uiInputState->mFlags_1 = pointerIsValid;
        if (pointerIsValid) {
          uiInputState->mPointerPos.x = posX;
          uiInputState->mPointerPos.y = posY;
          f32 horizontalY = horizontal.y;
          f32 horizontalX = horizontal.x;
          uiInputState->mPointerHorizontal.x = horizontalX;
          uiInputState->mPointerHorizontal.y = horizontalY;
          uiInputState->mPointerDist = dist;
        }
      }
      uiInputState->mFlags_0 = true;
    } else {
      typeIsValid = false;
    }

    if (probeResult == -1) {
      isConnected = false;
      alf_239d82da(mChan, 0);
    }
  } else {
    typeIsValid = false;
  }

  if (typeIsValid) {
    mWpadType = wpadType;
  }
  mIsConnected = isConnected;
}

void KPadWiiController::setDpdEnabled(bool enabled) {
  if (enabled) {
    KPADEnableDPD(mChan);
  } else {
    KPADDisableDPD(mChan);
  }
}

KPadGCController::KPadGCController() : mChan(-1) { reset(false); }

void KPadGCController::reset(bool driftIsAuto) {
  KPadController::reset(driftIsAuto);
  memset(&mPadStatus, 0, sizeof(mPadStatus));
  mPrevButtons = 0;
  mIsInDrift = false;
  _ac = 0;
}

void KPadGCController::calcInner(KPadRaceInputState* raceInputState,
                                 KPadUIInputState* uiInputState) {
  raceInputState->mIsValid = false;
  uiInputState->mFlags_0 = false;

  if ((u32)mChan <= 3) {
    int error = KPadDirector::spInstance->getPadStatus(mChan, &mPadStatus);
    bool isConnected = mIsConnected;
    if (!mIsConnected && error == 0) {
      isConnected = true;
    }

    if (mIsConnected) {
      if (error == 0) {
        if (mPadStatus.triggerL >= 150) {
          mPadStatus.button |= PAD_TRIGGER_L;
        }
        if (mPadStatus.triggerR >= 150) {
          mPadStatus.button |= PAD_TRIGGER_R;
        }

        u16 raceButtons = 0;
        u16 pressed = mPadStatus.button & ~mPrevButtons;
        if (mPadStatus.button & PAD_BUTTON_A) {
          raceButtons |= 0x1;
        }
        if (mPadStatus.button & (PAD_BUTTON_B | PAD_TRIGGER_R)) {
          raceButtons |= 0x2;
        }
        if (mPadStatus.button & PAD_TRIGGER_L) {
          raceButtons |= 0x4;
        }
        if ((mPadStatus.button & PAD_BUTTON_A) &&
            (mPadStatus.button & (PAD_BUTTON_B | PAD_TRIGGER_R))) {
          if (pressed & (PAD_BUTTON_B | PAD_TRIGGER_R)) {
            mIsInDrift = true;
          }
          if (mIsInDrift) {
            raceButtons |= 0x8;
          }
        } else {
          mIsInDrift = false;
        }
        if (mPadStatus.button & (PAD_BUTTON_X | PAD_TRIGGER_Z)) {
          raceButtons |= 0x20;
        }
        raceInputState->mButtons = raceButtons;
        raceInputState->mButtonsRaw = mPadStatus.button;

        if (pressed & PAD_BUTTON_UP) {
          raceInputState->setTrick(KPadRaceInputState::UP_TRICK);
        } else if (pressed & PAD_BUTTON_DOWN) {
          raceInputState->setTrick(KPadRaceInputState::DOWN_TRICK);
        } else if (pressed & PAD_BUTTON_RIGHT) {
          raceInputState->setTrick(KPadRaceInputState::RIGHT_TRICK);
        } else if (pressed & PAD_BUTTON_LEFT) {
          raceInputState->setTrick(KPadRaceInputState::LEFT_TRICK);
        }

        raceInputState->setStickXMirrored(sGCStickScale *
                                          (62.0f + mPadStatus.stickX));
        raceInputState->setStickY(sGCStickScale * (62.0f + mPadStatus.stickY));
        mSubstick.x = mPadStatus.substickX / 50.0f;
        mSubstick.y = mPadStatus.substickY / 50.0f;
        raceInputState->mIsValid = true;

        u16 uiButtons = 0;
        if (mPadStatus.button & PAD_BUTTON_A) {
          uiButtons |= 0x1;
        }
        if (mPadStatus.button & PAD_BUTTON_B) {
          uiButtons |= 0x2;
        }
        if (mPadStatus.button & PAD_BUTTON_START) {
          uiButtons |= 0x4;
        }
        if (mPadStatus.button & PAD_BUTTON_UP) {
          uiButtons |= 0x8;
        }
        if (mPadStatus.button & PAD_BUTTON_DOWN) {
          uiButtons |= 0x10;
        }
        if (mPadStatus.button & PAD_BUTTON_LEFT) {
          uiButtons |= 0x20;
        }
        if (mPadStatus.button & PAD_BUTTON_RIGHT) {
          uiButtons |= 0x40;
        }
        if (mPadStatus.button & (PAD_BUTTON_X | PAD_TRIGGER_Z)) {
          uiButtons |= 0x100;
        }
        uiInputState->mButtons = uiButtons;
        uiInputState->mButtonsRaw = raceInputState->mButtonsRaw;
        uiInputState->setStickXMirrored(raceInputState->mStickXRaw);
        uiInputState->setStickY(raceInputState->mStickYRaw);
        uiInputState->mFlags_0 = true;
      }
      if (error == 2) {
        isConnected = false;
      }
    }
    mIsConnected = isConnected;
  }

  mPrevButtons = raceInputState->mButtonsRaw;
}

bool KPadGCController::isRumbleEnabled() {
  bool isEnabled = false;
  if (SaveDataManager::spInstance != nullptr &&
      SaveDataManager::spInstance->isGCRumbleEnabled()) {
    isEnabled = true;
  }
  return isEnabled;
}

KPadGhostController::KPadGhostController() {
  mButtonsStreams[0] = new KPadFaceButtonsStream;
  mButtonsStreams[1] = new KPadDirectionButtonsStream;
  mButtonsStreams[2] = new KPadTrickButtonsStream;
  mIsConnected = true;
}

KPadGhostController::~KPadGhostController() {
  delete mButtonsStreams[0];
  delete mButtonsStreams[1];
  delete mButtonsStreams[2];
}

void KPadGhostController::reset(bool driftIsAuto) {
  KPadController::reset(driftIsAuto);
  for (int i = 0; i < 3; i++) {
    mButtonsStreams[i]->start(KPadGhostButtonsStream::STATE_READ);
  }
  mIsPlaying = false;
  mIsConnected = true;
}

bool KPadGhostController::hasGhostBuffer() const {
  return mGhostBuffer != nullptr;
}

f32 KPadGhostController::getStreamSize() const {
  if (!mIsPlaying) {
    return 0.0f;
  }

  u32 size = 0;
  for (int i = 0; i < 3; i++) {
    size += mButtonsStreams[i]->getSequencesSize();
  }
  return size / 10092.0f;
}

void KPadGhostController::readGhostBuffer(u16* ghostBuffer, bool driftIsAuto) {
  mDriftIsAuto = driftIsAuto;
  mGhostBuffer = ghostBuffer;

  // The buffer starts with the sequence count of each stream.
  int offset = 8;
  for (int i = 0; i < 3; i++) {
    u32 size = ghostBuffer[i] * mButtonsStreams[i]->getSequenceSize();
    KPadGhostButtonsStream* stream = mButtonsStreams[i];
    stream->mBuffer = (u8*)ghostBuffer + offset;
    stream->mSize = size;
    offset += size;
  }
}

void KPadGhostController::calcInner(KPadRaceInputState* raceInputState,
                                    KPadUIInputState* uiInputState) {
  raceInputState->mIsValid = false;
  uiInputState->mFlags_0 = false;
  if (mGhostBuffer != nullptr && mIsPlaying) {
    u8 buttons = mButtonsStreams[0]->readFrame();
    u8 direction =
        static_cast<KPadDirectionButtonsStream*>(mButtonsStreams[1])->readFrame();
    u8 stickX = direction >> 4;
    u8 stickY = direction & 0xf;
    u8 trick = mButtonsStreams[2]->readFrame();

    raceInputState->mButtons = buttons;
    raceInputState->setStickXMirrored(stickX);
    raceInputState->setStickY(stickY);
    raceInputState->setTrick((KPadRaceInputState::eTrick)trick);
    raceInputState->mIsValid = true;
  }
}

template class KPadButtonsStream<KPadDirectionSequence>;

void KPad::initRumbleManagers() {
  mRumbleManager = new RumbleManager;
  mRumbleManager->init(1, this);
  mRumbleManager2 = new RumbleManager;
  mRumbleManager2->init(1, this);
}

void KPad::setDriftIsAuto(u16 isAuto) {
  mDriftIsAuto = isAuto;
  if (hasController()) {
    mController->setDriftIsAuto(mDriftIsAuto != 0);
  }
}

KPad::KPad() : mController(nullptr), _1c(-1), mDriftIsAuto(0) {
  setDriftIsAuto(0);
  reset();
}

void KPad::reset() {
  clearRumble();
  mInactivityFrames = 0;
  mDisconnectedFrames = 0;
  if (mController != nullptr) {
    mController->reset(getDriftIsAuto());
  }
  mWasPaused = false;
}

void KPad::calc(bool isPaused) {
  if (mRumbleManager != nullptr) {
    mRumbleManager->calc();
    if (mRumbleId != NO_RUMBLE) {
      mRumbleFrames--;
      if (mRumbleFrames < 0) {
        mRumbleManager->deactivate(mRumble);
        mRumbleId = NO_RUMBLE;
        mRumbleFrames = -1;
        mRumble = nullptr;
      }
    }
  }
  if (mRumbleManager2 != nullptr) {
    mRumbleManager2->calc();
  }

  if (isPaused) {
    if (!mWasPaused) {
      stopAllRumble();
    }
  } else {
    mPrevRaceInputState = mRaceInputState;
    if (getControlSource() == CONTROL_SOURCE_AI ||
        !KPadDirector::spInstance->mIsRaceInputDisabled) {
      mRaceInputState = mController->mRaceInputState;
    } else {
      mRaceInputState.reset();
    }

    if (KPadDirector::spInstance->mChecksActivity) {
      if (mRaceInputState == mPrevRaceInputState) {
        mInactivityFrames++;
      } else {
        mInactivityFrames = 0;
      }
      if (!mController->mIsConnected) {
        mDisconnectedFrames++;
      } else {
        mDisconnectedFrames = 0;
      }
    } else {
      mInactivityFrames = 0;
      mDisconnectedFrames = 0;
    }
  }

  mPrevUIPInputState = mUIInputState;
  mUIInputState = mController2->mUIInputState;
  mWasPaused = isPaused;
}

void KPad::setController(KPadController* controller,
                         KPadController* controller2) {
  mController = controller;
  controller->setDriftIsAuto(getDriftIsAuto());
  if (controller2 != nullptr) {
    mController2 = controller2;
  } else {
    mController2 = controller;
  }
}

void KPadPlayer::startGhostProxy() {
  mIsLocked = false;
  if (getControlSource() == CONTROL_SOURCE_GHOST) {
    static_cast<KPadGhostController*>(mController)->mIsPlaying = true;
  } else if (getControlSource() != CONTROL_SOURCE_UNKNOWN) {
    mRecordedBuffer = nullptr;
    mRecordedBufferSize = 0;
    mGhostWriter->mState = GhostWriter::STATE_WRITING;
  }
}

void KPadPlayer::endGhostProxy() {
  mIsLocked = false;
  if (getControlSource() == CONTROL_SOURCE_GHOST) {
    static_cast<KPadGhostController*>(mController)->mIsPlaying = false;
  } else if (getControlSource() != CONTROL_SOURCE_UNKNOWN) {
    switch (mGhostWriter->mState) {
    case GhostWriter::STATE_WRITING:
      mGhostWriter->mState = GhostWriter::STATE_STOPPED;
    case GhostWriter::STATE_FINISHED:
      u32 size = mGhostWriter->save(mGhostBuffer);
      if (size != 0) {
        mRecordedBuffer = mGhostBuffer;
        mRecordedBufferSize = size;
      }
      break;
    }
  }
}

void KPadPlayer::calc(bool isPaused) {
  KPad::calc(isPaused);
  if (mIsLocked) {
    mRaceInputState.reset();
    mPrevRaceInputState.reset();
  }

  if (!isPaused && mGhostWriter->mState == GhostWriter::STATE_WRITING) {
    mGhostWriter->writeFrame(
        mRaceInputState.mButtons & 0x1f, mRaceInputState.mStickXRaw,
        mRaceInputState.mStickYRaw, mRaceInputState.mTrickRaw);
  }
}

void KPadPlayer::setGhostController(KPadGhostController* controller,
                                    const u16* ghostBuffer, bool driftIsAuto) {
  setController(controller, mController);
  if (ghostBuffer != nullptr) {
    memcpy(mGhostBuffer, ghostBuffer, 0x2774);
  }
  controller->readGhostBuffer(mGhostBuffer, driftIsAuto);
}

void KPadPlayer::refreshController() {
  setController(mController, mController2);
}

void KPadAI::setInputState(const KPadRaceInputState* raceInputState) {
  KPadAIController* controller = static_cast<KPadAIController*>(mController);
  controller->mAIRaceInputState = *raceInputState;
  controller->calc();
  KPad::calc(false);
}

static inline bool isFading() {
  return RKSystem::spInstance->mSceneMgr->getCurrentFader()->getStatus() !=
         EGG::Fader::ESTATUS_HIDDEN;
}

void KPad::requestRumble(int id, bool replace, f32 strength) {
  if (!isFading()) {
    requestRumble(mController, id, replace, strength);
  }
}

void KPad::requestRumble(KPadController* controller, int id, bool replace,
                         f32 strength) {
  if (mRumbleManager != nullptr && controller->isRumbleEnabled()) {
    if (id == mRumbleId) {
      mRumbleFrames = 1;
      return;
    }

    int device;
    switch (KPadDirector::getControllerType(controller->getControlSource())) {
    case KPadDirector::CONTROLLER_TYPE_WII:
      device = 0;
      break;
    case KPadDirector::CONTROLLER_TYPE_GC:
      device = 1;
      break;
    default:
      return;
    }

    const RumbleSettings::Entry* entry =
        KPadDirector::spInstance->mRumbleSettings.getEntry(device, id);
    if (entry == nullptr) {
      return;
    }

    if (mRumbleFrames >= 0) {
      stopAllRumble();
    }

    switch (entry->mType) {
    case RumbleSettings::ENTRY_TYPE_PATTERN: {
      if (entry->mIsLooping == true && mRumbleId != NO_RUMBLE) {
        return;
      }
      Rumble* rumble = mRumbleManager->request(entry->mPattern, -1, replace);
      if (rumble != nullptr && entry->mIsLooping == true) {
        mRumbleId = id;
        mRumbleFrames = 1;
        mRumble = rumble;
      }
      break;
    }
    case RumbleSettings::ENTRY_TYPE_DURATION: {
      u16 min = entry->mDuration.mMinFrames;
      u16 max = entry->mDuration.mMaxFrames;
      int frames = min + strength * (max - min);
      requestRumbleFrames(frames, replace, 1.0f);
      break;
    }
    }
  }
}

void KPad::requestRumbleFrames(u32 frames, bool replace, f32 strength) {
  if (!isFading()) {
    requestRumbleFrames(mController, frames, replace, strength);
  }
}

void KPad::requestRumbleFrames(KPadController* controller, u32 frames,
                               bool replace, f32 strength) const {
  if (mRumbleManager != nullptr && controller->isRumbleEnabled()) {
    mRumbleManager->request(frames, replace, strength);
  }
}

void KPad::requestRumbleFrames2(u32 frames, bool replace, f32 strength) {
  if (!isFading()) {
    requestRumbleFrames2(mController, frames, replace, strength);
  }
}

void KPad::requestRumbleFrames2(KPadController* controller, u32 frames,
                                bool replace, f32 strength) const {
  if (mRumbleManager2 != nullptr && controller->isRumbleEnabled()) {
    mRumbleManager2->request(frames, replace, strength);
  }
}

void KPad::stopAllRumble() {
  if (mRumbleManager != nullptr) {
    mRumbleManager->stop();
    clearRumble();
  }
  if (mRumbleManager2 != nullptr) {
    mRumbleManager2->stop();
  }
}

void KPad::startMotor() { mController->startMotor(); }

void KPad::stopMotor() { mController->stopMotor(); }

void KPad::stopMotorHard() { mController->stopMotorHard(); }

KPadPlayer::KPadPlayer() {
  mGhostBuffer = (u16*)new u8[0x2774];
  mGhostWriter = new GhostWriter;
  mIsLocked = false;
  initRumbleManagers();
}

KPadPlayer::~KPadPlayer() { delete[] mGhostBuffer; }

void KPadDirector::setStickClamp() { KPADSetFSStickClamp(16, 93); }

void KPadControllerInfo::init(KPadController* controller) {
  mControlSource = CONTROL_SOURCE_UNKNOWN;
  switch (controller->getControlSource()) {
  case CONTROL_SOURCE_CORE:
  case CONTROL_SOURCE_FREESTYLE:
  case CONTROL_SOURCE_CLASSIC:
    if (controller->getChan() >= 0) {
      mControlSource = controller->getControlSource();
      mWiimoteAddr.getDevAddr((u8)controller->getChan());
    }
    break;
  case CONTROL_SOURCE_GAMECUBE:
    if (controller->getChan() >= 0) {
      mControlSource = controller->getControlSource();
      mChan = controller->getChan();
    }
    break;
  }
}

bool KPadControllerInfo::Addr::getDevAddr(int chan) {
  u32 type;
  if (WPADProbe(chan, &type) != 0) {
    return false;
  }
  memset(mBytes, 0, sizeof(mBytes));
  WPADGetAddress(chan, mBytes);
  return true;
}

bool KPadControllerInfo::Addr::operator==(const Addr& rhs) const {
  for (int i = 0; i < 6; i++) {
    if (mBytes[i] != rhs.mBytes[i]) {
      return false;
    }
  }
  return true;
}

bool KPadControllerInfo::operator==(const KPadControllerInfo& rhs) const {
  if (mControlSource != rhs.mControlSource) {
    return false;
  }
  if (mControlSource >= CONTROL_SOURCE_CORE &&
      CONTROL_SOURCE_CLASSIC >= mControlSource) {
    goto wiimote;
  }
  if (mControlSource == CONTROL_SOURCE_GAMECUBE) {
    goto gamecube;
  }
  goto unknown;

wiimote:
  return mWiimoteAddr == rhs.mWiimoteAddr;

gamecube:
  return mChan == rhs.mChan;

unknown:
  return false;
}

void KPadDirector::resetPointerParams() {
  for (int i = 0; i < 4; i++) {
    KPADSetPosParam(i, 0.02f, 0.9f);
    KPADSetHoriParam(i, 0.0f, 1.0f);
  }
}
} // namespace System
