// configure.py passes -pragma "legacy_struct_alignment on", which packs string
// literals at 4-byte instead of 8-byte alignment and breaks .rodata/.data layout.
#pragma legacy_struct_alignment off
#define EGG_VECTOR3F_DESTRUCTOR
#include <stdio.h>
#include <math.h>
#include <egg/math/eggMath.hpp>
#include <nw4r/g3d/g3d_calcworld.hpp>
#include "audio/RaceAmbience.hpp"
#include "camera/CameraManager.hpp"
#include "driver/DriverManager.hpp"
#include "field/CourseModel.hpp"
#include "field/CollisionInfo.hpp"
#include "geo/ObjectCollidable.hpp"
#include "geo/obj/EffectUtil.hpp"
#include "geo/obj/SphereTest.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartObjectProxy.hpp"
#include "kart/KartState.hpp"
#include "model/AnmDirector.hpp"
#include "model/ModelCalc.hpp"
#include "system/RaceMode.hpp"

class ObjBegomanSpike;

extern "C" {
extern const char lbl_1_data_19CC8[];
extern const char lbl_1_data_19CE8[];
extern const EGG::Vector3f lbl_802A4100;
extern const EGG::Vector3f lbl_802A4148;
extern const EGG::Vector3f RKSystem_ey;
extern const EGG::Vector3f VEC_INFINITY;

extern EGG::Vector3f getColumn__5FieldFRCQ23EGG9Matrix34fi(const EGG::Matrix34f&, s32);
extern EGG::Vector3f VEC3_fromCross(const EGG::Vector3f&, const EGG::Vector3f&);
extern s32 fn_1_272754(const EGG::Vector3f*, f32);
extern u32 fn_1_27D634(void*, const EGG::Vector3f*, u8, u32, u32);
extern void Panic(const char*, int, const char*, ...);
}

// Inline pointer-out wrappers matching PPC struct-return ABI
static inline void v3_sub(void* dst, const void* a, const void* b) {
    ((void(*)(void*, const void*, const void*))VEC3_sub)(dst, a, b);
}
static inline void v3_add(void* dst, const void* a, const void* b) {
    ((void(*)(void*, const void*, const void*))Vec3_add)(dst, a, b);
}
static inline void v3_scale(void* dst, const void* a, f32 s) {
    ((void(*)(void*, const void*, f32))Vec3_scale)(dst, a, s);
}
static inline void v3_neg(void* dst, const void* a) {
    ((void(*)(void*, const void*))VEC3_fromNeg)(dst, a);
}
static inline void v3_cross(void* dst, const void* a, const void* b) {
    ((void(*)(void*, const void*, const void*))VEC3_fromCross)(dst, a, b);
}
static inline void v3_getColumn(void* dst, const void* mtx, s32 col) {
    ((void(*)(void*, const void*, s32))getColumn__5FieldFRCQ23EGG9Matrix34fi)(dst, mtx, col);
}

// =========================================================================
// TU-local .data tuning parameters (0x808CC490 .. 0x808CC51C, 35 individual statics)
// =========================================================================
static f32 sDrag = 0.2f;             // 0x00
static f32 sDetectRange = 7000.0f;   // 0x04
static f32 sIdleMoveSpeed = 10.0f;          // 0x08
static f32 sChaseAccel = 1.1f;       // 0x0c
static f32 sMaxSpeed = 70.0f;        // 0x10
static f32 sRecoverDecel = 0.25f;          // 0x14
static s32 sChaseTimer = 300;        // 0x18
static f32 sHitDecel = 3.7f;           // 0x1c
static f32 sBounceDecel = 1.5f;           // 0x20
static f32 sHitSpeed = 5.0f;         // 0x24
static f32 sHitScale = 1.7f;         // 0x28
static f32 sHitMin = 150.0f;         // 0x2c
static f32 sHitMax = 200.0f;         // 0x30
static f32 sHitSpeedScale = 30.0f;   // 0x34
static f32 sBoundaryPush = 6.0f;           // 0x38
static f32 sBoundaryMargin = 600.0f;         // 0x3c
static s32 sClippedResetFrames = 180;            // 0x40
static f32 sIdleReturnRatio = 0.4f;           // 0x44
static s32 sStartCountdownLimit = 60;             // 0x48
static f32 sMinVelY = -200.0f;       // 0x4c
static f32 sAwayWeight = 0.5f;       // 0x50
static f32 sTowardWeight = 1.0f;     // 0x54
static f32 sState9MaxSpeed = 50.0f;  // 0x58
static s32 sMoveTimer = 210;         // 0x5c
static f32 sRoamAccel = 0.7f;           // 0x60
static f32 sNearDist = 1200.0f;      // 0x64
static f32 sRangeMargin = 1200.0f;   // 0x68
static f32 sShrinkFrames = 15.0f;    // 0x6c
static f32 sBoostHitAnimRate = 0.9f;           // 0x70
static s32 sOobResetFrames = 600;            // 0x74
static s32 sReacquireDelay = 300;            // 0x78
static f32 sCollideDist = 647.5f;    // 0x7c
static f32 sBounceRatio = 0.8f;      // 0x80
static f32 sMinBounceSpeed = 60.0f;  // 0x84
static s32 sRespawnDelay = 60;       // 0x88

// Inline in the library, so this file gets its own copy of the callback's vtable.
inline void nw4r::g3d::ICalcWorldCallback::ExecCallbackA(nw4r::g3d::ChrAnmResult*, nw4r::g3d::ResMdl,
                                                         nw4r::g3d::FuncObjCalcWorld*) {}
inline void nw4r::g3d::ICalcWorldCallback::ExecCallbackC(nw4r::math::MTX34*, nw4r::g3d::ResMdl,
                                                         nw4r::g3d::FuncObjCalcWorld*) {}

// =========================================================================
// Real class declarations (reverse order so MWCC emits exact .data vtable order)
// =========================================================================
class BegomanCallback;

class BegomanManager : public ObjectCollidable {
public:
    BegomanManager();
    virtual void onStart();
    virtual void update();
    virtual u32 getPropertiesBitfield() { return 1; }
    virtual void loadModels() {}
    virtual void loadAnimations() {}
    virtual void loadCollision() {}
    virtual void loadClipInfo() {}
    virtual void loadRoute() {}
    virtual void updateModel() {}

    ObjBegomanSpike* getActiveBegoman(u32 idx);
};

class ObjBegomanManager : public ObjectCollidable {
public:
    ObjBegomanManager(const System::MapdataGeoObj& geo);
    virtual void onStart();
    virtual void update();
    virtual u32 getPropertiesBitfield() { return 1; }
    virtual void loadModels() {}
    virtual void loadAnimations() {}
    virtual void loadCollision() {}
    virtual void loadClipInfo() {}
    virtual void loadRoute() {}
    virtual void updateModel() {}

    void startCountdown();
    void activateWave();
    void updateCountdown();
    void updateActive();

    s32 mState;                   // 0xb0
    s32 mCount;                   // 0xb4
    s32 mTimer;                   // 0xb8
    ObjBegomanSpike* mUnits[10];  // 0xbc..0xe0
    ObjBegomanManager* mNext;     // 0xe4
};

