#pragma once

#include <rk_types.h>

#include <decomp.h>

#include <egg/math/eggVector.hpp>

#include <string.h>

#include <egg/core/eggHeap.hpp>

#include <rvl/kpad/kpad.h>
#include <rvl/pad/pad.h>
#include <rvl/wpad/wpad.h>

#include <system/GhostWriter.hpp>

namespace System {

class GhostWriter;
class MotionController;
class Rumble;
class RumbleManager;

////////// INPUT STATE /////////////////

struct KPadRaceInputState {
  enum eTrick {
    UP_TRICK    = 1,
    DOWN_TRICK  = 2,
    LEFT_TRICK  = 3,
    RIGHT_TRICK = 4,
  };

  inline KPadRaceInputState() { reset(); }
  virtual ~KPadRaceInputState() {}                // [vt+0x08]

  void reset();

  bool operator==(const KPadRaceInputState& rhs) const;

  f32 getStickX() const { return mStick.x; }
  f32 getStickY() const { return mStick.y; }

  void setStickXMirrored(u8 x);
  void setStickXUnmirrored(u8 x);
  void setStickY(u8 y);
  void setTrick(eTrick trick);

  u16 mButtons;                                   // [this+0x04]
  u16 mButtonsRaw;                                // [this+0x06]
  EGG::Vector2f mStick;                           // [this+0x08]
  u8 mStickXRaw;                                  // [this+0x10]
  u8 mStickYRaw;                                  // [this+0x11]
  u8 mTrick;                                      // [this+0x12]
  u8 mTrickRaw;                                   // [this+0x13]
  struct {                                        // [this+0x14]
    bool mIsValid: 1;
    bool mFlags_1: 1;
    bool mFlags_2: 1;
    bool mFlags_3: 1;
    bool mFlags_4: 1;
    bool mFlags_5: 1;
    bool mFlags_6: 1;
    bool mFlags_7: 1;
  };
};

static_assert(sizeof(KPadRaceInputState) == 0x18);

struct KPadUIInputState {
  inline KPadUIInputState() { init<KPadUIInputState>(); }
  virtual ~KPadUIInputState() {}                  // [vt+0x08]

  void reset();

  void setStickXMirrored(u8 x);
  void setStickY(u8 y);

  //! @brief Set every input to neutral. `T` qualifies the access to the first
  //! flag: only outside of constructors is it stored separately.
  template <class T>
  void init() {
    mButtons = 0;
    mButtonsRaw = 0;
    mStick.y = 0.0f;
    mStick.x = 0.0f;
    mStickXRaw = 7;
    mStickYRaw = 7;
    static_cast<T*>(this)->mFlags_0 = 0;
    mPointerPos.x = -1.f;
    mPointerPos.y = -1.f;
    mPointerHorizontal.y = 0.f;
    mPointerHorizontal.x = 0.f;
    mPointerDist = 0.f;
    mFlags_1 = 0;
  }

