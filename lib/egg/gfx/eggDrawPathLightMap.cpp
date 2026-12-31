// EGG::DrawPathLightMap, adapted from the CC0 ss egg/gfx/eggDrawPathLightMap.cpp.
#pragma legacy_struct_alignment on
#include <egg/core/eggTextureBuffer.hpp>
#include <egg/gfx/eggPostEffectBase.hpp>
#include <rvl/gx/gxBump.h>
#include <rvl/gx/gxPixel.h>
#include <rvl/gx/gxTexture.h>

/// A color that is set and copied as one word.
union ColorWord {
  ColorWord() {}
  ColorWord(u32 w) { word = w; }

  GXColor channels;
  u32 word;
};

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

/// Fields of EGG::DrawPathLightMap. Its functions keep their C names for now.
struct DrawPathLightMap {
  enum Flag {
    FLAG_COPY_SCREEN = 0x01,
    FLAG_DEPTH = 0x02,
    FLAG_DEPTH_UPDATE = 0x04,
  };

  u8 mPathFlags;                // 0x00
  void* mVtable;                // 0x04
  u32 unk_08;                   // 0x08
  u32 unk_0C;                   // 0x0c
  void* mScnProcVtable;         // 0x10
  u8 mFlags;                    // 0x14
  u8 mAlpha;                    // 0x15
  int unk_18;                   // 0x18
  int unk_1C;                   // 0x1c
  u32 unk_20;                   // 0x20
  TextureBuffer* mColorBuffer;  // 0x24
  TextureBuffer* mDepthBuffer;  // 0x28
  TextureBuffer* mScreenBuffer; // 0x2c
  u32 mSavedDrawFlag;           // 0x30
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

extern void* lbl_802A2D70[];
extern EGG::Screen lbl_80384418;
extern StateGXCache lbl_80384520;
extern GXColor lbl_80386F5C;
extern const GXColor lbl_80388B44; // white

void* DrawPathBase_construct(void*);
void __dt__Q23EGG8IScnProcFv(void*, int);

// The arguments are u16 here, but the symbol has the name of a function with int arguments.
void copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt(EGG::CapTexture* self, u16 x, u16 y, bool isHalfSize,
                                                      GXTexFmt format);
void GXInvalidateTexAll();
void GXSetNumTevStages(u8);
void GXSetTevOrder(int, int, int, int);
void GXSetTevColorIn(int, int, int, int, int);
void GXSetTevAlphaIn(int, int, int, int, int);
void GXSetTevColorOp(int, int, int, int, int, int);
void GXSetTevAlphaOp(int, int, int, int, int, int);
void GXSetTevKColor(int, const ColorWord&); // a struct argument is passed by address
void GXSetTevKAlphaSel(int, int);
void GXSetTevSwapMode(int, int, int);
void GXSetTevSwapModeTable(int, int, int, int, int);
void GXSetAlphaCompare(int, int, int, int, int);
void GXSetZTexture(int, int, int);
void GXSetColorUpdate(u8);
void GXSetAlphaUpdate(u8);
void GXSetDither(u8);
const ScreenEfb* GetDataEfb__Q23EGG6ScreenCFv(const EGG::Screen*);
void DrawGX_beginDrawScreen(bool flip, int useTex, bool vtxAlpha);
void DrawGX_setMatChannels(int);
void DrawGX_setMatTexGen(int);
void DrawGX_setMatIndirect();
void DrawGX_setBlendMode(int);
void DrawGX_setVtxState(int);
void DrawGX_drawDL_8021C058(int dl, const Mtx mtx, ColorWord color);

void DrawPathLightMap_freeFirstTwoTexBuffers(EGG::DrawPathLightMap* self);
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

static inline void loadTexture(const EGG::CpuTexture* tex, int id) {
  // The texture object is aligned to 8 bytes on the stack.
  union {
    GXTexObj obj;
    s64 align;
  };
  tex->getTexObj(&obj);
  GXLoadTexObj(&obj, id);
}

static inline void setScreenScale(Mtx mtx, u16 width, u16 height) {
  PSMTXScale(mtx, width, height, 1.0f);
}

extern "C" {

void* __ct__Q23EGG9DrawPath0Fv(EGG::DrawPathLightMap* self) {
  DrawPathBase_construct(self);
  self->mVtable = lbl_802A2D70;
  self->mScnProcVtable = &lbl_802A2D70[3];
  self->mFlags = EGG::DrawPathLightMap::FLAG_DEPTH | EGG::DrawPathLightMap::FLAG_DEPTH_UPDATE;
  self->mAlpha = 0xFF;
  self->unk_18 = 0;
  self->unk_1C = 0;
  self->unk_20 = 0;
  self->mColorBuffer = nullptr;
  self->mDepthBuffer = nullptr;
  self->mScreenBuffer = nullptr;
  self->mSavedDrawFlag = 0;
  return self;
}

void DrawPathLightMap_calcImpl(EGG::DrawPathLightMap* self) {
  DrawPathLightMap_freeFirstTwoTexBuffers(self);
  self->mColorBuffer = nullptr;
  self->mDepthBuffer = nullptr;
  self->mScreenBuffer = nullptr;
}

void DrawPathLightMap_drawImpl(EGG::DrawPathLightMap* self, u16 step) {
  const ScreenEfb& efb = *GetDataEfb__Q23EGG6ScreenCFv(EGG::GlobalDrawState::spScreen);

  switch (step) {
  case 0:
    if (self->mFlags & EGG::DrawPathLightMap::FLAG_COPY_SCREEN) {
      self->mScreenBuffer = EGG::TextureBuffer::alloc(efb.width, efb.height, GX_TF_RGBA8);
      self->mScreenBuffer->setCapFlag(1);
      self->mScreenBuffer->setCapFlag(2);
      self->mScreenBuffer->mMinFilter = 0;
      self->mScreenBuffer->mMagFilter = 0;
      copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt(self->mScreenBuffer, efb.x, efb.y, false, (GXTexFmt)-1);
    }
    self->mSavedDrawFlag = EGG::GlobalDrawState::sDrawFlag;
    EGG::GlobalDrawState::sDrawFlag |= 1 | 2;
    break;
  case 1: {
    EGG::GlobalDrawState::sDrawFlag = self->mSavedDrawFlag;
    GXTexFmt format = GX_TF_RGBA8;
    if (self->unk_1C == 1) {
      format = (GXTexFmt)5;
      if (self->unk_18 == 1) {
        format = GX_TF_RGB565;
      }
    }

    self->mColorBuffer = EGG::TextureBuffer::alloc(efb.width, efb.height, format);
    self->mColorBuffer->setCapFlag(1);
    self->mColorBuffer->setCapFlag(2);
    self->mColorBuffer->setCapFlag(4);
    self->mColorBuffer->mClearColor = lbl_80386F5C;

    int x = efb.x;
    int y = efb.y;
    if (self->mFlags & EGG::DrawPathLightMap::FLAG_DEPTH) {
      self->mDepthBuffer = EGG::TextureBuffer::alloc(efb.width, efb.height, (GXTexFmt)0x16);
      self->mDepthBuffer->setCapFlag(4);
      if (self->mPathFlags & 2) {
        self->mDepthBuffer->setCapFlag(EGG::CapTexture::CAP_FLAG_10);
      } else {
        self->mDepthBuffer->clearCapFlag(EGG::CapTexture::CAP_FLAG_10);
      }
      copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt(self->mDepthBuffer, x, y, false, (GXTexFmt)-1);
      self->mDepthBuffer->mMinFilter = 0;
      self->mDepthBuffer->mMagFilter = 0;
    }
    copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt(self->mColorBuffer, x, y, false, (GXTexFmt)-1);
    self->mColorBuffer->mMinFilter = 0;
    self->mColorBuffer->mMagFilter = 0;

    if (self->mScreenBuffer != nullptr) {
      ScopedColor color(true);
      ScopedAlpha alpha(true);
      ScopedDither dither(false);

      EGG::PostEffectBase::setProjection(lbl_80384418);
      Mtx mtx;
      setScreenScale(mtx, lbl_80384418.mWidth, lbl_80384418.mHeight);
      loadTexture(self->mScreenBuffer, 0);
      DrawGX_beginDrawScreen(true, 1, false);
      DrawGX_setBlendMode(12);
      DrawGX_drawDL_8021C058(16, mtx, (const ColorWord&)lbl_80388B44);
      self->mScreenBuffer->free();
      self->mScreenBuffer = nullptr;
    }
    GXInvalidateTexAll();
    break;
  }
  case 2:
    if (self->mColorBuffer != nullptr) {
      if (self->mAlpha != 0) {
        loadTexture(self->mColorBuffer, 0);
        Mtx mtx;
        EGG::PostEffectBase::setProjection(lbl_80384418);
        setScreenScale(mtx, lbl_80384418.mWidth, lbl_80384418.mHeight);

        GXColor tevColor = {0xFF, 0xFF, 0xFF, 0};
        // volatile keeps the first store of alpha, which the target has.
        ((volatile GXColor&)tevColor).a = self->mAlpha;

        ScopedColor color(true);
        ScopedAlpha alpha(false);
        ScopedDither dither(true);

        if (self->mDepthBuffer != nullptr) {
          loadTexture(self->mDepthBuffer, 1);
          DrawGX_setMatChannels(1);
          DrawGX_setMatTexGen(1);
          DrawGX_setMatIndirect();
          ColorWord zero(0); GXSetTevKColor(0, zero);
          GXSetTevSwapModeTable(0, 0, 1, 2, 3);
          GXSetNumTevStages(2);
          GXSetTevDirect(0);
          GXSetTevDirect(1);
          GXSetTevSwapMode(0, 0, 0);
          GXSetTevSwapMode(1, 0, 0);
          if (self->unk_18 == 0) {
            GXSetTevKAlphaSel(0, 0x1c);
            GXSetTevOrder(0, 0, 0, 4);
            GXSetTevColorIn(0, 15, 8, 10, 15);
            GXSetTevColorOp(0, 0, 0, 0, 1, 0);
            GXSetTevAlphaIn(0, 4, 6, 5, 7);
            GXSetTevAlphaOp(0, 14, 0, 0, 1, 0);
          } else {
            GXSetTevKAlphaSel(0, 0x1c);
            GXSetTevOrder(0, 0, 0, 4);
            GXSetTevColorIn(0, 15, 15, 15, 8);
            GXSetTevColorOp(0, 0, 0, 0, 1, 0);
            GXSetTevAlphaIn(0, 7, 7, 7, 5);
            GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
          }
          GXSetTevSwapMode(1, 0, 0);
          GXSetTevOrder(1, 0, 1, 0xff);
          GXSetTevColorIn(1, 15, 15, 15, 0);
          GXSetTevColorOp(1, 0, 0, 0, 1, 0);
          GXSetTevAlphaIn(1, 7, 7, 7, 0);
          GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
          GXSetZTexture(2, 0x16, 0);
          GXSetZMode(1, 1, (self->mFlags & EGG::DrawPathLightMap::FLAG_DEPTH_UPDATE) != 0);
          GXSetZCompLoc(0);
          GXSetAlphaCompare(7, 0, 1, 7, 0);
          DrawGX_setBlendMode(0);
          DrawGX_setVtxState(11);
        } else {
          DrawGX_beginDrawScreen(true, 1, false);
          GXSetTevKAlphaSel(0, 0x1c);
          GXSetTevAlphaIn(0, 4, 7, 5, 7);
          GXSetTevAlphaOp(0, 14, 0, 0, 1, 0);
        }
        DrawGX_drawDL_8021C058(16, mtx, ColorWord(*(u32*)&tevColor));
        GXSetZTexture(0, 0x16, 0);
      }
      DrawPathLightMap_freeFirstTwoTexBuffers(self);
    }
    break;
  }
}

__declspec(noinline) void DrawPathLightMap_freeFirstTwoTexBuffers(EGG::DrawPathLightMap* self) {
  if (self->mDepthBuffer != nullptr) {
    self->mDepthBuffer->free();
    self->mDepthBuffer = nullptr;
  }
  if (self->mColorBuffer != nullptr) {
    self->mColorBuffer->free();
    self->mColorBuffer = nullptr;
  }
}

int DrawPathLightMap_getScnProcCount() { return 3; }

__declspec(noinline) void* DrawPathLightMap_destroy(void* self, int flags) {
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

void DrawPathLightMap_destroy_thunk(void* self, int flags) {
  DrawPathLightMap_destroy((char*)self - 8, flags);
}
}

extern "C" {
void DrawPathBase_draw_thunk();
void DrawPathBase_draw();

void* lbl_802A2D70[] = {
    0,
    0,
    (void*)DrawPathLightMap_destroy,
    0,
    0,
    (void*)DrawPathBase_draw_thunk,
    (void*)DrawPathLightMap_destroy_thunk,
    (void*)DrawPathLightMap_getScnProcCount,
    (void*)DrawPathLightMap_calcImpl,
    (void*)DrawPathLightMap_drawImpl,
    (void*)DrawPathBase_draw,
    0,
};
}
