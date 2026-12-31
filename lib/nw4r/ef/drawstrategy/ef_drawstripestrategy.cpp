#include <nw4r/ef.h>
#include <nw4r/math.h>

#include <revolution/GX.h>

extern "C" {
void ef_PSSinCosRad(f32*, f32*, f32);
}

namespace nw4r {
namespace ef {

inline math::MTX34 DrawStripeStrategy::CalcMtxParticle(
    AheadContextStripe* pContext, u32 flags, Particle* pParticle,
    const math::VEC3& rAxisY, const math::VEC3& rPos) {
    math::VEC3 xAxis;
    math::VEC3 zAxis;
    if (!(flags & FLAG_BILLBOARD)) {
        math::VEC3Cross(&xAxis, &rAxisY, &pParticle->mPrevAxis);
    } else {
        math::VEC3Cross(&xAxis, &rAxisY, &pContext->mScreenAxisZ);
    }

    if (!Normalize(&xAxis)) {
        xAxis = pContext->mEmitterAxisX;
    }

    math::VEC3Cross(&zAxis, &xAxis, &rAxisY);
    Normalize(&zAxis);
    pParticle->mPrevAxis = zAxis;

    // clang-format off
    return math::MTX34(
        xAxis.x, rAxisY.x, zAxis.x, rPos.x,
        xAxis.y, rAxisY.y, zAxis.y, rPos.y,
        xAxis.z, rAxisY.z, zAxis.z, rPos.z);
    // clang-format on
}

DrawStripeStrategy::DrawStripeStrategy() {}

inline math::MTX34 CalcStripeLocalMtx(Particle* pParticle, f32 px) {
    math::VEC3 rot;
    pParticle->Draw_GetRotate(&rot);
    f32 sx = pParticle->Draw_GetSizeX();

    f32 c, s;
    ::ef_PSSinCosRad(&s, &c, rot.y);
    s *= sx;
    c *= sx;

    // clang-format off
    return math::MTX34(
           c, 0.0f,   -s, px - c * px,
        0.0f, 1.0f, 0.0f, 0.0f,
           s, 0.0f,    c, -s * px);
    // clang-format on
}

inline void DrawStripeStrategy::DispParticle_Stripe(
    AheadContextStripe* pContext, u32 flags, Particle* pParticle,
    CalcAheadFunc pCalcAheadFunc, const math::VEC3& rPos, f32 px, f32 texCoord,
    const math::VEC3& rP0, const math::VEC3& rP1) {

    if (pParticle == NULL) {
        pParticle = GetYoungestDrawParticle(pContext->mCommon.mParticleManager);
    }

    math::MTX34 mtx;

    math::VEC3 yAxis;
    pCalcAheadFunc(&yAxis, pContext, pParticle);

    math::VEC3 v0;
    math::VEC3 v1;

    math::MTX34 mtxParticle =
        CalcMtxParticle(pContext, flags, pParticle, yAxis, rPos);

    math::MTX34 locMtx = CalcStripeLocalMtx(pParticle, px);

    math::MTX34Mult(&mtx, &mtxParticle, &locMtx);

    math::VEC3Transform(&v0, &mtx, &rP0);
    math::VEC3Transform(&v1, &mtx, &rP1);

    GXPosition3f32(v0.x, v0.y, v0.z);
    if (flags & FLAG_TEXCOORD) {
        GXTexCoord2f32(1.0f, texCoord);
    }

    GXPosition3f32(v1.x, v1.y, v1.z);
    if (flags & FLAG_TEXCOORD) {
        GXTexCoord2f32(0.0f, texCoord);
    }
}

#pragma dont_inline on
void DrawStripeStrategy::DrawStripe(AheadContextStripe* pContext, u32 flags,
                                    const math::VEC3& rP0,
                                    const math::VEC3& rP1) {
    ParticleManager* pManager = pContext->mCommon.mParticleManager;
    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    CalcAheadFunc pCalcAheadFunc = GetCalcAheadFunc(pManager);

    u32 drawOrder = rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER;
    GetFirstDrawParticleFunc pGetFirstFunc =
        GetGetFirstDrawParticleFunc(drawOrder);
    GetNextDrawParticleFunc pGetNextFunc =
        GetGetNextDrawParticleFunc(drawOrder);

    int numVert = GetNumDrawParticle(pManager);
    f32 px = rSetting.pivotX * 0.01f;

    u8 conn = rSetting.typeOption2 & 0x7;
    bool isRing = conn == CONNECT_RING;
    bool isEmitter = conn == CONNECT_EMITTER;

    if (isRing || isEmitter) {
        numVert++;
    }

    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, static_cast<u16>(numVert * 2));

