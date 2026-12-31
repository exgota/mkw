#define VEC3_DTOR_INLINE
#include <egg/gfx/eggPostEffectOutline.hpp>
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

namespace EGG {

static inline void loadCpuTex(CpuTexture* tex, GXTexMapID id) {
  GXTexObj obj;
  tex->getTexObj(&obj);
  GXLoadTexObj(&obj, id);
}

static inline f32 getRamp(f32 x, u16 w) {
  f32 ratio = x / (w - 1);
  if (ratio > 1.0f) {
    ratio = 1.0f;
  }
  return ratio * 255.0f;
}

PostEffectOutline::PostEffectOutline()
    : unk_28(0),
      unk_2C(0),
      unk_30(1),
      unk_31(0xFE),
      unk_34(7),
      unk_38(0.0f, 0.0f),
      unk_40(1.0f),
      unk_44(1.0f),
      unk_48(1.0f) {
  mTexture = new CpuTexture(32, 4, GX_TF_RGBA8);
  mTexture->configure();
  mTexture->allocate(nullptr);
  mTexture->setWrapS(0);
  mTexture->setWrapT(0);

  for (u16 y = 0; y < mTexture->getHeight(); y++) {
    f32 v = (f32)y / (mTexture->getHeight() - 1); // unused
    for (u16 x = 0; x < mTexture->getWidth(); x++) {
      u8 val = getRamp(x, mTexture->getWidth());

      mTexture->setColor(x, y, (GXColor){val, val, val, val});
    }
  }

  mTexture->flush();
  mBlendMode = 0;
}

void PostEffectOutline::draw(f32 width, f32 height) {
  setMaterialInternal();
  setVtxState();
  GXSetVtxAttrFmt(0, GX_ATTR_14, 1, 4, 0);
  GXSetVtxDesc(GX_ATTR_14, 1);

  Mtx mtx;
  PSMTXScale(mtx, width * mScaleX, height * mScaleY, 1.0f);
  PSMTXTransApply(mtx, mtx, mOffsetX, mOffsetY, 0.0f);
  GXLoadPosMtxImm(mtx, 0);

  static const f32 sOffsetX[2][2] = {
    {-1.0f, 1.0f},
    { 0.0f, 0.0f},
  };
  static const f32 sOffsetY[2][2] = {
    { 0.0f, 0.0f},
    {-1.0f, 1.0f},
  };

  const f32 s1 = unk_40 / mTex1.mpTex->mWidth;
  const f32 s2 = unk_40 / mTex1.mpTex->mHeight;
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      f32 mtx[2][4];
      Vector3f a(0.0f, 0.0f, 0.0f);

      f32 sin, cos;
      nw4r::math::SinCosFIdx(&sin, &cos, (256.0f / 6.2831854820251465f) * a.z);

      mtx[0][0] = cos;
      mtx[0][1] = -sin;
      mtx[0][2] = -cos * a.x + sin * a.y + a.x + (s1 * sOffsetX[i][j]);

      mtx[1][0] = sin;
      mtx[1][1] = cos;
      mtx[1][2] = -sin * a.x - cos * a.y + a.y + (s2 * sOffsetY[i][j]);

      mtx[1][3] = 0.0f;
      mtx[0][3] = 0.0f;
      GXLoadTexMtxImm(mtx, GXUtility_getTexCoordGenVal(j), 1);
    }
    if (i == 1 && unk_28 <= 1) {
      GXSetBlendMode(2, 0, 0, 7);
    }
    GXBegin(0x80, 0, 4);
    GXPosition2u8(0, 0);
    GXPosition2f32(unk_38.x, unk_38.y);
    GXPosition2u8(1, 1);
    GXPosition2f32(unk_38.x, unk_38.y);
    GXPosition2u8(2, 2);
    GXPosition2f32(unk_38.x, unk_38.y);
    GXPosition2u8(3, 3);
    GXPosition2f32(unk_38.x, unk_38.y);
  }
}

