// This file was built against the later math headers, whose FInv refines the estimate.
#undef VERSION_RSPE01_00
#define VERSION_RSPE01_01

#include <nw4r/ef.h>
#include <nw4r/math.h>

#include <revolution/GX.h>

#ifndef __MWERKS__
#include <math.h>
#endif

extern "C" {
void ef_PSSinCosRad(f32* pSin, f32* pCos, f32 rad);
f32 ef_MTXColLen(const nw4r::math::MTX34* pMtx, int col);
}

namespace nw4r {
namespace ef {

inline f32 EfFSqrt(f32 x) {
    return x <= 0.0f ? 0.0f : x * ::FrSqrt(x);
}

__declspec(section ".sdata") static u8 billboard_tex0_u8[32] ALIGN(32) = {0x00, 0x01, 0x00, 0x00,
                                           0x01, 0x00, 0x01, 0x01};

inline void DrawBillboardStrategy::DispPolygon(const math::VEC3& rP,
                                        const math::VEC3& rD1,
                                        const math::VEC3& rD2, int flags) {

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    {
        GXPosition(rP - rD1);
        if (flags != 0) {
            GXTexCoord1x8(0);
        }

        GXPosition(rP - rD2);
        if (flags != 0) {
            GXTexCoord1x8(1);
        }

        GXPosition(rP + rD1);
        if (flags != 0) {
            GXTexCoord1x8(2);
        }

        GXPosition(rP + rD2);
        if (flags != 0) {
            GXTexCoord1x8(3);
        }
    }
    GXEnd();
}

// Corners of a quad which is only rolled with the view, not by the particle.
#ifdef __MWERKS__
static inline void CalcQuadCorners(
    register math::VEC3* pCorners, register const math::MTX34* pViewMtx,
    register const math::VEC3* pPos, register const math::VEC2* pPivot,
    register f32 vx, register f32 vy, register f32 rc, register f32 rs,
    register f32 sx, register f32 sy) {
    register f32 size, roll, pos, center, axisY, axisX, corner, offset;


    ASM (
        ps_merge00 roll, rs, rc
        ps_merge00 size, sx, sy

        psq_l      fp0, 0(pPos), 0, 0
        psq_l      fp2, 0(pViewMtx), 0, 0
        psq_l      fp1, 8(pPos), 1, 0
        ps_mul     fp4, fp2, fp0
        psq_l      fp3, 8(pViewMtx), 0, 0
        ps_madd    fp5, fp3, fp1, fp4
        psq_l      fp8, 16(pViewMtx), 0, 0
        ps_sum0    fp6, fp5, fp6, fp5
        psq_l      fp9, 24(pViewMtx), 0, 0
        ps_mul     fp10, fp8, fp0
        ps_madd    fp11, fp9, fp1, fp10
        psq_l      fp2, 32(pViewMtx), 0, 0
        ps_sum0    fp12, fp11, fp12, fp11
        psq_l      fp3, 40(pViewMtx), 0, 0
        // Billboard axes in view space
        ps_muls0   axisY, roll, vy
        ps_muls0   axisX, roll, vx
        psq_l      roll, 0(pPivot), 0, 0
        ps_neg     corner, axisY
        ps_merge10 axisX, axisX, axisX
        ps_nmsub   offset, size, roll, roll
        ps_merge01 axisY, axisY, corner

        // Half extents
        ps_muls0   roll, axisX, size
        ps_muls1   size, axisY, size

        // Transform the particle position
        ps_mul     fp4, fp2, fp0
        ps_merge00 pos, fp6, fp12
        ps_madd    fp5, fp3, fp1, fp4

        ps_madds0  corner, axisX, offset, pos
        ps_madds1  center, axisY, offset, corner
        ps_add     pos, roll, size
        ps_neg     size, size
        ps_add     roll, roll, size
        ps_sum0    size, fp5, fp6, fp5

        ps_sub     corner, center, roll
        psq_st     size, 8(pCorners), 1, 0
        psq_st     corner, 0(pCorners), 0, 0
        ps_sub     corner, center, pos
        psq_st     size, 20(pCorners), 1, 0
        psq_st     corner, 12(pCorners), 0, 0
        ps_add     corner, center, roll
        psq_st     size, 32(pCorners), 1, 0
        psq_st     corner, 24(pCorners), 0, 0
        ps_add     corner, center, pos
        psq_st     size, 44(pCorners), 1, 0
        psq_st     corner, 36(pCorners), 0, 0
    )
}
#else
static inline void CalcQuadCorners(
    math::VEC3* pCorners, const math::MTX34* pViewMtx,
    const math::VEC3* pPos, const math::VEC2* pPivot,
    f32 vx, f32 vy, f32 rc, f32 rs, f32 sx, f32 sy) {
    const f32 px = pPos->x;
    const f32 py = pPos->y;
    const f32 pz = pPos->z;

    const f32 p00 = pViewMtx->_00 * px;
    const f32 p01 = pViewMtx->_01 * py;
    const f32 posX = fmaf(pViewMtx->_02, pz, p00) + fmaf(pViewMtx->_03, 1.0f, p01);

    const f32 p10 = pViewMtx->_10 * px;
    const f32 p11 = pViewMtx->_11 * py;
    const f32 posY = fmaf(pViewMtx->_12, pz, p10) + fmaf(pViewMtx->_13, 1.0f, p11);

    const f32 p20 = pViewMtx->_20 * px;
    const f32 p21 = pViewMtx->_21 * py;
    const f32 posZ = fmaf(pViewMtx->_22, pz, p20) + fmaf(pViewMtx->_23, 1.0f, p21);

    const f32 axisXx = rc * vx;
    const f32 axisXy = rs * vx;
    const f32 axisYx = rs * vy;
    const f32 axisYy = -(rc * vy);

    const f32 pivX = pPivot->x;
    const f32 pivY = pPivot->y;
    const f32 offX = -fmaf(sx, pivX, -pivX);
    const f32 offY = -fmaf(sy, pivY, -pivY);

    const f32 halfXx = axisXx * sx;
    const f32 halfXy = axisXy * sx;
    const f32 halfYx = axisYx * sy;
    const f32 halfYy = axisYy * sy;

    const f32 centerX = fmaf(axisYx, offY, fmaf(axisXx, offX, posX));
    const f32 centerY = fmaf(axisYy, offY, fmaf(axisXy, offX, posY));

    const f32 d1x = halfXx + halfYx;
    const f32 d1y = halfXy + halfYy;
    const f32 d0x = halfXx + (-halfYx);
    const f32 d0y = halfXy + (-halfYy);

    pCorners[0].x = centerX - d0x;
    pCorners[0].y = centerY - d0y;
    pCorners[0].z = posZ;

    pCorners[1].x = centerX - d1x;
    pCorners[1].y = centerY - d1y;
    pCorners[1].z = posZ;

    pCorners[2].x = centerX + d0x;
    pCorners[2].y = centerY + d0y;
    pCorners[2].z = posZ;

    pCorners[3].x = centerX + d1x;
    pCorners[3].y = centerY + d1y;
    pCorners[3].z = posZ;
}
#endif

inline void DrawBillboardStrategy::DispParticle_Normal(
    Particle* pParticle, const math::MTX34& rViewMtx, f32 vx, f32 vy, f32 vz,
    f32 rc, f32 rs, f32 sx, f32 sy, const math::VEC2& rPivot, int flags) {

#pragma unused(vz)

    math::VEC3 rot;
    pParticle->Draw_GetRotate(&rot);

    if (rot.z != 0.0f) {
        math::VEC3 pos;
        math::VEC3 p0;
        math::VEC3 d0;
        math::VEC3 d1;

        math::VEC3Transform(&pos, &rViewMtx, &pParticle->mParameter.mPosition);

        f32 px = rPivot.x;
        f32 py = rPivot.y;

        f32 vx_rc = vx * rc;
        f32 vx_rs = vx * rs;
        f32 vy_rc = vy * rc;
        f32 vy_rs = vy * rs;

        f32 cr, sr;
        ::ef_PSSinCosRad(&sr, &cr, -rot.z);

        f32 cr_sx = cr * sx;
        f32 sr_sx = sr * sx;
        f32 cr_sy = cr * sy;
        f32 sr_sy = sr * sy;

        f32 exp0 = (px - cr_sx * px) - sr_sy * py;
        f32 exp1 = (py + sr_sx * px) - cr_sy * py;

        p0.x = vx_rc * exp0 + vy_rs * exp1 + pos.x;
        p0.y = vx_rs * exp0 - vy_rc * exp1 + pos.y;
        p0.z = pos.z;

        f32 vx_rc_cr_sx = vx_rc * cr_sx;
        f32 vx_rc_sr_sy = vx_rc * sr_sy;
        f32 vy_rs_sr_sx = vy_rs * sr_sx;
        f32 vy_rs_cr_sy = vy_rs * cr_sy;
        f32 vx_rs_cr_sx = vx_rs * cr_sx;
        f32 vx_rs_sr_sy = vx_rs * sr_sy;
        f32 vy_rc_sr_sx = vy_rc * sr_sx;
        f32 vy_rc_cr_sy = vy_rc * cr_sy;

        d0.x = vx_rc_cr_sx - vx_rc_sr_sy - vy_rs_sr_sx - vy_rs_cr_sy;
        d0.y = vx_rs_cr_sx - vx_rs_sr_sy + vy_rc_sr_sx + vy_rc_cr_sy;
        d0.z = 0.0f;

        d1.x = vx_rc_cr_sx + vx_rc_sr_sy - vy_rs_sr_sx + vy_rs_cr_sy;
        d1.y = vx_rs_cr_sx + vx_rs_sr_sy + vy_rc_sr_sx - vy_rc_cr_sy;
        d1.z = 0.0f;

        DispPolygon(p0, d0, d1, flags);
    } else {
        math::VEC3 corners[4];
        math::VEC3* pCorners = corners;
        CalcQuadCorners(pCorners, &rViewMtx, &pParticle->mParameter.mPosition,
                        &rPivot, vx, vy, rc, rs, sx, sy);

        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        {
            GXPosition(pCorners[0]);
            if (flags != 0) {
                GXTexCoord1x8(0);
            }

            GXPosition(pCorners[1]);
            if (flags != 0) {
                GXTexCoord1x8(1);
            }

            GXPosition(pCorners[2]);
            if (flags != 0) {
                GXTexCoord1x8(2);
            }

            GXPosition(pCorners[3]);
            if (flags != 0) {
                GXTexCoord1x8(3);
            }
        }
        GXEnd();
    }
}

inline void DrawBillboardStrategy::DispParticle_YBillboard(
    Particle* pParticle, const math::MTX34& rViewMtx, f32 vx, f32 vy, f32 vz,
    f32 rc, f32 rs, f32 sx, f32 sy, const math::VEC2& rPivot, int flags) {

#pragma unused(vz)

    math::VEC3 rot;
    pParticle->Draw_GetRotate(&rot);

    math::VEC3 pos;
    math::VEC3Transform(&pos, &rViewMtx, &pParticle->mParameter.mPosition);

    math::VEC3 p0;
    math::VEC3 d0;
    math::VEC3 d1;

    f32 vy_rc = vy * rc;
    f32 vy_rs = vy * rs;

    f32 px = rPivot.x;
    f32 py = rPivot.y;

    if (rot.z != 0.0f) {
        f32 sr, cr;
        ::ef_PSSinCosRad(&sr, &cr, -rot.z);

        f32 cr_sx = cr * sx;
        f32 sr_sx = sr * sx;
        f32 cr_sy = cr * sy;
        f32 sr_sy = sr * sy;

        f32 exp0 = -py - sr_sx * px + cr_sy * py;

        p0.x = pos.x + vx * (px - cr_sx * px - sr_sy * py);
        p0.y = pos.y + vy_rc * exp0;
        p0.z = pos.z + vy_rs * exp0;

        d0.x = vx * (cr_sx - sr_sy);
        d0.y = vy_rc * (sr_sx + cr_sy);
        d0.z = vy_rs * (sr_sx + cr_sy);

        d1.x = vx * (cr_sx + sr_sy);
        d1.y = vy_rc * (sr_sx - cr_sy);
        d1.z = vy_rs * (sr_sx - cr_sy);

    } else {
        p0.x = pos.x + vx * (px - px * sx);
        p0.y = pos.y + vy_rc * (py * sy - py);
        p0.z = pos.z + vy_rs * (py * sy - py);

        d0.x = vx * sx;
        d0.y = vy_rc * sy;
        d0.z = vy_rs * sy;

        d1.x = vx * sx;
        d1.y = -vy_rc * sy;
        d1.z = -vy_rs * sy;
    }

    DispPolygon(p0, d0, d1, flags);
}

inline void DrawBillboardStrategy::DispParticle_Directional(
    Particle* pParticle, const math::MTX34& rViewMtx, f32 vx, f32 vy, f32 vz,
    f32 rc, f32 rs, f32 sx, f32 sy, f32 vs, const math::VEC2& rPivot, int flags) {

#pragma unused(vz)

    math::VEC3 pos;
    math::VEC3Transform(&pos, &rViewMtx, &pParticle->mParameter.mPosition);

    f32 px = rPivot.x;
    f32 py = rPivot.y;

    f32 vx_rc = vx * rc;
    f32 vx_rs = vx * rs;
    f32 vy_rc = vy * rc;
    f32 vy_rs = vy * rs;

    f32 exp0 = px - sx * px;
    f32 exp1 = sy * (vs + py - 1.0f) - py;

    math::VEC3 p0(vx_rc * exp0 + vy_rs * exp1 + pos.x,
                  vx_rs * exp0 - vy_rc * exp1 + pos.y,
                  pos.z);

    f32 vx_rc_sx = vx_rc * sx;
    f32 vx_rs_sx = vx_rs * sx;
    f32 vy_rc_sy_vs = vy_rc * sy * vs;
    f32 vy_rs_sy_vs = vy_rs * sy * vs;

    math::VEC3 d0(vx_rc_sx - vy_rs_sy_vs,
                  vx_rs_sx + vy_rc_sy_vs,
                  0.0f);

    math::VEC3 d1(vx_rc_sx + vy_rs_sy_vs,
                  vx_rs_sx - vy_rc_sy_vs,
                  0.0f);

    DispPolygon(p0, d0, d1, flags);
}

DrawBillboardStrategy::DrawBillboardStrategy() {}

void DrawBillboardStrategy::Draw(const DrawInfo& rInfo,
                                 ParticleManager* pManager) {

    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    switch (rSetting.typeOption) {
    case EmitterDrawSetting::ASSIST_BB_NORMAL:
    case EmitterDrawSetting::ASSIST_BB_NOROLL: {
        DrawNormalBillboard(rInfo, pManager);
        break;
    }

    case EmitterDrawSetting::ASSIST_BB_Y: {
        DrawYBillboard(rInfo, pManager);
        break;
    }

    case EmitterDrawSetting::ASSIST_BB_DIRECTIONAL: {
        DrawDirectionalBillboard(rInfo, pManager);
        break;
    }
    }
}

void DrawBillboardStrategy::DrawNormalBillboard(const DrawInfo& rInfo,
                                                ParticleManager* pManager) {
    math::MTX34 rInfoMtx;
    rInfo.GetViewMtx(&rInfoMtx);

    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    InitGraphics(rInfo, pManager);

    bool flags = mNumTexmap > 0;

    math::VEC2 pivot;
    pivot.x = rSetting.pivotX / 100.0f;
    pivot.y = rSetting.pivotY / 100.0f;

    math::MTX34 viewMtx;
    pManager->CalcGlobalMtx(&viewMtx);
    math::MTX34Mult(&viewMtx, &rInfoMtx, &viewMtx);

    f32 vx = ::ef_MTXColLen(&viewMtx, 0);

    f32 vy = ::ef_MTXColLen(&viewMtx, 1);

    f32 vz = 0.0f;

    f32 rc, rs;
    f32 mag;

    mag =
        EfFSqrt(rInfoMtx._01 * rInfoMtx._01 + rInfoMtx._11 * rInfoMtx._11);
    if (rSetting.typeOption == EmitterDrawSetting::ASSIST_BB_NOROLL ||
        mag == 0.0f) {
        rs = 0.0f;
        rc = 1.0f;
    } else {
        f32 denom = math::FInv(mag);
        rs = -rInfoMtx._01 * denom;
        rc = rInfoMtx._11 * denom;
    }

    GetFirstDrawParticleFunc pGetFirstFunc = GetGetFirstDrawParticleFunc(
        rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER);

    GetNextDrawParticleFunc pGetNextFunc = GetGetNextDrawParticleFunc(
        rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER);

    bool first = true;

    for (Particle* pIt = pGetFirstFunc(pManager); pIt != NULL;
         pIt = pGetNextFunc(pManager, pIt)) {

        f32 sx = pIt->Draw_GetSizeX();
        if (sx < NW4R_MATH_FLT_EPSILON) {
            continue;
        }

        f32 sy = pIt->Draw_GetSizeY();
        if (sy < NW4R_MATH_FLT_EPSILON) {
            continue;
        }

        SetupGP(pIt, rSetting, rInfo, first, false);
        first = false;

        DispParticle_Normal(pIt, viewMtx, vx, vy, vz, rc, rs, sx, sy, pivot,
                            flags);
    }
}

void DrawBillboardStrategy::DrawYBillboard(const DrawInfo& rInfo,
                                           ParticleManager* pManager) {
    math::MTX34 rInfoMtx;
    rInfo.GetViewMtx(&rInfoMtx);

    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    InitGraphics(rInfo, pManager);

    bool flags = mNumTexmap > 0;

    math::VEC2 pivot(rSetting.pivotX / 100.0f, rSetting.pivotY / 100.0f);

    math::MTX34 viewMtx;
    pManager->CalcGlobalMtx(&viewMtx);
    math::MTX34Mult(&viewMtx, &rInfoMtx, &viewMtx);

    f32 vx = ::ef_MTXColLen(&viewMtx, 0);

    f32 vy = ::ef_MTXColLen(&viewMtx, 1);

    f32 vz = 0.0f;

    f32 rc, rs;
    f32 mag;

    mag =
        EfFSqrt(rInfoMtx._11 * rInfoMtx._11 + rInfoMtx._21 * rInfoMtx._21);
    if (mag == 0.0f) {
        rs = 1.0f;
        rc = 0.0f;
    } else {
        f32 denom = math::FInv(mag);
        rs = rInfoMtx._21 * denom;
        rc = rInfoMtx._11 * denom;
    }

    GetFirstDrawParticleFunc pGetFirstFunc = GetGetFirstDrawParticleFunc(
        rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER);

    GetNextDrawParticleFunc pGetNextFunc = GetGetNextDrawParticleFunc(
        rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER);

    bool first = true;

    for (Particle* pIt = pGetFirstFunc(pManager); pIt != NULL;
         pIt = pGetNextFunc(pManager, pIt)) {

        if (pIt->GetLifeStatus() != ReferencedObject::NW4R_EF_LS_ACTIVE) {
            continue;
        }
        
        f32 sx = pIt->Draw_GetSizeX();
        if (sx < NW4R_MATH_FLT_EPSILON) {
            continue;
        }

        f32 sy = pIt->Draw_GetSizeY();
        if (sy < NW4R_MATH_FLT_EPSILON) {
            continue;
        }

        SetupGP(pIt, rSetting, rInfo, first, false);
        first = false;

        DispParticle_YBillboard(pIt, viewMtx, vx, vy, vz, rc, rs, sx, sy, pivot,
                            flags);
    }
}

void DrawBillboardStrategy::DrawDirectionalBillboard(const DrawInfo& rInfo,
                                                     ParticleManager* pManager) {
    math::MTX34 rInfoMtx;
    rInfo.GetViewMtx(&rInfoMtx);

    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    InitGraphics(rInfo, pManager);

    int flags = mNumTexmap > 0;

    math::VEC2 pivot;
    pivot.x = rSetting.pivotX / 100.0f;
    pivot.y = rSetting.pivotY / 100.0f;

    math::MTX34 viewMtx;
    pManager->CalcGlobalMtx(&viewMtx);
    math::MTX34Mult(&viewMtx, &rInfoMtx, &viewMtx);

    f32 vx = ::ef_MTXColLen(&viewMtx, 0);

    f32 vy = ::ef_MTXColLen(&viewMtx, 1);

    f32 vz = 0.0f;
    AheadContext aheadContext(rInfoMtx, pManager);
    CalcAheadFunc pCalcAheadFunc = GetCalcAheadFunc(pManager);

    GetFirstDrawParticleFunc pGetFirstFunc = GetGetFirstDrawParticleFunc(
        rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER);

    GetNextDrawParticleFunc pGetNextFunc = GetGetNextDrawParticleFunc(
        rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER);

    bool first = true;

    for (Particle* pIt = pGetFirstFunc(pManager); pIt != NULL;
         pIt = pGetNextFunc(pManager, pIt)) {

        if (pIt->GetLifeStatus() != ReferencedObject::NW4R_EF_LS_ACTIVE) {
            continue;
        }
        
        f32 sx = pIt->Draw_GetSizeX();
        if (sx < NW4R_MATH_FLT_EPSILON) {
            continue;
        }

        f32 sy = pIt->Draw_GetSizeY();
        if (sy < NW4R_MATH_FLT_EPSILON) {
            continue;
        }

        SetupGP(pIt, rSetting, rInfo, first, false);
        first = false;

        math::VEC3 yAxis;

        pCalcAheadFunc(&yAxis, &aheadContext, pIt);
        math::VEC3TransformNormal(&yAxis, &viewMtx, &yAxis);

        f32 rc, rs;
        f32 mag;

        mag =
            EfFSqrt(yAxis.x * yAxis.x + yAxis.y * yAxis.y);
        if (mag == 0.0f) {
            rs = 0.0f;
            rc = 1.0f;
        } else {
            f32 denom = math::FInv(mag);
            rs = -yAxis.x * denom;
            rc = yAxis.y * denom;
        }

        f32 vs = 1.0f;
        if (rSetting.typeOption0) {
            math::VEC3 v;
            pIt->GetMoveDir(&v);

            vs += 0.5f * EfFSqrt(math::VEC3Dot(&v, &v)) / sy;
        }

        DispParticle_Directional(pIt, viewMtx, vx, vy, vz, rc, rs, sx, sy, vs, pivot,
                            flags);
    }
}


#pragma auto_inline off
void DrawBillboardStrategy::InitGraphics(const DrawInfo& rInfo,
                                         ParticleManager* pManager) {

    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    DrawStrategyImpl::InitGraphics(pManager, rSetting, rInfo);

    GXEnableTexOffsets(GX_TEXCOORD0, TRUE, TRUE);

    GXSetArray(GX_VA_TEX0, billboard_tex0_u8, 2);

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);

    if (mNumTexmap > 0) {
        GXSetVtxDesc(GX_VA_TEX0, GX_INDEX8);
    }

    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);

    math::MTX34 ident;
    math::MTX34Identity(&ident);
    GXLoadPosMtxImm(ident, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
}

#pragma auto_inline reset

DrawStrategyImpl::CalcAheadFunc
DrawBillboardStrategy::GetCalcAheadFunc(ParticleManager* pManager) {

    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    switch (rSetting.typeDir) {
    case EmitterDrawSetting::AHEAD_BB_SPEED: {
        return CalcAhead_Speed;
    }

    case EmitterDrawSetting::AHEAD_BB_EMITTER_CENTER: {
        return CalcAhead_EmitterCenter;
    }

    case EmitterDrawSetting::AHEAD_BB_EMITTER_DESIGN: {
        return CalcAhead_EmitterDesign;
    }

    case EmitterDrawSetting::AHEAD_BB_PARTICLE: {
        return CalcAhead_Particle;
    }

    case EmitterDrawSetting::AHEAD_BILLBOARD_PARTICLE_BOTH: {
        return CalcAhead_ParticleBoth;
    }

    default: {
        return CalcAhead_Speed;
    }
    }
}

} // namespace ef
} // namespace nw4r
