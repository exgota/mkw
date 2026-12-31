// Source:
// https://github.com/zeldaret/ss/blob/main/include/egg/prim/eggBinary.h
// https://github.com/doldecomp/ogws/blob/master/include/egg/core/eggIBinary.h

#pragma once

#include <rk_types.h>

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
  virtual u8 GetVersion() const { return 0; }               // vt+0x18
  // Loads the object by blending two binaries
  virtual void SetBinaryInner(const Bin& rBinary1, const Bin& rBinary2,
                              f32 blend) {} // vt+0x1C

  void SetBinary(const void* bin);
  void GetBinary(void* bin) const;
  void SetBinaryBlend(const void* bin1, const void* bin2, f32 blend);
};

template <typename T>
void IBinary<T>::SetBinary(const void* bin) {
  SetBinaryInner(*static_cast<const Bin*>(bin));
}

template <typename T>
void IBinary<T>::SetBinaryBlend(const void* bin1, const void* bin2, f32 blend) {
  SetBinaryInner(*static_cast<const Bin*>(bin1), *static_cast<const Bin*>(bin2),
                 blend);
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

} // namespace EGG
