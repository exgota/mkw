#ifndef NW4R_EF_DRAW_STRATEGY_DRAW_SMOOTH_STRIPE_STRATEGY_H
#define NW4R_EF_DRAW_STRATEGY_DRAW_SMOOTH_STRIPE_STRATEGY_H
#include <nw4r/types_nw4r.h>

#include <nw4r/ef/drawstrategy/ef_drawstrategyimpl.h>
#include <nw4r/math.h>

namespace nw4r {
namespace ef {

// Forward declarations
class Particle;

class DrawSmoothStripeStrategy : public DrawStrategyImpl {
public:
    struct Trigonometric {
        f32 mCos; // at 0x0
        f32 mSin; // at 0x4
    };

    struct BSpline {
        f32 mC0; // at 0x0
        f32 mC1; // at 0x4
        f32 mC2; // at 0x8

        BSpline(f32 t) {
            f32 t2 = t * t;
            mC0 = 0.5f + (0.5f * t2 - t);
            mC1 = 0.5f + (-1.0f * t2 + t);
            mC2 = 0.5f * t2;
        }
    };

    struct Vertex {
        math::VEC3 mVertex0; // at 0x0
        math::VEC3 mVertex1; // at 0xC
        f32 mTexCoord;       // at 0x18

        Vertex() {}
        Vertex(const math::VEC3& rV0, const math::VEC3& rV1, f32 texCoord)
            : mVertex0(rV0), mVertex1(rV1), mTexCoord(texCoord) {}
        Vertex(const Vertex& rV0, const Vertex& rV1, const Vertex& rV2,
               const BSpline& rBs) {
            mVertex0 = rV0.mVertex0 * rBs.mC0 + rV1.mVertex0 * rBs.mC1 +
                       rV2.mVertex0 * rBs.mC2;
            mVertex1 = rV0.mVertex1 * rBs.mC0 + rV1.mVertex1 * rBs.mC1 +
                       rV2.mVertex1 * rBs.mC2;
            mTexCoord = rV0.mTexCoord * rBs.mC0 + rV1.mTexCoord * rBs.mC1 +
                        rV2.mTexCoord * rBs.mC2;
        }
    };

    struct VertexTube {
        math::VEC3 mCenter; // at 0x0
        math::VEC3 mX;      // at 0xC
        math::VEC3 mZ;      // at 0x18
        f32 mTexCoord;      // at 0x24

        VertexTube() {}
        VertexTube(const math::VEC3& rCenter, const math::VEC3& rX,
                   const math::VEC3& rZ, f32 texCoord)
            : mCenter(rCenter), mX(rX), mZ(rZ), mTexCoord(texCoord) {}
        VertexTube(const VertexTube& rV0, const VertexTube& rV1,
                   const VertexTube& rV2, const BSpline& rBs) {
            mCenter = rV0.mCenter * rBs.mC0 + rV1.mCenter * rBs.mC1 +
                      rV2.mCenter * rBs.mC2;
            mX = rV0.mX * rBs.mC0 + rV1.mX * rBs.mC1 + rV2.mX * rBs.mC2;
            mZ = rV0.mZ * rBs.mC0 + rV1.mZ * rBs.mC1 + rV2.mZ * rBs.mC2;
            mTexCoord = rV0.mTexCoord * rBs.mC0 + rV1.mTexCoord * rBs.mC1 +
                        rV2.mTexCoord * rBs.mC2;
        }
    };

    struct AheadContextStripe : public AheadContext {
        math::VEC3 mEmitterAxisX;      // at 0xBC
        math::VEC3 mScreenAxisZ;       // at 0xC8
        Trigonometric* mTrigonometric; // at 0xD4

        AheadContextStripe(const math::MTX34& rViewMtx,
                           ParticleManager* pManager)
            : AheadContext(rViewMtx, pManager) {
            math::VEC3 axisX(mCommon.mEmitterMtx._00, mCommon.mEmitterMtx._10,
                             mCommon.mEmitterMtx._20);
            math::VEC3TransformNormal(
                &mEmitterAxisX, &mCommon.mParticleManagerMtxInv, &axisX);
        }
    };

