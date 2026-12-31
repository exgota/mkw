#pragma legacy_struct_alignment on
#include "eggDrawPathBloom.hpp"

#include <egg/gfx/eggPostEffectBlur.hpp>
#include <nw4r/ut/utColor.hpp>

#include "eggStateGXInternal.hpp"

namespace EGG {

class PostEffectMask : public PostEffectBase {
public:
  PostEffectMask();
  virtual ~PostEffectMask() {}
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
  virtual ~PostEffectBlurSimple() {}
  virtual void setMaterialInternal();

  f32 mRadius;    // 0x28
  GXColor mColor; // 0x2c
  u8 mAlpha;      // 0x30
  u32 mTevScale;  // 0x34
  u8 mSkipStage2; // 0x38
};

class PostEffectBlurGather : public PostEffectBase {
public:
  struct BlurGatherData {
    CpuTexture* mpCapTexture; // 0x00
    GXTexMapID mTexMapId;     // 0x04
    GXColor mColor;           // 0x08
    f32 mColorScale;          // 0x0c
    u8 field_0x10;            // 0x10
  };

  PostEffectBlurGather();
  virtual ~PostEffectBlurGather() {}
  virtual void setMaterialInternal();

  u8 mNumBlurGatherData;             // 0x28
  u8 mFlags;                         // 0x29
  f32 mColorScale;                   // 0x2c
  BlurGatherData mBlurGatherData[3]; // 0x30
};

class PostEffectSimple : public PostEffectBase {
public:
  PostEffectSimple();
  virtual ~PostEffectSimple() {}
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
} __attribute__((aligned(8)));

/// The view that is being drawn.
class Screen {
public:
  u16 getWidth() const { return mWidth; }
  u16 getHeight() const { return mHeight; }

  u32 mProjType;   // 0x00
  s32 mCanvasMode; // 0x04
  f32 mWidth;      // 0x08
  f32 mHeight;     // 0x0c
};

} // namespace EGG

using namespace EGG;

extern "C" {
extern const EGG::Screen* spScreen__Q23EGG15GlobalDrawState;
extern const EGG::CopyFilter lbl_80388AB8;
extern const u32 lbl_80257658[5];
extern const char lbl_8025766C[];
extern char lbl_802A2C50[]; // the virtual tables of DrawPathBloom
extern const GXColor lbl_80388B44;

void* DrawPathBase_construct(void* self);
void __dt__Q23EGG8IScnProcFv(void* self, int flags);

EGG::TextureBuffer* EGG_EGG__GlobalScreenCapture_Take(u32 type, u32 alpha, const void* owner);
void EGG_EGG__GlobalScreenCapture_Release(u32 type, const void* owner);
void EGG_EGG__PS_GlobalScreenCapture_Take(s32 buffer, const void* owner);
void ScreenEffect_setupGX(int hide, const void* owner);
const f32* EGG_EGG__UpdateViewport2();
const f32* GetDataEfb__Q23EGG6ScreenCFv(const EGG::Screen* screen);
}

namespace {

inline void setNum(PostEffectBlur* blur, u8 idx, u8 num) { blur->mBlurData[idx].mNum = num; }
inline void setRadius(PostEffectBlur* blur, u8 idx, f32 radius) { blur->mBlurData[idx].mRadius = radius; }
inline void setIntensity(PostEffectBlur* blur, u8 idx, u8 value) {
  PostEffectBlur::BlurData& data = blur->mBlurData[idx];
  data.mColor.r = value;
  data.mColor.g = value;
  data.mColor.b = value;
  data.mColor.a = value;
}
inline u32 testFlag(const DrawPathBloom* self, u32 mask) { return self->mFlags & mask; }
inline u8 getBit(u32 flags, int bit) { return (flags >> bit) & 1; }

/// A copy filter with its padding byte.
struct FilterValue {
  FilterValue() {}
  FilterValue(const CopyFilter& filter) : mFilter(filter) {}
  FilterValue(const FilterValue& other) : mFilter(other.mFilter) {}

