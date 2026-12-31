// Source:
// https://github.com/zeldaret/ss/blob/main/include/egg/gfx/eggLightObject.h
// https://github.com/doldecomp/ogws/blob/master/include/egg/gfxe/eggLightObject.h

#pragma once

#include <rk_types.h>

#include <egg/prim/eggBinary.hpp>
#include <nw4r/g3d/g3d_light.hpp>
#include <nw4r/math/mathTypes.hpp>
#include <rvl/gx/gxLight.h>

namespace EGG {

class LightTexture;

class LightObject : public IBinary<LightObject> {
public:
  struct BinData {
    u8 mSpotFn;             // 0x10
    u8 mDistAttnFn;         // 0x11
    u8 mCoordinateType;     // 0x12
    u8 mLightType;          // 0x13
    u16 mIndex;             // 0x14
    u16 mFlags;             // 0x16
    nw4r::math::_VEC3 mPos; // 0x18
    nw4r::math::_VEC3 mAt;  // 0x24
    f32 mIntensity;         // 0x30
    GXColor mColor;         // 0x34
    GXColor mBlack;         // 0x38
    f32 mCutoff;            // 0x3C
    f32 mRefDistance;       // 0x40
    f32 mRefBrightness;     // 0x44
    f32 unk_48;
    u16 mSourceIndex; // 0x4C
    u8 unk_4E[2];
  };

  LightObject();

  virtual void SetBinaryInner(const Bin& rBinary);
  virtual void GetBinaryInner(Bin* pBinary) const;
  virtual const char* GetBinaryType() const;
  virtual u8 GetVersion() const { return 2; }
  virtual void SetBinaryInner(const Bin& rBinary1, const Bin& rBinary2,
                              f32 blend);
  const char* GetBinaryExtension() const;

  void Reset();
  void Calc();
  void CalcView(const nw4r::math::MTX34& rViewMtx);
  void CalcFinalDirColor(const LightTexture& rTexture, nw4r::math::VEC3* pDir,
                         GXColor* pColor) const;
  void InitGX(GXLightObj* pObj) const;
  void CopyToG3D_World(nw4r::g3d::LightObj& rObj) const;
  void CopyToG3D_View(nw4r::g3d::LightObj& rObj,
                      const nw4r::math::MTX34& rViewMtx) const;
  void CalcDirDist();
  void CalcAt();

  void SetPos(const nw4r::math::VEC3& rPos) {
    mPos = rPos;
    CalcDirDist();
  }
  void SetAt(const nw4r::math::VEC3& rAt) {
    mAt = rAt;
    CalcDirDist();
  }
  void SetPosAt(const nw4r::math::VEC3& rPos, const nw4r::math::VEC3& rAt) {
    mPos = rPos;
    mAt = rAt;
    CalcDirDist();
  }

  void SetIndex(u16 index) { mIndex = index; }
  void Disable() { mFlags &= ~FLAG_ENABLE; }
  bool IsCopySource() const { return (mFlags & FLAG_COPY_SOURCE) != 0; }
  u16 GetSourceIndex() const { return mSourceIndex; }
  void CopyPosAt(const LightObject& rOther) {
    SetPosAt(rOther.mPos, rOther.mAt);
  }
  f32 GetDistance() const { return mDistance; }
  bool IsEnabled() const { return (mFlags & FLAG_ENABLE) != 0; }
  bool IsFlag20() const { return (mFlags & FLAG_20) != 0; }
  u16 GetIndex() const { return mIndex; }
  f32 GetIntensity() const { return mIntensity; }
  const GXColor& GetBlack() const { return mBlack; }

private:
  enum LightType {
    LIGHT_TYPE_POINT,
    LIGHT_TYPE_DIRECTIONAL,
    LIGHT_TYPE_SPOT,
  };

  enum Flag {
    FLAG_ENABLE = 0x1,
    FLAG_COPY_SOURCE = 0x2,
    FLAG_20 = 0x20,
    FLAG_40 = 0x40,
    FLAG_ATTN_A = 0x80,
    FLAG_ATTN_K = 0x100,
    FLAG_COLOR = 0x200,
    FLAG_ALPHA = 0x400,
    FLAG_SPECULAR = 0x800,
  };

  u16 mIndex;               // 0x04
  u16 mSourceIndex;         // 0x06
  nw4r::math::VEC3 mAt;     // 0x08
  nw4r::math::VEC3 mPos;    // 0x14
  nw4r::math::VEC3 mDir;    // 0x20
  GXColor mColor;           // 0x2C
  f32 mIntensity;           // 0x30
  s32 mCoordinateType;      // 0x34
  f32 mDistance;            // 0x38
  GXColor mBlack;           // 0x3C
  LightType mLightType;     // 0x40
  f32 mCutoff;              // 0x44
  f32 mRefDistance;         // 0x48
  f32 mRefBrightness;       // 0x4C
  nw4r::math::VEC3 mAttnA;  // 0x50
  nw4r::math::VEC3 mAttnK;  // 0x5C
  GXSpotFn mSpotFn;         // 0x68
  GXDistAttnFn mDistAttnFn; // 0x6C
  f32 mShininess;           // 0x70
  u16 unk_74;
  u16 mFlags; // 0x76
  u32 unk_78;
  nw4r::math::VEC3 mLightDir; // 0x7C
  GXColor mLightColor;        // 0x88
  nw4r::math::VEC3 mViewPos;  // 0x8C
  nw4r::math::VEC3 mViewAt;   // 0x98
  nw4r::math::VEC3 mViewDir;  // 0xA4
};

} // namespace EGG
