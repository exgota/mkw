// Source:
// https://github.com/zeldaret/ss/blob/main/src/egg/gfx/eggFog.cpp
// https://github.com/doldecomp/ogws/blob/master/src/egg/gfxe/eggFog.cpp

#pragma legacy_struct_alignment on
#include <egg/gfx/eggFog.hpp>
#include <rvl/gx/gxPixel.h>

extern "C" const GXColor lbl_80388B44;

namespace EGG {

Fog::Fog() {}

void Fog::Reset() {
  mFlags = 0;
  mColor = lbl_80388B44;
  mFarZ = 0.0f;
  mNearZ = 0.0f;
  mEndZ = 0.0f;
  mStartZ = 0.0f;
  mFogType = GX_FOG_PERSP_LIN;
}

void Fog::SetGX() const {
  if (mFlags & BOUND) {
    GXSetFog(mFogType, mStartZ, mEndZ, mNearZ, mFarZ, mColor);
  } else {
    GXSetFog(GX_FOG_NONE, 0.0f, 1.0f, 0.0f, 1.0f, lbl_80388B44);
  }
  GXSetFogRangeAdj(0, 0, NULL);
}

static inline void setFogType(nw4r::g3d::Fog& fog, GXFogType type) {
  if (fog.mFogData.IsValid()) {
    fog.mFogData.ptr()->INT_0x0 = type;
  }
}

static inline void setFogZ(nw4r::g3d::Fog& fog, f32 startZ, f32 endZ) {
  if (fog.mFogData.IsValid()) {
    fog.mFogData.ptr()->FLOATS_0x4[0] = startZ;
    fog.mFogData.ptr()->FLOATS_0x4[1] = endZ;
  }
}

static inline void setFogColor(nw4r::g3d::Fog& fog, GXColor color) {
  if (fog.mFogData.IsValid()) {
    fog.mFogData.ptr()->mColor.mChannels = color;
  }
}

void Fog::CopyToG3D(nw4r::g3d::Fog fog) const {
  setFogType(fog, (mFlags & BOUND) ? mFogType : GX_FOG_NONE);
  setFogZ(fog, mStartZ, mEndZ);
  setFogColor(fog, mColor);
}

const char* Fog::GetBinaryExtension() const {
  return "bfobj";
}

const char* Fog::GetBinaryType() const {
  return "FOGD";
}

void Fog::SetBinaryInner(const Bin& rBinary) {
  if (rBinary.mHeader.version != 0) {
    return;
  }
  f32 a = rBinary.mData.mStartZ;
  f32 b = rBinary.mData.mEndZ;
  f32 c = rBinary.mData.mNearZ;
  f32 d = rBinary.mData.mFarZ;
  mStartZ = a;
  mEndZ = b;
  mNearZ = c;
  mFarZ = d;
  mColor = rBinary.mData.mColor;
  mFogType = static_cast<GXFogType>(rBinary.mData.mFogType);
  mFlags = rBinary.mData.mFlags;
}

void Fog::GetBinaryInner(Bin* pBinary) const {
  f32 a = mStartZ;
  f32 b = mEndZ;
  f32 c = mNearZ;
  f32 d = mFarZ;
  pBinary->mData.mStartZ = a;
  pBinary->mData.mEndZ = b;
  pBinary->mData.mNearZ = c;
  pBinary->mData.mFarZ = d;
  pBinary->mData.mColor = mColor;
  pBinary->mData.mFogType = static_cast<u8>(mFogType);
  pBinary->mData.mFlags = mFlags;
}

void Fog::DoubleBuffered() {}

} // namespace EGG
