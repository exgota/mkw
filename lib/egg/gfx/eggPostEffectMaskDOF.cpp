#include <egg/gfx/eggPostEffectMaskDOF.hpp>
#include <nw4r/math/mathTriangular.hpp>
#include <rvl/gx/gxAttr.h>
#include <rvl/gx/gxBump.h>
#include <rvl/gx/gxGeometry.h>
#include <rvl/gx/gxPixel.h>
#include <rvl/gx/gxTev.h>
#include <rvl/gx/gxTexture.h>
#include <rvl/gx/gxTransform.h>
#include <rvl/gx/gxVert.h>

extern "C" {
u32 GXUtility_getTexCoordGenVal(int idx);
void GXLoadTexMtxImm(const void*, u32, int);
void GXSetIndTexOrder(int, int, int);
void GXSetTevIndirect(int, int, int, int, int, int, int, u8, u8, int);
void GXSetTexCoordScaleManually(int, u8, u16, u16);
void GXSetTexCoordBias(int, u8, u8);
}

static const GXColor sNearColor = {0x00, 0xFF, 0x00, 0xFF};
static const GXColor sFarColor = {0xFF, 0x00, 0x00, 0x00};
static const GXColor sCenterColor = {0x00, 0x00, 0x00, 0x00};

namespace EGG {

static inline void loadCpuTex(CpuTexture* tex, GXTexMapID id) {
  GXTexObj obj;
  tex->getTexObj(&obj);
  GXLoadTexObj(&obj, id);
}

PostEffectMaskDOF::PostEffectMaskDOF()
    : unk_28(8),
      unk_40(0.5f),
      unk_44(0.0f),
      unk_48(1.0f),
      unk_4C(0.0f, 0.0f),
      mTextureIdx(2),
      unk_5C(2) {
  for (int i = 0; i < 3; i++) {
    mTextures[i] = new CpuTexture(64, 2, GX_TF_RGBA8);
    mTextures[i]->configure();
    mTextures[i]->allocate(nullptr);
    mTextures[i]->setWrapS(0);
    mTextures[i]->setWrapT(0);
  }

  mTexture = new CpuTexture(64, 64, GX_TF_RGBA8);
  mTexture->configure();
  mTexture->allocate(nullptr);
  mTexture->setWrapS(0);
  mTexture->setWrapT(0);
  setUpGradation();
  mBlendMode = 0;
}

void PostEffectMaskDOF::setUpGradation() {
  for (int i = 0; i < 3; i++) {
    const u32 width = mTextures[i]->getWidth();
    const int mid = width / 2;
    for (u16 x = 0; x < mid; x++) {
      f32 val = 1.0f - (f32)x / (mid - 1);

      switch (i) {
        case 1: val *= val; break;
        case 2:
          val *= val;
          val *= val;
          break;
      }

      GXColor clr1, clr2;
      lerpColor(clr1, getCenterColor(), getNearColor(), val);
      lerpColor(clr2, getCenterColor(), getFarColor(), val);

      mTextures[i]->setColor(x, 0, clr1);
      mTextures[i]->setColor(x, 1, clr1);
      mTextures[i]->setColor(width - 1 - x, 0, clr2);
      mTextures[i]->setColor(width - 1 - x, 1, clr2);
    }
    mTextures[i]->flush();
  }

  const u16 width = mTexture->getWidth() / 2;
  for (u16 y = 0; y < mTexture->getHeight(); y++) {
    f32 h = mTexture->mHeight, v = y; // unused
    f32 fy = (f32)y / mTexture->mHeight;
    for (u16 x = 0; x < width; x++) {
      f32 w = width; // unused
      f32 ratio = ((f32)x / width) / (1.0f - fy);

      if (ratio > 1.0f) {
        ratio = 1.0f;
      } else if (ratio < 0.0f) {
        ratio = 0.0f;
      }
      ratio *= ratio;
      ratio *= ratio;
      GXColor clr1, clr2;
      lerpColor(clr1, getCenterColor(), getNearColor(), ratio);
      lerpColor(clr2, getCenterColor(), getFarColor(), ratio);
      mTexture->setColor((width - 1) - x, y, clr1);
      mTexture->setColor(width + x, y, clr2);
    }
  }
  mTexture->flush();
}

void PostEffectMaskDOF::draw(f32 width, f32 height) {
  setMaterialInternal();
  setVtxState();
  GXSetVtxAttrFmt(0, GX_ATTR_14, 1, 4, 0);
  GXSetVtxDesc(GX_ATTR_14, 1);
  Mtx mtx;
  PSMTXScale(mtx, width * mScaleX, height * mScaleY, 1.0f);
  PSMTXTransApply(mtx, mtx, mOffsetX, mOffsetY, 0.0f);
  GXLoadPosMtxImm(mtx, 0);
  GXBegin(0x80, 0, 4);
  GXPosition2u8(0, 0);
  GXPosition2f32(unk_4C.x, unk_4C.y);
  GXPosition2u8(1, 1);
  GXPosition2f32(unk_4C.x, unk_4C.y);
  GXPosition2u8(2, 2);
  GXPosition2f32(unk_4C.x, unk_4C.y);
  GXPosition2u8(3, 3);
  GXPosition2f32(unk_4C.x, unk_4C.y);
  GXSetTexCoordScaleManually(1, 0, 0x40, 0);
  GXSetTexCoordBias(1, 0, 0);
}

void PostEffectMaskDOF::setMaterialInternal() {
  loadTextureInternal();
  setMatColorChannel();
  GXSetNumTexGens(2);
  GXSetTexCoordGen2(0, 1, 4, 0x3c, false, 0x7d);
  GXSetTexCoordGen2(1, 1, 5, 0x3c, false, 0x7d);
  GXSetNumIndStages(1);
  GXSetIndTexOrder(0, 0, mTex1.mTexMapID);
  GXSetIndTexCoordScale(GX_IND_TEX_STAGE_0, GX_IND_TEX_SCALE_0, GX_IND_TEX_SCALE_0);

  CpuTexture *pCpuTex = mTextures[mTextureIdx];
  switch (unk_5C) {
    case 0: {
      GXSetNumTevStages(1);
      GXSetTevSwapModeTable(GX_TEV_SWAP_SEL_0, 0, 1, 2, 3);
      GXSetTevSwapMode(GX_TEV_STAGE_ID_0, 0, 0);
      GXSetTevOrder(GX_TEV_STAGE_ID_0, 1, GX_TEXMAP2, 0xff);
      GXSetTevColorIn(GX_TEV_STAGE_ID_0, 15, 15, 15, 8);
      GXSetTevColorOp(GX_TEV_STAGE_ID_0, 0, 0, 0, 1, 0);
      GXSetTevAlphaIn(GX_TEV_STAGE_ID_0, 7, 7, 7, 4);
      GXSetTevAlphaOp(GX_TEV_STAGE_ID_0, 0, 0, 0, true, 0);
      GXSetTevIndirect(GX_TEV_STAGE_ID_0, 0, 0, 0, 1, 0, 0, false, false, 0);

      s8 scaleExp = 0;
      f32 fVar2 = scaleExp + 1;
      f32 fVar3 = 1.0f / (unk_48 - unk_44);

      f32 fVar1 = fVar3 / fVar2;

      while (fVar1 > (1023.0f / 1024.0f)) {
        fVar1 /= 2.0f;
        fVar2 *= 2.0f;

        scaleExp++;
      }
      while (0.0f < fVar1 && fVar1 < 0.5f) {
        fVar1 *= 2.0f;
        fVar2 /= 2.0f;

        scaleExp--;
      }
      f32 indTexMtx[2][3] = {
        {fVar1 / 256.0f, fVar1, 0.0f},
        {          0.0f,   0.0f, 0.0f}
      };
      GXSetIndTexMtx(static_cast<GXIndTexMtxID>(1), indTexMtx[0], static_cast<s8>(scaleExp - 2));
      unk_4C.x = -(unk_40 * fVar1 * fVar2) + 0.5f;
      if (unk_28 & 8) {
        unk_4C.x = (s32)(unk_4C.x * 128.0f) / 128.0f;
      }
      unk_4C.y = 0.0f;
      GXSetTexCoordScaleManually(1, true, 0x40, 0);
      GXSetTexCoordBias(1, 0, 0);
    } break;
    case 1: {
      pCpuTex = mTexture;
      GXSetNumTevStages(2);
      GXSetTevSwapModeTable(GX_TEV_SWAP_SEL_0, 0, 1, 2, 3);
      GXSetTevDirect(GX_TEV_STAGE_ID_0);
      GXSetTevOrder(GX_TEV_STAGE_ID_0, 1, GX_TEXMAP2, 0xff);
      GXSetTevSwapMode(GX_TEV_STAGE_ID_1, 0, 0);
      GXSetTevOrder(GX_TEV_STAGE_ID_1, 0xff, GX_TEXMAP2, 0xff);
      GXSetTevColorIn(GX_TEV_STAGE_ID_1, 15, 15, 15, 8);
      GXSetTevColorOp(GX_TEV_STAGE_ID_1, 0, 0, 0, 1, 0);
      GXSetTevAlphaIn(GX_TEV_STAGE_ID_1, 7, 7, 7, 4);
      GXSetTevAlphaOp(GX_TEV_STAGE_ID_1, 0, 0, 0, true, 0);
      GXSetTevIndirect(GX_TEV_STAGE_ID_1, 0, 0, 0, 1, 6, 6, true, false, 0);
      unk_4C.y = unk_48;

      f32 val = 1023.0f / 1024.0f;
      f32 indTexMtx[2][3] = {
        {val / 256.0f, val, 0.0f},
        {        0.0f, 0.0f, 0.0f}
      };

      GXSetIndTexMtx(static_cast<GXIndTexMtxID>(1), indTexMtx[0], 8);

      int unk = 1024;
      unk_4C.x = -unk_40 + 0.5f / unk;

      GXSetTexCoordScaleManually(1, 1, 0, 0x40);
      GXSetTexCoordBias(1, 0, 0);
    } break;
    case 2: {
      GXSetNumTevStages(1);
      GXSetTevSwapModeTable(GX_TEV_SWAP_SEL_0, 0, 1, 2, 3);
      GXSetTevSwapMode(GX_TEV_STAGE_ID_0, 0, 0);
      GXSetTevOrder(GX_TEV_STAGE_ID_0, 0xff, GX_TEXMAP2, 0xff);
      GXSetTevColorIn(GX_TEV_STAGE_ID_0, 15, 15, 15, 8);
      GXSetTevColorOp(GX_TEV_STAGE_ID_0, 0, 0, 0, 1, 0);
      GXSetTevAlphaIn(GX_TEV_STAGE_ID_0, 7, 7, 7, 4);
      GXSetTevAlphaOp(GX_TEV_STAGE_ID_0, 0, 0, 0, true, 0);
      GXSetTevIndirect(GX_TEV_STAGE_ID_0, 0, 0, 0, 1, 6, 6, false, false, 0);

      f32 indTexMtx[2][3] = {
        {0.0f, 0.5f, 0.0f},
        {0.0f,  0.0f, 0.0f}
      };
      GXSetIndTexMtx(static_cast<GXIndTexMtxID>(1), indTexMtx[0], -1);

      unk_4C.y = 0.0f;
      unk_4C.x = 0.0f;
    } break;
  }
  loadCpuTex(pCpuTex, GX_TEXMAP2);
  setMatPE();
}

const GXColor &PostEffectMaskDOF::getNearColor() {
  return sNearColor;
}
const GXColor &PostEffectMaskDOF::getFarColor() {
  return sFarColor;
}
const GXColor &PostEffectMaskDOF::getCenterColor() {
  return sCenterColor;
}

} // namespace EGG
