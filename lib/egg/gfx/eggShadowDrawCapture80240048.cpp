#pragma legacy_struct_alignment on
#include <rk_types.h>
#include "eggStateGXInternal.hpp"

namespace {

struct CaptureEntry {
  struct TextureBufferObj* ptr;
  u32 owner;
  u32 extra;
};

struct GXColor4 {
  u8 r;
  u8 g;
  u8 b;
  u8 a;
};

struct TextureBufferObj {
  u16 width;       // 0x00
  u16 height;      // 0x02
  u8 pad04;        // 0x04
  u8 format;       // 0x05
  u8 pad06[0x0A];  // 0x06..0x10
  virtual void v0();
  virtual void configure();
  u8 flags;        // 0x14
  GXColor4 clearColor; // 0x15..0x19
  u8 pad19[0x07];  // 0x19..0x20
  struct VFilter7 { u8 v[7]; } vfilter; // 0x20..0x27
  void capture(u16 x, u16 y, bool mipmap, int fmt = -1);
};

struct ShadowTextureObj {
  u16 width;       // 0x00
  u16 height;      // 0x02
  u8 pad04[0x64];  // 0x04..0x68
  u16 flags;       // 0x68
};

struct ShadowTextureManagerObj {
  volatile u8 flags; // 0x00
  u8 pad01[3];       // 0x01..0x04
  ShadowTextureObj* groups[16]; // 0x04..0x44
};

} // namespace

extern "C" {
CaptureEntry lbl_80384480[4];
f32 lbl_803844B0[6];
f32 lbl_803844C8[6];
f32 lbl_803844E0[8];

extern u32 lbl_80385FB0;
extern s32 lbl_80385FB4;
extern u32 lbl_80386F40;
extern u16 lbl_80386F48;
extern u16 lbl_80386F4A;
extern void* spScreen__Q23EGG15GlobalDrawState;

extern const GXColor4 lbl_80388B44;
extern const TextureBufferObj::VFilter7 lbl_80388AB8;
extern const GXColor4 lbl_803890A8;
extern const f32 lbl_803890AC;
extern const f32 lbl_803890B0;
extern const f32 lbl_803890B8;
extern const f32 lbl_803890BC;
extern const f32 lbl_803890C0;
extern const f32 lbl_803890C4;
extern const f32 lbl_803890C8;

void GXSetChanAmbColor(u32 chan, GXColor4 color);
void GXSetFog(u32 type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor4 color);
u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod);
void GXInvalidateTexAll();

TextureBufferObj* getNotJoin__Q23EGG13TextureBufferFv();
void alloc__Q23EGG13TextureBufferFUl(TextureBufferObj*, u32 size);
void free__Q23EGG13TextureBufferFv(void*);
void fn_8023FF10(ShadowTextureObj*, TextureBufferObj*);
void draw__Q23EGG13ShadowTextureFRCQ23EGG6ScreenUsii(ShadowTextureObj*, void* screen, bool, bool, bool);
const f32* GetDataEfb__Q23EGG6ScreenCFv(const void*);
bool fn_80240E00();
int EGG_EGG__GlobalScreenCapture__AsRGB565();
void copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt(TextureBufferObj*, u16 x, u16 y, bool mipmap, int fmt);
}

namespace {

static inline u8 setDither(u8 enable) {
  u8 prev = lbl_80384520.dither;
  GXSetDither(enable);
  lbl_80384520.dither = enable;
  return prev;
}

static inline TextureBufferObj* allocTexBuf(u16 w, u16 h, u8 fmt) {
  if (w == 0 || h == 0) {
    return 0;
  }
  TextureBufferObj* buf = getNotJoin__Q23EGG13TextureBufferFv();
  buf->width = w;
  buf->height = h;
  buf->format = fmt;
  buf->configure();
  u32 size = GXGetTexBufferSize(buf->width, buf->height, buf->format, 0, 1);
  alloc__Q23EGG13TextureBufferFUl(buf, size);
  return buf;
}

} // namespace