    f32 texStep;
    if (GetStripeTexCoordType(rSetting) == 0x40) {
        texStep = 1.0f;
    } else {
        texStep = math::FInv(numVert - 1);
    }

    s32 idx;
    s32 step;
    if ((rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER) == 0) {
        idx = 0;
        step = 1;
    } else {
        idx = numVert - 1;
        step = -1;
    }

    if (isEmitter && drawOrder == 0) {
        DispParticle_Stripe(pContext, flags, NULL, pCalcAheadFunc,
                            pContext->mCommon.mEmitterCenter, px, texStep * idx,
                            rP0, rP1);
        idx += step;
    }

    for (Particle* pParticle = pGetFirstFunc(pManager); pParticle != NULL;
         pParticle = pGetNextFunc(pManager, pParticle), idx += step) {
        DispParticle_Stripe(pContext, flags, pParticle, pCalcAheadFunc,
                            pParticle->mParameter.mPosition, px, texStep * idx,
                            rP0, rP1);
    }

    if (isRing) {
        Particle* pFirst = pGetFirstFunc(pManager);
        DispParticle_Stripe(pContext, flags, pFirst, pCalcAheadFunc,
                            pFirst->mParameter.mPosition, px, texStep * idx,
                            rP0, rP1);
    }

    if (isEmitter && drawOrder != 0) {
        DispParticle_Stripe(pContext, flags, NULL, pCalcAheadFunc,
                            pContext->mCommon.mEmitterCenter, px, texStep * idx,
                            rP0, rP1);
    }

    GXEnd();
}
#pragma dont_inline reset

void DrawStripeStrategy::CalcVertexTube(VertexTube* pResult,
                                        AheadContextStripe* pContext, u32 flags,
                                        Particle* pParticle,
                                        CalcAheadFunc pCalcAheadFunc, f32 px,
                                        f32 py, f32 texCoord) {
    math::VEC3 yAxis;
    pCalcAheadFunc(&yAxis, pContext, pParticle);

    math::MTX34 mtxParticle = CalcMtxParticle(
        pContext, flags, pParticle, yAxis, pParticle->mParameter.mPosition);

    math::VEC3 rot;
    pParticle->Draw_GetRotate(&rot);
    f32 sx = pParticle->Draw_GetSizeX();
    f32 sy = pParticle->Draw_GetSizeY();

    f32 s, c;
    ::ef_PSSinCosRad(&s, &c, rot.y);

    // clang-format off
    math::MTX34 locMtx(
        c * sx, 0.0f, -s * sy, px - px * (c * sx) + py * (s * sy),
          0.0f, 1.0f,    0.0f, 0.0f,
        s * sx, 0.0f,  c * sy, py - px * (s * sx) - py * (c * sy));
    // clang-format on

    math::MTX34 mtx;
    math::MTX34Mult(&mtx, &mtxParticle, &locMtx);

    pResult->mCenter = math::VEC3(mtx._03, mtx._13, mtx._23);
    math::VEC3TransformNormal(&pResult->mX, &mtx, &mXUnitVec);
    math::VEC3TransformNormal(&pResult->mZ, &mtx, &mZUnitVec);
    pResult->mTexCoord = texCoord;
}

void DrawStripeStrategy::DispTube(const VertexTube& rV0, const VertexTube& rV1,
                                  u32 flags, int numDiv,
                                  const Trigonometric* pTrig) {
    f32 invDiv = math::FInv(numDiv);
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, static_cast<u16>(numDiv * 2 + 2));

