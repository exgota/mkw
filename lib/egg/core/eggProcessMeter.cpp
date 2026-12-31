#include "eggProcessMeter.hpp"

#include <egg/core/eggDisplay.hpp>
#include <egg/core/eggSystem.hpp>
#include <egg/core/eggVideo.hpp>

#include <rvl/gx.h>
#include <rvl/gx/gx.h>
#include <rvl/gx/gxAttr.h>
#include <rvl/gx/gxBump.h>
#include <rvl/gx/gxFifo.h>
#include <rvl/gx/gxGeometry.h>
#include <rvl/gx/gxLight.h>
#include <rvl/gx/gxMisc.h>
#include <rvl/gx/gxPixel.h>
#include <rvl/gx/gxTev.h>
#include <rvl/gx/gxTransform.h>
#include <rvl/gx/gxVert.h>
#include <rvl/mtx/mtx.h>
#include <rvl/os/osInterrupt.h>

// Extern function references.
// PAL: 0x8016d39c
extern "C" OSThread* GXGetCurrentGXThread();
// PAL: 0x8016ec88
extern "C" void* GXSetDrawSyncCallback(void (*cb)(u16));
// PAL: 0x8016f314
extern "C" void GXSetLineWidth(u8 width, u32 offset);
// PAL: 0x801aab98
extern "C" BOOL OSSetThreadPriority(OSThread* thread, s32 priority);
// PAL: 0x80234a04
extern "C" void callbackDrawSync__Q23EGG12ProcessMeterFUsStatic(u16 token);

namespace {

inline void drawBox(f32 x, f32 y, f32 w, f32 h) {
  if (w > 0.0f && h > 0.0f) {
    GXBegin(0x80, 0, 4);
    GXPosition2f32(x, y);
    GXPosition2f32(x + w, y);
    GXPosition2f32(x + w, y + h);
    GXPosition2f32(x, y + h);
  }
}

inline void drawLine(f32 x1, f32 y1, f32 x2, f32 y2) {
  GXBegin(0xA8, 0, 2);
  GXPosition2f32(x1, y1);
  GXPosition2f32(x2, y2);
}

inline void drawColor(nw4r::ut::Color color) { GXSetChanMatColor(4, color); }

} // namespace

namespace EGG {

// dead-stripped, inlined
ProcessMeter::ProcessBar::ProcessBar(const nw4r::ut::Color& color, f32 posY,
                                     f32 dimY)
    : mPosX(0.0f), mDimX(0.0f), mStartTick(0), mEndTick(0), mColor(color),
      mPosY(posY), mDimY(dimY), mFlags(0) {}

// dead-stripped, inlined
bool ProcessMeter::ProcessBar::update(s32 startTickInFrame) {
  return update(static_cast<f32>(startTickInFrame) /
                static_cast<f32>(OS_TIMER_CLOCK / 1000));
}

// dead-stripped, inlined
bool ProcessMeter::ProcessBar::update(f32 posX) {
  mPosX = posX;
  if (mPosX < 0.0f) {
    mPosX = 0.0f;
  }

  u32 duration;
  if (mStartTick != 0 && mEndTick != 0) {
    duration = mEndTick - mStartTick;
  } else {
    duration = 0;
  }
  mDimX = static_cast<f32>(duration) / static_cast<f32>(OS_TIMER_CLOCK / 1000);
  return mDimX > 0.0f;
}

inline void ProcessMeter::ProcessBar::draw() { draw(mPosY, mDimY); }

inline void ProcessMeter::ProcessBar::draw(f32 posY, f32 dimY) {
  drawColor(mColor);
  drawBox(mPosX, posY, mDimX, dimY);
}

// dead-stripped, inlined
ProcessMeter::CpuMonitor::CpuMonitor(const nw4r::ut::Color& color, f32 posY)
    : mCpuBar(color, posY, 1.0f) {}

void ProcessMeter::CpuMonitor::measureBegin() {
  mCpuBar.mStartTick = OSGetTick();
  mCpuBar.mEndTick = 0;
}

void ProcessMeter::CpuMonitor::measureEnd() {
  if (mCpuBar.mStartTick != 0) {
    mCpuBar.mEndTick = OSGetTick();
  }
}

void ProcessMeter::CpuMonitor::show() { mCpuBar.mFlags &= ~ProcessBar::HIDDEN; }

void ProcessMeter::CpuMonitor::hide() { mCpuBar.mFlags |= ProcessBar::HIDDEN; }

ProcessMeter::CpuGpMonitor::CpuGpMonitor(u32 cpuColor, u32 gpColor,
                                         f32 cpuPosY, f32 gpPosY)
    : CpuMonitor(cpuColor, cpuPosY), mGpBar(gpColor, gpPosY, 1.0f) {
  mNextFuture = NEXT_FUTURE_NONE;
}

void ProcessMeter::CpuGpMonitor::measureBegin() {
  mCpuBar.mStartTick = OSGetTick();
  mCpuBar.mEndTick = 0;

  mNextFuture = NEXT_FUTURE_BEGIN;

  mProcessMeter->setDrawSync(&mBeginFuture);
}

void ProcessMeter::CpuGpMonitor::measureEnd() {
  if (mCpuBar.mStartTick != 0) {
    mCpuBar.mEndTick = OSGetTick();
  }

  mProcessMeter->setDrawSync(&mEndFuture);
}

void ProcessMeter::CpuGpMonitor::show() {
  mCpuBar.mFlags &= ~ProcessBar::HIDDEN;
  mGpBar.mFlags &= ~ProcessBar::HIDDEN;
}

void ProcessMeter::CpuGpMonitor::hide() {
  mCpuBar.mFlags |= ProcessBar::HIDDEN;
  mGpBar.mFlags |= ProcessBar::HIDDEN;
}

} // namespace EGG

