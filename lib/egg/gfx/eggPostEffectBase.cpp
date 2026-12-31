#pragma legacy_struct_alignment on
#define VEC3_DTOR_INLINE
#include <egg/gfx/eggPostEffectBase.hpp>
#include <egg/math/eggVector.hpp>
#include <rvl/gx/gxBump.h>
#include <rvl/gx/gxGeometry.h>
#include <rvl/gx/gxLight.h>
#include <rvl/gx/gxPixel.h>
#include <rvl/gx/gxTev.h>
#include <rvl/gx/gxTexture.h>
#include <rvl/gx/gxTransform.h>

extern "C" {
void GXCallDisplayList(const void* list, u32 nbytes);
void DrawGX_setVtxState(u32 vtxType);
void DrawGX_setBlendMode(u32 blendMode);

struct EggDrawGXDL {
  u8* mpList;
  u32 mLen;
};
extern EggDrawGXDL lbl_803840B0[18];
}

namespace EGG {

class Screen {
public:
  u32 mProjType;       // 0x00
  s32 mCanvasMode;     // 0x04
  u8 _08[0x10];       // 0x08
  f32 mNearZ;          // 0x18
  f32 mFarZ;           // 0x1c
  f32 mOffsetX;        // 0x20
  f32 mOffsetY;        // 0x24
  f32 mScaleX;         // 0x28
  f32 mScaleY;         // 0x2c
  f32 mScaleZ;         // 0x30
  u16 mFlags;          // 0x34
  u8 _36[0x60 - 0x36]; // 0x36

  Screen(const Screen& other);
  void SetProjectionGX() const;

