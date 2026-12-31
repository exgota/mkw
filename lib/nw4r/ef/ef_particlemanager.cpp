#include <nw4r/ef.h>
#include <nw4r/ef/ef_postfield.h>
#include <nw4r/ef/ef_random.h>
#include <nw4r/math.h>
#include <nw4r/ut.h>

#include <cstring>

extern "C" {
void ef_Rotation2VecY(const nw4r::math::VEC3&, nw4r::math::VEC3*);
bool ef_Normalize(nw4r::math::VEC3*, const nw4r::math::VEC3*);
void ef__PSSinCosRad(f32* sc, f32 rad);
void ef_PSSinCosRad(f32* s, f32* c, f32 rad);
f32 ef_MTXColLen(const nw4r::math::MTX34*, int);
nw4r::math::MTX34* ef_PSMTX34RotXYZRad(nw4r::math::MTX34*, f32, f32, f32);
nw4r::math::MTX34* ef_MTX34ScaleNonZero_800373C0(nw4r::math::MTX34*,
                                                 const nw4r::math::VEC3*,
                                                 const nw4r::math::MTX34*);
}

namespace nw4r {
namespace ef {

math::MTX34 ParticleManager::smDrawMtxPMtoEM;
math::MTX34 ParticleManager::smMtxInv;

s32 ParticleManager::smMtxInvId = 0;

ParticleManager::ParticleManager()
    : mActivityList(offsetof(Particle, mActivityLink)) {}

void ParticleManager::SendClosing() {
    mManagerEM->Closing(this);
}

void ParticleManager::DestroyFunc() {}

bool ParticleManager::Closing(Particle* pParticle) {
    pParticle->mParticleManager->UnRef();

    mActivityList.ToClosing(pParticle);
    pParticle->mLifeStatus = NW4R_EF_LS_CLOSING;

    return true;
}

int ParticleManager::RetireParticle(Particle* pParticle) {
    if (pParticle->mLifeStatus != NW4R_EF_LS_ACTIVE) {
        return 0;
    }

    mActivityList.ToWait(pParticle);
    pParticle->Destroy();
    return 1;
}

int ParticleManager::RetireParticleAll() {
    int num = 0;

    Particle* pIt;
    Particle* pNext;

    for (pIt = static_cast<Particle*>(mActivityList.mActiveList.headObject);
         pIt != NULL; pIt = pNext) {

        pNext = static_cast<Particle*>(
            NW4R_UT_LIST_GET_LINK(mActivityList.mActiveList, pIt)->nextObject);

        if (pIt->mLifeStatus == NW4R_EF_LS_ACTIVE) {
            num += RetireParticle(pIt);
        }
    }

    return num;
}

bool ParticleManager::Initialize(Emitter* pParent, EmitterResource* pResource) {
    ReferencedObject::Initialize();

    mActivityList.Initialize();

    mModifier.mScale.x = 1.0f;
    mModifier.mScale.y = 1.0f;

    mModifier.mRotate.x = 0.0f;
    mModifier.mRotate.y = 0.0f;
    mModifier.mRotate.z = 0.0f;

    mManagerEM = pParent;
    pParent->Ref();

    mResource = pResource;
    mFlag = 0;
    SetMtxDirty();

    EmitterDesc* pDesc = mResource->GetEmitterDesc();

    mDrawStrategy =
        mManagerEM->mManagerEF->mManagerES->mDrawStrategyBuilder->Create(
            pDesc->drawSetting.ptcltype);

    mLastCalced = NULL;

    Modifier_SetSimpleLightParameter(pDesc->drawSetting);

    return true;
}

ParticleManager::~ParticleManager() {}

Particle*
ParticleManager::CreateParticle(u16 life, math::VEC3 pos, math::VEC3 vel,
                                const math::MTX34* pSpace, f32 momentum,
                                const EmitterInheritSetting* pSetting,
                                Particle* pReferencePtcl, u16 calcRemain) {

    Particle* pParticle =
        mManagerEM->mManagerEF->mManagerES->GetMemoryManager()->AllocParticle();

    if (pParticle == NULL) {
        return NULL;
    }

    if (!pParticle->Initialize(life, pos, vel, this, pSpace, momentum, pSetting,
                               pReferencePtcl)) {
        return NULL;
    }

    pParticle->mCalcRemain += calcRemain;
    mActivityList.ToActive(pParticle);
    pParticle->mLifeStatus = NW4R_EF_LS_ACTIVE;

    return pParticle;
}

struct FieldGravityParam {
    f32 mPower;         // at 0x0
    math::VEC3 mRotate; // at 0x4
};

struct FieldSpeedParam {
    f32 mSpeed; // at 0x0
};

struct FieldMagnetParam {
    f32 mPower;            // at 0x0
    math::VEC3 mTranslate; // at 0x4
};

struct FieldNewtonParam {
    f32 mPower;            // at 0x0
    f32 mRefDistance;      // at 0x4
    math::VEC3 mTranslate; // at 0x8
};

struct FieldVortexParam {
    f32 mInnerSpeed;    // at 0x0
    f32 mOuterSpeed;    // at 0x4
    f32 mDistance;      // at 0x8
    math::VEC3 mRotate; // at 0xC
};

struct FieldSpinParam {
    f32 mSpeed;         // at 0x0
    math::VEC3 mRotate; // at 0x4
};

struct FieldRandomParam {
    f32 mPower;     // at 0x0
    f32 mDiffusion; // at 0x4
    u16 mInterval;  // at 0x8
};

struct FieldInfo {
    enum Space { SPACE_GLOBAL, SPACE_EMITTER, SPACE_EMITTER_SCALE = 3 };