    if (flags & FLAG_REVERSE) {
        for (int i = 0; i <= numDiv; i++) {
            f32 s = pTrig[i].mSin;
            f32 c = pTrig[i].mCos;

            GXPosition((rV0.mX * c + rV0.mZ * s) + rV0.mCenter);
            if (flags & FLAG_TEXCOORD) {
                GXTexCoord2f32(invDiv * i, rV0.mTexCoord);
            }

            GXPosition((rV1.mX * c + rV1.mZ * s) + rV1.mCenter);
            if (flags & FLAG_TEXCOORD) {
                GXTexCoord2f32(invDiv * i, rV1.mTexCoord);
            }
        }
    } else {
        for (int i = 0; i <= numDiv; i++) {
            f32 s = pTrig[i].mSin;
            f32 c = pTrig[i].mCos;

            GXPosition((rV1.mX * c + rV1.mZ * s) + rV1.mCenter);
            if (flags & FLAG_TEXCOORD) {
                GXTexCoord2f32(invDiv * i, rV1.mTexCoord);
            }

            GXPosition((rV0.mX * c + rV0.mZ * s) + rV0.mCenter);
            if (flags & FLAG_TEXCOORD) {
                GXTexCoord2f32(invDiv * i, rV0.mTexCoord);
            }
        }
    }

    GXEnd();
}

void DrawStripeStrategy::DrawTubeNormal(AheadContextStripe* pContext,
                                        u32 flags) {
    ParticleManager* pManager = pContext->mCommon.mParticleManager;
    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    CalcAheadFunc pCalcAheadFunc = GetCalcAheadFunc(pManager);

    u32 drawOrder = rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER;
    GetFirstDrawParticleFunc pGetFirstFunc =
        GetGetFirstDrawParticleFunc(drawOrder);
    GetNextDrawParticleFunc pGetNextFunc =
        GetGetNextDrawParticleFunc(drawOrder);

    f32 px = rSetting.pivotX * 0.01f;
    f32 py = rSetting.pivotY * 0.01f;

    int numPtcl = GetNumDrawParticle(pManager);
    f32 texStep;
    if (GetStripeTexCoordType(rSetting) != 0x40) {
        texStep = math::FInv(numPtcl - 1);
    } else {
        texStep = 1.0f;
    }

    s32 idx = 0;
    s32 step = 1;
    if (drawOrder != 0) {
        idx = numPtcl - 1;
        step = -1;
    }

    Particle* pParticle = pGetFirstFunc(pManager);

    VertexTube curr;
    VertexTube prev;

    CalcVertexTube(&curr, pContext, flags, pParticle, pCalcAheadFunc, px, py,
                   texStep * idx);
    idx += step;

    for (pParticle = pGetNextFunc(pManager, pParticle); pParticle != NULL;
         pParticle = pGetNextFunc(pManager, pParticle), idx += step) {
        prev = curr;
        CalcVertexTube(&curr, pContext, flags, pParticle, pCalcAheadFunc, px,
                       py, texStep * idx);
        DispTube(prev, curr, flags, rSetting.typeOption0,
                 pContext->mTrigonometric);
    }
}