  void SetFlag(u16 flag) { mFlags |= flag; }
  void SetCanvasMode(s32 mode) {
    if (mCanvasMode != mode) {
      mFlags |= 1;
      mCanvasMode = mode;
    }
  }
  void SetProjectionType(u32 type) { mProjType = type; }
  void SetNearFar(f32 nearZ, f32 farZ) {
    mNearZ = nearZ;
    mFarZ = farZ;
  }
  void SetScale(const Vector3f& scale) {
    mScaleX = scale.x;
    mScaleY = scale.y;
    mScaleZ = scale.z;
  }
  void SetOffset(const Vector2f& offset) {
    mOffsetX = offset.x;
    mOffsetY = offset.y;
  }
};

static inline void loadCapTex(CapTexture* tex, GXTexMapID id) {
  GXTexObj obj;
  tex->getTexObj(&obj);
  GXLoadTexObj(&obj, id);
}

PostEffectBase::PostEffectBase()
    : mBlendMode(0),
      mTex1((CapTextureWrapper){nullptr, (GXTexMapID)0}),
      mTex2((CapTextureWrapper){nullptr, (GXTexMapID)0}),
      mOffsetX(0.0f),
      mOffsetY(0.0f),
      mScaleX(1.0f),
      mScaleY(1.0f) {}

void PostEffectBase::draw(f32 width, f32 height) {
  setMaterialInternal();
  setVtxState();
  drawScreenInternal(mOffsetX, mOffsetY, mScaleX * width, mScaleY * height);
}

void PostEffectBase::setMaterialInternal() {}

void PostEffectBase::drawTexture() {
  draw(mTex1.mpTex->mWidth, mTex1.mpTex->mHeight);
}

void PostEffectBase::setVtxState() {
  DrawGX_setVtxState(11);
}

void PostEffectBase::drawScreenInternal(f32 offsetX, f32 offsetY, f32 width, f32 height) {
  Mtx mtx;
  PSMTXScale(mtx, width, height, 1.0f);
  mtx[0][3] = offsetX;
  mtx[1][3] = offsetY;
  mtx[2][3] = 0.0f;
  GXLoadPosMtxImm(mtx, 0);
  GXCallDisplayList(lbl_803840B0[16].mpList, lbl_803840B0[16].mLen);
}

void PostEffectBase::loadTextureInternal() {
  loadCapTex(mTex1.mpTex, mTex1.mTexMapID);
  if (mTex2.mpTex != nullptr) {
    loadCapTex(mTex2.mpTex, mTex2.mTexMapID);
  }
}

void PostEffectBase::setMatColorChannel() {
  GXSetNumChans(0);
  GXSetChanCtrl(4, false, 0, 0, 0, 1, 2);
  GXSetChanCtrl(5, false, 0, 0, 0, 1, 2);
  GXSetCullMode(2);
}

void PostEffectBase::setMatInd() {
  GXSetNumIndStages(0);
}

void PostEffectBase::setMatPE() {
  GXSetAlphaCompare(7, 0, 1, 7, 0);
  GXSetZMode(false, 7, false);
  static const GXColor black = {0, 0, 0, 0xff};
  GXSetFog(0, 0.0f, 1.0f, 0.0f, 1.0f, black);
  setBlendModeInternal();
}

void PostEffectBase::setBlendModeInternal() {
  switch (mBlendMode) {
  case 0:
    DrawGX_setBlendMode(12);
    break;
  case 1:
    DrawGX_setBlendMode(0);
    break;
  case 2:
    DrawGX_setBlendMode(2);
    break;
  case 3:
    DrawGX_setBlendMode(4);
    break;
  case 4:
    GXSetBlendMode(1, 2, 3, 0);
    break;
  case 5:
    DrawGX_setBlendMode(5);
    break;
  case 6:
    GXSetBlendMode(1, 3, 3, 0);
    break;
  case 7:
    DrawGX_setBlendMode(3);
    break;
  case 8:
    GXSetBlendMode(1, 5, 1, 0);
    break;
  case 9:
    GXSetBlendMode(3, 4, 5, 0);
    break;
  case 10:
    DrawGX_setBlendMode(7);
    break;
  }
}

void PostEffectBase::scaleColor(GXColor& out, const GXColor& c, bool bClamp, f32 amount) {
  f32 fs[4];
  fs[0] = c.r * amount;
  fs[1] = c.g * amount;
  fs[2] = c.b * amount;
  fs[3] = c.a * amount;

  if (bClamp) {
    out.r = fs[0] < 255.0f ? fs[0] : 255.0f;
    out.g = fs[1] < 255.0f ? fs[1] : 255.0f;
    out.b = fs[2] < 255.0f ? fs[2] : 255.0f;
    out.a = fs[3] < 255.0f ? fs[3] : 255.0f;
  } else {
    out.r = fs[0];
    out.g = fs[1];
    out.b = fs[2];
    out.a = fs[3];
  }
}

void PostEffectBase::lerpColor(GXColor& out, const GXColor& c1, const GXColor& c2, f32 amount) {
  out.r = c1.r + amount * (c2.r - c1.r);
  out.g = c1.g + amount * (c2.g - c1.g);
  out.b = c1.b + amount * (c2.b - c1.b);
  out.a = c1.a + amount * (c2.a - c1.a);
}

#pragma legacy_struct_alignment off
void PostEffectBase::setProjection(const Screen& screen) {
  static Vector3f sScale(1.0f, 1.0f, 1.0f);
  struct Vec2NoDtor {
    f32 x, y;
    Vec2NoDtor(f32 _x, f32 _y) : x(_x), y(_y) {}
  };
  static Vec2NoDtor sOffset(0.0f, 0.0f);

  Screen screenCpy(screen);
  screenCpy.SetFlag(0x40);
  screenCpy.SetCanvasMode(1);
  screenCpy.SetProjectionType(0);
  screenCpy.SetNearFar(0.0f, 1.0f);
  screenCpy.SetScale(sScale);
  screenCpy.mOffsetX = sOffset.x;
  screenCpy.mOffsetY = sOffset.y;
  screenCpy.SetProjectionGX();
}

} // namespace EGG
