#define VEC2_DTOR_OUTLINE
#include "RKSystem.hpp"

#include <rvl/kpad/kpad.h>
#include <rvl/vi.h>
#include <rvl/pad/pad.h>


#include <egg/core/eggDvdFile.hpp>
#include <egg/core/eggExpHeap.hpp>

#include <host_system/eggAsyncDvdStatus.hpp>
#include <host_system/RKScene.hpp>
#include <host_system/SceneCreatorStatic.hpp>
#include <host_system/SystemManager.hpp>


extern "C" {

// Extern function references.
// TODO: Use headers instead of this mess.
// PAL: 0x80008c10
extern void DiscCheckThread_create(EGG::Heap*);
// PAL: 0x8000a06c
extern void fn_8000A06C(void*, EGG::Heap*);
// PAL: 0x801a25d0
extern void OSReport(const char*, ...);
// PAL: 0x801bab2c
extern void VISetBlack(int);
// PAL: 0x801bf644
typedef void* (*WPADAllocatorF)(u32);
typedef u8 (*WPADFreeF)(void*);
extern void WPADRegisterAllocator(WPADAllocatorF, WPADFreeF);

void ModuleLinker_initStaticInstance();
// PAL: 0x801bf648
extern u32 WPADGetWorkMemorySize(void);
// PAL: 0x80207d84
extern void VFInitEx(void*, int);
// PAL: 0x802267f0
typedef void (*ExceptionUserCallback)(void);
extern void Exception_setUserCallBack(ExceptionUserCallback);

// Extern data references.
// PAL: 0x80245910
extern const GXRenderModeObj* lbl_80245910[];
// PAL: 0x80270bd8
extern void lbl_80270BD8(void);
// PAL: 0x80385fe8
extern int lbl_80385FE8; // argc
// PAL: 0x80385fec
extern char** lbl_80385FEC; // argv
// PAL: 0x80385ff0
extern System::SceneCreatorStatic* lbl_80385FF0;
// PAL: 0x80385ff8
extern void* lbl_80385FF8;
// PAL: 0x80386f4c
extern int lbl_80386F4C;
// PAL: 0x80386f5c
extern nw4r::ut::Color lbl_80386F5C;
}

extern "C" {
#include <rvl/os/osThread.h>
}

// --- EXTERN DECLARATIONS END ---