namespace EGG {

ProcessMeter::ProcessMeter(bool showGp)
    : Thread(0x1000, 4, 0, nullptr), _4c(0xCCCCCCFF), _50(5.0f), _54(5.0f),
      _58(90.0f), _5c(1.0f), mBgBar(0x000032C8, 0.0f, 1.0f),
      mCpuMonitor(0xFF5050FF, 0.0f),
      mCpuGpMonitor(0x50FF50FF, 0x5050FFFF, 1.0f, 2.0f) {
  mCpuGpMonitor.mBeginFuture.mCpuGpMonitor = &mCpuGpMonitor;
  mCpuGpMonitor.mEndFuture.mCpuGpMonitor = &mCpuGpMonitor;
  _144 = 20;
  mFlags = 0;
  mHeadGpFuture = nullptr;
  mTailGpFuture = nullptr;

  append(&mCpuMonitor);
  append(&mCpuGpMonitor);

  mFlags |= VISIBLE;

  if (showGp) {
    GXSetDrawSyncCallback(callbackDrawSync__Q23EGG12ProcessMeterFUsStatic);
  }

  OSThread* gxThread = GXGetCurrentGXThread();
  OSSetThreadPriority(getOSThread(), gxThread->priority - 1);
  OSResumeThread(getOSThread());
}

void ProcessMeter::measureBeginFrame() {
  if (mBgBar.mStartTick != 0) {
    mBgBar.mEndTick = OSGetTick();
  }
  u32 startTick = mBgBar.mStartTick;

  bool barVisible = mBgBar.update(0.0f);
  f32 dummy = barVisible ? 0.0f : 0.0f;
  dummy = barVisible ? 0.0f : 0.0f;

  f32 maxY = 0.0f;
  ProcessBar* bar = nullptr;
  while ((bar = (ProcessBar*)List_GetNext(&mBarList, bar))) {
    bar->update(static_cast<s32>(bar->mStartTick - startTick));

    f32 barMaxY = bar->mDimX > 0.0f ? bar->mPosY + bar->mDimY : 0.0f;

    if (!(bar->mFlags & ProcessBar::HIDDEN) && barMaxY > maxY) {
      maxY = barMaxY;
    }
  }

  mBgBarDimY = 1.0f + maxY;

  mBgBar.mStartTick = OSGetTick();
  mBgBar.mEndTick = 0;

  mCpuMonitor.measureBegin();
}

void ProcessMeter::measureEndFrame() { mCpuMonitor.measureEnd(); }

void ProcessMeter::measureBeginRender() { mCpuGpMonitor.measureBegin(); }

void ProcessMeter::measureEndRender() { mCpuGpMonitor.measureEnd(); }

void ProcessMeter::callbackDrawSync(u16 token) {
  if (mHeadGpFuture->mToken == token) {
    u32 tick = OSGetTick();
    OSSendMessage(getMesgQueue(), reinterpret_cast<void*>(tick),
                  OS_MESSAGE_NOBLOCK);
  }
}

void* ProcessMeter::run() {
  while (true) {
    OSMessage message;
    OSReceiveMessage(getMesgQueue(), &message, OS_MESSAGE_BLOCK);
    u32 tick = reinterpret_cast<u32>(message);

    int interrupts = OSDisableInterrupts();

    GpFuture* next = mHeadGpFuture->mNext;
    if (next != nullptr) {
      if (next->mNext != nullptr) {
        GXEnableBreakPt(next->mNext->mWritePtr);
      } else {
        GXDisableBreakPt();
      }
    }

    CpuGpMonitor* cpuGpMonitor = mHeadGpFuture->mCpuGpMonitor;
    mHeadGpFuture = mHeadGpFuture->mNext;

    OSRestoreInterrupts(interrupts);

    switch (cpuGpMonitor->mNextFuture) {
    case CpuGpMonitor::NEXT_FUTURE_BEGIN:
      cpuGpMonitor->mGpBar.mStartTick = tick;
      cpuGpMonitor->mNextFuture = CpuGpMonitor::NEXT_FUTURE_END;
      break;
    case CpuGpMonitor::NEXT_FUTURE_END:
      cpuGpMonitor->mGpBar.mEndTick = tick;
      cpuGpMonitor->mNextFuture = CpuGpMonitor::NEXT_FUTURE_NONE;
      break;
    }
  }
}

void ProcessMeter::setDrawSync(GpFuture* nextGpFuture) {
  int interrupts = OSDisableInterrupts();

  mToken += 1;
  if (mToken > 0xdfff) {
    mToken = 0xd000;
  }

  nextGpFuture->mToken = mToken;
  nextGpFuture->mNext = nullptr;

  if (mHeadGpFuture != nullptr) {
    GXFifoObj fifo;
    GXGetGPFifo(&fifo);
    void* readPtr;
    GXGetFifoPtrs(&fifo, &readPtr, &nextGpFuture->mWritePtr);
    if (mHeadGpFuture->mNext == nullptr) {
      GXEnableBreakPt(nextGpFuture->mWritePtr);
    }

    mTailGpFuture->mNext = nextGpFuture;
    mTailGpFuture = nextGpFuture;
  } else {
    mHeadGpFuture = nextGpFuture;
    mTailGpFuture = nextGpFuture;
  }

  GXSetDrawSync(mToken);

  OSRestoreInterrupts(interrupts);
}

void ProcessMeter::setVisible(bool visible) {
  if (visible) {
    mFlags |= VISIBLE;
  } else {
    mFlags &= ~VISIBLE;
  }
}

bool ProcessMeter::isVisible() { return mFlags & VISIBLE; }

void ProcessMeter::append(CpuMonitor* cpuMonitor) {
  List_Append(&mBarList, &cpuMonitor->mCpuBar);
}

void ProcessMeter::append(CpuGpMonitor* cpuGpMonitor) {
  List_Append(&mBarList, &cpuGpMonitor->mCpuBar);
  List_Append(&mBarList, &cpuGpMonitor->mGpBar);
  cpuGpMonitor->mProcessMeter = this;
}

// The color arguments are copied by byte here.
#pragma legacy_struct_alignment on
void ProcessMeter::draw(f32 width, f32 height, u32 tickPerFrame) {
  if (!(mFlags & VISIBLE)) {
    return;
  }

  f32 step = static_cast<u32>((tickPerFrame * 8) / (OS_TIMER_CLOCK / 125000)) /
             1000.0f;
  drawSetting(width, height, step * _153);
  mBgBar.draw(-0.5f, mBgBarDimY);

  f32 pos = 0.0f;
  f32 bgWidth = mBgBar.mDimX;
  s32 i = 0;
  while ((pos < bgWidth && i < _144) ||
         ((mFlags & FLAG_2) && i <= _153)) {
    GXSetLineWidth(20, 0);
    drawColor(mBgBar.mColor);
    drawLine(pos, -0.5f, pos, mBgBarDimY);
    GXSetLineWidth(12, 0);
    drawColor(_4c);
    drawLine(pos, -0.5f, pos, mBgBarDimY);
    pos += step;
    i++;
  }

  ProcessBar* bar = nullptr;
  while ((bar = (ProcessBar*)List_GetNext(
              &mBarList, bar))) {
    if (!(bar->mFlags & ProcessBar::HIDDEN)) {
      bar->draw();
    }
  }
}
#pragma legacy_struct_alignment reset

void ProcessMeter::draw() {
  const GXRenderModeObj* rmode =
      BaseSystem::sSystem->getVideo()->getRenderModeObj();
  draw(rmode->fb_width, rmode->efb_height,
                    BaseSystem::sSystem->getDisplay()->getTickPerFrame());
}

void ProcessMeter::drawSetting(f32 width, f32 height, f32 unk) {
  GXSetViewport(0.0f, 0.0f, width, height, 0.0f,
                1.0f);
  GXSetScissor(0, 0, width, height);

  Mtx44 projMtx;
  C_MTXOrtho(projMtx, 1.0f, 0.0f, 0.0f, 1.0f,
             0.0f, 1.0f);
  GXSetProjection(&projMtx[0][0], 1);

  Mtx posMtx;
  Mtx scale, trans;

  PSMTXTrans(trans, _50 / 100.0f, _54 / 100.0f,
             0.0f);

  PSMTXScale(scale, _58 / 100.0f, _5c / 100.0f,
             0.0f);
  PSMTXConcat(trans, scale, posMtx);

  if ((mFlags & FLAG_2) &&
      mBgBar.mDimX < unk) {
    PSMTXScale(scale, 1.0f / unk, 1.0f, 1.0f);
  } else {
    PSMTXScale(scale, 1.0f / mBgBar.mDimX, 1.0f,
               1.0f);
  }
  PSMTXConcat(posMtx, scale, posMtx);

  GXLoadPosMtxImm(posMtx, 0);
  GXSetCurrentMtx(0);

  GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
  GXSetNumChans(1);

  GXSetNumIndStages(0);
  GXSetNumTexGens(0);

  GXSetTevOrder(0, 0xFF, 0xFF, 4);
  GXSetTevOp((GXTevStageID)0, 4);
  GXSetNumTevStages(1);

  GXSetCullMode(0);
  GXSetBlendMode(2, 1, 0, 3);

  GXSetColorUpdate(1);

  GXClearVtxDesc();
  GXSetVtxAttrFmt(0, (GXAttr)9, 0, 4, 0);
  GXSetZMode(0, 7, 0);
}

} // namespace EGG