class ObjBegomanSpike : public ObjectCollidable {
public:
    ObjBegomanSpike(const System::MapdataGeoObj& geo);
    virtual void onStart();
    virtual void update();
    virtual u32 getPropertiesBitfield() { return 1; }
    virtual const char* getSubFileName() const { return "begoman"; }
    virtual void loadAnimations();
    virtual void updateShadow();
    virtual void updateCollision();
    virtual KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                     ObjectReaction objectReaction, EGG::Vector3f& push);
    virtual s32 getAnimationCount() { return 8; }

    bool fadeEffectsIfClipped();
    void updateHandEffect(u32 idx, const nw4r::math::MTX34* mtx);
    void updateSparkEffect(const nw4r::math::MTX34* mtx);
    void updateSparkAEffect(const nw4r::math::MTX34* mtx);
    void updateTailEffect(const nw4r::math::MTX34* mtx);
    void updateSpinEffect(const nw4r::math::MTX34* mtx);
    inline void updateSparkEffectInline(const nw4r::math::MTX34* mtx) {
        if ((mState == 4 || mState == 7 || mState == 8) && mOnGround != 0) {
            mEffects[4]->create();
            mEffects[4]->setMtx(mtx);
            mEffects[4]->calc();
        } else {
            mEffects[4]->fade();
        }
    }
    inline void updateSparkAEffectInline(const nw4r::math::MTX34* mtx) {
        if ((mState == 1 || mState == 3 || mState == 5 || mState == 9) && mOnGround != 0) {
            mEffects[6]->create();
            mEffects[6]->setMtx(mtx);
            mEffects[6]->calc();
        } else {
            mEffects[6]->fade();
        }
    }
    inline void updateTailEffectInline(const nw4r::math::MTX34* mtx) {
        if (mState == 7 && mOnGround != 0) {
            mEffects[3]->create();
            mEffects[3]->setMtx(mtx);
            mEffects[3]->calc();
        } else {
            mEffects[3]->fade();
        }
    }
    inline void updateSpinEffectInline(const nw4r::math::MTX34* mtx) {
        if (mState == 2 || mState == 3 || mState == 5) {
            mEffects[5]->create();
            mEffects[5]->setMtx(mtx);
            mEffects[5]->calc();
        } else {
            mEffects[5]->fade();
        }
    }
    void resetChase();
    void aimAtTargetInline(AnmHolder*& anm);
    void chargeInline();
    void checkResetTarget();
    void updateArenaBounds();
    void updateFloorCollision();
    void updateSpin();
    void updateIdle();
    void updateTurnToTarget();
    void updateAimAtTarget();
    void updateCharge();
    void updateRecover();
    void updateHit();
    void updateBoostHit();
    void updateBounce();
    void updateRoam();
    void updateShrink();
    void startCharge(EGG::Vector3f dir);
    void onKartHit(Kart::KartObjectProxy* kart);
    void onBegomanBounce();
    void startRoam();
    void switchToRoam();
    void activate();
    void setBehaviorMode(s32 mode);
    EGG::Vector3f getVel();
    void addVel(const EGG::Vector3f& vel);

    s32 mState;                   // 0xb0
    EGG::Vector3f mDir;           // 0xb4
    u8 padC0[0x8];                // 0xc0
    Kart::KartObjectProxy* mKart; // 0xc8
    EGG::Vector3f mVel;           // 0xcc
    u8 padD8[0x4c];               // 0xd8
    s32 mRecoverTimer;                     // 0x124
    f32 mTurnBlend;                     // 0x128
    f32 mSpinSpeed;               // 0x12c
    f32 mSpinAngle;               // 0x130
    BegomanCallback* mCallback;   // 0x134
    u32 mCenterNodeId;            // 0x138
    u32 mBodyNodeId;              // 0x13c
    u32 mHeadNodeId;              // 0x140
    u8 mTargetLocked;                      // 0x144
    u8 pad145[3];                 // 0x145
    s32 mTimer;                   // 0x148
    EGG::Effect* mEffects[7];     // 0x14c..0x164
    u32 mHandMtxId[3];            // 0x168..0x170
    u32 mAllRootMtxId;            // 0x174
    u8 mOnGround;                      // 0x178
    u8 pad179[3];                 // 0x179
    u32 mChaseTimer;                     // 0x17c
    s32 mClippedFrames;                     // 0x180
    u8 pad184[4];                 // 0x184
    f32 mArenaRadius;                     // 0x188
    f32 mSpeedMul;                // 0x18c
    u8 pad190[0x0c];              // 0x190
    s32 mBehaviorMode;                     // 0x19c
    u8 mMuteSpawnSound;                      // 0x1a0
    u8 pad1a1[3];                 // 0x1a1
    s32 mLandCount;                     // 0x1a4
    s32 mMoveTimer;               // 0x1a8
    EGG::Vector3f mMoveDir;       // 0x1ac
    u8 pad1b8[0x0c];              // 0x1b8
    u8 _1c4;                      // 0x1c4
    u8 pad1c5[3];                 // 0x1c5
    f32 mScaleVal;                // 0x1c8
    u8 mFallen;                   // 0x1cc
    u8 pad1cd[3];                 // 0x1cd
    s32 mOutOfBoundsFrames;                     // 0x1d0
    s32 mReacquireCooldown;                     // 0x1d4
};

struct HandMtxIds {
    u32 id[3];
};

class BegomanCallback : public ModelCalcBase, public nw4r::g3d::ICalcWorldCallback {
public:
    BegomanCallback(ModelDirector* model, ObjBegomanSpike* begoman, u32 bodyNodeId);
    virtual void ExecCallbackB(nw4r::g3d::WorldMtxManip* manip, nw4r::g3d::ResMdl model,
                               nw4r::g3d::FuncObjCalcWorld* function);
    virtual void ExecCallbackC(nw4r::math::MTX34* mtxs, nw4r::g3d::ResMdl model,
                               nw4r::g3d::FuncObjCalcWorld* function);

    void setMtxIds(HandMtxIds hands, u32 allRoot) {
        mHandMtxId[0] = hands.id[0];
        mHandMtxId[1] = hands.id[1];
        mHandMtxId[2] = hands.id[2];
        mAllRootMtxId = allRoot;
    }

    ObjBegomanSpike* mBegoman; // 0x10
    u32 mBodyNodeId;           // 0x14
    u32 mHandMtxId[3];         // 0x18
    u32 mAllRootMtxId;         // 0x24
};

static inline void setCallbackNodeId(EGG::ScnMdlEx* scnMdl, u32 nodeId) {
    scnMdl->getScnMdlSimple()->SetScnMdlCallbackNodeID(nodeId);
}
static inline void setCallback(EGG::ScnMdlEx* scnMdl, nw4r::g3d::ICalcWorldCallback* cb) {
    scnMdl->getScnMdlSimple()->SetScnMdlCallback(cb);
}
static inline u32 getNodeId(ModelDirector* model, const char* name) {
    return model->getResMdl().GetResNode(name).GetID();
}
static inline void checkNodeValid(const nw4r::g3d::ResNode& node) {
    if (!node.IsValid()) Panic(lbl_1_data_19CE8, 0x53, lbl_1_data_19CC8);
}
static inline u32 getNodeMtxId(ModelDirector* model, const char* name) {
    nw4r::g3d::ResNode node = model->getResMdl().GetResNode(name);
    checkNodeValid(node);
    return node.IsValid() ? node.ptr()->mtxID : 0;
}

inline BegomanCallback::BegomanCallback(ModelDirector* model, ObjBegomanSpike* begoman, u32 bodyNodeId)
    : ModelCalcBase(model, 0) {
    for (int i = 0; i < ModelDirector::SCN_MDL_COUNT; i++) {
        setCallbackNodeId(mModel->mScnMdls[i], bodyNodeId);
        setCallback(mModel->mScnMdls[i], this);
        mModel->mScnMdls[i]->getScnMdlSimple()->EnableScnMdlCallbackTiming(nw4r::g3d::ScnObj::CALLBACK_TIMING_B);
        mModel->mScnMdls[i]->getScnMdlSimple()->EnableScnMdlCallbackTiming(nw4r::g3d::ScnObj::CALLBACK_TIMING_C);
    }
    mBegoman = begoman;
    mBodyNodeId = bodyNodeId;
}

static inline f32 vec3Dot(const EGG::Vector3f& a, const EGG::Vector3f& b) {
    return a.z * b.z + (a.x * b.x + a.y * b.y);
}
static inline f32 vec3Len(const EGG::Vector3f& v) {
    return EGG::Math<f32>::sqrt(v.z * v.z + (v.x * v.x + v.y * v.y));
}
static inline void vec3ScaleSelf(EGG::Vector3f& v, f32 s) {
    f32 nx = v.x * s;
    f32 ny = v.y * s;
    f32 nz = v.z * s;
    v.x = nx;
    v.y = ny;
    v.z = nz;
}
static inline f32 fabsLocal(f32 x) {
    return x > 0.0f ? x : -x;
}

// =========================================================================
// 0x80754104: ObjBegomanSpike::ObjBegomanSpike
// =========================================================================
ObjBegomanSpike::ObjBegomanSpike(const System::MapdataGeoObj& geo) : ObjectCollidable(geo, 0) {
    mEffects[0] = new EGG::Effect("rk_bgManHand", 0xe);
    mEffects[1] = new EGG::Effect("rk_bgManHand", 0xe);
    mEffects[2] = new EGG::Effect("rk_bgManHand", 0xe);
    mEffects[3] = new EGG::Effect("rk_bgManTail", 0xe);
    mEffects[4] = new EGG::Effect("rk_bgManSpark", 0xe);
    mEffects[5] = new EGG::Effect("rk_begomanSpin", 0xe);
    mEffects[6] = new EGG::Effect("rk_bgManSparkA", 0xe);
    mState = 0;
    _1c4 = 0;
}

static inline void linkBegomanAnimations(ObjBegomanSpike* obj) {
    const char* names[8] = {
        "begoman_attack",
        "begoman_attack2",
        "begoman_attack3",
        "begoman_damage",
        "begoman_damage2",
        "begoman_wait",
        "begoman_wait2",
        "begoman_stand",
    };
    AnmType types[8] = {
        ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR,
        ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR,
    };
    u8 flags[8] = { 1, 1, 1, 1, 1, 1, 1, 1 };
    obj->linkAnimations(names, types, 8, flags);
}

