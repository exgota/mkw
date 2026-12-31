// Source:
// https://github.com/zeldaret/ss/blob/main/include/egg/gfx/eggFogManager.h

#pragma once

#include <egg/gfx/eggFog.hpp>

namespace nw4r {
namespace g3d {
class ScnRoot {
public:
  Fog GetFog(int idx);
};
} // namespace g3d
} // namespace nw4r

namespace EGG {

class Screen {
public:
  u8 mPad[0x18];
  f32 mNearZ; // 0x18
  f32 mFarZ;  // 0x1C
};

class FogManager : public IBinary<FogManager> {
public:
  struct BinData {
    u16 mCount;                 // 0x10
    u16 mPad;                   // 0x12
    IBinary<Fog>::Bin mFog[1];  // 0x14 (size 0x30)
  };

  FogManager(u16 num);
  virtual ~FogManager() {}

  void Calc();
  void LoadScreenClip(Screen& rScreen);
  void CopyToG3D(nw4r::g3d::ScnRoot* pScnRoot) const;

  virtual void SetBinaryInner(const Bin& rBinary);
  virtual void GetBinaryInner(Bin* pBinary) const;
  virtual const char* GetBinaryType() const;
  const char* GetBinaryExtension() const;
  virtual u32 GetBinarySize() const {
    return sizeof(Bin) + (mCount2 - 1) * sizeof(Fog::Bin);
  }
  virtual u8 GetVersion() const { return 0; }
  virtual void DoubleBuffered();

private:
  u8 mFlags;    // 0x04
  u8 mPad5[3];  // 0x05..0x07
  u16 mCount;   // 0x08
  u16 mCount2;  // 0x0A
  Fog** mpFog;  // 0x0C
};

} // namespace EGG
