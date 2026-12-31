#pragma once

#include <egg/gfx/eggPostEffectBlur.hpp>
#include <egg/gfx/eggScnMdlEx.hpp>
#include <egg/gfx/eggTexture.hpp>
#include <egg/math/eggVector.hpp>

namespace EGG {

class PostEffectBlurSimple;
class Screen;

/// A texture that holds the shadow or the light of a few models, seen from the light.
class ShadowTexture : public CapTexture {
public:
  enum Flag {
    FLAG_2 = 0x2,
    FLAG_HALF_SIZE = 0x4, // Drawn at twice the size, then halved when it is copied.
    FLAG_CAPTURED = 0x8,
    FLAG_ENABLED = 0x10,
    FLAG_SIMPLE_BLUR = 0x20,
  };

  struct Model {
    ScnMdlEx* mModel; // 0x00
    u8 _04[0x08 - 0x04];
    u8 unk_08; // 0x08
    u8 mAlpha; // 0x09
    u8 _0A[0x0c - 0x0a];
  };
  static_assert(sizeof(Model) == 0xc);

  /// A texture matrix of a material that receives this texture.
  struct Receiver {
    void* mTexSrt; // 0x00
    u8 mId;        // 0x04
  };
  static_assert(sizeof(Receiver) == 0x8);

  void init();
  void calc();
  void calcViewMtx();
  void calcTexMtx();
  void drawModels();
  void draw(const Screen& screen, u16 drawFlag, BOOL clear, BOOL setClearColor);

  const ShadowTexture* getParent() const { return mParent; }
  bool isEnabled() const { return (mShadowFlags & FLAG_ENABLED) && !(mShadowFlags & FLAG_CAPTURED); }

  u8 _28[0x2e - 0x28];
  u16 mModelCount; // 0x2e
  u8 unk_30;       // 0x30
  u8 _31[0x44 - 0x31];
  Vector3f unk_44;                    // 0x44
  f32 unk_50;                         // 0x50
  Model* mModels;                     // 0x54
  Vector3f mCenter;                   // 0x58
  f32 mRadius;                        // 0x64
  u16 mShadowFlags;                   // 0x68
  u8 mAlpha;                          // 0x6a
  f32 mRadiusScale;                   // 0x6c
  Vector3f mDirection;                // 0x70
  nw4r::math::MTX34 mViewMtx;         // 0x7c
  nw4r::math::MTX34 mTexMtx;          // 0xac
  nw4r::math::MTX34 unk_DC;           // 0xdc
  PostEffectBlur* mBlur;              // 0x10c
  PostEffectBlurSimple* mBlurSimple;  // 0x110
  ShadowTexture* mParent;             // 0x114
  f32 unk_118;                        // 0x118
  u8 unk_11C;                         // 0x11c
  f32 unk_120;                        // 0x120
  u8 unk_124;                         // 0x124
  u8 _125[0x128 - 0x125];
  u8 mReceiverCount;                  // 0x128
  Receiver mReceivers[1];             // 0x12c
};

} // namespace EGG