namespace System {

RKSystem* RKSystem::spInstance;
RKSystem RKSystem::sInstance;

RKSystem* RKSystem::getStaticInstance() {
  return &sInstance;
}

void* WPADAllocator(u32 size) {
  return RKSystem::sInstance.mWPADAllocator->alloc(size);
}

u8 WPADFree(void* block) {
  RKSystem::sInstance.mWPADAllocator->free(block);
  return 1;
}

void RKSystem::main(int argc, char** argv) {
  RKSystem* sys = &sInstance;

  spInstance = sys;
  EGG::BaseSystem::sSystem = sys;

  lbl_80385FEC = argv;
  lbl_80385FE8 = argc;

  // Cast needed to emit TSystem::initialize
  ((RKSystemTemplate*)sys)->initialize();

  lbl_80385FF0 = new (sys->getSysHeap(), 4) SceneCreatorStatic();
  spInstance->mSceneMgr->setCreator(lbl_80385FF0);
  spInstance->mSceneMgr->changeScene(RK_SCENE_ID_BOOTSTRAP);

  spInstance->run();
}

void RKSystem::initialize() {
  initMemory();

  mSysHeap2 = spInstance->mSysHeap;
  mSysHeap2->becomeCurrentHeap();

  mVFMem = mSysHeap2->alloc(0x10000, 0x20);
  VFInitEx(mVFMem, 0x10000);

  EGG::GraphicsFifo::create(mGraphicsFifoSize, nullptr);

  mVideo = new EGG::Video(mRenderMode, lbl_80245910);

  mXfbMgr = new EGG::XfbManager(nullptr);
  for (int i = 0; i < 2; ++i) {
    mXfbMgr->attach(new EGG::Xfb(mRootHeapMem2));
  }

  mDisplay = new EGG::AsyncDisplay(1);

  EGG::Thread::initialize();

  mPerfView = new EGG::ProcessMeter(true);
  mPerfView->setVisible(false);

  mThread = new EGG::Thread(OSGetCurrentThread(), 4);

  EGG::DvdFile::initialize();

  Exception_create(0x40, 0x20, 4, mRootHeapMem2, 2);
  Exception_setUserCallBack(lbl_80270BD8);

  mWPADHeap = EGG::ExpHeap::create(WPADGetWorkMemorySize() + 0x400, mRootHeapMem2, 0);
  mWPADAllocator = new EGG::Allocator(mWPADHeap, 8);
  WPADRegisterAllocator(WPADAllocator, WPADFree);
  KPADInit();
  VIInit();
  PADInit();
  mWPADHeap->adjust();

  mSceneMgr = new RKSceneManager(nullptr);

  SystemManager::initStaticInstance(mSysHeap2);
  SystemManager::sInstance->setupSystem(mRootHeapMem2);

  DiscCheckThread_create(mRootHeapMem2);

  if (SystemManager::isPal50()) {
    OSReport("***********************************\n");
    OSReport("*   PAL50 mode                    *\n");
    OSReport("***********************************\n");
    ((EGG::AsyncDisplay*)mDisplay)->startSyncNTSC(2);
  }
  else {
    OSReport("***********************************\n");
    OSReport("*   NTSC/Progressive/PAL60 mode   *\n");
    OSReport("***********************************\n\0\0");
  }

  ModuleLinker_initStaticInstance();
  fn_8000A06C(lbl_80385FF8, mRootHeapDebug);

  EGG::Display* display = spInstance->mDisplay;
  nw4r::ut::Color color = 0;
  nw4r::ut::Color clearColor = 0;
  display->mClearColor = clearColor;
  lbl_80386F5C = color;

  lbl_80386F4C = 1;

  VISetBlack(0);

  mModuleHeap = EGG::ExpHeap::create(0xa00000, mRootHeapMem1, 0);
  mRootHeapMem2->becomeCurrentHeap();
}

void RKSystem::run() {
  bool flag1;
  bool flag2 = _69;

  mFrameClock = true;
  _6a = !flag2 || mFrameClock;
  _6b = false;
  _6c = false;

  bool ejectedDisc = false;

  while (true) {
    if (mFrameClock) {
      flag2 = _69;
    }

    bool isBeginFrame = mFrameClock || !flag2;
    bool isEndFrame = !mFrameClock || !flag2;

    _6a = isBeginFrame;
    flag1 = _6c;

    if (isBeginFrame) {
      beginFrame();

      draw();

      if (flag1) {
        OSSleepTicks((s64)((__OSBusClock / 4) / 125000) * 500 / 8);
      }
    }

    _6b = true; // reading DVD flag?
    if (EGG::AsyncDvdStatus::sInstance->_51) {
      if (!ejectedDisc) {
        VISetBlack(0);
        ejectedDisc = true;
      }

      EGG::AsyncDvdStatus::sInstance->halt();
      SystemManager::sInstance->handlePowerState();
    }
    else {
      ejectedDisc = false;

      calc();
    }
    _6b = false;

    if (isEndFrame) {
      endFrame();
    }

    if(flag1 && flag2 && isBeginFrame) {
      OSSleepTicks((s64)((__OSBusClock / 4) / 125000) * 500 / 8);            
    }

    mFrameClock = !mFrameClock;
  }
}

// These inline functions are needed for BaseSystem's inline virtuals to be
// emitted in the correct order.
void RKSystem::beginFrame() {
  getDisplay()->beginFrame();
  onBeginFrame();
}

void RKSystem::endFrame() {
  getDisplay()->endFrame();
  onEndFrame();
}

void RKSystem::draw() {
  getDisplay()->beginRender();

  if (EGG::AsyncDvdStatus::sInstance->_51) {
    EGG::AsyncDvdStatus::sInstance->printError();
  }
  else {
    getSceneMgr()->draw();
  }
  getPerfView()->draw();

  getDisplay()->endRender();
}

void RKSystem::calc() {
  getSceneMgr()->calc();
}


///////////////////
// RKSceneManager

void RKSceneManager::changeSceneWithCreator(int sceneID) {
  while (getCurrentScene()) {
    destroyCurrentSceneNoIncoming(true);
  }

  setCreator(mNextSceneCreator);
  mNextSceneCreator = nullptr;

  changeSiblingScene(sceneID);
}

void RKSceneManager::changeSceneWithCreatorAfterFadeOut(int id, EGG::SceneCreator* creator) {
  mNextSceneCreator = creator;
  changeSiblingSceneAfterFadeOut(id);
}

void RKSceneManager::calcCurrentFader() {
  EGG::ColorFader* currentFader = getCurrentFader();
  if (!currentFader) {
    return;
  }
  if (!currentFader->calc() != 0) {
    return;
  }

  switch (getAfterFadeType()) {
  case STATUS_CHANGE_SCENE:
    changeScene(getNextSceneID());
    break;

  case STATUS_CHANGE_SIBLING_SCENE:
    if (mNextSceneCreator) {
      changeSceneWithCreator(getNextSceneID());
    }
    else {
      changeSiblingScene();
    }
    break;

  case STATUS_OUTGOING:
    outgoingParentScene(getParentScene());
    setupNextSceneID();
    createScene(getCurrentSceneID(), getParentScene());
    break;

  case STATUS_INCOMING:
    destroyToSelectSceneID(getNextSceneID());
    break;

  case STATUS_REINITIALIZE:
    reinitCurrentScene();
    break;
  }

  setAfterFadeType(STATUS_IDLE);
}

void RKSceneManager::calc() {
  EGG::SceneManager::calc();
}

void RKSceneManager::draw() {
  EGG::SceneManager::draw();
}

void RKSceneManager::doDrawFader() {
  drawCurrentFader();
}

void RKSceneManager::doCalcFader() {
  calcCurrentFader();
}
} // namespace System


#include <egg/math/eggVector.hpp>

extern const EGG::Vector3f lbl_802A4100(0.f, 0.f, 0.f);
extern const EGG::Vector3f RKSystem_ex(1.f, 0.f, 0.f);
extern const EGG::Vector3f RKSystem_ey(0.f, 1.f, 0.f);
extern const EGG::Vector3f lbl_802A4148(0.f, 0.f, 1.f);
extern const EGG::Vector2f lbl_80385FD0(0.f, 0.f);
extern const EGG::Vector2f lbl_80385FD8(1.f, 0.f);
extern const EGG::Vector2f lbl_80385FE0(0.f, 1.f);

inline EGG::Vector3f::~Vector3f() {}
inline EGG::Vector2f::~Vector2f() {}
