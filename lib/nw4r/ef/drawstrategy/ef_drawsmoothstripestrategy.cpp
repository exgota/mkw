#include <nw4r/ef.h>
#include <nw4r/math.h>

#include <revolution/GX.h>

extern "C" {
void ef_PSSinCosRad(f32*, f32*, f32);
}

namespace nw4r {
namespace ef {

namespace {

inline math::MTX34 CalcStripeLocalMtx(Particle* pParticle, f32 px) {
    math::VEC3 rot;
    pParticle->Draw_GetRotate(&rot);
    f32 sx = pParticle->Draw_GetSizeX();

    f32 c, s;
    ::ef_PSSinCosRad(&s, &c, rot.y);
    c *= sx;
    s *= sx;

    // clang-format off
    return math::MTX34(
           c, 0.0f,   -s, px - c * px,
        0.0f, 1.0f, 0.0f, 0.0f,
           s, 0.0f,    c, -s * px);
    // clang-format on
}

} // namespace

inline math::MTX34 DrawSmoothStripeStrategy::CalcMtxParticle(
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

DrawSmoothStripeStrategy::DrawSmoothStripeStrategy() {}

void DrawSmoothStripeStrategy::CalcVertexStripe(
    Vertex* pResult, AheadContextStripe* pContext, u32 flags,
    Particle* pParticle, CalcAheadFunc pCalcAheadFunc, const math::VEC3& rPos,
    f32 px, f32 texCoord, const math::VEC3& rP0, const math::VEC3& rP1) {
    math::MTX34 mtx;

    math::VEC3 yAxis;
    pCalcAheadFunc(&yAxis, pContext, pParticle);

    math::MTX34 mtxParticle =
        CalcMtxParticle(pContext, flags, pParticle, yAxis, rPos);

    math::MTX34 locMtx = CalcStripeLocalMtx(pParticle, px);

    math::MTX34Mult(&mtx, &mtxParticle, &locMtx);

    math::VEC3Transform(&pResult->mVertex0, &mtx, &rP0);
    math::VEC3Transform(&pResult->mVertex1, &mtx, &rP1);
    pResult->mTexCoord = texCoord;
}

void DrawSmoothStripeStrategy::CalcVertexTube(
    VertexTube* pResult, AheadContextStripe* pContext, u32 flags,
    Particle* pParticle, CalcAheadFunc pCalcAheadFunc, f32 px, f32 py,
    f32 texCoord) {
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

void DrawSmoothStripeStrategy::DispStripe(int numDiv, const Vertex& rV0,
                                          const Vertex& rV1, const Vertex& rV2,
                                          u32 flags) {
    f32 invDiv = math::FInv(numDiv);
    for (int i = 0; i < numDiv; i++) {
        f32 t = i * invDiv;
        BSpline bs(t);
        Vertex v(rV0, rV1, rV2, bs);
        f32 tex = v.mTexCoord;

        GXPosition(v.mVertex0);
        if (flags & FLAG_TEXCOORD) {
            GXTexCoord2f32(1.0f, tex);
        }

        GXPosition(v.mVertex1);
        if (flags & FLAG_TEXCOORD) {
            GXTexCoord2f32(0.0f, tex);
        }
    }
}

void DrawSmoothStripeStrategy::DispStripeEnd(const Vertex& rV0,
                                             const Vertex& rV1,
                                             const Vertex& rV2, u32 flags) {
    BSpline bs(1.0f);
    Vertex v(rV0, rV1, rV2, bs);
    f32 tex = v.mTexCoord;

    GXPosition(v.mVertex0);
    if (flags & FLAG_TEXCOORD) {
        GXTexCoord2f32(1.0f, tex);
    }

    GXPosition(v.mVertex1);
    if (flags & FLAG_TEXCOORD) {
        GXTexCoord2f32(0.0f, tex);
    }
}

void DrawSmoothStripeStrategy::DispTube(int numInterp, int numCircleDiv,
                                        const VertexTube& rV0,
                                        const VertexTube& rV1,
                                        const VertexTube& rV2, u32 flags,
                                        const Trigonometric* pTrig) {
    f32 invInterp = math::FInv(numInterp);
    f32 invCircle = math::FInv(numCircleDiv);

    BSpline bs(0.0f);
    VertexTube prev;
    VertexTube curr(rV0, rV1, rV2, bs);

    for (int i = 1; i <= numInterp; i++) {
        prev = curr;
        f32 t = i * invInterp;
        bs = BSpline(t);
        curr = VertexTube(rV0, rV1, rV2, bs);

        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0,
                static_cast<u16>(numCircleDiv * 2 + 2));

        if (flags & FLAG_REVERSE) {
            for (int j = 0; j <= numCircleDiv; j++) {
                f32 s = pTrig[j].mSin;
                f32 c = pTrig[j].mCos;

                GXPosition((prev.mX * c + prev.mZ * s) + prev.mCenter);
                if (flags & FLAG_TEXCOORD) {
                    GXTexCoord2f32(invCircle * j, prev.mTexCoord);
                }

                GXPosition((curr.mX * c + curr.mZ * s) + curr.mCenter);
                if (flags & FLAG_TEXCOORD) {
                    GXTexCoord2f32(invCircle * j, curr.mTexCoord);
                }
            }
        } else {
            for (int j = 0; j <= numCircleDiv; j++) {
                f32 s = pTrig[j].mSin;
                f32 c = pTrig[j].mCos;

                GXPosition((curr.mX * c + curr.mZ * s) + curr.mCenter);
                if (flags & FLAG_TEXCOORD) {
                    GXTexCoord2f32(invCircle * j, curr.mTexCoord);
                }

                GXPosition((prev.mX * c + prev.mZ * s) + prev.mCenter);
                if (flags & FLAG_TEXCOORD) {
                    GXTexCoord2f32(invCircle * j, prev.mTexCoord);
                }
            }
        }

        GXEnd();
    }
}

#pragma dont_inline on
void DrawSmoothStripeStrategy::DrawStripeNormal(AheadContextStripe* pContext,
                                                int numDiv, u32 flags,
                                                const math::VEC3& rP0,
                                                const math::VEC3& rP1) {
    ParticleManager* pManager = pContext->mCommon.mParticleManager;
    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    CalcAheadFunc pCalcAheadFunc = GetCalcAheadFunc(pManager);

    int drawOrder = GetDrawOrder(rSetting);
    GetFirstDrawParticleFunc pGetFirstFunc =
        GetGetFirstDrawParticleFunc(drawOrder);
    GetNextDrawParticleFunc pGetNextFunc =
        GetGetNextDrawParticleFunc(drawOrder);

    int numPtcl = GetNumDrawParticle(pManager);
    f32 px = rSetting.pivotX * 0.01f;

    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0,
            static_cast<u16>((numPtcl * numDiv + 1) * 2));

    f32 texStep;
    if (GetStripeTexCoordType(rSetting) == 0x40) {
        texStep = 1.0f;
    } else {
        texStep = math::FInv(numPtcl - 1);
    }

    s32 idx = 0;
    s32 step = 1;
    if (drawOrder != 0) {
        idx = numPtcl - 1;
        step = -1;
    }

    Vertex vtx[3];
    int prev2;
    int prev = 0;
    int curr = 0;

    Particle* pParticle = pGetFirstFunc(pManager);
    CalcVertexStripe(&vtx[0], pContext, flags, pParticle, pCalcAheadFunc,
                     pParticle->mParameter.mPosition, px, texStep * idx, rP0,
                     rP1);
    idx += step;

    for (pParticle = pGetNextFunc(pManager, pParticle); pParticle != NULL;
         pParticle = pGetNextFunc(pManager, pParticle), idx += step) {
        prev2 = prev;
        prev = curr;
        curr = (curr + 1) % 3;

        CalcVertexStripe(&vtx[curr], pContext, flags, pParticle, pCalcAheadFunc,
                         pParticle->mParameter.mPosition, px, texStep * idx,
                         rP0, rP1);
        DispStripe(numDiv, vtx[prev2], vtx[prev], vtx[curr], flags);
    }

    DispStripe(numDiv, vtx[prev], vtx[curr], vtx[curr], flags);
    DispStripeEnd(vtx[prev], vtx[curr], vtx[curr], flags);

    GXEnd();
}

void DrawSmoothStripeStrategy::DrawStripeRing(AheadContextStripe* pContext,
                                              int numDiv, u32 flags,
                                              const math::VEC3& rP0,
                                              const math::VEC3& rP1) {
    ParticleManager* pManager = pContext->mCommon.mParticleManager;
    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    CalcAheadFunc pCalcAheadFunc = GetCalcAheadFunc(pManager);

    int drawOrder = GetDrawOrder(rSetting);
    GetFirstDrawParticleFunc pGetFirstFunc =
        GetGetFirstDrawParticleFunc(drawOrder);
    GetNextDrawParticleFunc pGetNextFunc =
        GetGetNextDrawParticleFunc(drawOrder);

    int numPtcl = GetNumDrawParticle(pManager);
    f32 px = rSetting.pivotX * 0.01f;

    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0,
            static_cast<u16>((numPtcl * numDiv + 1) * 2));