  u16 mButtons;                                   // [this+0x04]
  u16 mButtonsRaw;                                // [this+0x06]
  EGG::Vector2f mStick;                           // [this+0x08]
  EGG::Vector2f _10;                              // [this+0x10]
  u8 mStickXRaw;                                  // [this+0x18]
  u8 mStickYRaw;                                  // [this+0x19]
  EGG::Vector2f mPointerPos;                      // [this+0x1c]
  EGG::Vector2f mPointerHorizontal;               // [this+0x24]
  float mPointerDist;                             // [this+0x2c]
  struct {                                        // [this+0x30]
    u8 mFlags_0: 1; // is valid
    u8 mFlags_1: 1; // pointer is valid
    u8 mFlags_2: 1;
    u8 mFlags_3: 1;
    u8 mFlags_4: 1;
    u8 mFlags_5: 1;
    u8 mFlags_6: 1;
    u8 mFlags_7: 1;
  };
};

static_assert(sizeof(KPadUIInputState) == 0x34);

////////// BUTTONS //////////////////////

enum eCoreButton {
  CORE_BUTTON_LEFT   = 0x0001,
  CORE_BUTTON_RIGHT  = 0x0002,
  CORE_BUTTON_DOWN   = 0x0004,
  CORE_BUTTON_UP     = 0x0008,
  CORE_BUTTON_PLUS   = 0x0010,
  CORE_BUTTON_2      = 0x0100,
  CORE_BUTTON_1      = 0x0200,
  CORE_BUTTON_B      = 0x0400,
  CORE_BUTTON_A      = 0x0800,
  CORE_BUTTON_MINUS  = 0x1000,
  FREESTYLE_BUTTON_C = 0x4000,
  CORE_BUTTON_HOME   = 0x8000,
};

enum eClassicButton {
  CLASSIC_BUTTON_UP    = 0x0001,
  CLASSIC_BUTTON_LEFT  = 0x0002,
  CLASSIC_TRIGGER_ZR   = 0x0004,
  CLASSIC_BUTTON_X     = 0x0008,
  CLASSIC_BUTTON_A     = 0x0010,
  CLASSIC_BUTTON_B     = 0x0040,
  CLASSIC_TRIGGER_R    = 0x0200,
  CLASSIC_BUTTON_PLUS  = 0x0400,
  CLASSIC_BUTTON_HOME  = 0x0800,
  CLASSIC_BUTTON_MINUS = 0x1000,
  CLASSIC_TRIGGER_L    = 0x2000,
  CLASSIC_BUTTON_DOWN  = 0x4000,
  CLASSIC_BUTTON_RIGHT = 0x8000,
};

////////// CONTROLLER //////////////////

enum eControlSource {
  CONTROL_SOURCE_UNKNOWN    = -1,

  //! @brief Wiimote
  //!
  CONTROL_SOURCE_CORE       = 0,

  //! @brief Wiimote+Nunchuck
  //!
  CONTROL_SOURCE_FREESTYLE  = 1,

  //! @brief Classic controller
  //!
  CONTROL_SOURCE_CLASSIC    = 2,

  //! @brief Gamecube controller
  //!
  CONTROL_SOURCE_GAMECUBE   = 3,

  CONTROL_SOURCE_GHOST      = 4,

  CONTROL_SOURCE_AI         = 5,
};

class KPadController {
public:
  KPadController();
  virtual ~KPadController() {}                    // [vt+0x08]

  void calc();

  //! @brief [vt+0x0c] Called by `calc`.
  //!
  virtual void calcInner(KPadRaceInputState* raceInputState,
                         KPadUIInputState* uiInputState) = 0;

  // [vt+0x10]
  virtual eControlSource getControlSource() { return CONTROL_SOURCE_UNKNOWN; }
  virtual bool isRumbleEnabled() { return false; }  // [vt+0x14]
  virtual void startMotor() {}                      // [vt+0x18]
  virtual void stopMotor() {}                       // [vt+0x1c]
  virtual void stopMotorHard() {}                   // [vt+0x20]
  virtual f32 getStreamSize() const { return 0.0f; }      // [vt+0x24]
  virtual void setDpdEnabled(bool) {}               // [vt+0x28]
  virtual bool isDpdEnabled() const { return false; }     // [vt+0x2c]
  virtual u32 updateBatteryStatus();                // [vt+0x30]
  virtual int getChan() { return -1; }              // [vt+0x34]
  virtual void setDriftIsAuto(bool isAuto) { mDriftIsAuto = isAuto; } // [vt+0x38]
  virtual const void* vf_3c();                      // [vt+0x3c]
  virtual u32 getBatteryLevelAsync() { return 2; }  // [vt+0x40]
  virtual void reset(bool driftIsAuto) {            // [vt+0x44]
    setDriftIsAuto(driftIsAuto);
    mRaceInputState.reset();
  }

  //! @brief Whether any of the UI `buttons` was pressed this frame.
  bool isPressed(u16 buttons) const {
    u16 pressed = mUIInputState.mButtons & ~mPrevUIInputState.mButtons;
    return pressed & buttons;
  }

public:
  KPadRaceInputState mRaceInputState;             // [this+0x04]
  KPadUIInputState mUIInputState;                 // [this+0x1c]
  bool mIsConnected;                              // [this+0x50]
  bool mDriftIsAuto;                              // [this+0x51]
  u8 _52;
  u8 _53;
  u32 mBattery;                                   // [this+0x54]
  bool mOutOfBattery;                             // [this+0x58]
  u8 _59;
  u8 _5a;
  u8 _5b;
  KPadUIInputState mPrevUIInputState;             // [this+0x5c]
};

static_assert(sizeof(KPadController) == 0x90);

class KPadWiiController : public KPadController {
public:
  KPadWiiController();
  virtual ~KPadWiiController() {};                // [vt+0x08]

