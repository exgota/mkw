// Binary data and fields of EGG::DrawPathBloom. Adapted from the CC0 ss egg/gfx/eggDrawPathBloom.h.
#pragma once

#include <egg/core/eggTextureBuffer.hpp>
#include <rvl/gx/gx.h>

namespace EGG {

class PostEffectBlur;
class PostEffectBlurGather;
class PostEffectBlurSimple;
class PostEffectMask;
class PostEffectSimple;

/// Settings of one blur, as they are in a BBLM file.
struct BlurInfo {
  f32 mStrength;  // 0x00
  f32 mIntensity; // 0x04
  u32 unk_08[6];  // 0x08
};

/// The settings that both versions of a BBLM file have.
struct BloomData {
  f32 mThreshold;          // 0x00
  GXColor mThresholdColor; // 0x04
  GXColor mTintColor;      // 0x08
  u16 mFlags;              // 0x0c
  u16 unk_0E;              // 0x0e
  BlurInfo mBlur0;         // 0x10
  BlurInfo mBlur1;         // 0x30
  BlurInfo mBlur2;         // 0x50
  u8 mOutput;              // 0x70
  u8 mNumBlur2;            // 0x71
  u8 unk_72[0x1a];         // 0x72
};

struct BinHeader {
  u8 mMagic[4];  // 0x00
  u32 mFileSize; // 0x04
  u8 mVersion;   // 0x08
  u8 unk_09[7];  // 0x09
};

struct BloomBin {
  BinHeader mHeader; // 0x00
  BloomData mData;   // 0x10
  f32 mGather[2];    // 0x9c
};

/// Fields of EGG::DrawPathBloom. Its functions keep their C names for now.
struct DrawPathBloom {
  u32 mEffectFlags;              // 0x00
  void* mVtable;                 // 0x04
  void* mpDataSet;               // 0x08
  u16 mNumScnProc;               // 0x0c
  void* mScnProcVtable;          // 0x10
  void* mBinaryVtable;           // 0x14
  u16 mFlags;                    // 0x18
  u8 mNumSample;                 // 0x1a
  PostEffectMask* mpMask;        // 0x1c
  PostEffectBlur* mpBlur1;       // 0x20
  PostEffectBlur* mpBlur2;       // 0x24
  PostEffectBlurSimple* mpBlurSimple; // 0x28
  PostEffectBlurGather* mpGather; // 0x2c
  PostEffectSimple* mpSimple;    // 0x30
  TextureBuffer* mpBuffer;       // 0x34
  BloomData mData;               // 0x38
  f32 mGather[2];                // 0xc4
};

} // namespace EGG
