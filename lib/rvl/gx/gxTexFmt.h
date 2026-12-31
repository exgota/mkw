#pragma once

#include <rk_types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum _GXTexFmt {
  GX_TF_RGB565 = 4,
  GX_TF_RGBA8 = 6,
} GXTexFmt;

u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod);

#ifdef __cplusplus
}
#endif
