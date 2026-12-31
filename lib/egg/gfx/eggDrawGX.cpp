// EGG::DrawGX, adapted from the CC0 ss egg/gfx/eggDrawGX.cpp.
// MKW's method names are unknown, so they keep their address symbols.
#pragma legacy_struct_alignment on
#define NW4R_MATH_BROADWAY
#include <egg/core/eggHeap.hpp>
#include <nw4r/math/mathTriangular.hpp>
#include <nw4r/math/mathTypes.hpp>

// These take their color by value. The callers below make the copy themselves,
// because some of them copy it as one word and others by component.
#define GXSetTevColor GXSetTevColor_byValue
#define GXSetChanAmbColor GXSetChanAmbColor_byValue
#define GXSetChanMatColor GXSetChanMatColor_byValue
#include "eggDrawGXInternal.hpp"
#undef GXSetTevColor
#undef GXSetChanAmbColor
#undef GXSetChanMatColor

#include <rvl/gx/gxDraw.h>
#include <rvl/gx/gxTexture.h>
#include <rvl/gx/gxVert.h>
#include <rvl/os/os.h>

#define DRAW_GX_PI 3.14159265358979323846f

struct DrawGXPoint {
    f32 x, y, z;
};

struct DrawGXStateCache {
    u8 unk_00[0xC];
    u8 mColorUpdate; // at 0xC
    u8 mAlphaUpdate; // at 0xD
};

extern "C" {

extern DrawGXStateCache lbl_80384520;
extern int lbl_80386F4C;

void DCInvalidateRange(void* start, u32 size);
void DCFlushRange(const void* start, u32 size);
void GXBeginDisplayList(void* list, u32 size);
u32 GXEndDisplayList();
void DrawGX_initDL(EGG::Heap* heap);
void DrawGX_drawDL_8021C058(int dl, const f32 mtx[3][4], GXColor color);
void GXCallDisplayList(const void* list, u32 nbytes);
void GXLoadNrmMtxImm(const f32 mtx[3][4], u32 id);
void GXSetTevColor(GXTevRegID id, const GXColor* color);
void GXSetChanAmbColor(int channel, const GXColor* color);
void GXSetChanMatColor(int channel, const GXColor* color);
void GXSetLineWidth(u8 width, int texOffsets);

extern const GXColor lbl_80388B40 = {0x00, 0x00, 0x00, 0xFF}; // black
extern const GXColor lbl_80388B44 = {0xFF, 0xFF, 0xFF, 0xFF}; // white
extern const GXColor lbl_80388B48 = {0xFF, 0x00, 0x00, 0xFF}; // red
extern const GXColor lbl_80388B4C = {0x00, 0xFF, 0x00, 0xFF}; // green
extern const GXColor lbl_80388B50 = {0x00, 0x00, 0xFF, 0xFF}; // blue

DrawGXDisplayList lbl_803840B0[18];
f32 lbl_80384140[3][4];
u32 lbl_80386E10;
}

namespace {

GXTexObj lbl_80384170;
int lbl_80385F78 = 1;
int lbl_80386E14;
f32 lbl_80385F7C = 1.0f;

inline void GXPosition1x8(u8 index) {
    WGPIPE.c = index;
}

inline void GXPosition2x8(u8 position, u8 other) {
    WGPIPE.c = position;
    WGPIPE.c = other;
}

inline void WriteTexCoord(f32 s, const f32& t) {
    WGPIPE.f = s;
    WGPIPE.f = t;
}

// Passes a copy of the color, copied by component
inline void SetTevColor(GXTevRegID id, GXColor color) {
    GXSetTevColor(id, &color);
}

inline void SetChanMatColor(int channel, GXColor color) {
    GXSetChanMatColor(channel, &color);
}

// Copies a color as one word
inline GXColor& CopyColorWord(GXColor& copy, const GXColor& color) {
    *reinterpret_cast<u32*>(&copy) = *reinterpret_cast<const u32*>(&color);
    return copy;
}

inline GXColor GetWhite() {
    return lbl_80388B44;
}

inline void DrawQuadNormal(u8 p1, u8 p2, u8 p3, u8 p4, u8 normal) {
    GXPosition2x8(p1, normal);
    GXPosition2x8(p2, normal);
    GXPosition2x8(p3, normal);
    GXPosition2x8(p4, normal);
}

inline void DrawQuadLineStripNormal(u8 p1, u8 p2, u8 p3, u8 p4, u8 normal) {
    GXBegin(0xb0, 0, 5);
    GXPosition2x8(p1, normal);
    GXPosition2x8(p2, normal);
    GXPosition2x8(p3, normal);
    GXPosition2x8(p4, normal);
    GXPosition2x8(p1, normal);
}

} // namespace

