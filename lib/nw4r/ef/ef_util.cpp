// MtxGetScale uses the refined FInv of the later library revision.
#undef VERSION_RSPE01_00
#define VERSION_RSPE01_01

#include <nw4r/ef.h>
#include <nw4r/math.h>
#include <nw4r/ut.h>

#include <cmath>

#ifndef __MWERKS__
#include "../math/mathReciprocalEstimate.hpp"
#include <math.h>
#endif

extern "C" {
// Constants of this file. ef_utilData.cpp owns them because the paired-single routines after MtxGetScale use them too.
extern const f32 lbl_80387738[2]; // 65536.0f twice
extern const f32 lbl_80387740; // Radians to FIdx
extern const f32 lbl_80387744; // 0.0f
extern const f32 lbl_80387748; // 1.0f
extern const f32 lbl_8038774C; // 1.0e-5f
extern const f32 lbl_80387750; // -1.0f
extern const f32 lbl_80387754; // NW4R_MATH_FLT_EPSILON
extern const f32 lbl_80387758; // NW4R_MATH_FLT_MIN
extern const f64 lbl_80387760; // -1.0
extern const f32 lbl_80387768; // 0.5f
extern const f32 lbl_8038776C; // 3.0f
extern const f32 lbl_80387770; // 65536.0f
extern const f32 lbl_80387774; // 100000.0f
extern const f32 lbl_80387778[2]; // 1.0e-5f, 0.0f
extern const f32 lbl_80384CA0[8]; // 3.0f, 0.5f

f32 FrSqrt(f32 x);
bool ef_Normalize(nw4r::math::VEC3* pDst, const nw4r::math::VEC3* pSrc);
f32 ef_MTXColLen(const nw4r::math::MTX34* pMtx, int col);
}