void PostEffectOutline::setMaterialInternal() {
  loadTextureInternal();
  setMatColorChannel();
  GXSetNumTexGens(4);
  GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
  GXSetTexCoordGen2(1, 1, 5, 0x3c, 0, 0x7d);
  GXSetTexCoordGen2(2, 1, 4, 0x1e, 0, 0x7d);
  GXSetTexCoordGen2(3, 1, 4, 0x21, 0, 0x7d);
  GXSetNumIndStages(3);
  GXSetIndTexOrder(0, 0, mTex1.mTexMapID);
  GXSetIndTexOrder(1, 2, mTex1.mTexMapID);
  GXSetIndTexOrder(2, 3, mTex1.mTexMapID);
  setMatPE();
  loadCpuTex(mTexture, GX_TEXMAP1);

  GXSetNumTevStages(4);
  GXSetTevSwapModeTable(GX_TEV_SWAP_SEL_0, 0, 1, 2, 3);
  GXSetTevDirect(GX_TEV_STAGE_ID_0);
  GXSetTevOrder(GX_TEV_STAGE_ID_0, 1, GX_TEXMAP1, 0xff);

  GXSetTevSwapMode(GX_TEV_STAGE_ID_1, 0, 0);
  GXSetTevOrder(GX_TEV_STAGE_ID_1, 0xff, GX_TEXMAP1, 0xff);
  GXSetTevColorIn(GX_TEV_STAGE_ID_1, 15, 15, 15, 8);
  GXSetTevColorOp(GX_TEV_STAGE_ID_1, 0, 0, 0, 1, 0);
  GXSetTevAlphaIn(GX_TEV_STAGE_ID_1, 7, 7, 7, 4);
  GXSetTevAlphaOp(GX_TEV_STAGE_ID_1, 0, 0, 0, true, 0);

  GXSetTevIndirect(GX_TEV_STAGE_ID_1, 1, 0, 0, 2, 6, 6, true, false, 0);

  GXSetTevSwapMode(GX_TEV_STAGE_ID_2, 0, 0);
  GXSetTevOrder(GX_TEV_STAGE_ID_2, 0xff, GX_TEXMAP1, 0xff);
  GXSetTevColorIn(GX_TEV_STAGE_ID_2, 15, 15, 15, 8);
  GXSetTevColorOp(GX_TEV_STAGE_ID_2, 0, 0, 0, 1, 0);
  GXSetTevAlphaIn(GX_TEV_STAGE_ID_2, 7, 7, 7, 4);
  GXSetTevAlphaOp(GX_TEV_STAGE_ID_2, 0, 0, 0, true, 0);
  GXSetTevIndirect(GX_TEV_STAGE_ID_2, 2, 0, 0, 3, 6, 6, true, false, 0);

  GXSetTevSwapMode(static_cast<GXTevStageID>(3), 0, 0);
  GXSetTevOrder(static_cast<GXTevStageID>(3), 0xff, GX_TEXMAP1, 0xff);
  if ((int)unk_28 == 2) {
    GXSetTevColorIn(static_cast<GXTevStageID>(3), 15, 15, 15, 15);
    GXSetTevAlphaIn(static_cast<GXTevStageID>(3), 7, 7, 7, 4);
    GXSetAlphaCompare(7, 0, 0, 4, unk_31);
  } else {
    GXSetTevColorIn(static_cast<GXTevStageID>(3), 15, 15, 15, 8);
    GXSetTevAlphaIn(static_cast<GXTevStageID>(3), 7, 7, 7, 4);
  }
  GXSetTevColorOp(static_cast<GXTevStageID>(3), 0, 0, 0, 1, 0);
  GXSetTevAlphaOp(static_cast<GXTevStageID>(3), 0, 0, 0, true, 0);
  GXSetTevIndirect(static_cast<GXTevStageID>(3), 0, 0, 0, 1, 6, 6, true, false, 0);
  for (int i = 0; i < 3; i++) {
    static const f32 sIndScale[2][3] = {
      { 1.0f, -1.0f, -1.0f},
      {-1.0f,  1.0f,  1.0f},
    };

    s16 scale = unk_34;
    f32 f1 = (i != 0 ? 0.5f : 1.0f) * (sIndScale[unk_2C][i] * 0.5f);
    f32 f2 = (i == 0 ? unk_44 : 0.0f) * 0.5f;

    f32 v[2][3] = {
      {f1 / 256.0f, f1, 0.0f},
      {f2 / 256.0f, f2, 0.0f},
    };

    GXSetIndTexMtx(static_cast<GXIndTexMtxID>(i + 1), v[0], static_cast<s8>(scale - 2));
  }
}

} // namespace EGG
