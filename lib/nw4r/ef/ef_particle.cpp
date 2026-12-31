#include <nw4r/ef.h>
#include <nw4r/math.h>

namespace nw4r {
namespace ef {

Particle::Particle() {}

Particle::~Particle() {}

void Particle::SendClosing() {
    mParticleManager->Closing(this);
}

void Particle::DestroyFunc() {}

void ParticleParameter::Initialize(ParticleParameterDesc* pDesc,
                                   ParticleManager* pManager) {
    for (int i = 0; i < COLOR_LAYER_MAX; i++) {
        for (int j = 0; j < COLOR_IDX_MAX; j++) {
            mColor[i][j] = pDesc->mColor[i][j];
        }
    }

    mSize = pDesc->size;
    mScale = pDesc->scale;
    mRotate = pDesc->rotate;

    for (int i = 0; i < AXIS_MAX; i++) {
        f32 rotateOffset = pDesc->rotateOffset[i];

        if (pDesc->rotateOffsetRandom[i] != 0) {
            rotateOffset +=
                pDesc->rotateOffsetRandom[i] *
                (rotateOffset *
                 (2.0f * pManager->mManagerEM->mRandom.RandFloat() - 1.0f)) /
                100.0f;
        }

        mRotateOffset[i] = ConvertF32RadToU8(rotateOffset);
    }

    for (int i = 0; i < TEX_LAYER_MAX; i++) {
        mTexture[i] = pDesc->mTexture[i];
        mTextureScale[i] = pDesc->textureScale[i];
        mTextureRotate[i] = pDesc->textureRotate[i];
        mTextureTranslate[i] = pDesc->textureTranslate[i];
    }

    mTextureWrap = pDesc->textureWrap;
    mTextureReverse = pDesc->textureReverse;
    mACmpRef0 = pDesc->mACmpRef0;
    mACmpRef1 = pDesc->mACmpRef1;
    mCollisionStatus = 0;
}

bool Particle::Initialize(u16 life, math::VEC3 pos, math::VEC3 vel,
                          ParticleManager* pManager, const math::MTX34* pSpace,
                          f32 momentum, const EmitterInheritSetting* pSetting,
                          Particle* pReferencePtcl) {
    ReferencedObject::Initialize();

    if (life == 0) {
        life = 1;
    }

    mParticleManager = pManager;
    mParticleManager->Ref();

    mEvalStatus = NW4R_EF_ES_WAIT;
    mCalcRemain = 0;

    Resource::GetInstance();
    mParameter.Initialize(pManager->mResource->GetParticleParameterDesc(),
                          pManager);

    mParameter.mMomentum = momentum;
    mTick = 0;
    mRandSeed = static_cast<u16>(pManager->mManagerEM->mRandom.Rand());
    mLife = life;
    mAlphaStatus = 0xFF;
    mParameter.mAlphaFlickRnd =
        pManager->mManagerEM->mRandom.Rand() % 254 - 126;

    mParameter.mPosition = pos;
    mParameter.mPrevPosition = pos;
    mParameter.mVelocity = vel;

    const math::VEC3* pEffVel =
        pManager->mManagerEM->mManagerEF->GetVelocity();
    if (pEffVel->x != 0.0f || pEffVel->y != 0.0f || pEffVel->z != 0.0f) {
        math::MTX34 emMtx;
        pManager->mManagerEM->CalcGlobalMtx(&emMtx);
        math::MTX34Inv(&emMtx, &emMtx);
        emMtx._03 = emMtx._13 = emMtx._23 = 0.0f;

        math::VEC3 localVel;
        math::VEC3Transform(&localVel, &emMtx, pEffVel);
        mParameter.mVelocity += localVel;
    }

    if (pSpace != NULL) {
        math::VEC3Transform(&mParameter.mPosition, pSpace,
                            &mParameter.mPosition);
        math::MTX34 spaceNoTrans(*pSpace);
        spaceNoTrans._03 = spaceNoTrans._13 = spaceNoTrans._23 = 0.0f;
        math::VEC3Transform(&mParameter.mVelocity, &spaceNoTrans,
                            &mParameter.mVelocity);
    }

    mPrevAxis = math::VEC3(2.0f, 0.0f, 0.0f);

    if (pReferencePtcl != NULL && pSetting != NULL) {
        if (pSetting->speed != 0) {
            math::MTX34 mtx;
            pReferencePtcl->mParticleManager->CalcGlobalMtx(&mtx);
            mtx._03 = mtx._13 = mtx._23 = 0.0f;

            math::VEC3 refVel;
            math::VEC3Transform(&refVel, &mtx,
                                &pReferencePtcl->mParameter.mVelocity);

            mParticleManager->CalcGlobalMtx(&mtx);
            mtx._03 = mtx._13 = mtx._23 = 0.0f;
            math::MTX34Inv(&mtx, &mtx);
            math::VEC3Transform(&refVel, &mtx, &refVel);

            mParameter.mVelocity.x += 0.01f * (refVel.x * pSetting->speed);
            mParameter.mVelocity.y += 0.01f * (refVel.y * pSetting->speed);
            mParameter.mVelocity.z += 0.01f * (refVel.z * pSetting->speed);
        }

        if (pSetting->scale != 0) {
            mParameter.mSize.x =
                0.01f * (pSetting->scale * pReferencePtcl->Draw_GetSizeX());
            mParameter.mSize.y =
                0.01f * (pSetting->scale * pReferencePtcl->Draw_GetSizeY());
        }

        if (pSetting->alpha != 0) {
            // The two white colors are initialized from separate byte constants.
            static const volatile u8 primaryWhiteRed = 255;
            static const volatile u8 primaryWhiteGreen = 255;
            static const volatile u8 primaryWhiteBlue = 255;
            static const volatile u8 primaryWhiteAlpha = 255;
            GXColor colorPri = {
                *reinterpret_cast<const volatile u8*>(&primaryWhiteRed),
                *reinterpret_cast<const volatile u8*>(&primaryWhiteGreen),
                *reinterpret_cast<const volatile u8*>(&primaryWhiteBlue),
                *reinterpret_cast<const volatile u8*>(&primaryWhiteAlpha)
            };
            static const volatile u8 secondaryWhiteRed = 255;
            static const volatile u8 secondaryWhiteGreen = 255;
            static const volatile u8 secondaryWhiteBlue = 255;
            static const volatile u8 secondaryWhiteAlpha = 255;
            GXColor colorSec = {
                *reinterpret_cast<const volatile u8*>(&secondaryWhiteRed),
                *reinterpret_cast<const volatile u8*>(&secondaryWhiteGreen),
                *reinterpret_cast<const volatile u8*>(&secondaryWhiteBlue),
                *reinterpret_cast<const volatile u8*>(&secondaryWhiteAlpha)
            };
            pReferencePtcl->mParticleManager->Draw_ModifyColor(
                pReferencePtcl, &colorPri, &colorSec);

            int i;
            u32 alpha;
            u32 secondaryFlags;
            u8 secondaryAlpha;
            u8 alphaStatus;
            u8 primaryAlpha;
            u32 primaryFlags;
            for (i = 0; i < COLOR_LAYER_MAX; i++) {
                primaryFlags = pSetting->alphaPivot;
                if (primaryFlags != 0) {
                    alpha = 255;
                    if (primaryFlags & 1) {
                        primaryAlpha = pReferencePtcl->mParameter
                                   .mColor[i][COLOR_IDX_PRI]
                                   .a;
                        if (pReferencePtcl->mAlphaStatus != 0xFF &&
                            pReferencePtcl->mAlphaStatus <
                                pReferencePtcl->mParticleManager
                                    ->mAlphaStatusMax) {
                            primaryAlpha = primaryAlpha * pReferencePtcl->mAlphaStatus /
                                pReferencePtcl->mParticleManager
                                    ->mAlphaStatusMax;
                        }
                        alpha = alpha * primaryAlpha + 255;
                        alpha >>= 8;
                    }
                    if (primaryFlags & 2) {
                        secondaryAlpha = pReferencePtcl->mParameter
                                   .mColor[i][COLOR_IDX_SEC]
                                   .a;
                        alphaStatus = pReferencePtcl->mAlphaStatus;
                        if (alphaStatus != 0xFF &&
                            alphaStatus <
                                pReferencePtcl->mParticleManager
                                    ->mAlphaStatusMax) {
                            secondaryAlpha = secondaryAlpha * alphaStatus /
                                pReferencePtcl->mParticleManager
                                    ->mAlphaStatusMax;
                        }
                        alpha = alpha * secondaryAlpha + 255;
                        alpha >>= 8;
                    }
                    if (primaryFlags & 4) {
                        u32 tmp = alpha * pReferencePtcl->CalcAlphaFlick() + 255;
                        alpha = tmp * colorPri.a + 255;
                        alpha >>= 16;
                    }
                    mParameter.mColor[i][COLOR_IDX_PRI].a =
                        alpha * pSetting->alpha / 100;
                }

                secondaryFlags = pSetting->rotate;
                if (secondaryFlags != 0) {
                    alpha = 255;
                    if (secondaryFlags & 1) {
                        primaryAlpha = pReferencePtcl->mParameter
                                   .mColor[i][COLOR_IDX_PRI]
                                   .a;
                        if (pReferencePtcl->mAlphaStatus != 0xFF &&
                            pReferencePtcl->mAlphaStatus <
                                pReferencePtcl->mParticleManager
                                    ->mAlphaStatusMax) {
                            primaryAlpha = primaryAlpha * pReferencePtcl->mAlphaStatus /
                                pReferencePtcl->mParticleManager
                                    ->mAlphaStatusMax;
                        }
                        alpha = alpha * primaryAlpha + 255;
                        alpha >>= 8;
                    }
                    if (secondaryFlags & 2) {
                        secondaryAlpha = pReferencePtcl->mParameter
                                   .mColor[i][COLOR_IDX_SEC]
                                   .a;
                        alphaStatus = pReferencePtcl->mAlphaStatus;
                        if (alphaStatus != 0xFF &&
                            alphaStatus <
                                pReferencePtcl->mParticleManager
                                    ->mAlphaStatusMax) {
                            secondaryAlpha = secondaryAlpha * alphaStatus /
                                pReferencePtcl->mParticleManager
                                    ->mAlphaStatusMax;
                        }
                        alpha = alpha * secondaryAlpha + 255;
                        alpha >>= 8;
                    }
                    if (secondaryFlags & 4) {
                        u32 tmp = alpha * pReferencePtcl->CalcAlphaFlick() + 255;
                        alpha = tmp * colorPri.a + 255;
                        alpha >>= 16;
                    }
                    mParameter.mColor[i][COLOR_IDX_SEC].a =
                        alpha * pSetting->alpha / 100;
                }
            }
        }

        if (pSetting->color != 0) {
            for (int i = 0; i < COLOR_LAYER_MAX; i++) {
                for (int j = 0; j < COLOR_IDX_MAX; j++) {
                    u8 r = pReferencePtcl->mParameter.mColor[i][j].r;
                    u8 g = pReferencePtcl->mParameter.mColor[i][j].g;
                    u8 b = pReferencePtcl->mParameter.mColor[i][j].b;
                    mParameter.mColor[i][j].r = r * pSetting->color / 100;
                    mParameter.mColor[i][j].g = g * pSetting->color / 100;
                    mParameter.mColor[i][j].b = b * pSetting->color / 100;
                }
            }
        }

        if (pSetting->flag & EmitterInheritSetting::FLAG_INHERIT_ROT) {
            {
                f32 angle = pReferencePtcl->mParameter.mRotate.x;
                f32 offset = NW4R_MATH_FIDX_TO_RAD(pReferencePtcl->mParameter.mRotateOffset[AXIS_X]);
                angle += offset;
                mParameter.mRotateOffset[AXIS_X] = ConvertF32RadToU8(angle);
            }
            {
                f32 angle = pReferencePtcl->mParameter.mRotate.y;
                f32 offset = NW4R_MATH_FIDX_TO_RAD(pReferencePtcl->mParameter.mRotateOffset[AXIS_Y]);
                angle += offset;
                mParameter.mRotateOffset[AXIS_Y] = ConvertF32RadToU8(angle);
            }
            {
                f32 angle = pReferencePtcl->mParameter.mRotate.z;
                f32 offset = NW4R_MATH_FIDX_TO_RAD(pReferencePtcl->mParameter.mRotateOffset[AXIS_Z]);
                angle += offset;
                mParameter.mRotateOffset[AXIS_Z] = ConvertF32RadToU8(angle);
            }
        }
    }

    return true;
}

u8 Particle::CalcAlphaFlick() const {
    EmitterDrawSetting* pSetting =
        mParticleManager->mResource->GetEmitterDrawSetting();

    if (pSetting->mAlphaFlickType == EmitterDrawSetting::ALPHAFLICK_NONE) {
        return 255;
    }

    u32 cycle = pSetting->mAlphaFlickCycle +
                pSetting->mAlphaFlickCycle * mParameter.mAlphaFlickRnd *
                    pSetting->mAlphaFlickRandom / (100 * 127);

    u16 cyc = (cycle > 0xFFFF) ? static_cast<u16>(0xFFFF)
                               : static_cast<u16>(cycle);
    u16 t = (mTick - 1) % cyc;
    s16 val = 0;

    switch (pSetting->mAlphaFlickType) {
    case EmitterDrawSetting::ALPHAFLICK_TRIANGLE: {
        if (t * 2 <= cyc) {
            val = 128 - pSetting->mAlphaFlickAmplitude +
                  pSetting->mAlphaFlickAmplitude * (t * 4) / cyc;
        } else {
            val = 128 + pSetting->mAlphaFlickAmplitude * 3 +
                  (pSetting->mAlphaFlickAmplitude * t * -4) / cyc;
        }
        break;
    }

    case EmitterDrawSetting::ALPHAFLICK_SAWTOOTH1: {
        val = 128 + pSetting->mAlphaFlickAmplitude +
              (pSetting->mAlphaFlickAmplitude * t * -2) / cyc;
        break;
    }

    case EmitterDrawSetting::ALPHAFLICK_SAWTOOTH2: {
        val = 128 - pSetting->mAlphaFlickAmplitude +
              pSetting->mAlphaFlickAmplitude * (t * 2) / cyc;
        break;
    }

    case EmitterDrawSetting::ALPHAFLICK_SQUARE: {
        if (t * 2 <= cyc) {
            val = 128 + pSetting->mAlphaFlickAmplitude;
        } else {
            val = 128 - pSetting->mAlphaFlickAmplitude;
        }
        break;
    }

    case EmitterDrawSetting::ALPHAFLICK_SINE: {
        val = static_cast<s16>(
            128.0f + pSetting->mAlphaFlickAmplitude *
                         math::SinRad(2.0f * NW4R_MATH_PI * t / cyc));
        break;
    }

    default: {
        break;
    }
    }

    if (val < 0) {
        val = 0;
    }
    if (val > 255) {
        val = 255;
    }

    return static_cast<u8>(val);
}

} // namespace ef
} // namespace nw4r
