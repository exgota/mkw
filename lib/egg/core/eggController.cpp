// Adapted from the CC0 EGG sources in doldecomp/ogws.

#define VEC3_DTOR_INLINE
#include "eggController.hpp"

#include <egg/core/eggAllocator.hpp>
#include <egg/core/eggExpHeap.hpp>
#include <egg/core/eggSystem.hpp>
#include <rvl/vi.h>
#include <rvl/wpad/wpad.h>

extern "C" {
// fn_80217A40 constructs the controller and registers its destructor.
// Keep storage uninitialized while that startup routine is linked separately.
unsigned char lbl_80383710[0x10] __attribute__((aligned(4))); // registration record
unsigned char lbl_80383720[0x990] __attribute__((aligned(4))); // controller
}

extern "C" {
typedef void (*WPADConnectCallback)(s32 chan, s32 result);
typedef void* (*WPADAllocFunc)(u32 size);
typedef BOOL (*WPADFreeFunc)(void* block);
void WPADRegisterAllocator(WPADAllocFunc alloc, WPADFreeFunc free);
WPADConnectCallback WPADSetConnectCallback(s32 chan, WPADConnectCallback callback);
}

extern "C" const f32 lbl_80388AE0; // 0.0f
extern "C" const f32 lbl_80388AF4;
extern "C" const f32 lbl_80388AF0;
extern "C" const f32 lbl_80388AE8; // 1.0f
extern "C" const f32 lbl_80388AEC; // -1.0f

namespace EGG {

Vector2f subtract(const Vector2f& lhs, const Vector2f& rhs);
Vector3f subtract(const Vector3f& lhs, const Vector3f& rhs);

void CoreController::beginFrame(PADStatus*) {
  mKPADReadLength = KPADRead(mChannelID, mCoreStatus, 16);

  u32 type;
  switch (WPADProbe(mChannelID, &type)) {
  case 0:
    if (type == 0xfd) {
      mDeviceFlags &= ~1;
    } else {
      mDeviceFlags |= 1;
    }
    break;
  case -1:
    mDeviceFlags &= ~1;
    break;
  }

  if (mKPADReadLength > 0) {
    CoreStatus* coreStatus = &mCoreStatus[0];
    u32 stickHoldPrev = mFSStickHold;

    if (static_cast<int>(coreStatus->dev_type) == 1) {
      mFSStickHold = coreStatus->getFSStickButton();
    } else {
      mFSStickHold = 0;
    }

    mFSStickTrig = mFSStickHold & ~stickHoldPrev;
    mFSStickRelease = stickHoldPrev & ~mFSStickHold;

    coreStatus->hold |= (mFSStickHold & 0xf0000);
    coreStatus->trig |= (mFSStickTrig & 0xf0000);
    coreStatus->release |= (mFSStickRelease & 0xf0000);
  }

  mPostureMtxPrev.copyFrom(mPostureMtx);
  mStableFlags = 0;

  Vector3f accel = getAccel();

  for (int i = 0; i < 3; i++) {
    if ((&accel.x)[i] - (&mAccelPrev.x)[i] < mStableMag) {
      if (mStableFrame <= ++mStableTimer[i]) {
        mStableTimer[i] = mStableFrame;
        mStableFlags |= 1 << i;
        (&mStableAccel.x)[i] = (&accel.x)[i];
      }
    } else {
      mStableFlags &= ~(1 << i);
      mStableTimer[i] = 0;
    }
  }

  calc_posture_matrix(mPostureMtx, true);

  if (mEnableSimpleRumble) {
    if (mSimpleRumblePattern & 1 << mSimpleRumbleIndex) {
      startMotor();
    } else {
      stopMotor();
    }

    if (mSimpleRumbleIndex <= 0) {
      mSimpleRumbleIndex = mSimpleRumbleSize - 1;
    } else {
      mSimpleRumbleIndex--;
    }

    if (--mSimpleRumbleFrame == 0) {
      stopMotor();
      mEnableSimpleRumble = 0;
    }
  }

  if (mRumbleMgr != nullptr) {
    mRumbleMgr->calc();
  }

  bool idle = true;
  if (mCoreStatus[0].hold != 0) {
    idle = false;
  }
  if (idle) {
    Vector3f diff = subtract(mAccelPrev, getAccel());
    if (diff.x * diff.x + diff.y * diff.y + diff.z * diff.z > lbl_80388AF0) {
      idle = false;
    }
  }
  if (idle) {
    Vector2f diff = subtract(mDpdPosPrev, getDpdPos());
    if (diff.x * diff.x + diff.y * diff.y > lbl_80388AF4) {
      idle = false;
    }
  }
  if (idle) {
    if (mIdleFrames < 0x34bc0) {
      mIdleFrames++;
    }
  } else {
    mIdleFrames = 0;
  }
}

Vector2f subtract(const Vector2f& lhs, const Vector2f& rhs) {
  return Vector2f(lhs.x - rhs.x, lhs.y - rhs.y);
}

Vector3f subtract(const Vector3f& lhs, const Vector3f& rhs) {
  return Vector3f(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z);
}

void CoreController::endFrame() {
  mAccelPrev = getAccel();
  mDpdPosPrev = getDpdPos();
}

} // namespace EGG

