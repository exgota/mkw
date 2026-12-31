#include <rk_types.h>

static inline u32 CXiConvertEndian_(u32 val) {
    return ((val & 0xFF000000) >> 24) | ((val & 0x00FF0000) >> 8) |
           ((val & 0x0000FF00) << 8) | ((val & 0x000000FF) << 24);
}

u32 CXGetUncompressedSize(const void* src) {
    u32 size = CXiConvertEndian_(*(const u32*)src) >> 8;
    if (size == 0) {
        size = CXiConvertEndian_(*((const u32*)src + 1));
    }
    return size;
}