namespace nw4r {
namespace math {
namespace detail {

struct SinCosSample;
extern const SinCosSample gSinCosTbl[];

} // namespace detail
} // namespace math

namespace ef {

u16 UtlistToArray(const ut::List* pList, void** ppArray, int maxlen) {
    u16 num = 0;

    NW4R_UT_LIST_FOREACH (void, it, *pList, {
        ppArray[num++] = it;

        if (num >= maxlen) {
            break;
        }
    })

    return num;
}

static inline f32 FSqrt(f32 x) {
    return x <= lbl_80387744 ? lbl_80387744 : x * ::FrSqrt(x);
}

void GetDirMtxY(math::MTX34* pMtx, const math::VEC3& rVec) {
    f32 sx, cx;
    f32 sz, cz;

    sx = rVec.z;
    f32 sq = lbl_80387748 - sx * sx;
    if (sq < lbl_80387744) {
        sq = lbl_80387744;
    }
    cx = FSqrt(sq);

    if (cx > lbl_80387754) {
        cz = rVec.y / cx;
        sz = rVec.x / -cx;
    } else {
        sz = lbl_80387744;
        cz = lbl_80387748;
    }

    pMtx->_00 = cz;
    pMtx->_01 = rVec.x;
    pMtx->_02 = sx * sz;
    pMtx->_03 = lbl_80387744;

    pMtx->_10 = sz;
    pMtx->_11 = rVec.y;
    pMtx->_12 = -cz * sx;
    pMtx->_13 = lbl_80387744;

    pMtx->_20 = lbl_80387744;
    pMtx->_21 = rVec.z;
    pMtx->_22 = cx;
    pMtx->_23 = lbl_80387744;
}

void MtxGetRotationMtx(const math::MTX34& rMtx, math::MTX34* pDst) {
    math::VEC3 x, y, z;

    MtxColVec(&rMtx, 0, &x);
    if (!ef_Normalize(&x, &x)) {
        x.x = lbl_80387748;
    }

    MtxColVec(&rMtx, 1, &y);
    if (!ef_Normalize(&y, &y)) {
        y.y = lbl_80387748;
    }

    math::VEC3Cross(&z, &x, &y);
    math::VEC3Cross(&y, &z, &x);

    MtxSetColVec(pDst, 0, &x);
    MtxSetColVec(pDst, 1, &y);
    MtxSetColVec(pDst, 2, &z);

    pDst->_03 = lbl_80387744;
    pDst->_13 = lbl_80387744;
    pDst->_23 = lbl_80387744;
}

void MtxSetColVec(math::MTX34* pMtx, int col, const math::VEC3* pVec) {
    pMtx->m[0][col] = pVec->x;
    pMtx->m[1][col] = pVec->y;
    pMtx->m[2][col] = pVec->z;
}

math::VEC3* MtxColVec(const math::MTX34* pMtx, int col, math::VEC3* pVec) {
    pVec->x = pMtx->m[0][col];
    pVec->y = pMtx->m[1][col];
    pVec->z = pMtx->m[2][col];

    return pVec;
}

void MtxGetRotation(const math::MTX34& rMtx, math::VEC3* pRot) {
    f32 C;
    f32 sx, sy, sz;
    f32 f;

    if (!((sx = ef_MTXColLen(&rMtx, 0)) < lbl_80387758) &&
        !((sy = ef_MTXColLen(&rMtx, 1)) < lbl_80387758) &&
        !((sz = ef_MTXColLen(&rMtx, 2)) < lbl_80387758)) {

        f = -rMtx._20 / sx;
        if (f > lbl_80387748) {
            f = lbl_80387748;
        }
        if (f < lbl_80387750) {
            f = lbl_80387750;
        }
        pRot->y = std::asin(f);
        C = math::CosFIdx(lbl_80387740 * pRot->y);

        if (C >= lbl_80387758) {
            pRot->x = std::atan2f(rMtx._21 / sy, rMtx._22 / sz);
            pRot->z = std::atan2f(rMtx._10, rMtx._00);
        } else {
            pRot->x = std::atan2f(rMtx._01, rMtx._11);
            pRot->z = lbl_80387744;
        }
    } else {
        pRot->x = lbl_80387744;
        pRot->y = lbl_80387744;
        pRot->z = lbl_80387744;
    }
}

void MtxGetTranslate(const math::MTX34& rMtx, math::VEC3* pTrans) {
    pTrans->x = rMtx._03;
    pTrans->y = rMtx._13;
    pTrans->z = rMtx._23;
}

void MtxGetScale(const math::MTX34& rMtx, math::VEC3* pScale) {
    f32 sh[3];
    math::VEC3 v0, v1, v2, v;
    f32 mag;

    MtxColVec(&rMtx, 0, &v0);
    mag = math::VEC3LenSq(&v0);

    if (mag > lbl_80387754) {
        mag = ::FrSqrt(mag);
        pScale->x = math::FInv(mag);

        math::VEC3Scale(&v0, &v0, mag);
        MtxColVec(&rMtx, 1, &v1);

        sh[0] = math::VEC3Dot(&v0, &v1);
        math::VEC3Scale(&v, &v0, sh[0]);
        math::VEC3Sub(&v1, &v1, &v);

        mag = math::VEC3LenSq(&v1);

        if (mag > lbl_80387754) {
            mag = ::FrSqrt(mag);
            pScale->y = math::FInv(mag);

            sh[0] *= mag;
            math::VEC3Scale(&v1, &v1, mag);
            MtxColVec(&rMtx, 2, &v2);

            sh[2] = math::VEC3Dot(&v1, &v2);
            math::VEC3Scale(&v, &v1, sh[2]);
            math::VEC3Sub(&v2, &v2, &v);

            sh[1] = math::VEC3Dot(&v0, &v2);
            math::VEC3Scale(&v, &v0, sh[1]);
            math::VEC3Sub(&v2, &v2, &v);

            mag = math::VEC3LenSq(&v2);

            if (mag > lbl_80387754) {
                pScale->z = FSqrt(mag);
                math::VEC3Cross(&v, &v1, &v2);

                if (math::VEC3Dot(&v0, &v) < lbl_80387744) {
                    // Double precision
                    pScale->x *= lbl_80387760;
                    pScale->y *= lbl_80387760;
                    pScale->z *= lbl_80387760;
                }
            } else {
                pScale->z = lbl_80387744;
            }
        } else {
            pScale->y = lbl_80387744;
            MtxColVec(&rMtx, 2, &v2);

            sh[1] = math::VEC3Dot(&v0, &v2);
            math::VEC3Scale(&v, &v0, sh[1]);
            math::VEC3Sub(&v2, &v2, &v);

            mag = math::VEC3LenSq(&v2);

            if (mag > lbl_80387754) {
                pScale->z = FSqrt(mag);
            } else {
                pScale->z = lbl_80387744;
            }
        }

    } else {
        pScale->x = lbl_80387744;

        MtxColVec(&rMtx, 1, &v1);
        mag = math::VEC3LenSq(&v1);

        if (mag > lbl_80387754) {
            mag = ::FrSqrt(mag);
            pScale->y = math::FInv(mag);

            math::VEC3Scale(&v1, &v1, mag);
            MtxColVec(&rMtx, 2, &v2);

            sh[2] = math::VEC3Dot(&v1, &v2);
            math::VEC3Scale(&v, &v1, sh[2]);
            math::VEC3Sub(&v2, &v2, &v);
            pScale->z = math::VEC3Len(&v2);
        } else {
            pScale->y = lbl_80387744;

            MtxColVec(&rMtx, 2, &v2);
            pScale->z = math::VEC3Len(&v2);
        }
    }
}

} // namespace ef
} // namespace nw4r

