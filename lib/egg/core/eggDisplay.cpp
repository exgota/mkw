// Source:
// https://github.com/doldecomp/ogws/blob/master/src/egg/core/eggDisplay.cpp

#pragma legacy_struct_alignment on

#include <egg/core/eggDisplay.hpp>
#include <egg/core/eggSystem.hpp>
#include <egg/core/eggVideo.hpp>
#include <egg/core/eggXfbManager.hpp>

#include <rvl/gx/gxFrameBuf.h>
#include <rvl/gx/gxMisc.h>
#include <rvl/os/os.h>
#include <rvl/vi.h>

extern "C" u32 VIGetRetraceCount(void);

namespace EGG {

Display::Display(u8 maxRetrace)
    : mFlag(0),
      mMaxRetraces(maxRetrace),
      mScreenStateFlag(0),
      mRetraceCount(0),
      mFrameCount(0),
      mClearColor(0x808080FF),
      mClearZ(0x00FFFFFF),
      mBeginTick(0) {
  setFlag(0);
}

u32 Display::getTickPerFrame() {
  return Video::getTickPerVRetrace();
}

static inline void syncVRetrace(Display* self, u8 frameRate) {
  u32 waitForFrame = VIGetRetraceCount() - self->mRetraceCount;

  do {
    if (waitForFrame >= frameRate - 1) {
      if (self->hasScreenStateFlag(0)) {
        BaseSystem::sSystem->getVideo()->changeBlack();
        self->clearScreenStateFlag(0);
      }
      BaseSystem::sSystem->getXfbMgr()->setNextFrameBuffer();
    }

    VIWaitForRetrace();
  } while (++waitForFrame < frameRate);

  self->calcFrequency();

  self->mRetraceCount = VIGetRetraceCount();
  self->mFrameCount++;
}

void Display::beginFrame() {
  syncVRetrace(this, mMaxRetraces);
}

void Display::beginRender() {}

void Display::endRender() {
  copyEFBtoXFB();
}

void Display::endFrame() {
  GXDrawDone();
}

void Display::copyEFBtoXFB() {
  if (hasFlag(0)) {
    GXSetCopyClear(mClearColor, mClearZ);
  }

  const GXRenderModeObj* pObj =
      BaseSystem::sSystem->getVideo()->getRenderModeObj();
  GXSetCopyFilter(pObj->aa, pObj->sample, !pObj->aa, pObj->vert_filter);

  bool clearEfb = hasFlag(0);
  XfbManager* xfb = BaseSystem::sSystem->getXfbMgr();
  xfb->copyEFB(clearEfb);
}

void Display::calcFrequency() {
  s32 nowFrameTick = OSGetTick();
  mDeltaTick = nowFrameTick - mBeginTick;

  u32 timerClock = (*(u32*)0x800000F8) >> 2;
  mFrequency = 1000000.0f / static_cast<u32>((static_cast<u32>(mDeltaTick) * 8) /
                                             (timerClock / 125000));

  mBeginTick = nowFrameTick;
}

} // namespace EGG
