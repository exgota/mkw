#include <egg/gfx/eggPostEffectBase.hpp>
#include <rvl/gx/gxAttr.h>
#include <rvl/gx/gxBump.h>
#include <rvl/gx/gxTexture.h>

extern "C" {
extern const GXColor lbl_80388B44;

enum MyGXTevStageID {
  MY_GX_TEVSTAGE0 = 0,
};
enum MyGXTevColorArg {
  MY_GX_CC_CPREV = 0,
  MY_GX_CC_C0 = 2,
  MY_GX_CC_TEXC = 8,
  MY_GX_CC_KONST = 14,
  MY_GX_CC_ZERO = 15,
};
enum MyGXTevAlphaArg {
  MY_GX_CA_APREV = 0,
  MY_GX_CA_A0 = 1,
  MY_GX_CA_TEXA = 4,
  MY_GX_CA_KONST = 6,
  MY_GX_CA_ZERO = 7,
};
enum MyGXTevKColorID {
  MY_GX_KCOLOR0 = 0,
  MY_GX_KCOLOR2 = 2,
};
void GXSetNumTevStages(u8);
void GXSetTevSwapMode(MyGXTevStageID, int, int);
void GXSetTevKColorSel(MyGXTevStageID, int);
void GXSetTevKAlphaSel(MyGXTevStageID, int);
void GXSetTevKColor(MyGXTevKColorID, GXColor);
void GXSetTevOrder(MyGXTevStageID, int, int, int);
void GXSetTevColorIn(MyGXTevStageID, MyGXTevColorArg, MyGXTevColorArg, MyGXTevColorArg, MyGXTevColorArg);
void GXSetTevAlphaIn(MyGXTevStageID, MyGXTevAlphaArg, MyGXTevAlphaArg, MyGXTevAlphaArg, MyGXTevAlphaArg);
void GXSetTevColorOp(MyGXTevStageID, int, int, int, int, int);
void GXSetTevAlphaOp(MyGXTevStageID, int, int, int, int, int);
}

namespace EGG {

static inline void loadCpuTex(CpuTexture* tex, GXTexMapID id) {
  GXTexObj obj;
  tex->getTexObj(&obj);
  GXLoadTexObj(&obj, id);
}

class PostEffectBlurGather : public PostEffectBase {
public:
  struct BlurGatherData {
    CpuTexture* mpCapTexture; // 0x00
    GXTexMapID mTexMapId;     // 0x04
    GXColor mColor;           // 0x08
    f32 mColorScale;          // 0x0c
    u8 field_0x10;            // 0x10

    void reset() {
      mpCapTexture = nullptr;
      mColor.r = lbl_80388B44.r;
      mColor.g = lbl_80388B44.g;
      mColor.b = lbl_80388B44.b;
      mColor.a = lbl_80388B44.a;
      mColorScale = 1.0f;
      field_0x10 = 0;
    }
  };

  PostEffectBlurGather();
  virtual void setMaterialInternal();

  u8 mNumBlurGatherData;           // 0x28
  u8 mFlags;                       // 0x29
  f32 mColorScale;                 // 0x2c
  BlurGatherData mBlurGatherData[3]; // 0x30
};

PostEffectBlurGather::PostEffectBlurGather() {
  mNumBlurGatherData = 1;
  mFlags = 1;
  mColorScale = 0.5f;
  mBlurGatherData[0].reset();
  mBlurGatherData[1].reset();
  mBlurGatherData[2].reset();
}

void PostEffectBlurGather::setMaterialInternal() {
  u8 hasExtraStage = (mTex1.mpTex != nullptr && (mFlags & 1) == 0) ? 1 : 0;
  u8 numStages = mNumBlurGatherData + hasExtraStage * 2;
  setMatColorChannel();
  u8 numStagesFirst = mNumBlurGatherData + hasExtraStage;
  GXSetNumTexGens(numStagesFirst);
  int i;
  for (i = 0; i < numStagesFirst; i++) {
    GXSetTexCoordGen2(i, 1, 4, 0x3c, 0, 0x7d);
    if (i < mNumBlurGatherData) {
      loadCpuTex(mBlurGatherData[i].mpCapTexture, mBlurGatherData[i].mTexMapId);
    } else {
      loadTextureInternal();
    }
  }

  f32 v = mColorScale * 255.0f;
  GXColor c = {(u8)v, (u8)v, (u8)v, (u8)v};
  setMatInd();
  GXSetNumTevStages(numStages);

  for (i = 0; i < numStages; i++) {
    BlurGatherData& k = mBlurGatherData[i];
    MyGXTevStageID stage = static_cast<MyGXTevStageID>(i);
    GXSetTevDirect(stage);
    GXSetTevSwapMode(stage, 0, 0);
    if (i < mNumBlurGatherData) {
      GXColor scaledColor;
      scaleColor(scaledColor, k.mColor, false, k.mColorScale);

      GXSetTevKColorSel(stage, 12 + i);
      GXSetTevKAlphaSel(stage, 28 + i);
      GXSetTevKColor(static_cast<MyGXTevKColorID>(i), scaledColor);
      GXSetTevOrder(stage, i, k.mTexMapId, 0xff);
      GXSetTevColorIn(stage, MY_GX_CC_ZERO, MY_GX_CC_TEXC, MY_GX_CC_KONST,
                      stage == 0 ? MY_GX_CC_ZERO : MY_GX_CC_CPREV);
      GXSetTevColorOp(stage, 0, 0, 0, 1, i == mNumBlurGatherData - 1 ? 1 : 0);
      GXSetTevAlphaIn(stage, MY_GX_CA_ZERO, MY_GX_CA_TEXA, MY_GX_CA_KONST,
                      stage == 0 ? MY_GX_CA_ZERO : MY_GX_CA_APREV);
      GXSetTevAlphaOp(stage, 0, 0, 0, 1, i == mNumBlurGatherData - 1 ? 1 : 0);
    } else if (stage == mNumBlurGatherData) {
      GXSetTevKColorSel(stage, 14);
      GXSetTevKAlphaSel(stage, 30);
      GXSetTevKColor(MY_GX_KCOLOR2, c);
      GXSetTevOrder(stage, i, mTex1.mTexMapID, 0xff);
      GXSetTevColorIn(stage, MY_GX_CC_KONST, MY_GX_CC_ZERO, MY_GX_CC_ZERO, MY_GX_CC_TEXC);
      GXSetTevColorOp(stage, 1, 0, 2, 1, 0);
      GXSetTevAlphaIn(stage, MY_GX_CA_KONST, MY_GX_CA_ZERO, MY_GX_CA_ZERO, MY_GX_CA_TEXA);
      GXSetTevAlphaOp(stage, 1, 0, 2, 1, 0);
    } else {
      GXSetTevOrder(stage, 0xff, 0xff, 0xff);
      GXSetTevColorIn(stage, MY_GX_CC_C0, MY_GX_CC_ZERO, MY_GX_CC_CPREV, MY_GX_CC_ZERO);
      GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
      GXSetTevAlphaIn(stage, MY_GX_CA_A0, MY_GX_CA_ZERO, MY_GX_CA_APREV, MY_GX_CA_ZERO);
      GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
    }
  }
  setMatPE();
}

} // namespace EGG