// The matrix routines below are assembly in the original too.
#ifdef __MWERKS__
extern "C" {

using nw4r::math::detail::gSinCosTbl;

// Returns false if the vector has no length. It is copied unchanged then.
asm bool ef_Normalize(register nw4r::math::VEC3* pDst, register const nw4r::math::VEC3* pSrc) {
    nofralloc

    psq_l f3, 0(pSrc), 0, 0
    lfs f0, lbl_80387768
    ps_mul f6, f3, f3
    psq_l f4, 0x8(pSrc), 1, 0
    fsubs f2, f0, f0
    lfs f1, lbl_8038776C
    ps_madd f5, f4, f4, f6
    ps_sum0 f5, f5, f4, f6
    fcmpu cr0, f5, f2
    beq skip_0
    frsqrte f2, f5
    fmuls f6, f2, f2
    fmuls f0, f2, f0
    fnmsubs f6, f6, f5, f1
    fmuls f2, f6, f0
    ps_muls0 f3, f3, f2
    ps_muls0 f4, f4, f2
    psq_st f3, 0(pDst), 0, 0
    psq_st f4, 0x8(pDst), 1, 0
    li r3, 0x1
    blr
skip_0:
    psq_st f3, 0(pDst), 0, 0
    psq_st f4, 0x8(pDst), 1, 0
    li r3, 0x0
    blr
}

// Writes the sine, then the cosine.
asm void ef__PSSinCosRad(register f32* pSinCos, register f32 rad) {
    nofralloc

    lfs f0, lbl_80387740
    lis r4, gSinCosTbl@ha
    lfs f2, lbl_80387770
    addi r4, r4, gSinCosTbl@l
    fmuls f0, f1, f0
    fabs f1, f0
    psq_st f1, 0(pSinCos), 1, 3
    fcmpu cr0, f1, f2
    ble skip_1
    nop
loop_0:
    fsubs f1, f1, f2
    fcmpu cr0, f1, f2
    bge loop_0
    psq_st f1, 0(pSinCos), 1, 3
skip_1:
    lhz r0, 0(pSinCos)
    fsubs f4, f2, f2
    clrlslwi r0, r0, 24, 4
    add r4, r4, r0
    psq_l f2, 0(pSinCos), 1, 3
    fcmpu cr0, f0, f4
    psq_l f3, 0(r4), 0, 0
    fsubs f2, f1, f2
    psq_l f0, 0x8(r4), 0, 0
    ps_madds0 f1, f0, f2, f3
    bge skip_2
    ps_neg f0, f1
    ps_merge01 f1, f0, f1
skip_2:
    psq_st f1, 0(pSinCos), 0, 0
    blr
}

asm void ef_PSSinCosRad(register f32* pSin, register f32* pCos, register f32 rad) {
    nofralloc

    lfs f0, lbl_80387740
    lis r5, gSinCosTbl@ha
    lfs f2, lbl_80387770
    addi r5, r5, gSinCosTbl@l
    fmuls f0, f1, f0
    fabs f1, f0
    psq_st f1, 0(pSin), 1, 3
    fcmpu cr0, f1, f2
    ble skip_1
    nop
loop_0:
    fsubs f1, f1, f2
    fcmpu cr0, f1, f2
    bge loop_0
    psq_st f1, 0(pSin), 1, 3
skip_1:
    lhz r0, 0(pSin)
    fsubs f4, f2, f2
    clrlslwi r0, r0, 24, 4
    add r5, r5, r0
    psq_l f2, 0(pSin), 1, 3
    fcmpu cr0, f0, f4
    psq_l f3, 0(r5), 0, 0
    fsubs f2, f1, f2
    psq_l f0, 0x8(r5), 0, 0
    ps_madds0 f0, f0, f2, f3
    ps_merge10 f2, f0, f0
    psq_st f2, 0(pCos), 1, 0
    bge skip_2
    ps_neg f0, f0
skip_2:
    psq_st f0, 0(pSin), 1, 0
    blr
}

asm nw4r::math::VEC3* ef_Rotation2VecY(register const nw4r::math::VEC3& rRot,
                                       register nw4r::math::VEC3* pVec) {
    nofralloc

    lfs f0, 0(r3)
    lis r5, gSinCosTbl@ha
    lfs f1, 0x4(r3)
    la r0, lbl_80387738
    stwu r1, -0x10(r1)
    addi r5, r5, gSinCosTbl@l
    lfs f2, 0x8(r3)
    psq_lx f3, r0, r0, 0, 0
    ps_merge00 f6, f0, f1
    lfs f1, lbl_80387740
    addi r7, r1, 0x8
    ps_merge00 f3, f3, f3
    ps_muls0 f6, f6, f1
    ps_neg f0, f3
    ps_abs f5, f6
    ps_sub f4, f3, f3
    ps_cmpu0 cr0, f5, f3
    ble skip_1
loop_0:
    ps_sum0 f5, f5, f5, f0
    ps_cmpu0 cr0, f5, f3
    bge loop_0
skip_1:
    ps_cmpu1 cr0, f5, f3
    ble skip_3
    ps_merge10 f5, f5, f5
loop_2:
    ps_sum0 f5, f5, f5, f0
    ps_cmpu0 cr0, f5, f3
    bge loop_2
    ps_merge10 f5, f5, f5
skip_3:
    psq_st f5, 0(r7), 0, 3
    fmuls f7, f2, f1
    psq_l f8, 0(r7), 0, 3
    fabs f2, f7
    lwz r0, 0x8(r1)
    fcmpu cr0, f2, f3
    ble skip_5
    nop
loop_4:
    fsubs f2, f2, f3
    fcmpu cr0, f2, f3
    bge loop_4
skip_5:
    psq_st f2, 0(r7), 1, 3
    rlwinm r3, r0, 20, 20, 27
    add r3, r5, r3
    ps_sub f8, f5, f8
    psq_l f3, 0(r3), 0, 0
    clrlslwi r6, r0, 24, 4
    psq_l f5, 0x8(r3), 0, 0
    ps_cmpu0 cr0, f6, f4
    add r6, r5, r6
    ps_madds0 f0, f5, f8, f3
    psq_l f3, 0(r6), 0, 0
    psq_l f5, 0x8(r6), 0, 0
    lhz r0, 0x8(r1)
    bge skip_6
    ps_neg f9, f0
    ps_merge01 f0, f9, f0
skip_6:
    ps_madds1 f1, f5, f8, f3
    psq_l f8, 0(r7), 1, 3
    clrlslwi r0, r0, 24, 4
    ps_cmpu1 cr0, f6, f4
    add r3, r5, r0
    fsubs f8, f2, f8
    psq_l f3, 0(r3), 0, 0
    psq_l f5, 0x8(r3), 0, 0
    bge skip_7
    ps_neg f9, f1
    ps_merge01 f1, f9, f1
skip_7:
    fcmpu cr0, f7, f4
    ps_madds0 f2, f5, f8, f3
    bge skip_8
    ps_neg f9, f2
    ps_merge01 f2, f9, f2
skip_8:
    ps_muls1 f3, f2, f0
    mr r3, r4
    ps_muls0 f1, f1, f0
    ps_merge10 f2, f2, f2
    ps_neg f0, f3
    ps_merge01 f3, f0, f3
    ps_madds0 f2, f2, f1, f3
    ps_merge10 f1, f1, f1
    psq_st f2, 0(r4), 0, 0
    psq_st f1, 0x8(r4), 1, 0
    addi r1, r1, 0x10
    blr
}

asm nw4r::math::MTX34* ef_PSMTX34RotXYZRad(register nw4r::math::MTX34* pMtx,
                                           register f32 x,
                                           register f32 y,
                                           register f32 z) {
    nofralloc

    lis r4, gSinCosTbl@ha
    la r0, lbl_80387738
    stwu r1, -0x10(r1)
    addi r4, r4, gSinCosTbl@l
    psq_lx f0, r0, r0, 0, 0
    ps_merge00 f6, f1, f2
    lfs f2, lbl_80387740
    addi r7, r1, 0x8
    ps_merge00 f0, f0, f0
    ps_muls0 f6, f6, f2
    ps_neg f1, f0
    ps_abs f5, f6
    ps_sub f4, f0, f0
    ps_cmpu0 cr0, f5, f0
    ble skip_1
    nop
loop_0:
    ps_sum0 f5, f5, f5, f1
    ps_cmpu0 cr0, f5, f0
    bge loop_0
skip_1:
    ps_cmpu1 cr0, f5, f0
    ble skip_3
    ps_merge10 f5, f5, f5
loop_2:
    ps_sum0 f5, f5, f5, f1
    ps_cmpu0 cr0, f5, f0
    bge loop_2
    ps_merge10 f5, f5, f5
skip_3:
    psq_st f5, 0(r7), 0, 3
    fmuls f3, f3, f2
    psq_l f7, 0(r7), 0, 3
    fabs f2, f3
    lwz r0, 0x8(r1)
    fcmpu cr0, f2, f0
    ble skip_5
    nop
loop_4:
    fsubs f2, f2, f0
    fcmpu cr0, f2, f0
    bge loop_4
skip_5:
    psq_st f2, 0(r7), 1, 3
    rlwinm r5, r0, 20, 20, 27
    add r5, r4, r5
    ps_sub f7, f5, f7
    psq_l f5, 0(r5), 0, 0
    clrlslwi r6, r0, 24, 4
    psq_l f8, 0x8(r5), 0, 0
    ps_cmpu0 cr0, f6, f4
    add r6, r4, r6
    ps_madds0 f0, f8, f7, f5
    psq_l f5, 0(r6), 0, 0
    psq_l f8, 0x8(r6), 0, 0
    lhz r0, 0x8(r1)
    bge skip_6
    ps_neg f9, f0
    ps_merge01 f0, f9, f0
skip_6:
    ps_madds1 f1, f8, f7, f5
    psq_l f7, 0(r7), 1, 3
    clrlslwi r0, r0, 24, 4
    ps_cmpu1 cr0, f6, f4
    add r5, r4, r0
    fsubs f7, f2, f7
    psq_l f5, 0(r5), 0, 0
    psq_l f8, 0x8(r5), 0, 0
    bge skip_7
    ps_neg f9, f1
    ps_merge01 f1, f9, f1
skip_7:
    fcmpu cr0, f3, f4
    ps_madds0 f2, f8, f7, f5
    bge skip_8
    ps_neg f9, f2
    ps_merge01 f2, f9, f2
skip_8:
    ps_neg f3, f0
    ps_muls1 f5, f2, f1
    ps_sub f7, f0, f0
    ps_merge10 f3, f3, f0
    ps_merge10 f6, f5, f5
    psq_st f7, 0x2c(pMtx), 1, 0
    ps_muls0 f4, f0, f2
    psq_st f6, 0(pMtx), 1, 0
    ps_muls1 f6, f0, f2
    ps_muls0 f8, f3, f2
    ps_muls1 f2, f3, f2
    ps_madds0 f6, f6, f1, f8
    ps_neg f2, f2
    psq_st f6, 0x4(pMtx), 0, 0
    ps_merge00 f6, f7, f5
    psq_st f6, 0xc(pMtx), 0, 0
    ps_madds0 f6, f4, f1, f2
    psq_st f6, 0x14(pMtx), 0, 0
    ps_neg f6, f1
    ps_merge00 f6, f7, f6
    psq_st f6, 0x1c(pMtx), 0, 0
    ps_muls1 f6, f0, f1
    psq_st f6, 0x24(pMtx), 0, 0
    addi r1, r1, 0x10
    blr
}

// pMtx * scale. A zero scale becomes 1.0e-5f.
asm nw4r::math::MTX34* ef_MTX34ScaleNonZero_80037340(register nw4r::math::MTX34* pOut,
                                                     register const nw4r::math::MTX34* pMtx,
                                                     register const nw4r::math::VEC3* pScale) {
    nofralloc

    psq_l f0, 0(pScale), 0, 0
    lfs f8, lbl_8038774C
    ps_sub f6, f0, f0
    psq_l f1, 0x8(pScale), 1, 0
    psq_l f2, 0(pMtx), 0, 0
    psq_l f3, 0x8(pMtx), 0, 0
    ps_cmpu0 cr0, f0, f6
    bne skip_0
    ps_merge01 f0, f8, f0
skip_0:
    ps_cmpu1 cr0, f0, f6
    psq_l f4, 0x10(pMtx), 0, 0
    psq_l f5, 0x18(pMtx), 0, 0
    bne skip_1
    ps_merge00 f0, f0, f8
skip_1:
    ps_cmpu0 cr0, f1, f6
    psq_l f6, 0x20(pMtx), 0, 0
    psq_l f7, 0x28(pMtx), 0, 0
    bne skip_2
    ps_merge01 f1, f8, f1
skip_2:
    ps_mul f2, f2, f0
    ps_mul f4, f4, f0
    ps_mul f6, f6, f0
    psq_st f2, 0(pOut), 0, 0
    ps_mul f3, f3, f1
    ps_mul f5, f5, f1
    psq_st f4, 0x10(pOut), 0, 0
    ps_mul f7, f7, f1
    psq_st f3, 0x8(pOut), 0, 0
    psq_st f6, 0x20(pOut), 0, 0
    psq_st f5, 0x18(pOut), 0, 0
    psq_st f7, 0x28(pOut), 0, 0
    blr
}

// scale * pMtx. A zero scale becomes 1.0e-5f.
asm nw4r::math::MTX34* ef_MTX34ScaleNonZero_800373C0(register nw4r::math::MTX34* pOut,
                                                     register const nw4r::math::VEC3* pScale,
                                                     register const nw4r::math::MTX34* pMtx) {
    nofralloc

    lis r6, lbl_80387778@ha
    lfs f9, 0(pScale)
    lfs f12, lbl_80387778@l(r6)
    lfs f10, 0x4(pScale)
    fsubs f13, f12, f12
    lfs f11, 0x8(pScale)
    psq_l f4, 0(pMtx), 0, 0
    psq_l f5, 0x8(pMtx), 0, 0
    fcmpu cr0, f9, f13
    bne skip_0
    fmr f9, f12
skip_0:
    fcmpu cr0, f10, f13
    psq_l f6, 0x10(pMtx), 0, 0
    psq_l f7, 0x18(pMtx), 0, 0
    bne skip_1
    fmr f10, f12
skip_1:
    fcmpu cr0, f11, f13
    psq_l f8, 0x20(pMtx), 0, 0
    psq_l f2, 0x28(pMtx), 0, 0
    bne skip_2
    fmr f11, f12
skip_2:
    ps_muls0 f4, f4, f9
    ps_muls0 f5, f5, f9
    ps_muls0 f6, f6, f10
    psq_st f4, 0(pOut), 0, 0
    ps_muls0 f7, f7, f10
    ps_muls0 f8, f8, f11
    psq_st f5, 0x8(pOut), 0, 0
    ps_muls0 f2, f2, f11
    psq_st f6, 0x10(pOut), 0, 0
    psq_st f7, 0x18(pOut), 0, 0
    psq_st f8, 0x20(pOut), 0, 0
    psq_st f2, 0x28(pOut), 0, 0
    blr
}

} // extern "C"
#else
namespace {

static inline void ef_SinCosRadImpl(f32* pSin, f32* pCos, f32 rad) {
    const f32 kRadToFIdx = 40.743664f;
    const f32 kIdxMax = 65536.0f;
    const f32 fidx = rad * kRadToFIdx;
    f32 absFidx = fabsf(fidx);
    if (absFidx > kIdxMax) {
        do {
            absFidx -= kIdxMax;
        } while (absFidx >= kIdxMax);
    }
    u16 slot;
    if (!(absFidx > 0.0f)) {
        slot = 0;
    } else if (absFidx >= 65535.0f) {
        slot = 65535;
    } else {
        slot = static_cast<u16>(absFidx);
    }
    const f32 r = absFidx - static_cast<f32>(slot);
    const f32* pTbl =
        reinterpret_cast<const f32*>(nw4r::math::detail::gSinCosTbl) + 4 * (slot & 0xff);
    const f32 s = fmaf(pTbl[2], r, pTbl[0]);
    const f32 c = fmaf(pTbl[3], r, pTbl[1]);
    *pCos = c;
    *pSin = fidx < 0.0f ? -s : s;
}

} // namespace

