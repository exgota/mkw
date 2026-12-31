#include "nw4r/g3d.h" // IWYU pragma: export

#ifdef __MWERKS__
extern "C" const f32 lbl_80387C40;
#else
#include <string.h>
#endif

namespace nw4r {
namespace g3d {
namespace detail {

void Copy32ByteBlocks(void *pDst, const void *pSrc, u32 size) {
    f64 *dst = static_cast<f64 *>(pDst);
    const f64 *src = static_cast<const f64 *>(pSrc);

    for (size >>= 5; size > 0; size--) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst += 4;
        src += 4;
    }
}

#ifdef __MWERKS__
void ZeroMemory32ByteBlocks(register void *pDst, register u32 size) {
    register f32 zero = lbl_80387C40;

    for (size >>= 5; size > 0; size--) {
        asm {
            psq_st zero,  0(pDst), 0, 0
            psq_st zero,  8(pDst), 0, 0
            psq_st zero, 16(pDst), 0, 0
            psq_st zero, 24(pDst), 0, 0
        }

        pDst = static_cast<u8 *>(pDst) + 32;
    }
}
#else
void ZeroMemory32ByteBlocks(void *pDst, u32 size) {
    memset(pDst, 0, size & ~31u);
}
#endif

} // namespace detail
} // namespace g3d
} // namespace nw4r

#ifdef __MWERKS__
extern "C" void detail_ZeroMemory16ByteBlocks(register void *pDst, register u32 size) {
    register f32 zero = lbl_80387C40;

    for (size >>= 4; size > 0; size--) {
        asm {
            psq_st zero,  0(pDst), 0, 0
            psq_st zero,  8(pDst), 0, 0
        }

        pDst = static_cast<u8 *>(pDst) + 16;
    }
}
#else
extern "C" void detail_ZeroMemory16ByteBlocks(void *pDst, u32 size) {
    memset(pDst, 0, size & ~15u);
}
#endif
