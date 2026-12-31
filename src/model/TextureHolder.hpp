// Layout and names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), 3D/TextureHolder.hpp
#pragma once

#include <rk_types.h>
#include <rvl/gx/gx.h>

namespace EGG {
class CpuTexture;
class Heap;
} // namespace EGG

/// A texture that parts of the screen can be copied to.
class TextureHolder {
public:
  TextureHolder(u16 width, u16 height, u32 format, EGG::Heap* heap);
  virtual ~TextureHolder();

  GXTexObj* getTextureObject() { return &mTextureObject; }

  EGG::CpuTexture* mTexture; // 0x04
  GXTexObj mTextureObject; // 0x08
};
static_assert(sizeof(TextureHolder) == 0x28);
