// Source:
// https://github.com/zeldaret/ss/blob/main/include/egg/gfx/eggLightTexture.h

#pragma once

#include <egg/gfx/eggLightManager.hpp>
#include <egg/gfx/eggTexture.hpp>
#include <egg/prim/eggBinary.hpp>
#include <nw4r/math/mathTypes.hpp>

namespace EGG {

/// A texture that holds the shading of a sphere under some of the lights.
class LightTexture : public CapTexture, public IBinary<LightTexture> {
public:
  struct SubData {
    f32 mIntensity;   // 0x00
    u8 mGradientUsed; // 0x04
    u8 unk_05[3];
  };

  struct BinData {
    u16 mNumData; // 0x10
    u8 unk_12[2];
    char mName[0x20]; // 0x14
    u8 mType;         // 0x34
    u8 unk_35[3];
    u32 mLightFlags;     // 0x38
    SubData mSubData[1]; // 0x3C
  };

  LightTexture(u16 index, const char* pName, const LightTextureManager* pManager);
  virtual ~LightTexture();

  virtual void configure();

  virtual void SetBinaryInner(const Bin& rBinary);
  virtual void GetBinaryInner(Bin* pBinary) const;
  virtual u32 GetBinarySize() const {
    return sizeof(Bin) + (mNumData - 1) * sizeof(SubData);
  }
  virtual const char* GetBinaryType() const;
  const char* GetBinaryExtension() const;

  /// Make the textures that all light textures use.
  static void initialize(u16 textureSize, Heap* pHeap);
  static void initDrawSetting(u16 x, u16 y, u16 width, u16 height);
  static void getRequiredPosAndSize(u16* pX, u16* pY, u16* pWidth, u16* pHeight,
                                    u16 count);

  void draw();
  void copyFromEFB(bool isClear);

private:
  enum { NUM_GRADIENT = 10 };

  enum LightType {
    LIGHT_TYPE_0,
    LIGHT_TYPE_1,
    LIGHT_TYPE_2,
  };

  void setupTevInfo(const GXColor& rAmbient);
  void setupNextTevStage(const LightObject& rLight);
  void setupTevFinish();

  u32 getLightFlags() const { return mLightFlagsLow | (mLightFlagsHigh << 16); }
  bool isLightUsed(u16 index) const { return ((1 << index) & getLightFlags()) != 0; }
  f32 getOrigin() const { return mType == LIGHT_TYPE_2 ? 0.5f : 0.0f; }

  s8 mScaleExp;           // 0x2C
  u16 mNumData;           // 0x2E
  nw4r::math::VEC3 unk_30;
  u16 mLightFlagsLow;     // 0x3C
  u16 mLightFlagsHigh;    // 0x3E
  u16 mIndex;             // 0x40
  int mType;              // 0x44
  f32* mpIntensity;       // 0x48
  int* mpGradient;        // 0x4C
  char mName[0x20];       // 0x50
  const LightTextureManager* mpManager; // 0x70
  u8 mDrawState;          // 0x74
  u8 mNumStage;           // 0x75
  u8 mFirstTexMap;        // 0x76
  u16 mNumDrawn;          // 0x78
  u16 mDrawX;             // 0x7A
  u16 mDrawY;             // 0x7C

  static CpuTexture* sGradients[NUM_GRADIENT];
  static u16 sTextureSize;
  static u16 sDrawWidth;
  static u16 sDrawHeight;
  static u16 sDrawPosX;
  static u16 sDrawPosY;
  static u16 sTexWidth;
  static u16 sTexHeight;
  static u16 sDrawNumX;
  static u16 sDrawNumY;
  static CpuTexture* spNormalEnvironment;
};

} // namespace EGG
