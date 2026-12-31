#include "nw4r/math/mathTypes.hpp"

#ifdef __MWERKS__
extern "C" {
extern const f32 lbl_80387EA8;
extern const f32 lbl_80387EAC;
}
#endif

namespace nw4r {
namespace math {

#ifdef __MWERKS__
MTX44* MTX44Identity(register MTX44* pMtx) {
  register f32 c_zero = lbl_80387EA8;
  register f32 c_one = lbl_80387EAC;
  register f32 c_01, c_10;

  asm {
    ps_merge01 c_01, c_zero, c_one
    ps_merge10 c_10, c_one, c_zero

    psq_st c_zero, 0x08(pMtx), 0, 0
    psq_st c_zero, 0x18(pMtx), 0, 0
    psq_st c_zero, 0x20(pMtx), 0, 0
    psq_st c_01,   0x10(pMtx), 0, 0
    psq_st c_10,   0x00(pMtx), 0, 0
    psq_st c_10,   0x28(pMtx), 0, 0
    psq_st c_zero, 0x30(pMtx), 0, 0
    psq_st c_01,   0x38(pMtx), 0, 0
  }

  return pMtx;
}

MTX44* MTX44Copy(register MTX44* pDst, register const MTX44* pSrc) {
  register f32 row0a, row0b;
  register f32 row1a, row1b;
  register f32 row2a, row2b;
  register f32 row3a, row3b;

  asm {
    psq_l row0a, 0x00(pSrc), 0, 0
    psq_l row0b, 0x08(pSrc), 0, 0
    psq_l row1a, 0x10(pSrc), 0, 0
    psq_l row1b, 0x18(pSrc), 0, 0
    psq_l row2a, 0x20(pSrc), 0, 0
    psq_l row2b, 0x28(pSrc), 0, 0
    psq_l row3a, 0x30(pSrc), 0, 0
    psq_l row3b, 0x38(pSrc), 0, 0

    psq_st row0a, 0x00(pDst), 0, 0
    psq_st row0b, 0x08(pDst), 0, 0
    psq_st row1a, 0x10(pDst), 0, 0
    psq_st row1b, 0x18(pDst), 0, 0
    psq_st row2a, 0x20(pDst), 0, 0
    psq_st row2b, 0x28(pDst), 0, 0
    psq_st row3a, 0x30(pDst), 0, 0
    psq_st row3b, 0x38(pDst), 0, 0
  }

  return pDst;
}
#else
MTX44* MTX44Identity(MTX44* pMtx) {
  pMtx->mtx[0][0] = 1.0f;
  pMtx->mtx[0][1] = 0.0f;
  pMtx->mtx[0][2] = 0.0f;
  pMtx->mtx[0][3] = 0.0f;

  pMtx->mtx[1][0] = 0.0f;
  pMtx->mtx[1][1] = 1.0f;
  pMtx->mtx[1][2] = 0.0f;
  pMtx->mtx[1][3] = 0.0f;

  pMtx->mtx[2][0] = 0.0f;
  pMtx->mtx[2][1] = 0.0f;
  pMtx->mtx[2][2] = 1.0f;
  pMtx->mtx[2][3] = 0.0f;

  pMtx->mtx[3][0] = 0.0f;
  pMtx->mtx[3][1] = 0.0f;
  pMtx->mtx[3][2] = 0.0f;
  pMtx->mtx[3][3] = 1.0f;

  return pMtx;
}

MTX44* MTX44Copy(MTX44* pDst, const MTX44* pSrc) {
  if (pDst != pSrc) {
    MTX44 tmp = *pSrc;
    *pDst = tmp;
  }
  return pDst;
}
#endif

} // namespace math
} // namespace nw4r