    enum AddTarget { ADD_TARGET_VELOCITY, ADD_TARGET_POSITION };

    enum RandomOption {
        RANDOM_OPTION_KEEP_POWER = (1 << 0),
        RANDOM_OPTION_ALL_DIRECTION = (1 << 1),
        RANDOM_OPTION_X = (1 << 2),
        RANDOM_OPTION_Y = (1 << 3),
        RANDOM_OPTION_Z = (1 << 4),
    };

    u8 mSpace;     // at 0x0
    u8 mAddTarget; // at 0x1
    u8 unk_02;     // at 0x2
    u8 mOption;    // at 0x3

    union {
        f32 mValues[6];
        u8 mParam[0x18];
    }; // at 0x4
};

inline math::VEC3 CalcFieldPos(const FieldInfo& rField,
                               const math::MTX34& rMtxLocToGlb,
                               const math::MTX34& rMtxEmToGlb,
                               const math::MTX34& rMtxLocToEm,
                               const math::VEC3& rPos) {
    math::VEC3 out;

    if (rField.mSpace == FieldInfo::SPACE_EMITTER) {
        math::VEC3Transform(&out, &rMtxLocToEm, &rPos);
    } else {
        math::VEC3Transform(&out, &rMtxLocToGlb, &rPos);

        math::VEC3 emitterPos(0.0f, 0.0f, 0.0f);
        math::VEC3Transform(&emitterPos, &rMtxEmToGlb, &emitterPos);
        math::VEC3Sub(&out, &out, &emitterPos);
    }

    return out;
}

inline void CalcFieldSpeed(math::VEC3* pAffect, const FieldInfo& rField,
                           const math::VEC3& rPrevVel) {
    const FieldSpeedParam* pParam =
        reinterpret_cast<const FieldSpeedParam*>(rField.mParam);

    math::VEC3Scale(pAffect, &rPrevVel, pParam->mSpeed - 1.0f);
}

inline void CalcFieldGravity(math::VEC3* pAffect, const FieldInfo& rField) {
    const FieldGravityParam* pParam =
        reinterpret_cast<const FieldGravityParam*>(rField.mParam);

    ::ef_Rotation2VecY(math::VEC3(&pParam->mRotate.x), pAffect);
    *pAffect *= pParam->mPower;
}

inline void CalcFieldRandom(math::VEC3* pAffect, FieldInfo& rField,
                            const AnimCurveHeader* pHeader,
                            const Particle* pParticle, u32 tick, u16 seed,
                            const math::VEC3& rPrevVel,
                            const math::VEC3& rPrevDir,
                            const math::MTX34& rMtxLocToEm) {
    FieldRandomParam* pParam =
        reinterpret_cast<FieldRandomParam*>(rField.mParam);

    u32 rand = RANDOM_INIT(seed, pHeader->randomSeed, tick, 0);

    if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_TIMING)) {
        if (tick == 0) {
            return;
        }
        if (tick % (pParam->mInterval + 1) != 0) {
            return;
        }
    } else {
        if (pParticle->mTick != 0 && tick % (pParam->mInterval + 1) != 0) {
            return;
        }
    }

    if (rField.mOption & FieldInfo::RANDOM_OPTION_KEEP_POWER) {
        math::VEC3 vel;

        switch (rField.mAddTarget) {
        case FieldInfo::ADD_TARGET_VELOCITY: {
            vel = rPrevVel;
            break;
        }
        case FieldInfo::ADD_TARGET_POSITION: {
            if (pParticle->mTick == 0) {
                vel = rPrevVel;
            } else {
                vel = rPrevDir / pParticle->mParameter.mMomentum;
            }
            break;
        }
        }

        math::VEC3Transform(&vel, &rMtxLocToEm, &vel);
        pParam->mPower = math::VEC3Len(&vel);
    }

