#define EGGSCENE_INLINEBODY
#include <host_system/StrapScene.hpp>

#include <egg/core/eggDecomp.hpp>
#include <host_system/RKSystem.hpp>
#include <host_system/SystemManager.hpp>
#include <nw4r/g3d/g3d_restex.hpp>
#include <rvl/gx/gxAttr.h>
#include <rvl/gx/gxBump.h>
#include <rvl/gx/gxGeometry.h>
#include <rvl/gx/gxLight.h>
#include <rvl/gx/gxPixel.h>
#include <rvl/gx/gxTev.h>
#include <rvl/gx/gxTexFmt.h>
#include <rvl/gx/gxTexture.h>
#include <rvl/gx/gxTransform.h>
#include <rvl/gx/gxVert.h>
#include <rvl/kpad/kpad.h>
#include <rvl/mtx/mtx.h>
#include <rvl/os/osError.h>
#include <rvl/pad/pad.h>
#include <rvl/wpad/wpad.h>

extern "C" {
extern void* lbl_80385FF8;
void ModuleLinker_linkModule(void*, EGG::Heap*, int);
void ModuleLinker_callModule(void*, int);
s32 NWC24TrySuspendScheduler(void);
}

namespace System {

namespace {
const char* sStrapFiles[7] = {
    "/Boot/Strap/eu/English.szs",
    "/Boot/Strap/eu/English.szs",
    "/Boot/Strap/eu/German.szs",
    "/Boot/Strap/eu/French.szs",
    "/Boot/Strap/eu/Spanish_EU.szs",
    "/Boot/Strap/eu/Italian.szs",
    "/Boot/Strap/eu/Dutch.szs",
};

const char* sTexNames[4] = {
    "strapA_16_9_832x456",
    "strapA_608x456",
    "strapB_16_9_832x456",
    "strapB_608x456",
};
} // namespace

BootStrapScene::BootStrapScene() : mResFile() {}

BootStrapScene::~BootStrapScene() {}

void BootStrapScene::linkModule(void*) {
  ModuleLinker_linkModule(lbl_80385FF8, RKSystem::getStaticInstance()->mModuleHeap, 1);
}

void BootStrapScene::enter() {
  SystemManager::sInstance->loadSymbols(nullptr);

  for (int i = 0; i < 100; i++) {
    void* src = SystemManager::ripFromDisc(
        sStrapFiles[SystemManager::sInstance->mResourceLanguage],
        mHeapCollection.mpHeaps[HeapCollection::HEAP_ID_MEM2], false, nullptr);
    s32 expandSize = EGG::Decomp::getExpandSize(static_cast<const u8*>(src));
    mDecompBuffer = mHeapCollection.mpHeaps[HeapCollection::HEAP_ID_MEM1]->alloc(expandSize, 0x20);
    EGG::Decomp::decode(static_cast<const u8*>(src), static_cast<u8*>(mDecompBuffer));
    mResFile = nw4r::g3d::ResFile(mDecompBuffer);
    mResFile.Init();
    if (mResFile.IsValid()) {
      break;
    }
    mHeapCollection.mpHeaps[HeapCollection::HEAP_ID_MEM2]->free(src);
    mHeapCollection.mpHeaps[HeapCollection::HEAP_ID_MEM1]->free(mDecompBuffer);
  }

  for (int i = 0; i < 2; i++) {
    int idx = i * 2;
    if (SystemManager::sInstance->mAspectRatio == 0) {
      idx++;
    }
    nw4r::g3d::ResTex tex = mResFile.GetResTex(sTexNames[idx]);
    GXTexFmt fmt;
    tex.GetTexObjParam(nullptr, nullptr, nullptr, &fmt, nullptr, nullptr, nullptr);
    u16 height = tex.GetHeight();
    u16 width = tex.GetWidth();
    GXInitTexObj(&mTexObj[i], tex.GetTexData(), width, height, fmt, 0, 0, 0);
  }

  mTaskThread = EGG::TaskThread::create(
      5, 20, 0x5000, mHeapCollection.mpHeaps[HeapCollection::HEAP_ID_MEM2]);
  mTaskThread->request(linkModule, nullptr, nullptr);

  mTotalFrameCount = 0;
  mSwitchFrameCount = 0;
  mCurTexIdx = 0;
  mInputPressed = false;
  mShowStrap = true;
  if ((s32)SystemManager::sInstance->mLaunchType == 1) {
    mShowStrap = false;
  }

  for (int i = 0; i < 4; i++) {
    mPrevPadButtons[i] = 0xFF;
  }

  s32 err = NWC24TrySuspendScheduler();
  if (err != 0) {
    OSReport("[Boot] NWC24TrySuspendScheduler: errcode=%d\n", err);
  }

  RKSystem::spInstance->mSceneMgr->fadeIn();
}

bool BootStrapScene::getUserInput() {
  bool pressed = false;
  u32 devType;
  PADStatus padStatus[4];
  KPADStatus kpadStatus[16];

  for (int chan = 0; chan < 4 && !pressed; chan++) {
    if (WPADProbe(chan, &devType) == 0 && devType != 0xFD) {
      if (KPADRead(chan, kpadStatus, 16) > 0 && kpadStatus[0].wpad_err == 0) {
        if ((kpadStatus[0].trig & ~0x8000u) != 0) {
          pressed = true;
        }
        if (kpadStatus[0].dev_type == 2) {
          if ((kpadStatus[0].ex_status.cl.trig & ~0x0800u) != 0) {
            pressed = true;
          }
        }
      }
    }
  }

  if (!pressed) {
    static const u32 cPadChanMasks[4] = {
        0x80000000,
        0x40000000,
        0x20000000,
        0x10000000,
    };
    PADRead(padStatus);
    u32 resetMask = 0;
    for (u8 i = 0; i < 4; i++) {
      switch (padStatus[i].err) {
      case -1:
        resetMask |= cPadChanMasks[i];
        mPrevPadButtons[i] = 0xFF;
        break;
      case 0: {
        u16 trig = padStatus[i].button & ~mPrevPadButtons[i];
        mPrevPadButtons[i] = padStatus[i].button;
        if (trig != 0) {
          pressed = true;
        }
        break;
      }
      default:
        mPrevPadButtons[i] = 0xFF;
        break;
      }
    }
    if (resetMask != 0) {
      PADReset(resetMask);
    }
  }

  return pressed;
}

void BootStrapScene::calc() {
  mTotalFrameCount++;
  mSwitchFrameCount++;

  if (RKSystem::spInstance->mSceneMgr->getCurrentFader()->getStatus() ==
      EGG::Fader::ESTATUS_HIDDEN) {
    f32 frameDuration = SystemManager::sInstance->mFrameSize60;
    if ((f32)mSwitchFrameCount * frameDuration > 5000.0f) {
      mSwitchFrameCount = 0;
      mCurTexIdx = (mCurTexIdx + 1) % 2;
    }
  }

  if (SystemManager::sInstance->doShutDown) {
    SystemManager::sInstance->shutdownSystem();
    return;
  }
  if (SystemManager::sInstance->doRestart) {
    SystemManager::sInstance->restart();
    return;
  }

  if (mTaskThread->isTaskExist()) {
    return;
  }

  if (RKSystem::spInstance->mSceneMgr->getCurrentFader()->getStatus() ==
          EGG::Fader::ESTATUS_HIDDEN &&
      RKSystem::spInstance->mSceneMgr->getNextSceneID() == -1 &&
      !mTaskThread->isTaskExist()) {
    f32 frameDuration = SystemManager::sInstance->mFrameSize60;
    if ((f32)mTotalFrameCount * frameDuration > 20000.0f ||
        mInputPressed || SystemManager::sInstance->mLaunchType != 0) {
      RKSystem::getStaticInstance()->mModuleHeap->adjust();
      ModuleLinker_callModule(lbl_80385FF8, 1);
    }
  }

  if (!mInputPressed) {
    f32 frameDuration = SystemManager::sInstance->mFrameSize60;
    if ((f32)mTotalFrameCount * frameDuration > 1000.0f) {
      mInputPressed = getUserInput();
    }
  }
}

#pragma legacy_struct_alignment on
void BootStrapScene::draw() {
  union {
    Mtx44 m;
    f64 align;
  } proj;
  f32 width = 608.0f;
  f32 height = 456.0f;
  C_MTXOrtho(proj.m, 0.0f, height, 0.0f, width, 0.0f, -1.0f);

  const GXRenderModeObj* rmode = RKSystem::spInstance->mVideo->getRenderModeObj();
  f32 fbWidth = rmode->fb_width;
  f32 efbHeight = rmode->efb_height;

  GXSetViewport(0.0f, 0.0f, fbWidth, efbHeight, 0.0f, 1.0f);
  GXSetScissor(0, 0, (u16)fbWidth, (u16)efbHeight);
  GXSetProjection(&proj.m[0][0], 1);

  union {
    Mtx m;
    f64 align;
  } mtx;
  PSMTXIdentity(mtx.m);
  GXLoadPosMtxImm(mtx.m, 0);
  GXSetCurrentMtx(0);
  GXSetNumChans(1);
  GXSetBlendMode(2, 1, 0, 3);
  GXSetColorUpdate(1);
  GXSetNumIndStages(0);
  GXSetCullMode(0);
  GXClearVtxDesc();
  GXSetVtxAttrFmt(0, GX_ATTR_VTX_POS, 0, 4, 0);
  GXSetVtxDesc(GX_ATTR_VTX_POS, 1);

  if (mShowStrap) {
    GXSetVtxAttrFmt(0, GX_ATTR_VTX_TEX_COORD, 1, 1, 0);
    GXSetVtxDesc(GX_ATTR_VTX_TEX_COORD, 1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXLoadTexObj(&mTexObj[mCurTexIdx], 0);
    GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevOp(GX_TEV_STAGE_ID_0, 1);
    GXBegin(0x80, 0, 4);
    GXPosition2f32(0.0f, 0.0f);
    GXTexCoord2s8(0, 0);
    GXPosition2f32(fbWidth, 0.0f);
    GXTexCoord2s8(1, 0);
    GXPosition2f32(fbWidth, efbHeight);
    GXTexCoord2s8(1, 1);
    GXPosition2f32(0.0f, efbHeight);
    GXTexCoord2s8(0, 1);
  } else {
    GXSetNumTevStages(1);
    GXSetNumTexGens(0);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    const GXColor black = {0, 0, 0, 255};
    GXSetChanAmbColor(4, black);
    GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXBegin(0x80, 0, 4);
    GXPosition2f32(0.0f, 0.0f);
    GXPosition2f32(fbWidth, 0.0f);
    GXPosition2f32(fbWidth, efbHeight);
    GXPosition2f32(0.0f, efbHeight);
  }
}
#pragma legacy_struct_alignment reset

void BootStrapScene::exit() {
  mTaskThread->destroy();
}

} // namespace System
