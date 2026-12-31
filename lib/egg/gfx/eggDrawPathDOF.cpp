#pragma legacy_struct_alignment on
#include <egg/gfx/eggPostEffectBase.hpp>
#include <nw4r/math/mathTypes.hpp>
#include <nw4r/ut/utColor.hpp>

#include "eggStateGXInternal.hpp"

namespace EGG {

class PostEffectMask : public PostEffectBase {
public:
  PostEffectMask();
  virtual void setMaterialInternal();

  void setColor(const GXColor& color) {
    mColor.r = color.r;
    mColor.g = color.g;
    mColor.b = color.b;
    mColor.a = color.a;
  }

  int mMode;          // 0x28
  GXColor mColor;     // 0x2c
  f32 field_0x30;     // 0x30
  f32 field_0x34;     // 0x34
  u8 _38[0x180];      // 0x38
  u8 field_0x1B8;     // 0x1b8
};

class PostEffectBlurSimple : public PostEffectBase {
public:
  PostEffectBlurSimple();
  virtual void setMaterialInternal();

  f32 mRadius;    // 0x28
  GXColor mColor; // 0x2c
  u8 mAlpha;      // 0x30
  u32 mTevScale;  // 0x34
  u8 mSkipStage2; // 0x38
};

class PostEffectBlur : public PostEffectBase {
public:
  struct BlurData {
    u8 mNum;         // 0x00
    GXColor mColor;  // 0x01
    f32 mStartAngle; // 0x08
    f32 mRadius;     // 0x0c
  };

  PostEffectBlur();
  virtual void draw(f32 width, f32 height);

  void setNum(u8 idx, u8 num) { mBlurData[idx].mNum = num; }
  void setRadius(u8 idx, f32 radius) { mBlurData[idx].mRadius = radius; }
  void setIntensity(u8 idx, u8 value) {
    BlurData& data = mBlurData[idx];
    data.mColor.r = value;
    data.mColor.g = value;
    data.mColor.b = value;
    data.mColor.a = value;
  }

  u8 mNumBlurData;       // 0x28
  f32 mColorScale;       // 0x2c
  BlurData mBlurData[4]; // 0x30
};

/// Depth of field mask: writes how blurred each pixel is to the alpha.
class PostEffectMaskDOF : public PostEffectBase {
public:
  PostEffectMaskDOF();
  virtual void setMaterialInternal();

  void setDepth(f32 focus, f32 nearDepth, f32 farDepth) {
    field_0x44 = nearDepth;
    field_0x40 = focus;
    field_0x48 = farDepth;
  }

  u8 _28[0x18];   // 0x28
  f32 field_0x40; // 0x40
  f32 field_0x44; // 0x44
  f32 field_0x48; // 0x48
  u8 _4C[0xc];    // 0x4c
  u32 field_0x58; // 0x58
  u32 field_0x5C; // 0x5c
};

class PostEffectSimple : public PostEffectBase {
public:
  PostEffectSimple();
  virtual void setMaterialInternal();

  void setColor(const GXColor& color) {
    mColor.r = color.r;
    mColor.g = color.g;
    mColor.b = color.b;
    mColor.a = color.a;
  }

  GXColor mColor; // 0x28
  f32 mIntensity; // 0x2c
  u32 mTevScale;  // 0x30
  s32 mAlphaMode; // 0x34
};

/// The hardware settings of a texture. They are 8 byte aligned on the stack.
union AlignedTexObj {
  GXTexObj gx;
  TexObj state;
  u64 align;
};

class TextureBuffer : public CapTexture {
public:
  static TextureBuffer* getNotJoin();
  void alloc(u32 size);
  void free();

  static TextureBuffer* alloc(u16 width, u16 height, u8 format) {
    if (width == 0 || height == 0) {
      return nullptr;
    }
    TextureBuffer* buffer = getNotJoin();
    buffer->mWidth = width;
    buffer->mHeight = height;
    buffer->mFormat = format;
    buffer->configure();
    buffer->alloc(buffer->getBufferSize());
    return buffer;
  }

  void load(int map) {
    AlignedTexObj obj;
    getTexObj(&obj.gx);
    GXLoadTexObj(&obj.state, map);
  }

  void setCopyFilter(const CopyFilter& filter) {
    setCapFlag(CAP_FLAG_COPY_FILTER);
    mCopyFilter = filter;
  }
  void setClearColor(const GXColor& color) {
    mClearColor = color;
  }
  void capture(u16 x, u16 y, bool isHalfSize) { copyFromScreen(x, y, isHalfSize, (GXTexFmt)-1); }
};

struct Color : public GXColor {
  Color(u32 value) { *reinterpret_cast<u32*>(this) = value; }
  Color(const GXColor& color) { *reinterpret_cast<u32*>(this) = *reinterpret_cast<const u32*>(&color); }
};

/// The view that is being drawn.
class Screen {
public:
  enum { FLAG_40 = 0x40 };

  Screen(const Screen& other);
  void SetProjectionGX() const;

  u16 getWidth() const { return mWidth; }
  u16 getHeight() const { return mHeight; }
  f32 getNear() const { return mNearZ; }
  f32 getFar() const { return mFarZ; }

