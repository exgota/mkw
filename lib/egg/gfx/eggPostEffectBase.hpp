#pragma once

#include <egg/gfx/eggTexture.hpp>
#include <rvl/gx/gx.h>
#include <rvl/gx/gxTexMap.h>
#include <rvl/mtx/mtx.h>

namespace EGG {

class Screen;

class PostEffectBase {
public:
  struct CapTextureWrapper {
    CapTexture* mpTex;
    GXTexMapID mTexMapID;
  };

  u32 mBlendMode;          // 0x00
  CapTextureWrapper mTex1; // 0x04
  CapTextureWrapper mTex2; // 0x0c
  f32 mOffsetX;            // 0x14
  f32 mOffsetY;            // 0x18
  f32 mScaleX;             // 0x1c
  f32 mScaleY;             // 0x20

  PostEffectBase();
  virtual ~PostEffectBase() {} // 0x08

  virtual void draw(f32 width, f32 height);                                        // 0x0c
  virtual void setMaterialInternal();                                              // 0x10
  virtual void loadTextureInternal();                                              // 0x14
  virtual void drawScreenInternal(f32 offsetX, f32 offsetY, f32 width, f32 height); // 0x18

  void drawTexture();
  void setVtxState();
  void setMatColorChannel();
  void setMatInd();
  void setMatPE();
  void setBlendModeInternal();

  static void scaleColor(GXColor& out, const GXColor& c, bool bClamp, f32 amount);
  static void lerpColor(GXColor& out, const GXColor& c1, const GXColor& c2, f32 amount);
  static void setProjection(const Screen& screen);
};

} // namespace EGG
