#pragma once

// Adapted from the CC0 EGG headers in doldecomp/ogws.

#include <rk_types.h>

#include <decomp.h>

#include <egg/core/eggDisposer.hpp>
#include <egg/core/eggHeap.hpp>
#include <egg/math/eggMatrix.hpp>
#include <nw4r/ut/utList.hpp>
#include <rvl/kpad/kpad.h>
#include <rvl/pad/pad.h>
#include <rvl/wpad/wpad.h>

extern "C" void KPADSetAccParam(s32 chan, f32 playRadius, f32 sensitivity);

namespace EGG {

class CoreController;
class ControllerRumbleMgr;

//! Heap array used by the controller managers (same shape as EGG::TBuffer).
template <typename T> class TControllerArray {
public:
  TControllerArray() : mSize(0), mBuffer(nullptr) {}
  virtual ~TControllerArray() {
    if (mBuffer != nullptr) {
      delete[] mBuffer;
      mBuffer = nullptr;
    }
  }
  virtual void allocate(int size, int initialize);
  virtual void allocate(int size, Heap* heap, int initialize);
  virtual void onAllocate(Heap* heap);
  virtual void errRangeOver() {}

  bool isRangeValid(int index) const { return index >= 0 && index < mSize; }
  int getSize() const { return mSize; }

  int checkIndex(int index) {
    if (!isRangeValid(index)) {
      errRangeOver();
    }
    return index;
  }

  T& operator()(int index) { return mBuffer[checkIndex(index)]; }

  int mSize;
  T* mBuffer;
};

enum eCoreDevType { cDEV_NOT_FOUND = 0xfd };

struct CoreControllerConnectArg {
  s32 chan;
  s32 result;
};

struct CoreControllerExtensionArg {
  eCoreDevType newDevType;
  eCoreDevType oldDevType;
  s32 chan;
};

template <typename T>
void TControllerArray<T>::allocate(int size, int initialize) {
  mSize = size;
  if (initialize) {
    mBuffer = new T[mSize];
  } else {
    mBuffer = new T[mSize];
  }
  onAllocate(nullptr);
}

template <typename T>
void TControllerArray<T>::allocate(int size, Heap* heap, int initialize) {
  mSize = size;
  if (heap == nullptr) {
    heap = Heap::getCurrentHeap();
  }
  if (initialize) {
    mBuffer = new (heap, 4) T[mSize];
  } else {
    mBuffer = new (heap, 4) T[mSize];
  }
  onAllocate(heap);
}

template <typename T> void TControllerArray<T>::onAllocate(Heap*) {}

class CoreControllerExtensionCallback {
public:
  virtual void onConnect(const CoreControllerExtensionArg& arg);
};

//! KPAD sample with the helpers EGG adds to it.
struct CoreStatus : public KPADStatus {
  u32 getFSStickButton() const;
  Vector3f getAccel() const;
};

class CoreController {
public:
  CoreController();

  virtual void setPosParam(f32 playRadius, f32 sensitivity) {
    KPADSetPosParam(mChannelID, playRadius, sensitivity);
  }
  virtual void setHoriParam(f32 playRadius, f32 sensitivity) {
    KPADSetHoriParam(mChannelID, playRadius, sensitivity);
  }
  virtual void setDistParam(f32 playRadius, f32 sensitivity) {
    KPADSetDistParam(mChannelID, playRadius, sensitivity);
  }
  virtual void setAccParam(f32 playRadius, f32 sensitivity) {
    KPADSetAccParam(mChannelID, playRadius, sensitivity);
  }
  virtual void beginFrame(PADStatus* status);
  virtual void endFrame();

  void sceneReset();
  Vector2f getDpdPos() const;
  void stopRumbleMgr();
  void calc_posture_matrix(Matrix34f& postureMtx, bool checkStable);
  Vector3f getAccel() const;

  const CoreStatus* getCoreStatus() const { return &mCoreStatus[0]; }

