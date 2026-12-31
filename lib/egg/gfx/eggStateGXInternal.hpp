// GX state cache internals. Adapted from the CC0 eggStateGX.cpp in ogws.
#ifndef EGG_STATE_GX_INTERNAL_HPP
#define EGG_STATE_GX_INTERNAL_HPP

#include <rk_types.h>

struct TexObj {
  u32 data[8];
};

typedef f32 ConstMtx34[3][4];
typedef f32 ConstMtx23[2][3];

struct StateGXCache {
  u32 flags;
  s32 scissorX;
  s32 scissorY;
  u8 colorUpdate;
  u8 alphaUpdate;
  u8 dither;
  u8 dstAlphaEnable;
  u8 dstAlpha;
  u8 pad[0x0f];
};

enum {
  cFlag_SkipReset = 0x01,
  cFlag_EnableTMem = 0x10,
  cFlag_EnableCache = 0x20,
  cFlag_40 = 0x40
};

enum {
  cCacheFlag_ProjectionV = 0x1,
  cCacheFlag_Viewport = 0x2,
  cCacheFlag_Scissor = 0x4,
  cCacheFlag_ScissorBox = 0x8
};

namespace nw4r {
namespace g3d {
void G3dReset();
namespace tmem {
enum TMemLayout { TMEM_LAYOUT_0, TMEM_LAYOUT_1 };
void SetTMemLayout(TMemLayout layout);
} // namespace tmem
} // namespace g3d
} // namespace nw4r

extern "C" {
void GXInitTexObj(TexObj*, void*, u16, u16, int, int, int, u8);
void GXInitTexObjLOD(TexObj*, int, int, f32, f32, f32, u8, u8, int);
void GXLoadTexObj(TexObj*, int);
void GXInvalidateTexAll();
void GXInvalidateVtxCache();
void GXSetCurrentMtx(u32);
void GXSetCoPlanar(u8);
void GXSetClipMode(int);
void GXSetVtxAttrFmt(int, int, int, int, u8);
void GXSetNumChans(u8);
void GXSetCullMode(int);
void GXSetChanCtrl(int, u8, int, int, u32, int, int);
void GXSetNumIndStages(u8);
void GXSetIndTexMtx(int, const ConstMtx23, s8);
void GXSetIndTexCoordScale(int, int, int);
void GXLoadTexMtxImm(const ConstMtx34, u32, int);
void GXSetNumTexGens(u8);
void GXSetTexCoordGen2(int, int, int, u32, u8, u32);
void GXSetTexCoordScaleManually(int, u8, u16, u16);
void GXSetTexCoordBias(int, u8, u8);
void GXSetNumTevStages(u8);
void GXSetTevDirect(int);
void GXSetTevOrder(int, int, int, int);
void GXSetTevColorIn(int, int, int, int, int);
void GXSetTevColorOp(int, int, int, int, u8, int);
void GXSetTevAlphaIn(int, int, int, int, int);
void GXSetTevAlphaOp(int, int, int, int, u8, int);
void GXSetTevSwapMode(int, int, int);
void GXSetTevSwapModeTable(int, int, int, int, int);
void GXSetBlendMode(int, int, int, int);
void GXSetAlphaCompare(int, u8, int, int, u8);
void GXSetZMode(u8, int, u8);
void GXSetFogRangeAdj(u8, u16, const void*);
void GXSetZCompLoc(u8);
void GXSetDstAlpha(u8, u8);
void GXSetColorUpdate(u8);
void GXSetAlphaUpdate(u8);
void GXSetDither(u8);
void GXSetPixelFmt(int, int);
void GXGetProjectionv(f32*);
void GXSetProjectionv(const f32*);
void GXGetViewportv(f32*);
void GXSetViewport(f32, f32, f32, f32, f32, f32);
void GXGetScissor(u32*, u32*, u32*, u32*);
void GXSetScissor(u32, u32, u32, u32);
void GXSetScissorBoxOffset(s32, s32);

extern u32 lbl_80385FB0;
extern u16 lbl_80385FB8;
extern nw4r::g3d::tmem::TMemLayout lbl_80385FBC;
extern int lbl_80386F4C;
extern int lbl_80386F50;
extern int lbl_80386F54;
extern int lbl_80386F58;
extern TexObj lbl_80384500;
extern u8 lbl_80384540[];
extern StateGXCache lbl_80384520;

extern const f32 lbl_803890EC;

void StateGX_initFrame();
void StateGX_resetGX();
void StateGX_resetVtx();
void StateGX_resetChannels();
void StateGX_resetIndirect();
void StateGX_resetTextures();
void StateGX_resetTexCoordGen();
void StateGX_resetTevs();
void StateGX_resetPE();
void StateGX_resetCachedState();
void StateGX_setPixelFmt(int pixFormat, int zFmt16);
void StateGX_ChangeProjectionv(const f32* proj);
void StateGX_setProjection(f32 mtx[3][4], int type);
} // extern "C"

#endif
