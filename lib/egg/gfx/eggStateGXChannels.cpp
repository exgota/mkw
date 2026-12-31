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
void GXSetChanAmbColor(int chan, const GXColor* amb_color);
void GXSetChanMatColor(int chan, const GXColor* mat_color);

void StateGX_resetChannels() {
  GXColor amb0;
  GXColor amb1;
  GXColor mat0;
  GXColor mat1;
  GXColor color;

  GXSetNumChans(1);
  color.r = lbl_803890E8;
  color.g = lbl_803890E9;
  color.b = lbl_803890EA;
  color.a = lbl_803890EB;
  GXSetChanAmbColor(4, &CopyColorWord(amb0, color));
  GXSetChanAmbColor(5, &CopyColorWord(amb1, color));
  GXSetChanMatColor(4, &CopyColorWord(mat0, color));
  GXSetChanMatColor(5, &CopyColorWord(mat1, color));
  GXSetCullMode(2);
  GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
  GXSetChanCtrl(5, 0, 0, 0, 0, 2, 2);
}
} // extern "C"