  //! @brief [vt+0x0c]
  void calcInner(KPadRaceInputState* raceInputState,
                 KPadUIInputState* uiInputState) override;

  // [vt+0x10]
  eControlSource getControlSource() override { return mControlSource; }
  int getChan() override { return mChan; }        // [vt+0x34]
  // [vt+0x2c]
  bool isDpdEnabled() const override { return WPADIsDpdEnabled(mChan) == true; }
  // [vt+0x14]
  bool isRumbleEnabled() override { return mType != 2; }
  // [vt+0x18]
  void startMotor() override { WPADControlMotor(mChan, WPAD_MOTOR_RUMBLE); }
  // [vt+0x1c]
  void stopMotor() override { WPADControlMotor(mChan, WPAD_MOTOR_STOP); }
  void stopMotorHard() override { stopMotor(); }  // [vt+0x20]
  void setDpdEnabled(bool enabled) override;      // [vt+0x28]
  u32 getBatteryLevelAsync() override;            // [vt+0x40]
  void reset(bool driftIsAuto) override;          // [vt+0x44]

private:

  // Calc inputs for Classic
  void calcClassic(const KPADUnifiedWpadStatus* kpadUnifiedWpadStatus,
                   KPadRaceInputState* raceInputState,
                   KPadUIInputState* uiInputState);

  // Convert race input to UI input for Wiimote
  void raceToUIInputCore(KPadUIInputState* dst, KPadRaceInputState* src);

  // Convert race input to UI input for Nunchuck
  void raceToUIInputFreestyle(KPadUIInputState* dst, KPadRaceInputState* src);

  // Callback used in `getBatteryLevelAsync`
  static void updateBatteryCallback(s32 chan, s32 result);

  // Inlined in `updateBatteryCallback`
  void updateBattery(int result);

public:
  KPADStatus mKpadStatuses[0x10];                 // [this+0x090]
  int mKpadStatusCount;                           // [this+0x8d0]
  int mChan;                                      // [this+0x8d4]
  int mType;                                      // [this+0x8d8]
  eControlSource mControlSource;                  // [this+0x8dc]
  WPADInfo mWpadInfo;                             // [this+0x8e0]
  u16 mPrevClassicButtons;                        // [this+0x8f8]
  u16 _8fa;
  u16 mBusyFrames;                                // [this+0x8fc]
  u16 mUnknownTypeFrames;                         // [this+0x8fe]
  u32 mWpadType;                                  // [this+0x900]
  bool mClassicIsInDrift;                         // [this+0x904]
  u8 _905;
  u16 mPointerLostFrames;                         // [this+0x906]
  EGG::Vector2f mPointerPos;                      // [this+0x908]
  EGG::Vector2f mPointerHorizontal;               // [this+0x910]
  f32 mPointerDist;                               // [this+0x918]
  MotionController* mMotionController;            // [this+0x91c]
};

static_assert(sizeof(KPadWiiController) == 0x920);

class KPadGCController : public KPadController {
public:
  KPadGCController();
  virtual ~KPadGCController() {}                  // [vt+0x08]

  //! @brief [vt+0x0c]
  void calcInner(KPadRaceInputState* raceInputState,
                 KPadUIInputState* uiInputState) override;

