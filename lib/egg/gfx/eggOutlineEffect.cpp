#pragma legacy_struct_alignment on
#include <egg/gfx/eggOutlineEffect.hpp>
#include <rvl/gx/gxTev.h>
#include <rvl/gx/gxTexture.h>

namespace EGG {

class Screen {
public:
  u32 mProjType;       // 0x00
  s32 mCanvasMode;     // 0x04
  f32 mWidth;          // 0x08
  f32 mHeight;         // 0x0c
  u8 _10[0x68 - 0x10]; // 0x10
};

} // namespace EGG

extern "C" {
struct StateGXCache {
  u8 _00[0xc];
  u8 colorUpdate; // 0x0c
  u8 alphaUpdate; // 0x0d
  u8 dither;      // 0x0e
};
struct ScreenEfb {
  f32 x;
  f32 y;
  f32 width;
  f32 height;
};

extern StateGXCache lbl_80384520;
extern EGG::Screen lbl_80384418;
extern const EGG::CopyFilter lbl_80388AB8;
extern const GXColor lbl_80388B44;

void GXInvalidateTexAll();
void GXSetColorUpdate(u8);
void GXSetAlphaUpdate(u8);
void GXSetDither(u8);
const ScreenEfb* GetDataEfb__Q23EGG6ScreenCFv(const EGG::Screen*);
void DrawGX_beginDrawScreen(int, int, int);
void DrawGX_setBlendMode(int);
void DrawGX_drawDL_8021C058(int, const Mtx, GXColor);
}

