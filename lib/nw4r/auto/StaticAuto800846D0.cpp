#define NW4R_UT_COLOR_COPY_BY_CHANNEL
#include <nw4r/lyt/lyt_common.h>
#include "rvl/GX.h"

namespace nw4r {
namespace lyt {
namespace detail {

namespace {
inline ut::Color MultipleAlphaInline(ut::Color col, u8 alpha) {
    ut::Color ret(col.ToU32ref());
    if (alpha != 0xFF) {
        ret.a = (col.a * alpha) / 0xFF;
    }
    return ret;
}

inline void MultipleAlphaArray(ut::Color *dst, const ut::Color *src, u8 alpha) {
    for (int i = 0; i < TEXCOORD_VTX_COUNT; i++) {
        dst[i] = MultipleAlphaInline(src[i], alpha);
    }
}
} // namespace

void SetVertexFormat(bool bModulate, u8 texCoordNum) {
    GXClearVtxDesc();

    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    if (bModulate) {
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    }

    for (int i = 0; i < texCoordNum; i++) {
        GXSetVtxDesc((GXAttr)(GX_VA_TEX0 + i), GX_DIRECT);
    }

    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
    if (bModulate) {
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    }

    for (int i = 0; i < texCoordNum; i++) {
        GXSetVtxAttrFmt(GX_VTXFMT0, (GXAttr)(GX_VA_TEX0 + i), GX_TEX_ST, GX_F32, 0);
    }
}

void DrawQuad(
    const math::VEC2 &basePt, const Size &size, u8 texCoordNum, const TexCoordData *texCoords,
    const ut::Color *vtxColors
) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);

    GXPosition2f32(basePt.x, basePt.y);
    if (vtxColors != NULL) {
        GXColor1u32(vtxColors[0]);
    }
    for (int i = 0; i < texCoordNum; i++) {
        GXTexCoord2f32(texCoords[i][0].x, texCoords[i][0].y);
    }

    GXPosition2f32(basePt.x + size.width, basePt.y);
    if (vtxColors != NULL) {
        GXColor1u32(vtxColors[1]);
    }
    for (int i = 0; i < texCoordNum; i++) {
        GXTexCoord2f32(texCoords[i][1].x, texCoords[i][1].y);
    }

    GXPosition2f32(basePt.x + size.width, basePt.y - size.height);
    if (vtxColors != NULL) {
        GXColor1u32(vtxColors[3]);
    }
    for (int i = 0; i < texCoordNum; i++) {
        GXTexCoord2f32(texCoords[i][3].x, texCoords[i][3].y);
    }

    GXPosition2f32(basePt.x, basePt.y - size.height);
    if (vtxColors != NULL) {
        GXColor1u32(vtxColors[2]);
    }
    for (int i = 0; i < texCoordNum; i++) {
        GXTexCoord2f32(texCoords[i][2].x, texCoords[i][2].y);
    }
}

void DrawQuad(
    const math::VEC2 &basePt, const Size &size, u8 texCoordNum, const TexCoordData *texCoords,
    const ut::Color *vtxColors, u8 alpha
) {
    ut::Color wkVtxColors[4];
    if (vtxColors != NULL) {
        MultipleAlphaArray(wkVtxColors, vtxColors, alpha);
    }
    DrawQuad(basePt, size, texCoordNum, texCoords, vtxColors ? wkVtxColors : NULL);
}

} // namespace detail
} // namespace lyt
} // namespace nw4r
