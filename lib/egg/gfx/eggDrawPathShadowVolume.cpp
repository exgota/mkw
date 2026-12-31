#pragma legacy_struct_alignment on
#include <egg/core/eggTextureBuffer.hpp>
#include <egg/gfx/eggPostEffectBase.hpp>
#include <rvl/gx/gxBump.h>
#include <rvl/gx/gxPixel.h>
#include <rvl/gx/gxTev.h>
#include <rvl/gx/gxTexture.h>

/// A color that is set and copied as one word.
union ColorWord {
  ColorWord() {}

  /// Black with an alpha.
  ColorWord(u8 alpha) {
    word = 0;
    channels.a = alpha;
  }

  GXColor channels;
  u32 word;
};

namespace nw4r {
namespace g3d {
namespace G3DState {
void LoadFog(int fogId);
}
} // namespace g3d
} // namespace nw4r

namespace EGG {

class Screen {
public:
  u32 mProjType;       // 0x00
  s32 mCanvasMode;     // 0x04
  f32 mWidth;          // 0x08
  f32 mHeight;         // 0x0c
  u8 _10[0x68 - 0x10]; // 0x10
};

class GlobalDrawState {
public:
  static const Screen* spScreen;
  static u32 sDrawFlag;
};

class PostEffectSimple : public PostEffectBase {
public:
  PostEffectSimple();
  virtual void setMaterialInternal();

  GXColor mColor; // 0x28
  f32 mIntensity; // 0x2c
  u32 mTevScale;  // 0x30
  s32 mAlphaMode; // 0x34
};

/// Fields of EGG::DrawPathShadowVolume. Its functions keep their C names for now.
struct DrawPathShadowVolume {
  enum Flag {
    FLAG_HALF_SIZE = 0x01,
    FLAG_02 = 0x02,
    FLAG_FILL_ALPHA = 0x04,
    FLAG_10 = 0x10,
    FLAG_20 = 0x20,
  };

  u32 unk_00;                  // 0x00
  void* mVtable;               // 0x04
  u32 unk_08;                  // 0x08
  u32 unk_0C;                  // 0x0c
  void* mScnProcVtable;        // 0x10
  u16 mFlags;                  // 0x14
  u8 mAlpha;                   // 0x16
  TextureBuffer* mColorBuffer; // 0x18
  TextureBuffer* mDepthBuffer; // 0x1c
  GXColor mColor;              // 0x20
  int mBlendType;              // 0x24
  u32 mSavedDrawFlag;          // 0x28
  s16 mFogId;                  // 0x2c
  u8 unk_2E;                   // 0x2e
};

} // namespace EGG

extern "C" {
struct StateGXCache {
  u8 _00[0xc];
  u8 colorUpdate; // 0x0c
  u8 alphaUpdate; // 0x0d
};
struct ScreenEfb {
  f32 x;
  f32 y;
  f32 width;
  f32 height;
};

extern const int lbl_802576A0[6];
extern EGG::Screen lbl_80384418;
extern StateGXCache lbl_80384520;
u16 lbl_80385F80 = 1 | 2 | 4;
extern int lbl_80386F4C;
extern GXColor lbl_80386F5C;

void __dt__Q23EGG8IScnProcFv(void*, int);

// The arguments are u16 here, but the symbol has the name of a function with int arguments.
void copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt(EGG::CapTexture* self, u16 x, u16 y, bool isHalfSize,
                                                      GXTexFmt format);
void GXInvalidateTexAll();
void GXSetColorUpdate(u8);
void GXSetAlphaUpdate(u8);
const ScreenEfb* GetDataEfb__Q23EGG6ScreenCFv(const EGG::Screen*);
void FillBufferGX__Q23EGG6ScreenCFUlQ34nw4r2ut5ColorUl(const EGG::Screen*, u32 flags, GXColor color, u32);
void fn_8021A6DC(u8 value);
void fn_8021AA88(bool lu, GXColor color, int blendMode, bool b4);
int DrawGX_getDefaultTexMap();
void DrawGX_beginDrawScreen(bool flip, int useTex, bool vtxAlpha);
void DrawGX_setZMode(int);
void DrawGX_setBlendMode(int);
void DrawGX_drawDL_8021BFF0(int dl, const Mtx mtx);
void DrawGX_drawDL_8021C058(int dl, const Mtx mtx, ColorWord color);
}