  // [vt+0x10]
  eControlSource getControlSource() override { return CONTROL_SOURCE_GAMECUBE; }
  int getChan() override { return mChan; }        // [vt+0x34]
  bool isRumbleEnabled() override;                // [vt+0x14]
  // [vt+0x18]
  void startMotor() override { PADControlMotor(mChan, PAD_MOTOR_RUMBLE); }
  // [vt+0x1c]
  void stopMotor() override { PADControlMotor(mChan, PAD_MOTOR_STOP); }
  // [vt+0x20]
  void stopMotorHard() override { PADControlMotor(mChan, PAD_MOTOR_STOP_HARD); }
  void reset(bool driftIsAuto) override;          // [vt+0x44]

public:
  PADStatus mPadStatus;                           // [this+0x90]
  int mChan;                                      // [this+0x9c]
  EGG::Vector2f mSubstick;                        // [this+0xa0]
  u16 mPrevButtons;                               // [this+0xa8]
  bool mIsInDrift;                                // [this+0xaa]
  u8 _ab;
  u16 _ac;
  u8 _ae;
  u8 _af;
};

static_assert(sizeof(KPadGCController) == 0xb0);

////////// GHOST CONTROLLER ////////////

class KPadGhostController : public KPadController {
public:
  KPadGhostController();
  virtual ~KPadGhostController();                 // [vt+0x08]

  //! @brief [vt+0x0c]
  void calcInner(KPadRaceInputState* raceInputState,
                 KPadUIInputState* uiInputState) override;

  // [vt+0x10]
  eControlSource getControlSource() override { return CONTROL_SOURCE_GHOST; }
  f32 getStreamSize() const override;                   // [vt+0x24]
  void setDriftIsAuto(bool) override {}           // [vt+0x38]
  void reset(bool driftIsAuto) override;          // [vt+0x44]

  bool hasGhostBuffer() const;
  void readGhostBuffer(u16* buttonsData, bool isAuto);

public:
  u16* mGhostBuffer;                              // [this+0x90]
  KPadGhostButtonsStream* mButtonsStreams[3];     // [this+0x94]
  u8 _a0;
  u8 _a1;
  u8 _a2;
  u8 _a3;
  u8 _a4;
  u8 _a5;
  bool mIsPlaying;                                // [this+0xa6]
  u8 _a7;
};

static_assert(sizeof(KPadGhostController) == 0xa8);

class KPadDummyController : public KPadController {
public:
  KPadDummyController();
  virtual ~KPadDummyController() {}               // [vt+0x08]

  //! @brief [vt+0x0c] Do nothing.
  //!
  void calcInner(KPadRaceInputState* raceInputState,
                 KPadUIInputState* uiInputState) override {}
};

class KPadAIController : public KPadController {
public:
  virtual ~KPadAIController() {}                  // [vt+0x08]

  //! @brief [vt+0x0c] Copy `mAIRaceInputState` into `raceInputState`.
  //!
  void calcInner(KPadRaceInputState* raceInputState,
                 KPadUIInputState* uiInputState) override;

  // [vt+0x10]
  eControlSource getControlSource() override { return CONTROL_SOURCE_AI; }

public:
  KPadRaceInputState mAIRaceInputState;           // [this+0x90]
};

static_assert(sizeof(KPadAIController) == 0xa8);

////////// KPAD ////////////////////////

struct KPadControllerInfo {
  eControlSource mControlSource;                  // [this+0x00]
  struct Addr {
    u8 mBytes[6];

    Addr() { memset(mBytes, 0, sizeof(mBytes)); }
    bool getDevAddr(int chan);
    bool operator==(const Addr& rhs) const;
  } mWiimoteAddr;                                 // [this+0x04]
  int mChan;                                      // [this+0x0c]

  KPadControllerInfo() : mChan(-1) {}
  void init(KPadController* controller);
  bool operator==(const KPadControllerInfo& rhs) const;
};

class KPad {
public:
  //! @brief Value of `mRumbleId` while no looping rumble is active.
  static const int NO_RUMBLE = 0x2c;

  KPad();
  virtual ~KPad() {}                              // [vt+0x08]

  virtual void calc(bool isPaused);               // [vt+0x0c]
  virtual void reset();                           // [vt+0x10]
  // [vt+0x14]
  virtual void setInputState(const KPadRaceInputState*) {}
  virtual u16* getRecordedBuffer() { return nullptr; } // [vt+0x18]
  virtual u32 getRecordedBufferSize() { return 0; }    // [vt+0x1c]
  virtual void initRumbleManagers();              // [vt+0x20]

  void setDriftIsAuto(u16 isAuto);

  void setController(KPadController* controller, KPadController* controller2);

