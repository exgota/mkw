// Layout and names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), core/egg/3D/Texture.hpp
#pragma once

#include <egg/core/eggHeap.hpp>
#include <rvl/gx/gx.h>
#include <rvl/gx/gxTexFmt.h>

namespace EGG {

/// A texture whose picture is written by the program.
class CpuTexture {
public:
  CpuTexture();
  CpuTexture(u16 width, u16 height, GXTexFmt format);

  /// Allocate the memory for the picture. The current heap is used if heap is null.
  void alloc(Heap* heap);

  /// Same as alloc.
  void allocate(Heap* heap);

  /// Same as alloc.
  void allocWithHeaderDebug(Heap* heap);

  void fillNormalMapSphere();
  void fillGradient(int op, int unk, u16 start, u16 end, const GXColor& c1, const GXColor& c2,
                    bool b1, bool b2);

  void setColor(u16 x, u16 y, GXColor color);
  void flush() const;

  u16 getWidth() const { return mWidth; }
  u16 getHeight() const { return mHeight; }
  void setWrapS(u8 wrap) { mWrapS = wrap; }
  void setWrapT(u8 wrap) { mWrapT = wrap; }

  void* getBuffer() const { return mBuffer; }
  void setBuffer(void* buffer) {
    mBuffer = buffer;
    mFlags &= ~2;
  }

  u32 getBufferSize() const { return GXGetTexBufferSize(mWidth, mHeight, mFormat, false, 1); }

  u16 mWidth;        // 0x00
  u16 mHeight;       // 0x02
  u8 mFlags;         // 0x04
  u8 mFormat;        // 0x05
  u8 mWrapS;         // 0x06
  u8 mWrapT;         // 0x07
  u8 mMinFilter;     // 0x08
  u8 mMagFilter;     // 0x09
  void* mBuffer;     // 0x0c

  virtual ~CpuTexture();                   // 0x08
  virtual void configure();                // 0x0c
  virtual void getTexObj(GXTexObj* obj) const; // 0x10
};
static_assert(sizeof(CpuTexture) == 0x14);

/// Vertical filter weights for a copy from the screen.
struct CopyFilter {
  u8 mWeights[7];
};

/// A texture that gets a copy of the picture on the screen.
class CapTexture : public CpuTexture {
public:
  enum CapFlag {
    CAP_FLAG_COPY_FILTER = 0x08,
    CAP_FLAG_10 = 0x10,
  };

  CapTexture() {}
  CapTexture(u16 width, u16 height, GXTexFmt format) : CpuTexture(width, height, format) {}
  virtual ~CapTexture() {}
  virtual void configure();

  void copyFromScreen(u16 left, u16 top, bool isHalfSize, GXTexFmt format);

  void setCapFlag(u8 flag) { mCapFlags |= flag; }
  void clearCapFlag(u8 flag) { mCapFlags &= ~flag; }

  u8 mCapFlags;      // 0x14
  GXColor mClearColor; // 0x15
  u32 mClearDepth;   // 0x1c
  CopyFilter mCopyFilter; // 0x20
};
static_assert(sizeof(CapTexture) == 0x28);

} // namespace EGG