extern "C" {

bool ef_Normalize(nw4r::math::VEC3* pDst, const nw4r::math::VEC3* pSrc) {
    const f32 x = pSrc->x;
    const f32 y = pSrc->y;
    const f32 z = pSrc->z;
    const f32 xx = x * x;
    const f32 yy = y * y;
    const f32 lenSq = fmaf(z, z, xx) + yy;
    if (lenSq == 0.0f) {
        pDst->x = x;
        pDst->y = y;
        pDst->z = z;
        return false;
    }
    const f64 est = nw4r::math::detail::ReciprocalSqrtEstimate(lenSq);
    const f32 estSq = static_cast<f32>(est * nw4r::math::detail::Force25Bit(est));
    const f32 halfEst = static_cast<f32>(est * 0.5);
    const f32 invLen = -fmaf(estSq, lenSq, -3.0f) * halfEst;
    pDst->x = x * invLen;
    pDst->y = y * invLen;
    pDst->z = z * invLen;
    return true;
}

void ef__PSSinCosRad(f32* pSinCos, f32 rad) {
    f32 s, c;
    ef_SinCosRadImpl(&s, &c, rad);
    pSinCos[0] = s;
    pSinCos[1] = c;
}

void ef_PSSinCosRad(f32* pSin, f32* pCos, f32 rad) {
    ef_SinCosRadImpl(pSin, pCos, rad);
}

nw4r::math::VEC3* ef_Rotation2VecY(const nw4r::math::VEC3& rRot,
                                   nw4r::math::VEC3* pVec) {
    const f32 rx = rRot.x;
    const f32 ry = rRot.y;
    const f32 rz = rRot.z;
    f32 sx, cx, sy, cy, sz, cz;
    ef_SinCosRadImpl(&sx, &cx, rx);
    ef_SinCosRadImpl(&sy, &cy, ry);
    ef_SinCosRadImpl(&sz, &cz, rz);
    const f32 sxsy = sy * sx;
    pVec->x = fmaf(cz, sxsy, -(sz * cx));
    pVec->y = fmaf(sz, sxsy, cz * cx);
    pVec->z = cy * sx;
    return pVec;
}

nw4r::math::MTX34* ef_PSMTX34RotXYZRad(nw4r::math::MTX34* pMtx, f32 x, f32 y,
                                       f32 z) {
    f32 sx, cx, sy, cy, sz, cz;
    ef_SinCosRadImpl(&sx, &cx, x);
    ef_SinCosRadImpl(&sy, &cy, y);
    ef_SinCosRadImpl(&sz, &cz, z);
    const f32 zero = sx - sx;
    pMtx->_00 = cz * cy;
    pMtx->_01 = fmaf(sx * cz, sy, (-cx) * sz);
    pMtx->_02 = fmaf(cx * cz, sy, sx * sz);
    pMtx->_03 = zero;
    pMtx->_10 = sz * cy;
    pMtx->_11 = fmaf(sx * sz, sy, -((-cx) * cz));
    pMtx->_12 = fmaf(cx * sz, sy, -(sx * cz));
    pMtx->_13 = zero;
    pMtx->_20 = -sy;
    pMtx->_21 = sx * cy;
    pMtx->_22 = cx * cy;
    pMtx->_23 = zero;
    return pMtx;
}

nw4r::math::MTX34* ef_MTX34ScaleNonZero_80037340(nw4r::math::MTX34* pOut,
                                                 const nw4r::math::MTX34* pMtx,
                                                 const nw4r::math::VEC3* pScale) {
    const f32 zeroX = pScale->x - pScale->x;
    const f32 zeroY = pScale->y - pScale->y;
    const f32 sx = pScale->x == zeroX ? 1.0e-5f : pScale->x;
    const f32 sy = pScale->y == zeroY ? 1.0e-5f : pScale->y;
    const f32 sz = pScale->z == zeroX ? 1.0e-5f : pScale->z;
    const nw4r::math::MTX34 src = *pMtx;
    for (int row = 0; row < 3; ++row) {
        pOut->m[row][0] = src.m[row][0] * sx;
        pOut->m[row][1] = src.m[row][1] * sy;
        pOut->m[row][2] = src.m[row][2] * sz;
        pOut->m[row][3] = src.m[row][3];
    }
    return pOut;
}

nw4r::math::MTX34* ef_MTX34ScaleNonZero_800373C0(nw4r::math::MTX34* pOut,
                                                 const nw4r::math::VEC3* pScale,
                                                 const nw4r::math::MTX34* pMtx) {
    const f32 s[3] = {
        pScale->x == 0.0f ? 1.0e-5f : pScale->x,
        pScale->y == 0.0f ? 1.0e-5f : pScale->y,
        pScale->z == 0.0f ? 1.0e-5f : pScale->z,
    };
    const nw4r::math::MTX34 src = *pMtx;
    for (int row = 0; row < 3; ++row) {
        const f32 k = s[row];
        pOut->m[row][0] = src.m[row][0] * k;
        pOut->m[row][1] = src.m[row][1] * k;
        pOut->m[row][2] = src.m[row][2] * k;
        pOut->m[row][3] = src.m[row][3] * k;
    }
    return pOut;
}

} // extern "C"
#endif

