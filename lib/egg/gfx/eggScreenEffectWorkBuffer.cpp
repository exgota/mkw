#pragma legacy_struct_alignment on
#include "eggCaptureEntry.hpp"
#include "eggStateGXInternal.hpp"

namespace {

struct Vec2 {
  f32 x;
  f32 y;
};

struct Vec3 {
  f32 x;
  f32 y;
  f32 z;
};

struct GXColor4 {
  u8 r;
  u8 g;
  u8 b;
  u8 a;
};

struct ScreenObj {
  u32 projType;   // 0x00
  s32 canvasMode; // 0x04
  f32 width;      // 0x08
  f32 height;     // 0x0c
  u8 pad10[0x08]; // 0x10
  f32 nearZ;      // 0x18
  f32 farZ;       // 0x1c
  Vec2 offset;    // 0x20
  Vec3 scale;     // 0x28
  u16 flags;      // 0x34
  u8 pad36[0x32]; // 0x36..0x68
};

struct CapTextureBase {
  u8 pad00[0x08];
  u8 wrapS;
  u8 wrapT;
  u8 pad0a[0x06];
};

struct TextureBufferObj : CapTextureBase {
  virtual void v0();
  virtual void v1();
  virtual void loadTexObj(TexObj* obj);
};

} // namespace

extern "C" {
extern s32 lbl_80385FB4;
extern u32 lbl_80386F40[2];
extern f32 lbl_803844B0[6];
extern f32 lbl_803844C8[6];
extern f32 lbl_803844E0[8];
extern ScreenObj* spScreen__Q23EGG15GlobalDrawState;

extern const f32 lbl_803890B8;
extern const f32 lbl_803890C4;
extern const f32 lbl_803890C8;
extern const f32 lbl_803890D8;
extern const GXColor4 lbl_80388B44;
extern GXColor4 lbl_80386F5C;

void free__Q23EGG13TextureBufferFv(void*);
void* EGG_EGG__GlobalScreenCapture_Take(u32 type, u32 alpha, u32 owner);
void* __ct__Q23EGG6ScreenFRCQ23EGG6Screen(void*, const void*);
void SetProjectionGX__Q23EGG6ScreenCFv(void*);
const f32* GetDataEfb__Q23EGG6ScreenCFv(const void*);
void StateGX_setViewport(f32, f32, f32, f32, f32, f32);
void StateGX_setScissor(u32, u32, u32, u32);
void StateGX_setScissorBoxOffset(s32, s32);
void PSMTXScale(f32 mtx[3][4], f32 x, f32 y, f32 z);
int fn_80240E00();
void DrawGX_beginDrawScreen(int, int, int);
void DrawGX_setBlendMode(int);
int DrawGX_getDefaultTexMap();
void DrawGX_drawDL_8021C058(int, f32 mtx[3][4], GXColor4);
}

namespace {

static inline const ScreenObj* getScreen() {
  return spScreen__Q23EGG15GlobalDrawState;
}

static inline u8 setColorUpdate(u8 enable) {
  u8 prev = lbl_80384520.colorUpdate;
  GXSetColorUpdate(enable);
  lbl_80384520.colorUpdate = enable;
  return prev;
}

static inline u8 setAlphaUpdate(u8 enable) {
  u8 prev = lbl_80384520.alphaUpdate;
  GXSetAlphaUpdate(enable);
  lbl_80384520.alphaUpdate = enable;
  return prev;
}

static inline u8 setDither(u8 enable) {
  u8 prev = lbl_80384520.dither;
  GXSetDither(enable);
  lbl_80384520.dither = enable;
  return prev;
}

struct ScreenEffectDummy {
  bool releaseEfb(s32 type) const {
    if (lbl_80384480[type].ptr != 0 &&
        (u32)this == lbl_80384480[type].owner) {
      free__Q23EGG13TextureBufferFv(lbl_80384480[type].ptr);
      lbl_80384480[type].ptr = 0;
      lbl_80384480[type].owner = 0;
      lbl_80384480[type].extra = 0;
      return true;
    }
    return false;
  }
};

} // namespace

