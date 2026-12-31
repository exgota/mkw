#pragma legacy_struct_alignment on
#include <egg/gfx/eggPostEffectBase.hpp>
#include <rvl/gx/gxAttr.h>
#include <rvl/gx/gxBump.h>
#include <rvl/gx/gxTev.h>

extern "C" {
extern const GXColor lbl_80388B44;
}

namespace EGG {

class PostEffectSimple : public PostEffectBase {
public:
  PostEffectSimple();
  virtual void setMaterialInternal();

  GXColor mColor;    // 0x28
  f32 mIntensity;    // 0x2c
  u32 mTevScale;     // 0x30
  s32 mAlphaMode;    // 0x34
};

PostEffectSimple::PostEffectSimple()
    : mColor(lbl_80388B44),
      mIntensity(1.0f),
      mTevScale(0),
      mAlphaMode(1) {}

#pragma legacy_struct_alignment off

void PostEffectSimple::setMaterialInternal() {
  loadTextureInternal();
  GXColor c;
  c.r = mColor.r;
  c.g = mColor.g;
  c.b = mColor.b;
  c.a = mColor.a;
  if (mIntensity < 1.0f) {
    scaleColor(c, c, true, mIntensity);
  }
  setMatColorChannel();
  GXSetNumTexGens(1);
  GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
  setMatInd();
  GXSetNumTevStages(1);
  GXSetTevDirect(GX_TEV_STAGE_ID_0);
  GXSetTevSwapMode(0, 0, 0);
  GXSetTevSwapModeTable(GX_TEV_SWAP_SEL_0, 0, 1, 2, 3);
  GXSetTevKColorSel(GX_TEV_STAGE_ID_0, 12);
  GXSetTevKAlphaSel(GX_TEV_STAGE_ID_0, 28);
  GXSetTevKColor(GX_TEV_REG_ID_0, c);
  GXSetTevOrder(0, 0, mTex1.mTexMapID, 0xff);
  GXSetTevColorIn(GX_TEV_STAGE_ID_0, 15, 8, 14, 15);
  GXSetTevColorOp(GX_TEV_STAGE_ID_0, 0, 0, mTevScale, 1, 0);
  switch (mAlphaMode) {
  case 0:
    GXSetTevAlphaIn(GX_TEV_STAGE_ID_0, 7, 7, 7, 6);
    break;
  case 1:
    GXSetTevAlphaIn(GX_TEV_STAGE_ID_0, 7, 4, 6, 7);
    break;
  case 2:
    GXSetTevColorIn(GX_TEV_STAGE_ID_0, 15, 9, 14, 15);
    GXSetTevAlphaIn(GX_TEV_STAGE_ID_0, 7, 7, 7, 6);
    break;
  }
  GXSetTevAlphaOp(GX_TEV_STAGE_ID_0, 0, 0, mTevScale, 1, 0);
  setMatPE();
}

} // namespace EGG
