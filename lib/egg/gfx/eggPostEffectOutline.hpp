// Layout from Pulsar (MIT, Copyright (c) 2023 MelgMKW), core/egg/3D/PostEffects/PostEffectOutline.hpp
#pragma once

#include <egg/gfx/eggPostEffectBase.hpp>
#include <egg/math/eggVector.hpp>

namespace EGG {

/// Draws an outline around the shapes in the alpha of a captured picture.
class PostEffectOutline : public PostEffectBase {
public:
  PostEffectOutline();
  virtual ~PostEffectOutline() {} // 0x08

  virtual void draw(f32 width, f32 height); // 0x0c
  virtual void setMaterialInternal();       // 0x10

  u32 unk_28;           // 0x28
  u32 unk_2C;           // 0x2c
  u8 unk_30;            // 0x30
  u8 unk_31;            // 0x31
  u8 _32[2];            // 0x32
  s16 unk_34;           // 0x34
  Vector2f unk_38;      // 0x38
  f32 unk_40;           // 0x40
  f32 unk_44;           // 0x44
  f32 unk_48;           // 0x48
  CpuTexture* mTexture; // 0x4c
};
static_assert(sizeof(PostEffectOutline) == 0x50);

} // namespace EGG