extern "C" {
// The color of a new object, which the constructor in eggDrawPath1Ctor.cpp reads byte by byte.
extern const u8 lbl_80388CB8 = 0x00;
extern const u8 lbl_80388CB9 = 0x00;
extern const u8 lbl_80388CBA = 0x00;
extern const u8 lbl_80388CBB = 0xFF;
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

static inline void capture(EGG::CapTexture* tex, const ScreenEfb& efb, bool isHalfSize, GXTexFmt format) {
  copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt(tex, efb.x, efb.y, isHalfSize, format);
}

static inline void loadTexture(const EGG::CpuTexture* tex, int id) {
  // The texture object is aligned to 8 bytes on the stack.
  union {
    GXTexObj obj;
    s64 align;
  };
  tex->getTexObj(&obj);
  GXLoadTexObj(&obj, id);
}

static inline void drawEffect(EGG::PostEffectBase& effect, u16 width, u16 height) {
  effect.draw(width, height);
}

static inline void setScreenScale(Mtx mtx, u16 width, u16 height) {
  PSMTXScale(mtx, width, height, 1.0f);
}

static inline void freeBuffer(EGG::TextureBuffer*& buffer) {
  if (buffer != nullptr) {
    buffer->free();
    buffer = nullptr;
  }
}

extern "C" {

void DrawPathShadowVolume_drawImpl(EGG::DrawPathShadowVolume* self, u16 step) {
  const EGG::Screen* screen = EGG::GlobalDrawState::spScreen;
  const ScreenEfb* efb = GetDataEfb__Q23EGG6ScreenCFv(screen);
  bool isHalf;
  bool b4;
  bool isAlpha = lbl_80386F4C == 1;

  switch (step) {
  case 0:
    self->mSavedDrawFlag = EGG::GlobalDrawState::sDrawFlag;
    if (isAlpha) {
      if (!(self->mFlags & EGG::DrawPathShadowVolume::FLAG_02)) {
        EGG::GlobalDrawState::sDrawFlag &= ~2;
      }
      if (self->mFlags & EGG::DrawPathShadowVolume::FLAG_FILL_ALPHA) {
        FillBufferGX__Q23EGG6ScreenCFUlQ34nw4r2ut5ColorUl(screen, 2, lbl_80386F5C, 0);
      }
    }
    break;
  case 1:
    if (isAlpha) {
      if (self->mFlags & EGG::DrawPathShadowVolume::FLAG_02) {
        self->mColorBuffer = EGG::TextureBuffer::alloc(efb->width, efb->height, (GXTexFmt)1);
        self->mColorBuffer->setCapFlag(2);
        self->mColorBuffer->mClearColor = lbl_80386F5C;
        capture(self->mColorBuffer, *efb, false, (GXTexFmt)0x27);
      }
    } else {
      self->mColorBuffer = EGG::TextureBuffer::alloc(efb->width, efb->height, GX_TF_RGBA8);
      self->mColorBuffer->setCapFlag(1);
      self->mColorBuffer->mClearColor = lbl_80386F5C;
      capture(self->mColorBuffer, *efb, false, (GXTexFmt)-1);
    }
    if (self->mColorBuffer != nullptr) {
      self->mColorBuffer->clearCapFlag(EGG::CapTexture::CAP_FLAG_10);
    }
    if (0 <= self->mFogId && self->mFogId < 32) {
      self->mDepthBuffer = EGG::TextureBuffer::alloc(efb->width, efb->height, GX_TF_RGBA8);
      capture(self->mDepthBuffer, *efb, false, (GXTexFmt)0x16);
      self->mDepthBuffer->mMinFilter = 0;
      self->mDepthBuffer->mMagFilter = 0;
    }
    EGG::GlobalDrawState::sDrawFlag &= ~1;
    EGG::GlobalDrawState::sDrawFlag |= 2;
    fn_8021A6DC(self->unk_2E);
    break;
  case 2:
    EGG::GlobalDrawState::sDrawFlag = self->mSavedDrawFlag;
    if (!(self->mFlags & EGG::DrawPathShadowVolume::FLAG_10)) {
      GXSetColorUpdate(true);
      lbl_80384520.colorUpdate = true;
      GXSetAlphaUpdate(false);
      lbl_80384520.alphaUpdate = false;

      Mtx mtx;
      setScreenScale(mtx, screen->mWidth, screen->mHeight);

      if (self->mBlendType != 3) {
        b4 = false;
        isHalf = self->mFlags & EGG::DrawPathShadowVolume::FLAG_HALF_SIZE;
        if ((lbl_80385F80 & 4) && isHalf) {
          b4 = true;
        }
        bool isFull = !isHalf;
        EGG::TextureBuffer* buffer =
            EGG::TextureBuffer::alloc(isFull ? efb->width : efb->width / 2.0f,
                                      isFull ? efb->height : efb->height / 2.0f, (GXTexFmt)1);
        if (!(lbl_80385F80 & 8)) {
          if (isAlpha) {
            if (!(self->mFlags & EGG::DrawPathShadowVolume::FLAG_02)) {
              buffer->mClearColor = ColorWord(self->mAlpha).channels;
              buffer->setCapFlag(2);
            }
            capture(buffer, *efb, isHalf, (GXTexFmt)0x27);
          } else {
            capture(buffer, *efb, isHalf, (GXTexFmt)0x28);
          }
          GXInvalidateTexAll();
        }

        EGG::PostEffectBase::setProjection(*screen);
        EGG::PostEffectSimple effect;
        if (isAlpha) {
          if (self->mFlags & EGG::DrawPathShadowVolume::FLAG_02) {
            ScopedColor color(false);
            ScopedAlpha alpha(true);
            effect.mTex1.mpTex = self->mColorBuffer;
            effect.mTex1.mTexMapID = (GXTexMapID)0;
            drawEffect(effect, screen->mWidth, screen->mHeight);
          }
        } else if (!(self->mFlags & EGG::DrawPathShadowVolume::FLAG_20)) {
          effect.mTex1.mpTex = self->mColorBuffer;
          drawEffect(effect, lbl_80384418.mWidth, lbl_80384418.mHeight);
        }

        loadTexture(buffer, DrawGX_getDefaultTexMap());
        fn_8021AA88(true, self->mColor, lbl_802576A0[self->mBlendType], b4);
        if (lbl_80385F80 & 1) {
          GXSetAlphaCompare(4, 0, 0, 7, 0);
        }
        if (self->mDepthBuffer != nullptr) {
          nw4r::g3d::G3DState::LoadFog(self->mFogId);
          loadTexture(self->mDepthBuffer, 1);
          GXSetNumTevStages(2);
          GXSetTevDirect(1);
          GXSetTevSwapMode(1, 0, 0);
          GXSetTevOrder(1, 0, 1, 0xff);
          GXSetTevColorIn((GXTevStageID)1, 15, 15, 15, 0);
          GXSetTevColorOp((GXTevStageID)1, 0, 0, 0, 1, 0);
          GXSetTevAlphaIn((GXTevStageID)1, 7, 7, 7, 0);
          GXSetTevAlphaOp((GXTevStageID)1, 0, 0, 0, 1, 0);
          DrawGX_setZMode(0);
          GXSetZTexture(2, 0x16, 0);
          GXSetZCompLoc(0);
          DrawGX_drawDL_8021BFF0(16, mtx);
          GXSetZTexture(0, 0x16, 0);
          GXSetZCompLoc(1);
        } else {
          DrawGX_drawDL_8021BFF0(16, mtx);
        }
        buffer->free();
      } else {
        EGG::PostEffectBase::setProjection(*screen);
        ColorWord color;
        color.channels = self->mColor;
        if (!(self->mFlags & EGG::DrawPathShadowVolume::FLAG_02)) {
          color.channels.a = self->mAlpha;
        }
        ScopedAlpha alpha(true);
        DrawGX_beginDrawScreen(true, 0, false);
        int blend = 11;
        if (lbl_80386F5C.a == 0) {
          blend = 10;
        }
        DrawGX_setBlendMode(blend);
        GXSetDstAlpha(1, self->mAlpha);
        DrawGX_drawDL_8021C058(17, mtx, color);
        GXSetDstAlpha(0, self->mAlpha);
      }

      freeBuffer(self->mColorBuffer);
      freeBuffer(self->mDepthBuffer);
    }
    break;
  }
}

int DrawPathShadowVolume_getScnProcCount() { return 3; }

__declspec(noinline) void* DrawPathShadowVolume_destroy(void* self, int flags) {
  if (self != nullptr) {
    if (self != nullptr) {
      __dt__Q23EGG8IScnProcFv((char*)self + 8, 0);
    }
    if (flags > 0) {
      ::operator delete(self);
    }
  }
  return self;
}

void DrawPathShadowVolume_destroy_thunk(void* self, int flags) {
  DrawPathShadowVolume_destroy((char*)self - 8, flags);
}
}
