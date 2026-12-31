#pragma once

#include <rk_types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct DARCHFileInfo {
  const char* path;
  void* data;
  u32 size;
} DARCHFileInfo;

u32 DARCHGetArcSize(const DARCHFileInfo* fileInfo, u32 fileCount);
BOOL DARCHCreate(void* arcBuf, u32 arcSize, const DARCHFileInfo* fileInfo,
                 u32 fileCount);

#ifdef __cplusplus
}
#endif
