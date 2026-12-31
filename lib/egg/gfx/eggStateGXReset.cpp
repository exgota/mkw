// StateGX::resetGX and resetVtx. Adapted from the CC0 eggStateGX.cpp in ogws.
#include <egg/gfx/eggStateGXInternal.hpp>

extern "C" {
// resetGX
void StateGX_resetGX() {
  if (!(lbl_80385FB8 & cFlag_SkipReset)) {
    StateGX_resetVtx();
    StateGX_resetIndirect();
    StateGX_resetChannels();
    StateGX_resetTextures();
    StateGX_resetTexCoordGen();
    StateGX_resetTevs();
    StateGX_resetPE();
  }
  StateGX_resetCachedState();
}

// resetVtx
void StateGX_resetVtx() {
  GXSetVtxAttrFmt(0, 9, 1, 4, 0);
  GXSetVtxAttrFmt(0, 10, 0, 4, 0);
  GXSetVtxAttrFmt(0, 11, 1, 5, 0);
  GXSetVtxAttrFmt(0, 12, 1, 5, 0);
  GXSetVtxAttrFmt(0, 13, 1, 3, 7);
  GXSetVtxAttrFmt(0, 14, 1, 3, 7);
  GXSetVtxAttrFmt(0, 15, 1, 3, 7);
  GXSetVtxAttrFmt(0, 16, 1, 3, 7);
  GXSetVtxAttrFmt(0, 17, 1, 3, 7);
  GXSetVtxAttrFmt(0, 18, 1, 3, 7);
  GXSetVtxAttrFmt(0, 19, 1, 3, 7);
  GXSetVtxAttrFmt(0, 20, 1, 3, 7);
}
} // extern "C"
