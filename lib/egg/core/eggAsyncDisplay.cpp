// Source:
// https://github.com/doldecomp/ogws/blob/master/src/egg/core/eggAsyncDisplay.cpp

#pragma legacy_struct_alignment on
#define NW4R_UT_COLOR_NO_DESTRUCTOR
#include <egg/core/eggAsyncDisplay.hpp>

#include <egg/core/eggSystem.hpp>
#include <egg/core/eggVideo.hpp>
#include <egg/core/eggXfbManager.hpp>
#include <egg/math/eggMatrix.hpp>

#include <rvl/gx/gx.h>
#include <rvl/gx/gxAttr.h>
#include <rvl/gx/gxGeometry.h>
#include <rvl/gx/gxLight.h>
#include <rvl/gx/gxMisc.h>
#include <rvl/gx/gxPixel.h>
#include <rvl/gx/gxTev.h>
#include <rvl/gx/gxTexture.h>
#include <rvl/gx/gxTransform.h>
#include <rvl/gx/gxVert.h>
#include <rvl/mtx/mtx.h>
#include <rvl/os/os.h>
#include <rvl/os/osAlarm.h>
#include <rvl/os/osInterrupt.h>
#include <rvl/vi.h>

extern "C" {
void VISetPostRetraceCallback(void (*callback)(u32));
}

static inline void GXPosition2u16(u16 x, u16 y) {
  WGPIPE.s = x;
  WGPIPE.s = y;
}

static inline void GXTexCoord2u8(u8 s, u8 t) {
  WGPIPE.c = s;
  WGPIPE.c = t;
}

namespace {

static GXTexObj clear_z_tobj;

static u32 clear_z_TX[4 * 4] __attribute__((aligned(32))) = {
    0x00FF00FF, 0x00FF00FF, 0x00FF00FF, 0x00FF00FF,
    0x00FF00FF, 0x00FF00FF, 0x00FF00FF, 0x00FF00FF,
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
};

} // namespace

static EGG::AsyncDisplay* spSelector = NULL;

extern "C" {

void PostRetraceCallback(u32 retraceCount) {
#pragma unused(retraceCount)
  spSelector->postVRetrace();
}

void DrawDoneCallback(void) {
  EGG::BaseSystem::sSystem->getXfbMgr()->setNextFrameBuffer();
}

void AlarmHandler(OSAlarm* alarm, OSContext* ctx) {
#pragma unused(alarm)
#pragma unused(ctx)
  spSelector->alarmHandler();
}

} // extern "C"