    if (rField.mOption & FieldInfo::RANDOM_OPTION_ALL_DIRECTION) {
        // rolls from the range [-1, 1)
        pAffect->x = static_cast<f32>(static_cast<s16>(rand >> 16)) / 0x8000;
        rand = RANDOM_NEXT(rand);
        pAffect->y = static_cast<f32>(static_cast<s16>(rand >> 16)) / 0x8000;
        rand = RANDOM_NEXT(rand);
        pAffect->z = static_cast<f32>(static_cast<s16>(rand >> 16)) / 0x8000;

        if (rField.mOption & FieldInfo::RANDOM_OPTION_KEEP_POWER) {
            if (!::ef_Normalize(pAffect, pAffect)) {
                pAffect->y = 1.0f;
            }
        }

        math::VEC3Scale(pAffect, pAffect, pParam->mPower);
    } else {
        math::VEC3 dir;
        if (pParticle->mTick == 0) {
            dir = rPrevVel;
        } else {
            dir = rPrevDir;
        }

        math::VEC3Transform(&dir, &rMtxLocToEm, &dir);
        if (!::ef_Normalize(&dir, &dir)) {
            dir.y = 1.0f;
        }

        math::MTX34 mtx;
        GetDirMtxY(&mtx, dir);

        if (pParam->mDiffusion != 0.0f) {
            f32 yrot = static_cast<f32>(static_cast<u16>(rand >> 16)) / 0xFFFF *
                       pParam->mDiffusion;
            rand = RANDOM_NEXT(rand);
            f32 xrot =
                2.0f * (NW4R_MATH_PI *
                        (static_cast<f32>(static_cast<u16>(rand >> 16)) /
                         0xFFFF));
            rand = RANDOM_NEXT(rand);

            ::ef__PSSinCosRad(&pAffect->x, yrot);
            pAffect->z = pAffect->x;

            f32 s, c;
            ::ef_PSSinCosRad(&s, &c, xrot);
            pAffect->x *= s;
            pAffect->z *= c;

            if (rField.mOption & FieldInfo::RANDOM_OPTION_KEEP_POWER) {
                math::VEC3Scale(pAffect, pAffect, pParam->mPower);
            } else {
                math::VEC3Scale(
                    pAffect, pAffect,
                    static_cast<f32>(static_cast<u16>(rand >> 16)) / 0xFFFF *
                        pParam->mPower);
            }
        } else {
            pAffect->x = 0.0f;
            if (rField.mOption & FieldInfo::RANDOM_OPTION_KEEP_POWER) {
                pAffect->y = pParam->mPower;
            } else {
                pAffect->y = static_cast<f32>(static_cast<s16>(rand >> 16)) /
                             0x8000 * pParam->mPower;
            }
            pAffect->z = 0.0f;
        }

        math::VEC3Transform(pAffect, &mtx, pAffect);
    }

    if (!(rField.mOption & FieldInfo::RANDOM_OPTION_X)) {
        pAffect->x = 0.0f;
    }
    if (!(rField.mOption & FieldInfo::RANDOM_OPTION_Y)) {
        pAffect->y = 0.0f;
    }
    if (!(rField.mOption & FieldInfo::RANDOM_OPTION_Z)) {
        pAffect->z = 0.0f;
    }
}

inline void CalcFieldSpin(math::VEC3* pAffect, const FieldInfo& rField,
                          const math::VEC3& rPos) {
    const FieldSpinParam* pParam =
        reinterpret_cast<const FieldSpinParam*>(rField.mParam);

    math::VEC3 axis;
    ::ef_Rotation2VecY(math::VEC3(&pParam->mRotate.x), &axis);

    math::MTX34 mtx;
    math::MTX34RotAxisRad(&mtx, &axis, pParam->mSpeed);
    math::VEC3Transform(pAffect, &mtx, &rPos);
    math::VEC3Sub(pAffect, pAffect, &rPos);
}

inline void CalcFieldMagnet(math::VEC3* pAffect, const FieldInfo& rField,
                            const math::VEC3& rPos) {
    const FieldMagnetParam* pParam =
        reinterpret_cast<const FieldMagnetParam*>(rField.mParam);

    math::VEC3Sub(pAffect, &pParam->mTranslate, &rPos);
    ::ef_Normalize(pAffect, pAffect);
    math::VEC3Scale(pAffect, pAffect, pParam->mPower);
}

inline void CalcFieldNewton(math::VEC3* pAffect, const FieldInfo& rField,
                            const math::VEC3& rPos) {
    const FieldNewtonParam* pParam =
        reinterpret_cast<const FieldNewtonParam*>(rField.mParam);

    math::VEC3Sub(pAffect, &pParam->mTranslate, &rPos);
    f32 lenSq = math::VEC3LenSq(pAffect);
    ::ef_Normalize(pAffect, pAffect);
    math::VEC3Scale(pAffect, pAffect, pParam->mPower);

    f32 refDistSq = pParam->mRefDistance * pParam->mRefDistance;
    if (lenSq > refDistSq) {
        math::VEC3Scale(pAffect, pAffect, refDistSq / lenSq);
    }
}

inline void CalcFieldVortex(math::VEC3* pAffect, FieldInfo& rField,
                            const math::VEC3& rPos) {
    FieldVortexParam* pParam =
        reinterpret_cast<FieldVortexParam*>(rField.mParam);

    math::VEC3 axis;
    math::VEC3 force;
    ::ef_Rotation2VecY(math::VEC3(&pParam->mRotate.x), &axis);

    pParam->mDistance *= pParam->mDistance;

    math::VEC3Scale(&force, &axis, math::VEC3Dot(&axis, &rPos));
    math::VEC3Sub(&force, &rPos, &force);

    f32 lenSq = math::VEC3LenSq(&force);
    if (lenSq == 0.0f) {
        return;
    }

    f32 power;
    if (lenSq >= pParam->mDistance) {
        power = pParam->mOuterSpeed;
    } else {
        f32 ratio = lenSq / pParam->mDistance;
        power = (1.0f - ratio) * pParam->mInnerSpeed +
                ratio * pParam->mOuterSpeed;
    }

    ::ef_Normalize(&force, &force);
    math::VEC3Cross(pAffect, &force, &axis);
    math::VEC3Scale(pAffect, pAffect, power);
}