    f32 texStep;
    if (GetStripeTexCoordType(rSetting) == 0x40) {
        texStep = 0.5f;
    } else {
        texStep = 0.5f / numPtcl;
    }

    s32 idx = -1;
    s32 step = 2;
    if (drawOrder != 0) {
        idx = numPtcl * 2 + 1;
        step = -2;
    }

    Vertex vtx[5];
    math::VEC3 dummy0;
    math::VEC3 dummy1;

    Particle* pParticle = pGetFirstFunc(pManager);
    CalcVertexStripe(&vtx[3], pContext, flags, pParticle, pCalcAheadFunc,
                     pParticle->mParameter.mPosition, px, texStep * idx, rP0,
                     rP1);

    pParticle = pGetNextFunc(pManager, pParticle);
    idx += step;
    CalcVertexStripe(&vtx[4], pContext, flags, pParticle, pCalcAheadFunc,
                     pParticle->mParameter.mPosition, px, texStep * idx, rP0,
                     rP1);

    pParticle = pGetNextFunc(pManager, pParticle);
    idx += step;
    int prev2;
    int prev = 3;
    int curr = 4;

    for (; pParticle != NULL;
         pParticle = pGetNextFunc(pManager, pParticle), idx += step) {
        prev2 = prev;
        prev = curr;
        curr = (curr + 1) % 3;

        CalcVertexStripe(&vtx[curr], pContext, flags, pParticle, pCalcAheadFunc,
                         pParticle->mParameter.mPosition, px, texStep * idx,
                         rP0, rP1);
        DispStripe(numDiv, vtx[prev2], vtx[prev], vtx[curr], flags);
    }

