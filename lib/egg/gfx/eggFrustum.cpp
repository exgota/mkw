// Adapted from the CC0 ss egg/gfx/eggFrustum.cpp.
#include "eggFrustum.hpp"

#include "eggStateGXInternal.hpp"

#include <nw4r/math/mathTriangular.hpp>

extern "C" void GXUtility_setScaleOffsetPerspective(f32* params, f32 scaleX, f32 scaleY,
                                                    f32 offsetX, f32 offsetY);

namespace nw4r {
namespace g3d {

// Layouts from https://github.com/kiwi515/ogws, decompiled by kiwi515 and GibHaltmannKill.
struct CameraAnmResult {
  enum ProjectionType { PROJ_PERSP, PROJ_ORTHO };

  u32 flags;           // 0x00
  int projType;        // 0x04
  math::_VEC3 pos;     // 0x08
  f32 aspect;          // 0x14
  f32 nearZ;           // 0x18
  f32 farZ;            // 0x1c
  math::_VEC3 aim;     // 0x20
  f32 twist;           // 0x2c
  f32 perspFovy;       // 0x30, the height for an orthographic camera
};

class ResAnmCamera {
public:
  ResAnmCamera(void* pData) : mpData(pData) {}
  void GetAnmResult(CameraAnmResult* pResult, f32 frame) const;

  void* mpData;
};

class ResAnmScn {
public:
  bool IsValid() const { return mpData != NULL; }
  ResAnmCamera GetResAnmCameraByRefNumber(int refNumber) const;

  void* mpData;
};

} // namespace g3d
} // namespace nw4r

using namespace nw4r;

