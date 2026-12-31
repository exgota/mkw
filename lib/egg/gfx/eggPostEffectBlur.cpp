#pragma legacy_struct_alignment on
#include <egg/gfx/eggPostEffectBlur.hpp>
#include <nw4r/math/mathTriangular.hpp>
#include <rvl/gx/gxBump.h>
#include <rvl/gx/gxTransform.h>

extern "C" {
void DrawGX_setBlendMode(u32 blendMode);
u32 GXUtility_getTexCoordGenVal(int idx);

enum MyGXTevStageID { MY_GX_TEVSTAGE0 = 0 };
enum MyGXTevColorArg {
  MY_GX_CC_CPREV = 0,
  MY_GX_CC_TEXC = 8,
  MY_GX_CC_KONST = 14,
  MY_GX_CC_ZERO = 15,
};
enum MyGXTevAlphaArg {
  MY_GX_CA_APREV = 0,
  MY_GX_CA_TEXA = 4,
  MY_GX_CA_KONST = 6,
  MY_GX_CA_ZERO = 7,
};
enum MyGXTevScale {
  MY_GX_CS_SCALE_1 = 0,
  MY_GX_CS_DIVIDE_2 = 3,
};
enum MyGXTevKColorID { MY_GX_KCOLOR0 = 0 };

void GXSetNumTexGens(u8);
void GXSetTexCoordGen2(int, int, int, u32, int, int);
void GXLoadTexMtxImm(const void*, u32, int);
void GXSetNumTevStages(u8);
void GXSetTevSwapMode(MyGXTevStageID, int, int);
void GXSetTevKColorSel(MyGXTevStageID, int);
void GXSetTevKAlphaSel(MyGXTevStageID, int);
void GXSetTevKColor(MyGXTevKColorID, GXColor);
void GXSetTevOrder(MyGXTevStageID, int, int, int);
void GXSetTevColorIn(MyGXTevStageID, MyGXTevColorArg, MyGXTevColorArg, MyGXTevColorArg, MyGXTevColorArg);
void GXSetTevAlphaIn(MyGXTevStageID, MyGXTevAlphaArg, MyGXTevAlphaArg, MyGXTevAlphaArg, MyGXTevAlphaArg);
void GXSetTevColorOp(MyGXTevStageID, int, int, MyGXTevScale, u8, int);
void GXSetTevAlphaOp(MyGXTevStageID, int, int, MyGXTevScale, u8, int);
}

static inline f32 getAngle(const f32& start, int idx, f32 invNum) {
  return start + 6.2831854820251465f * (invNum * idx);
}