extern "C" {

void fn_8021A1B8(const nw4r::math::MTX34& mtx, f32 radius, u8 divide) {
    f32 step = 2.0f * DRAW_GX_PI / divide;

    nw4r::math::VEC3 normal(0.0f, 1.0f, 0.0f);
    nw4r::math::VEC3 center(0.0f, radius, 0.0f);

    int segments = divide + 1;

    PSMTXMultVec(mtx, normal, normal);
    PSMTXMultVec(mtx, center, center);

    GXBegin(0xa0, 0, static_cast<u16>(segments + 1));

    GXPosition3f32(center.x, center.y, center.z);
    GXPosition3f32(normal.x, normal.y, normal.z);

    for (int i = 0; i < segments; i++) {
        nw4r::math::VEC3 vertex(0.5f * nw4r::math::SinRad(-step * i), 0.0f,
                                0.5f * nw4r::math::CosRad(-step * i));
        PSMTXMultVec(mtx, vertex, vertex);
        GXPosition3f32(vertex.x, vertex.y, vertex.z);

        nw4r::math::VEC3 previous(0.5f * nw4r::math::SinRad(-step * (i - 1)), 0.0f,
                                  0.5f * nw4r::math::CosRad(-step * (i - 1)));
        nw4r::math::VEC3 next(0.5f * nw4r::math::SinRad(-step * (i + 1)), 0.0f,
                              0.5f * nw4r::math::CosRad(-step * (i + 1)));

        PSMTXMultVec(mtx, previous, previous);
        PSMTXMultVec(mtx, next, next);

        nw4r::math::VEC3Sub(&previous, &previous, &center);
        nw4r::math::VEC3Sub(&next, &next, &center);

        nw4r::math::VEC3 cross;
        PSVECCrossProduct(next, previous, cross);
        PSVECNormalize(cross, cross);
        GXPosition3f32(cross.x, cross.y, cross.z);
    }
}

// Clears the depth buffer: one 4x4 Z24X8 block
static u8 lbl_802A2B60[0x40] ALIGN(32) = {
    0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF,
    0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};

void DrawGX_initialize(EGG::Heap* heap) {
    EGG::Heap* current = heap == 0 ? EGG::Heap::getCurrentHeap() : heap;
    GXInitTexObj(&lbl_80384170, lbl_802A2B60, 4, 4, 0x16, 1, 1, 0);
    GXInitTexObjLOD(&lbl_80384170, 0, 0,
                    0.0f, 0.0f, 0.0f, 0, 0, 0);
    PSMTXIdentity(lbl_80384140);
    DrawGX_initDL(current);
}

int DrawGX_getDefaultTexMap() {
    return lbl_80386E14;
}

void fn_8021A588(int colorChan, int zMode) {
    DrawGX_setMatChannels(colorChan);
    DrawGX_setMatTexGen(0);
    DrawGX_setMatIndirect();
    GXSetTevSwapModeTable(static_cast<GXTevSwapSel>(0), 0, 1, 2, 3);
    GXSetNumTevStages(1);
    DrawGX_setMatTev(0, 0);
    DrawGX_setMatPE(zMode, 0);
    DrawGX_setVtxState(1);
}

static const int lbl_80257480[2][2] = {
    {10, 12},
    {11, 13},
};

void DrawGX_beginDrawScreen(bool flip, int useTex, bool vtxAlpha) {
    DrawGX_setMatChannels(1);
    DrawGX_setMatTexGen(useTex ? 1 : 0);
    DrawGX_setMatIndirect();
    GXSetNumTevStages(1);
    GXSetTevSwapModeTable(static_cast<GXTevSwapSel>(0), 0, 1, 2, 3);
    DrawGX_setMatTev(0, useTex ? 1 : 0);
    if (vtxAlpha) {
        GXSetTevAlphaIn(static_cast<GXTevStageID>(0), 7, 7, 7, 5);
    }
    DrawGX_setMatPE(0, 0);
    DrawGX_setVtxState(lbl_80257480[flip ? 1 : 0][useTex ? 0 : 1]);
}

void fn_8021A6DC(u8 value) {
    GXColor alpha;
    GXColor red;
    GXColor ambientCopy;
    GXColor materialCopy;
    GXColor alphaCopy;
    GXColor redCopy;

    GXSetColorUpdate(false);
    lbl_80384520.mColorUpdate = false;
    GXSetAlphaUpdate(true);
    lbl_80384520.mAlphaUpdate = true;

    DrawGX_setMatChannels(1);
    DrawGX_setMatTexGen(0);
    DrawGX_setMatIndirect();

    const GXColor& white = GetWhite();
    GXSetChanAmbColor(4, &CopyColorWord(ambientCopy, white));
    GXSetChanMatColor(4, &CopyColorWord(materialCopy, white));

    GXSetNumTevStages(1);
    GXSetTevDirect(0);

    if (lbl_80386F4C == 1) {
        *reinterpret_cast<u32*>(&alpha) = 0;
        alpha.a = value;
        GXSetTevColor(GX_TEV_REG_ID_1, &CopyColorWord(alphaCopy, alpha));
    } else {
        *reinterpret_cast<u32*>(&red) = 0;
        red.r = value;
        GXSetTevColor(GX_TEV_REG_ID_1, &CopyColorWord(redCopy, red));
    }

    GXSetTevOrder(0, 0xff, 0xff, 0xff);
    GXSetTevColorIn(GX_TEV_STAGE_ID_0, 0xf, 0xf, 0xf, 2);
    GXSetTevAlphaIn(GX_TEV_STAGE_ID_0, 7, 7, 7, 1);
    GXSetTevColorOp(GX_TEV_STAGE_ID_0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(GX_TEV_STAGE_ID_0, 0, 0, 0, 1, 0);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
}

void fn_8021A884(const DrawGXPoint* points, int num, GXColor color, u8 width) {
    GXLoadPosMtxImm(lbl_80384140, 0);
    SetChanMatColor(4, color);
    GXSetLineWidth(width, 0);
    GXBegin(0xa8, 0, num);
    for (int i = 0; i < num; i++) {
        GXPosition3f32(points[i].x, points[i].y, points[i].z);
    }
}

// Not in the game, but its 2.0f constant is
static void DrawGX_drawCircle2D(int dl, f32 x, f32 y, f32 radius, GXColor color) {
    nw4r::math::MTX34 mtx;
    PSMTXScale(mtx, radius * 2.0f, radius * 2.0f, 1.0f);
    PSMTXTransApply(mtx, mtx, x, y, 0.0f);

    GXSetCullMode(0);
    DrawGX_drawDL_8021C058(dl, mtx, color);
}

void fn_8021AA88(bool lu, GXColor color, int blendMode, bool b4) {
    DrawGX_setMatChannels(1);
    DrawGX_setMatTexGen(1);
    DrawGX_setMatIndirect();

    if (blendMode == 8) {
        GXColor inverse;
        inverse.r = 255 - color.r;
        inverse.g = 255 - color.g;
        inverse.b = 255 - color.b;
        inverse.a = color.a;
        GXColor argument;
        GXSetTevColor(GX_TEV_REG_ID_1, &CopyColorWord(argument, inverse));
    } else {
        SetTevColor(GX_TEV_REG_ID_1, color);
    }

    GXSetNumTevStages(1);
    GXSetTevSwapMode(static_cast<GXTevStageID>(0), static_cast<GXTevSwapSel>(0),
                     static_cast<GXTevSwapSel>(0));
    GXSetTevSwapModeTable(static_cast<GXTevSwapSel>(0), 0, 1, 2, 3);
    GXSetTevDirect(static_cast<GXTevStageID>(0));
    GXSetTevOrder(static_cast<GXTevStageID>(0), 0, lbl_80386E14, 0xff);

    if (!b4) {
        if (lbl_80386F5C[3] == 0) {
            GXSetTevColorIn(static_cast<GXTevStageID>(0), 8, 0xf, 2, 0xf);
            GXSetTevColorOp(static_cast<GXTevStageID>(0), 0xe, 0, 0, 1, 0);
            GXSetTevAlphaIn(static_cast<GXTevStageID>(0), 4, 7, 1, 7);
            GXSetTevAlphaOp(static_cast<GXTevStageID>(0), 0xe, 0, 0, 1, 0);
        } else {
            GXSetTevColorIn(static_cast<GXTevStageID>(0), 0xc, 8, 2, 0xf);
            GXSetTevColorOp(static_cast<GXTevStageID>(0), 0xe, 0, 0, 1, 0);
            GXSetTevKAlphaSel(static_cast<GXTevStageID>(0), 0);
            GXSetTevAlphaIn(static_cast<GXTevStageID>(0), 6, 4, 1, 7);
            GXSetTevAlphaOp(static_cast<GXTevStageID>(0), 0xe, 0, 0, 1, 0);
        }
    } else {
        if (lbl_80386F5C[3] == 0) {
            GXSetTevColorIn(static_cast<GXTevStageID>(0), 0xf, 2, 8, 0xf);
        } else {
            GXSetTevColorIn(static_cast<GXTevStageID>(0), 2, 0xf, 8, 0xf);
        }
        GXSetTevColorOp(static_cast<GXTevStageID>(0), 0, 0, 2, 1, 0);
        GXSetTevAlphaIn(static_cast<GXTevStageID>(0), 7, 7, 7, 1);
        GXSetTevAlphaOp(static_cast<GXTevStageID>(0), 0, 0, 0, 1, 0);
    }

    DrawGX_setZMode(0);
    DrawGX_setBlendMode(blendMode);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    int vtx = 0xa;
    if (lu) {
        vtx = 0xb;
    }
    DrawGX_setVtxState(vtx);
}

void DrawGX_clearEfb(const f32 mtx[3][4], bool colorUpdate, bool alphaUpdate,
                     bool texture, GXColor color, bool lu) {
    u8 prevColor = lbl_80384520.mColorUpdate;
    GXSetColorUpdate(colorUpdate);
    lbl_80384520.mColorUpdate = colorUpdate;

    u8 prevAlpha = lbl_80384520.mAlphaUpdate;
    GXSetAlphaUpdate(alphaUpdate);
    lbl_80384520.mAlphaUpdate = alphaUpdate;

    DrawGX_setMatChannels(1);
    GXSetCullMode(0);

    if (texture) {
        DrawGX_setMatTexGen(1);
        GXLoadTexObj(&lbl_80384170, lbl_80386E14);
    } else {
        DrawGX_setMatTexGen(0);
    }

    DrawGX_setMatIndirect();
    GXSetNumTevStages(1);
    GXSetTevDirect(static_cast<GXTevStageID>(0));
    SetTevColor(GX_TEV_REG_ID_1, color);
    GXSetTevSwapMode(static_cast<GXTevStageID>(0), static_cast<GXTevSwapSel>(0),
                     static_cast<GXTevSwapSel>(0));
    GXSetTevSwapModeTable(static_cast<GXTevSwapSel>(0), 0, 1, 2, 3);

    if (texture) {
        GXSetTevOrder(static_cast<GXTevStageID>(0), 0, lbl_80386E14, 0xff);
    } else {
        GXSetTevOrder(static_cast<GXTevStageID>(0), 0xff, 0xff, 0xff);
    }

    GXSetTevColorIn(static_cast<GXTevStageID>(0), 0xf, 0xf, 0xf, 2);
    GXSetTevColorOp(static_cast<GXTevStageID>(0), 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(static_cast<GXTevStageID>(0), 7, 7, 7, 1);
    GXSetTevAlphaOp(static_cast<GXTevStageID>(0), 0, 0, 0, 1, 0);
    GXSetAlphaCompare(7, 0, 1, 7, 0);

    if (texture) {
        GXSetZTexture(2, 0x16, 0);
        GXSetZCompLoc(0);
        DrawGX_setZMode(3);
    } else {
        DrawGX_setZMode(0);
    }

    DrawGX_setBlendMode(0xc);
    int vtx = 0xa;
    if (lu) {
        vtx = 0xb;
    }
    DrawGX_setVtxState(vtx);
    GXLoadPosMtxImm(mtx, 0);
    GXCallDisplayList(lbl_803840B0[16].mpList, lbl_803840B0[16].mLen);

    if (texture) {
        GXSetZTexture(0, 0x16, 0);
        GXSetZCompLoc(1);
    }

    GXSetAlphaUpdate(prevAlpha);
    lbl_80384520.mAlphaUpdate = prevAlpha;
    GXSetColorUpdate(prevColor);
    lbl_80384520.mColorUpdate = prevColor;
}

void DrawGX_setMatChannels(int colorChan) {
    switch (colorChan) {
    case 0:
        GXSetNumChans(1);
        GXSetCullMode(2);
        GXSetChanCtrl(4, 1, 0, 0, lbl_80385F78, 2, 1);
        GXSetChanCtrl(5, 0, 1, 1, 0, 0, 2);
        break;
    case 1:
        GXSetNumChans(1);
        GXSetCullMode(2);
        GXSetChanCtrl(4, 0, 0, 0, 0, 2, 1);
        GXSetChanCtrl(5, 0, 1, 1, 0, 0, 2);
        break;
    }
}

void DrawGX_setMatTexGen(int texGen) {
    switch (texGen) {
    case 0:
        GXSetNumTexGens(0);
        GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
        break;
    case 1:
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
        break;
    }
}

void DrawGX_setMatIndirect() {
    GXSetNumIndStages(0);
}

void DrawGX_setMatTev(int stage, int setting) {
    GXTevStageID id = static_cast<GXTevStageID>(stage);
    switch (setting) {
    case 0:
        GXSetTevDirect(id);
        GXSetTevOrder(id, 0xff, 0xff, 4);
        GXSetTevSwapMode(id, 0, 0);
        GXSetTevColorIn(id, 0xf, 0xf, 0xf, 0xa);
        GXSetTevColorOp(id, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(id, 7, 7, 7, 5);
        GXSetTevAlphaOp(id, 0, 0, 0, 1, 0);
        break;
    case 1:
        GXSetTevDirect(id);
        GXSetTevOrder(id, 0, lbl_80386E14, 4);
        GXSetTevSwapMode(id, 0, 0);
        GXSetTevColorIn(id, 0xf, 8, 0xa, 0xf);
        GXSetTevColorOp(id, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(id, 7, 4, 5, 7);
        GXSetTevAlphaOp(id, 0, 0, 0, 1, 0);
        break;
    }
}

void DrawGX_setMatPE(int zMode, int blend) {
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 1, 7, 0);
    DrawGX_setZMode(zMode);
    DrawGX_setBlendMode(blend);
}

void DrawGX_setVtxState(int vtxType) {
    GXClearVtxDesc();
    switch (vtxType) {
    case 0: {
        GXSetVtxAttrFmt(0, GX_ATTR_VTX_POS, 1, 3, 14);
        GXSetVtxAttrFmt(0, GX_ATTR_VTX_NRM, 0, 3, 14);
        static const s16 cubePositions[8][3] ALIGN(32) = {
            {-0x2000, 0x2000, -0x2000},  {-0x2000, 0x2000, 0x2000},
            {0x2000, 0x2000, 0x2000},    {0x2000, 0x2000, -0x2000},
            {-0x2000, -0x2000, -0x2000}, {-0x2000, -0x2000, 0x2000},
            {0x2000, -0x2000, 0x2000},   {0x2000, -0x2000, -0x2000},
        };
        static const s16 cubeNormals[6][3] ALIGN(32) = {
            {-0x4000, 0, 0}, {0x4000, 0, 0},  {0, -0x4000, 0},
            {0, 0x4000, 0},  {0, 0, -0x4000}, {0, 0, 0x4000},
        };
        GXSetArray(GX_ATTR_VTX_POS, cubePositions, 6);
        GXSetArray(GX_ATTR_VTX_NRM, cubeNormals, 6);
        GXSetVtxDesc(GX_ATTR_VTX_POS, 2);
        GXSetVtxDesc(GX_ATTR_VTX_NRM, 2);
        break;
    }
    case 2:
    case 3:
    case 4:
    case 5:
        GXSetVtxDesc(GX_ATTR_VTX_POS, 1);
        GXSetVtxDesc(GX_ATTR_VTX_NRM, 1);
        GXSetVtxAttrFmt(0, GX_ATTR_VTX_POS, 1, 4, 0);
        GXSetVtxAttrFmt(0, GX_ATTR_VTX_NRM, 0, 4, 0);
        break;
    case 6:
        GXSetVtxDesc(GX_ATTR_VTX_POS, 1);
        GXSetVtxDesc(GX_ATTR_VTX_NRM, 1);
        GXSetVtxDesc(GX_ATTR_VTX_CLR, 1);
        GXSetVtxAttrFmt(0, GX_ATTR_VTX_POS, 1, 4, 0);
        GXSetVtxAttrFmt(0, GX_ATTR_VTX_NRM, 0, 4, 0);
        GXSetVtxAttrFmt(0, GX_ATTR_VTX_CLR, 1, 5, 0);
        break;
    case 1:
        GXSetVtxDesc(GX_ATTR_VTX_POS, 1);
        GXSetVtxAttrFmt(0, GX_ATTR_VTX_POS, 1, 4, 0);
        break;
    case 7:
    case 8: {
        static const s16 quadPositions[4][2] ALIGN(32) = {
            {-0x2000, 0x2000},
            {0x2000, 0x2000},
            {0x2000, -0x2000},
            {-0x2000, -0x2000},
        };
        static const s16 quadNormals[1][3] ALIGN(32) = {{0, 0, 0x4000}};
        GXSetVtxDesc(GX_ATTR_VTX_POS, 2);
        GXSetVtxDesc(GX_ATTR_VTX_NRM, 2);
        if (vtxType == 7) {
            GXSetVtxDesc(GX_ATTR_VTX_TEX_COORD, 1);
        }
        GXSetVtxAttrFmt(0, GX_ATTR_VTX_POS, 0, 3, 14);
        GXSetVtxAttrFmt(0, GX_ATTR_VTX_NRM, 0, 3, 14);
        if (vtxType == 7) {
            GXSetVtxAttrFmt(0, GX_ATTR_VTX_TEX_COORD, 1, 4, 0);
        }
        GXSetArray(GX_ATTR_VTX_POS, quadPositions, 4);
        GXSetArray(GX_ATTR_VTX_NRM, quadNormals, 6);
        break;
    }
    case 9: {
        static const s16 quadPositions[4][3] ALIGN(32) = {
            {-0x2000, 0, -0x2000},
            {0x2000, 0, -0x2000},
            {0x2000, 0, 0x2000},
            {-0x2000, 0, 0x2000},
        };
        static const s16 quadNormals[1][3] ALIGN(32) = {{0, 0x4000, 0}};
        GXSetVtxDesc(GX_ATTR_VTX_POS, 2);
        GXSetVtxDesc(GX_ATTR_VTX_NRM, 2);
        GXSetVtxDesc(GX_ATTR_VTX_TEX_COORD, 1);
        GXSetVtxAttrFmt(0, GX_ATTR_VTX_POS, 1, 3, 14);
        GXSetVtxAttrFmt(0, GX_ATTR_VTX_NRM, 0, 3, 14);
        GXSetVtxAttrFmt(0, GX_ATTR_VTX_TEX_COORD, 1, 4, 0);
        GXSetArray(GX_ATTR_VTX_POS, quadPositions, 6);
        GXSetArray(GX_ATTR_VTX_NRM, quadNormals, 6);
        break;
    }
    case 10:
    case 11:
    case 12:
    case 13: {
        static const u8 screenPositions[4][2] ALIGN(32) = {
            {0, 1},
            {1, 1},
            {1, 0},
            {0, 0},
        };
        static const u8 screenPositionsLu[4][2] ALIGN(32) = {
            {0, 0},
            {1, 0},
            {1, 1},
            {0, 1},
        };
        bool leftUpper = vtxType == 11 || vtxType == 13;
        bool texture = vtxType == 10 || vtxType == 11;
        GXSetVtxDesc(GX_ATTR_VTX_POS, 2);
        if (texture) {
            GXSetVtxDesc(GX_ATTR_VTX_TEX_COORD, 2);
        }
        GXSetArray(GX_ATTR_VTX_POS, leftUpper ? screenPositionsLu : screenPositions, 2);
        if (texture) {
            GXSetArray(GX_ATTR_VTX_TEX_COORD, screenPositionsLu, 2);
        }
        GXSetVtxAttrFmt(0, GX_ATTR_VTX_POS, 0, 0, 0);
        if (texture) {
            GXSetVtxAttrFmt(0, GX_ATTR_VTX_TEX_COORD, 1, 0, 0);
        }
        break;
    }
    }
}

void DrawGX_initDL(EGG::Heap* heap) {
    static const u8 circleDivisions[] = {0x10, 0x20};

    u8 buffer[0x4000] ALIGN(32);

    OSInitFastCast();

    for (int i = 0; i < 18; i++) {
        DCInvalidateRange(buffer, sizeof(buffer));
        GXBeginDisplayList(buffer, sizeof(buffer));
        switch (i) {
        case 0:
            SetChanMatColor(4, lbl_80388B48);
            GXBegin(0xa8, 0, 2);
            GXPosition3f32(0.0f, 0.0f, 0.0f);
            GXPosition3f32(1.0f, 0.0f, 0.0f);
            SetChanMatColor(4, lbl_80388B4C);
            GXBegin(0xa8, 0, 2);
            GXPosition3f32(0.0f, 0.0f, 0.0f);
            GXPosition3f32(0.0f, 1.0f, 0.0f);
            SetChanMatColor(4, lbl_80388B50);
            GXBegin(0xa8, 0, 2);
            GXPosition3f32(0.0f, 0.0f, 0.0f);
            GXPosition3f32(0.0f, 0.0f, 1.0f);
            break;
        case 1:
            GXBegin(0x80, 0, 6 * 4);
            DrawQuadNormal(1, 5, 4, 0, 0);
            DrawQuadNormal(3, 7, 6, 2, 1);
            DrawQuadNormal(5, 6, 7, 4, 2);
            DrawQuadNormal(3, 2, 1, 0, 3);
            DrawQuadNormal(0, 4, 7, 3, 4);
            DrawQuadNormal(2, 6, 5, 1, 5);
            break;
        case 2:
            DrawQuadLineStripNormal(1, 5, 4, 0, 0);
            DrawQuadLineStripNormal(3, 7, 6, 2, 1);
            DrawQuadLineStripNormal(5, 6, 7, 4, 2);
            DrawQuadLineStripNormal(3, 2, 1, 0, 3);
            break;
        case 3:
            GXDrawSphere(4, 8);
            break;
        case 4:
            GXDrawSphere(8, 16);
            break;
        case 5:
        case 6: {
            u16 points = circleDivisions[i - 5] + 1;
            f32 step = 2.0f * DRAW_GX_PI / (points - 1);
            GXBegin(0xb0, 0, points);
            for (int j = 0; j < points; j++) {
                GXPosition3f32(0.5f * nw4r::math::CosRad(step * j),
                               0.5f * nw4r::math::SinRad(step * j), 0.0f);
            }
            break;
        }
        case 9:
        case 10: {
            u16 points = circleDivisions[i - 9] + 1;
            f32 step = 2.0f * DRAW_GX_PI / (points - 1);
            GXBegin(0x98, 0, static_cast<u16>(points * 2));
            for (int j = 0; j < points; j++) {
                f32 x = 0.5f * nw4r::math::SinRad(step * j);
                f32 z = 0.5f * nw4r::math::CosRad(step * j);
                GXPosition3f32(x, -0.5f, z);
                GXPosition3f32(2.0f * x, 0.0f, 2.0f * z);
                GXPosition3f32(x, 0.5f, z);
                GXPosition3f32(2.0f * x, 0.0f, 2.0f * z);
            }
            nw4r::math::MTX34 mtx ALIGN(8);
            PSMTXTrans(mtx, 0.0f, 0.5f, 0.0f);
            fn_8021A1B8(mtx, 0.0f, circleDivisions[i - 9]);

            PSMTXIdentity(mtx);
            PSMTXRotRad(mtx, 'z', DRAW_GX_PI);
            PSMTXTransApply(mtx, mtx, 0.0f, -0.5f, 0.0f);
            fn_8021A1B8(mtx, 0.0f, circleDivisions[i - 9]);
            break;
        }
        case 11:
        case 12: {
            nw4r::math::MTX34 mtx ALIGN(8);
            PSMTXIdentity(mtx);
            fn_8021A1B8(mtx, 1.0f, circleDivisions[i - 11]);
            PSMTXRotRad(mtx, 'z', DRAW_GX_PI);
            fn_8021A1B8(mtx, 0.0f, circleDivisions[i - 11]);
            break;
        }
        case 7:
        case 8: {
            nw4r::math::MTX34 mtx ALIGN(8);
            PSMTXIdentity(mtx);
            PSMTXRotRad(mtx, 'x', DRAW_GX_PI / 2.0f);
            fn_8021A1B8(mtx, 0.0f, circleDivisions[i - 7]);
            break;
        }
        case 13:
        case 14:
            GXBegin(0x80, 0, 4);
            GXPosition2x8(0, 0);
            if (i == 13) {
                GXTexCoord2f32(0.0f, 0.0f);
            }
            GXPosition2x8(1, 0);
            if (i == 13) {
                GXTexCoord2f32(lbl_80385F7C, 0.0f);
            }
            GXPosition2x8(2, 0);
            if (i == 13) {
                GXTexCoord2f32(lbl_80385F7C, lbl_80385F7C);
            }
            GXPosition2x8(3, 0);
            if (i == 13) {
                WriteTexCoord(0.0f, lbl_80385F7C);
            }
            break;
        case 15:
            GXBegin(0xb0, 0, 5);
            GXPosition3f32(-0.5f, 0.5f, 0.0f);
            GXPosition3f32(0.5f, 0.5f, 0.0f);
            GXPosition3f32(0.5f, -0.5f, 0.0f);
            GXPosition3f32(-0.5f, -0.5f, 0.0f);
            GXPosition3f32(-0.5f, 0.5f, 0.0f);
            break;
        case 16:
        case 17:
            GXBegin(0x80, 0, 4);
            GXPosition1x8(0);
            if (i == 16) {
                GXPosition1x8(0);
            }
            GXPosition1x8(1);
            if (i == 16) {
                GXPosition1x8(1);
            }
            GXPosition1x8(2);
            if (i == 16) {
                GXPosition1x8(2);
            }
            GXPosition1x8(3);
            if (i == 16) {
                GXPosition1x8(3);
            }
            break;
        default:
            break;
        }

        u32 size = GXEndDisplayList();
        lbl_803840B0[i].mLen = size;
        u8* data = new (heap, 0x20) u8[size];
        lbl_803840B0[i].mpList = data;
        for (u32 j = 0; j < size; j++) {
            data[j] = buffer[j];
        }
        DCFlushRange(data, size);
    }
    lbl_80386E10 |= 1;
}

void DrawGX_drawDL_8021BFF0(int dl, const f32 mtx[3][4]) {
    GXLoadPosMtxImm(mtx, 0);
    GXLoadNrmMtxImm(mtx, 0);
    GXCallDisplayList(lbl_803840B0[dl].mpList, lbl_803840B0[dl].mLen);
}

void DrawGX_drawDL_8021C058(int dl, const f32 mtx[3][4], GXColor color) {
    GXLoadPosMtxImm(mtx, 0);
    GXLoadNrmMtxImm(mtx, 0);
    SetChanMatColor(4, color);
    GXCallDisplayList(lbl_803840B0[dl].mpList, lbl_803840B0[dl].mLen);
}

static const DrawGXZMode lbl_80257558[] = {
    {false, 7, false}, {true, 3, true}, {true, 3, false}, {true, 7, true},
};

void DrawGX_setZMode(int zMode) {
    GXSetZMode(lbl_80257558[zMode].mTest, lbl_80257558[zMode].mCompare,
               lbl_80257558[zMode].mUpdate);
}

static const DrawGXBlendMode lbl_80257588[] = {
    {1, 4, 5, 0},
    {1, 5, 4, 0},
    {1, 1, 1, 0},
    {1, 4, 1, 0},
    {1, 2, 1, 0},
    {1, 3, 1, 0},
    {3, 1, 1, 0},
    {1, 0, 2, 0},
    {1, 0, 3, 0},
    {1, 1, 0, 0},
    {1, 6, 7, 0},
    {1, 7, 6, 0},
    {0, 1, 1, 0},
};

void DrawGX_setBlendMode(int blend) {
    GXSetBlendMode(lbl_80257588[blend].mBlendMode, lbl_80257588[blend].mSrc,
                   lbl_80257588[blend].mDst, lbl_80257588[blend].mLogicOp);
}

void DrawGX_setupTranslucent(int frontFace) {
    GXSetZMode(lbl_80257558[2].mTest, lbl_80257558[2].mCompare,
               lbl_80257558[2].mUpdate);
    int cull = 1;
    if (frontFace == 0) {
        cull = 2;
    }
    GXSetCullMode(cull);

    int type = 3;
    if (lbl_80386F5C[3] == 0) {
        type = 1;
    }
    GXSetBlendMode(type, 1, 1, 5);
}

void DrawGX_setCull(int frontFace) {
    int cull = 2;
    if (frontFace == 0) {
        cull = 1;
    }
    GXSetCullMode(cull);

    int type = 1;
    if (lbl_80386F5C[3] == 0) {
        type = 3;
    }
    GXSetBlendMode(type, 1, 1, 5);
}

void DrawGX_SetupZWeirdThenCB(int frontFace) {
    GXSetZMode(1, 6, 0);
    int cull = 2;
    if (frontFace == 0) {
        cull = 1;
    }
    GXSetCullMode(cull);

    int type = 3;
    if (lbl_80386F5C[3] == 0) {
        type = 1;
    }
    GXSetBlendMode(type, 1, 1, 5);
}

void DrawGX_SetCUllReverseandBlend(int frontFace) {
    int cull = 1;
    if (frontFace == 0) {
        cull = 2;
    }
    GXSetCullMode(cull);

    int type = 1;
    if (lbl_80386F5C[3] == 0) {
        type = 3;
    }
    GXSetBlendMode(type, 1, 1, 5);
}
}

// The class is all static; its one instance only leaves an empty initializer.
struct DrawGX {
    DrawGX() {}
};
static DrawGX sDrawGX;
