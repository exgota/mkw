// Reference: zeldaret/ss, egg/gfx/eggScreenEffectBlur.h
// Class name from Pulsar (MIT, Copyright (c) 2023 MelgMKW), core/egg/3D/PostEffects/OutlineEffect.hpp
#pragma once

#include <egg/core/eggTextureBuffer.hpp>
#include <egg/gfx/eggPostEffectBlur.hpp>
#include <egg/gfx/eggPostEffectOutline.hpp>

namespace EGG {

class ScreenEffect {
public:
  ScreenEffect();

  u8 mFlags; // 0x00
#ifndef __MWERKS__
  u8 mPadding[3]; // other compilers would put members of derived classes here
#endif
  virtual ~ScreenEffect() {} // 0x08
};
static_assert(sizeof(ScreenEffect) == 0x8);

/// Draws an outline around everything on the screen, with an optional blur.
class OutlineEffect : public ScreenEffect {
public:
  enum Flag {
    FLAG_KEEP_SCREEN = 0x1,
    FLAG_BLUR = 0x2,
    FLAG_4 = 0x4,
  };

  OutlineEffect();
  virtual ~OutlineEffect(); // 0x08

  void setupDraw();
  void draw();

  u8 unk_08;                  // 0x08
  u8 unk_09;                  // 0x09
  u32 unk_0C;                 // 0x0c
  u8 _10[4];                  // 0x10
  f32 unk_14;                 // 0x14
  f32 unk_18;                 // 0x18
  f32 unk_1C;                 // 0x1c
  f32 unk_20;                 // 0x20
  f32 unk_24;                 // 0x24
  f32 unk_28;                 // 0x28
  GXColor mColor;             // 0x2c
  PostEffectOutline* mOutline; // 0x30
  PostEffectBlur* mBlur;      // 0x34
  TextureBuffer* mBuffer;     // 0x38
};
static_assert(sizeof(OutlineEffect) == 0x3c);

} // namespace EGG