  //! @brief Play entry `id` of vibration.krm.
  void requestRumble(int id, bool replace, f32 strength);
  void requestRumble(KPadController* controller, int id, bool replace,
                     f32 strength);

  //! @brief Rumble for a number of frames.
  void requestRumbleFrames(u32 frames, bool replace, f32 strength);
  void requestRumbleFrames(KPadController* controller, u32 frames, bool replace,
                           f32 strength) const;
  void requestRumbleFrames2(u32 frames, bool replace, f32 strength);
  void requestRumbleFrames2(KPadController* controller, u32 frames,
                            bool replace, f32 strength) const;
  void stopAllRumble();

  void startMotor();
  void stopMotor();
  void stopMotorHard();

  eControlSource getControlSource() const {
    return mController ? mController->getControlSource()
                       : CONTROL_SOURCE_UNKNOWN;
  }

  int getChan() const { return mController2 ? mController2->getChan() : -1; }

  bool hasController() const { return mController != nullptr; }

  //! @brief Remember the current controller and its identity.
  void saveController() {
    mController3 = mController;
    mControllerInfo.init(mController);
  }

  bool getDriftIsAuto() const {
    return mController ? mController->mDriftIsAuto : false;
  }

  void clearRumble() {
    mRumbleId = NO_RUMBLE;
    mRumble = nullptr;
    mRumbleFrames = -1;
  }

public:
  KPadController* mController;                    // [this+0x04]
  KPadController* mController2;                   // [this+0x08]
  KPadController* mController3;                   // [this+0x0c]
  int mRumbleId;                                  // [this+0x10]
  s8 mRumbleFrames;                               // [this+0x14]
  Rumble* mRumble;                                // [this+0x18]
  s8 _1c;
  RumbleManager* mRumbleManager;                  // [this+0x20]
  RumbleManager* mRumbleManager2;                 // [this+0x24]
  KPadRaceInputState mRaceInputState;             // [this+0x28]
  KPadRaceInputState mPrevRaceInputState;         // [this+0x40]
  KPadUIInputState mUIInputState;                 // [this+0x58]
  KPadUIInputState mPrevUIPInputState;            // [this+0x8c]
  u16 mDriftIsAuto;                               // [this+0xc0]
  u16 mInactivityFrames;                          // [this+0xc2]
  u16 mDisconnectedFrames;                        // [this+0xc4]
  bool mWasPaused;                                // [this+0xc6]
  KPadControllerInfo mControllerInfo;             // [this+0xc8]
};

static_assert(sizeof(KPad) == 0xd8);

class KPadAI : public KPad {
public:
  KPadAI() { setController(&mAIController, nullptr); }
  virtual ~KPadAI() {}                            // [vt+0x08]

  // [vt+0x14]
  void setInputState(const KPadRaceInputState* raceInputState) override;

public:
  KPadAIController mAIController;                 // [this+0xd8]
};

static_assert(sizeof(KPadAI) == 0x180);

class KPadPlayer : public KPad {
public:
  KPadPlayer();
  virtual ~KPadPlayer();                          // [vt+0x08]

  void calc(bool isPaused) override;              // [vt+0x0c]
  void reset() override {                         // [vt+0x10]
    mGhostWriter->reset();
    mRecordedBuffer = nullptr;
    mRecordedBufferSize = 0;
    KPad::reset();
  }
  // [vt+0x18]
  u16* getRecordedBuffer() override { return mRecordedBuffer; }
  // [vt+0x1c]
  u32 getRecordedBufferSize() override { return mRecordedBufferSize; }

  void startGhostProxy();
  void endGhostProxy();

  void setGhostController(KPadGhostController* controller,
                          const u16* ghostBuffer, bool driftIsAuto);
  void refreshController();

public:
  u16* mGhostBuffer;                              // [this+0xd8]
  u16* mRecordedBuffer;                           // [this+0xdc]
  u32 mRecordedBufferSize;                        // [this+0xe0]
  bool mIsLocked;                                 // [this+0xe4]
  GhostWriter* mGhostWriter;                      // [this+0xe8]
};

static_assert(sizeof(KPadPlayer) == 0xec);
} // namespace System
