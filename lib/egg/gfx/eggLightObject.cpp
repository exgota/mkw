// Source:
// https://github.com/zeldaret/ss/blob/main/src/egg/gfx/eggLightObject.cpp
// https://github.com/doldecomp/ogws/blob/master/src/egg/gfxe/eggLightObject.cpp

#pragma legacy_struct_alignment on
#define NW4R_MATH_BROADWAY
#include <egg/gfx/eggLightObject.hpp>
#define NW4R_UT_COLOR_NO_DESTRUCTOR
#include <nw4r/ut/utColor.hpp>

extern "C" {
extern const GXColor lbl_80388B44; // white
extern const GXColor lbl_80388B40; // black
}

namespace EGG {

class LightTexture {
public:
  f32 GetIntensity(u16 index) const { return mpIntensity[index]; }

  u8 unk_00[0x48];
  const f32* mpIntensity; // 0x48
};

static const f32 ZERO_VEC[3] = {0.0f, 0.0f, 0.0f};

static inline f32 blendValue(f32 a, f32 b, f32 t) {
  if (t < 0.0f) {
    return a;
  }
  if (t > 1.0f) {
    return b;
  }
  return a * (1.0f - t) + b * t;
}

static inline nw4r::ut::Color blendColor(const GXColor& a, const GXColor& b,
                                         f32 t) {
  GXColor mix;
  GXColor result;
  if (t < 0.0f) {
    result = a;
  } else if (t > 1.0f) {
    result = b;
  } else {
    f32 s = 1.0f - t;
    mix.r = a.r * s + b.r * t;
    mix.g = a.g * s + b.g * t;
    mix.b = a.b * s + b.b * t;
    mix.a = a.a * s + b.a * t;
    reinterpret_cast<nw4r::ut::Color&>(result) = nw4r::ut::Color(mix).ToU32ref();
  }
  return result;
}

LightObject::LightObject()
    : mIndex(0), mSourceIndex(0), mAt(0.0f, 0.0f, 0.0f),
      mPos(-10000.0f, 10000.0f, 10000.0f), mDir(0.0f, -1.0f, 0.0f),
      mColor(lbl_80388B44), mIntensity(1.0f), mCoordinateType(0),
      mDistance(1.0f), mBlack(lbl_80388B40),
      mLightType(LIGHT_TYPE_DIRECTIONAL), mCutoff(90.0f), mRefDistance(0.5f),
      mRefBrightness(0.5f), mSpotFn((GXSpotFn)0), mDistAttnFn((GXDistAttnFn)0),
      mShininess(16.0f), mFlags(0x661) {}

void LightObject::Reset() {
  SetPosAt(nw4r::math::VEC3(-10000.0f, 10000.0f, 10000.0f),
           nw4r::math::VEC3(0.0f, 0.0f, 0.0f));
  mFlags = 0x661;
  mColor = lbl_80388B44;
  mBlack = lbl_80388B40;
  mIntensity = 1.0f;
  mCoordinateType = 0;
  mLightType = LIGHT_TYPE_DIRECTIONAL;
  mCutoff = 90.0f;
  mRefDistance = 0.5f;
  mRefBrightness = 0.5f;
  mSpotFn = (GXSpotFn)0;
  mDistAttnFn = (GXDistAttnFn)0;
  mShininess = 16.0f;
  mAttnA.x = mAttnK.x = 0.0f;
  mAttnA.y = mAttnK.y = 0.0f;
  mAttnA.z = mAttnK.z = 0.0f;
}

void LightObject::Calc() {
  mLightDir = mDir;
  nw4r::math::VEC3 color;
  color.x = mColor.r * mIntensity;
  color.y = mColor.g * mIntensity;
  color.z = mColor.b * mIntensity;
  mLightColor.r = color.x <= 255.0f ? color.x : 255.0f;
  mLightColor.g = color.y <= 255.0f ? color.y : 255.0f;
  mLightColor.b = color.z <= 255.0f ? color.z : 255.0f;
  mLightColor.a = mColor.a;
}

void LightObject::CalcView(const nw4r::math::MTX34& rViewMtx) {
  if ((mFlags & FLAG_ENABLE) == 0) {
    return;
  }

  if (mCoordinateType == 1) {
    nw4r::math::VEC3 view(-rViewMtx.e._20, -rViewMtx.e._21, -rViewMtx.e._22);
    if (VEC3Len(&view) > 0.0f) {
      nw4r::math::VEC3 half;
      C_VECHalfAngle(mDir, view, half);
      PSVECScale(half, mLightDir, -1.0f);
    } else {
      mLightDir.x = mLightDir.y = 0.0f;
      mLightDir.z = 1.0f;
    }
  }

  if (!(0 <= mCoordinateType && mCoordinateType <= 1)) {
    switch (mCoordinateType) {
    case 3:
      mViewDir.x = mViewAt.x = 0.0f;
      mViewDir.y = mViewAt.y = 0.0f;
      mViewDir.z = mViewAt.z = -1.0f;
      mViewAt.z *= mDistance;
      mViewPos.x = mViewPos.y = mViewPos.z = 0.0f;
      break;
    case 4:
      mViewDir.x = mViewPos.x = 0.0f;
      mViewDir.y = mViewPos.y = 0.0f;
      mViewDir.z = mViewPos.z = 1.0f;
      mViewPos.z *= mDistance;
      mViewAt.x = mViewAt.y = mViewAt.z = 0.0f;
      break;
    case 2:
      mViewDir = mDir;
      mViewAt = mAt;
      mViewPos = mPos;
      break;
    }
  } else {
    VEC3Transform(&mViewPos, &rViewMtx, &mPos);
    VEC3Transform(&mViewAt, &rViewMtx, &mAt);
    VEC3TransformNormal(&mViewDir, &rViewMtx, &mLightDir);
    f32 length = VEC3Len(&mViewDir);
    if (length > 0.0f) {
      f32 scale = 1.0f / length;
      mViewDir.x *= scale;
      mViewDir.y *= scale;
      mViewDir.z *= scale;
    } else {
      mViewDir.x = mViewDir.y = mViewDir.z = 0.0f;
    }
  }
}

void LightObject::CalcFinalDirColor(const LightTexture& rTexture,
                                    nw4r::math::VEC3* pDir,
                                    GXColor* pColor) const {
  *pDir = mViewDir;
  *pColor = mLightColor;
  f32 intensity = rTexture.GetIntensity(mIndex);
  if (intensity < 1.0f) {
    pColor->r = pColor->r * intensity;
    pColor->g = pColor->g * intensity;
    pColor->b = pColor->b * intensity;
    pColor->a = pColor->a * intensity;
  } else {
    *pColor = *pColor;
  }
}

void LightObject::InitGX(GXLightObj* pObj) const {
  if ((mFlags & FLAG_ENABLE) != 0 && (mFlags & FLAG_40) != 0) {
    GXColor color = mLightColor;
    GXInitLightColor(pObj, &color);
    switch (mLightType) {
    case LIGHT_TYPE_DIRECTIONAL: {
      nw4r::math::VEC3 pos;
      VEC3Scale(&pos, &mViewDir, -1e10f);
      GXInitLightPos(pObj, pos.x, pos.y, pos.z);
      GXInitLightDir(pObj, ZERO_VEC[0], ZERO_VEC[1], ZERO_VEC[2]);
      break;
    }
    case LIGHT_TYPE_POINT:
      GXInitLightPos(pObj, mViewPos.x, mViewPos.y, mViewPos.z);
      GXInitLightDir(pObj, ZERO_VEC[0], ZERO_VEC[1], ZERO_VEC[2]);
      break;
    case LIGHT_TYPE_SPOT:
      GXInitLightPos(pObj, mViewPos.x, mViewPos.y, mViewPos.z);
      GXInitLightDir(pObj, mViewDir.x, mViewDir.y, mViewDir.z);
      break;
    }

    if ((mFlags & FLAG_ATTN_A) != 0) {
      GXInitLightAttnA(pObj, mAttnA.x, mAttnA.y, mAttnA.z);
    } else {
      GXInitLightSpot(pObj, mCutoff > 0.0f ? mCutoff : 0.0001f, mSpotFn);
    }

    if ((mFlags & FLAG_ATTN_K) != 0) {
      GXInitLightAttnK(pObj, mAttnK.x, mAttnK.y, mAttnK.z);
    } else {
      GXInitLightDistAttn(pObj, mRefDistance * GetDistance(), mRefBrightness,
                          mDistAttnFn);
    }

    if ((mFlags & FLAG_SPECULAR) != 0) {
      f32 k = mShininess / 2.0f;
      GXInitLightAttn(pObj, 0.0f, 0.0f, 1.0f, k, 0.0f, 1.0f - k);
    }
  } else {
    GXColor color = lbl_80388B40;
    GXInitLightColor(pObj, &color);
  }
}

void LightObject::CopyToG3D_World(nw4r::g3d::LightObj& rObj) const {
  if ((mFlags & FLAG_ENABLE) != 0 && (mFlags & FLAG_40) != 0) {
    rObj.Clear();
    if ((mFlags & FLAG_COLOR) == 0) {
      rObj.DisableColor();
    }
    if ((mFlags & FLAG_ALPHA) == 0) {
      rObj.DisableAlpha();
    }

    rObj.Enable();
    rObj.InitLightColor(mLightColor);

    if ((mFlags & FLAG_ATTN_A) != 0) {
      rObj.InitLightAttnA(mAttnA.x, mAttnA.y, mAttnA.z);
    } else {
      rObj.InitLightSpot(mCutoff > 0.0f ? mCutoff : 0.0001f, mSpotFn);
    }

    if ((mFlags & FLAG_ATTN_K) != 0) {
      rObj.InitLightAttnK(mAttnK.x, mAttnK.y, mAttnK.z);
    } else {
      rObj.InitLightDistAttn(mRefDistance * GetDistance(), mRefBrightness,
                             mDistAttnFn);
    }

    if ((mFlags & FLAG_SPECULAR) != 0) {
      rObj.InitLightShininess(mShininess);
    }
  } else {
    rObj.Disable();
  }
}

void LightObject::CopyToG3D_View(nw4r::g3d::LightObj& rObj,
                                 const nw4r::math::MTX34& rViewMtx) const {
  if (!rObj.IsEnable()) {
    return;
  }

  nw4r::math::VEC3 dir;
  nw4r::math::VEC3 pos;
  switch (mLightType) {
  case LIGHT_TYPE_DIRECTIONAL:
    VEC3TransformNormal(&dir, &rViewMtx, &mViewDir);
    VEC3Scale(&pos, &dir, -1e10f);
    dir.x = dir.y = dir.z = 0.0f;
    break;
  case LIGHT_TYPE_POINT:
    VEC3Transform(&pos, &rViewMtx, &mViewPos);
    dir.x = dir.y = dir.z = 0.0f;
    break;
  case LIGHT_TYPE_SPOT:
    VEC3Transform(&pos, &rViewMtx, &mViewPos);
    VEC3TransformNormal(&dir, &rViewMtx, &mViewDir);
    break;
  }
  rObj.InitLightPos(pos.x, pos.y, pos.z);
  rObj.InitLightDir(dir.x, dir.y, dir.z);
}

void LightObject::CalcDirDist() {
  mDir.x = mAt.x - mPos.x;
  mDir.y = mAt.y - mPos.y;
  mDir.z = mAt.z - mPos.z;
  mDistance = VEC3Len(&mDir);
  if (mDistance > 0.0f) {
    VEC3Scale(&mDir, &mDir, 1.0f / mDistance);
  } else {
    mDir.x = mDir.y = mDir.z = 0.0f;
  }
}

void LightObject::CalcAt() {
  mAt.x = mPos.x + mDir.x * mDistance;
  mAt.y = mPos.y + mDir.y * mDistance;
  mAt.z = mPos.z + mDir.z * mDistance;
}

const char* LightObject::GetBinaryExtension() const { return "blobj"; }

const char* LightObject::GetBinaryType() const { return "LOBJ"; }

void LightObject::SetBinaryInner(const Bin& rBinary) {
  switch (rBinary.mHeader.version) {
  case 0: {
    mLightType = LIGHT_TYPE_DIRECTIONAL;
    mSpotFn = (GXSpotFn)rBinary.mData.mSpotFn;
    mDistAttnFn = (GXDistAttnFn)rBinary.mData.mDistAttnFn;
    mIndex = rBinary.mData.mIndex;
    mFlags = rBinary.mData.mFlags | 0x660;
    mCoordinateType = rBinary.mData.mCoordinateType;
    mIntensity = rBinary.mData.mIntensity;
    SetPos(nw4r::math::VEC3(rBinary.mData.mPos));
    SetAt(nw4r::math::VEC3(rBinary.mData.mAt));
    mColor = rBinary.mData.mColor;
    mBlack = rBinary.mData.mBlack;
    f32 cutoff = rBinary.mData.mCutoff;
    f32 refDistance = rBinary.mData.mRefDistance;
    f32 refBrightness = rBinary.mData.mRefBrightness;
    mCutoff = cutoff;
    mRefDistance = refDistance;
    mRefBrightness = refBrightness;
    mSourceIndex = 0;
    break;
  }
  case 1: {
    mLightType = (LightType)rBinary.mData.mLightType;
    mSpotFn = (GXSpotFn)rBinary.mData.mSpotFn;
    mDistAttnFn = (GXDistAttnFn)rBinary.mData.mDistAttnFn;
    mIndex = rBinary.mData.mIndex;
    mFlags = rBinary.mData.mFlags & ~FLAG_COPY_SOURCE;
    mCoordinateType = rBinary.mData.mCoordinateType;
    mIntensity = rBinary.mData.mIntensity;
    SetPos(nw4r::math::VEC3(rBinary.mData.mPos));
    SetAt(nw4r::math::VEC3(rBinary.mData.mAt));
    mColor = rBinary.mData.mColor;
    mBlack = rBinary.mData.mBlack;
    f32 cutoff = rBinary.mData.mCutoff;
    f32 refDistance = rBinary.mData.mRefDistance;
    f32 refBrightness = rBinary.mData.mRefBrightness;
    mCutoff = cutoff;
    mRefDistance = refDistance;
    mRefBrightness = refBrightness;
    mSourceIndex = 0;
    break;
  }
  case 2: {
    mLightType = (LightType)rBinary.mData.mLightType;
    mSpotFn = (GXSpotFn)rBinary.mData.mSpotFn;
    mDistAttnFn = (GXDistAttnFn)rBinary.mData.mDistAttnFn;
    mIndex = rBinary.mData.mIndex;
    mFlags = rBinary.mData.mFlags;
    mCoordinateType = rBinary.mData.mCoordinateType;
    mIntensity = rBinary.mData.mIntensity;
    SetPos(nw4r::math::VEC3(rBinary.mData.mPos));
    SetAt(nw4r::math::VEC3(rBinary.mData.mAt));
    mColor = rBinary.mData.mColor;
    mBlack = rBinary.mData.mBlack;
    f32 cutoff = rBinary.mData.mCutoff;
    f32 refDistance = rBinary.mData.mRefDistance;
    f32 refBrightness = rBinary.mData.mRefBrightness;
    mCutoff = cutoff;
    mRefDistance = refDistance;
    mRefBrightness = refBrightness;
    mSourceIndex = rBinary.mData.mSourceIndex;
    break;
  }
  }
  Calc();
}

void LightObject::GetBinaryInner(Bin* pBinary) const {
  pBinary->mData.mLightType = mLightType;
  pBinary->mData.mSpotFn = mSpotFn;
  pBinary->mData.mDistAttnFn = mDistAttnFn;
  pBinary->mData.mIndex = mIndex;
  pBinary->mData.mFlags = mFlags;
  pBinary->mData.mCoordinateType = mCoordinateType;
  pBinary->mData.mIntensity = mIntensity;
  pBinary->mData.mPos = mPos;
  pBinary->mData.mAt = mAt;
  pBinary->mData.mColor = mColor;
  pBinary->mData.mBlack = mBlack;
  f32 cutoff = mCutoff;
  f32 refDistance = mRefDistance;
  f32 refBrightness = mRefBrightness;
  pBinary->mData.mCutoff = cutoff;
  pBinary->mData.mRefDistance = refDistance;
  pBinary->mData.mRefBrightness = refBrightness;
  pBinary->mData.mSourceIndex = mSourceIndex;
}

void LightObject::SetBinaryInner(const Bin& rBinary1, const Bin& rBinary2,
                                 f32 blend) {
  Bin bin;
  bin.mHeader = rBinary1.mHeader;
  bin.mData.mLightType = rBinary1.mData.mLightType;
  bin.mData.mSpotFn = rBinary1.mData.mSpotFn;
  bin.mData.mDistAttnFn = rBinary1.mData.mDistAttnFn;
  bin.mData.mIndex = rBinary1.mData.mIndex;
  bin.mData.mFlags = rBinary1.mData.mFlags;
  bin.mData.mCoordinateType = rBinary1.mData.mCoordinateType;
  if (rBinary1.mHeader.version < 2) {
    bin.mData.mSourceIndex = 0;
  } else {
    bin.mData.mSourceIndex = rBinary1.mData.mSourceIndex;
  }
  bin.mData.mIntensity =
      blendValue(rBinary1.mData.mIntensity, rBinary2.mData.mIntensity, blend);
  bin.mData.mIntensity =
      bin.mData.mIntensity >= 0.0f ? bin.mData.mIntensity : 0.0f;
  bin.mData.mPos.x =
      blendValue(rBinary1.mData.mPos.x, rBinary2.mData.mPos.x, blend);
  bin.mData.mPos.y =
      blendValue(rBinary1.mData.mPos.y, rBinary2.mData.mPos.y, blend);
  bin.mData.mPos.z =
      blendValue(rBinary1.mData.mPos.z, rBinary2.mData.mPos.z, blend);
  bin.mData.mAt.x =
      blendValue(rBinary1.mData.mAt.x, rBinary2.mData.mAt.x, blend);
  bin.mData.mAt.y =
      blendValue(rBinary1.mData.mAt.y, rBinary2.mData.mAt.y, blend);
  bin.mData.mAt.z =
      blendValue(rBinary1.mData.mAt.z, rBinary2.mData.mAt.z, blend);
  bin.mData.mColor =
      blendColor(rBinary1.mData.mColor, rBinary2.mData.mColor, blend).mChannels;
  bin.mData.mBlack =
      blendColor(rBinary1.mData.mBlack, rBinary2.mData.mBlack, blend).mChannels;
  bin.mData.mCutoff =
      blendValue(rBinary1.mData.mCutoff, rBinary2.mData.mCutoff, blend);
  bin.mData.mRefDistance = blendValue(rBinary1.mData.mRefDistance,
                                      rBinary2.mData.mRefDistance, blend);
  bin.mData.mRefBrightness = blendValue(rBinary1.mData.mRefBrightness,
                                        rBinary2.mData.mRefBrightness, blend);
  SetBinary(&bin);
}

} // namespace EGG
