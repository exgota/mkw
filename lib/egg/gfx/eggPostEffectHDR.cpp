#pragma legacy_struct_alignment on
#include <egg/gfx/eggPostEffectBase.hpp>
#include <rvl/gx/gxAttr.h>
#include <rvl/gx/gxBump.h>
#include <rvl/gx/gxTev.h>

extern "C" {
extern const GXColor lbl_80388B44;
}

namespace EGG {

class PostEffectHDR : public PostEffectBase {
public:
  PostEffectHDR();
  virtual void setMaterialInternal();

  void calcScale();

  GXColor mThresholdColor;   // 0x28
  GXColor mExposureColor;    // 0x2c
  f32 mThresholdScale;       // 0x30
  f32 mExposureInv;          // 0x34
  GXColor mFracExposureColor; // 0x38
  GXColor mCutoffColor;      // 0x3c
  GXColor mBrightnessColor;  // 0x40
  int mCutoffTevScale;       // 0x44
  int mExposureTevScale;     // 0x48
  u8 mIsSubtractive;         // 0x4c
  u8 mFlags;                 // 0x4d
};

PostEffectHDR::PostEffectHDR() {
  mBrightnessColor = lbl_80388B44;
  mFracExposureColor = mBrightnessColor;
  mThresholdColor = mBrightnessColor;
  mCutoffColor = mBrightnessColor;
  mExposureColor = mBrightnessColor;

  mExposureInv = 1.0f;
  mThresholdScale = 0.0f;

  mFlags = 0;
  mCutoffTevScale = 0;
  mExposureTevScale = 0;
}

void PostEffectHDR::calcScale() {
  f32 divisor = 6.0f;

  f32 scale = 1.0f / divisor;
  scale = mExposureInv > scale ? mExposureInv : scale;

  mIsSubtractive = false;
  scale = 1.0f / scale - 1.0f;

  if (scale <= 1.0f) {
    mCutoffTevScale = 0;
    mExposureTevScale = 0;
  } else if (scale <= 2.0f) {
    mCutoffTevScale = 0;
    mExposureTevScale = 1;
    scale = 0.5f * (scale - 1.0f);
  } else if (scale <= 3.0f) {
    mCutoffTevScale = 0;
    mExposureTevScale = 1;
    scale = 0.5f * (1.0f + (scale - 2.0f));
  } else if (scale <= 4.0f) {
    mCutoffTevScale = 0;
    mExposureTevScale = 2;
    scale = 0.25f * (scale - 3.0f);
  } else if (scale <= 5.0f) {
    mCutoffTevScale = 0;
    mExposureTevScale = 2;
    scale = 0.25f * (1.0f + (scale - 4.0f));
  }

  GXColor cutoff;
  scaleColor(cutoff, mThresholdColor, true, mThresholdScale);

  GXColor frac;
  scaleColor(frac, mExposureColor, true, scale);

  mFracExposureColor = frac;
  mCutoffColor = cutoff;
}

void PostEffectHDR::setMaterialInternal() {
  calcScale();
  loadTextureInternal();

  bool useStage2 = mFlags & 1;
  int tevStageNum = useStage2 + 2;

  setMatColorChannel();

  GXSetNumTexGens(1);
  GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);

  setMatInd();

  GXSetTevKColor(GX_TEV_REG_ID_0, mCutoffColor);
  GXSetTevKColor(GX_TEV_REG_ID_1, mFracExposureColor);

  GXSetTevSwapModeTable(GX_TEV_SWAP_SEL_0, 0, 1, 2, 3);

  GXSetNumTevStages(static_cast<u8>(tevStageNum));

  for (int i = 0; i < tevStageNum; i++) {
    GXSetTevDirect(static_cast<GXTevStageID>(i));
    GXSetTevSwapMode(static_cast<GXTevStageID>(i), 0, 0);

    switch (i) {
    case 0: {
      GXSetTevKColorSel(static_cast<GXTevStageID>(i), 12);
      GXSetTevOrder(static_cast<GXTevStageID>(i), 0, mTex1.mTexMapID, 0xff);
      GXSetTevColorIn(static_cast<GXTevStageID>(i), 14, 15, 15, 8);
      GXSetTevColorOp(static_cast<GXTevStageID>(i), 1, 0, mCutoffTevScale, 1, 1);
      break;
    }

    case 1: {
      GXSetTevKColorSel(static_cast<GXTevStageID>(i), 13);
      GXSetTevOrder(static_cast<GXTevStageID>(i), 0xff, 0xff, 0xff);
      if (!useStage2) {
        GXSetTevColorIn(static_cast<GXTevStageID>(i), 15, 2, 14, 2);
        GXSetTevColorOp(static_cast<GXTevStageID>(i), mIsSubtractive ? 1 : 0, 0,
                        mExposureTevScale, 1, 0);
      } else {
        GXSetTevColorIn(static_cast<GXTevStageID>(i), 15, 2, 14, 15);
        GXSetTevColorOp(static_cast<GXTevStageID>(i), 0, 0, 0, 1, 0);
      }
      break;
    }

    case 2: {
      GXSetTevOrder(static_cast<GXTevStageID>(i), 0xff, 0xff, 0xff);
      GXSetTevColorIn(static_cast<GXTevStageID>(i), 0, 15, 2, 2);
      GXSetTevColorOp(static_cast<GXTevStageID>(i), mIsSubtractive ? 1 : 0, 0,
                      mExposureTevScale, 1, 0);
      break;
    }

    default:
      break;
    }

    GXSetTevKAlphaSel(static_cast<GXTevStageID>(i), 0);
    GXSetTevAlphaIn(static_cast<GXTevStageID>(i), 7, 7, 7, 6);
    GXSetTevAlphaOp(static_cast<GXTevStageID>(i), 0, 0, 0, 1, 0);
  }

  setMatPE();
}

} // namespace EGG