namespace EGG {

inline void PostEffectBlur::BlurData::reset() {
  mNum = 16;
  GXColor c = {0xD7, 0xD7, 0xD7, 0xD7};
  mColor = c;
  mStartAngle = 0.0f;
  mRadius = 1.0f;
}

PostEffectBlur::PostEffectBlur() : mNumBlurData(1), mColorScale(1.0f) {
  BlurData* it = mBlurData;
  for (int i = 0; i < 4; i++, it++) {
    it->reset();
  }
}

void PostEffectBlur::draw(f32 width, f32 height) {
  loadTextureInternal();
  setMatColorChannel();
  setMatInd();
  setMatPE();
  setVtxState();

  f32 invW = 1.0f / mTex1.mpTex->mWidth;
  f32 invH = 1.0f / mTex1.mpTex->mHeight;
  for (u8 i = 0; i < mNumBlurData; i++) {
    int maxPass = (mBlurData[i].mNum - 1) / 8;
    for (u8 j = 0; j <= maxPass; j++) {
      drawBlurPass(i, j, invW, invH);
      drawScreenInternal(mOffsetX, mOffsetY, width * mScaleX, height * mScaleY);
      DrawGX_setBlendMode(2);
    }
  }
}

#pragma legacy_struct_alignment off
void PostEffectBlur::drawBlurPass(u8 idx, u8 pass, f32 invW, f32 invH) {
  const BlurData& data = mBlurData[idx];
  u8 numTexGens = data.mNum - (u8)(pass * 8);
  if (numTexGens > 8) {
    numTexGens = 8;
  }
  f32 invNum = 1.0f / data.mNum;
  int sampleIdx = pass * 8;
  GXSetNumTexGens(numTexGens);
  for (int i = 0; i < numTexGens; i++) {
    u32 texMtx = GXUtility_getTexCoordGenVal(i);
    GXSetTexCoordGen2(i, 1, 4, texMtx, 0, 0x7D);

    f32 s, c;
    f32 ang = getAngle(data.mStartAngle, sampleIdx, invNum);
    nw4r::math::SinCosFIdx(&s, &c, ang * (256.0f / 6.2831854820251465f));

    f32 mtx[2][4] = {
        {1.0f, 0.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f, 0.0f},
    };
    mtx[0][2] = invW * (c * data.mRadius);
    mtx[1][2] = invH * (s * data.mRadius);
    GXLoadTexMtxImm(mtx, texMtx, 1);
    sampleIdx++;
  }

  bool isSmallColor =
      data.mColor.r < 0x80 && data.mColor.g < 0x80 && data.mColor.b < 0x80;
  bool isSmallAlpha = data.mColor.a < 0x80;

  f32 colorScale = mColorScale * (isSmallColor ? 2.0f : 1.0f);
  f32 alphaScale = mColorScale * (isSmallAlpha ? 2.0f : 1.0f);

  f32 fs[4];
  fs[0] = data.mColor.r * colorScale;
  fs[1] = data.mColor.g * colorScale;
  fs[2] = data.mColor.b * colorScale;
  fs[3] = data.mColor.a * alphaScale;

  GXColor clr;
  clr.r = fs[0] < 255.0f ? fs[0] : 255.0f;
  clr.g = fs[1] < 255.0f ? fs[1] : 255.0f;
  clr.b = fs[2] < 255.0f ? fs[2] : 255.0f;
  clr.a = fs[3] < 255.0f ? fs[3] : 255.0f;

  GXSetTevKColor(MY_GX_KCOLOR0, clr);
  GXSetNumTevStages(numTexGens);
  for (int i = 0; i < numTexGens; i++) {
    MyGXTevStageID stg = static_cast<MyGXTevStageID>(i);
    GXSetTevDirect(i);
    GXSetTevSwapMode(stg, 0, 0);
    MyGXTevColorArg cc = i > 0 ? MY_GX_CC_CPREV : MY_GX_CC_ZERO;
    MyGXTevAlphaArg ca = i > 0 ? MY_GX_CA_APREV : MY_GX_CA_ZERO;
    GXSetTevKColorSel(stg, 0xC);
    GXSetTevKAlphaSel(stg, 0x1C);
    GXSetTevOrder(stg, i, mTex1.mTexMapID, 0xFF);
    GXSetTevColorIn(stg, MY_GX_CC_ZERO, MY_GX_CC_TEXC, MY_GX_CC_KONST, cc);
    GXSetTevAlphaIn(stg, MY_GX_CA_ZERO, MY_GX_CA_TEXA, MY_GX_CA_KONST, ca);

    bool isLast = (i == numTexGens - 1);
    MyGXTevScale csColor =
        (isSmallColor && isLast) ? MY_GX_CS_DIVIDE_2 : MY_GX_CS_SCALE_1;
    MyGXTevScale csAlpha =
        (isSmallAlpha && isLast) ? MY_GX_CS_DIVIDE_2 : MY_GX_CS_SCALE_1;
    GXSetTevColorOp(stg, 0, 0, csColor, isLast, 0);
    GXSetTevAlphaOp(stg, 0, 0, csAlpha, isLast, 0);
  }
}

} // namespace EGG