namespace EGG {

CoreControllerMgr::Disposer_::~Disposer_() {
  CoreControllerMgr::destroyInstance();
}

CoreControllerMgr* CoreControllerMgr::createStaticInstance() {
  if (spInstance == nullptr) {
    spInstance = new CoreControllerMgr();
  }
  return spInstance;
}

void CoreControllerMgr::destroyInstance() {
  if (spInstance != nullptr) {
    CoreControllerMgr* instance = spInstance;
    spInstance = nullptr;
    delete instance;
  }
}

CoreControllerMgr* CoreControllerMgr::spInstance;
CoreControllerFactory CoreControllerMgr::sCoreControllerFactory;
CoreControllerConnectCallback CoreControllerMgr::sConnectCallback;
bool CoreControllerMgr::sIsWPADAllocatorRegistered;
u32 CoreControllerMgr::sWPADWorkSize = 0x32000;

CoreController* CoreControllerMgr::getNthController(int index) {
  return mControllers(index);
}

static Allocator* sAllocator;

static void* allocWPAD(u32 size) {
  return sAllocator->alloc(size);
}

static BOOL freeWPAD(void* block) {
  sAllocator->free(block);
  return TRUE;
}

void CoreControllerMgr::connectCallback(s32 chan, s32 result) {
  CoreControllerConnectArg arg;
  arg.chan = chan;
  arg.result = result;

  if (sConnectCallback != nullptr) {
    sConnectCallback(arg);
  }
}

CoreControllerMgr::CoreControllerMgr() {
  s32 channels[4] = {0, 1, 2, 3};

  if (!sIsWPADAllocatorRegistered) {
    ExpHeap* heap = ExpHeap::create(sWPADWorkSize, BaseSystem::sSystem->mRootHeapMem2, 0);
    sAllocator = new Allocator(heap, 0x20);
    WPADRegisterAllocator(allocWPAD, freeWPAD);
  }

  KPADInit();

  beginFrame();
  endFrame();

  VIWaitForRetrace();

  for (int i = 0; i < 4; i++) {
    WPADSetConnectCallback(channels[i], connectCallback);
  }

  mControllers.allocate(4, 0);

  for (int i = 0; i < 4; i++) {
    if (sCoreControllerFactory != nullptr) {
      mControllers(i) = sCoreControllerFactory();
    } else {
      mControllers.mBuffer[mControllers.checkIndex(i)] = new CoreController;
    }
  }

  mDevTypes.allocate(4, 0);

  for (int i = 0; i < 4; i++) {
    CoreController*& controller = mControllers(i);
    controller->mChannelID = channels[i];
    eCoreDevType& devType = mDevTypes(i);
    devType = cDEV_NOT_FOUND;
  }

  mExtensionCallback = nullptr;
}

void CoreControllerMgr::beginFrame() {
  for (int i = 0; i < mControllers.getSize(); i++) {
    mControllers(i)->beginFrame(nullptr);
  }
}

void CoreControllerMgr::endFrame() {
  for (int i = 0; i < mControllers.getSize(); i++) {
    mControllers(i)->endFrame();

    u32 devType;
    s32 result = WPADProbe(i, &devType);

    eCoreDevType coreType;
    if (result == 0) {
      coreType = static_cast<eCoreDevType>(devType);
    } else if (result == -1) {
      coreType = cDEV_NOT_FOUND;
    } else {
      continue;
    }

    if (mExtensionCallback != nullptr && coreType != mDevTypes(i)) {
      CoreControllerExtensionArg arg;
      arg.newDevType = coreType;
      arg.oldDevType = mDevTypes(i);
      arg.chan = i;

      mExtensionCallback->onConnect(arg);
    }

    mDevTypes(i) = coreType;
  }
}

GCControllerMgr::Disposer_::~Disposer_() {
  GCControllerMgr::destroyInstance();
}

GCControllerMgr* GCControllerMgr::createStaticInstance() {
  if (spInstance == nullptr) {
    spInstance = new GCControllerMgr();
  }
  return spInstance;
}

void GCControllerMgr::destroyInstance() {
  if (spInstance != nullptr) {
    GCControllerMgr* instance = spInstance;
    spInstance = nullptr;
    delete instance;
  }
}

GCControllerMgr* GCControllerMgr::spInstance;

GCControllerMgr::GCControllerMgr() {
  mControllers.allocate(4, 0);
  PADInit();

  for (int i = 0; i < 4; i++) {
    mControllers(i).attach(&mStatus[i]);
  }
}

void GCControllerMgr::calc() {
  for (int i = 0; i < 4; i++) {
    mControllers(i).calc();
  }

  PADRead(mStatus);
  PADClampCircle(mStatus);
}

void GCController::calc() {
  mButtons = mStatus->button;
}

f32 ControllerRumbleUnit::calc() {
  f32 result = lbl_80388AE0;

  if (tstFlags(FLAG_ENABLED)) {
    if (tstFlags(FLAG_USE_PATTERN)) {
      char ch = *++mRumblePatternPtr;

      if (ch == '\0') {
        if (tstFlags(FLAG_PATTERN_LOOP)) {
          mRumblePatternPtr = mRumblePattern;
        } else {
          clrFlags(FLAG_ENABLED);
        }
      } else {
        switch (ch) {
        case '*': {
          result = lbl_80388AE8;
        }
        case '-':
        default: {
          break;
        }
        }
      }

      if (tstFlags(FLAG_PATTERN_TIMER) && --mRumbleFrame <= 0) {
        clrFlags(FLAG_ENABLED);
      }

      return result;
    } else {
      mRumbleValue += mRumblePower;

      if (mRumbleValue >= lbl_80388AE8) {
        result = lbl_80388AE8;
        mRumbleValue = lbl_80388AE0;
      }

      if (!tstFlags(FLAG_POWER_LOOP) && --mRumbleFrame <= 0) {
        clrFlags(FLAG_ENABLED);
      }

      return result;
    }
  }

  return lbl_80388AEC;
}

void ControllerRumbleMgr::stop() {
  mController->stopMotor();

  while (mActiveUnitList.count > 0) {
    void* unit = nw4r::ut::List_GetNext(&mActiveUnitList, nullptr);
    nw4r::ut::List_Remove(&mActiveUnitList, unit);
    nw4r::ut::List_Append(&mStoppedUnitList, unit);
  }
}

void ControllerRumbleMgr::calc() {
  if (mActiveUnitList.count == 0) {
    return;
  }

  ControllerRumbleUnit* unit =
      static_cast<ControllerRumbleUnit*>(nw4r::ut::List_GetNext(&mActiveUnitList, nullptr));

  f32 totalPower = lbl_80388AE0;

  while (unit != nullptr) {
    f32 unitPower = unit->calc();

    ControllerRumbleUnit* next =
        static_cast<ControllerRumbleUnit*>(nw4r::ut::List_GetNext(&mActiveUnitList, unit));

    if (unitPower < lbl_80388AE0) {
      nw4r::ut::List_Remove(&mActiveUnitList, unit);
      nw4r::ut::List_Append(&mStoppedUnitList, unit);
    } else {
      totalPower += unitPower;
    }

    unit = next;
  }

  if (totalPower >= lbl_80388AE8) {
    mController->startMotor();
  } else {
    mController->stopMotor();
  }
}

template void TControllerArray<CoreController*>::onAllocate(Heap*);
template void TControllerArray<CoreController*>::allocate(int, Heap*, int);
template void TControllerArray<CoreController*>::allocate(int, int);
template void TControllerArray<eCoreDevType>::onAllocate(Heap*);
template void TControllerArray<eCoreDevType>::allocate(int, Heap*, int);
template void TControllerArray<eCoreDevType>::allocate(int, int);
template void TControllerArray<GCController>::onAllocate(Heap*);
template void TControllerArray<GCController>::allocate(int, Heap*, int);
template void TControllerArray<GCController>::allocate(int, int);

// The original .rodata has six further zero words after the channel table.
#pragma push
#pragma force_active on
extern const s32 sControllerRodataPad[6] = {0, 0, 0, 0, 0, 0};
#pragma pop

} // namespace EGG
