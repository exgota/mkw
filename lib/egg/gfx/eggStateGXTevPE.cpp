#include <egg/gfx/eggStateGXInternal.hpp>

struct GXColor {
  u8 r;
  u8 g;
  u8 b;
  u8 a;
};

namespace {
inline GXColor& CopyColorWord(GXColor& copy, const GXColor& color) {
  *reinterpret_cast<u32*>(&copy) = *reinterpret_cast<const u32*>(&color);
  return copy;
}
} // namespace

extern "C" {
extern const u8 lbl_803890E8;
extern const u8 lbl_803890E9;
extern const u8 lbl_803890EA;
extern const u8 lbl_803890EB;
extern const f32 lbl_803890F0;
extern const f32 lbl_803890F4;

void GXSetTevKColor(int id, const GXColor* color);
void GXSetTevColor(int id, const GXColor* color);
void GXSetFog(int type, f32 startz, f32 endz, f32 nearz, f32 farz, const GXColor* color);

void StateGX_resetTevs() {
  GXColor kcopy;
  GXColor ccopy;
  GXColor color1;
  GXColor color2;

  GXSetNumTevStages(1);

  for (u32 i = 0; i < 16; i++) {
    GXSetTevDirect(i);
    GXSetTevOrder(i, 0xff, 0xff, 0xff);
    GXSetTevColorIn(i, 15, 15, 15, 15);
    GXSetTevColorOp(i, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(i, 7, 7, 7, 7);
    GXSetTevAlphaOp(i, 0, 0, 0, 1, 0);
    GXSetTevSwapMode(i, 0, 0);
  }

  u8 r = lbl_803890E8;
  u8 g = lbl_803890E9;
  u8 b = lbl_803890EA;
  u8 a = lbl_803890EB;

  color1.r = r;
  color1.g = g;
  color1.b = b;
  color1.a = a;

  color2.r = r;
  color2.g = g;
  color2.b = b;
  color2.a = a;

  for (u32 i = 0; i < 4; i++) {
    GXSetTevKColor(i, &CopyColorWord(kcopy, color1));
  }

  for (u32 i = 0; i < 4; i++) {
    GXSetTevColor(i, &CopyColorWord(ccopy, color2));
  }

  GXSetTevSwapModeTable(0, 0, 1, 2, 3);
  GXSetTevSwapModeTable(1, 0, 0, 0, 3);
  GXSetTevSwapModeTable(2, 1, 1, 1, 3);
  GXSetTevSwapModeTable(3, 2, 2, 2, 3);
}

void StateGX_resetPE() {
  GXColor color;

  GXSetBlendMode(1, 4, 5, 5);
  GXSetAlphaCompare(7, 0, 0, 7, 0);
  GXSetZMode(1, 3, 1);

  color.r = lbl_803890E8;
  color.g = lbl_803890E9;
  color.b = lbl_803890EA;
  color.a = lbl_803890EB;
  GXSetFog(0, lbl_803890EC, lbl_803890F0, lbl_803890F4, lbl_803890F0, &color);

  GXSetFogRangeAdj(0, 0, 0);
  GXSetZCompLoc(1);
  GXSetDstAlpha(0, 0);
}
} // extern "C"
