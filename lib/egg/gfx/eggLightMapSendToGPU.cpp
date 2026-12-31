#pragma legacy_struct_alignment on

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef float f32;

struct GXColor {
    u8 r, g, b, a;
};

struct GXTexObj {
    u32 dummy[8];
};

typedef f32 Mtx[3][4];
typedef f32 Mtx44[4][4];

struct StateGXCache {
    u8 pad[0xc];
    bool colorUpdate;
    bool alphaUpdate;
};

extern StateGXCache lbl_80384520;
extern u16 lbl_80386F48;
extern u16 lbl_80386F4A;
extern u32 lbl_80386F4C;
extern u32 lbl_80386F50;
extern GXColor lbl_80386F5C;
extern const GXColor lbl_80388B44;

namespace EGG {

struct TextureBuffer {
    u16 mWidth;
    u16 mHeight;
    u8 mPad04;
    u8 mFormat;
    u8 mPad06[0xa];

    virtual ~TextureBuffer();
    virtual void configure();
    virtual void initTexObj(GXTexObj*);

    static TextureBuffer* getNotJoin();
    void alloc(u32 size);
    void free();
};

} // namespace EGG

extern "C" {
void GXSetColorUpdate(u8);
void GXSetAlphaUpdate(u8);
void GXSetBlendMode(int, int, int, int);
void GXLoadTexObj(GXTexObj*, int);
void GXInvalidateTexAll(void);
u32 GXGetTexBufferSize(u16, u16, int, u8, u8);
void C_MTXOrtho(Mtx44, f32, f32, f32, f32, f32, f32);
void PSMTXIdentity(Mtx);

void initDrawSetting__Q23EGG12LightTextureFUsUsUsUs(u16, u16, u16, u16);
void getRequiredPosAndSize__Q23EGG12LightTextureFPUsPUsPUsPUsUs(u16*, u16*, u16*, u16*, u16);
void copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt(EGG::TextureBuffer*, int, int, bool, int);
void StateGX_setPixelFmt(u32, u32);
void draw__Q23EGG12LightTextureFv(void*);
void copyFromEFB__Q23EGG12LightTextureFb(void*, bool);
void StateGX_setProjection(const Mtx44, int);
void StateGX_setViewport(f32, f32, f32, f32, f32, f32);
void StateGX_setScissor(u32, u32, u32, u32);
void StateGX_setScissorBoxOffset(int, int);
void DrawGX_beginDrawScreen(bool, bool, bool);
void DrawGX_setBlendMode(int);
void DrawGX_drawDL_8021C058(u32, const Mtx, GXColor);
}

static inline bool GXSetColorUpdate_(bool enable) {
    bool old = lbl_80384520.colorUpdate;
    GXSetColorUpdate(enable);
    lbl_80384520.colorUpdate = enable;
    return old;
}

static inline bool GXSetAlphaUpdate_(bool enable) {
    bool old = lbl_80384520.alphaUpdate;
    GXSetAlphaUpdate(enable);
    lbl_80384520.alphaUpdate = enable;
    return old;
}

static inline EGG::TextureBuffer* allocTextureBuffer(u16 w, u16 h, u8 fmt) {
    if (w == 0 || h == 0) {
        return 0;
    }
    EGG::TextureBuffer* buf = EGG::TextureBuffer::getNotJoin();
    buf->mWidth = w;
    buf->mHeight = h;
    buf->mFormat = fmt;
    buf->configure();
    u32 size = GXGetTexBufferSize(buf->mWidth, buf->mHeight, buf->mFormat, 0, 1);
    buf->alloc(size);
    return buf;
}

struct LightManager {
    u8 pad[0x19];
    u8 field_0x19;
};

struct LightTextureManager {
    u32 vtable;
    u8 mFlags;
    u8 pad5;
    u16 mTextureCount;
    void** mpTextures;
    LightManager* mpLightMgr;
    u32 field_0x10;