extern "C" {

void EGG_EGG__PS_GlobalScreenCapture_Take(s32 buffer, u32 owner) {
  if (buffer == 0) {
    if (lbl_80385FB4 == 1) {
      ((const ScreenEffectDummy*)lbl_80384480[0].owner)->releaseEfb(0);
    }
    EGG_EGG__GlobalScreenCapture_Take(1, 0, owner);
    lbl_80385FB4 = 0;
  } else if (buffer == 1 && lbl_80385FB4 != 0) {
    EGG_EGG__GlobalScreenCapture_Take(0, 0, owner);
    lbl_80385FB4 = 1;
  }
}

void ScreenEffect_setupGX(int hide, u32 owner) {
  if (lbl_80385FB4 != -1) {
    s32 type = -1;
    if (lbl_80385FB4 == 0) {
      type = 1;
    } else if (lbl_80385FB4 == 1) {
      type = 0;
    }

    if (owner == lbl_80384480[type].owner) {
      if (!hide) {
        u8 oldColor = setColorUpdate(true);
        u8 oldAlpha = setAlphaUpdate(true);
        u8 oldDither = setDither(false);

        const ScreenObj* pScreen = getScreen();
        ScreenObj screen;
        __ct__Q23EGG6ScreenFRCQ23EGG6Screen(&screen, pScreen);

        screen.flags |= 0x40;
        if (screen.canvasMode != 1) {
          screen.flags |= 1;
          screen.canvasMode = 1;
        }
        screen.projType = 0;
        screen.nearZ = lbl_803890B8;
        screen.farZ = lbl_803890D8;
        Vec3 s = { lbl_803890D8, lbl_803890D8, lbl_803890D8 };
        screen.scale = s;
        Vec2 o = { lbl_803890B8, lbl_803890B8 };
        screen.offset = o;
        SetProjectionGX__Q23EGG6ScreenCFv(&screen);

        StateGX_setViewport(lbl_803844C8[0], lbl_803844C8[1],
                            lbl_803844C8[2], lbl_803844C8[3],
                            lbl_803890B8, lbl_803890D8);
        StateGX_setScissor((u32)lbl_803844C8[0], (u32)lbl_803844C8[1],
                           (u32)lbl_803844C8[2], (u32)lbl_803844C8[3]);
        StateGX_setScissorBoxOffset(0, 0);

        f32 mtx[3][4];
        PSMTXScale(mtx, pScreen->width, pScreen->height, lbl_803890D8);
        DrawGX_beginDrawScreen(1, fn_80240E00(), 0);
        DrawGX_setBlendMode(12);

        if (fn_80240E00()) {
          TextureBufferObj* tex = (TextureBufferObj*)lbl_80384480[type].ptr;
          tex->wrapS = 0;
          tex->wrapT = 0;
          int texMap = DrawGX_getDefaultTexMap();
          union {
            TexObj texObj;
            s64 align;
          };
          tex->loadTexObj(&texObj);
          GXLoadTexObj(&texObj, texMap);
          DrawGX_drawDL_8021C058(0x10, mtx, lbl_80388B44);
        } else {
          DrawGX_drawDL_8021C058(0x11, mtx, lbl_80386F5C);
        }

        setDither(oldDither);
        setAlphaUpdate(oldAlpha);
        setColorUpdate(oldColor);
      }

      if (lbl_80384480[type].ptr != 0) {
        free__Q23EGG13TextureBufferFv(lbl_80384480[type].ptr);
        lbl_80384480[type].ptr = 0;
        lbl_80384480[type].owner = 0;
        lbl_80384480[type].extra = 0;
      }

      lbl_80385FB4 = -1;
      lbl_80386F40[0]++;
    }
  }
}

f32* EGG_EGG__UpdateViewport2() {
  const f32* efb = GetDataEfb__Q23EGG6ScreenCFv(spScreen__Q23EGG15GlobalDrawState);
  f32 x = lbl_803844B0[0];
  f32 y = lbl_803844B0[1];
  lbl_803844E0[0] = x;
  lbl_803844E0[1] = y;
  f32 w = efb[2];
  lbl_803844E0[2] = w;
  f32 h = efb[3];
  lbl_803844E0[3] = h;
  f32 nearZ = efb[4];
  lbl_803844E0[4] = nearZ;
  f32 farZ = efb[5];
  lbl_803844E0[5] = farZ;
  StateGX_setViewport(x, y, w, h, nearZ, farZ);

  f32 vx = lbl_803844E0[0];
  u32 scisX = (u32)(vx >= lbl_803890B8 ? vx : lbl_803890B8);
  f32 vy = lbl_803844E0[1];
  u32 scisY = (u32)(vy >= lbl_803890B8 ? vy : lbl_803890B8);

  f32 scisW = lbl_803844E0[2];
  if ((f32)scisX + scisW > lbl_803890C4) {
    scisW = (f32)(640 - scisX);
  }
  u32 scisWi = (u32)scisW;

  f32 scisH = lbl_803844E0[3];
  if ((f32)scisY + scisH > lbl_803890C8) {
    scisH = (f32)(528 - scisY);
  }
  u32 scisHi = (u32)scisH;

  StateGX_setScissor(scisX, scisY, scisWi, scisHi);
  StateGX_setScissorBoxOffset(0, 0);
  return lbl_803844E0;
}
}
#pragma legacy_struct_alignment off