  void setOffset(const nw4r::math::VEC2& offset) { mOffset = offset; }
  void setScale(const nw4r::math::VEC3& scale) { mScale = scale; }
  void setFlag(u16 flag) { mFlags |= flag; }

  /// Depth buffer value (0 to 1) of a distance from the camera.
  f32 getDepth(f32 distance) const {
    f32 z = -distance >= -1e-6f ? -1e-6f : -distance;
    f32 depth = 1.0f + (z * -getNear() / (getFar() - getNear()) - getFar() * getNear() / (getFar() - getNear())) / -z;
    if (depth < 0.0f) {
      return 0.0f;
    } else if (depth > 1.0f) {
      return 1.0f;
    }
    return depth;
  }

  /// Size at a distance from the camera that covers the given size on the screen.
  s32 getProjType() const { return mProjType; }

  f32 getViewSize(s32 type, f32 size, f32 distance) const {
    if (type == 1) {
      f32 scaled = size * __fabsf(distance);
      return scaled / (0.5f * mHeight * mTanFovY);
    }
    return size;
  }

  s32 mProjType;           // 0x00
  s32 mCanvasMode;         // 0x04
  f32 mWidth;              // 0x08
  f32 mHeight;             // 0x0c
  f32 mFovY;               // 0x10
  f32 mTanFovY;            // 0x14
  f32 mNearZ;              // 0x18
  f32 mFarZ;               // 0x1c
  nw4r::math::VEC2 mOffset; // 0x20
  nw4r::math::VEC3 mScale; // 0x28
  u16 mFlags;              // 0x34
  void* mVtable;           // 0x38
  u8 _3C[0x2c];            // 0x3c
};

} // namespace EGG

using namespace EGG;

extern "C" {
void copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt(EGG::CapTexture*, u16 x, u16 y, bool isHalfSize, int format);
extern const EGG::Screen* spScreen__Q23EGG15GlobalDrawState;
extern const EGG::CopyFilter lbl_80388AB8;
extern const EGG::Color lbl_80388B44; // white
extern const u32 lbl_80257678[3];
extern const u32 lbl_80257684[3];
extern const char lbl_80257690[16];
// Draw mode as it is in a BDOF file. lbl_80257678 is the way back.
extern const u8 lbl_80388C40[4] = {0, 1, 2, 0};
extern void* lbl_802A2CB0[];

void* DrawPathBase_construct(void*);
void __dt__Q23EGG8IScnProcFv(void*, int);
void* __ct__Q23EGG17PostEffectMaskDOFFv(void*);
void* __ct__Q23EGG14PostEffectBlurFv(void*);
void* __ct__Q23EGG20PostEffectBlurSimpleFv(void*);
void* __ct__Q23EGG14PostEffectMaskFv(void*);

EGG::TextureBuffer* EGG_EGG__GlobalScreenCapture_Take(u32 type, u32 alpha, const void* owner);
void EGG_EGG__GlobalScreenCapture_Release(u32 type, const void* owner);
void EGG_EGG__PS_GlobalScreenCapture_Take(s32 buffer, const void* owner);
void ScreenEffect_setupGX(int hide, const void* owner);
const f32* EGG_EGG__UpdateViewport2();
const f32* GetDataEfb__Q23EGG6ScreenCFv(const EGG::Screen*);

void DrawGX_setMatChannels(int colorChan);
void DrawGX_setMatTexGen(int texGen);
void DrawGX_setMatIndirect();
void DrawGX_setMatTev(int stage, int setting);
void DrawGX_setMatPE(int zMode, int blend);
void DrawGX_setVtxState(int vtxType);
void DrawGX_drawDL_8021C058(int dl, const f32 mtx[3][4], EGG::Color color);

void GXSetFog(int type, f32 startZ, f32 endZ, f32 nearZ, f32 farZ, GXColor color);
void GXSetZTexture(int op, int format, u32 bias);
void GXSetIndTexOrder(int stage, int coord, int map);
void GXSetTevIndWarp(int stage, int indStage, u8 isSigned, u8 replace, int mtx);
void PSMTXScale(f32 mtx[3][4], f32 x, f32 y, f32 z);
void PSMTXTransApply(const f32 src[3][4], f32 dst[3][4], f32 x, f32 y, f32 z);
}