static inline void linkAllBegoman(ObjBegomanSpike* obj) { linkBegomanAnimations(obj); }

static inline void enterState4(ObjBegomanSpike* self) {
    self->mState = 4;
    self->mModel->getAnmDirector()->playBlend(1, true, 0.0f, 1.0f);
    self->mTurnBlend = 0.0f;
    self->mRecoverTimer = 0x5a;
    self->mSpeedMul = 1.0f;
}

static inline bool isAnmFinished(AnmHolder* anm) {
    f32 maxF = anm->getFrameCount();
    f32 curF = anm->getFrame();
    return curF >= maxF;
}

inline void ObjBegomanSpike::aimAtTargetInline(AnmHolder*& anm) {
    EGG::Vector3f dir;
    EGG::Vector3f diff;
    v3_sub(&diff, &mKart->getPos(), &mPosition);
    dir.x = diff.x;
    dir.z = diff.z;
    dir.y = 0.0f;
    dir.normalise();
    setUpVector(dir);
    anm = mModel->getAnmDirector()->getActive(ANM_TYPE_CHR);
    if (isAnmFinished(anm)) {
        startCharge(dir);
        mChaseTimer = sChaseTimer;
        mClippedFrames = 0;
    }
}

inline void ObjBegomanSpike::chargeInline() {
    EGG::Vector3f accel;
    EGG::Vector3f dir;
    EGG::Vector3f diff;
    EGG::Vector3f cross;
    v3_scale(&accel, &mDir, sChaseAccel);
    mVel.x += accel.x;
    mVel.y += accel.y;
    mVel.z += accel.z;
    v3_sub(&diff, &mKart->getPos(), &mPosition);
    dir.x = diff.x;
    dir.z = diff.z;
    dir.y = 0.0f;
    dir.normalise();
    f32 dot = vec3Dot(mVel, dir);
    v3_cross(&cross, &mVel, &dir);
    f32 angle = EGG::Math<f32>::atan2(vec3Len(cross), dot);
    if (fabsLocal(angle) > 1.57079637f) {
        mState = 4;
        mModel->getAnmDirector()->playBlend(1, true, 0.0f, 1.0f);
        mTurnBlend = 0.0f;
        mRecoverTimer = 0x5a;
        mSpeedMul = 1.0f;
    }
}

static inline void addMissionScore(System::RaceManager* rm, s32 objId) {
    System::RaceConfig* rc = System::RaceConfig::spInstance;
    if (rc->mRaceScenario.mSettings.mGameMode ==
            System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
        (s32)rc->mRaceScenario.mCompetitionSettings.objective == System::OBJECTIVE_ENEMYDOWN02) {
        System::RaceModeMission* mode = (System::RaceModeMission*)rm->raceMode;
        if (mode->isTargetObject(objId)) {
            mode->mScore += 1;
        }
    }
}

// =========================================================================
// 0x80754264: ObjBegomanSpike::onStart
// =========================================================================
void ObjBegomanSpike::onStart() {
    1.0f; // pool-order anchor before 3.5f
    mScaleVal = 3.5f;
    setScale(mScaleVal);
    resizeEntity(mScaleVal * getCollisionSizeX(), 0.0f);
    EGG::Vector3f one(1.0f, 1.0f, 1.0f);
    mShadowModel->setScale(Vec3_scale(Vec3_scale(one, mScaleVal), 8.0f));
    setVisible(false);
    const System::MapdataGeoObj* gobj = mGobj;
    mVel = lbl_802A4100;
    if (gobj->getSetting(0) == 2) {
        mModel->getAnmDirector()->play(5, 40.0f, 1.0f);
    } else if (gobj->getSetting(0) == 3) {
        mModel->getAnmDirector()->play(5, 80.0f, 1.0f);
    } else {
        mModel->getAnmDirector()->play(5, 0.0f, 1.0f);
    }
    mSpinSpeed = 12.0f;
    mSpinAngle = 0.0f;

    char name[16];
    snprintf(name, 16, "body_root");
    mBodyNodeId = getNodeId(mModel, name);
    snprintf(name, 16, "head_root");
    mHeadNodeId = getNodeId(mModel, name);

    mCallback = new BegomanCallback(mModel, this, mBodyNodeId);

    snprintf(name, 16, "center");
    mCenterNodeId = getNodeId(mModel, name);
    snprintf(name, 16, "hand_1");
    mHandMtxId[0] = getNodeMtxId(mModel, name);
    snprintf(name, 16, "hand_2");
    mHandMtxId[1] = getNodeMtxId(mModel, name);
    snprintf(name, 16, "hand_3");
    mHandMtxId[2] = getNodeMtxId(mModel, name);
    snprintf(name, 16, "all_root");
    mAllRootMtxId = getNodeMtxId(mModel, name);

    mCallback->setMtxIds(*(HandMtxIds*)mHandMtxId, mAllRootMtxId);

    mTargetLocked = 0;
    registerManagedObject();
    mTimer = 0;
    mClippedFrames = 0;
    mSpeedMul = 1.0f;
    linkSound(0);
    mKart = 0;
    mLandCount = 0;
    mKart = Kart::KartObjectManager::spInstance->getObject(0);
    mFallen = 0;
    mOutOfBoundsFrames = 0;
    mReacquireCooldown = 0;
}

// =========================================================================
// 0x80754960: ObjBegomanSpike::update
// =========================================================================
void ObjBegomanSpike::update() {
    EGG::Vector3f drag;
    if (System::RaceManager::spInstance->getCountdown() < 0) {
        mTimer += 1;
    }
    s32 state = mState;
    if (state == 0 || state == 0xb) {
        return;
    }
    switch (state) {
    case 1:
        updateIdle();
        break;
    case 2:
        updateTurnToTarget();
        break;
    case 3: {
        AnmHolder* anm;
        aimAtTargetInline(anm);
        break;
    }
    case 5:
        chargeInline();
        break;
    case 4:
        updateRecover();
        break;
    case 6:
        updateHit();
        break;
    case 7:
        updateBoostHit();
        break;
    case 8:
        updateBounce();
        break;
    case 9:
        updateRoam();
        break;
    case 10: {
        mScaleVal -= 3.5f / sShrinkFrames;
        if (mScaleVal > 0.0f) {
            mModel->setScale(mScaleVal);
        } else {
            setVisible(false);
            mState = 0xb;
            disableCollision();
        }
        mVel.x = 0.0f;
        mVel.z = 0.0f;
        if (mState == 0xb) {
            return;
        }
        break;
    }
    }

    v3_neg(&drag, &mVel);
    drag.y = 0.0f;
    drag.normalise();
    f32 dScale = sDrag;
    drag.x *= dScale;
    drag.y *= dScale;
    drag.z *= dScale;
    mVel.x += drag.x;
    mVel.y += drag.y;
    mVel.z += drag.z;
    if (mState == 9) {
        if (vec3Len(mVel) > sState9MaxSpeed) {
            mVel.normalise();
            vec3ScaleSelf(mVel, sState9MaxSpeed);
        }
    } else {
        if (vec3Len(mVel) > sMaxSpeed * mSpeedMul) {
            mVel.normalise();
            vec3ScaleSelf(mVel, sMaxSpeed * mSpeedMul);
        }
    }
    checkResetTarget();
    if (mState != 7) {
        updateArenaBounds();
    }
    mVel.y -= 2.0f;
    if (mVel.y < sMinVelY) {
        mVel.y = sMinVelY;
    }
    addPosition(mVel);
    updateFloorCollision();
    f32 ang = mSpinAngle + mSpinSpeed;
    mSpinAngle = ang;
    if (ang >= 360.0f) {
        mSpinAngle = 0.0f;
    }
    if (9925.0f - mPosition.y > 500.0f && mFallen == 0) {
        mFallen = 1;
        mState = 0xa;
        addMissionScore(System::RaceManager::spInstance, 0x1a3);
        startNewSoundLimited(0x283, 0.0f);
    }
    fadeEffectsIfClipped();
    holdSoundLimited(0x27f, mSpinSpeed);
    s32 st = mState;
    if (st != 1 && st != 0 && st != 0xb && mKart != 0) {
        u8 pid = (u8)mKart->getPlayerIdx();
        fn_1_27D634(DriverManager::spInstance, &mPosition, pid, 0x78, 0x12c);
    }
}

// 0x80754fd4: ObjBegomanSpike::fadeEffectsIfClipped
bool ObjBegomanSpike::fadeEffectsIfClipped() {
    EGG::Effect** it;
    EGG::Effect** arr;
    if (isHiddenOnAllScreens(this)) {
        arr = mEffects;
        it = arr;
        for (s32 i = 0; i < 3; i++, it++) {
            (*it)->fade();
        }
        mEffects[4]->fade();
        mEffects[6]->fade();
        mEffects[3]->fade();
        mEffects[5]->fade();
        for (s32 j = 0; j < 3; j++, arr++) {
            (*arr)->fade();
        }
        return true;
    }
    return false;
}

