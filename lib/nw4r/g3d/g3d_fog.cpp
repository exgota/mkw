// Source:
// https://github.com/doldecomp/ogws/blob/82dbeac2267170fc5cef7e67a6d8c31c5ff45d69/src/nw4r/g3d/g3d_fog.cpp
// Decompiled by kiwi515.

#include "g3d_fog.hpp"

#include <rvl/gx/gx.h>
#include <rvl/gx/gxPixel.h>

namespace nw4r {
namespace g3d {

Fog::Fog(FogData* pFogData) : mFogData(pFogData) {}

void Fog::Init() {
  if (mFogData.IsValid()) {
    FogData& rFogData = mFogData.ref();

    rFogData.INT_0x0 = 0;

    for (int i = 0; i < 4; i++) {
      rFogData.FLOATS_0x4[i] = 0.0f;
    }

    rFogData.mColor.mChannels.a = 0;
    rFogData.mColor.mChannels.b = 0;
    rFogData.mColor.mChannels.g = 0;
    rFogData.mColor.mChannels.r = 0;

    rFogData.BYTE_0x18 = 0;
    rFogData.BYTE_0x19 = 0;

    for (int i = 0; i < 11; i++) {
      rFogData.mAdjTable[i] = 0;
    }
  }
}

void* Fog::CopyTo(void* pFog) const {
  if (pFog) {
    FogData* pSrc = mFogData.ptr();

    if (pSrc) {
      f64* pDst64 = static_cast<f64*>(pFog);
      const f64* pSrc64 = reinterpret_cast<const f64*>(pSrc);
      for (int i = 0; i < static_cast<int>(sizeof(FogData) / sizeof(f64)); i++) {
        pDst64[i] = pSrc64[i];
      }
      return pFog;
    }
  }

  return NULL;
}

void Fog::SetFogRangeAdjParam(u16 param1, u16 param2, const math::MTX44& rMtx) {
  FogData& rFogData = mFogData.ref();

  if (mFogData.IsValid()) {
    rFogData.mAdjTable[0] = param2;
    GXInitFogAdjTable(&rFogData.mAdjTable[1], param1, rMtx);
  }
}

void Fog::SetGP() const {
  if (!mFogData.IsValid()) {
    return;
  }

  const FogData& r = mFogData.ref();

  if (r.INT_0x0 != 0) {
    GXSetFogRangeAdj(r.BYTE_0x18, r.mAdjTable[0], const_cast<u16*>(&r.mAdjTable[1]));
  }

  GXSetFog(r.INT_0x0, r.FLOATS_0x4[0], r.FLOATS_0x4[1], r.FLOATS_0x4[2], r.FLOATS_0x4[3], r.mColor);
}

} // namespace g3d
} // namespace nw4r