    bool getBit5() const {
        return (mFlags >> 5) & 1;
    }
    void sendToGPU(f32 ox, f32 oy, f32 sx, f32 sy);
};

extern "C" void LightMap_sendToGPU(LightTextureManager* self, f32 ox, f32 oy, f32 sx, f32 sy) {
    bool prevColor;
    bool prevAlpha;
    bool prevColor2;
    bool prevAlpha2;

    bool b1 = self->getBit5();
    u32 mask = 1 << self->mpLightMgr->field_0x19;
    if ((self->mFlags & 0x10) == 0 || self->mTextureCount == 0) {
        return;
    }

    if ((self->mFlags & 0x40) != 0) {
        ox = 0.0f;
        oy = lbl_80386F4A;
        sx = lbl_80386F48;
        sy = 528 - lbl_80386F4A;
    }

    self->field_0x10 |= mask;

    prevColor = GXSetColorUpdate_(true);
    prevAlpha = GXSetAlphaUpdate_(false);

    initDrawSetting__Q23EGG12LightTextureFUsUsUsUs((u16)(ox + ((u16)ox & 1)), (u16)(oy + ((u16)oy & 1)), (u16)sx, (u16)sy);

    u16 x1, y1, x2, y2;
    EGG::TextureBuffer* buf = 0;
    getRequiredPosAndSize__Q23EGG12LightTextureFPUsPUsPUsPUsUs(&x1, &y1, &x2, &y2, self->mTextureCount);
    x2 += x2 % 4;
    y2 += y2 % 4;

    if ((self->mFlags & 0x40) == 0 && (self->mFlags & 4) != 0) {
        buf = allocTextureBuffer(x2, y2, 6);
        copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt(buf, x1, y1, false, -1);
    }

    if (b1) {
        StateGX_setPixelFmt(0, 0);
    }

    for (int i = 0; i < self->mTextureCount; i++) {
        draw__Q23EGG12LightTextureFv(self->mpTextures[i]);
    }

    for (int i = 0; i < self->mTextureCount; i++) {
        copyFromEFB__Q23EGG12LightTextureFb(self->mpTextures[i], b1 && (self->mFlags & 8) != 0);
    }

    if (b1) {
        StateGX_setPixelFmt(lbl_80386F4C, lbl_80386F50);
    }

    if ((self->mFlags & 0x40) == 0) {
        prevColor2 = GXSetColorUpdate_(true);
        prevAlpha2 = GXSetAlphaUpdate_(true);

        if ((self->mFlags & 8) != 0 || buf != 0) {
            Mtx44 orthMtx;
            C_MTXOrtho(orthMtx, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f);
            StateGX_setProjection(orthMtx, 1);
            StateGX_setViewport(x1, y1, x2, y2, 0.0f, 1.0f);
            StateGX_setScissor(x1, y1, x2, y2);
            StateGX_setScissorBoxOffset(0, 0);

            Mtx identity;
            PSMTXIdentity(identity);

            if (buf != 0) {
                DrawGX_beginDrawScreen(true, true, false);
                DrawGX_setBlendMode(12);
                GXSetBlendMode(0, 4, 5, 0);
                GXTexObj texObj;
                buf->initTexObj(&texObj);
                GXLoadTexObj(&texObj, 0);
                DrawGX_drawDL_8021C058(0x10, identity, lbl_80388B44);
                buf->free();
            } else if (b1) {
                DrawGX_beginDrawScreen(true, false, true);
                DrawGX_setBlendMode(12);
                DrawGX_drawDL_8021C058(0x11, identity, lbl_80386F5C);
            }
        }

        GXSetAlphaUpdate_(prevAlpha2);
        GXSetColorUpdate_(prevColor2);
    }

    GXInvalidateTexAll();

    GXSetAlphaUpdate_(prevAlpha);
    GXSetColorUpdate_(prevColor);
}