namespace {

/// Settings of a depth of field effect, as they are in a BDOF file.
struct BinHeader {
  u8 mMagic[4];  // 0x00
  u32 mFileSize; // 0x04
  u8 mVersion;   // 0x08
  u8 unk_09[7];  // 0x09
};

struct DOFBin {
  BinHeader mHeader; // 0x00
  u16 mFlags;     // 0x10
  u8 mBlurAlpha0; // 0x12
  u8 mBlurAlpha1; // 0x13
  u8 mDrawMode;   // 0x14
  u8 mBlurNum;    // 0x15
  u8 mCurveType;  // 0x16
  f32 mFocus;     // 0x18
  f32 mFocusRange; // 0x1c
  f32 unk_20;     // 0x20
  f32 mBlurRadius; // 0x24
  f32 mIndTexScrollX; // 0x28
  f32 mIndTexScrollY; // 0x2c
  f32 mIndTexStrengthX; // 0x30
  f32 mIndTexStrengthY; // 0x34
  f32 mIndTexScaleX; // 0x38
  f32 mIndTexScaleY; // 0x3c
  u8 unk_40[0x10];   // 0x40
};
static_assert(sizeof(DOFBin) == 0x50);

struct DrawPathDOF {
  u32 mEffectFlags;       // 0x00
  void* mVtable;          // 0x04
  void* mpDataSet;        // 0x08
  u16 mNumScnProc;        // 0x0c
  void* mScnProcVtable;   // 0x10
  void* mBinaryVtable;    // 0x14
  u16 mFlags;             // 0x18
  u8 mBlurAlpha[2];       // 0x1a
  s32 mDrawMode;          // 0x1c
  f32 mFocus;             // 0x20
  f32 mFocusRange;        // 0x24
  f32 unk_28;             // 0x28
  f32 mBlurRadius;        // 0x2c
  u32 mBlurNum;           // 0x30
  u32 mCurveType;         // 0x34
  TexObj mIndTexObj;      // 0x38
  f32 mIndTexOffsetX;     // 0x58
  f32 mIndTexOffsetY;     // 0x5c
  f32 mIndTexStrengthX;   // 0x60
  f32 mIndTexStrengthY;   // 0x64
  f32 mIndTexScrollX;     // 0x68
  f32 mIndTexScrollY;     // 0x6c
  f32 mIndTexScaleX;      // 0x70
  f32 mIndTexScaleY;      // 0x74
  PostEffectBlurSimple* mpBlurSimple; // 0x78
  PostEffectBlur* mpBlur; // 0x7c
  PostEffectMaskDOF* mpMaskDOF; // 0x80
  TextureBuffer* mpBuffer; // 0x84
  PostEffectMask* mpMask; // 0x88
};

/// The functions of DrawPathDOF's table that are called here.
struct DrawPathDOFVirtual {
  u32 mEffectFlags;
  virtual void unk_08();
  virtual void unk_0C();
  virtual void unk_10();
  virtual void unk_14();
  virtual void unk_18();
  virtual void unk_1C();
  virtual void unk_20();
  virtual void unk_24();
  virtual void unk_28();
  virtual void unk_2C();
  virtual void unk_30();
  virtual void unk_34();
  virtual void unk_38();
  virtual void unk_3C();
  virtual void unk_40();
  virtual void unk_44();
  virtual void unk_48();
  virtual void setBinaryImpl(const DOFBin& bin); // 0x4c
};

struct ScopedColor {
  u8 mOld;
  ScopedColor(u8 enable) { mOld = set(enable); }
  ~ScopedColor() { set(mOld); }
  static u8 set(u8 enable) {
    u8 old = lbl_80384520.colorUpdate;
    GXSetColorUpdate(enable);
    lbl_80384520.colorUpdate = enable;
    return old;
  }
};

struct ScopedAlpha {
  u8 mOld;
  ScopedAlpha(u8 enable) { mOld = set(enable); }
  ~ScopedAlpha() { set(mOld); }
  static u8 set(u8 enable) {
    u8 old = lbl_80384520.alphaUpdate;
    GXSetAlphaUpdate(enable);
    lbl_80384520.alphaUpdate = enable;
    return old;
  }
};

struct ScopedDither {
  u8 mOld;
  ScopedDither(u8 enable) { mOld = set(enable); }
  ~ScopedDither() { set(mOld); }
  static u8 set(u8 enable) {
    u8 old = lbl_80384520.dither;
    GXSetDither(enable);
    lbl_80384520.dither = enable;
    return old;
  }
};

inline f32 lerp(f32 a, f32 b, f32 t) {
  if (t < 0.0f) {
    return a;
  }
  if (t > 1.0f) {
    return b;
  }
  return a * (1.0f - t) + b * t;
}

inline u8 lerp(u8 a, u8 b, f32 t) {
  if (t < 0.0f) {
    return a;
  }
  if (t > 1.0f) {
    return b;
  }
  return a * (1.0f - t) + b * t;
}

} // namespace

