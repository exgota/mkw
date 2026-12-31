#pragma explicit_zero_data on
extern "C" {
}
#pragma explicit_zero_data reset

// StateGX indirect, texture and texgen reset. Adapted from the CC0 eggStateGX.cpp in ogws.
#include <egg/gfx/eggStateGXInternal.hpp>

namespace {

const f32 sIdentityMtx[3][4] = {{1.0f, 0.0f, 0.0f, 0.0f},
                                {0.0f, 1.0f, 0.0f, 0.0f},
                                {0.0f, 0.0f, 1.0f, 0.0f}};

const f32 sIndTexMtxOffset[2][3] = {{0.5f, 0.0f, 0.0f}, {0.0f, 0.5f, 0.0f}};

} // namespace

extern "C" {
// resetIndirect
void StateGX_resetIndirect() {
  GXSetNumIndStages(0);

  for (u32 i = 0; i < 3; i++) {
    GXSetIndTexMtx(i + 1, sIndTexMtxOffset, 1);
  }

  for (u32 i = 0; i < 4; i++) {
    GXSetIndTexCoordScale(i, 0, 0);
  }
}

// resetTexture
void StateGX_resetTextures() {
  GXLoadTexObj(&lbl_80384500, 0);
  GXLoadTexObj(&lbl_80384500, 1);
  GXLoadTexObj(&lbl_80384500, 2);
  GXLoadTexObj(&lbl_80384500, 3);
  GXLoadTexObj(&lbl_80384500, 4);
  GXLoadTexObj(&lbl_80384500, 5);
  GXLoadTexObj(&lbl_80384500, 6);
  GXLoadTexObj(&lbl_80384500, 7);
}

// resetTexGen
void StateGX_resetTexCoordGen() {
  GXSetNumTexGens(1);

  for (u32 i = 0; i < 10; i++) {
    GXLoadTexMtxImm(sIdentityMtx, 30 + i * 3, 0);
  }

  for (u32 i = 0; i < 8; i++) {
    GXSetTexCoordGen2(i, 1, 4, 60, 0, 125);
    GXSetTexCoordScaleManually(i, 0, 0, 0);
    GXSetTexCoordBias(i, 0, 0);
  }
}
} // extern "C"