// 0x80755110: ObjBegomanSpike::updateHandEffect
void ObjBegomanSpike::updateHandEffect(u32 idx, const nw4r::math::MTX34* mtx) {
    if (mState == 2 || mState == 3 || mState == 5) {
        mEffects[idx]->create();
        mEffects[idx]->setMtx(mtx);
        mEffects[idx]->calc();
    } else {
        mEffects[idx]->fade();
    }
}

// 0x807551c4: ObjBegomanSpike::updateSparkEffect
void ObjBegomanSpike::updateSparkEffect(const nw4r::math::MTX34* mtx) {
    if ((mState == 4 || mState == 7 || mState == 8) && mOnGround != 0) {
        mEffects[4]->create();
        mEffects[4]->setMtx(mtx);
        mEffects[4]->calc();
    } else {
        mEffects[4]->fade();
    }
}

// 0x80755274: ObjBegomanSpike::updateSparkAEffect
void ObjBegomanSpike::updateSparkAEffect(const nw4r::math::MTX34* mtx) {
    if ((mState == 1 || mState == 3 || mState == 5 || mState == 9) && mOnGround != 0) {
        mEffects[6]->create();
        mEffects[6]->setMtx(mtx);
        mEffects[6]->calc();
    } else {
        mEffects[6]->fade();
    }
}

// 0x80755330: ObjBegomanSpike::updateTailEffect
void ObjBegomanSpike::updateTailEffect(const nw4r::math::MTX34* mtx) {
    if (mState == 7 && mOnGround != 0) {
        mEffects[3]->create();
        mEffects[3]->setMtx(mtx);
        mEffects[3]->calc();
    } else {
        mEffects[3]->fade();
    }
}

// 0x807553d4: ObjBegomanSpike::updateSpinEffect
void ObjBegomanSpike::updateSpinEffect(const nw4r::math::MTX34* mtx) {
    if (mState == 2 || mState == 3 || mState == 5) {
        mEffects[5]->create();
        mEffects[5]->setMtx(mtx);
        mEffects[5]->calc();
    } else {
        mEffects[5]->fade();
    }
}

static inline bool isNaN(f32 x) {
    return __fpclassifyf(x) == 1;
}

inline void ObjBegomanSpike::resetChase() {
    f32 zero = 0.0f;
    f32 c4 = 12.0f;
    mVel.x = zero;
    mVel.z = zero;
    mTurnBlend = zero;
    mSpinSpeed = c4;
    if ((mBehaviorMode == 0 || mBehaviorMode == 2) &&
        (mKart->kartState()->field(2) & 0x2000) == 0 &&
        (mKart->kartState()->field(2) & 0x4000) == 0 &&
        mReacquireCooldown < 0) {
        f32 z = 0.0f;
        mVel.x = z;
        mVel.z = z;
        f32 one = 1.0f;
        mState = 2;
        mTurnBlend = z;
        mModel->getAnmDirector()->playBlend(7, true, z, one);
        mTargetLocked = 0;
    } else {
        mState = 1;
        mModel->getAnmDirector()->playBlend(5, true, 0.0f, 1.0f);
    }
    mSpeedMul = 1.0f;
}

// 0x8075547c: ObjBegomanSpike::checkResetTarget
void ObjBegomanSpike::checkResetTarget() {
    s32 state = mState;
    if (state != 1 && state != 8 && state != 10 && mBehaviorMode != 1) {
        if (isHiddenOnAllScreens(this)) {
            s32 t = mClippedFrames + 1;
            mClippedFrames = t;
            if (t > sClippedResetFrames) {
                resetChase();
            }
        } else {
            mClippedFrames = 0;
        }

        if (mKart != 0) {
            u32 bits = mKart->kartState()->field(2);
            if ((bits & 0x2000) != 0 || (bits & 0x4000) != 0) {
                resetChase();
            }
        }

        if (mKart == 0) {
            return;
        }

        const EGG::Vector3f& kpos = mKart->getPos();
        bool isNan = true;
        bool isNanXY = true;
        if (!isNaN(kpos.x) && !isNaN(kpos.y)) {
            isNanXY = false;
        }
        if (!isNanXY && !isNaN(kpos.z)) {
            isNan = false;
        }
        if (isNan) {
            return;
        }

        EGG::Vector3f p = mKart->getPos();
        f32 z = 0.0f;
        p.y = z;
        f32 len = EGG::Math<f32>::sqrt(p.z * p.z + (p.x * p.x + z * z));
        if (len > mArenaRadius - sBoundaryMargin) {
            s32 t = mOutOfBoundsFrames + 1;
            mOutOfBoundsFrames = t;
            if (t > sOobResetFrames) {
                mReacquireCooldown = sReacquireDelay;
                mOutOfBoundsFrames = 0;
                resetChase();
            }
        } else {
            mOutOfBoundsFrames = 0;
        }
    }
}

static inline void updateRadiusByTimer(ObjBegomanSpike* self, s32 timer) {
    if (timer < self->mGobj->getSetting(2)) {
        self->mArenaRadius = (f32)self->mGobj->getSetting(1);
    } else if (timer < self->mGobj->getSetting(4)) {
        self->mArenaRadius = (f32)self->mGobj->getSetting(3);
    } else if (timer < self->mGobj->getSetting(6)) {
        self->mArenaRadius = (f32)self->mGobj->getSetting(5);
    } else {
        self->mArenaRadius = (f32)self->mGobj->getSetting(7);
    }
}

// 0x807558c4: ObjBegomanSpike::updateArenaBounds
void ObjBegomanSpike::updateArenaBounds() {
    if (mGobj->getSetting(0) == 0) {
        mArenaRadius = (f32)mGobj->getSetting(1);
    } else {
        updateRadiusByTimer(this, mTimer);
    }

    EGG::Vector3f pos = mPosition;
    pos.y = 0.0f;
    f32 len = EGG::Math<f32>::sqrt(pos.z * pos.z + (pos.x * pos.x + pos.y * pos.y));
    if (len > mArenaRadius - sBoundaryMargin) {
        EGG::Vector3f neg = VEC3_fromNeg(pos);
        neg.normalise();
        f32 t = (len + sBoundaryMargin - mArenaRadius) / sBoundaryMargin;
        EGG::Vector3f scaled = Vec3_scale(neg, sBoundaryPush);
        EGG::Vector3f push = Vec3_scale(scaled, t);
        mVel.x += push.x;
        mVel.y += push.y;
        mVel.z += push.z;
    }
}

static inline bool checkBegoSphere(const EGG::Vector3f& pos, f32 radius, Field::ColInfo* col, u32* flags) {
    return Field::CourseModel::spInstance->checkSphereFull(pos, VEC_INFINITY, 0x20E80FFF, col, flags, radius, 0);
}

// 0x80755ad8: ObjBegomanSpike::updateFloorCollision
void ObjBegomanSpike::updateFloorCollision() {
    mOnGround = 0;
    Field::ColInfo col;
    u32 flags = 0;
    f32 radius = 10.0f;
    f32 y = 25.0f;
    EGG::Vector3f up(0.0f, y, 0.0f);
    EGG::Vector3f pos = Vec3_add(mPosition, up);
    if (checkBegoSphere(pos, radius, &col, &flags)) {
        if (flags & 0x20E80FFF) {
            mVel.y *= -0.5f;
            if (mMuteSpawnSound == 0 && mLandCount < 3) {
                CameraManager::spInstance->startShake(0, 0x2C, 1.0f);
                startSoundLimited(0x27E, 1.0f);
            }
            mOnGround = 1;
            mLandCount = mLandCount + 1;
        }
        setPosition(Vec3_add(mPosition, col.tangentOff));
    }
}

// 0x80755c58: ObjBegomanSpike::updateSpin
void ObjBegomanSpike::updateSpin() {
    f32 v = mSpinAngle + mSpinSpeed;
    mSpinAngle = v;
    if (v >= 360.0f) {
        mSpinAngle = 0.0f;
    }
}

