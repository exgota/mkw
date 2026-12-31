// Source:
// https://github.com/zeldaret/ss/blob/main/include/egg/gfx/eggLightManager.h
// https://github.com/doldecomp/ogws/blob/master/include/egg/gfxe/eggLightManager.h

#pragma once

#include <rk_types.h>

#include <egg/gfx/eggLightObject.hpp>
#include <egg/prim/eggBinary.hpp>
#include <nw4r/g3d/g3d_light.hpp>
#include <nw4r/math/mathTypes.hpp>

namespace nw4r {
namespace g3d {

class ScnRoot;

struct ResAnmScnData;

class ResAnmScn {
public:
  ResAnmScn(void* pData) : mpData(static_cast<ResAnmScnData*>(pData)) {}

private:
  ResAnmScnData* mpData;
};

} // namespace g3d
} // namespace nw4r

namespace EGG {

class LightTextureManager;

class LightManager : public IBinary<LightManager> {
public:
  struct AmbientObject {
    GXColor mColor;    // 0x00
    const char* mName; // 0x04
  };

  struct BinAmbient {
    GXColor mColor; // 0x00
    u8 unk_04[4];
  };

  struct BinData {
    u16 mNumLight;   // 0x10
    u16 mNumAmbient; // 0x12
    GXColor mColor;  // 0x14
    u8 unk_18[0x10];
    LightObject::Bin mLights[1]; // 0x28, followed by the BinAmbient entries
  };

  // Layouts of binary versions 0 and 1
  struct BinData0 {
    u16 mNumLight;       // 0x10
    u8 unk_12[2];
    GXColor mAmbient[2]; // 0x14
    u8 unk_1C[0x14];
    LightObject::Bin mLights[1]; // 0x30
  };
  struct BinData1 {
    u16 mNumLight;       // 0x10
    u8 unk_12[2];
    GXColor mAmbient[8]; // 0x14
    GXColor mColor;      // 0x34
    u8 unk_38[0x10];
    LightObject::Bin mLights[1]; // 0x48
  };

  LightManager(u32 numLight, u32 numAmbient, u8 numView);
  virtual ~LightManager() {}

  virtual void SetBinaryInner(const Bin& rBinary);
  virtual void GetBinaryInner(Bin* pBinary) const;
  virtual const char* GetBinaryType() const;
  virtual u32 GetBinarySize() const {
    return sizeof(Bin) + sizeof(LightObject::Bin) * (mSavedNumLight - 1) +
           sizeof(BinAmbient) * mSavedNumAmbient;
  }
  virtual u8 GetVersion() const { return 2; }
  virtual void SetBinaryInner(const Bin& rBinary1, const Bin& rBinary2,
                              f32 blend);
  const char* GetBinaryExtension() const;

  void setMaxCounts(u16 numLight, u16 numAmbient);
  void Reset();
  void Calc(nw4r::g3d::ScnRoot* pScnRoot);
  void CalcView(const nw4r::math::MTX34& rViewMtx, u8 view,
                nw4r::g3d::ScnRoot* pScnRoot);
  void DoneDraw();
  void CopyToG3D_World(nw4r::g3d::ScnRoot* pScnRoot) const;
  void CopyToG3D_View(nw4r::g3d::ScnRoot* pScnRoot,
                      const nw4r::math::MTX34& rViewMtx) const;

  GXLightObj* GetGXLightObj(u8 view) const {
    return &mpGXLights[view * NUM_GX_LIGHT];
  }
  LightObject* GetLightObject(u16 index) const { return mpLights[index]; }
  const GXColor& GetColor() const { return mColor; }

private:
  enum { NUM_GX_LIGHT = 8 };

  enum Flag {
    FLAG_CALC = 0x4,
    FLAG_CALC_VIEW = 0x8,
    FLAG_ANM_SCN = 0x10,
  };

  u16 mNumLight;               // 0x04
  u16 mNumAmbient;             // 0x06
  u16 mSavedNumLight;          // 0x08
  u16 mSavedNumAmbient;        // 0x0A
  LightObject** mpLights;      // 0x0C
  AmbientObject* mpAmbients;   // 0x10
  GXColor mColor;              // 0x14
  u8 mNumView;                 // 0x18
  u8 mCurrentView;             // 0x19
  u16 mFlags;                  // 0x1A
  GXLightObj* mpGXLights;      // 0x1C
  LightTextureManager* mpTextureManager; // 0x20
  nw4r::g3d::ResAnmScn mResAnmScn; // 0x24
  s16 mLightSetRef;                // 0x28
};

} // namespace EGG
