#pragma once

#include <rk_types.h>

#include <rk_common.h>

#include <decomp.h>

#include <rvl/pad/pad.h>

#include <system/KPadController.hpp>
#include <system/Rumble.hpp>

namespace System {
class KPadDirector {
public:
  enum eControllerType {

    //! @brief Wiimote, Nunchuck or Classic
    CONTROLLER_TYPE_WII = 0,

    //! @brief Gamecube
    CONTROLLER_TYPE_GC = 1,

    CONTROLLER_TYPE_OTHER = 3,
  };

  //! @brief Results of `getPadStatus`.
  enum ePadStatus {
    PAD_STATUS_OK = 0,
    PAD_STATUS_NOT_READY = 1,
    PAD_STATUS_NO_CONTROLLER = 2,
  };

  //! @brief State of the Wii Remote synchronization.
  enum eSyncState {
    SYNC_STATE_IDLE = 0,
    SYNC_STATE_STARTING = 1,
    SYNC_STATE_SYNCING = 2,
    SYNC_STATE_STOPPING = 3,
  };

public:
  static KPadDirector* spInstance;

  static KPadDirector* createInstance();
  static void destroyInstance();

  void setStickClamp();
  static void resetPointerParams();

  static void syncDeviceCallback(s32 result);

  static eControllerType getControllerType(eControlSource controlSource);

  static void requestPlayerRumble(int playerIdx, int id, u32 strength);
  static void requestPlayerRumbleFrames(int playerIdx, u32 frames, bool replace,
                                        f32 strength);
  static void requestPlayerRumbleFrames2(int playerIdx, u32 frames,
                                         bool replace, f32 strength);

  static bool unk80524A50();

public:
  KPadDirector();
  virtual ~KPadDirector();                        // [vt+0x08]

  void initialize();

  void resetPlayersActivityStatus();
  bool checkPlayerActivityStatus(u8 playerIdx,
                                 u16 maxInactiveFrames,
                                 u16 maxDisconnectedFrames);

  void reset();
  void reset2(); // inlined in reset

  void stopAllMotors();
  void stopAllMotors2(); // stop gc motors first instead of wii motors first...

  static void setPaused(bool isPaused) {
    if (isPaused != spInstance->mIsPaused) {
      spInstance->mIsPaused = isPaused;
    }
  }

  static void setRaceInputDisabled(bool isDisabled) {
    if (isDisabled != spInstance->mIsRaceInputDisabled) {
      spInstance->mIsRaceInputDisabled = isDisabled;
    }
  }

  void readPads();

  void calcControllers(bool isPaused);
  void calc();

  bool setController(KPad* dest, eControllerType type,
                     u8 playerIdx, bool noSet);
  bool copyController(KPad* dest, const KPad* source, bool noSet);

  bool initMasterController();
  bool setPlayerToMasterController(u8 playerIdx);
  void resetMasterController();

  bool initPlayerController(u8 playerIdx, bool noSet = false);
  bool setMasterToPlayerController(u8 playerIdx);
  void resetPlayerController(u8 playerIdx);
  void resetPlayerControllers();
  u8 initPlayerControllers();
  void setPlayerController(u8 playerIdx, eControlSource controlSource,
                           u8 controllerIdx);

  void setGhostController(u8 playerIdx);
  void setGhostController(u8 playerIdx, u16* ghostBuffer, bool driftIsAuto);

  void refreshPlayerController(u8 playerIdx);

  //! @brief Go back to the controller that was last saved.
  void restorePlayerController(u8 playerIdx) {
    mPlayers[playerIdx].mController = mPlayers[playerIdx].mController3;
  }

  eControlSource getPlayerControlSource(u8 playerIdx) const {
    return mPlayers[playerIdx].getControlSource();
  }

  KPadWiiController* getWiiController(u8 idx) { return &mWiiControllers[idx]; }

  void lockGhostProxies();
  void startGhostProxies();
  void endGhostProxy(u8 playerIdx);
  void endGhostProxies();

  int getPadStatus(u8 padIdx, PADStatus* dest = nullptr);

  void loadRumbleSettings();
  void unloadRumbleSettings();

  void syncDeviceCallbackImpl(s32 result); // inlined in syncDeviceCallback
  int startSync();
  int stopSync();

  void enableDpds(bool* prevStates);
  void restoreDpds(bool* prevStates);

private:
  //! @brief Give `dest` the controller if it is connected.
  bool setControllerInline(KPad* dest, eControllerType type, u8 controllerIdx,
                           bool noSet) {
    bool isSet = false;
    switch (type) {
    case CONTROLLER_TYPE_WII: {
      KPadWiiController* controller = &mWiiControllers[controllerIdx];
      if (controller->mIsConnected) {
        if (!noSet) {
          dest->setController(controller, nullptr);
        }
        dest->saveController();
        isSet = true;
      }
      break;
    }
    case CONTROLLER_TYPE_GC: {
      KPadGCController* controller = &mGCControllers[controllerIdx];
      if (controller->mIsConnected) {
        if (!noSet) {
          dest->setController(controller, nullptr);
        }
        dest->saveController();
        isSet = true;
      }
      break;
    }
    }
    return isSet;
  }

  bool copyControllerInline(KPad* dest, const KPad* source, bool noSet) {
    eControllerType type = getControllerType(source->getControlSource());
    int chan = source->getChan();
    return setControllerInline(dest, type, chan, noSet);
  }

public:
  KPadPlayer mPlayers[4];                         // [this+0x0004]
  KPadAI mAIs[MAX_PLAYER_COUNT];                  // [this+0x03b4]
  KPad mMaster;                                   // [this+0x15b4]
  bool mIsRaceInputDisabled;                      // [this+0x168c]
  u8 _168d;
  u8 _168e;
  u8 _168f;
  KPadDummyController mDummyController;           // [this+0x1690]
  KPadWiiController mWiiControllers[4];           // [this+0x1720]
  KPadGCController mGCControllers[4];             // [this+0x3ba0]
  KPadGhostController mGhostControllers[4];       // [this+0x3e60]
  RumbleSettings mRumbleSettings;                 // [this+0x4100]
  u8 _4110[0x10];
  PADStatus mPadStatuses[4];                      // [this+0x4120]
  u32 _4150;
  bool mIsPaused;                                 // [this+0x4154]
  bool mIsMirror;                                 // [this+0x4155]
  bool mChecksActivity;                           // [this+0x4156]
  u8 _4157;
  s32 mSyncState;                                 // [this+0x4158]
};

static_assert(sizeof(KPadDirector) == 0x415c);
} // namespace System