extern "C" {

static inline void drawColorWord(int dl, const f32 mtx[3][4], u32 color) { DrawGX_drawDL_8021C058(dl, mtx, color); }
static inline void drawColor(int dl, const f32 mtx[3][4], const GXColor& color) {
  drawColorWord(dl, mtx, *reinterpret_cast<const u32*>(&color));
}
static inline void drawW(int dl, const f32 mtx[3][4]) { DrawGX_drawDL_8021C058(dl, mtx, lbl_80388B44); }
static inline void drawWhite(int dl, const f32 mtx[3][4]) { drawW(dl, mtx); }
void EGG_EGG_DOF_DrawMode1(DrawPathDOF* self, u16 step);
void fn_8021FB48(DrawPathDOF* self, u16 step);
void fn_802201CC(DrawPathDOF* self);

void* __ct__Q23EGG9DrawPath5Fv(DrawPathDOF* self) {
  DrawPathBase_construct(self);
  self->mVtable = lbl_802A2CB0;
  self->mScnProcVtable = lbl_802A2CB0 + 3;
  self->mBinaryVtable = lbl_802A2CB0 + 11;
  self->mFlags = 0x111;
  self->mDrawMode = 1;
  self->mFocus = 30.0f;
  self->mFocusRange = 20.0f;
  self->unk_28 = 20.0f;
  self->mBlurRadius = 1.6f;
  self->mBlurNum = 0;
  self->mCurveType = 2;
  self->mIndTexOffsetX = 0.0f;
  self->mIndTexOffsetY = 0.0f;
  self->mIndTexStrengthX = 0.4f;
  self->mIndTexStrengthY = 0.2f;
  self->mIndTexScrollX = -0.0075f;
  self->mIndTexScrollY = -0.0075f;
  self->mIndTexScaleX = 10.0f;
  self->mIndTexScaleY = 15.0f;
  self->mpBlurSimple = nullptr;
  self->mpBlur = nullptr;
  self->mpMaskDOF = nullptr;
  self->mpBuffer = nullptr;
  self->mpMask = nullptr;

  void* effect = ::operator new(sizeof(PostEffectMaskDOF));
  if (effect) effect = __ct__Q23EGG17PostEffectMaskDOFFv(effect);
  self->mpMaskDOF = (PostEffectMaskDOF*)effect;
  effect = ::operator new(sizeof(PostEffectBlur));
  if (effect) effect = __ct__Q23EGG14PostEffectBlurFv(effect);
  self->mpBlur = (PostEffectBlur*)effect;
  ((PostEffectBlur*)effect)->mNumBlurData = 1;
  effect = ::operator new(sizeof(PostEffectBlurSimple));
  if (effect) effect = __ct__Q23EGG20PostEffectBlurSimpleFv(effect);
  self->mpBlurSimple = (PostEffectBlurSimple*)effect;
  self->mpBlurSimple->mBlendMode = 0;
  self->mpBlurSimple->mTevScale = 0;
  self->mpBlurSimple->mAlpha = 200;
  self->mpBlurSimple->mSkipStage2 = 0;
  effect = ::operator new(sizeof(PostEffectMask));
  if (effect) effect = __ct__Q23EGG14PostEffectMaskFv(effect);
  self->mpMask = (PostEffectMask*)effect;
  self->mpMask->mBlendMode = 0;
  self->mpMask->field_0x30 = 0.0f;
  self->mpMask->mMode = 0;
  self->mBlurAlpha[0] = 0xff;
  self->mBlurAlpha[1] = 0xff;
  return self;
}

void* DrawPathDOF_destroy(DrawPathDOF* self, int flags) {
  if (self != nullptr) {
    PostEffectBase* effect = self->mpMaskDOF;
    self->mVtable = lbl_802A2CB0;
    self->mScnProcVtable = lbl_802A2CB0 + 3;
    self->mBinaryVtable = lbl_802A2CB0 + 11;
    delete effect;
    effect = self->mpBlur;
    self->mpMaskDOF = nullptr;
    delete effect;
    effect = self->mpBlurSimple;
    self->mpBlur = nullptr;
    delete effect;
    effect = self->mpMask;
    self->mpBlurSimple = nullptr;
    delete effect;
    self->mpMask = nullptr;
    if (self != nullptr) {
      __dt__Q23EGG8IScnProcFv((char*)self + 8, 0);
    }
    if (flags > 0) {
      ::operator delete(self);
    }
  }
  return self;
}

void* __dt__Q23EGG17PostEffectMaskDOFFv(void* self, int flags) {
  if (self != nullptr && flags > 0) {
    ::operator delete(self);
  }
  return self;
}

void fn_8021EBC8(DrawPathDOF* self) {
  self->mIndTexOffsetX = self->mIndTexOffsetX + self->mIndTexScrollX;
  self->mIndTexOffsetY = self->mIndTexOffsetY + self->mIndTexScrollY;
  if (self->mIndTexOffsetX < -1.0f) {
    self->mIndTexOffsetX = 1.0f;
  } else if (self->mIndTexOffsetX > 1.0f) {
    self->mIndTexOffsetX = -1.0f;
  }
  if (self->mIndTexOffsetY < -1.0f) {
    self->mIndTexOffsetY = 1.0f;
  } else if (self->mIndTexOffsetY > 1.0f) {
    self->mIndTexOffsetY = -1.0f;
  }
}

void DrawPathDOF_calcImpl(DrawPathDOF* self) {
  static const u8 sBlurNums[] = {4, 2, 0, 0};
  const Screen* screen = spScreen__Q23EGG15GlobalDrawState;
  f32 focus = screen->getDepth(self->mFocus);
  f32 nearDepth = screen->getDepth(self->mFocus - self->mFocusRange / 2.0f);
  f32 farDepth = screen->getDepth(self->mFocus + self->mFocusRange / 2.0f);
  if (farDepth < nearDepth + 1e-6f) {
    farDepth = nearDepth + 1e-6f;
  }
  self->mpMaskDOF->field_0x44 = nearDepth;
  self->mpMaskDOF->field_0x40 = focus;
  self->mpMaskDOF->field_0x48 = farDepth;
  self->mpMaskDOF->field_0x58 = lbl_80257684[self->mCurveType];

  self->mpBlur->setNum(0, sBlurNums[self->mBlurNum]);
  self->mpBlur->setRadius(0, self->mBlurRadius);
  PostEffectBlur::BlurData& data = self->mpBlur->mBlurData[0];
  u8 alpha;
  u8 intensity = 0.5f + 255.0f / data.mNum;
  alpha = 0.78431374f * self->mBlurAlpha[0];
  data.mColor.r = intensity;
  data.mColor.g = intensity;
  data.mColor.b = intensity;
  data.mColor.a = alpha;
  self->mpBlurSimple->mRadius = self->mBlurRadius;
}

void DrawPathDOF_drawImpl(DrawPathDOF* self, u16 step) {
  if (step == 0) {
    if ((lbl_80385FB0 & 2) == 0) {
      EGG_EGG__PS_GlobalScreenCapture_Take((self->mFlags >> 2) & 1, self);
    }
    GXInvalidateTexAll();
  }
  if (self->mDrawMode == 2) {
    fn_8021FB48(self, step);
  } else {
    EGG_EGG_DOF_DrawMode1(self, step);
  }
  switch (step) {
  case 1:
    ScreenEffect_setupGX(0, self);
    EGG_EGG__GlobalScreenCapture_Release(3, self);
    break;
  case 2:
    if (self->mpBuffer != nullptr) {
      self->mpBuffer->free();
      self->mpBuffer = nullptr;
    }
    break;
  }
}

} // extern "C"