// 0x80755c8c: ObjBegomanSpike::updateIdle
void ObjBegomanSpike::updateIdle() {
    if (System::RaceManager::spInstance->getCountdown() > sStartCountdownLimit) {
        return;
    }

    EGG::Vector3f dir;
    EGG::Vector3f col;
    EGG::Vector3f mix;
    EGG::Vector3f col2;
    EGG::Vector3f a;
    EGG::Vector3f b;
    EGG::Vector3f sum;
    v3_neg(&dir, &mPosition);
    f32 zero = 0.0f;
    dir.y = zero;
    f32 len = EGG::Math<f32>::sqrt(dir.z * dir.z + (dir.x * dir.x + zero * zero));
    if (len > mArenaRadius * sIdleReturnRatio) {
        f32 blend = mTurnBlend;
        if (blend < 1.0f) {
            mTurnBlend += 0.05f;
            dir.normalise();
            updateMatrix();
            v3_getColumn(&col, &mTransform, 2);
            col.normalise();
            v3_scale(&a, &col, 1.0f - mTurnBlend);
            v3_scale(&b, &dir, mTurnBlend);
            v3_add(&mix, &a, &b);
            mix.y = 0.0f;
            mix.normalise();
            setUpAndForward(RKSystem_ey, mix);
        } else {
            updateMatrix();
            v3_getColumn(&col2, &mTransform, 2);
            col2.normalise();
            f32 scale = sIdleMoveSpeed;
            col2.x = col2.x * scale;
            col2.y = col2.y * scale;
            col2.z = col2.z * scale;
            v3_add(&sum, &mPosition, &col2);
            setPosition(sum);
        }
    } else {
        f32 z = 0.0f;
        mVel.x = z;
        mVel.z = z;
    }

    s32 timer = mReacquireCooldown - 1;
    mReacquireCooldown = timer;
    if (timer > 0) {
        return;
    }

    s32 kartIdx = fn_1_272754(&mPosition, sDetectRange);
    bool blocked = isHiddenOnAllScreens(this);

    if (kartIdx >= 0 && mTargetLocked == 0 && !blocked && mOnGround != 0) {
        Kart::KartObjectProxy* kart = Kart::KartObjectManager::spInstance->getObject(kartIdx);
        mKart = kart;
        u32 bits = kart->kartState()->field(2);
        if ((bits & 0x2000) == 0 && (bits & 0x4000) == 0) {
            s32 mode = mBehaviorMode;
            if (mode == 0 || mode == 2) {
                mTargetLocked = 1;
            } else if (mLandCount > 10) {
                startRoam();
            }
        }
    }

    if (mTargetLocked != 0) {
        f32 z = 0.0f;
        mTargetLocked = 0;
        mVel.x = z;
        mVel.z = z;
        mState = 2;
        mTurnBlend = z;
        mModel->getAnmDirector()->playBlend(7, true, z, 1.0f);
    }
}

// 0x80755fa0: ObjBegomanSpike::updateTurnToTarget
void ObjBegomanSpike::updateTurnToTarget() {
    EGG::Vector3f dir;
    EGG::Vector3f col;
    EGG::Vector3f mix;
    EGG::Vector3f a;
    EGG::Vector3f b;
    f32 one = 1.0f;
    f32 blend = mTurnBlend;
    if (blend < one) {
        mTurnBlend += 0.05f;
        v3_sub(&dir, &mKart->getPos(), &mPosition);
        dir.y = 0.0f;
        dir.normalise();
        updateMatrix();
        v3_getColumn(&col, &mTransform, 2);
        col.normalise();
        v3_scale(&a, &col, 1.0f - mTurnBlend);
        v3_scale(&b, &dir, mTurnBlend);
        v3_add(&mix, &a, &b);
        mix.y = 0.0f;
        mix.normalise();
        setUpAndForward(RKSystem_ey, mix);
    } else {
        mState = 3;
        mModel->getAnmDirector()->playBlend(0, true, 0.0f, one);
        mSpinSpeed = sHitSpeedScale;
    }
}

// 0x807560c8: ObjBegomanSpike::updateAimAtTarget
void ObjBegomanSpike::updateAimAtTarget() {
    EGG::Vector3f flat;
    EGG::Vector3f delta;
    v3_sub(&delta, &mKart->getPos(), &mPosition);
    flat.x = delta.x;
    flat.z = delta.z;
    flat.y = 0.0f;
    flat.normalise();
    setUpVector(flat);
    AnmHolder* anim = mModel->getAnmDirector()->getActive(ANM_TYPE_CHR);
    f32 frame = anim->getFrameCount();
    s32 ready = anim->getFrame() >= frame;
    if (ready) {
        startCharge(flat);
        mChaseTimer = sChaseTimer;
        mClippedFrames = 0;
    }
}

// 0x807561d8: ObjBegomanSpike::updateCharge
void ObjBegomanSpike::updateCharge() {
    EGG::Vector3f scaled;
    EGG::Vector3f flat;
    EGG::Vector3f delta;
    EGG::Vector3f cross;
    v3_scale(&scaled, &mDir, sChaseAccel);
    mVel.x = mVel.x + scaled.x;
    mVel.y = mVel.y + scaled.y;
    mVel.z = mVel.z + scaled.z;
    v3_sub(&delta, &mKart->getPos(), &mPosition);
    flat.x = delta.x;
    flat.z = delta.z;
    flat.y = 0.0f;
    flat.normalise();
    f32 dot = mVel.x * flat.x + mVel.y * flat.y + mVel.z * flat.z;
    v3_cross(&cross, &mVel, &flat);
    f32 mag = EGG::Math<f32>::sqrt(cross.x * cross.x + cross.y * cross.y + cross.z * cross.z);
    f32 ang = EGG::Math<f32>::atan2(mag, dot);
    ang = (ang > 0.0f) ? ang : -ang;
    if (ang > 1.57079637f) {
        mState = 4;
        mModel->getAnmDirector()->playBlend(1, true, 0.0f, 1.0f);
        mTurnBlend = 0.0f;
        mRecoverTimer = 0x5A;
        mSpeedMul = 1.0f;
    }
}

// 0x80756360: ObjBegomanSpike::updateRecover
void ObjBegomanSpike::updateRecover() {
    EGG::Vector3f dir;
    EGG::Vector3f flat;
    EGG::Vector3f step;
    EGG::Vector3f col;
    EGG::Vector3f mix;
    EGG::Vector3f delta;
    EGG::Vector3f a;
    EGG::Vector3f b;

    v3_neg(&dir, &mVel);
    dir.y = 0.0f;
    dir.normalise();
    f32 decel = sRecoverDecel;
    dir.x = dir.x * decel;
    dir.y = dir.y * decel;
    dir.z = dir.z * decel;
    mVel.x = mVel.x + dir.x;
    mVel.y = mVel.y + dir.y;
    mVel.z = mVel.z + dir.z;

    v3_sub(&delta, &mKart->getPos(), &mPosition);
    flat.x = delta.x;
    flat.z = delta.z;
    flat.y = 0.0f;
    flat.normalise();
    v3_scale(&step, &flat, sChaseAccel);
    mVel.x = mVel.x + step.x;
    mVel.y = mVel.y + step.y;
    mVel.z = mVel.z + step.z;

    if (mTurnBlend < 1.0f) {
        mTurnBlend += 0.02f;
        updateMatrix();
        v3_getColumn(&col, &mTransform, 2);
        col.normalise();
        v3_scale(&a, &col, 1.0f - mTurnBlend);
        v3_scale(&b, &flat, mTurnBlend);
        v3_add(&mix, &a, &b);
        mix.normalise();
        setUpVector(mix);
    } else {
        flat.normalise();
        setUpVector(flat);
    }

    s32 timer = mRecoverTimer - 1;
    mRecoverTimer = timer;
    if (timer == 0) {
        mModel->getAnmDirector()->playBlend(2, true, 0.0f, 1.0f);
        startCharge(flat);
    }
}

static inline void getBodyPos(ObjBegomanSpike* self, EGG::Vector3f& out) {
    const nw4r::math::MTX34* mtxs = self->mModel->mCurScnMdl->getScnMdlSimple()->GetWorldMtxArray();
    nw4r::g3d::ResNode node = self->mModel->getResMdl().GetResNode(self->mBodyNodeId);
    checkNodeValid(node);
    u32 id = node.IsValid() ? node.ptr()->mtxID : 0;
    ((const EGG::Matrix34f&)mtxs[id]).getBase(3, out);
}

// 0x80756578: ObjBegomanSpike::updateHit
void ObjBegomanSpike::updateHit() {
    EGG::Vector3f dir = VEC3_fromNeg(mVel);
    dir.y = 0.0f;
    dir.normalise();
    f32 spd = sHitDecel;
    dir.x *= spd;
    dir.y *= spd;
    dir.z *= spd;
    mVel.x += dir.x;
    mVel.y += dir.y;
    mVel.z += dir.z;

    if (mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->isDone()) {
        EGG::Vector3f trans;
        getBodyPos(this, trans);
        setPosition(trans);
        switch (mBehaviorMode) {
        case 0:
        case 2:
            resetChase();
            break;
        default:
            startRoam();
            break;
        }
    }
}