    vtx[3].mTexCoord = texStep * idx;
    DispStripe(numDiv, vtx[prev], vtx[curr], vtx[3], flags);

    idx += step;
    vtx[4].mTexCoord = texStep * idx;
    DispStripe(numDiv, vtx[curr], vtx[3], vtx[4], flags);
    DispStripeEnd(vtx[curr], vtx[3], vtx[4], flags);

    GXEnd();
}

void DrawSmoothStripeStrategy::DrawStripeEmitter(AheadContextStripe* pContext,
                                                 int numDiv, u32 flags,
                                                 const math::VEC3& rP0,
                                                 const math::VEC3& rP1) {
    ParticleManager* pManager = pContext->mCommon.mParticleManager;
    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    CalcAheadFunc pCalcAheadFunc = GetCalcAheadFunc(pManager);

    int drawOrder = GetDrawOrder(rSetting);
    GetFirstDrawParticleFunc pGetFirstFunc =
        GetGetFirstDrawParticleFunc(drawOrder);
    GetNextDrawParticleFunc pGetNextFunc =
        GetGetNextDrawParticleFunc(drawOrder);

    f32 px = rSetting.pivotX * 0.01f;

    Particle* pYoungest =
        GetYoungestDrawParticle(pContext->mCommon.mParticleManager);
    math::VEC3 offset =
        pContext->mCommon.mEmitterCenter - pYoungest->mParameter.mPosition;

    int numPtcl = GetNumDrawParticle(pManager);

    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0,
            static_cast<u16>(((numPtcl + 1) * numDiv + 1) * 2));

    f32 texStep;
    if (GetStripeTexCoordType(rSetting) == 0x40) {
        texStep = 1.0f;
    } else {
        texStep = math::FInv(numPtcl);
    }