namespace EGG {

AsyncDisplay::AsyncDisplay(u8 frameRate)
    : Display(frameRate),
      WORD_0x60(0),
      FLOAT_0x64(1.0f),
      WORD_0x68(0),
      WORD_0x6C(0),
      BYTE_0x70(1) {
  spSelector = this;
  OSInitThreadQueue(&mThreadQueue);
  VISetPostRetraceCallback(PostRetraceCallback);
}

void AsyncDisplay::startSyncNTSC(u8 frameRateNTSC) {
  BOOL enabled = OSDisableInterrupts();
  if (WORD_0x60 == 0) {
    BYTE_0x70 = frameRateNTSC;
    WORD_0x60 = 1;
    WORD_0x74 = Video::getTickPerVRetrace(0);
    WORD_0x78 = Video::getTickPerVRetrace();
    OSSetPeriodicAlarm(reinterpret_cast<OSAlarm*>(UNK_0x28), 0, WORD_0x74,
                       AlarmHandler);
  }
  OSRestoreInterrupts(enabled);
}

void AsyncDisplay::calcS() {
  s32 ticksPer = WORD_0x78;
  s32 ticksPerNTSC = WORD_0x74 * BYTE_0x70;

  while (ticksPer < ticksPerNTSC) {
    ticksPer += ticksPerNTSC;
  }

  OSTICK_0x7C = OSGetTick() - OSTICK_0x80;

  s32 ticksRemain = ticksPer - WORD_0x74 - OSTICK_0x7C;
  if (ticksRemain < 0) {
    ticksRemain += WORD_0x74;
  }

  FLOAT_0x64 = static_cast<f32>(ticksRemain) / static_cast<f32>(WORD_0x74);
  if (FLOAT_0x64 > 1.0f) {
    FLOAT_0x64 = 1.0f;
  }
}

void AsyncDisplay::beginFrame() {
  u32 waitForTick = WORD_0x6C - WORD_0x68;

  do {
    OSSleepThread(&mThreadQueue);
  } while (++waitForTick < mMaxRetraces);

  WORD_0x68 = WORD_0x6C;
  calcFrequency();

  if (WORD_0x60 == 1) {
    calcS();
  }

  if (hasScreenStateFlag(0)) {
    BaseSystem::sSystem->getVideo()->changeBlack();
    clearScreenStateFlag(0);
  }

  mFrameCount++;
}

void AsyncDisplay::beginRender() {
  GXDrawDone();
}

void AsyncDisplay::endRender() {
  if (BaseSystem::sSystem->getXfbMgr()->isReadytoCopy()) {
    copyEFBtoXFB();
    GXSetDrawDoneCallback(DrawDoneCallback);
  } else {
    clearEFB();
  }
}

void AsyncDisplay::postVRetrace() {
  BaseSystem::sSystem->getXfbMgr()->postVRetrace();
  OSTICK_0x80 = OSGetTick();

  if (WORD_0x60 == 0) {
    WORD_0x6C++;
    OSWakeupThread(&mThreadQueue);
  }
}

void AsyncDisplay::alarmHandler() {
  WORD_0x6C++;
  OSWakeupThread(&mThreadQueue);
}

void AsyncDisplay::clearEFB() {
  const GXRenderModeObj* pObj =
      BaseSystem::sSystem->getVideo()->getRenderModeObj();

  clearEFB(pObj->fb_width, pObj->efb_height, 0, 0, pObj->fb_width,
           pObj->efb_height, mClearColor);
}

u32 AsyncDisplay::getTickPerFrame() {
  if (WORD_0x60 == 1) {
    return Video::getTickPerVRetrace(0);
  }

  return Video::getTickPerVRetrace();
}

void AsyncDisplay::clearEFB(u16 fbWidth, u16 fbHeight, u16 x, u16 y, u16 width,
                            u16 height, nw4r::ut::Color color) {
  GXInitTexObj(&clear_z_tobj, clear_z_TX, 4, 4, 0x16, 1, 1, 0);
  GXInitTexObjLOD(&clear_z_tobj, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);

  union {
    Mtx44 m;
    f64 align;
  } projMtx;
  C_MTXOrtho(projMtx.m, 0.0f, fbHeight, 0.0f, fbWidth, 0.0f, 1.0f);
  GXSetProjection(projMtx.m[0], 1);

  GXSetViewport(0.0f, 0.0f, fbWidth, fbHeight, 0.0f, 1.0f);
  GXSetScissor(0, 0, fbWidth, fbHeight);

  Matrix34f::ident.loadPosMtx(0);
  GXSetCurrentMtx(0);

  GXClearVtxDesc();
  GXSetVtxDesc(GX_ATTR_VTX_POS, 1);
  GXSetVtxDesc(GX_ATTR_VTX_TEX_COORD, 1);
  GXSetVtxAttrFmt(0, GX_ATTR_VTX_POS, 0, 2, 0);
  GXSetVtxAttrFmt(0, GX_ATTR_VTX_TEX_COORD, 1, 0, 0);

  GXSetNumChans(0);
  GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
  GXSetChanCtrl(5, 0, 0, 0, 0, 0, 2);

  GXSetNumTexGens(1);
  GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
  GXLoadTexObj(&clear_z_tobj, 0);

  GXSetNumTevStages(1);
  GXSetTevColor(GX_TEV_REG_ID_1, color.mChannels);
  GXSetTevOrder(0, 0, 0, 0xFF);
  GXSetTevColorIn(GX_TEV_STAGE_ID_0, 0xF, 0xF, 0xF, 2);
  GXSetTevColorOp(GX_TEV_STAGE_ID_0, 0, 0, 0, 1, 0);
  GXSetTevAlphaIn(GX_TEV_STAGE_ID_0, 7, 7, 7, 1);
  GXSetTevAlphaOp(GX_TEV_STAGE_ID_0, 0, 0, 0, 1, 0);

  GXSetAlphaCompare(7, 0, 1, 7, 0);
  GXSetZTexture(2, 0x16, 0);
  GXSetZCompLoc(0);
  GXSetBlendMode(0, 0, 0, 5);
  GXSetAlphaUpdate(1);
  GXSetDstAlpha(1, color.mChannels.a);
  GXSetZMode(1, 7, 1);
  GXSetCullMode(2);

  GXBegin(0x80, 0, 4);
  {
    GXPosition2u16(x, y);
    GXTexCoord2u8(0, 0);

    GXPosition2u16(x + width, y);
    GXTexCoord2u8(1, 0);

    GXPosition2u16(x + width, y + height);
    GXTexCoord2u8(1, 1);

    GXPosition2u16(x, y + height);
    GXTexCoord2u8(0, 1);
  }
  GXEnd();

  GXSetZTexture(0, 0x16, 0);
  GXSetZCompLoc(1);
  GXSetDstAlpha(0, color.mChannels.a);
}

} // namespace EGG