// 0x80756838: ObjBegomanSpike::updateBoostHit
void ObjBegomanSpike::updateBoostHit() {
    EGG::Vector3f dir = VEC3_fromNeg(mVel);
    dir.y = 0.0f;
    dir.normalise();
    f32 spd = sHitDecel;
    dir.x *= spd;
    dir.y *= spd;
    dir.z *= spd;
    mVel.x += dir.x;
    mVel.y += dir.y;
    mVel.z += dir.z;

    EGG::Vector3f nrm;
    EGG::Vector3f delta = VEC3_sub(mKart->getPos(), mPosition);
    nrm.x = delta.x;
    nrm.y = delta.y;
    nrm.z = delta.z;
    nrm.normalise();
    setUpVector(nrm);

    AnmHolder* anim = mModel->getAnmDirector()->getActive(ANM_TYPE_CHR);
    if (anim->getFrame() > 45.0f && mOnGround != 0) {
        if (mBehaviorMode == 0 || mBehaviorMode == 2) {
            enterState4(this);
            mRecoverTimer = 0x3c;
        } else {
            startRoam();
        }
    }

    anim = mModel->getAnmDirector()->getActive(ANM_TYPE_CHR);
    if (anim->getFrame() == 20.0f) {
        f32 rate = sBoostHitAnimRate;
        mModel->getAnmDirector()->play(4, 20.0f, rate);
    }
}

// 0x80756a0c: ObjBegomanSpike::updateBounce
void ObjBegomanSpike::updateBounce() {
    EGG::Vector3f dir = VEC3_fromNeg(mVel);
    dir.y = 0.0f;
    dir.normalise();
    f32 spd = sBounceDecel;
    dir.x *= spd;
    dir.y *= spd;
    dir.z *= spd;
    mVel.x += dir.x;
    mVel.y += dir.y;
    mVel.z += dir.z;

    EGG::Vector3f fwd = mVel;
    fwd.y = 0.0f;
    fwd.normalise();
    setUpAndForward(RKSystem_ey, fwd);

    if (vec3Len(mVel) <= sBounceDecel) {
        switch (mBehaviorMode) {
        case 0:
        case 2:
            resetChase();
            break;
        default:
            startRoam();
            break;
        }
    }
}

// 0x80756c10: ObjBegomanSpike::updateRoam
void ObjBegomanSpike::updateRoam() {
    EGG::Vector3f scaled;
    s32 t = mMoveTimer - 1;
    mMoveTimer = t;
    if (t < 0) {
        startRoam();
    }

    v3_scale(&scaled, &mMoveDir, sRoamAccel);
    mVel.x += scaled.x;
    mVel.y += scaled.y;
    mVel.z += scaled.z;
    EGG::Vector3f fwd(mVel);
    fwd.normalise();
    updateMatrix();

    EGG::Vector3f col;
    EGG::Vector3f mix;
    EGG::Vector3f small;
    v3_getColumn(&col, &mTransform, 2);
    col.normalise();
    v3_scale(&small, &fwd, 0.1f);
    v3_add(&mix, &col, &small);
    mix.y = 0.0f;
    mix.normalise();
    setUpAndForward(RKSystem_ey, mix);
}

// 0x80756d1c: ObjBegomanSpike::updateShrink
void ObjBegomanSpike::updateShrink() {
    f32 step = 3.5f / sShrinkFrames;
    mScaleVal -= step;
    if (mScaleVal > 0.0f) {
        mModel->setScale(mScaleVal);
    } else {
        setVisible(false);
        mState = 0xB;
        disableCollision();
    }
    mVel.x = 0.0f;
    mVel.z = 0.0f;
}

// 0x80756dcc: ObjBegomanSpike::startCharge
void ObjBegomanSpike::startCharge(EGG::Vector3f dir) {
    mState = 5;
    mDir = dir;
}

static inline f32 vec3Angle(const EGG::Vector3f& a, const EGG::Vector3f& b, f32 zero) {
    f32 d = a.x * b.x + a.y * b.y + a.z * b.z;
    f32 ang = EGG::Math<f32>::atan2(vec3Len(VEC3_fromCross(a, b)), d);
    return ang > zero ? ang : -ang;
}

// 0x80756df0: ObjBegomanSpike::onKartHit
void ObjBegomanSpike::onKartHit(Kart::KartObjectProxy* kart) {
    EGG::Matrix34f mtx;
    EGG::Vector3f speed = *playerPointers_getSpeed(kart);
    mKart = kart;
    if (kart->kartState()->field(0) & 0x04000000) {
        mState = 7;
    } else {
        mState = 6;
    }

    EGG::Vector3f delta = VEC3_sub(mPosition, kart->getPos());
    EGG::Vector3f dir = Vec3_add(delta, speed);
    dir.y = 0.0f;
    dir.normalise();
    f32 z0, sc, r;
    f32 ang = vec3Angle(dir, lbl_802A4148, 0.0f);
    ang *= 57.295776f;
    ang = delta.x >= 0.0f ? ang : -ang;
    sc = 0.017453292f;
    z0 = 0.0f;
    r = ang * sc;
    EGG::Vector3f rot(z0, r, z0);
    mtx.makeR(rot);

    if (mState == 6) {
        mModel->getAnmDirector()->playBlend(3, true, 0.0f, 1.0f);
        EGG::Vector3f v = Vec3_scale(mtx.multVector(lbl_802A4148), sHitSpeed);
        mVel.x = v.x;
        mVel.z = v.z;
        EGG::Vector3f up = VEC3_fromNeg(v);
        up.y = 0.0f;
        up.normalise();
        setUpVector(up);
    } else {
        mModel->getAnmDirector()->play(4, 0.0f, 1.0f);
        f32 len = vec3Len(speed);
        f32 s = sHitScale * len;
        if (s < sHitMin) s = sHitMin;
        else if (s > sHitMax) s = sHitMax;
        EGG::Vector3f v = Vec3_scale(mtx.multVector(lbl_802A4148), s);
        mVel.x = v.x;
        mVel.z = v.z;
        startNewSoundLimited(0x280, 0.0f);
    }
    if (mState == 6) {
        mSpinSpeed = 12.0f;
    } else {
        mSpinSpeed = sHitSpeedScale;
    }
    mChaseTimer = sChaseTimer;
    mClippedFrames = 0;
    mSpeedMul = 4.0f;
}

// 0x8075710c: ObjBegomanSpike::onBegomanBounce
void ObjBegomanSpike::onBegomanBounce() {
    if (mState == 4 || mState == 5) {
        mState = 4;
        mModel->getAnmDirector()->playBlend(1, true, 0.0f, 1.0f);
        mTurnBlend = 0.0f;
        mRecoverTimer = 0x5A;
        mSpeedMul = 1.0f;
    } else {
        mModel->getAnmDirector()->playBlend(1, true, 0.0f, 1.0f);
        mState = 8;
    }
    mSpeedMul = 1.5f;
}

static inline void addScaledVec(EGG::Vector3f& dst, const EGG::Vector3f& v, const f32& w) {
    EGG::Vector3f s = Vec3_scale(v, w);
    dst.x += s.x;
    dst.y += s.y;
    dst.z += s.z;
}

static inline void addScaledNegVec(EGG::Vector3f& dst, const EGG::Vector3f& v, const f32& w) {
    EGG::Vector3f s = Vec3_scale(VEC3_fromNeg(v), w);
    dst.x += s.x;
    dst.y += s.y;
    dst.z += s.z;
}

// 0x807571c0: ObjBegomanSpike::startRoam
void ObjBegomanSpike::startRoam() {
    if (mState != 1) {
        mModel->getAnmDirector()->playBlend(5, true, 0.0f, 1.0f);
    }
    mState = 9;
    f32 scale = 12.0f;
    s32 mt = sMoveTimer;
    mMoveTimer = mt;
    mSpinSpeed = scale;

    EGG::Vector3f delta = VEC3_sub(mKart->getPos(), mPosition);
    s32 toward = 0;
    if (vec3Len(delta) < sNearDist || mArenaRadius - sRangeMargin < vec3Len(mPosition)) {
        toward = 1;
    }
    delta.y = 0.0f;
    if (0.0f != delta.normalise()) {
        EGG::Vector3f side = VEC3_fromCross(delta, RKSystem_ey);
        EGG::Vector3f opp = VEC3_fromNeg(side);
        EGG::Vector3f p1 = Vec3_add(mPosition, Vec3_scale(side, 100.0f));
        EGG::Vector3f p2 = Vec3_add(mPosition, Vec3_scale(opp, 100.0f));
        EGG::Vector3f dir;
        if (vec3Len(p1) < vec3Len(p2)) {
            dir = side;
        } else {
            dir = opp;
        }
        if (System::RaceManager::spInstance->random1->nextU32(10) < 2) {
            dir.x *= -1.0f;
            dir.y *= -1.0f;
            dir.z *= -1.0f;
        }
        if (toward && !(mKart->kartState()->field(2) & 0x2000) && !(mKart->kartState()->field(2) & 0x4000)) {
            addScaledVec(dir, delta, sTowardWeight);
        } else {
            addScaledNegVec(dir, delta, sAwayWeight);
        }
        if (0.0f != dir.normalise()) {
            mMoveDir = dir;
        }
    }
}