    s32 idx = 0;
    s32 step = 1;
    if (drawOrder != 0) {
        idx = numPtcl;
        step = -1;
    }

    Vertex vtx[3];
    int prev2;
    int prev = 0;
    int curr = 0;
    math::VEC3 dummy0;
    math::VEC3 dummy1;

    Particle* pParticle = pGetFirstFunc(pManager);
    CalcVertexStripe(&vtx[0], pContext, flags, pParticle, pCalcAheadFunc,
                     pParticle->mParameter.mPosition, px, texStep * idx, rP0,
                     rP1);
    idx += step;

    if (drawOrder == 0) {
        curr = 1;
        vtx[1] = vtx[0];
        vtx[1].mTexCoord = texStep * idx;
        vtx[0].mVertex0 += offset;
        vtx[0].mVertex1 += offset;
        idx += step;
        DispStripe(numDiv, vtx[0], vtx[0], vtx[1], flags);
    }

    for (pParticle = pGetNextFunc(pManager, pParticle); pParticle != NULL;
         pParticle = pGetNextFunc(pManager, pParticle), idx += step) {
        prev2 = prev;
        prev = curr;
        curr = (curr + 1) % 3;

        CalcVertexStripe(&vtx[curr], pContext, flags, pParticle, pCalcAheadFunc,
                         pParticle->mParameter.mPosition, px, texStep * idx,
                         rP0, rP1);
        DispStripe(numDiv, vtx[prev2], vtx[prev], vtx[curr], flags);
    }

    if (drawOrder != 0) {
        prev2 = prev;
        prev = curr;
        curr = (curr + 1) % 3;

        vtx[curr] = Vertex(vtx[prev].mVertex0 + offset,
                           vtx[prev].mVertex1 + offset, texStep * idx);
        DispStripe(numDiv, vtx[prev2], vtx[prev], vtx[curr], flags);
    }

    DispStripe(numDiv, vtx[prev], vtx[curr], vtx[curr], flags);
    DispStripeEnd(vtx[prev], vtx[curr], vtx[curr], flags);

    GXEnd();
}
#pragma dont_inline reset

inline void DrawSmoothStripeStrategy::DrawStripe(AheadContextStripe* pContext,
                                                 int numDiv, u32 flags,
                                                 const math::VEC3& rP0,
                                                 const math::VEC3& rP1) {
    const EmitterDrawSetting& rSetting =
        *pContext->mCommon.mParticleManager->mResource->GetEmitterDrawSetting();

    switch (rSetting.typeOption2 & 0x7) {
    default: {
        DrawStripeNormal(pContext, numDiv, flags, rP0, rP1);
        break;
    }
    case CONNECT_RING: {
        DrawStripeRing(pContext, numDiv, flags, rP0, rP1);
        break;
    }
    case CONNECT_EMITTER: {
        DrawStripeEmitter(pContext, numDiv, flags, rP0, rP1);
        break;
    }
    }
}

void DrawSmoothStripeStrategy::DrawTubeNormal(AheadContextStripe* pContext,
                                              int numInterp, u32 flags) {
    ParticleManager* pManager = pContext->mCommon.mParticleManager;
    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    CalcAheadFunc pCalcAheadFunc = GetCalcAheadFunc(pManager);

    int drawOrder = GetDrawOrder(rSetting);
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

    VertexTube vtx[3];
    int prev2;
    int prev = 0;
    int curr = 0;

    Particle* pParticle = pGetFirstFunc(pManager);
    CalcVertexTube(&vtx[0], pContext, flags, pParticle, pCalcAheadFunc, px, py,
                   texStep * idx);
    idx += step;

    for (pParticle = pGetNextFunc(pManager, pParticle); pParticle != NULL;
         pParticle = pGetNextFunc(pManager, pParticle), idx += step) {
        prev2 = prev;
        prev = curr;
        curr = (curr + 1) % 3;

        CalcVertexTube(&vtx[curr], pContext, flags, pParticle, pCalcAheadFunc,
                       px, py, texStep * idx);
        DispTube(numInterp, rSetting.typeOption0, vtx[prev2], vtx[prev],
                 vtx[curr], flags, pContext->mTrigonometric);
    }

    DispTube(numInterp, rSetting.typeOption0, vtx[prev], vtx[curr], vtx[curr],
             flags, pContext->mTrigonometric);
}

