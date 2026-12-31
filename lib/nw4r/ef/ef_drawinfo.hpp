#pragma once

#include <rk_types.h>

#include <nw4r/math/mathTypes.hpp>
#include <rvl/gx/gx.h>
#include <rvl/mtx/mtx.h>

namespace nw4r {
namespace ef {

class DrawInfo {
public:
  DrawInfo() {
    PSMTXIdentity(mViewMtx);
    PSMTXIdentity(mProjMtx);
    mLightEnable = false;
    mLightMask = 0;
    _68 = 0;
    mIsSpotLight = true;
    mFogType = 0;
    mFogStartz = 0.0f;
    mFogEndz = 1.0f;
    mFogNearz = 0.0f;
    mFogFarz = 1.0f;
    _88 = 0.0f;
    _8c = 0.0f;
    _90 = 0.0f;
    _94 = 0.0f;
    mFogColor.r = mFogColor.g = mFogColor.b = 0xff;
    mFogColor.a = 0xff;
    mAmbientColor.r = mAmbientColor.g = mAmbientColor.b = 0;
    mAmbientColor.a = 0xff;
  }

  void SetViewMtx(const math::MTX34& mtx) { mViewMtx = mtx; }

private:
  math::MTX34 mViewMtx; // 0x00
  math::MTX34 mProjMtx; // 0x30
  bool mLightEnable;    // 0x60
  u32 mLightMask;       // 0x64
  u32 _68;
  bool mIsSpotLight; // 0x6c
  u32 mFogType;      // 0x70
  f32 mFogStartz;    // 0x74
  f32 mFogEndz;      // 0x78
  f32 mFogNearz;     // 0x7c
  f32 mFogFarz;      // 0x80
  u32 _84;
  f32 _88;
  f32 _8c;
  f32 _90;
  f32 _94;
  GXColor mFogColor;     // 0x98
  GXColor mAmbientColor; // 0x9c
};
static_assert(sizeof(DrawInfo) == 0xa0);

} // namespace ef
} // namespace nw4r