void ParticleManager::Calc() {
    Particle* pFirst = static_cast<Particle*>(
        ut::List_GetNext(&mActivityList.mActiveList, mLastCalced));

    if (pFirst == NULL) {
        return;
    }

    Particle* pIt = pFirst;

    if (mManagerEM->mManagerEF->mCallBack.mPrevPtclCalc != NULL) {
        mManagerEM->mManagerEF->mCallBack.mPrevPtclCalc(
            this, &mActivityList.mActiveList, pFirst);
    }

    math::MTX34 mtxLocToGlb;
    CalcGlobalMtx(&mtxLocToGlb);

    math::MTX34 mtxGlbToLoc;
    math::MTX34Inv(&mtxGlbToLoc, &mtxLocToGlb);

    math::MTX34 mtxEmToGlb;
    mManagerEM->CalcGlobalMtx(&mtxEmToGlb);

    math::MTX34 mtxEmToGlbNoTrans(mtxEmToGlb);
    mtxEmToGlbNoTrans._03 = 0.0f;
    mtxEmToGlbNoTrans._13 = 0.0f;
    mtxEmToGlbNoTrans._23 = 0.0f;

    math::VEC3 scale(0.57735026f, 0.57735026f, 0.57735026f);
    math::VEC3Transform(&scale, &mtxEmToGlbNoTrans, &scale);
    f32 emitterScale = math::VEC3Len(&scale);

    math::MTX34 mtxEmToLoc;
    math::MTX34Mult(&mtxEmToLoc, &mtxGlbToLoc, &mtxEmToGlb);

    math::MTX34 mtxLocToEm;
    math::MTX34Inv(&mtxLocToEm, &mtxEmToLoc);

    math::MTX34 mtxGlbToLocNoTrans(mtxGlbToLoc);
    mtxGlbToLocNoTrans._03 = 0.0f;
    mtxGlbToLocNoTrans._13 = 0.0f;
    mtxGlbToLocNoTrans._23 = 0.0f;

    math::MTX34 mtxLocToGlbNoTrans;
    math::MTX34Inv(&mtxLocToGlbNoTrans, &mtxGlbToLocNoTrans);

    math::MTX34 mtxLocToEmNoTrans(mtxLocToEm);
    mtxLocToEmNoTrans._03 = 0.0f;
    mtxLocToEmNoTrans._13 = 0.0f;
    mtxLocToEmNoTrans._23 = 0.0f;

    math::MTX34 mtxEmToLocNoTrans(mtxEmToLoc);
    mtxEmToLocNoTrans._03 = 0.0f;
    mtxEmToLocNoTrans._13 = 0.0f;
    mtxEmToLocNoTrans._23 = 0.0f;

    Particle* pNext;

    for (; pIt != NULL; pIt = pNext) {
        pNext = static_cast<Particle*>(
            NW4R_UT_LIST_GET_LINK(mActivityList.mActiveList, pIt)->nextObject);

        if (pIt->mLifeStatus != NW4R_EF_LS_ACTIVE) {
            continue;
        }

        if (pIt->mEvalStatus != NW4R_EF_ES_WAIT) {
            continue;
        }

        pIt->mEvalStatus = NW4R_EF_ES_DONE;

        if (pIt->mCalcRemain != 0) {
            mManagerEM->mManagerEF->SetFlagExistCalcRemain(true);
        }

        math::VEC3 prevPos = pIt->mParameter.mPosition;
        math::VEC3 prevVel = pIt->mParameter.mVelocity;

        math::VEC3 prevDir;
        pIt->GetMoveDir(&prevDir);

        pIt->mParameter.mPrevPosition = pIt->mParameter.mPosition;

        if (pIt->mLife <= pIt->mTick) {
            RetireParticle(pIt);
            continue;
        }

        math::VEC3 addVel(0.0f, 0.0f, 0.0f);
        math::VEC3 addPos(0.0f, 0.0f, 0.0f);

        bool hasPostField = false;
        PostFieldAnimParam postFieldParam;
        u16 i;
        PostFieldInfo* pPostFieldInfo;
        EmitterResource* pChildRes = NULL;

        for (i = pIt->mTick == 0 ? 0 : mResource->NumPtclInitTrack();
             i < mResource->NumPtclTrack(); i++) {

            u8* pTrack = mResource->GetPtclTrack(i);
            AnimCurveHeader* pHeader =
                reinterpret_cast<AnimCurveHeader*>(pTrack);

            if (pHeader->processFlag & AnimCurveHeader::PROC_FLAG_STOP) {
                continue;
            }

            u32 tick;
            u32 life;
            u16 seed;

            if (pHeader->processFlag & AnimCurveHeader::PROC_FLAG_TIMING) {
                Emitter* pEmitter = pIt->mParticleManager->mManagerEM;
                tick = pEmitter->mTick;

                if (pEmitter->mParameter.mComFlags &
                    EmitterDesc::CMN_FLAG_MAX_LIFE) {
                    life = 0xFFFFFFFF;
                } else {
                    life = pEmitter->mParameter.mEmitSpan;
                }

                seed = pEmitter->mRandSeed;
            } else {
                tick = pIt->mTick;
                life = pIt->mLife;
                seed = pIt->mRandSeed;
            }

            if (!(pHeader->magic == 0xAB || pHeader->magic == 0xAC)) {
                continue;
            }

            const u8 kind = pHeader->kindType;

            switch (pHeader->curveFlag) {
            case AC_TYPE_PARTICLE_TEXTURE: {
                AnimCurveExecuteTexture(pTrack, pIt, tick, seed, life);
                break;
            }

            case AC_TYPE_CHILD: {
                AnimCurveExecuteChild(pTrack, pIt, tick, seed, life);
                break;
            }

            case AC_TYPE_PARTICLE_ROTATE: {
                AnimCurveExecuteRotate(
                    pTrack, reinterpret_cast<f32*>(&pIt->mParameter.mRotate),
                    tick, seed, life);
                break;
            }

            case AC_TYPE_PARTICLE_U8: {
                AnimCurveExecuteU8(
                    pTrack, reinterpret_cast<u8*>(&pIt->mParameter) + kind,
                    tick, seed, life);
                break;
            }

            case AC_TYPE_PARTICLE_F32: {
                AnimCurveExecuteF32(
                    pTrack,
                    reinterpret_cast<f32*>(
                        reinterpret_cast<u8*>(&pIt->mParameter) + kind),
                    tick, seed, life);
                break;
            }

            case AC_TYPE_FIELD: {
                FieldInfo field;
                memcpy(&field,
                       pTrack + sizeof(AnimCurveHeader) + pHeader->keyTable +
                           pHeader->rangeTable + pHeader->randomTable +
                           pHeader->nameTable,
                       sizeof(FieldInfo));

                if (pHeader->keyTable != 0) {
                    AnimCurveExecuteF32(pTrack, field.mValues, tick, seed,
                                        life);
                }

                math::VEC3 fieldPos;
                if (kind == AC_FIELD_SPIN || kind == AC_FIELD_MAGNET ||
                    kind == AC_FIELD_NEWTON || kind == AC_FIELD_VORTEX) {
                    fieldPos = CalcFieldPos(field, mtxLocToGlb, mtxEmToGlb,
                                            mtxLocToEm, prevPos);
                }

                math::VEC3 affect(0.0f, 0.0f, 0.0f);

                switch (kind) {
                case AC_FIELD_SPEED: {
                    CalcFieldSpeed(&affect, field, prevVel);
                    break;
                }
                case AC_FIELD_GRAVITY: {
                    CalcFieldGravity(&affect, field);
                    break;
                }
                case AC_FIELD_RANDOM: {
                    CalcFieldRandom(&affect, field, pHeader, pIt, tick, seed,
                                    prevVel, prevDir, mtxLocToEmNoTrans);
                    break;
                }
                case AC_FIELD_SPIN: {
                    CalcFieldSpin(&affect, field, fieldPos);
                    break;
                }
                case AC_FIELD_MAGNET: {
                    CalcFieldMagnet(&affect, field, fieldPos);
                    break;
                }
                case AC_FIELD_NEWTON: {
                    CalcFieldNewton(&affect, field, fieldPos);
                    break;
                }
                case AC_FIELD_VORTEX: {
                    CalcFieldVortex(&affect, field, fieldPos);
                    break;
                }
                }

                switch (field.mSpace) {
                case FieldInfo::SPACE_EMITTER: {
                    math::VEC3Transform(&affect, &mtxEmToLocNoTrans, &affect);
                    break;
                }
                case FieldInfo::SPACE_GLOBAL: {
                    math::VEC3Transform(&affect, &mtxGlbToLocNoTrans, &affect);
                    break;
                }
                case FieldInfo::SPACE_EMITTER_SCALE: {
                    affect *= emitterScale;
                    math::VEC3Transform(&affect, &mtxGlbToLocNoTrans, &affect);
                    break;
                }
                }

                switch (field.mAddTarget) {
                case FieldInfo::ADD_TARGET_VELOCITY: {
                    addVel += affect;
                    break;
                }
                case FieldInfo::ADD_TARGET_POSITION: {
                    addPos += affect;
                    break;
                }
                }
                break;
            }

            case AC_TYPE_POSTFIELD: {
                if (pHeader->infoTable != 0) {
                    u8* pNameTable = pTrack + pHeader->keyTable +
                                     sizeof(AnimCurveHeader) +
                                     pHeader->rangeTable + pHeader->randomTable;
                    pPostFieldInfo = reinterpret_cast<PostFieldInfo*>(
                        pNameTable + pHeader->nameTable);
                    memcpy(&postFieldParam, pPostFieldInfo,
                           sizeof(PostFieldAnimParam));

                    if (pHeader->nameTable > 4) {
                        pChildRes = reinterpret_cast<EmitterResource*>(
                            reinterpret_cast<AnimCurveNameTable*>(pNameTable)
                                ->datas[pPostFieldInfo->mChildResourceIdx]
                                .work);
                    }
                }

                if (pHeader->keyTable != 0) {
                    AnimCurveExecuteF32(
                        pTrack,
                        reinterpret_cast<f32*>(
                            reinterpret_cast<u8*>(&postFieldParam) + kind),
                        tick, seed, life);
                }

                hasPostField = true;
                break;
            }
            }
        }

        if (pIt->mAlphaStatus != 0xFF) {
            pIt->mAlphaStatus++;
        }

        if (hasPostField) {
            math::VEC3 velocity = pIt->mParameter.mVelocity;
            velocity += addVel;

            bool kill = false;
            bool hit = CalcPostField(pIt, &postFieldParam, pPostFieldInfo,
                                     pChildRes, &mtxEmToGlb, &mtxGlbToLoc,
                                     &prevPos, addPos, &velocity, &kill);

            if (kill) {
                RetireParticle(pIt);
                continue;
            }

            if (hit) {
                pIt->mParameter.mVelocity = velocity;
                pIt->AddPosition(&addPos);
                pIt->AddPosition(&pIt->mParameter.mVelocity);
            }

            if (pPostFieldInfo->mWrapOption &
                PostFieldInfo::WRAP_OPTION_ENABLE) {
                math::MTX34 mtxWrap;
                math::MTX34Identity(&mtxWrap);
                ::ef_MTX34ScaleNonZero_800373C0(
                    &mtxWrap, &pPostFieldInfo->mWrapScale, &mtxWrap);

                math::MTX34 rotMtx;
                ::ef_PSMTX34RotXYZRad(&rotMtx, pPostFieldInfo->mWrapRotate.x,
                                      pPostFieldInfo->mWrapRotate.y,
                                      pPostFieldInfo->mWrapRotate.z);
                math::MTX34Mult(&mtxWrap, &rotMtx, &mtxWrap);
                math::MTX34Trans(&mtxWrap, &pPostFieldInfo->mWrapTranslate,
                                 &mtxWrap);

                if (pPostFieldInfo->mWrapOption &
                    PostFieldInfo::WRAP_OPTION_CENTER_EMITTER) {
                    math::VEC3 emTrans(mtxEmToGlb._03, mtxEmToGlb._13,
                                       mtxEmToGlb._23);
                    math::MTX34Trans(&mtxWrap, &emTrans, &mtxWrap);
                }

                if (pPostFieldInfo->mWrapOption &
                    PostFieldInfo::WRAP_OPTION_CAMERA) {
                    math::MTX34Mult(
                        &mtxWrap,
                        &mManagerEM->mManagerEF->mManagerES->mProcessCameraMtx,
                        &mtxWrap);

                    math::MTX34 mtxScale = mtxWrap;
                    mtxScale._00 = ::ef_MTXColLen(&mtxScale, 0);
                    mtxScale._10 = mtxScale._20 = 0.0f;
                    mtxScale._11 = ::ef_MTXColLen(&mtxScale, 1);
                    mtxScale._01 = mtxScale._21 = 0.0f;
                    mtxScale._22 = ::ef_MTXColLen(&mtxScale, 2);
                    mtxScale._02 = mtxScale._12 = 0.0f;

                    math::MTX34 mtxCameraInv;
                    math::MTX34Inv(
                        &mtxCameraInv,
                        &mManagerEM->mManagerEF->mManagerES->mProcessCameraMtx);
                    math::MTX34Mult(&mtxWrap, &mtxCameraInv, &mtxScale);
                }

                math::MTX34Mult(&mtxWrap, &mtxGlbToLoc, &mtxWrap);

                math::MTX34 mtxWrapInv;
                math::MTX34Inv(&mtxWrapInv, &mtxWrap);

                math::VEC3 wrapPos;
                math::VEC3Transform(&wrapPos, &mtxWrapInv,
                                    &pIt->mParameter.mPosition);

                bool wrapped = false;

                if (wrapPos.x > 1.0f) {
                    wrapPos.x = std::fmodf(1.0f + wrapPos.x, 2.0f) - 1.0f;
                    wrapped = true;
                } else if (wrapPos.x < -1.0f) {
                    wrapPos.x = 1.0f + std::fmodf(wrapPos.x - 1.0f, 2.0f);
                    wrapped = true;
                }

                if (wrapPos.y > 1.0f) {
                    wrapPos.y = std::fmodf(1.0f + wrapPos.y, 2.0f) - 1.0f;
                    wrapped = true;
                } else if (wrapPos.y < -1.0f) {
                    wrapPos.y = 1.0f + std::fmodf(wrapPos.y - 1.0f, 2.0f);
                    wrapped = true;
                }

                if (wrapPos.z > 1.0f) {
                    wrapPos.z = std::fmodf(1.0f + wrapPos.z, 2.0f) - 1.0f;
                    wrapped = true;
                } else if (wrapPos.z < -1.0f) {
                    wrapPos.z = 1.0f + std::fmodf(wrapPos.z - 1.0f, 2.0f);
                    wrapped = true;
                }

                if (wrapped) {
                    math::VEC3Transform(&pIt->mParameter.mPosition, &mtxWrap,
                                        &wrapPos);

                    if (pPostFieldInfo->mAlphaStatusMax != 0 ||
                        pPostFieldInfo->mSizeStatusMax != 0) {
                        pIt->mAlphaStatus = 0;
                    }

                    pIt->mParticleManager->mAlphaStatusMax =
                        pPostFieldInfo->mAlphaStatusMax;
                    pIt->mParticleManager->mSizeStatusMax =
                        pPostFieldInfo->mSizeStatusMax;
                    pIt->mParticleManager->mSizeStatusMin =
                        pPostFieldInfo->mSizeStatusMin;
                }
            }
        } else {
            pIt->mParameter.mVelocity += addVel;
            pIt->AddPosition(&addPos);
            pIt->AddPosition(&pIt->mParameter.mVelocity);
        }

        pIt->mTick++;
    }

    mLastCalced =
        static_cast<Particle*>(ut::List_GetLast(&mActivityList.mActiveList));

    if (mManagerEM->mManagerEF->mCallBack.mPostPtclCalc != NULL) {
        mManagerEM->mManagerEF->mCallBack.mPostPtclCalc(
            this, &mActivityList.mActiveList, pFirst);
    }
}