void DrawSmoothStripeStrategy::DrawTubeRing(AheadContextStripe* pContext,
                                            int numInterp, u32 flags) {
    ParticleManager* pManager = pContext->mCommon.mParticleManager;
    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    CalcAheadFunc pCalcAheadFunc = GetCalcAheadFunc(pManager);

    int drawOrder = GetDrawOrder(rSetting);
    GetFirstDrawParticleFunc pGetFirstFunc =
        GetGetFirstDrawParticleFunc(drawOrder);
    GetNextDrawParticleFunc pGetNextFunc =
        GetGetNextDrawParticleFunc(drawOrder);

    f32 px = rSetting.pivotX * 0.01f;
    f32 py = rSetting.pivotY * 0.01f;

    int numPtcl = GetNumDrawParticle(pManager);
    f32 texStep;
    if (GetStripeTexCoordType(rSetting) == 0x40) {
        texStep = 0.5f;
    } else {
        texStep = 0.5f / numPtcl;
    }

    s32 idx = -1;
    s32 step = 2;
    if (drawOrder != 0) {
        idx = numPtcl * 2 + 1;
        step = -2;
    }

    VertexTube vtx[5];

    Particle* pParticle = pGetFirstFunc(pManager);
    CalcVertexTube(&vtx[3], pContext, flags, pParticle, pCalcAheadFunc, px, py,
                   texStep * idx);

    pParticle = pGetNextFunc(pManager, pParticle);
    idx += step;
    CalcVertexTube(&vtx[4], pContext, flags, pParticle, pCalcAheadFunc, px, py,
                   texStep * idx);

    pParticle = pGetNextFunc(pManager, pParticle);
    idx += step;
    int prev2;
    int prev = 3;
    int curr = 4;

    for (; pParticle != NULL;
         pParticle = pGetNextFunc(pManager, pParticle), idx += step) {
        prev2 = prev;
        prev = curr;
        curr = (curr + 1) % 3;

        CalcVertexTube(&vtx[curr], pContext, flags, pParticle, pCalcAheadFunc,
                       px, py, texStep * idx);
        DispTube(numInterp, rSetting.typeOption0, vtx[prev2], vtx[prev],
                 vtx[curr], flags, pContext->mTrigonometric);
    }

    vtx[3].mTexCoord = texStep * idx;
    DispTube(numInterp, rSetting.typeOption0, vtx[prev], vtx[curr], vtx[3],
             flags, pContext->mTrigonometric);

    idx += step;
    vtx[4].mTexCoord = texStep * idx;
    DispTube(numInterp, rSetting.typeOption0, vtx[curr], vtx[3], vtx[4], flags,
             pContext->mTrigonometric);
}