    enum Flag {
        FLAG_TEXCOORD = (1 << 0),
        FLAG_BILLBOARD = (1 << 1),
        FLAG_REVERSE = (1 << 2),
    };

    enum ConnectType {
        CONNECT_NORMAL = 0,
        CONNECT_RING = 1,
        CONNECT_EMITTER = 2,
    };

public:
    DrawSmoothStripeStrategy();

    virtual void Draw(const DrawInfo& rInfo,
                      ParticleManager* pManager); // at 0xC

    virtual CalcAheadFunc
    GetCalcAheadFunc(ParticleManager* pManager); // at 0x18

    math::VEC3 CalcPrevAxis(const EmitterDrawSetting& rSetting,
                            const AheadContextStripe& rContext);

private:
    math::MTX34 CalcMtxParticle(AheadContextStripe* pContext, u32 flags,
                                Particle* pParticle, const math::VEC3& rAxisY,
                                const math::VEC3& rPos);

    void CalcVertexStripe(Vertex* pResult, AheadContextStripe* pContext,
                          u32 flags, Particle* pParticle,
                          CalcAheadFunc pCalcAheadFunc, const math::VEC3& rPos,
                          f32 px, f32 texCoord, const math::VEC3& rP0,
                          const math::VEC3& rP1);

    void CalcVertexTube(VertexTube* pResult, AheadContextStripe* pContext,
                        u32 flags, Particle* pParticle,
                        CalcAheadFunc pCalcAheadFunc, f32 px, f32 py,
                        f32 texCoord);

    void DispStripe(int numDiv, const Vertex& rV0, const Vertex& rV1,
                    const Vertex& rV2, u32 flags);

    void DispStripeEnd(const Vertex& rV0, const Vertex& rV1, const Vertex& rV2,
                       u32 flags);

    void DispTube(int numInterp, int numCircleDiv, const VertexTube& rV0,
                  const VertexTube& rV1, const VertexTube& rV2, u32 flags,
                  const Trigonometric* pTrig);

    void DrawStripeNormal(AheadContextStripe* pContext, int numDiv, u32 flags,
                          const math::VEC3& rP0, const math::VEC3& rP1);
    void DrawStripeRing(AheadContextStripe* pContext, int numDiv, u32 flags,
                        const math::VEC3& rP0, const math::VEC3& rP1);
    void DrawStripeEmitter(AheadContextStripe* pContext, int numDiv, u32 flags,
                           const math::VEC3& rP0, const math::VEC3& rP1);

    void DrawStripe(AheadContextStripe* pContext, int numDiv, u32 flags,
                    const math::VEC3& rP0, const math::VEC3& rP1);

    void DrawTubeNormal(AheadContextStripe* pContext, int numInterp, u32 flags);
    void DrawTubeRing(AheadContextStripe* pContext, int numInterp, u32 flags);
    void DrawTubeEmitter(AheadContextStripe* pContext, int numInterp,
                         u32 flags);
    void DrawTube(AheadContextStripe* pContext, int numInterp, u32 flags);

    int GetDrawOrder(const EmitterDrawSetting& rSetting) {
        return rSetting.mFlags & EmitterDrawSetting::FLAG_DRAW_ORDER;
    }

    int GetStripeTexCoordType(const EmitterDrawSetting& rSetting) {
        return rSetting.typeOption2 & 0xC0;
    }

    static void CalcAhead_Particle_Stripe(math::VEC3* pAxisY,
                                          AheadContext* pContext,
                                          Particle* pParticle);
    static void CalcAhead_ParticleBoth_Normal(math::VEC3* pAxisY,
                                              AheadContext* pContext,
                                              Particle* pParticle);
    static void CalcAhead_ParticleBoth_Ring(math::VEC3* pAxisY,
                                            AheadContext* pContext,
                                            Particle* pParticle);
    static void CalcAhead_ParticleBoth_Emitter(math::VEC3* pAxisY,
                                               AheadContext* pContext,
                                               Particle* pParticle);
};

} // namespace ef
} // namespace nw4r

#endif