void DrawStripeStrategy::DrawTubeRing(AheadContextStripe* pContext, u32 flags) {
    ParticleManager* pManager = pContext->mCommon.mParticleManager;
    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    CalcAheadFunc pCalcAheadFunc = GetCalcAheadFunc(pManager);

    u32 drawOrder = rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER;
    GetFirstDrawParticleFunc pGetFirstFunc =
        GetGetFirstDrawParticleFunc(drawOrder);
    GetNextDrawParticleFunc pGetNextFunc =
        GetGetNextDrawParticleFunc(drawOrder);

    f32 px = rSetting.pivotX * 0.01f;
    f32 py = rSetting.pivotY * 0.01f;

    int numPtcl = GetNumDrawParticle(pManager);
    f32 texStep;
    if (GetStripeTexCoordType(rSetting) != 0x40) {
        texStep = math::FInv(numPtcl);
    } else {
        texStep = 1.0f;
    }

    s32 idx = 0;
    s32 step = 1;
    if (drawOrder != 0) {
        idx = numPtcl;
        step = -1;
    }

    Particle* pParticle = pGetFirstFunc(pManager);

    VertexTube curr;
    VertexTube prev;
    VertexTube first;

    CalcVertexTube(&first, pContext, flags, pParticle, pCalcAheadFunc, px, py,
                   texStep * idx);
    curr = first;
    idx += step;

    for (pParticle = pGetNextFunc(pManager, pParticle); pParticle != NULL;
         pParticle = pGetNextFunc(pManager, pParticle), idx += step) {
        prev = curr;
        CalcVertexTube(&curr, pContext, flags, pParticle, pCalcAheadFunc, px,
                       py, texStep * idx);
        DispTube(prev, curr, flags, rSetting.typeOption0,
                 pContext->mTrigonometric);
    }

    first.mTexCoord = texStep * idx;
    DispTube(curr, first, flags, rSetting.typeOption0,
             pContext->mTrigonometric);
}

void DrawStripeStrategy::DrawTubeEmitter(AheadContextStripe* pContext,
                                         u32 flags) {
    ParticleManager* pManager = pContext->mCommon.mParticleManager;
    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    CalcAheadFunc pCalcAheadFunc = GetCalcAheadFunc(pManager);

    u32 drawOrder = rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER;
    GetFirstDrawParticleFunc pGetFirstFunc =
        GetGetFirstDrawParticleFunc(drawOrder);
    GetNextDrawParticleFunc pGetNextFunc =
        GetGetNextDrawParticleFunc(drawOrder);

    f32 px = rSetting.pivotX * 0.01f;
    f32 py = rSetting.pivotY * 0.01f;

    int numPtcl = GetNumDrawParticle(pManager);
    f32 texStep;
    if (GetStripeTexCoordType(rSetting) != 0x40) {
        texStep = math::FInv(numPtcl);
    } else {
        texStep = 1.0f;
    }

    s32 idx = 0;
    s32 step = 1;
    if (drawOrder != 0) {
        idx = numPtcl;
        step = -1;
    }

    Particle* pParticle = pGetFirstFunc(pManager);

    VertexTube curr;
    VertexTube prev;

    CalcVertexTube(&prev, pContext, flags, pParticle, pCalcAheadFunc, px, py,
                   texStep * idx);
    idx += step;

    curr = prev;
    curr.mTexCoord = texStep * idx;

    Particle* pYoungest = GetYoungestDrawParticle(pManager);
    prev.mCenter +=
        pContext->mCommon.mEmitterCenter - pYoungest->mParameter.mPosition;
    idx += step;

    DispTube(prev, curr, flags, rSetting.typeOption0,
             pContext->mTrigonometric);

    for (pParticle = pGetNextFunc(pManager, pParticle); pParticle != NULL;
         pParticle = pGetNextFunc(pManager, pParticle), idx += step) {
        prev = curr;
        CalcVertexTube(&curr, pContext, flags, pParticle, pCalcAheadFunc, px,
                       py, texStep * idx);
        DispTube(prev, curr, flags, rSetting.typeOption0,
                 pContext->mTrigonometric);
    }
}

