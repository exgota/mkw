// Source:
// https://github.com/doldecomp/ogws/blob/master/src/egg/core/eggColorFader.cpp

#pragma legacy_struct_alignment on
#define NW4R_UT_COLOR_NO_DESTRUCTOR
#include <egg/core/eggColorFader.hpp>

#include <rvl/gx/gx.h>
#include <rvl/gx/gxAttr.h>
#include <rvl/gx/gxBump.h>
#include <rvl/gx/gxGeometry.h>
#include <rvl/gx/gxLight.h>
#include <rvl/gx/gxPixel.h>
#include <rvl/gx/gxTev.h>
#include <rvl/gx/gxTransform.h>
#include <rvl/gx/gxVert.h>
#include <rvl/mtx/mtx.h>

namespace EGG {

ColorFader::ColorFader(f32 x, f32 y, f32 width, f32 height,
                       nw4r::ut::Color color, Fader::EStatus status)
    : mFlag(0),
      mFrameCount(20),
      mFrame(0),
      mColor(0xFFFFFFFF),
      mLeftX(x),
      mTopY(y),
      mRightX(x + width),
      mBottomY(y + height) {
  setColor(color);
  setStatus(status);
  mFlag |= FLAG_2;
}

void ColorFader::setColor(nw4r::ut::Color color) {
  mColor.mChannels.r = color.mChannels.r;
  mColor.mChannels.g = color.mChannels.g;
  mColor.mChannels.b = color.mChannels.b;
}

void ColorFader::setStatus(Fader::EStatus status) {
  if (status == ESTATUS_OPAQUE) {
    mStatus = ESTATUS_OPAQUE;
    mColor.mChannels.a = 255;
  } else if (status == ESTATUS_HIDDEN) {
    mStatus = ESTATUS_HIDDEN;
    mColor.mChannels.a = 0;
  }
}

bool ColorFader::fadeIn() {
  bool success = mStatus == ESTATUS_OPAQUE;

  if (success) {
    mStatus = ESTATUS_FADE_IN;
    mFrame = 0;
  }

  return success;
}

bool ColorFader::fadeOut() {
  bool success = mStatus == ESTATUS_HIDDEN;

  if (success) {
    mStatus = ESTATUS_FADE_OUT;
    mFrame = 0;
  }

  return success;
}

int ColorFader::calc() {
  bool finished = false;

  if (mStatus == ESTATUS_HIDDEN) {
    mColor.mChannels.a = 0;
  } else if (mStatus == ESTATUS_OPAQUE) {
    mColor.mChannels.a = 255;
  } else if (mStatus == ESTATUS_FADE_IN) {
    u16 frame = mFrame;

    if (mFrame++ > mFrameCount) {
      mStatus = ESTATUS_HIDDEN;
      finished = (mFlag & FLAG_1) != 0;
      frame = mFrameCount;
    }

    mColor.mChannels.a = 255 - (frame * 255 / mFrameCount);
  } else if (mStatus == ESTATUS_FADE_OUT) {
    u16 frame = mFrame++;

    if (frame > mFrameCount) {
      if (frame > mFrameCount + 1) {
        mStatus = ESTATUS_OPAQUE;
        finished = (mFlag & FLAG_2) != 0;
      }

      frame = mFrameCount;
    }

    mColor.mChannels.a = frame * 255 / mFrameCount;
  }

  return finished;
}

static inline f32 getWidth(const ColorFader* f) {
  return f->mRightX - f->mLeftX;
}
static inline f32 getHeight(const ColorFader* f) {
  return f->mBottomY - f->mTopY;
}

void ColorFader::draw() {
  if (mColor.mChannels.a == 0) {
    return;
  }

  union {
    Mtx44 m;
    f64 align;
  } projMtx;
  C_MTXOrtho(projMtx.m, mTopY, mBottomY, mLeftX, mRightX, 0.0f, 1.0f);
  GXSetProjection(projMtx.m[0], 1);

  GXSetViewport(mLeftX, mTopY, getWidth(this), getHeight(this), 0.0f, 1.0f);
  GXSetScissor((u32)mLeftX, (u32)mTopY, (u32)getWidth(this),
               (u32)getHeight(this));

  union {
    Mtx m;
    f64 align;
  } posMtx;
  PSMTXIdentity(posMtx.m);
  GXLoadPosMtxImm(posMtx.m, 0);
  GXSetCurrentMtx(0);

  GXClearVtxDesc();
  GXInvalidateVtxCache();
  GXSetVtxDesc(GX_ATTR_VTX_POS, 1);
  GXSetVtxAttrFmt(0, GX_ATTR_VTX_POS, 1, 4, 0);

  GXSetNumChans(1);
  GXSetChanMatColor(4, mColor);
  GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);

  GXSetNumTexGens(0);
  GXSetNumIndStages(0);
  __GXSetIndirectMask(0);

  GXSetNumTevStages(1);
  GXSetTevOp(GX_TEV_STAGE_ID_0, 4);
  GXSetTevOrder(0, 0xFF, 0xFF, 4);

  if (mColor.mChannels.a == 255) {
    GXSetBlendMode(0, 1, 0, 15);
  } else {
    GXSetBlendMode(1, 4, 5, 15);
  }

  GXSetColorUpdate(1);
  GXSetAlphaUpdate(1);
  GXSetZMode(0, 0, 0);
  GXSetCullMode(2);

  GXBegin(0x80, 0, 4);
  {
    GXPosition3f32(mLeftX, mTopY, 0.0f);
    GXPosition3f32(mRightX, mTopY, 0.0f);
    GXPosition3f32(mRightX, mBottomY, 0.0f);
    GXPosition3f32(mLeftX, mBottomY, 0.0f);
  }
  GXEnd();
}

ColorFader::~ColorFader() {}

} // namespace EGG
