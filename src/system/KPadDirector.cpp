#define VEC2_DTOR_INLINE
#include "KPadDirector.hpp"

#include <system/ResourceManager.hpp>

#include <string.h>

inline EGG::Vector2f::~Vector2f() {}

namespace System {

extern const u32 sUnk8088FD08[2] = {0, 0};

static const u32 PAD_CHAN_BITS[4] = {0x80000000, 0x40000000, 0x20000000,
                                     0x10000000};

static u32 sAllPadChans =
    PAD_CHAN_BITS[0] | PAD_CHAN_BITS[1] | PAD_CHAN_BITS[2] | PAD_CHAN_BITS[3];

KPadDirector* KPadDirector::spInstance;

void KPadDirector::syncDeviceCallback(s32 result) {
  spInstance->syncDeviceCallbackImpl(result);
}

KPadDirector* KPadDirector::createInstance() {
  if (spInstance == nullptr) {
    spInstance = new KPadDirector;
  }
  return spInstance;
}

void KPadDirector::destroyInstance() {
  if (spInstance != nullptr) {
    delete spInstance;
  }
  spInstance = nullptr;
}

inline KPadDummyController::KPadDummyController() { mIsConnected = true; }

KPadDirector::~KPadDirector() {}

KPadDirector::KPadDirector() {
  for (int i = 0; i < 4; i++) {
    mWiiControllers[i].mChan = i;
  }
  for (int i = 0; i < 4; i++) {
    mGCControllers[i].mChan = i;
  }

  resetMasterController();
  for (u8 i = 0; i < 4; i++) {
    mPlayers[i]._1c = i;
    mPlayers[i].mGhostWriter->_18 = i;
    resetPlayerController(i);
  }

  WPADSetSyncDeviceCallback(syncDeviceCallback);
  mSyncState = SYNC_STATE_IDLE;
}

void KPadDirector::initialize() {}

void KPadDirector::reset2() {
  memset(mPadStatuses, 0, sizeof(PADStatus));
  for (u8 i = 0; i < 4; i++) {
    mPlayers[i].reset();
  }
  setStickClamp();
  resetPointerParams();
  mChecksActivity = false;
  mIsPaused = false;
  mIsRaceInputDisabled = false;
}

void KPadDirector::resetPlayersActivityStatus() {
  for (u8 i = 0; i < 4; i++) {
    mPlayers[i].mInactivityFrames = 0;
    mPlayers[i].mDisconnectedFrames = 0;
  }
}

bool KPadDirector::checkPlayerActivityStatus(u8 playerIdx,
                                             u16 maxInactiveFrames,
                                             u16 maxDisconnectedFrames) {
  eControlSource source = mPlayers[playerIdx].getControlSource();
  if ((source < CONTROL_SOURCE_GHOST || CONTROL_SOURCE_AI < source) &&
      source != CONTROL_SOURCE_UNKNOWN) {
    if (mPlayers[playerIdx].mInactivityFrames > maxInactiveFrames) {
      return true;
    }
    if (mPlayers[playerIdx].mDisconnectedFrames > maxDisconnectedFrames) {
      return true;
    }
  }
  return false;
}

void KPadDirector::reset() {
  reset2();
  calcControllers(false);
}

void KPadDirector::stopAllMotors() {
  for (u8 i = 0; i < 4; i++) {
    mWiiControllers[i].stopMotorHard();
  }
  for (u8 i = 0; i < 4; i++) {
    mGCControllers[i].stopMotorHard();
  }
}

void KPadDirector::readPads() {
  PADRead(mPadStatuses);
  PADClampCircle2(mPadStatuses, 2);
}

void KPadDirector::calcControllers(bool isPaused) {
  for (u8 i = 0; i < 4; i++) {
    mWiiControllers[i].calc();
  }

  u32 resetMask = 0;
  for (u8 i = 0; i < 4; i++) {
    mGCControllers[i].calc();
    if (getPadStatus(i) == PAD_STATUS_NO_CONTROLLER) {
      resetMask |= PAD_CHAN_BITS[i];
    }
  }
  if (resetMask != 0) {
    PADReset(resetMask);
  }

  if (!isPaused) {
    for (u8 i = 0; i < 4; i++) {
      mGhostControllers[i].calc();
    }
  }
}

void KPadDirector::calc() {
  readPads();
  calcControllers(mIsPaused);
  for (int i = 0; i < 4; i++) {
    mPlayers[i].calc(mIsPaused);
  }
  mMaster.calc(false);
}

bool KPadDirector::setController(KPad* dest, eControllerType type,
                                 u8 controllerIdx, bool noSet) {
  return setControllerInline(dest, type, controllerIdx, noSet);
}

KPadDirector::eControllerType
KPadDirector::getControllerType(eControlSource controlSource) {
  eControllerType type = CONTROLLER_TYPE_OTHER;
  switch (controlSource) {
  case CONTROL_SOURCE_GAMECUBE:
    type = CONTROLLER_TYPE_GC;
    break;
  case CONTROL_SOURCE_CORE:
  case CONTROL_SOURCE_FREESTYLE:
  case CONTROL_SOURCE_CLASSIC:
    type = CONTROLLER_TYPE_WII;
    break;
  }
  return type;
}

bool KPadDirector::copyController(KPad* dest, const KPad* source,
                                  bool noSet) {
  return copyControllerInline(dest, source, noSet);
}

bool KPadDirector::initMasterController() {
  bool isPressed = false;
  if (mMaster.getControlSource() == CONTROL_SOURCE_UNKNOWN) {
    for (u8 i = 0; i < 4; i++) {
      KPadWiiController* controller = &mWiiControllers[i];
      if (controller->isPressed(0x1)) {
        isPressed = true;
        setControllerInline(&mMaster, CONTROLLER_TYPE_WII, i, false);
        break;
      }
    }
    if (!isPressed) {
      for (u8 i = 0; i < 4; i++) {
        KPadGCController* controller = &mGCControllers[i];
        if (controller->isPressed(0x1)) {
          isPressed = true;
          setControllerInline(&mMaster, CONTROLLER_TYPE_GC, i, false);
          break;
        }
      }
    }
  } else {
    isPressed = true;
  }
  return isPressed;
}

bool KPadDirector::setPlayerToMasterController(u8 playerIdx) {
  if (mMaster.getControlSource() != CONTROL_SOURCE_UNKNOWN) {
    eControllerType type = getControllerType(mMaster.getControlSource());
    int chan = mMaster.getChan();
    bool isSet = false;
    switch (type) {
    case CONTROLLER_TYPE_WII: {
      KPadWiiController* controller = &mWiiControllers[(u8)chan];
      if (controller->mIsConnected) {
        mPlayers[playerIdx].setController(controller, nullptr);
        mPlayers[playerIdx].saveController();
        isSet = true;
      }
      break;
    }
    case CONTROLLER_TYPE_GC: {
      KPadGCController* controller = &mGCControllers[(u8)chan];
      if (controller->mIsConnected) {
        mPlayers[playerIdx].setController(controller, nullptr);
        mPlayers[playerIdx].saveController();
        isSet = true;
      }
      break;
    }
    }
    return isSet;
  }
  return false;
}

void KPadDirector::resetMasterController() {
  mMaster.setController(&mDummyController, nullptr);
}

bool KPadDirector::initPlayerController(u8 playerIdx, bool noSet) {
  bool isPressed = false;
  if (mPlayers[playerIdx].getControlSource() == CONTROL_SOURCE_UNKNOWN) {
    for (u8 i = 0; i < 4; i++) {
      KPadWiiController* controller = &mWiiControllers[i];
      bool isUsed = false;
      for (u8 j = 0; j < 4 && !isUsed; j++) {
        if (playerIdx != j && mPlayers[j].mController == controller) {
          isUsed = true;
        }
      }
      if (!isUsed && controller->getControlSource() != CONTROL_SOURCE_GHOST &&
          controller->isPressed(0x1)) {
        isPressed = true;
        setControllerInline(&mPlayers[playerIdx], CONTROLLER_TYPE_WII, i, noSet);
        break;
      }
    }
    if (!isPressed) {
      for (u8 i = 0; i < 4; i++) {
        KPadGCController* controller = &mGCControllers[i];
        bool isUsed = false;
        for (u8 j = 0; j < 4 && !isUsed; j++) {
          if (playerIdx != j && mPlayers[j].mController == controller) {
            isUsed = true;
          }
        }
        if (!isUsed && controller->isPressed(0x1)) {
          isPressed = true;
          setControllerInline(&mPlayers[playerIdx], CONTROLLER_TYPE_GC, i, noSet);
          break;
        }
      }
    }
  } else {
    isPressed = true;
  }
  return isPressed;
}

bool KPadDirector::setMasterToPlayerController(u8 playerIdx) {
  if (mPlayers[playerIdx].getControlSource() != CONTROL_SOURCE_UNKNOWN) {
    eControllerType type = getControllerType(mPlayers[playerIdx].getControlSource());
    int chan = mPlayers[playerIdx].getChan();
    return setControllerInline(&mMaster, type, chan, false);
  }
  return false;
}

void KPadDirector::resetPlayerController(u8 playerIdx) {
  mPlayers[playerIdx].setController(&mDummyController, nullptr);
}

void KPadDirector::resetPlayerControllers() {
  for (u8 i = 0; i < 4; i++) {
    mPlayers[i].setController(&mDummyController, nullptr);
  }
}

u8 KPadDirector::initPlayerControllers() {
  u8 count = 0;
  for (u8 i = 0; i < 4; i++) {
    KPadWiiController* controller = &mWiiControllers[i];
    if (controller->mIsConnected) {
      mPlayers[count].setController(controller, nullptr);
      mPlayers[count].saveController();
      count++;
    }
  }
  if (count < 4) {
    for (u8 i = 0; i < 4; i++) {
      KPadGCController* controller = &mGCControllers[i];
      if (controller->mIsConnected) {
        mPlayers[count].setController(controller, nullptr);
        mPlayers[count].saveController();
        count++;
        if (count >= 4) {
          break;
        }
      }
    }
  }
  for (u8 i = count; i < 4; i++) {
    mPlayers[i].setController(&mDummyController, nullptr);
    mPlayers[i].saveController();
  }
  return count;
}

void KPadDirector::setPlayerController(u8 playerIdx,
                                       eControlSource controlSource,
                                       u8 controllerIdx) {
  switch (getControllerType(controlSource)) {
  case CONTROLLER_TYPE_GC:
    mPlayers[playerIdx].setController(&mGCControllers[controllerIdx], nullptr);
    break;
  case CONTROLLER_TYPE_WII:
    mPlayers[playerIdx].setController(&mWiiControllers[controllerIdx], nullptr);
    break;
  }
  mPlayers[playerIdx].saveController();
}

void KPadDirector::setGhostController(u8 playerIdx) {
  mPlayers[playerIdx].setGhostController(&mGhostControllers[playerIdx], nullptr,
                                         mPlayers[playerIdx].getDriftIsAuto());
}

void KPadDirector::setGhostController(u8 playerIdx, u16* ghostBuffer,
                                      bool driftIsAuto) {
  mPlayers[playerIdx].setGhostController(&mGhostControllers[playerIdx],
                                         ghostBuffer, driftIsAuto);
}

void KPadDirector::refreshPlayerController(u8 playerIdx) {
  mPlayers[playerIdx].refreshController();
}

void KPadDirector::lockGhostProxies() {
  for (int i = 0; i < 4; i++) {
    mPlayers[i].mIsLocked = true;
  }
}

void KPadDirector::startGhostProxies() {
  for (int i = 0; i < 4; i++) {
    mPlayers[i].startGhostProxy();
  }
}

void KPadDirector::endGhostProxy(u8 playerIdx) {
  mPlayers[playerIdx].endGhostProxy();
}

void KPadDirector::endGhostProxies() {
  for (int i = 0; i < 4; i++) {
    mPlayers[i].endGhostProxy();
  }
}

int KPadDirector::getPadStatus(u8 padIdx, PADStatus* dest) {
  if (dest != nullptr) {
    *dest = mPadStatuses[padIdx];
  }
  switch (mPadStatuses[padIdx].err) {
  case 0:
    return PAD_STATUS_OK;
  case -1:
    return PAD_STATUS_NO_CONTROLLER;
  default:
    return PAD_STATUS_NOT_READY;
  }
}

void KPadDirector::loadRumbleSettings() {
  void* krm =
      ResourceManager::getInstance()->getFile(0, "/vibration.krm", nullptr);
  if (krm != nullptr) {
    mRumbleSettings.load(krm);
  }
}

void KPadDirector::unloadRumbleSettings() {
  if (mRumbleSettings.mRaw != nullptr) {
    mRumbleSettings.load(nullptr);
  }
}

void KPadDirector::syncDeviceCallbackImpl(s32 result) {
  if (result != 1) {
    return;
  }
  switch (mSyncState) {
  case SYNC_STATE_IDLE:
  case SYNC_STATE_SYNCING:
    mSyncState = SYNC_STATE_IDLE;
    break;
  case SYNC_STATE_STARTING:
    mSyncState = SYNC_STATE_SYNCING;
    break;
  case SYNC_STATE_STOPPING:
    mSyncState = SYNC_STATE_IDLE;
    break;
  }
}

int KPadDirector::startSync() {
  if (mSyncState != SYNC_STATE_IDLE) {
    return 2;
  }
  if (!WPADStartSyncSimple()) {
    return 1;
  }
  mSyncState = SYNC_STATE_SYNCING;
  return 0;
}

int KPadDirector::stopSync() {
  if (mSyncState != SYNC_STATE_SYNCING) {
    return 2;
  }
  if (!WPADStopSimpleSync()) {
    return 1;
  }
  mSyncState = SYNC_STATE_STOPPING;
  return 0;
}

void KPadDirector::enableDpds(bool* prevStates) {
  KPadController* controller;
  for (u8 i = 0; i < 4; i++) {
    controller = &mWiiControllers[i];
    prevStates[i] = controller->isDpdEnabled();
    controller->setDpdEnabled(true);
  }
}

void KPadDirector::restoreDpds(bool* prevStates) {
  for (u8 i = 0; i < 4; i++) {
    mWiiControllers[i].setDpdEnabled(prevStates[i]);
  }
}

void KPadDirector::requestPlayerRumble(int playerIdx, int id, u32 strength) {
  spInstance->mPlayers[playerIdx].requestRumble(id, true, strength);
}

void KPadDirector::requestPlayerRumbleFrames(int playerIdx, u32 frames,
                                             bool replace, f32 strength) {
  spInstance->mPlayers[playerIdx].requestRumbleFrames(frames, replace,
                                                      strength);
}

void KPadDirector::requestPlayerRumbleFrames2(int playerIdx, u32 frames,
                                              bool replace, f32 strength) {
  spInstance->mPlayers[playerIdx].requestRumbleFrames2(frames, replace,
                                                       strength);
}

void KPadDirector::stopAllMotors2() {
  for (u8 i = 0; i < 4; i++) {
    mGCControllers[i].stopMotorHard();
  }
  for (u8 i = 0; i < 4; i++) {
    mWiiControllers[i].stopMotorHard();
  }
}

bool KPadDirector::unk80524A50() { return false; }

void KPadAIController::calcInner(KPadRaceInputState* raceInputState,
                                 KPadUIInputState* uiInputState) {
  *raceInputState = mAIRaceInputState;
  raceInputState->mIsValid = true;
}

} // namespace System