void DrawStripeStrategy::DrawTube(AheadContextStripe* pContext, u32 flags) {
    ParticleManager* pManager = pContext->mCommon.mParticleManager;
    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    int numDiv = rSetting.typeOption0;
    if (numDiv < 3) {
        return;
    }

    Trigonometric* pCur;
    Trigonometric* pTrig = static_cast<Trigonometric*>(
        __alloca(sizeof(Trigonometric) * (numDiv + 1)));
    if (pTrig == NULL) {
        return;
    }

    f32 step = 360.0f / numDiv;
    pTrig[0].mCos = 1.0f;
    pTrig[0].mSin = 0.0f;

    pCur = pTrig + 1;
    for (int i = 1; i < numDiv; pCur++, i++) {
        math::SinCosDeg(&pCur->mSin, &pCur->mCos, step * i);
    }

    pTrig[numDiv].mCos = 1.0f;
    pTrig[numDiv].mSin = 0.0f;
    pContext->mTrigonometric = pTrig;

    switch (rSetting.typeOption2 & 0x7) {
    default: {
        GXSetCullMode(GX_CULL_FRONT);
        DrawTubeNormal(pContext, flags);
        GXSetCullMode(GX_CULL_BACK);
        DrawTubeNormal(pContext, flags);
        break;
    }
    case CONNECT_RING: {
        GXSetCullMode(GX_CULL_FRONT);
        DrawTubeRing(pContext, flags);
        GXSetCullMode(GX_CULL_BACK);
        DrawTubeRing(pContext, flags);
        break;
    }
    case CONNECT_EMITTER: {
        GXSetCullMode(GX_CULL_FRONT);
        DrawTubeEmitter(pContext, flags);
        GXSetCullMode(GX_CULL_BACK);
        DrawTubeEmitter(pContext, flags);
        break;
    }
    }
}

