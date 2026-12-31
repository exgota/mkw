// Source:
// https://github.com/zeldaret/ss/blob/main/include/egg/gfx/eggFog.h
// https://github.com/doldecomp/ogws/blob/master/include/egg/core/eggIBinary.h

#pragma once

#include <rk_types.h>
#include <rvl/gx.h>
#include <rvl/gx/gx.h>
#include <nw4r/g3d/g3d_fog.hpp>

namespace EGG {

template <typename T>
class IBinary {
public:
  struct BinHeader {
    char magic[4]; // 0x00
    u32 size;      // 0x04
    u8 version;    // 0x08
    u8 pad[7];     // 0x09..0x0F
  };

  struct Bin {
    BinHeader mHeader;
    typename T::BinData mData;
  };

  virtual void SetBinaryInner(const Bin& rBinary) = 0;      // vt+0x08
  virtual void GetBinaryInner(Bin* pBinary) const = 0;      // vt+0x0C
  virtual const char* GetBinaryType() const = 0;            // vt+0x10
  virtual u32 GetBinarySize() const { return sizeof(Bin); } // vt+0x14
  virtual u8 GetVersion() const = 0;                        // vt+0x18
  virtual void DoubleBuffered() {}                          // vt+0x1C
  virtual ~IBinary() {}                                     // vt+0x20

  void SetBinary(const void* bin);
  void GetBinary(void* bin) const;
};

template <typename T>
void IBinary<T>::SetBinary(const void* bin) {
  SetBinaryInner(*static_cast<const Bin*>(bin));
}

template <typename T>
void IBinary<T>::GetBinary(void* bin) const {
  Bin* pBinary = static_cast<Bin*>(bin);
  pBinary->mHeader = BinHeader();
  pBinary->mHeader.version = GetVersion();
  pBinary->mHeader.size = GetBinarySize();
  for (int i = 0; i < 4; i++) {
    pBinary->mHeader.magic[i] = GetBinaryType()[i];
  }
  pBinary->mData = typename T::BinData();
  GetBinaryInner(pBinary);
}

class Fog : public IBinary<Fog> {
public:
  struct BinData {
    f32 mStartZ;    // 0x10
    f32 mEndZ;      // 0x14
    f32 mNearZ;     // 0x18
    f32 mFarZ;      // 0x1C
    GXColor mColor; // 0x20
    u8 mFogType;    // 0x24
    u8 mFlags;      // 0x25
    u8 mPad[10];    // 0x26..0x2F
  };

  enum FogFlag {
    BOUND = 0x1,
  };

  Fog();
  virtual ~Fog() {}

  virtual void Reset();
  virtual void SetGX() const;
  virtual void SetBinaryInner(const Bin& rBinary);
  virtual void GetBinaryInner(Bin* pBinary) const;
  virtual const char* GetBinaryType() const;
  const char* GetBinaryExtension() const;
  virtual u8 GetVersion() const { return 0; }
  virtual void DoubleBuffered();

  void CopyToG3D(nw4r::g3d::Fog fog) const;

public:
  GXColor mColor;     // 0x04
  f32 mStartZ;        // 0x08
  f32 mEndZ;          // 0x0C
  f32 mNearZ;         // 0x10
  f32 mFarZ;          // 0x14
  GXFogType mFogType; // 0x18
  u8 mFlags;          // 0x1C
};

} // namespace EGG
