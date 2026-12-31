// Reference: zeldaret/ss, egg/gfx/eggPostEffectMaskDOF.h
#pragma once

#include <egg/gfx/eggPostEffectBase.hpp>
#include <egg/math/eggVector.hpp>

namespace EGG {

/// Makes the near, middle and far mask for depth of field from a captured depth picture.
class PostEffectMaskDOF : public PostEffectBase {
public:
  PostEffectMaskDOF();
  virtual ~PostEffectMaskDOF() {} // 0x08

  void setUpGradation();

  virtual void draw(f32 width, f32 height); // 0x0c
  virtual void setMaterialInternal();       // 0x10

  static const GXColor& getNearColor();
  static const GXColor& getFarColor();
  static const GXColor& getCenterColor();

  u8 unk_28;                // 0x28
  CpuTexture* mTextures[3]; // 0x2c
  CpuTexture* mTexture;     // 0x38
  u8 _3C[4];                // 0x3c
  f32 unk_40;               // 0x40
  f32 unk_44;               // 0x44
  f32 unk_48;               // 0x48
  Vector2f unk_4C;          // 0x4c
  u8 _54[4];                // 0x54
  int mTextureIdx;          // 0x58
  int unk_5C;               // 0x5c
};
static_assert(sizeof(PostEffectMaskDOF) == 0x60);

} // namespace EGG