void ParticleManager::Draw(const DrawInfo& rInfo) {
    const EmitterDesc* pDesc = mResource->GetEmitterDesc();

    if ((pDesc->drawSetting.mFlags & EmitterDrawSetting::FLAG_HIDDEN) ||
        (mManagerEM->mParameter.mComFlags &
         EmitterDesc::CMN_FLAG_DISABLE_DRAW)) {
        return;
    }

    DrawInfo info = rInfo;
    f32 zOffset = pDesc->drawSetting.zOffset;
    if (zOffset != 0.0f) {
        math::MTX34 emMtx;
        mManagerEM->CalcGlobalMtx(&emMtx);
        info.SetZOffset(zOffset, math::VEC3(emMtx._03, emMtx._13, emMtx._23));
    }

    mDrawStrategy->Draw(info, this);
}

math::MTX34* ParticleManager::CalcGlobalMtx(math::MTX34* pResult) {
    if (mMtxDirty) {
        math::MTX34 orig;
        mManagerEM->CalcGlobalMtx(&orig);

        mManagerEM->RestructMatrix(&mMtx, &orig, mFlag & FLAG_MTX_INHERIT_SCALE,
                                   mFlag & FLAG_MTX_INHERIT_ROT,
                                   mInheritTranslate,
                                   mFlag & FLAG_MTX_INHERIT_ROT_SCALE);

        mMtxDirty = false;
    }

    *pResult = mMtx;
    return pResult;
}

