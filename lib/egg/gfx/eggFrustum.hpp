// Adapted from the CC0 ss egg/gfx/eggFrustum.h.
#pragma once

#include <nw4r/g3d/g3d_camera.hpp>
#include <nw4r/math/mathTypes.hpp>
#include <rk_types.h>

namespace nw4r {
namespace g3d {
class ResAnmScn;
}
} // namespace nw4r

namespace EGG {

class Frustum {
public:
  enum Flag {
    FLAG_DIRTY = 1 << 0,
    FLAG_0x02 = 1 << 1,
    FLAG_0x04 = 1 << 2,
    FLAG_0x08 = 1 << 3,
    FLAG_0x20 = 1 << 5,
    FLAG_0x40 = 1 << 6,
  };

  enum ProjectionType { PROJ_ORTHO, PROJ_PERSP };
  enum CanvasMode { CANVASMODE_0, CANVASMODE_1 };

protected:
  ProjectionType mProjType; // 0x00
  CanvasMode mCanvasMode;   // 0x04
  nw4r::math::VEC2 mSize;   // 0x08
  f32 mFovY;                // 0x10
  f32 mTanFovY;             // 0x14
  f32 mNearZ;               // 0x18
  f32 mFarZ;                // 0x1c
  nw4r::math::VEC2 mOffset; // 0x20
  nw4r::math::VEC3 mScale;  // 0x28
  mutable u16 mFlags;       // 0x34

public:
  Frustum(ProjectionType type, const nw4r::math::VEC2& size, f32 near, f32 far, CanvasMode mode);
  Frustum(const Frustum& other);

  // The vtable pointer follows the fields because MWCC places it at the first virtual (0x38).
  virtual ~Frustum() {}                             // 0x08
  virtual void SetProjectionGX() const {            // 0x0c
    if (mProjType == PROJ_ORTHO) {
      SetProjectionOrthographicGX_();
    } else {
      SetProjectionPerspectiveGX_();
    }
  }
  virtual void CopyToG3D(nw4r::g3d::Camera camera) const { // 0x10
    if (mProjType == PROJ_ORTHO) {
      CopyToG3D_Orthographic_(camera);
    } else {
      CopyToG3D_Perspective_(camera);
    }
  }

  void CopyFromAnother(const Frustum& other) {
    mProjType = other.mProjType;
    mCanvasMode = other.mCanvasMode;
    mSize = other.mSize;
    mFovY = other.mFovY;
    mTanFovY = other.mTanFovY;
    mNearZ = other.mNearZ;
    mFarZ = other.mFarZ;
    mOffset = other.mOffset;
    mScale = other.mScale;
    mFlags = other.mFlags;
  }

  void ConvertToCanvasLU(f32 x, f32 y, f32* outX, f32* outY) const {
    if (mCanvasMode == CANVASMODE_1) {
      *outX = x;
      *outY = y;
    } else if (mCanvasMode == CANVASMODE_0) {
      ConvertCenterToCanvasLU(x, y, outX, outY);
    }
  }

  void ConvertCenterToCanvasLU(f32 x, f32 y, f32* outX, f32* outY) const {
    *outX = x + mSize.x * 0.5f;
    *outY = -(y - mSize.y * 0.5f);
  }

  static void SetGlobalScaleOffset(f32 scaleX, f32 scaleY, f32 offsetX, f32 offsetY) {
    sGlobalScale.x = scaleX;
    sGlobalScale.y = scaleY;
    sGlobalOffset.x = offsetX;
    sGlobalOffset.y = offsetY;
  }
  static void GetGlobalScaleOffset(f32* scaleX, f32* scaleY, f32* offsetX, f32* offsetY) {
    *scaleX = sGlobalScale.x;
    *scaleY = sGlobalScale.y;
    *offsetX = sGlobalOffset.x;
    *offsetY = sGlobalOffset.y;
  }

  void SetFovy(f32 fovy);
  // Takes over the camera of a scene animation. Set bits of flags keep the field of view (1),
  // the size, scale and offset (2) or the near and far planes (4).
  void loadFromAnmScn(nw4r::g3d::ResAnmScn animation, int refNumber, f32 frame, u32 flags);
  // Returns false when viewPos is closer than the near plane.
  bool getViewToScreen(nw4r::math::VEC3* out, const nw4r::math::VEC3& viewPos) const;

  f32 GetAspect() const { return mSize.x / mSize.y; }

  bool IsDirty() const { return mFlags & FLAG_DIRTY; }
  void SetDirty(bool dirty) const {
    if (dirty) {
      mFlags |= FLAG_DIRTY;
    } else {
      mFlags &= ~FLAG_DIRTY;
    }
  }

  void SetProjectionType(ProjectionType type) { mProjType = type; }
  void SetCanvasMode(CanvasMode mode) {
    if (mode != mCanvasMode) {
      SetDirty(true);
      mCanvasMode = mode;
    }
  }
  void SetSizeX(f32 x) {
    SetDirty(true);
    mSize.x = x;
  }
  void SetSizeY(f32 y) {
    SetDirty(true);
    mSize.y = y;
  }
  void SetNearZ(f32 near) { mNearZ = near; }
  void SetFarZ(f32 far) { mFarZ = far; }
  void SetScale(const nw4r::math::VEC3& scale) { mScale = scale; }
  void SetOffset(const nw4r::math::VEC2& offset) { mOffset = offset; }
  void SetFlag(u32 flag) { mFlags |= flag; }

private:
  void SetProjectionPerspectiveGX_() const;
  void SetProjectionOrthographicGX_() const;
  void CopyToG3D_Perspective_(nw4r::g3d::Camera camera) const;
  void CopyToG3D_Orthographic_(nw4r::g3d::Camera camera) const;
  void CalcMtxPerspective_(nw4r::math::MTX44* out) const;
  void GetPerspectiveParam_(f32* params) const;
  f32 GetClipOffsetX_() const;
  void GetOrthographicParam_(f32* params) const;
  void GetOrthographicParam_(f32* top, f32* bottom, f32* left, f32* right) const;

  static nw4r::math::VEC2 sGlobalScale;
  static nw4r::math::VEC2 sGlobalOffset;
};

} // namespace EGG