extern "C" {

void ShadowTextureManager_draw(ShadowTextureManagerObj* self, void* screen) {
  if ((self->flags & 1) == 0 || (self->flags & 2) == 0) {
    return;
  }

  u8 oldDither = setDither(1);
  GXSetChanAmbColor(4, lbl_80388B44);
  GXColor4 fog = lbl_803890A8;
  GXSetFog(0, lbl_803890AC, lbl_803890B0, lbl_803890AC, lbl_803890B0, fog);

  TextureBufferObj* localGroups[16];
  int firstGroupIdx = -1;
  int lastGroupIdx = -1;
  for (int i = 0; i < 16; i++) {
    ShadowTextureObj* group = self->groups[i];
    localGroups[i] = 0;
    if (group != 0) {
      bool b = ((group->flags & 0x10) != 0 && (group->flags & 0x8) == 0);
      if (b) {
        if ((group->flags & 0x2) != 0 || (group->flags & 0x4) != 0) {
          u16 w = group->width;
          u16 h = group->height;
          if ((group->flags & 0x4) != 0) {
            w <<= 1;
            h <<= 1;
          }
          localGroups[i] = allocTexBuf(w, h, 1);
          fn_8023FF10(group, localGroups[i]);
        }
        if (firstGroupIdx == -1) {
          firstGroupIdx = i;
        }
        if (i > lastGroupIdx) {
          lastGroupIdx = i;
        }
      }
    }
  }

  GXInvalidateTexAll();
  for (int i = 0; i < 16; i++) {
    ShadowTextureObj* group = self->groups[i];
    if (group != 0) {
      bool b = ((group->flags & 0x10) != 0 && (group->flags & 0x8) == 0);
      if (b) {
        draw__Q23EGG13ShadowTextureFRCQ23EGG6ScreenUsii(group, screen, lbl_80386F4C == 1, i == firstGroupIdx, i == lastGroupIdx);
      }
    }
  }

  for (int i = 0; i < 16; i++) {
    if (localGroups[i] != 0) {
      free__Q23EGG13TextureBufferFv(localGroups[i]);
    }
  }

  setDither(oldDither);
}

void fn_802402E0() {
  lbl_80385FB0 &= ~3u;
  lbl_80385FB4 = -1;
  lbl_80386F40 = 0;

  for (int i = 0; i < 4; i++) {
    lbl_80384480[i].extra = 0;
  }

  for (int i = 0; i < 6; i++) {
    lbl_803844B0[i] = lbl_803890B8;
    lbl_803844C8[i] = lbl_803890B8;
  }
}

static inline void setBuffer(s32 type, TextureBufferObj* pTex) {
  *(TextureBufferObj**)((u8*)lbl_80384480 + type * 12) = pTex;
}

static inline TextureBufferObj* getBuffer(s32 type) {
  return lbl_80384480[type].ptr;
}

inline void TextureBufferObj::capture(u16 x, u16 y, bool mipmap, int fmt) {
  copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt(this, x, y, mipmap, fmt);
}

void* EGG_EGG__GlobalScreenCapture_Take(s32 type, u32 alpha, u32 owner) {
  const f32* efb = GetDataEfb__Q23EGG6ScreenCFv(spScreen__Q23EGG15GlobalDrawState);
  TextureBufferObj* pTex = 0;

  if (lbl_80384480[type].ptr == 0) {
    f32 cap_x = efb[0];
    f32 cap_y = efb[1];
    bool mipmap = false;
    bool doCapture = true;

    switch (type) {
    case 0:
    case 1: {
      f32 scale = (type == 0) ? lbl_803890BC : lbl_803890C0;
      lbl_803844B0[2] = efb[2] * scale;
      lbl_803844B0[3] = efb[3] * scale;
      lbl_803844B0[2] = (int)lbl_803844B0[2] + ((int)lbl_803844B0[2] % 2);
      lbl_803844B0[3] = (int)lbl_803844B0[3] + ((int)lbl_803844B0[3] % 2);

      lbl_803844B0[0] = lbl_803890C4 - lbl_803844B0[2];
      lbl_803844C8[0] = lbl_803844B0[0];
      lbl_803844B0[1] = lbl_803890C8 - lbl_803844B0[3];
      lbl_803844C8[1] = lbl_803844B0[1];

      lbl_803844C8[2] = lbl_803844B0[2] - (f32)(640 - lbl_80386F48);
      lbl_803844C8[3] = lbl_803844B0[3] - (f32)(528 - lbl_80386F4A);

      if (lbl_803844C8[2] < lbl_803890B8) {
        lbl_803844C8[2] = lbl_803890B8;
      }
      if (lbl_803844C8[3] < lbl_803890B8) {
        lbl_803844C8[3] = lbl_803890B8;
      }

      cap_x = lbl_803844B0[0];
      cap_y = lbl_803844B0[1];

      pTex = allocTexBuf((u16)lbl_803844C8[2], (u16)lbl_803844C8[3], 6);
      setBuffer(type, pTex);
      if (pTex != 0) {
        pTex->flags &= ~0x10;
      }
      doCapture = fn_80240E00();
      break;
    }

    case 2: {
      pTex = allocTexBuf((u16)efb[2], (u16)efb[3], 6);
      setBuffer(type, pTex);
      pTex->flags &= ~0x10;
      break;
    }

    case 3: {
      u8 fmt = EGG_EGG__GlobalScreenCapture__AsRGB565() ? 4 : 6;
      pTex = allocTexBuf((u16)(efb[2] * lbl_803890C0),
                         (u16)(efb[3] * lbl_803890C0), fmt);
      setBuffer(type, pTex);
      pTex->flags |= 8;
      pTex->vfilter = lbl_80388AB8;
      mipmap = true;
      break;
    }
    }

    if (lbl_80384480[type].ptr != 0) {
      lbl_80384480[type].owner = owner;
      if (alpha) {
        ((TextureBufferObj*)lbl_80384480[type].ptr)->flags |= 2;
        union {
          u32 u;
          GXColor4 c;
        } clear;
        clear.u = 0;
        ((TextureBufferObj*)lbl_80384480[type].ptr)->clearColor = clear.c;
      }

      if (cap_x < lbl_803890B8) {
        cap_x = lbl_803890B8;
      }
      if (cap_y < lbl_803890B8) {
        cap_y = lbl_803890B8;
      }

      if (doCapture) {
        getBuffer(type)->capture(cap_x, cap_y, mipmap);
      }
    }
  }

  return lbl_80384480[type].ptr;
}

}
#pragma legacy_struct_alignment off
