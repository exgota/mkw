#pragma legacy_struct_alignment on
#include <egg/gfx/eggPostEffectBase.hpp>
#include <rvl/gx/gxBump.h>
#include <rvl/gx/gxTransform.h>

extern "C" {
extern const GXColor lbl_80388B44;
u32 GXUtility_getTexCoordGenVal(int idx);

void GXSetNumTexGens(u8);
void GXSetTexCoordGen2(int, int, int, u32, int, int);
void GXLoadTexMtxImm(const void*, u32, int);
void GXSetNumTevStages(u8);
void GXSetTevSwapMode(int, int, int);
void GXSetTevKColorSel(int, int);
void GXSetTevKAlphaSel(int, int);
void GXSetTevKColor(int, GXColor);
void GXSetTevOrder(int, int, int, int);
void GXSetTevColorIn(int, int, int, int, int);
void GXSetTevAlphaIn(int, int, int, int, int);
void GXSetTevColorOp(int, int, int, int, int, int);
void GXSetTevAlphaOp(int, int, int, int, int, int);
}

namespace EGG {

class PostEffectBlurSimple : public PostEffectBase {
public:
  f32 mRadius;    // 0x28
  GXColor mColor; // 0x2C
  u8 mAlpha;      // 0x30
  u32 mTevScale;  // 0x34
  u8 mSkipStage2; // 0x38

  PostEffectBlurSimple();
  virtual void setMaterialInternal();
};

PostEffectBlurSimple::PostEffectBlurSimple()
    : mRadius(1.0f),
      mColor(lbl_80388B44),
      mAlpha(0x80),
      mTevScale(2),
      mSkipStage2(1) {
  mBlendMode = 7;
}

#pragma legacy_struct_alignment off
void PostEffectBlurSimple::setMaterialInternal() {
  loadTextureInternal();
  setMatColorChannel();
  setMatInd();

  u8 num = mSkipStage2 == 0 ? 3 : 2;
  GXSetNumTexGens(num);
  if (mSkipStage2 == 0) {
    GXSetTexCoordGen2(2, 1, 4, 0x3C, 0, 0x7D);
  }

  f32 step = mRadius / mTex1.mpTex->mWidth;
  for (int i = 0; i < 2; i++) {
    u32 texMtx = GXUtility_getTexCoordGenVal(i);
    f32 mtx[2][4] = {
        {1.0f, 0.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f, 0.0f},
    };
    mtx[0][2] = step * (2.0f * i - 1.0f);
    GXSetTexCoordGen2(i, 1, 4, texMtx, 0, 0x7D);
    GXLoadTexMtxImm(mtx, texMtx, 1);
  }

  GXColor kcol = {0, 0, 0, 0};
  kcol.a = mAlpha;
  GXSetNumTevStages(num);
  GXSetTevKColor(0, kcol);

  for (int i = 0; i < num; i++) {
    GXSetTevDirect(i);
    GXSetTevKColorSel(i, 0xC);
    GXSetTevKAlphaSel(i, 0x1C);
    GXSetTevSwapMode(i, 0, 0);

    switch (i) {
    case 0:
      GXSetTevColorIn(i, 15, 15, 15, 8);
      GXSetTevAlphaIn(i, 7, 7, 7, 7);
      GXSetTevColorOp(i, 0, 0, 0, 1, 0);
      GXSetTevAlphaOp(i, 0, 0, 0, 1, 0);
      break;
    case 1:
      GXSetTevColorIn(i, 0, 8, 13, 15);
      GXSetTevAlphaIn(i, 7, 7, 7, 6);
      GXSetTevColorOp(i, 0, 0, mTevScale, 1, 0);
      GXSetTevAlphaOp(i, 0, 0, 0, 1, 0);
      break;
    case 2:
      GXSetTevKAlphaSel(i, 0);
      GXSetTevColorIn(i, 8, 0, 1, 15);
      GXSetTevAlphaIn(i, 7, 7, 7, 6);
      GXSetTevColorOp(i, 0, 0, 0, 1, 0);
      GXSetTevAlphaOp(i, 0, 0, 0, 1, 0);
      break;
    }

    if (i < 2) {
      GXSetTevOrder(i, i, mTex1.mTexMapID, 0xFF);
    } else {
      GXSetTevOrder(i, 2, mTex1.mTexMapID, 0xFF);
    }
  }

  setMatPE();
}

} // namespace EGG