// 0x80757514: ObjBegomanSpike::switchToRoam
void ObjBegomanSpike::switchToRoam() {
    if (mBehaviorMode == 2) {
        mBehaviorMode = 1;
        mModel->getAnmDirector()->playBlend(5, true, 0.0f, 1.0f);
        mSpinSpeed = 12.0f;
        startRoam();
    }
}

// 0x8075758c: ObjBegomanSpike::activate
void ObjBegomanSpike::activate() {
    if (mState != 0) {
        return;
    }
    setVisible(true);
    mState = 1;
    if (mMuteSpawnSound == 0) {
        startNewSoundLimited(0x282, 0.0f);
    }
}

// 0x807575fc: ObjBegomanSpike::setBehaviorMode
void ObjBegomanSpike::setBehaviorMode(s32 mode) {
    if (mode == 0) {
        mBehaviorMode = 0;
    } else if (mode == 1) {
        mBehaviorMode = 1;
    } else if (mode == 2) {
        mBehaviorMode = 2;
    }
}

// =========================================================================
// 0x80757638: ObjBegomanSpike::onCollision
// =========================================================================
KartReaction ObjBegomanSpike::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                          ObjectReaction objectReaction, EGG::Vector3f& push) {
    KartReaction ret = kartReaction;
    if (objectReaction == OBJECT_REACTION_3) {
        onKartHit(kart);
    }
    return ret;
}

// =========================================================================
// 0x80757670: ObjBegomanSpike::updateCollision
// =========================================================================
void ObjBegomanSpike::updateCollision() {
    if (mCollision == 0) {
        return;
    }
    const nw4r::math::MTX34* mtxs = mModel->mCurScnMdl->getScnMdlSimple()->GetWorldMtxArray();
    nw4r::g3d::ResNode node = mModel->getResMdl().GetResNode(mCenterNodeId);
    checkNodeValid(node);
    u32 id = node.IsValid() ? node.ptr()->mtxID : 0;
    mCollision->transform((const EGG::Matrix34f&)mtxs[id], mScale, mVel);
}

// =========================================================================
// 0x80757764: ObjBegomanSpike::updateShadow
// =========================================================================
void ObjBegomanSpike::updateShadow() {
    if (mShadowModel == 0) {
        return;
    }
    const nw4r::math::MTX34* mtxs = mModel->mCurScnMdl->getScnMdlSimple()->GetWorldMtxArray();
    nw4r::g3d::ResNode node = mModel->getResMdl().GetResNode(mCenterNodeId);
    checkNodeValid(node);
    u32 id = node.IsValid() ? node.ptr()->mtxID : 0;
    EGG::Vector3f pos;
    ((const EGG::Matrix34f&)mtxs[id]).getBase(3, pos);
    pos.y = mPosition.y;
    mShadowModel->setPosition(pos);
}

// =========================================================================
// 0x807578D8: BegomanManager::BegomanManager
// =========================================================================
BegomanManager::BegomanManager()
    : ObjectCollidable("BegomanManager", lbl_802A4100, lbl_802A4148, EGG::Vector3f(1.0f, 1.0f, 1.0f), 0) {}

void BegomanManager::onStart() {}

// =========================================================================
// 0x80757950: BegomanManager::update
// =========================================================================
static inline ObjBegomanSpike* findActiveBegoman(u32 idx) {
    Object* obj = MapObjManager::spInstance->getManagedObject(idx);
    if (obj->getId() != 0x1a3) {
        return 0;
    }
    ObjBegomanSpike* bego = (ObjBegomanSpike*)obj;
    u32 state = bego->mState;
    if ((s32)state == 0) {
        return 0;
    }
    if ((s32)state == 0xb || (s32)state == 0xa) {
        return 0;
    }
    return bego;
}

void BegomanManager::update() {
    for (s32 i = 0; i < (s32)MapObjManager::spInstance->getManagedObjectCount(); i++) {
        ObjBegomanSpike* a = findActiveBegoman(i);
        if (a == 0) {
            continue;
        }
        EGG::Vector3f posA = a->mPosition;
        for (s32 j = i + 1; j < (s32)MapObjManager::spInstance->getManagedObjectCount(); j++) {
            ObjBegomanSpike* b = findActiveBegoman(j);
            if (b == 0) {
                continue;
            }
            EGG::Vector3f posB = b->mPosition;
            EGG::Vector3f diff = VEC3_sub(posA, posB);
            f32 dist = vec3Len(diff);
            if (dist < sCollideDist) {
                diff.y = 0.0f;
                diff.normalise();
                EGG::Vector3f push;
                EGG::Vector3f velA = a->getVel();
                EGG::Vector3f velB = b->getVel();
                f32 sumSpeed = vec3Len(velA) + vec3Len(velB);
                EGG::Vector3f scaled = Vec3_scale(diff, sumSpeed);
                v3_scale(&push, &scaled, sBounceRatio);
                if (vec3Len(push) < sMinBounceSpeed) {
                    push.normalise();
                    vec3ScaleSelf(push, sMinBounceSpeed);
                }
                EGG::Vector3f pushCopy = push;
                a->addVel(pushCopy);
                EGG::Vector3f negPush = VEC3_fromNeg(push);
                b->addVel(negPush);

                if (a->mState == 4 || a->mState == 5) {
                    a->mState = 4;
                    a->mModel->getAnmDirector()->playBlend(1, true, 0.0f, 1.0f);
                    a->mTurnBlend = 0.0f;
                    a->mRecoverTimer = 0x5a;
                    a->mSpeedMul = 1.0f;
                } else {
                    a->mModel->getAnmDirector()->playBlend(1, true, 0.0f, 1.0f);
                    a->mState = 8;
                }
                a->mSpeedMul = 1.5f;

                if (b->mState == 4 || b->mState == 5) {
                    b->mState = 4;
                    b->mModel->getAnmDirector()->playBlend(1, true, 0.0f, 1.0f);
                    b->mTurnBlend = 0.0f;
                    b->mRecoverTimer = 0x5a;
                    b->mSpeedMul = 1.0f;
                } else {
                    b->mModel->getAnmDirector()->playBlend(1, true, 0.0f, 1.0f);
                    b->mState = 8;
                }
                b->mSpeedMul = 1.5f;

                EGG::Vector3f corr = Vec3_scale(diff, sCollideDist - dist);
                b->setPosition(VEC3_sub(posB, corr));
                a->startNewSoundLimited(0x27d, 0.0f);
            }
        }
    }
}

// Prevent -inline auto from inlining these into BegomanManager::update (called above).
#pragma auto_inline off
// 0x80757db8: ObjBegomanSpike::getVel
EGG::Vector3f ObjBegomanSpike::getVel() {
    return mVel;
}

// 0x80757dd4: ObjBegomanSpike::addVel
void ObjBegomanSpike::addVel(const EGG::Vector3f& vel) {
    f32 x = mVel.x + vel.x;
    f32 y = mVel.y + vel.y;
    f32 z = mVel.z + vel.z;
    mVel.x = x;
    mVel.y = y;
    mVel.z = z;
}
#pragma auto_inline reset

// 0x80757e08: BegomanManager::getActiveBegoman
ObjBegomanSpike* BegomanManager::getActiveBegoman(u32 idx) {
    Object* obj = MapObjManager::spInstance->getManagedObject(idx);
    if (obj->getId() != 0x1A3) {
        return 0;
    }
    ObjBegomanSpike* bego = (ObjBegomanSpike*)obj;
    u32 state = bego->mState;
    if ((s32)state == 0) {
        return 0;
    }
    if ((s32)state == 0xB || (s32)state == 0xA) {
        return 0;
    }
    return bego;
}


// =========================================================================
// 0x80757E90: ObjBegomanManager::ObjBegomanManager
// =========================================================================
ObjBegomanManager::ObjBegomanManager(const System::MapdataGeoObj& geo)
    : ObjectCollidable(geo, "Begoman\x90\xb6\x90\xacMgr") {
    mNext = 0;
}

static inline void setBegoModeInline(ObjBegomanSpike* obj, s32 mode) {
    if (mode == 0) obj->mBehaviorMode = 0;
    else if (mode == 1) obj->mBehaviorMode = 1;
    else if (mode == 2) obj->mBehaviorMode = 2;
}

