// StateGX::initialize and flag getters. Adapted from the CC0 eggStateGX.cpp in ogws.
#include <egg/gfx/eggStateGXInternal.hpp>

extern "C" {
u32 lbl_80385FB0 = 4;
s32 lbl_80385FB4 = -1;
u16 lbl_80385FB8 = 0x20;
nw4r::g3d::tmem::TMemLayout lbl_80385FBC = nw4r::g3d::tmem::TMEM_LAYOUT_1;

bool fn_80240E00() { return (lbl_80385FB0 & 4) != 0; }

bool EGG_EGG__GlobalScreenCapture__AsRGB565() { return (lbl_80385FB0 & 8) != 0; }

// initialize
void StateGX_initialize() {
  GXInitTexObj(&lbl_80384500, lbl_80384540, 4, 4, 3, 0, 0, 0);
  GXInitTexObjLOD(&lbl_80384500, 1, 1, lbl_803890EC, lbl_803890EC,
                  lbl_803890EC, 0, 0, 0);
  lbl_80385FB8 &= ~cFlag_EnableCache;
  GXInvalidateTexAll();
  StateGX_initFrame();
  lbl_80385FBC = nw4r::g3d::tmem::TMEM_LAYOUT_1;
  nw4r::g3d::tmem::SetTMemLayout(nw4r::g3d::tmem::TMEM_LAYOUT_1);
}
} // extern "C"

// Shared GX state storage (zero-initialized sbss).
extern "C" {
u16 lbl_80386F48;
u16 lbl_80386F4A;
int lbl_80386F4C;
int lbl_80386F50;
int lbl_80386F54;
int lbl_80386F58;
u8 lbl_80386F5C[4];
}
