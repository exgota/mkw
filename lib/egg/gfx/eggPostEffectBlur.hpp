#pragma once

#include <egg/gfx/eggPostEffectBase.hpp>

namespace EGG {

/// Blurs a captured picture by drawing it several times around a circle.
class PostEffectBlur : public PostEffectBase {
public:
  struct BlurData {
    u8 mNum;         // 0x00
    GXColor mColor;  // 0x01
    f32 mStartAngle; // 0x08
    f32 mRadius;     // 0x0C

    void reset();
  };

  u8 mNumBlurData;       // 0x28
  f32 mColorScale;       // 0x2C
  BlurData mBlurData[4]; // 0x30

  PostEffectBlur();
  virtual void draw(f32 width, f32 height);
  void drawBlurPass(u8 idx, u8 pass, f32 invW, f32 invH);
};
static_assert(sizeof(PostEffectBlur) == 0x70);

} // namespace EGG