void ParticleManager::BeginCalc(bool onlyIfRemain) {
    mLastCalced = NULL;

    Particle* pIt =
        static_cast<Particle*>(mActivityList.mActiveList.headObject);

    // clang-format off
    for (; pIt != NULL; pIt = static_cast<Particle*>(
            NW4R_UT_LIST_GET_LINK(mActivityList.mActiveList, pIt)->nextObject))
    // clang-format on
    {
        if (!onlyIfRemain || pIt->mCalcRemain != 0) {
            if (pIt->mCalcRemain != 0) {
                pIt->mCalcRemain--;
            }

            if (pIt->GetLifeStatus() == NW4R_EF_LS_ACTIVE &&
                pIt->mEvalStatus == NW4R_EF_ES_DONE) {

                pIt->mEvalStatus = NW4R_EF_ES_WAIT;
            }
        }
    }
}

void ParticleManager::EndCalc() {
    Particle* pIt =
        static_cast<Particle*>(mActivityList.mActiveList.headObject);

    // clang-format off
    for (; pIt != NULL; pIt = static_cast<Particle*>(
            NW4R_UT_LIST_GET_LINK(mActivityList.mActiveList, pIt)->nextObject))
    // clang-format on
    {
        if (pIt->GetLifeStatus() == NW4R_EF_LS_ACTIVE &&
            pIt->mEvalStatus == NW4R_EF_ES_SKIP) {

            pIt->mEvalStatus = NW4R_EF_ES_DONE;
        }
    }
}