void DrawStripeStrategy::Draw(const DrawInfo& rInfo,
                              ParticleManager* pManager) {
    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();
    int numPtcl = GetNumDrawParticle(pManager);

    if (numPtcl == 0) {
        return;
    }

    math::MTX34 viewMtx;
    rInfo.GetViewMtx(&viewMtx);
    AheadContextStripe aheadContext(viewMtx, pManager);

    math::VEC3 prevAxis = CalcPrevAxis(rSetting, aheadContext);

    for (Particle* pParticle = GetYoungestParticle(pManager);
         pParticle != NULL;
         pParticle = GetElderParticle(pManager, pParticle)) {
        if (pParticle->mPrevAxis.x <= 1.0f) {
            break;
        }
        pParticle->mPrevAxis = prevAxis;
    }

    u32 drawOrder = rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER;
    u32 flags = ((rSetting.typeOption == 2) ? FLAG_BILLBOARD : 0) |
                ((drawOrder != 0) ? FLAG_REVERSE : 0);

    int conn = rSetting.typeOption2 & 0x7;
    if ((conn == CONNECT_RING && numPtcl < 3) ||
        (conn == CONNECT_NORMAL && numPtcl < 2)) {
        CalcAheadFunc pCalcAheadFunc = GetCalcAheadFunc(pManager);
        GetFirstDrawParticleFunc pGetFirstFunc =
            GetGetFirstDrawParticleFunc(drawOrder);
        GetNextDrawParticleFunc pGetNextFunc =
            GetGetNextDrawParticleFunc(drawOrder);

        for (Particle* pParticle = pGetFirstFunc(pManager); pParticle != NULL;
             pParticle = pGetNextFunc(pManager, pParticle)) {
            math::VEC3 yAxis;
            pCalcAheadFunc(&yAxis, &aheadContext, pParticle);

            CalcMtxParticle(&aheadContext, flags, pParticle, yAxis,
                            pParticle->mParameter.mPosition);
        }
        return;
    }

    DrawStrategyImpl::InitGraphics(
        pManager, *pManager->mResource->GetEmitterDrawSetting(), rInfo);

    GXEnableTexOffsets(GX_TEXCOORD0, GX_TRUE, GX_TRUE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    if (mNumTexmap > 0) {
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    }

    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetCurrentMtx(GX_PNMTX0);

    flags |= (mNumTexmap != 0) ? FLAG_TEXCOORD : 0;

    math::MTX34 posMtx;
    rInfo.GetViewMtx(&posMtx);
    math::MTX34Mult(&posMtx, &posMtx, &aheadContext.mCommon.mParticleManagerMtx);
    GXLoadPosMtxImm(posMtx, GX_PNMTX0);

    if (flags & FLAG_BILLBOARD) {
        math::MTX34 inv;
        if (math::MTX34Inv(&inv, &posMtx)) {
            aheadContext.mScreenAxisZ = math::VEC3(inv._02, inv._12, inv._22);
        } else {
            aheadContext.mScreenAxisZ = math::VEC3(0.0f, 0.0f, 1.0f);
        }
    }

    SetupGP(GetGetFirstDrawParticleFunc(
                rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER)(pManager),
            rSetting, rInfo, true, false);

    switch (rSetting.typeOption) {
    default: {
        DrawStripe(&aheadContext, flags, math::VEC3(1.0f, 0.0f, 0.0f),
                   math::VEC3(-1.0f, 0.0f, 0.0f));
        if (rSetting.typeOption == 1) {
            DrawStripe(&aheadContext, flags, math::VEC3(0.0f, 0.0f, -1.0f),
                       math::VEC3(0.0f, 0.0f, 1.0f));
        }
        break;
    }
    case 3: {
        DrawTube(&aheadContext, flags);
        break;
    }
    }
}

math::VEC3 DrawStripeStrategy::CalcPrevAxis(const EmitterDrawSetting& rSetting,
                                            const AheadContextStripe& rContext) {
    math::VEC3 axis;

    switch (rSetting.typeOption2 & 0x38) {
    case 0x08: {
        math::VEC3TransformNormal(&axis, &rContext.mCommon.mEmitterMtx,
                                  &mXUnitVec);
        math::VEC3TransformNormal(&axis, &rContext.mCommon.mParticleManagerMtxInv,
                                  &axis);
        break;
    }
    default: {
        axis = rContext.mCommon.mEmitterAxisY;
        return axis;
    }
    case 0x10: {
        math::VEC3TransformNormal(&axis, &rContext.mCommon.mEmitterMtx,
                                  &mZUnitVec);
        math::VEC3TransformNormal(&axis, &rContext.mCommon.mParticleManagerMtxInv,
                                  &axis);
        break;
    }
    case 0x18: {
        math::VEC3 diag(1.0f, 1.0f, 1.0f);
        math::VEC3TransformNormal(&axis, &rContext.mCommon.mEmitterMtx, &diag);
        math::VEC3TransformNormal(&axis, &rContext.mCommon.mParticleManagerMtxInv,
                                  &axis);
        break;
    }
    }

    if (!Normalize(&axis)) {
        axis = rContext.mCommon.mEmitterAxisY;
    }

    return axis;
}

DrawStrategyImpl::CalcAheadFunc
DrawStripeStrategy::GetCalcAheadFunc(ParticleManager* pManager) {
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
        return CalcAhead_Particle_Stripe;
    }
    case EmitterDrawSetting::AHEAD_CMN_NODESIGN: {
        return CalcAhead_NoDesign;
    }
    case EmitterDrawSetting::AHEAD_BB_PARTICLE_BOTH: {
        switch (rSetting.typeOption2 & 0x7) {
        case CONNECT_RING: {
            return CalcAhead_ParticleBoth_Ring;
        }
        case CONNECT_EMITTER: {
            return CalcAhead_ParticleBoth_Emitter;
        }
        default: {
            return CalcAhead_ParticleBoth_Normal;
        }
        }
    }
    default: {
        return CalcAhead_Speed;
    }
    }
}

void DrawStripeStrategy::CalcAhead_Particle_Stripe(math::VEC3* pAxisY,
                                                   AheadContext* pContext,
                                                   Particle* pParticle) {
    Particle* pYounger =
        GetYoungerDrawParticle(pContext->mCommon.mParticleManager, pParticle);

    if (pYounger != NULL) {
        math::VEC3Sub(pAxisY, &pParticle->mParameter.mPosition,
                      &pYounger->mParameter.mPosition);
    } else {
        math::VEC3Sub(pAxisY, &pParticle->mParameter.mPosition,
                      &pContext->mCommon.mEmitterCenter);
    }

    if (!Normalize(pAxisY)) {
        *pAxisY = pContext->mCommon.mEmitterAxisY;
    }
}

