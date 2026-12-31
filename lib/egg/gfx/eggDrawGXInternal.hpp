#ifndef EGG_DRAW_GX_INTERNAL_HPP
#define EGG_DRAW_GX_INTERNAL_HPP
// Helpers of EGG::DrawGX, adapted from the CC0 ss egg/gfx/eggDrawGX.cpp.
// MKW's method names are unknown, so they keep their address symbols.

#include <rvl/gx/gxAttr.h>
#include <rvl/gx/gxBump.h>
#include <rvl/gx/gxGeometry.h>
#include <rvl/gx/gxLight.h>
#include <rvl/gx/gxPixel.h>
#include <rvl/gx/gxTev.h>
#include <rvl/gx/gxTransform.h>

struct DrawGXDisplayList {
    void* mpList; // at 0x0
    u32 mLen;     // at 0x4
};

struct DrawGXZMode {
    u8 mTest;     // at 0x0
    u32 mCompare; // at 0x4
    u8 mUpdate;   // at 0x8
};

struct DrawGXBlendMode {
    u32 mBlendMode; // at 0x0
    u32 mSrc;       // at 0x4
    u32 mDst;       // at 0x8
    u32 mLogicOp;   // at 0xC
};

extern "C" {
extern u8 lbl_80386F5C[4]; // alpha/color update flags

void DrawGX_setMatChannels(int colorChan);
void DrawGX_setMatTexGen(int texGen);
void DrawGX_setMatIndirect();
void DrawGX_setMatTev(int stage, int setting);
void DrawGX_setMatPE(int zMode, int blend);
void DrawGX_setVtxState(int vtxType);
void DrawGX_setZMode(int zMode);
void DrawGX_setBlendMode(int blend);
}

#endif