void ParticleManager::BeginDraw() {
    math::MTX34 emMtx;
    math::MTX34 pmMtx;

    mManagerEM->CalcGlobalMtx(&emMtx);
    CalcGlobalMtx(&pmMtx);

    math::MTX34Inv(&emMtx, &emMtx);
    math::MTX34Mult(&smDrawMtxPMtoEM, &emMtx, &pmMtx);
}

const math::MTX34* ParticleManager::Draw_GetMtxPMtoEM() const {
    return &smDrawMtxPMtoEM;
}

void ParticleManager::EndDraw() {}

void ParticleManager::Draw_ModifyColor(Particle* pParticle, GXColor* pColorPri,
                                       GXColor* pColorSec) {
    switch (mModifier.mLight.mType) {
    case ParticleModifier::SIMPLELIGHT_AMBIENT: {
        pColorPri->r = (pColorPri->r * mModifier.mLight.mAmbient.r + 128) >> 8;
        pColorPri->g = (pColorPri->g * mModifier.mLight.mAmbient.g + 128) >> 8;
        pColorPri->b = (pColorPri->b * mModifier.mLight.mAmbient.b + 128) >> 8;
        pColorPri->a = (pColorPri->a * mModifier.mLight.mAmbient.a + 128) >> 8;

        pColorSec->r = (pColorSec->r * mModifier.mLight.mAmbient.r + 128) >> 8;
        pColorSec->g = (pColorSec->g * mModifier.mLight.mAmbient.g + 128) >> 8;
        pColorSec->b = (pColorSec->b * mModifier.mLight.mAmbient.b + 128) >> 8;
        pColorSec->a = (pColorSec->a * mModifier.mLight.mAmbient.a + 128) >> 8;
        break;
    }

    case ParticleModifier::SIMPLELIGHT_DIFFUSE: {
        if (mModifier.mLight.mRadius < NW4R_MATH_FLT_EPSILON) {
            // clang-format off
            pColorPri->r = (pColorPri->r * mModifier.mLight.mAmbient.r + 128) >> 8;
            pColorPri->g = (pColorPri->g * mModifier.mLight.mAmbient.g + 128) >> 8;
            pColorPri->b = (pColorPri->b * mModifier.mLight.mAmbient.b + 128) >> 8;
            pColorPri->a = (pColorPri->a * mModifier.mLight.mAmbient.a + 128) >> 8;

            pColorSec->r = (pColorSec->r * mModifier.mLight.mAmbient.r + 128) >> 8;
            pColorSec->g = (pColorSec->g * mModifier.mLight.mAmbient.g + 128) >> 8;
            pColorSec->b = (pColorSec->b * mModifier.mLight.mAmbient.b + 128) >> 8;
            pColorSec->a = (pColorSec->a * mModifier.mLight.mAmbient.a + 128) >> 8;
            // clang-format on
        } else {
            const math::MTX34* pMtxPMtoEM = Draw_GetMtxPMtoEM();

            math::VEC3 pos;
            math::VEC3Transform(&pos, pMtxPMtoEM,
                                &pParticle->mParameter.mPosition);

            math::VEC3Sub(&pos, &pos, &mModifier.mLight.mPosition);
            f32 dist = math::VEC3Len(&pos);

            if (dist > mModifier.mLight.mRadius) {
                // clang-format off
                pColorPri->r = (pColorPri->r * mModifier.mLight.mAmbient.r + 128) >> 8;
                pColorPri->g = (pColorPri->g * mModifier.mLight.mAmbient.g + 128) >> 8;
                pColorPri->b = (pColorPri->b * mModifier.mLight.mAmbient.b + 128) >> 8;
                pColorPri->a = (pColorPri->a * mModifier.mLight.mAmbient.a + 128) >> 8;

                pColorSec->r = (pColorSec->r * mModifier.mLight.mAmbient.r + 128) >> 8;
                pColorSec->g = (pColorSec->g * mModifier.mLight.mAmbient.g + 128) >> 8;
                pColorSec->b = (pColorSec->b * mModifier.mLight.mAmbient.b + 128) >> 8;
                pColorSec->a = (pColorSec->a * mModifier.mLight.mAmbient.a + 128) >> 8;
                // clang-format on
            } else {
                s32 attn = (256.0f * dist) / mModifier.mLight.mRadius;

                u16 lr = mModifier.mLight.mDiffuse.r * 256 +
                         attn * (mModifier.mLight.mAmbient.r -
                                 mModifier.mLight.mDiffuse.r);

                u16 lg = mModifier.mLight.mDiffuse.g * 256 +
                         attn * (mModifier.mLight.mAmbient.g -
                                 mModifier.mLight.mDiffuse.g);

                u16 lb = mModifier.mLight.mDiffuse.b * 256 +
                         attn * (mModifier.mLight.mAmbient.b -
                                 mModifier.mLight.mDiffuse.b);

                u16 la = mModifier.mLight.mDiffuse.a * 256 +
                         attn * (mModifier.mLight.mAmbient.a -
                                 mModifier.mLight.mDiffuse.a);

                pColorPri->r = (pColorPri->r * lr + 128) >> 16;
                pColorPri->g = (pColorPri->g * lg + 128) >> 16;
                pColorPri->b = (pColorPri->b * lb + 128) >> 16;
                pColorPri->a = (pColorPri->a * la + 128) >> 16;

                pColorSec->r = (pColorSec->r * lr + 128) >> 16;
                pColorSec->g = (pColorSec->g * lg + 128) >> 16;
                pColorSec->b = (pColorSec->b * lb + 128) >> 16;
                pColorSec->a = (pColorSec->a * la + 128) >> 16;
            }
        }
        break;
    }

    default: {
        break;
    }
    }
}

} // namespace ef
} // namespace nw4r