  CopyFilter mFilter; // 0x0
  u8 mPad;            // 0x7
};
inline void setCopyFilter(TextureBuffer* buffer, const CopyFilter& filter) {
  buffer->setCapFlag(CapTexture::CAP_FLAG_COPY_FILTER);
  buffer->mCopyFilter = filter;
}
inline void capture(TextureBuffer* buffer, u16 x, u16 y, bool isHalfSize) {
  buffer->copyFromScreen(x, y, isHalfSize, (GXTexFmt)-1);
}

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

inline void setColor(GXColor& to, const GXColor& from) {
  to.r = from.r;
  to.g = from.g;
  to.b = from.b;
  to.a = from.a;
}

/// The functions of DrawPathBloom's table that are called here.
struct DrawPathBloomVirtual {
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
  virtual void setBinaryImpl(const BloomBin& bin); // 0x4c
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

inline nw4r::ut::Color lerp(const GXColor& a, const GXColor& b, f32 t) {
  GXColor c;
  GXColor out;
  if (t < 0.0f) {
    out = a;
  } else if (t > 1.0f) {
    out = b;
  } else {
    f32 s = 1.0f - t;
    c.r = a.r * s + b.r * t;
    c.g = a.g * s + b.g * t;
    c.b = a.b * s + b.b * t;
    c.a = a.a * s + b.a * t;
    reinterpret_cast<u32&>(out) = reinterpret_cast<u32&>(c);
  }
  return out;
}

} // namespace

extern "C" {

void* __ct__Q23EGG9DrawPath4Fv(DrawPathBloom* self) {
  DrawPathBase_construct(self);
  self->mVtable = lbl_802A2C50;
  self->mScnProcVtable = lbl_802A2C50 + 0xc;
  self->mBinaryVtable = lbl_802A2C50 + 0x2c;
  self->mFlags = 0xe7;
  self->mNumSample = 8;
  self->mpBuffer = nullptr;
  struct Words {
    u32 mWords[0x25];
  };
  Words zero = {0};
  reinterpret_cast<Words&>(self->mData) = zero;
  self->mpMask = new PostEffectMask;
  self->mpBlurSimple = new PostEffectBlurSimple;
  self->mpBlur1 = new PostEffectBlur;
  self->mpBlur2 = new PostEffectBlur;
  self->mpGather = new PostEffectBlurGather;
  self->mpGather->mNumBlurGatherData = 2;
  self->mpSimple = new PostEffectSimple;
  self->mpSimple->mAlphaMode = 0;
  self->mData.mThreshold = 0.5f;
  setColor(self->mData.mThresholdColor, lbl_80388B44);
  setColor(self->mData.mTintColor, lbl_80388B44);
  self->mData.mFlags = 0x2b;
  self->mData.mBlur0.mStrength = 1.0f;
  self->mData.mBlur0.mIntensity = 0.3f;
  self->mData.mBlur1.mStrength = 2.0f;
  self->mData.mBlur1.mIntensity = 0.08f;
  self->mData.mBlur2.mStrength = 4.0f;
  self->mData.mBlur2.mIntensity = 0.04f;
  self->mData.mNumBlur2 = 2;
  self->mData.mOutput = 1;
  self->mGather[1] = 0.0f;
  self->mGather[0] = 0.0f;
  return self;
}

void* DrawPathBloom_destroy(DrawPathBloom* self, int flags) {
  if (self != nullptr) {
    self->mVtable = lbl_802A2C50;
    self->mScnProcVtable = lbl_802A2C50 + 0xc;
    self->mBinaryVtable = lbl_802A2C50 + 0x2c;
    delete self->mpMask;
    self->mpMask = nullptr;
    delete self->mpBlurSimple;
    self->mpBlurSimple = nullptr;
    delete self->mpBlur1;
    self->mpBlur1 = nullptr;
    delete self->mpBlur2;
    self->mpBlur2 = nullptr;
    delete self->mpGather;
    self->mpGather = nullptr;
    delete self->mpSimple;
    self->mpSimple = nullptr;
    if (self != nullptr) {
      __dt__Q23EGG8IScnProcFv(&self->mpDataSet, 0);
    }
    if (flags > 0) {
      ::operator delete(self);
    }
  }
  return self;
}

void DrawPathBloom_calcImpl(DrawPathBloom* self) {
  if (self->mFlags & 1) {
    self->mpMask->field_0x30 = (16.0f + 219.0f * self->mData.mThreshold) / 255.0f;
    GXColor color = self->mData.mThresholdColor;
    if (self->mData.mFlags & 0x10) {
      color.a = 0;
    }
    f32 scale = self->mNumSample / 8.0f;
    self->mpMask->setColor(color);
    f32 invScale = 1.0f / scale;
    f32 intensity = self->mData.mBlur0.mIntensity * invScale;
    intensity = intensity > 1.0f ? 1.0f : intensity;
    u8 value = 255.0f * intensity;

    self->mpBlurSimple->mAlpha = 255.0f * self->mData.mBlur0.mIntensity;
    self->mpBlurSimple->mRadius = self->mData.mBlur0.mStrength;
    self->mpBlur1->mNumBlurData = 1;
    setNum(self->mpBlur1, 0, 8.0f * scale);
    setIntensity(self->mpBlur1, 0, value);
    setRadius(self->mpBlur1, 0, self->mData.mBlur0.mStrength);

    self->mData.mBlur2.mIntensity = 0.5f * self->mData.mBlur1.mIntensity;
    self->mData.mBlur2.mStrength = 2.0f * self->mData.mBlur1.mStrength;
    self->mpBlur2->mNumBlurData = self->mData.mNumBlur2;
    for (int i = 0; i < self->mData.mNumBlur2; i++) {
      f32 blur = invScale * (&self->mData.mBlur1)[i].mIntensity;
      blur = blur > 1.0f ? 1.0f : blur;
      u8 blurValue = 255.0f * blur;
      setIntensity(self->mpBlur2, i, blurValue);
      setRadius(self->mpBlur2, i, self->mData.mBlur1.mStrength);
      setNum(self->mpBlur2, i, (i + 1) * self->mNumSample);
    }

    self->mpGather->mBlurGatherData[0].mColorScale = self->mGather[0];
    self->mpGather->mBlurGatherData[1].mColorScale = self->mGather[1];
    self->mpSimple->setColor(self->mData.mTintColor);
    self->mpSimple->mBlendMode = lbl_80257658[self->mData.mOutput];
  }
  self->mpMask->mMode = (self->mFlags >> 1) & 1;
}

void DrawPathBloom_drawImpl(DrawPathBloom* self, u16 step) {
  const Screen* screen = spScreen__Q23EGG15GlobalDrawState;
  switch (step) {
  case 0: {
    TextureBuffer* source = EGG_EGG__GlobalScreenCapture_Take(3, (self->mFlags >> 3) & 1, self);
    GXInvalidateTexAll();

    u32 isHalfBuffer = (self->mData.mFlags >> 2) & 1;
    int divisor = isHalfBuffer ? 2 : 4;
    bool isHalf = false;
    if ((self->mFlags & 4) && !isHalfBuffer) {
      isHalf = true;
    }
    u8 useBlur = getBit(self->mData.mFlags, 3);
    u32 setFormat = (self->mData.mFlags >> 5) & 1;
    if (!(lbl_80385FB0 & 2)) {
      u32 workBuffer = 0;
      if (isHalf && !testFlag(self, 8)) {
        workBuffer = 1;
      }
      EGG_EGG__PS_GlobalScreenCapture_Take(workBuffer != 0, self);
    }

    const f32* efb = GetDataEfb__Q23EGG6ScreenCFv(screen);
    u16 bufWidth = efb[2] / divisor;
    u16 bufHeight = efb[3] / divisor;
    u16 halfBufWidth = bufWidth / 2;
    u16 halfBufHeight = bufHeight / 2;
    u16 width = screen->getWidth() / divisor;
    u16 height = screen->getHeight() / divisor;
    u16 halfWidth = width / 2;
    u16 halfHeight = height / 2;

    PostEffectBase::setProjection(*screen);
    const f32* viewport = EGG_EGG__UpdateViewport2();
    u16 x = viewport[0];
    u16 y = viewport[1];

    TextureBuffer* maskBuf = TextureBuffer::alloc(bufWidth, bufHeight, (self->mFlags & 2) ? (GXTexFmt)3 : (GXTexFmt)1);
    ScopedAlpha alpha(true);
    ScopedDither dither(false);
    GXInvalidateTexAll();

    PostEffectSimple effect;
    effect.mAlphaMode = 1;
    effect.mTex1.mpTex = source;
    effect.mTex1.mTexMapID = GX_TEXMAP0;
    f32 half = 0.5f;
    if (isHalf) {
      effect.mScaleX = half;
      effect.mScaleY = half;
    }
    PostEffectBase& base = effect;
    u16 effectHeight = screen->mHeight;
    u16 effectWidth = screen->mWidth;
    base.draw(half * effectWidth, half * effectHeight);

    maskBuf->setCapFlag(8);
    FilterValue filter;
    filter.mFilter = lbl_80388AB8;
    FilterValue maskFilter = filter;
    maskBuf->mCopyFilter = maskFilter.mFilter;
    capture(maskBuf, x, y, false);

    self->mpMask->mTex1.mpTex = maskBuf;
    self->mpMask->mTex1.mTexMapID = GX_TEXMAP1;
    self->mpMask->mTex2.mpTex = (self->mFlags & 0x10) ? source : nullptr;
    self->mpMask->mTex2.mTexMapID = GX_TEXMAP0;
    self->mpMask->draw(width, height);

    TextureBuffer* buf1 = TextureBuffer::alloc(bufWidth, bufHeight, GX_TF_RGBA8);
    TextureBuffer* buf2 = TextureBuffer::alloc(bufWidth, bufHeight, GX_TF_RGBA8);
    TextureBuffer* buf3 = TextureBuffer::alloc(halfBufWidth, halfBufHeight, GX_TF_RGBA8);
    TextureBuffer* buf4 = TextureBuffer::alloc(halfBufWidth, halfBufHeight, GX_TF_RGBA8);
    if (useBlur) {
      buf1->setCapFlag(8);
      FilterValue blurFilter(lbl_80388AB8);
      buf1->mCopyFilter = blurFilter.mFilter;
      setCopyFilter(buf2, blurFilter.mFilter);
      setCopyFilter(buf3, blurFilter.mFilter);
      setCopyFilter(buf4, blurFilter.mFilter);
    }

    capture(buf1, x, y, false);
    if (setFormat) {
      StateGX_setPixelFmt(0, 0);
    }
    if (useBlur) {
      self->mpBlur1->mTex1.mpTex = buf1;
      self->mpBlur1->draw(width, height);
    } else {
      self->mpBlurSimple->mTex1.mpTex = buf1;
      self->mpBlurSimple->mSkipStage2 = 0;
      self->mpBlurSimple->mBlendMode = 0;
      self->mpBlurSimple->draw(width, height);
      if (self->mData.mFlags & 2) {
        capture(buf1, x, y, false);
        self->mpBlurSimple->mTex1.mTexMapID = GX_TEXMAP0;
        self->mpBlurSimple->mSkipStage2 = 1;
        self->mpBlurSimple->mBlendMode = 1;
        self->mpBlurSimple->draw(width, height);
      }
    }
    capture(buf2, x, y, false);

    if (self->mData.mFlags & 1) {
      capture(buf3, x, y, true);
      self->mpBlur2->mTex1.mpTex = buf3;
      self->mpBlur2->mTex1.mTexMapID = GX_TEXMAP0;
      self->mpBlur2->draw(halfWidth, halfHeight);
      capture(buf4, x, y, false);
      if (self->mFlags & 0x100) {
        self->mpBlur2->mTex1.mpTex = buf4;
        self->mpBlur2->mTex1.mTexMapID = GX_TEXMAP0;
        self->mpBlur2->draw(halfWidth, halfHeight);
        capture(buf4, x, y, false);
      }
    }

    self->mpBuffer = TextureBuffer::alloc(bufWidth, bufHeight, GX_TF_RGBA8);
    if (self->mFlags & 0x10) {
      source = maskBuf;
    }
    self->mpGather->mTex1.mpTex = source;
    self->mpGather->mTex1.mTexMapID = GX_TEXMAP2;
    self->mpGather->mBlurGatherData[0].mpCapTexture = buf2;
    self->mpGather->mBlurGatherData[0].mTexMapId = GX_TEXMAP0;
    self->mpGather->mBlurGatherData[1].mpCapTexture = buf4;
    self->mpGather->mBlurGatherData[1].mTexMapId = GX_TEXMAP1;
    self->mpGather->mNumBlurGatherData = (self->mData.mFlags & 1) + 1;
    self->mpGather->draw(width, height);

    setCopyFilter(self->mpBuffer, filter.mFilter);
    nw4r::ut::Color clear(0u);
    self->mpBuffer->setCapFlag(1);
    self->mpBuffer->setCapFlag(2);
    self->mpBuffer->mClearColor = clear.mChannels;
    capture(self->mpBuffer, x, y, false);
    if (setFormat) {
      StateGX_setPixelFmt(lbl_80386F4C, lbl_80386F50);
    }
    maskBuf->free();
    buf1->free();
    buf2->free();
    buf3->free();
    buf4->free();
    break;
  }
  case 1:
    ScreenEffect_setupGX(0, self);
    EGG_EGG__GlobalScreenCapture_Release(3, self);
    break;
  case 2: {
    ScopedColor color(true);
    ScopedAlpha alpha(false);
    ScopedDither dither(true);
    PostEffectBase::setProjection(*screen);
    self->mpSimple->mTex1.mpTex = self->mpBuffer;
    u16 height = screen->mHeight;
    u16 width = screen->mWidth;
    self->mpSimple->draw(width, height);
    self->mpBuffer->free();
    self->mpBuffer = nullptr;
    break;
  }
  }
}


const void* DrawPathBloom_getBinaryType(DrawPathBloom*) { return lbl_8025766C + 5; }

void DrawPathBloom_setBinaryImpl(DrawPathBloom* self, const BloomBin& bin) {
  switch (bin.mHeader.mVersion) {
  case 0:
    self->mData = bin.mData;
    self->mGather[0] = bin.mGather[0];
    self->mGather[1] = bin.mGather[1];
    self->mGather[1] = 0.0f;
    self->mGather[0] = 0.0f;
    self->mData.mFlags |= 0x20;
    break;
  case 1:
    self->mData = bin.mData;
    self->mGather[0] = bin.mGather[0];
    self->mGather[1] = bin.mGather[1];
    self->mData.mFlags |= 0x20;
    break;
  }
}

void DrawPathBloom_getBinaryImpl(const DrawPathBloom* self, BloomBin* bin) {
  bin->mData = self->mData;
  bin->mGather[0] = self->mGather[0];
  bin->mGather[1] = self->mGather[1];
}

void DrawPathBloom_doubleMount(DrawPathBloom* self, const BloomBin& a, const BloomBin& b, f32 t) {
  BloomBin bin;
  bin.mHeader = a.mHeader;
  bin.mData.mFlags = a.mData.mFlags;
  bin.mData.unk_0E = a.mData.unk_0E;
  bin.mData.mOutput = a.mData.mOutput;
  bin.mData.mNumBlur2 = a.mData.mNumBlur2;
  bin.mData.mThreshold = lerp(a.mData.mThreshold, b.mData.mThreshold, t);
  (nw4r::ut::Color&)bin.mData.mThresholdColor = lerp(a.mData.mThresholdColor, b.mData.mThresholdColor, t);
  (nw4r::ut::Color&)bin.mData.mTintColor = lerp(a.mData.mTintColor, b.mData.mTintColor, t);
  bin.mData.mBlur0.mStrength = lerp(a.mData.mBlur0.mStrength, b.mData.mBlur0.mStrength, t);
  bin.mData.mBlur0.mIntensity = lerp(a.mData.mBlur0.mIntensity, b.mData.mBlur0.mIntensity, t);
  bin.mData.mBlur1.mStrength = lerp(a.mData.mBlur1.mStrength, b.mData.mBlur1.mStrength, t);
  bin.mData.mBlur1.mIntensity = lerp(a.mData.mBlur1.mIntensity, b.mData.mBlur1.mIntensity, t);
  bin.mData.mBlur2.mStrength = lerp(a.mData.mBlur2.mStrength, b.mData.mBlur2.mStrength, t);
  bin.mData.mBlur2.mIntensity = lerp(a.mData.mBlur2.mIntensity, b.mData.mBlur2.mIntensity, t);
  bin.mGather[0] = lerp(a.mGather[0], b.mGather[0], t);
  bin.mGather[1] = lerp(a.mGather[1], b.mGather[1], t);
  reinterpret_cast<DrawPathBloomVirtual*>(self)->setBinaryImpl(bin);
}


u32 DrawPathBloom_getBinarySize(DrawPathBloom*) { return sizeof(BloomBin); }
u32 DrawPathBloom_getScnProcCount(DrawPathBloom*) { return 3; }
u32 DrawPathBloom_getVersion(DrawPathBloom*) { return 1; }
// The binary and scene interfaces are bases at 0x14 and 0x08.
#pragma dont_inline on
void* DrawPathBloom_destroy_thunk(char* base, int flags) {
  return DrawPathBloom_destroy((DrawPathBloom*)(base - 0x8), flags);
}

void DrawPathBloom_setBinaryImpl_thunk(char* base, const BloomBin& bin) {
  DrawPathBloom_setBinaryImpl((DrawPathBloom*)(base - 0x14), bin);
}

void DrawPathBloom_doubleMount_thunk(char* base, const BloomBin& a, const BloomBin& b, f32 t) {
  DrawPathBloom_doubleMount((DrawPathBloom*)(base - 0x14), a, b, t);
}

void DrawPathBloom_getBinaryImpl_thunk(char* base, BloomBin* bin) {
  DrawPathBloom_getBinaryImpl((DrawPathBloom*)(base - 0x14), bin);
}

const void* DrawPathBloom_getBinaryType_thunk(char* base) {
  return DrawPathBloom_getBinaryType((DrawPathBloom*)(base - 0x14));
}

u32 DrawPathBloom_getVersion_thunk(char* base) { return DrawPathBloom_getVersion((DrawPathBloom*)(base - 0x14)); }
#pragma dont_inline reset

} // extern "C"