namespace {

/// Blend the blurred picture over the screen, as strong as the mask in the screen's alpha.
inline void drawBlend(PostEffectSimple& effect, CapTexture* texture, const DrawPathDOF* self, f32 width, f32 height) {
  ScopedColor scopedColor(false);
  ScopedAlpha scopedAlpha(true);
  ScopedDither scopedDither(false);
  GXColor color = {0xff, 0xff, 0xff, 0};
  effect.mAlphaMode = 1;
  // volatile keeps the first store of alpha, which the target has.
  ((volatile GXColor&)color).a = self->mBlurAlpha[1];
  effect.setColor(color);
  effect.mBlendMode = 2;
  effect.mTex1.mpTex = texture;
  PostEffectBase& base = effect;
  base.draw(width, height);
}

} // namespace

extern "C" {

void EGG_EGG_DOF_DrawMode1(DrawPathDOF* self, u16 step) {
  const Screen* screen = spScreen__Q23EGG15GlobalDrawState;
  const f32* efb = GetDataEfb__Q23EGG6ScreenCFv(screen);
  u16 efbX = efb[0];
  u16 efbY = efb[1];
  u8 alphaUpdate = self->mFlags & 1;
  switch (step) {
  case 0: {
    ScopedColor::set(true);
    ScopedAlpha::set(true);
    ScopedDither::set(true);
    int divisor = (self->mFlags & 4) ? 4 : 2;
    u16 bufWidth = efb[2] / divisor;
    u16 bufHeight = efb[3] / divisor;
    u16 x;
    u16 y;
    u16 width = screen->getWidth() / divisor;
    u16 height = screen->getHeight() / divisor;
    TextureBuffer* source = EGG_EGG__GlobalScreenCapture_Take(3, 1, self);
    PostEffectBase::setProjection(*screen);

    TextureBuffer* buffer = nullptr;
    switch (self->mDrawMode) {
    case 0:
      self->mpMaskDOF->field_0x5C = 0;
      buffer = TextureBuffer::alloc(efb[2], efb[3], 3);
      buffer->mMinFilter = 0;
      buffer->mMagFilter = 0;
      buffer->copyFromScreen(efbX, efbY, false, (GXTexFmt)0x13);
      break;
    case 1: {
      self->mpMaskDOF->field_0x5C = 2;
      TextureBuffer* depth = TextureBuffer::alloc(efb[2], efb[3], 6);
      depth->mMinFilter = 0;
      depth->mMagFilter = 0;
      depth->copyFromScreen(efbX, efbY, false, (GXTexFmt)0x16);
      depth->load(0);

      f32 mtx[3][4];
      PSMTXScale(mtx, width, height, 1.0f);
      EGG::Color black(0u);
      StateGX_setPixelFmt(0, 0);
      GXColor fogColor = {0, 0, 0x3f, 0xff};
      GXSetFog(2, self->mFocus - self->mFocusRange / 2.0f, self->mFocus + self->mFocusRange / 2.0f, screen->getNear(), screen->getFar(), fogColor);
      GXSetFogRangeAdj(0, 0, nullptr);
      DrawGX_setMatChannels(1);
      DrawGX_setMatTexGen(1);
      DrawGX_setMatIndirect();
      GXSetNumTevStages(1);
      GXSetTevSwapModeTable(0, 0, 1, 2, 3);
      GXSetTevDirect(0);
      GXSetTevSwapMode(0, 0, 0);
      GXSetTevOrder(0, 0, 0, 0xff);
      GXSetTevColorIn(0, 15, 15, 15, 15);
      GXSetTevColorOp(0, 0, 0, 0, 1, 0);
      GXSetTevAlphaIn(0, 7, 7, 7, 7);
      GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
      GXSetZTexture(2, 0x16, 0);
      GXSetZMode(0, 7, 0);
      GXSetZCompLoc(0);
      GXSetAlphaCompare(7, 0, 1, 7, 0);
      GXSetBlendMode(2, 1, 1, 7);
      DrawGX_setVtxState(11);
      drawColor(16, mtx, black);
      GXColor noFogColor = {0, 0, 0, 0xff};
      GXSetFog(0, 0.0f, 1.0f, 0.0f, 1.0f, noFogColor);
      GXSetZTexture(0, 0x16, 0);
      StateGX_setPixelFmt(lbl_80386F4C, lbl_80386F50);
      depth->free();
      buffer = TextureBuffer::alloc(bufWidth, bufHeight, 1);
      buffer->copyFromScreen(efbX, efbY, false, (GXTexFmt)0x27);
      break;
    }
    }
    GXInvalidateTexAll();

    self->mpMaskDOF->mTex1.mTexMapID = GX_TEXMAP1;
    self->mpMaskDOF->mTex1.mpTex = buffer;
    const f32* viewport = EGG_EGG__UpdateViewport2();
    x = viewport[0];
    y = viewport[1];
    self->mpMaskDOF->draw(width, height);
    buffer->free();

    buffer = TextureBuffer::alloc(bufWidth, bufHeight, 1);
    CopyFilter filter;
    filter = lbl_80388AB8;
    buffer->setCopyFilter(filter);
    buffer->copyFromScreen(x, y, false, (GXTexFmt)0x28);

    PostEffectSimple effect;
    PostEffectBase& base = effect;
    effect.mTex1.mTexMapID = GX_TEXMAP0;
    {
      ScopedColor color(true);
      ScopedAlpha alpha(false);
      ScopedDither dither(false);
      effect.mAlphaMode = 0;
      effect.setColor(lbl_80388B44);
      effect.mBlendMode = 0;
      effect.mTex1.mpTex = source;
      base.draw(width, height);
    }
    TextureBuffer* blurBuffer = TextureBuffer::alloc(bufWidth, bufHeight, 6);
    blurBuffer->setCopyFilter(filter);
    blurBuffer->capture(x, y, false);
    self->mpBuffer = TextureBuffer::alloc(bufWidth, bufHeight, 6);
    {
      ScopedAlpha alpha(alphaUpdate);
      self->mpBlur->mTex1.mpTex = blurBuffer;
      self->mpBlur->mTex1.mTexMapID = GX_TEXMAP0;
      self->mpBlur->draw(width, height);
      drawBlend(effect, buffer, self, width, height);
    }
    blurBuffer->free();
    buffer->free();
    self->mpBuffer->capture(x, y, false);
    break;
  }
  case 2: {
    ScopedColor color(true);
    ScopedAlpha alpha(false);
    ScopedDither dither(false);
    PostEffectBase::setProjection(*screen);
    DrawGX_setMatChannels(1);
    DrawGX_setMatTexGen(1);
    DrawGX_setMatIndirect();
    GXSetNumTevStages(1);
    DrawGX_setMatTev(0, 1);
    DrawGX_setMatPE(0, 0);
    fn_802201CC(self);
    self->mpBuffer->load(0);
    f32 mtx[3][4];
    PSMTXScale(mtx, screen->getWidth(), screen->getHeight(), 1.0f);
    DrawGX_setVtxState(11);
    drawWhite(16, mtx);
    break;
  }
  }
}

void fn_8021FB48(DrawPathDOF* self, u16 step) {
  const Screen* screen = spScreen__Q23EGG15GlobalDrawState;
  const f32* efb = GetDataEfb__Q23EGG6ScreenCFv(screen);
  switch (step) {
  case 0: {
    self->mpBlur->mTex1.mpTex = EGG_EGG__GlobalScreenCapture_Take(3, 0, self);
    self->mpBlur->mTex1.mTexMapID = GX_TEXMAP0;
    if (self->mFlags & 0x10) {
      StateGX_setPixelFmt(0, 0);
    }
    ScopedColor color(true);
    ScopedAlpha alpha(false);
    ScopedDither dither(false);
    PostEffectBase::setProjection(*screen);
    const f32* viewport = EGG_EGG__UpdateViewport2();
    int divisor = (self->mFlags & 4) ? 4 : 2;
    u16 width = screen->getWidth() / divisor;
    u16 height = screen->getHeight() / divisor;
    self->mpBlur->draw(width, height);
    u16 bufWidth = efb[2] / divisor;
    u16 bufHeight = efb[3] / divisor;
    self->mpBuffer = TextureBuffer::alloc(bufWidth, bufHeight, 6);
    copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt(self->mpBuffer, viewport[0], viewport[1], false, -1);
    StateGX_setPixelFmt(lbl_80386F4C, lbl_80386F50);
    break;
  }
  case 2: {
    ScopedColor color(true);
    ScopedAlpha alpha(false);
    ScopedDither dither(true);
    Screen view(*screen);
    view.setOffset(nw4r::math::VEC2(0.0f, 0.0f));
    view.setScale(nw4r::math::VEC3(1.0f, 1.0f, 1.0f));
    view.setFlag(Screen::FLAG_40);
    view.SetProjectionGX();
    DrawGX_setMatChannels(1);
    DrawGX_setMatTexGen(1);
    DrawGX_setMatIndirect();
    GXSetNumTevStages(1);
    DrawGX_setMatTev(0, 1);
    GXSetTevAlphaIn(0, 7, 7, 7, 5);
    DrawGX_setMatPE(2, 0);
    DrawGX_setVtxState(7);
    self->mpBuffer->load(0);

    int num = 1;
    for (int i = 0; i < 2; i++) {
      f32 ranges[2] = {-self->mFocusRange, self->mFocusRange};
      u8 blurAlpha = self->mBlurAlpha[i];
    f32 offset = 0.0f;
      for (int j = 0; j < num; j++) {
        u8 layerAlpha = (f32)num * blurAlpha / (f32)num;
        f32 distance = self->mFocus + ranges[i] / 2.0f + offset * ranges[i] / 2.0f;
        if (layerAlpha != 0 && ((i == 0 && distance >= screen->getNear()) || (i == 1 && distance <= screen->getFar()))) {
          if (i == 0) {
            GXSetZMode(1, 6, 0);
          } else {
            fn_802201CC(self);
            GXSetZMode(1, 3, 0);
          }
          f32 mtx[3][4];
          s32 type = screen->getProjType();
          f32 width = screen->getViewSize(type, screen->getWidth(), distance);
          f32 height = screen->getViewSize(type, screen->getHeight(), distance);
          PSMTXScale(mtx, width, height, 1.0f);
          PSMTXTransApply(mtx, mtx, 0.0f, 0.0f, -distance);
          GXSetZCompLoc((self->mFlags >> 8) & 1);
          GXColor layerColor = {0xff, 0xff, 0xff, layerAlpha};
          DrawGX_drawDL_8021C058(13, mtx, layerColor);
        }
      }
    }
    break;
  }
  }
}

void* __dt__Q23EGG6ScreenFv(void* self, int flags) {
  if (self != nullptr && flags > 0) {
    ::operator delete(self);
  }
  return self;
}

void* __dt__Q23EGG7FrustumFv(void* self, int flags) {
  if (self != nullptr && flags > 0) {
    ::operator delete(self);
  }
  return self;
}

void fn_802201CC(DrawPathDOF* self) {
  if ((self->mFlags & 2) && 0.0f != self->mIndTexStrengthX * self->mIndTexStrengthY) {
    const Screen* screen = spScreen__Q23EGG15GlobalDrawState;
    GXLoadTexObj(&self->mIndTexObj, 1);
    f32 mtx[3][4];
    PSMTXScale(mtx, self->mIndTexScaleX, self->mIndTexScaleY, 1.0f);
    mtx[0][3] = self->mIndTexOffsetX;
    mtx[1][3] = self->mIndTexOffsetY;
    f32 scaleX = (f32)self->mpBuffer->mWidth / screen->getWidth();
    f32 scaleY = (f32)self->mpBuffer->mHeight / screen->getHeight();
    f32 indMtx[2][3] = {0};
    indMtx[0][0] = self->mIndTexStrengthX * scaleX;
    indMtx[1][1] = self->mIndTexStrengthY * scaleY;
    GXLoadTexMtxImm(mtx, 0x21, 1);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
    GXSetTexCoordGen2(1, 1, 4, 0x21, 0, 0x7d);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(0, 1, 1);
    GXSetIndTexCoordScale(0, 0, 0);
    GXSetIndTexMtx(1, indMtx, -6);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevIndWarp(0, 0, 1, 0, 1);
    GXSetTevColorIn(0, 15, 8, 10, 15);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
  }
}

const char* DrawPathDOF_getBinaryType(const DrawPathDOF* self) { return lbl_80257690 + 5; }

void DrawPathDOF_setBinaryImpl(DrawPathDOF* self, const DOFBin& bin) {
  if (bin.mHeader.mVersion != 0) {
    return;
  }
  self->mFlags = 0;
  if (bin.mFlags & 2) self->mFlags = self->mFlags | 2;
  else self->mFlags = 0;
  if (bin.mFlags & 1) self->mFlags = self->mFlags | 1;
  else self->mFlags = self->mFlags & ~1;
  if (bin.mFlags & 4) self->mFlags = self->mFlags | 4;
  else self->mFlags = self->mFlags & ~4;
  const u32* drawModes = lbl_80257678;
  self->mBlurAlpha[0] = bin.mBlurAlpha0;
  self->mBlurAlpha[1] = bin.mBlurAlpha1;
  self->mDrawMode = drawModes[bin.mDrawMode];
  self->mBlurNum = bin.mBlurNum;
  self->mCurveType = bin.mCurveType;
  self->mFocus = bin.mFocus;
  self->mFocusRange = bin.mFocusRange;
  self->unk_28 = bin.unk_20;
  self->mBlurRadius = bin.mBlurRadius;
  self->mIndTexScrollX = bin.mIndTexScrollX;
  self->mIndTexScrollY = bin.mIndTexScrollY;
  self->mIndTexStrengthX = bin.mIndTexStrengthX;
  self->mIndTexStrengthY = bin.mIndTexStrengthY;
  self->mIndTexScaleX = bin.mIndTexScaleX;
  self->mIndTexScaleY = bin.mIndTexScaleY;
}

void DrawPathDOF_getBinaryImpl(const DrawPathDOF* self, DOFBin* bin) {
  bin->mFlags = 0;
  if (self->mFlags & 2) bin->mFlags = bin->mFlags | 2;
  if (self->mFlags & 1) bin->mFlags = bin->mFlags | 1;
  if (self->mFlags & 4) bin->mFlags = bin->mFlags | 4;
  bin->mBlurAlpha0 = self->mBlurAlpha[0];
  bin->mBlurAlpha1 = self->mBlurAlpha[1];
  const u8* drawModes = lbl_80388C40;
  bin->mDrawMode = drawModes[self->mDrawMode];
  bin->mBlurNum = self->mBlurNum;
  bin->mCurveType = self->mCurveType;
  bin->mFocus = self->mFocus;
  bin->mFocusRange = self->mFocusRange;
  bin->unk_20 = self->unk_28;
  bin->mBlurRadius = self->mBlurRadius;
  bin->mIndTexStrengthX = self->mIndTexStrengthX;
  bin->mIndTexStrengthY = self->mIndTexStrengthY;
  bin->mIndTexScrollX = self->mIndTexScrollX;
  bin->mIndTexScrollY = self->mIndTexScrollY;
  bin->mIndTexScaleX = self->mIndTexScaleX;
  bin->mIndTexScaleY = self->mIndTexScaleY;
}

void DrawPathDOF_doubleMount(DrawPathDOF* self, const DOFBin& a, const DOFBin& b, f32 t) {
  DOFBin bin;
  bin.mHeader = a.mHeader;
  bin.mFlags = a.mFlags;
  bin.mDrawMode = a.mDrawMode;
  bin.mBlurNum = a.mBlurNum;
  bin.mCurveType = a.mCurveType;
  bin.mBlurAlpha0 = lerp(a.mBlurAlpha0, b.mBlurAlpha0, t);
  bin.mBlurAlpha1 = lerp(a.mBlurAlpha1, b.mBlurAlpha1, t);
  bin.mFocus = lerp(a.mFocus, b.mFocus, t);
  bin.mFocusRange = lerp(a.mFocusRange, b.mFocusRange, t);
  bin.unk_20 = lerp(a.unk_20, b.unk_20, t);
  bin.mBlurRadius = lerp(a.mBlurRadius, b.mBlurRadius, t);
  bin.mIndTexStrengthX = lerp(a.mIndTexStrengthX, b.mIndTexStrengthX, t);
  bin.mIndTexStrengthY = lerp(a.mIndTexStrengthY, b.mIndTexStrengthY, t);
  bin.mIndTexScrollX = lerp(a.mIndTexScrollX, b.mIndTexScrollX, t);
  bin.mIndTexScrollY = lerp(a.mIndTexScrollY, b.mIndTexScrollY, t);
  bin.mIndTexScaleX = lerp(a.mIndTexScaleX, b.mIndTexScaleX, t);
  bin.mIndTexScaleY = lerp(a.mIndTexScaleY, b.mIndTexScaleY, t);
  reinterpret_cast<DrawPathDOFVirtual*>(self)->setBinaryImpl(bin);
}

u32 DrawPathDOF_getBinarySize() { return sizeof(DOFBin); }
u32 DrawPathDOF_getScnProcCount() { return 3; }
u32 DrawPathDOF_getVersion(const DrawPathDOF*) { return 0; }

// Entries of the tables of the second and third base class.
void* DrawPathDOF_destroy_thunk(char* self, int flags) {
  return DrawPathDOF_destroy(reinterpret_cast<DrawPathDOF*>(self - 0x8), flags);
}
void DrawPathDOF_setBinaryImpl_thunk(char* self, const DOFBin& bin) {
  DrawPathDOF_setBinaryImpl(reinterpret_cast<DrawPathDOF*>(self - 0x14), bin);
}
void DrawPathDOF_doubleMount_thunk(char* self, const DOFBin& a, const DOFBin& b, f32 t) {
  DrawPathDOF_doubleMount(reinterpret_cast<DrawPathDOF*>(self - 0x14), a, b, t);
}
void DrawPathDOF_getBinaryImpl_thunk(char* self, DOFBin* bin) {
  DrawPathDOF_getBinaryImpl(reinterpret_cast<DrawPathDOF*>(self - 0x14), bin);
}

} // extern "C"