namespace EGG {

static inline void loadCpuTex(CpuTexture* tex, GXTexMapID id) {
  // The texture object is aligned to 8 bytes on the stack.
  union {
    GXTexObj obj;
    s64 align;
  };
  tex->getTexObj(&obj);
  GXLoadTexObj(&obj, id);
}

static inline u8 setColorUpdate(u8 enable) {
  u8 old = lbl_80384520.colorUpdate;
  GXSetColorUpdate(enable);
  lbl_80384520.colorUpdate = enable;
  return old;
}

static inline u8 setAlphaUpdate(u8 enable) {
  u8 old = lbl_80384520.alphaUpdate;
  GXSetAlphaUpdate(enable);
  lbl_80384520.alphaUpdate = enable;
  return old;
}

static inline u8 setDither(u8 enable) {
  u8 old = lbl_80384520.dither;
  GXSetDither(enable);
  lbl_80384520.dither = enable;
  return old;
}

struct ScopedColor {
  ScopedColor(u8 enable) { old = setColorUpdate(enable); }
  ~ScopedColor() { setColorUpdate(old); }
  u8 old;
};

struct ScopedAlpha {
  ScopedAlpha(u8 enable) { old = setAlphaUpdate(enable); }
  ~ScopedAlpha() { setAlphaUpdate(old); }
  u8 old;
};

struct ScopedDither {
  ScopedDither(u8 enable) { old = setDither(enable); }
  ~ScopedDither() { setDither(old); }
  u8 old;
};

OutlineEffect::OutlineEffect()
    : unk_08(3),
      unk_09(0),
      unk_0C(0),
      unk_14(1.0f),
      unk_18(1.0f),
      unk_1C(0.5f),
      unk_20(1.0f),
      unk_24(0.5f),
      unk_28(0.0f),
      mColor((GXColor){0x00, 0x00, 0x00, 0xFF}),
      mBuffer(nullptr) {
  mOutline = new PostEffectOutline();
  mBlur = new PostEffectBlur();
  mBlur->mBlendMode = 2;
  mBlur->mBlurData[0].mNum = 4;
  GXColor blurColor = {0x80, 0x80, 0x80, 0x80};
  mBlur->mBlurData[0].mColor = blurColor;
  mBlur->mBlurData[0].mRadius = unk_20;
}

OutlineEffect::~OutlineEffect() {
  delete mOutline;
  delete mBlur;
}

void OutlineEffect::setupDraw() {
  if (mFlags & 1) {
    GXInvalidateTexAll();
    PostEffectBase::setProjection(lbl_80384418);
    const ScreenEfb& efb = *GetDataEfb__Q23EGG6ScreenCFv(&lbl_80384418);
    u16 x2 = efb.width * unk_14;
    u16 y2 = efb.height * unk_14;
    u16 screenWidth = lbl_80384418.mWidth;
    u16 screenHeight = lbl_80384418.mHeight;
    f32 sizeX = unk_14 * screenWidth;
    f32 sizeY = unk_14 * screenHeight;
    u16 x1 = efb.x;
    u16 y1 = efb.y;
    f32 bufferScale = 1.0f;
    f32 scale = unk_18 / unk_14;
    GXTexFmt format = GX_TF_RGBA8;

    ScopedColor color(true);
    ScopedAlpha alpha(false);
    ScopedDither dither(false);

    TextureBuffer* screenBuffer = nullptr;
    if (unk_08 & FLAG_KEEP_SCREEN) {
      screenBuffer = TextureBuffer::alloc(x2, y2, format);
      screenBuffer->copyFromScreen(x1, y1, false, GX_TF_RGBA8);
    }

    TextureBuffer* depthBuffer = TextureBuffer::alloc(efb.width, efb.height, (GXTexFmt)3);
    depthBuffer->mMinFilter = 0;
    depthBuffer->mMagFilter = 0;
    depthBuffer->copyFromScreen(x1, y1, false, (GXTexFmt)0x13);

    mOutline->unk_28 = unk_0C;
    mOutline->unk_40 = scale;
    mOutline->unk_34 = 20.0f * unk_24;
    mOutline->unk_38.x = 10.0f * -unk_28;
    mOutline->mTex1.mpTex = depthBuffer;
    mOutline->mTex1.mTexMapID = GX_TEXMAP0;
    mOutline->draw(sizeX, sizeY);

    if (unk_08 & FLAG_BLUR) {
      TextureBuffer* blurBuffer = TextureBuffer::alloc(x2, y2, format);
      blurBuffer->setCapFlag(CapTexture::CAP_FLAG_COPY_FILTER);
      blurBuffer->mCopyFilter = lbl_80388AB8;
      blurBuffer->copyFromScreen(x1, y1, false, GX_TF_RGBA8);
      u8 val = 255.0f * unk_1C;
      GXColor clr = {val, val, val, val};
      mBlur->mBlurData[0].mColor = clr;
      mBlur->mBlurData[0].mRadius = unk_20;
      mBlur->mTex1.mpTex = blurBuffer;
      mBlur->mTex1.mTexMapID = GX_TEXMAP1;
      mBlur->draw(sizeX * bufferScale, sizeY * bufferScale);
      blurBuffer->free();
    }

    TextureBuffer* buffer = TextureBuffer::alloc(x2 * bufferScale, y2 * bufferScale, (GXTexFmt)1);
    mBuffer = buffer;
    buffer->setCapFlag(CapTexture::CAP_FLAG_COPY_FILTER);
    buffer->mCopyFilter = lbl_80388AB8;
    mBuffer->copyFromScreen(x1, y1, false, (GXTexFmt)0x28);
    depthBuffer->free();

    if (unk_08 & FLAG_KEEP_SCREEN) {
      Mtx mtx;
      PSMTXScale(mtx, sizeX, sizeY, 1.0f);
      loadCpuTex(screenBuffer, GX_TEXMAP0);
      DrawGX_beginDrawScreen(1, 1, 0);
      DrawGX_setBlendMode(12);
      DrawGX_drawDL_8021C058(16, mtx, lbl_80388B44);
      screenBuffer->free();
    }
  }
}

void OutlineEffect::draw() {
  if (mFlags & 1) {
    GXInvalidateTexAll();
    PostEffectBase::setProjection(lbl_80384418);
    Mtx mtx;
    u16 height = lbl_80384418.mHeight;
    u16 width = lbl_80384418.mWidth;
    PSMTXScale(mtx, width, height, 1.0f);
    loadCpuTex(mBuffer, GX_TEXMAP0);
    DrawGX_beginDrawScreen(1, 1, 1);
    GXSetTevKColor(GX_TEV_REG_ID_0, mColor);
    GXSetTevKColorSel(GX_TEV_STAGE_ID_0, 12);
    GXSetTevKAlphaSel(GX_TEV_STAGE_ID_0, 28);
    GXSetTevColorIn(GX_TEV_STAGE_ID_0, 15, 15, 15, 14);
    GXSetTevAlphaIn(GX_TEV_STAGE_ID_0, 7, 6, 4, 7);
    GXSetAlphaCompare(7, 0, 0, 4, unk_09);
    int blendMode = 0;
    if (unk_08 & FLAG_4) {
      blendMode = 12;
    }
    DrawGX_setBlendMode(blendMode);
    DrawGX_drawDL_8021C058(16, mtx, lbl_80388B44);
  }
  if (mBuffer != nullptr) {
    mBuffer->free();
    mBuffer = nullptr;
  }
}

} // namespace EGG
