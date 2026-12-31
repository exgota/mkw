#ifndef NW4R_EF_DRAW_STRIPE_STRATEGY_H
#define NW4R_EF_DRAW_STRIPE_STRATEGY_H
#include <nw4r/types_nw4r.h>

#include <nw4r/ef/drawstrategy/ef_drawstrategyimpl.h>
#include <nw4r/math.h>

namespace nw4r {
namespace ef {

class DrawStripeStrategy : public DrawStrategyImpl {
public:
    struct Trigonometric {
        f32 mSin; // at 0x0
        f32 mCos; // at 0x4
    };

    struct VertexTube {
        math::VEC3 mCenter; // at 0x0
        math::VEC3 mX;      // at 0xC
        math::VEC3 mZ;      // at 0x18
        f32 mTexCoord;      // at 0x24
    };

    struct AheadContextStripe : public AheadContext {
        math::VEC3 mEmitterAxisX;      // at 0xBC
        math::VEC3 mScreenAxisZ;       // at 0xC8
        Trigonometric* mTrigonometric; // at 0xD4

        AheadContextStripe(const math::MTX34& rViewMtx,
                           ParticleManager* pManager)
            : AheadContext(rViewMtx, pManager), mTrigonometric(NULL) {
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
    DrawStripeStrategy();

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

    void DrawStripe(AheadContextStripe* pContext, u32 flags,
                    const math::VEC3& rP0, const math::VEC3& rP1);

    void DispParticle_Stripe(AheadContextStripe* pContext, u32 flags,
                             Particle* pParticle, CalcAheadFunc pCalcAheadFunc,
                             const math::VEC3& rPos, f32 px, f32 texCoord,
                             const math::VEC3& rP0, const math::VEC3& rP1);

    void CalcVertexTube(VertexTube* pResult, AheadContextStripe* pContext,
                        u32 flags, Particle* pParticle,
                        CalcAheadFunc pCalcAheadFunc, f32 px, f32 py,
                        f32 texCoord);

    void DispTube(const VertexTube& rV0, const VertexTube& rV1, u32 flags,
                  int numDiv, const Trigonometric* pTrig);

    void DrawTubeNormal(AheadContextStripe* pContext, u32 flags);
    void DrawTubeRing(AheadContextStripe* pContext, u32 flags);
    void DrawTubeEmitter(AheadContextStripe* pContext, u32 flags);
    void DrawTube(AheadContextStripe* pContext, u32 flags);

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