void DrawStripeStrategy::CalcAhead_ParticleBoth_Normal(math::VEC3* pAxisY,
                                                       AheadContext* pContext,
                                                       Particle* pParticle) {
    Particle* pElder =
        GetElderDrawParticle(pContext->mCommon.mParticleManager, pParticle);
    Particle* pYounger =
        GetYoungerDrawParticle(pContext->mCommon.mParticleManager, pParticle);

    math::VEC3 elderPos(0.0f, 0.0f, 0.0f);
    if (pElder != NULL) {
        math::VEC3Sub(&elderPos, &pElder->mParameter.mPosition,
                      &pParticle->mParameter.mPosition);
        if (!Normalize(&elderPos)) {
            elderPos = math::VEC3(0.0f, 0.0f, 0.0f);
        }
    }

    math::VEC3 youngerPos(0.0f, 0.0f, 0.0f);
    if (pYounger != NULL) {
        math::VEC3Sub(&youngerPos, &pYounger->mParameter.mPosition,
                      &pParticle->mParameter.mPosition);
        if (!Normalize(&youngerPos)) {
            youngerPos = math::VEC3(0.0f, 0.0f, 0.0f);
        }
    }

    math::VEC3Sub(pAxisY, &elderPos, &youngerPos);

    if (!Normalize(pAxisY)) {
        *pAxisY = pContext->mCommon.mEmitterAxisY;
    }
}

void DrawStripeStrategy::CalcAhead_ParticleBoth_Ring(math::VEC3* pAxisY,
                                                     AheadContext* pContext,
                                                     Particle* pParticle) {
    Particle* pElder =
        GetElderDrawParticle(pContext->mCommon.mParticleManager, pParticle);
    if (pElder == NULL) {
        pElder = GetYoungestDrawParticle(pContext->mCommon.mParticleManager);
    }

    Particle* pYounger =
        GetYoungerDrawParticle(pContext->mCommon.mParticleManager, pParticle);
    if (pYounger == NULL) {
        pYounger = GetOldestDrawParticle(pContext->mCommon.mParticleManager);
    }

    math::VEC3 elderPos;
    math::VEC3Sub(&elderPos, &pElder->mParameter.mPosition,
                  &pParticle->mParameter.mPosition);
    if (!Normalize(&elderPos)) {
        elderPos = math::VEC3(0.0f, 0.0f, 0.0f);
    }

    math::VEC3 youngerPos;
    math::VEC3Sub(&youngerPos, &pYounger->mParameter.mPosition,
                  &pParticle->mParameter.mPosition);
    if (!Normalize(&youngerPos)) {
        youngerPos = math::VEC3(0.0f, 0.0f, 0.0f);
    }

    math::VEC3Sub(pAxisY, &elderPos, &youngerPos);

    if (!Normalize(pAxisY)) {
        *pAxisY = pContext->mCommon.mEmitterAxisY;
    }
}

void DrawStripeStrategy::CalcAhead_ParticleBoth_Emitter(math::VEC3* pAxisY,
                                                        AheadContext* pContext,
                                                        Particle* pParticle) {
    Particle* pElder =
        GetElderDrawParticle(pContext->mCommon.mParticleManager, pParticle);
    Particle* pYounger =
        GetYoungerDrawParticle(pContext->mCommon.mParticleManager, pParticle);

    math::VEC3 elderPos(0.0f, 0.0f, 0.0f);
    if (pElder != NULL) {
        math::VEC3Sub(&elderPos, &pElder->mParameter.mPosition,
                      &pParticle->mParameter.mPosition);
        Normalize(&elderPos);
    }

    math::VEC3 youngerPos;
    if (pYounger != NULL) {
        math::VEC3Sub(&youngerPos, &pYounger->mParameter.mPosition,
                      &pParticle->mParameter.mPosition);
    } else {
        math::VEC3Sub(&youngerPos, &pContext->mCommon.mEmitterCenter,
                      &pParticle->mParameter.mPosition);
    }
    Normalize(&youngerPos);

    math::VEC3Sub(pAxisY, &elderPos, &youngerPos);

    if (!Normalize(pAxisY)) {
        *pAxisY = pContext->mCommon.mEmitterAxisY;
    }
}

} // namespace ef
} // namespace nw4r