extern "C" {

nw4r::math::MTX34* ef_MTX34ScaleInv(nw4r::math::MTX34* pOut,
                                    const nw4r::math::MTX34* pMtx,
                                    const nw4r::math::VEC3* pScale) {
    nw4r::math::VEC3 inv;
    inv.x = (lbl_80387744 != pScale->x) ? nw4r::math::FInv(pScale->x) : lbl_80387774;
    inv.y = (lbl_80387744 != pScale->y) ? nw4r::math::FInv(pScale->y) : lbl_80387774;
    inv.z = (lbl_80387744 != pScale->z) ? nw4r::math::FInv(pScale->z) : lbl_80387774;
    return nw4r::math::MTX34Scale(pOut, pMtx, &inv);
}

#ifdef __MWERKS__
asm f32 ef_MTXColLen(register const nw4r::math::MTX34* pMtx, register int col) {
    nofralloc

    slwi r4, r4, 2
    add r4, r3, r4
    psq_l f0, 0(r4), 1, 0
    psq_l f1, 0x10(r4), 1, 0
    lfs f2, 0x20(r4)
    ps_merge00 f0, f0, f1
    ps_mul f0, f0, f0
    ps_madd f1, f2, f2, f0
    fsubs f2, f0, f0
    ps_sum0 f1, f1, f0, f0
    fcmpu cr0, f1, f2
    beqlr
    frsqrte f0, f1
    lis r6, lbl_80384CA0@ha
    addi r6, r6, lbl_80384CA0@l
    psq_l f3, 0(r6), 0, 0
    fmuls f2, f0, f0
    ps_muls1 f0, f0, f3
    fnmsubs f2, f2, f1, f3
    fmuls f0, f2, f0
    fmuls f1, f1, f0
    blr
}
#else
f32 ef_MTXColLen(const nw4r::math::MTX34* pMtx, int col) {
    const f32 x = pMtx->m[0][col];
    const f32 y = pMtx->m[1][col];
    const f32 z = pMtx->m[2][col];
    const f32 xx = x * x;
    const f32 yy = y * y;
    const f32 lenSq = fmaf(z, z, xx) + yy;
    if (lenSq == (xx - xx)) {
        return lenSq;
    }
    const f64 est = nw4r::math::detail::ReciprocalSqrtEstimate(lenSq);
    const f32 estSq = static_cast<f32>(est * nw4r::math::detail::Force25Bit(est));
    const f32 halfEst = static_cast<f32>(est * 0.5);
    const f32 invLen = -fmaf(estSq, lenSq, -3.0f) * halfEst;
    return lenSq * invLen;
}
#endif

} // extern "C"