  void startMotor() { WPADControlMotor(mChannelID, 1); }
  void stopMotor() { WPADControlMotor(mChannelID, 0); }

  s32 mChannelID;
  u32 mFSStickHold;
  u32 mFSStickTrig;
  u32 mFSStickRelease;
  CoreStatus mCoreStatus[16];
  s32 mKPADReadLength;
  u8 mDeviceFlags;
  Vector3f mAccelPrev;
  Vector2f mDpdPosPrev;
  u32 mIdleFrames;
  u32 mSimpleRumblePattern;
  u8 mEnableSimpleRumble;
  s32 mSimpleRumbleFrame;
  u8 mSimpleRumbleSize;
  u8 mSimpleRumbleIndex;
  ControllerRumbleMgr* mRumbleMgr;
  Matrix34f mPostureMtx;
  Matrix34f mPostureMtxPrev;
  u8 mStableFlags;
  s32 mStableFrame;
  s32 mStableTimer[3];
  f32 mStableMag;
  Vector3f mStableAccel;
};

typedef CoreController* (*CoreControllerFactory)();
typedef void (*CoreControllerConnectCallback)(const CoreControllerConnectArg& arg);

class ControllerRumbleUnit {
public:
  enum {
    FLAG_USE_PATTERN = 1 << 0,
    FLAG_USE_POWER = 1 << 1,
    FLAG_POWER_LOOP = 1 << 2,
    FLAG_ENABLED = 1 << 3,
    FLAG_PATTERN_LOOP = 1 << 4,
    FLAG_PATTERN_TIMER = 1 << 5
  };

  virtual ~ControllerRumbleUnit() {}

  f32 calc();

  bool tstFlags(u8 flags) const { return mFlags & flags; }
  void clrFlags(u8 flags) { mFlags &= ~flags; }

  const char* mRumblePattern;
  const char* mRumblePatternPtr;
  int mRumbleFrame;
  f32 mRumblePower;
  f32 mRumbleValue;
  u8 mFlags;
};

class ControllerRumbleMgr {
public:
  virtual ~ControllerRumbleMgr() {}

  void stop();
  void calc();

  nw4r::ut::List mActiveUnitList;
  nw4r::ut::List mStoppedUnitList;
  CoreController* mController;
};

class CoreControllerMgr {
public:
  class Disposer_ : public Disposer {
  public:
    virtual ~Disposer_();
  };

private:
  Disposer_ mDisposer;

public:
  static CoreControllerMgr* createStaticInstance();
  static void destroyInstance();

  virtual void beginFrame(); // [vt+0x08]
  virtual void endFrame();   // [vt+0x0c]

  CoreControllerMgr();

  CoreController* getNthController(int index);

  static void connectCallback(s32 chan, s32 result);

  static CoreControllerMgr* spInstance;
  static CoreControllerFactory sCoreControllerFactory;
  static CoreControllerConnectCallback sConnectCallback;
  static bool sIsWPADAllocatorRegistered;
  static u32 sWPADWorkSize;

public:
  TControllerArray<CoreController*> mControllers;
  CoreControllerExtensionCallback* mExtensionCallback;
  TControllerArray<eCoreDevType> mDevTypes;
  u8 _030[0x60 - 0x30];
};

struct GCController {
  GCController() {}

  void attach(PADStatus* status) { mStatus = status; }

  void calc();

  PADStatus* mStatus;
  u16 mButtons;
};

class GCControllerMgr {
public:
  class Disposer_ : public Disposer {
  public:
    virtual ~Disposer_();
  };

  static GCControllerMgr* createStaticInstance();
  static void destroyInstance();

  GCControllerMgr();
  void calc();

  static GCControllerMgr* spInstance;

private:
  Disposer_ mDisposer;

public:
  TControllerArray<GCController> mControllers;
  PADStatus mStatus[4];
};

} // namespace EGG