namespace EGG {

math::VEC2 Frustum::sGlobalScale(1.0f, 1.0f);
math::VEC2 Frustum::sGlobalOffset(0.0f, 0.0f);

// Puts 1.0f first in the constant pool. The code that used it here is not in the final binary.
void eggFrustum_float_ordering() { 1.0f; }

Frustum::Frustum(ProjectionType type, const math::VEC2& size, f32 near, f32 far, CanvasMode mode)
    : mProjType(type), mCanvasMode(mode), mSize(size), mFovY(45.0f), mTanFovY(2.4142134f),
      mNearZ(near), mFarZ(far), mOffset(0.0f, 0.0f), mScale(1.0f, 1.0f, 1.0f),
      mFlags(FLAG_DIRTY) {}

Frustum::Frustum(const Frustum& other) { CopyFromAnother(other); }

void Frustum::SetFovy(f32 fovy) {
  if (mFovY != fovy) {
    mFovY = fovy;
    f32 sin, cos;
    f32 halfFovy = fovy / 2.0f;
    math::SinCosDeg(&sin, &cos, halfFovy);
    mTanFovY = cos / sin;
  }
}

void Frustum::SetProjectionPerspectiveGX_() const {
  f32 params[7];
  GetPerspectiveParam_(params);
  StateGX_ChangeProjectionv(params);
}

void Frustum::SetProjectionOrthographicGX_() const {
  f32 params[7];
  GetOrthographicParam_(params);
  StateGX_ChangeProjectionv(params);
}

void Frustum::CopyToG3D_Perspective_(g3d::Camera camera) const {
  math::MTX44 mtx;
  f32 aspect = mSize.x / mSize.y;
  camera.SetPerspective(mFovY, aspect, mNearZ, mFarZ);
  CalcMtxPerspective_(&mtx);
  camera.SetProjectionMtxDirectly(&mtx);
}

void Frustum::CopyToG3D_Orthographic_(g3d::Camera camera) const {
  f32 top, bottom, left, right;
  GetOrthographicParam_(&top, &bottom, &left, &right);
  camera.SetOrtho(top, bottom, left, right, mNearZ, mFarZ);
}

void Frustum::CalcMtxPerspective_(math::MTX44* out) const {
  f32 params[7];
  GetPerspectiveParam_(params);

  out->mtx[0][1] = out->mtx[0][3] = 0.0f;
  out->mtx[0][0] = params[1];
  out->mtx[0][2] = params[2];

  out->mtx[1][0] = out->mtx[1][3] = 0.0f;
  out->mtx[1][1] = params[3];
  out->mtx[1][2] = params[4];

  out->mtx[2][0] = out->mtx[2][1] = 0.0f;
  out->mtx[2][2] = params[5];
  out->mtx[2][3] = params[6];

  out->mtx[3][0] = out->mtx[3][1] = out->mtx[3][3] = 0.0f;
  out->mtx[3][2] = -1.0f;
}

void Frustum::loadFromAnmScn(g3d::ResAnmScn animation, int refNumber, f32 frame, u32 flags) {
  if (!animation.IsValid()) {
    return;
  }

  g3d::ResAnmCamera camera = animation.GetResAnmCameraByRefNumber(refNumber);
  g3d::CameraAnmResult result;
  camera.GetAnmResult(&result, frame);

  switch (result.projType) {
  case g3d::CameraAnmResult::PROJ_PERSP:
    SetProjectionType(PROJ_PERSP);
    if (!(flags & 1)) {
      SetFovy(result.perspFovy);
    }
    if (!(flags & 2)) {
      SetSizeX(mSize.y * result.aspect);
      SetScale(math::VEC3(1.0f, 1.0f, 1.0f));
    }
    break;
  case g3d::CameraAnmResult::PROJ_ORTHO:
    SetProjectionType(PROJ_ORTHO);
    if (!(flags & 2)) {
      SetCanvasMode(CANVASMODE_0);
      SetSizeY(result.perspFovy);
      SetSizeX(mSize.y * result.aspect);
      SetScale(math::VEC3(1.0f, 1.0f, 1.0f));
      SetOffset(math::VEC2(0.0f, 0.0f));
    }
    break;
  }

  if (!(flags & 4)) {
    SetNearZ(result.nearZ);
    SetFarZ(result.farZ);
  }
}

void Frustum::GetPerspectiveParam_(f32* params) const {
  f32 invHalfWidth = 1.0f / (0.5f * mSize.x);
  f32 invHalfHeight = 1.0f / (0.5f * mSize.y);
  params[0] = 0.0f;
  f32 aspect = mSize.x / mSize.y;
  params[1] = mTanFovY / (mScale.x * aspect);
  params[2] = mOffset.x * invHalfWidth;
  params[3] = mTanFovY / mScale.y;
  params[4] = mOffset.y * invHalfHeight;

  f32 depth = -mNearZ / (mFarZ - mNearZ);
  params[5] = depth;
  params[6] = mFarZ * depth;

  GXUtility_setScaleOffsetPerspective(params, sGlobalScale.x, sGlobalScale.y,
                                      sGlobalOffset.x * invHalfWidth,
                                      sGlobalOffset.y * invHalfHeight);
}

void Frustum::GetOrthographicParam_(f32* params) const {
  f32 top, bottom, left, right;
  GetOrthographicParam_(&top, &bottom, &left, &right);

  f32 invWidth = 1.0f / (right - left);
  f32 invHeight = 1.0f / (top - bottom);
  f32 invDepth = 1.0f / (mFarZ - mNearZ);

  params[0] = 1.0f;
  params[1] = 2.0f * invWidth;
  params[2] = invWidth * -(right + left);
  params[3] = 2.0f * invHeight;
  params[4] = invHeight * -(top + bottom);
  params[5] = -1.0f * invDepth;
  params[6] = -mFarZ * invDepth;
}

void Frustum::GetOrthographicParam_(f32* top, f32* bottom, f32* left, f32* right) const {
  f32 offsetX = mOffset.x + sGlobalOffset.x;
  f32 offsetY = mOffset.y + sGlobalOffset.y;

  if (mCanvasMode == CANVASMODE_0) {
    const math::VEC2 scale(mScale.x * sGlobalScale.x, mScale.y * sGlobalScale.y);

    *top = scale.y * (0.5f * mSize.y + offsetY);
    *bottom = scale.y * (-0.5f * mSize.y + offsetY);
    *left = scale.x * (-0.5f * mSize.x + offsetX);
    *right = scale.x * (0.5f * mSize.x + offsetX);
  } else if (mCanvasMode == CANVASMODE_1) {
    f32 centerX = -(sGlobalScale.x - 1.0f) * (0.5f * mSize.x);
    f32 centerY = -(sGlobalScale.y - 1.0f) * (0.5f * mSize.y);

    *top = centerY + -sGlobalScale.y * offsetY;
    *bottom = centerY + -sGlobalScale.y * (offsetY + -1.0f * mSize.y * mScale.y);
    *left = centerX + sGlobalScale.x * offsetX;
    *right = centerX + sGlobalScale.x * (offsetX + mSize.x * mScale.x);
  }
}

// Part of getViewToScreen. The original's register order needs both of these to be inline functions.
static inline f32 getClipX(f32 viewX, f32 tanFovY, f32 aspect, f32 z, f32 offsetX) {
  return viewX * tanFovY / aspect - z * offsetX;
}

inline f32 Frustum::GetClipOffsetX_() const {
  return (mOffset.x + sGlobalOffset.x) / (0.5f * mSize.x);
}

bool Frustum::getViewToScreen(math::VEC3* out, const math::VEC3& viewPos) const {
  bool isInFront = true;
  f32 z = viewPos.z;
  if (-z < mNearZ) {
    z = -mNearZ;
    isInFront = false;
  }

  f32 range = mFarZ - mNearZ;

  switch (mProjType) {
  case PROJ_PERSP: {
    f32 centerY = mOffset.y + sGlobalOffset.y;
    f32 offsetX = GetClipOffsetX_();
    f32 offsetY = centerY / (0.5f * mSize.y);
    math::VEC3 clip(getClipX(viewPos.x, mTanFovY, GetAspect(), z, offsetX),
                    viewPos.y * mTanFovY - z * offsetY,
                    1.0f + mNearZ / range * (1.0f + mFarZ / z));

    f32 w = -viewPos.z;
    out->x = clip.x / w;
    out->y = clip.y / w;
    out->z = clip.z;

    if (mCanvasMode == CANVASMODE_1) {
      out->x *= 0.5f * mSize.x;
      out->y *= 0.5f * mSize.y;
      ConvertCenterToCanvasLU(out->x, out->y, &out->x, &out->y);
    } else if (mCanvasMode == CANVASMODE_0) {
      out->x *= 0.5f * mSize.x;
      out->y *= 0.5f * mSize.y;
    }
    break;
  }
  case PROJ_ORTHO:
    out->x = viewPos.x * mScale.x;
    out->y = viewPos.y * mScale.y;
    out->z = (-z - mNearZ) / range;
    break;
  }

  return isInFront;
}

} // namespace EGG
