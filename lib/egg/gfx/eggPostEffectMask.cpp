#pragma legacy_struct_alignment on
#include <egg/gfx/eggPostEffectBase.hpp>
#include <rvl/gx/gxAttr.h>
#include <rvl/gx/gxBump.h>
#include <rvl/gx/gxTev.h>

extern "C" {
extern const GXColor lbl_80388B44;
}

namespace EGG {

class PostEffectMask : public PostEffectBase {
public:
  PostEffectMask();
  virtual void setMaterialInternal();

  int getTevScale() const { return static_cast<int>(field_0x1B8); }

  int field_0x28;     // 0x28
  GXColor mColor;     // 0x2c
  f32 field_0x30;     // 0x30
  f32 field_0x34;     // 0x34
  u8 _38[0x180];      // 0x38
  u8 field_0x1B8;     // 0x1b8
};

PostEffectMask::PostEffectMask()
    : field_0x28(0),
      mColor(lbl_80388B44),
      field_0x30(0.0f),
      field_0x34(1.0f),
      field_0x1B8(1) {}

#pragma legacy_struct_alignment off

void PostEffectMask::setMaterialInternal() {
  bool hasTex2 = mTex2.mpTex != nullptr;
  loadTextureInternal();
  GXColor resColor;
  scaleColor(resColor, mColor, false, field_0x30);
  setMatColorChannel();
  GXSetNumTexGens(2);

  GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
  GXSetTexCoordGen2(1, 1, 4, 0x3c, 0, 0x7d);
  setMatInd();
  GXSetTevSwapModeTable(GX_TEV_SWAP_SEL_0, 0, 1, 2, 3);
  GXSetTevDirect(GX_TEV_STAGE_ID_0);
  GXSetTevSwapMode(0, 0, 0);
  GXSetTevDirect(GX_TEV_STAGE_ID_1);
  GXSetTevSwapMode(1, 0, 0);
  int scale = field_0x28 == 0 ? getTevScale() : 0;

  GXColor c = resColor;
  GXSetTevOrder(0, 0, mTex1.mTexMapID, 0xff);
  GXSetTevKColorSel(GX_TEV_STAGE_ID_0, 12);
  GXSetTevKAlphaSel(GX_TEV_STAGE_ID_0, 28);
  GXSetTevKColor(GX_TEV_REG_ID_0, c);
  GXSetTevColorIn(GX_TEV_STAGE_ID_0, 14, 15, 15, 8);
  GXSetTevColorOp(GX_TEV_STAGE_ID_0, 1, 0, scale, 1, 0);
  GXSetTevAlphaIn(GX_TEV_STAGE_ID_0, 6, 7, 7, 4);
  GXSetTevAlphaOp(GX_TEV_STAGE_ID_0, 1, 0, scale, 1, 0);

  switch (field_0x28) {
  case 0: {
    if (hasTex2) {
      GXSetNumTevStages(2);
      GXSetTevOrder(1, 1, mTex2.mTexMapID, 0xff);
      GXSetTevColorIn(GX_TEV_STAGE_ID_1, 15, 8, 0, 15);
      GXSetTevColorOp(GX_TEV_STAGE_ID_1, 0, 0, 0, 1, 0);
      GXSetTevAlphaIn(GX_TEV_STAGE_ID_1, 7, 4, 0, 7);
      GXSetTevAlphaOp(GX_TEV_STAGE_ID_1, 0, 0, 0, 1, 0);
      mBlendMode = 0;
    } else {
      GXSetNumTevStages(1);
      mBlendMode = 10;
    }
    break;
  }
  case 1: {
    if (hasTex2) {
      GXSetNumTevStages(3);
      scale = getTevScale();
      GXSetTevOrder(1, 0, mTex1.mTexMapID, 0xff);
      GXSetTevColorIn(GX_TEV_STAGE_ID_1, 15, 0, 9, 15);
      GXSetTevColorOp(GX_TEV_STAGE_ID_1, 0, 0, scale, 1, 0);
      GXSetTevAlphaIn(GX_TEV_STAGE_ID_1, 7, 7, 7, 7);
      GXSetTevAlphaOp(GX_TEV_STAGE_ID_1, 0, 0, 0, 1, 0);
      GXSetTevOrder(2, 1, mTex2.mTexMapID, 0xff);
      GXSetTevColorIn(GX_TEV_STAGE_ID_2, 15, 8, 0, 15);
      GXSetTevColorOp(GX_TEV_STAGE_ID_2, 0, 0, 0, 1, 0);
      GXSetTevAlphaIn(GX_TEV_STAGE_ID_2, 7, 4, 0, 7);
      GXSetTevAlphaOp(GX_TEV_STAGE_ID_2, 0, 0, 0, 1, 0);
      mBlendMode = 0;
    } else {
      GXSetNumTevStages(2);
      scale = getTevScale();
      GXSetTevOrder(1, 0, mTex1.mTexMapID, 0xff);
      GXSetTevColorIn(GX_TEV_STAGE_ID_1, 15, 0, 9, 15);
      GXSetTevColorOp(GX_TEV_STAGE_ID_1, 0, 0, scale, 1, 0);
      GXSetTevAlphaIn(GX_TEV_STAGE_ID_1, 7, 7, 7, 7);
      GXSetTevAlphaOp(GX_TEV_STAGE_ID_1, 0, 0, 0, 1, 0);
      mBlendMode = 10;
    }
    break;
  }
  }

  setMatPE();
}

} // namespace EGG