void DrawSmoothStripeStrategy::DrawTubeEmitter(AheadContextStripe* pContext,
                                               int numInterp, u32 flags) {
    ParticleManager* pManager = pContext->mCommon.mParticleManager;
    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    CalcAheadFunc pCalcAheadFunc = GetCalcAheadFunc(pManager);

    int drawOrder = GetDrawOrder(rSetting);
    GetFirstDrawParticleFunc pGetFirstFunc =
        GetGetFirstDrawParticleFunc(drawOrder);
    GetNextDrawParticleFunc pGetNextFunc =
        GetGetNextDrawParticleFunc(drawOrder);

    f32 px = rSetting.pivotX * 0.01f;
    f32 py = rSetting.pivotY * 0.01f;

    math::VEC3 offset =
        pContext->mCommon.mEmitterCenter -
        GetYoungestDrawParticle(pContext->mCommon.mParticleManager)
            ->mParameter.mPosition;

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

    VertexTube vtx[3];
    int prev = 0;
    int curr = 0;

    Particle* pParticle = pGetFirstFunc(pManager);
    CalcVertexTube(&vtx[0], pContext, flags, pParticle, pCalcAheadFunc, px, py,
                   texStep * idx);
    idx += step;

    if (drawOrder == 0) {
        curr = 1;
        vtx[1] = VertexTube(vtx[0].mCenter, vtx[0].mX, vtx[0].mZ,
                            texStep * idx);
        vtx[0].mCenter += offset;
        idx += step;
        DispTube(numInterp, rSetting.typeOption0, vtx[0], vtx[0], vtx[1], flags,
                 pContext->mTrigonometric);
    }

    for (pParticle = pGetNextFunc(pManager, pParticle); pParticle != NULL;
         pParticle = pGetNextFunc(pManager, pParticle), idx += step) {
        int prev2 = prev;
        prev = curr;
        curr = (curr + 1) % 3;

        CalcVertexTube(&vtx[curr], pContext, flags, pParticle, pCalcAheadFunc,
                       px, py, texStep * idx);
        DispTube(numInterp, rSetting.typeOption0, vtx[prev2], vtx[prev],
                 vtx[curr], flags, pContext->mTrigonometric);
    }

    if (drawOrder != 0) {
        int prev2 = prev;
        prev = curr;
        curr = (curr + 1) % 3;

        vtx[curr] = VertexTube(vtx[prev].mCenter + offset, vtx[prev].mX,
                               vtx[prev].mZ, texStep * idx);
        DispTube(numInterp, rSetting.typeOption0, vtx[prev2], vtx[prev],
                 vtx[curr], flags, pContext->mTrigonometric);
    }

    DispTube(numInterp, rSetting.typeOption0, vtx[prev], vtx[curr], vtx[curr],
             flags, pContext->mTrigonometric);
}

void DrawSmoothStripeStrategy::DrawTube(AheadContextStripe* pContext,
                                        int numInterp, u32 flags) {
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
        DrawTubeNormal(pContext, numInterp, flags);
        GXSetCullMode(GX_CULL_BACK);
        DrawTubeNormal(pContext, numInterp, flags);
        break;
    }
    case CONNECT_RING: {
        GXSetCullMode(GX_CULL_FRONT);
        DrawTubeRing(pContext, numInterp, flags);
        GXSetCullMode(GX_CULL_BACK);
        DrawTubeRing(pContext, numInterp, flags);
        break;
    }
    case CONNECT_EMITTER: {
        GXSetCullMode(GX_CULL_FRONT);
        DrawTubeEmitter(pContext, numInterp, flags);
        GXSetCullMode(GX_CULL_BACK);
        DrawTubeEmitter(pContext, numInterp, flags);
        break;
    }
    }
}

void DrawSmoothStripeStrategy::Draw(const DrawInfo& rInfo,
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

    int numInterp = rSetting.typeOption1;
    if (numInterp == 0) {
        numInterp = 1;
    }

    static const math::VEC3 p0(1.0f, 0.0f, 0.0f);
    static const math::VEC3 p1(-1.0f, 0.0f, 0.0f);
    static const math::VEC3 p2(0.0f, 0.0f, 1.0f);
    static const math::VEC3 p3(0.0f, 0.0f, -1.0f);

    switch (rSetting.typeOption) {
    default: {
        DrawStripe(&aheadContext, numInterp, flags, p0, p1);
        if (rSetting.typeOption == 1) {
            DrawStripe(&aheadContext, numInterp, flags, p2, p3);
        }
        break;
    }
    case 3: {
        DrawTube(&aheadContext, numInterp, flags);
        break;
    }
    }
}

math::VEC3
DrawSmoothStripeStrategy::CalcPrevAxis(const EmitterDrawSetting& rSetting,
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
DrawSmoothStripeStrategy::GetCalcAheadFunc(ParticleManager* pManager) {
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

void DrawSmoothStripeStrategy::CalcAhead_Particle_Stripe(math::VEC3* pAxisY,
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

void DrawSmoothStripeStrategy::CalcAhead_ParticleBoth_Normal(
    math::VEC3* pAxisY, AheadContext* pContext, Particle* pParticle) {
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

void DrawSmoothStripeStrategy::CalcAhead_ParticleBoth_Ring(
    math::VEC3* pAxisY, AheadContext* pContext, Particle* pParticle) {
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

void DrawSmoothStripeStrategy::CalcAhead_ParticleBoth_Emitter(
    math::VEC3* pAxisY, AheadContext* pContext, Particle* pParticle) {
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