extern "C" {
void DrawPathBase_draw_thunk();
void DrawPathBase_draw();
void DrawPathDOF_getBinaryType_thunk();
void DrawPathDOF_getVersion_thunk();

void* lbl_802A2CB0[] = {
    0,
    0,
    (void*)DrawPathDOF_destroy,
    0,
    0,
    (void*)DrawPathBase_draw_thunk,
    (void*)DrawPathDOF_destroy_thunk,
    (void*)DrawPathDOF_getScnProcCount,
    (void*)DrawPathDOF_calcImpl,
    (void*)DrawPathDOF_drawImpl,
    (void*)DrawPathBase_draw,
    0,
    0,
    (void*)DrawPathDOF_setBinaryImpl_thunk,
    (void*)DrawPathDOF_getBinaryImpl_thunk,
    (void*)DrawPathDOF_getBinaryType_thunk,
    (void*)DrawPathDOF_getBinarySize,
    (void*)DrawPathDOF_getVersion_thunk,
    (void*)DrawPathDOF_doubleMount_thunk,
    (void*)DrawPathDOF_setBinaryImpl,
    (void*)DrawPathDOF_getBinaryImpl,
    (void*)DrawPathDOF_getBinaryType,
    (void*)DrawPathDOF_getVersion,
    (void*)DrawPathDOF_doubleMount,
};
}