static inline void startBegoMgr(ObjBegomanManager* self, ObjBegomanSpike** units) {
    self->mState = 2;
    s32 i;
    ObjBegomanSpike** p = units;
    for (i = 0; i < self->mCount; i++) {
        ObjBegomanSpike* unit = p[i];
        if (unit->mState == 0) {
            unit->setVisible(true);
            unit->mState = 1;
            if (unit->mMuteSpawnSound == 0) {
                unit->startNewSoundLimited(0x282, 0.0f);
            }
        }
    }
    if (self->mGobj->getSetting(0) != 1) {
        RaceAmbience::spInstance->playSound(0x281);
    }
}

void ObjBegomanManager::onStart() {
    ObjBegomanSpike** p;
    ObjBegomanSpike** units = mUnits;
    s32 count = 0;
    p = units;
    s32 ids[3] = { mGobj->getSetting(2), mGobj->getSetting(4), mGobj->getSetting(6) };
    for (s32 i = 0; i < MapObjManager::spInstance->mAll.mCount; i++) {
        Object* obj = MapObjManager::spInstance->mAll.mObjects[i];
        if (obj->getId() == 0x1a3) {
            ObjBegomanSpike* bego = (ObjBegomanSpike*)obj;
            s16 objId = bego->mGobj->getData()->settings[0];
            for (s32 j = 0; j < 3; j++) {
                if (objId == ids[j]) {
                    *p = bego;
                    setBegoModeInline(bego, mGobj->getData()->settings[(u8)(j * 2 + 3)]);
                    if (mGobj->getSetting(0) == 1) (*p)->mMuteSpawnSound = 1;
                    else (*p)->mMuteSpawnSound = 0;
                    p++;
                    count++;
                }
            }
        }
    }
    mCount = count;
    s32 nextId = mGobj->getSetting(0) + 1;
    if (mGobj->getSetting(1) == 0) {
        mNext = 0;
    } else {
        for (s32 i = 0; i < MapObjManager::spInstance->mAll.mCount; i++) {
            Object* obj = MapObjManager::spInstance->mAll.mObjects[i];
            if (obj->getId() == 0x16 && nextId == obj->mGobj->getSetting(0)) {
                mNext = (ObjBegomanManager*)obj;
            }
        }
    }
    if (mGobj->getSetting(0) == 1) startBegoMgr(this, units);
    else mState = 0;
}

// 0x80758188: ObjBegomanManager::startCountdown
void ObjBegomanManager::startCountdown() {
    mState = 1;
    mTimer = sRespawnDelay;
}

static inline void activateIdleUnits(ObjBegomanManager* self) {
    ObjBegomanSpike* unit;
    s32 i;
    ObjBegomanSpike** p = self->mUnits;
    for (i = 0; i < self->mCount; i++) {
        unit = p[i];
        if (unit->mState == 0) {
            unit->setVisible(true);
            unit->mState = 1;
            if (unit->mMuteSpawnSound == 0) {
                unit->startNewSoundLimited(0x282, 0.0f);
            }
        }
    }
    if (self->mGobj->getSetting(0) != 1) {
        RaceAmbience::spInstance->playSound(0x281);
    }
}

// 0x807581a0: ObjBegomanManager::activateWave
void ObjBegomanManager::activateWave() {
    mState = 2;
    ObjBegomanSpike* unit;
    ObjBegomanSpike** p = mUnits;
    s32 i = 0;
    for (; i < mCount; p++, i++) {
        unit = *p;
        if (unit->mState == 0) {
            unit->setVisible(true);
            unit->mState = 1;
            if (unit->mMuteSpawnSound == 0) {
                unit->startNewSoundLimited(0x282, 0.0f);
            }
        }
    }
    if (mGobj->getSetting(0) != 1) {
        RaceAmbience::spInstance->playSound(0x281);
    }
}

void ObjBegomanManager::update() {
    switch (mState) {
    case 1:
        if (--mTimer == 0) {
            mState = 2;
            activateIdleUnits(this);
        }
        break;
    case 2:
        updateActive();
        break;
    }
}

static inline void activateIdleUnits2(ObjBegomanManager* self) {
    s32 i;
    ObjBegomanSpike** p = self->mUnits;
    for (i = 0; i < self->mCount; i++) {
        ObjBegomanSpike* unit = p[i];
        if (unit->mState == 0) {
            unit->setVisible(true);
            unit->mState = 1;
            if (unit->mMuteSpawnSound == 0) {
                unit->startNewSoundLimited(0x282, 0.0f);
            }
        }
    }
    if (self->mGobj->getSetting(0) != 1) {
        RaceAmbience::spInstance->playSound(0x281);
    }
}

// 0x80758368: ObjBegomanManager::updateCountdown
void ObjBegomanManager::updateCountdown() {
    if (--mTimer == 0) {
        mState = 2;
        activateIdleUnits2(this);
    }
}

static inline void startNextMgr(ObjBegomanManager* next) {
    next->mState = 1;
    next->mTimer = sRespawnDelay;
}

static inline void appendIfAlive(ObjBegomanManager* self, ObjBegomanSpike* unit) {
    if (unit->mState != 0xB) {
        ObjBegomanManager* dst = self->mNext;
        s32 slot = dst->mCount++;
        dst->mUnits[slot] = unit;
    }
}

// 0x80758444: ObjBegomanManager::updateActive
void ObjBegomanManager::updateActive() {
    ObjBegomanSpike** units = mUnits;
    s32 finished = 0;
    for (s32 i = 0; i < mCount; i++) {
        if (units[i]->mState == 0xB) {
            finished++;
        }
    }
    s16 target = mGobj->getData()->settings[1];
    if (target != 0 && finished == target) {
        startNextMgr(mNext);
        for (s32 i = 0; i < mCount; i++) {
            appendIfAlive(this, units[i]);
        }
        mState = 3;
    }
    if (target == 0 && finished == mCount - 1) {
        f32 hold = 12.0f;
        s32 one = 1;
        ObjBegomanSpike* unit;
        s32 i = 0;
        ObjBegomanSpike** it = units;
        while (i < mCount) {
            unit = *it;
            if (unit->mState != 0xB && unit->mBehaviorMode == 2) {
                unit->mBehaviorMode = one;
                unit->mModel->getAnmDirector()->playBlend(5, true, 0.0f, 1.0f);
                unit->mSpinSpeed = hold;
                unit->startRoam();
            }
            it++;
            i++;
        }
    }
}


void BegomanCallback::ExecCallbackB(nw4r::g3d::WorldMtxManip* manip, nw4r::g3d::ResMdl, nw4r::g3d::FuncObjCalcWorld*) {
    EGG::Matrix34f src;
    EGG::Matrix34f rot;
    EGG::Matrix34f out;
    f32 angle = mBegoman->mSpinAngle;
    manip->GetMtx(&src);
    rot.makeIdentity();
    f32 rad = 0.017453292f;
    rot.setAxisRotation(RKSystem_ey, angle * rad);
    src.multiplyTo(rot, out);
    manip->SetMtx(&out);
}


static inline void updateHandSlot(ObjBegomanSpike* body, s32 i, const nw4r::math::MTX34* mtx) {
    if (body->mState == 2 || body->mState == 3 || body->mState == 5) {
        EGG::Effect** slot = &body->mEffects[i];
        (*slot)->create();
        (*slot)->setMtx(mtx);
        (*slot)->calc();
    } else {
        body->mEffects[i]->fade();
    }
}

void BegomanCallback::ExecCallbackC(nw4r::math::MTX34* mtxs, nw4r::g3d::ResMdl, nw4r::g3d::FuncObjCalcWorld*) {
    if (mBegoman->fadeEffectsIfClipped()) {
        return;
    }
    u32* ids = mHandMtxId;
    for (s32 i = 0; i < 3; i++) {
        updateHandSlot(mBegoman, i, &mtxs[ids[i]]);
    }
    mBegoman->updateSparkEffectInline(&mtxs[mAllRootMtxId]);
    mBegoman->updateSparkAEffectInline(&mtxs[mAllRootMtxId]);
    mBegoman->updateTailEffectInline(&mtxs[mAllRootMtxId]);
    mBegoman->updateSpinEffectInline(&mtxs[mAllRootMtxId]);
}



// =========================================================================
// 0x80758984: ObjBegomanSpike::loadAnimations
// =========================================================================
// Needed so MWCC copies the u8 flags[8] initializer byte-by-byte (lbz/stb) instead of lwz/stw;
// must switch back off right after so end-of-TU .rodata/.data emission keeps 8-byte string alignment.
#pragma legacy_struct_alignment on
void ObjBegomanSpike::loadAnimations() { linkAllBegoman(this); }
#pragma legacy_struct_alignment off

inline EGG::Vector3f::~Vector3f() {}
