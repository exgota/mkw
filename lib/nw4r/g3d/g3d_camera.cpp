// Source:
// https://github.com/doldecomp/ogws/blob/82dbeac2267170fc5cef7e67a6d8c31c5ff45d69/src/nw4r/g3d/g3d_camera.cpp
// Decompiled by kiwi515.

#include "g3d_camera.hpp"

#include <decomp.h>

#include <nw4r/math/mathTriangular.hpp>
#include <rvl/gx/gxTransform.h>
#include <rvl/mtx/mtx.h>

#include "g3d_state.hpp"

namespace nw4r {
namespace g3d {

Camera::Camera(CameraData* pCamData) : mCamData(pCamData) {}

void Camera::Init() {
  GXRenderModeObj& rRenderMode = G3DState::GetRenderModeObj();
  Init(rRenderMode.fb_width, rRenderMode.efb_height, rRenderMode.fb_width,
       rRenderMode.xfb_height, rRenderMode.vi_width, rRenderMode.vi_height);
}

void Camera::Init(u16 scissorWidth, u16 scissorHeight, u16 viewportW,
                  u16 viewportH, u16 top, u16 bottom) {
  CameraData& rCamData = mCamData.ref();

  if (mCamData.IsValid()) {
    rCamData.mFlags = 0x21;

    rCamData.mPos.x = 0.0f;
    rCamData.mPos.y = 0.0f;
    rCamData.mPos.z = 15.0f;

    rCamData.VEC3_0x80.x = 0.0f;
    rCamData.VEC3_0x80.y = 1.0f;
    rCamData.VEC3_0x80.z = 0.0f;

    rCamData.VEC3_0x8C.x = 0.0f;
    rCamData.VEC3_0x8C.y = 0.0f;
    rCamData.VEC3_0x8C.z = 0.0f;

    rCamData.VEC3_0x98.x = 0.0f;
    rCamData.VEC3_0x98.y = 0.0f;
    rCamData.VEC3_0x98.z = 0.0f;

    rCamData.FLOAT_0xA4 = 0.0f;
    rCamData.mIsOrtho = 0;
    rCamData.mFovY = 60.0f;
    rCamData.mAspectRatio = (4.0f / 3.0f);
    rCamData.mNearPlane = 0.1f;
    rCamData.mFarPlane = 1000.f;
    rCamData.mTop = 0.0f;
    rCamData.mBottom = (float)bottom;
    rCamData.mLeft = 0.0f;
    rCamData.mRight = (float)top;
    rCamData.FLOAT_0xCC = 0.5f;
    rCamData.FLOAT_0xD0 = 0.5f;
    rCamData.FLOAT_0xD4 = 0.5f;
    rCamData.FLOAT_0xD8 = 0.5f;
    rCamData.mViewportX = 0.0f;
    rCamData.mViewportY = 0.0f;
    rCamData.mViewportW = (float)viewportW;
    rCamData.mViewportH = (float)viewportH;
    rCamData.mViewportZStart = 0.0;
    rCamData.mViewportZEnd = 1.0f;
    rCamData.mScissorX = 0;
    rCamData.mScissorY = 0;
    rCamData.mScissorW = scissorWidth;
    rCamData.mScissorH = scissorHeight;
    rCamData.mScissorBoxOffsX = 0;
    rCamData.mScissorBoxOffsY = 0;
  }
}

void Camera::SetPosition(f32 x, f32 y, f32 z) {
  CameraData& rCamData = mCamData.ref();

  if (mCamData.IsValid()) {
    rCamData.mPos.x = x;
    rCamData.mPos.y = y;
    rCamData.mPos.z = z;

    rCamData.mFlags &= ~0x8;
  }
}

void Camera::SetPosition(const math::VEC3& rPos) {
  CameraData& rCamData = mCamData.ref();

  if (mCamData.IsValid()) {
    rCamData.mPos = rPos;
    rCamData.mFlags &= ~0x8;
  }
}

void Camera::SetPosture(const PostureInfo& rPosture) {
  CameraData& rCamData = mCamData.ref();

  if (mCamData.IsValid()) {
    switch (rPosture.INT_0x0) {
    case 0:
      if (rCamData.mFlags & 0x1) {
        bool b = (rPosture.VEC3_0x04 != rCamData.VEC3_0x80);
        if (!b) {
          b = (rPosture.VEC3_0x10 != rCamData.VEC3_0x8C);
          if (!b)
            return;
        }
      }
      rCamData.mFlags &= ~0x7;
      rCamData.mFlags |= 0x1;
      rCamData.VEC3_0x80 = rPosture.VEC3_0x04;
      rCamData.VEC3_0x8C = rPosture.VEC3_0x10;
      rCamData.mFlags &= ~0x8;
      break;

    case 1:
      if (rCamData.mFlags & 0x2) {
        bool b = (rPosture.VEC3_0x1C != rCamData.VEC3_0x98);
        if (!b)
          return;
      }
      rCamData.mFlags &= ~0x7;
      rCamData.mFlags |= 0x2;
      rCamData.VEC3_0x98 = rPosture.VEC3_0x1C;
      rCamData.mFlags &= ~0x8;
      break;

    case 2:
      if (rCamData.mFlags & 0x4) {
        bool b = (rPosture.VEC3_0x10 != rCamData.VEC3_0x8C);
        if (!b && rPosture.FLOAT_0x28 == rCamData.FLOAT_0xA4)
          return;
      }
      rCamData.mFlags &= ~0x7;
      rCamData.mFlags |= 0x4;
      rCamData.VEC3_0x8C = rPosture.VEC3_0x10;
      rCamData.FLOAT_0xA4 = rPosture.FLOAT_0x28;
      rCamData.mFlags &= ~0x8;
      break;

    default:
      break;
    }
  }
}

void Camera::SetCameraMtxDirectly(const math::MTX34& rMtx) {
  CameraData& rCamData = mCamData.ref();

  if (mCamData.IsValid()) {
    PSMTXCopy(rMtx.mtx, rCamData.mCamMtx.mtx);
    rCamData.mFlags |= 0x8;
  }
}

void Camera::SetPerspective(f32 fovY, f32 aspect, f32 n, f32 f) {
  CameraData& rCamData = mCamData.ref();
  if (!mCamData.IsValid())
    return;

  rCamData.mIsOrtho = 0;
  rCamData.mFovY = fovY;
  rCamData.mAspectRatio = aspect;
  rCamData.mNearPlane = n;
  rCamData.mFarPlane = f;
  rCamData.mFlags &= ~0xf0;
  rCamData.mFlags |= 0x20;
}

void Camera::SetOrtho(f32 top, f32 bottom, f32 left, f32 right, f32 nearPlane,
                      f32 farPlane) {
  CameraData& rCamData = mCamData.ref();
  if (!mCamData.IsValid())
    return;

  rCamData.mIsOrtho = 1;

  rCamData.mTop = top;
  rCamData.mBottom = bottom;
  rCamData.mLeft = left;
  rCamData.mRight = right;
  rCamData.mNearPlane = nearPlane;
  rCamData.mFarPlane = farPlane;

  rCamData.mFlags &= ~0xf0;
  rCamData.mFlags |= 0x40;
}

void Camera::SetProjectionMtxDirectly(const math::MTX44* rMtx) {
  if (!rMtx)
    return;

  CameraData& rCamData = mCamData.ref();

  if (!mCamData.IsValid())
    return;

  math::MTX44Copy(&rCamData.mProjMtx, rMtx);
  rCamData.mFlags |= 0x80;
}

void Camera::SetScissor(u32 x, u32 y, u32 w, u32 h) {
  CameraData& rCamData = mCamData.ref();
  if (!mCamData.IsValid())
    return;

  rCamData.mScissorX = x;
  rCamData.mScissorY = y;
  rCamData.mScissorW = w;
  rCamData.mScissorH = h;
}

void Camera::SetScissorBoxOffset(s32 x, s32 y) {
  CameraData& rCamData = mCamData.ref();
  if (!mCamData.IsValid())
    return;

  rCamData.mScissorBoxOffsX = x;
  rCamData.mScissorBoxOffsY = y;
}

void Camera::SetViewport(f32 viewportX, f32 viewportY, f32 viewportW,
                         f32 viewportH) {
  CameraData& rCamData1 = mCamData.ref();
  if (!mCamData.IsValid())
    return;

  rCamData1.mViewportX = viewportX;
  rCamData1.mViewportY = viewportY;
  rCamData1.mViewportW = viewportW;
  rCamData1.mViewportH = viewportH;

  CameraData& rCamData2 = mCamData.ref();
  if (!mCamData.IsValid())
    return;

  rCamData2.mScissorX = viewportX;
  rCamData2.mScissorY = viewportY;
  rCamData2.mScissorW = viewportW;
  rCamData2.mScissorH = viewportH;
}

void Camera::SetViewportZRange(f32 viewportZStart, f32 viewportZEnd) {
  CameraData& rCamData = mCamData.ref();
  if (!mCamData.IsValid())
    return;

  rCamData.mViewportZStart = viewportZStart;
  rCamData.mViewportZEnd = viewportZEnd;
}

void Camera::GetViewport(f32* viewportX, f32* viewportY, f32* viewportW,
                         f32* viewportH, f32* viewportZStart,
                         f32* viewportZEnd) const {
  CameraData& rCamData = mCamData.ref();
  if (!mCamData.IsValid())
    return;

  if (viewportX)
    *viewportX = rCamData.mViewportX;

  if (viewportY)
    *viewportY = rCamData.mViewportY;

  if (viewportW)
    *viewportW = rCamData.mViewportW;

  if (viewportH)
    *viewportH = rCamData.mViewportH;

  if (viewportZStart)
    *viewportZStart = rCamData.mViewportZStart;

  if (!viewportZEnd)
    return;

  *viewportZEnd = rCamData.mViewportZEnd;
}

void Camera::GetCameraMtx(math::MTX34* dest) const {
  if (!dest)
    return;

  CameraData& rCamData = mCamData.ref();
  if (!mCamData.IsValid())
    return;
  
  if ((rCamData.mFlags & 8) == 0) {
    UpdateCameraMtx();
  }

  PSMTXCopy(rCamData.mCamMtx.mtx, dest->mtx);
}

void Camera::GetProjectionMtx(math::MTX44* dest) const {
  if (!dest)
    return;

  const CameraData& rCamData = mCamData.ref();
  if (!mCamData.IsValid())
    return;

  if ((rCamData.mFlags & 0x80) == 0) {
    UpdateProjectionMtx();
  }

  math::MTX44Copy(dest, &rCamData.mProjMtx);
}

void Camera::GetProjectionTexMtx(math::MTX34* pMtx) const {
  if (pMtx != NULL && mCamData.IsValid()) {
    const CameraData& r = mCamData.ref();

    if (r.mFlags & 0x40) {
      C_MTXLightOrtho(*pMtx, r.mTop, r.mBottom, r.mLeft, r.mRight, r.FLOAT_0xCC,
                      -r.FLOAT_0xD0, r.FLOAT_0xD4, r.FLOAT_0xD8);
    } else if (r.mFlags & 0x10) {
      C_MTXLightFrustum(*pMtx, r.mTop, r.mBottom, r.mLeft, r.mRight,
                        r.mNearPlane, r.FLOAT_0xCC, -r.FLOAT_0xD0, r.FLOAT_0xD4,
                        r.FLOAT_0xD8);
    } else {
      C_MTXLightPerspective(*pMtx, r.mFovY, r.mAspectRatio, r.FLOAT_0xCC,
                            -r.FLOAT_0xD0, r.FLOAT_0xD4, r.FLOAT_0xD8);
    }
  }
}

void Camera::GetEnvironmentTexMtx(math::MTX34* pMtx) const {
  if (pMtx != NULL && mCamData.IsValid()) {
    const CameraData& r = mCamData.ref();

    math::MTX34Identity(pMtx);
    pMtx->e._00 = r.FLOAT_0xCC;
    pMtx->e._03 = r.FLOAT_0xD4;
    pMtx->e._11 = -r.FLOAT_0xD0;
    pMtx->e._13 = r.FLOAT_0xD8;
    pMtx->e._22 = 0.0f;
    pMtx->e._23 = 1.0f;
  }
}

void Camera::GXSetViewport_() const {
  if (!mCamData.IsValid())
    return;

  const CameraData& r = mCamData.ref();
  const GXRenderModeObj& rObj = G3DState::GetRenderModeObj();

  if (rObj.field) {
    ::GXSetViewportJitter(r.mViewportX, r.mViewportY, r.mViewportW,
                          r.mViewportH, r.mViewportZStart, r.mViewportZEnd,
                          (r.mFlags & 0x100) ? 1 : 0);
  } else {
    ::GXSetViewport(r.mViewportX, r.mViewportY, r.mViewportW, r.mViewportH,
                    r.mViewportZStart, r.mViewportZEnd);
  }
}

void Camera::GXSetProjection_() const {
  if (!mCamData.IsValid())
    return;

  const CameraData& r = mCamData.ref();

  if ((r.mFlags & 0x80) == 0) {
    UpdateProjectionMtx();
  }

  ::GXSetProjection(r.mProjMtx, r.mIsOrtho);
}

void Camera::GXSetScissor_() const {
  if (!mCamData.IsValid())
    return;

  const CameraData& r = mCamData.ref();
  ::GXSetScissor(r.mScissorX, r.mScissorY, r.mScissorW, r.mScissorH);
}

void Camera::GXSetScissorBoxOffset_() const {
  if (!mCamData.IsValid())
    return;

  const CameraData& r = mCamData.ref();
  ::GXSetScissorBoxOffset(r.mScissorBoxOffsX, r.mScissorBoxOffsY);
}

void Camera::UpdateCameraMtx() const {
  CameraData& r = mCamData.ref();

  if (r.mFlags & 0x1) {
    C_MTXLookAt(r.mCamMtx, r.mPos, r.VEC3_0x80, r.VEC3_0x8C);
  } else if (r.mFlags & 0x4) {
    math::MTX34& rMtx = r.mCamMtx;
    math::VEC3& rPos = r.mPos;
    math::VEC3& rTarget = r.VEC3_0x8C;

    math::VEC3 back(rPos.x - rTarget.x, rPos.y - rTarget.y, rPos.z - rTarget.z);

    if (back.x == 0.0f && back.z == 0.0f) {
      rMtx.e._00 = 1.0f;
      rMtx.e._01 = 0.0f;
      rMtx.e._02 = 0.0f;
      rMtx.e._03 = -rPos.x;

      rMtx.e._10 = 0.0f;
      rMtx.e._11 = 0.0f;
      rMtx.e._20 = 0.0f;
      rMtx.e._22 = 0.0f;

      if (back.y <= 0.0f) {
        rMtx.e._12 = 1.0f;
        rMtx.e._13 = -rPos.z;
        rMtx.e._21 = -1.0f;
        rMtx.e._23 = rPos.y;
      } else {
        rMtx.e._12 = -1.0f;
        rMtx.e._13 = rPos.z;
        rMtx.e._21 = 1.0f;
        rMtx.e._23 = -rPos.y;
      }
    } else {
      math::VEC3 _r(back.z, 0.0f, -back.x);

      math::VEC3 u;
      math::VEC3Normalize(&back, &back);
      math::VEC3Normalize(&_r, &_r);
      math::VEC3Cross(&u, &back, &_r);

      f32 st, ct;
      math::SinCosDeg(&st, &ct, r.FLOAT_0xA4);

      math::VEC3 right, up;
      right.x = st * u.x + ct * _r.x;
      right.y = st * u.y;
      right.z = st * u.z + ct * _r.z;

      up.x = ct * u.x - st * _r.x;
      up.y = ct * u.y;
      up.z = ct * u.z - st * _r.z;

      rMtx.e._00 = right.x;
      rMtx.e._01 = right.y;
      rMtx.e._02 = right.z;
      rMtx.e._03 = -math::VEC3Dot(&rPos, &right);

      rMtx.e._10 = up.x;
      rMtx.e._11 = up.y;
      rMtx.e._12 = up.z;
      rMtx.e._13 = -math::VEC3Dot(&rPos, &up);

      rMtx.e._20 = back.x;
      rMtx.e._21 = back.y;
      rMtx.e._22 = back.z;
      rMtx.e._23 = -math::VEC3Dot(&rPos, &back);
    }
  } else {
    math::MTX34& rMtx = r.mCamMtx;
    math::VEC3& rPos = r.mPos;

    f32 sx, sy, sz, cx, cy, cz;
    math::SinCosDeg(&sx, &cx, r.VEC3_0x98.x);
    math::SinCosDeg(&sy, &cy, r.VEC3_0x98.y);
    math::SinCosDeg(&sz, &cz, r.VEC3_0x98.z);

    math::VEC3 right, up, back;

    right.x = sx * sy * sz + cy * cz;
    right.y = cx * sz;
    right.z = sx * cy * sz - sy * cz;

    up.x = sx * sy * cz - cy * sz;
    up.y = cx * cz;
    up.z = sx * cy * cz + sy * sz;

    back.x = cx * sy;
    back.y = -sx;
    back.z = cx * cy;

    rMtx.e._00 = right.x;
    rMtx.e._01 = right.y;
    rMtx.e._02 = right.z;
    rMtx.e._03 = -math::VEC3Dot(&rPos, &right);

    rMtx.e._10 = up.x;
    rMtx.e._11 = up.y;
    rMtx.e._12 = up.z;
    rMtx.e._13 = -math::VEC3Dot(&rPos, &up);

    rMtx.e._20 = back.x;
    rMtx.e._21 = back.y;
    rMtx.e._22 = back.z;
    rMtx.e._23 = -math::VEC3Dot(&rPos, &back);
  }

  r.mFlags |= 0x8;
}
} // namespace g3d
} // namespace nw4r
