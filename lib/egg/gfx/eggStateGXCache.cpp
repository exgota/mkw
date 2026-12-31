// StateGX cached setters. Adapted from the CC0 eggStateGX.cpp in ogws.
#include <egg/gfx/eggStateGXInternal.hpp>

extern "C" {
static inline void GXSetColorUpdate_(bool enable) {
  GXSetColorUpdate(enable);
  lbl_80384520.colorUpdate = enable;
}

static inline void GXSetAlphaUpdate_(bool enable) {
  GXSetAlphaUpdate(enable);
  lbl_80384520.alphaUpdate = enable;
}

static inline void GXSetDither_(bool enable) {
  GXSetDither(enable);
  lbl_80384520.dither = enable;
}

static inline void GXSetDstAlpha_(bool enable, u8 alpha) {
  GXSetDstAlpha(enable, alpha);
  lbl_80384520.dstAlphaEnable = enable;
  lbl_80384520.dstAlpha = alpha;
}

// resetGXCache
void StateGX_resetCachedState() {
  lbl_80384520.flags = 0;

  GXSetColorUpdate_(true);
  GXSetAlphaUpdate_(true);
  GXSetDither_(true);
  GXSetDstAlpha_(false, 0);
}

// setPixelFormatGX
void StateGX_setPixelFmt(int pixFormat, int zFmt16) {
  if ((lbl_80385FB8 & cFlag_EnableCache) &&
          (lbl_80386F54 != pixFormat || lbl_80386F58 != zFmt16) ||
      !(lbl_80385FB8 & cFlag_EnableCache)) {
    GXSetPixelFmt(pixFormat, zFmt16);
    GXSetColorUpdate(lbl_80384520.colorUpdate);
    GXSetAlphaUpdate(lbl_80384520.alphaUpdate);
  }

  lbl_80386F54 = pixFormat;
  lbl_80386F58 = zFmt16;
}

// GXSetProjection_
void StateGX_setProjection(f32 mtx[3][4], int type) {
  switch (type) {
  case 0: {
    f32 proj[7] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    proj[1] = mtx[0][0];
    proj[2] = mtx[0][2];
    proj[3] = mtx[1][1];
    proj[4] = mtx[1][2];
    proj[5] = mtx[2][2];
    proj[6] = mtx[2][3];
    StateGX_ChangeProjectionv(proj);
    break;
  }
  case 1: {
    f32 proj[7] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    proj[1] = mtx[0][0];
    proj[2] = mtx[0][3];
    proj[3] = mtx[1][1];
    proj[4] = mtx[1][3];
    proj[5] = mtx[2][2];
    proj[6] = mtx[2][3];
    StateGX_ChangeProjectionv(proj);
    break;
  }
  }
}

void StateGX_ChangeProjectionv(const f32* proj) {
  f32 old[7];
  GXGetProjectionv(old);

  if (lbl_80384520.flags & cCacheFlag_ProjectionV) {
    if (proj[0] == old[0] && proj[1] == old[1] && proj[2] == old[2] &&
        proj[3] == old[3] && proj[4] == old[4] && proj[5] == old[5] &&
        proj[6] == old[6]) {
      return;
    }
  }

  GXSetProjectionv(proj);

  if (lbl_80385FB8 & cFlag_EnableCache) {
    lbl_80384520.flags |= cCacheFlag_ProjectionV;
  }
}

// GXSetViewport_
void StateGX_setViewport(f32 left, f32 top, f32 width, f32 height, f32 nearZ,
                 f32 farZ) {
  f32 old[6];
  GXGetViewportv(old);

  if (lbl_80384520.flags & cCacheFlag_Viewport) {
    if (left == old[0] && top == old[1] && width == old[2] &&
        height == old[3] && nearZ == old[4] && farZ == old[5]) {
      return;
    }
  }

  GXSetViewport(left, top, width, height, nearZ, farZ);

  if (lbl_80385FB8 & cFlag_EnableCache) {
    lbl_80384520.flags |= cCacheFlag_Viewport;
  }
}

// GXSetScissor_
void StateGX_setScissor(u32 s0, u32 s1, u32 s2, u32 s3) {
  u32 height, width, top, left;
  GXGetScissor(&left, &top, &width, &height);

  if (lbl_80384520.flags & cCacheFlag_Scissor) {
    if (s0 == left && s1 == top && s2 == width && s3 == height) {
      return;
    }
  }

  GXSetScissor(s0, s1, s2, s3);

  if (lbl_80385FB8 & cFlag_EnableCache) {
    lbl_80384520.flags |= cCacheFlag_Scissor;
  }
}

// GXSetScissorBoxOffset_
void StateGX_setScissorBoxOffset(int b0, int b1) {
  if (lbl_80384520.flags & cCacheFlag_ScissorBox) {
    if (b0 == lbl_80384520.scissorX && b1 == lbl_80384520.scissorY) {
      return;
    }
  }

  GXSetScissorBoxOffset(b0, b1);

  lbl_80384520.scissorX = b0;
  lbl_80384520.scissorY = b1;

  if (lbl_80385FB8 & cFlag_EnableCache) {
    lbl_80384520.flags |= cCacheFlag_ScissorBox;
  }
}
} // extern "C"
