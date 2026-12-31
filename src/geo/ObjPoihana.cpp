#pragma legacy_struct_alignment off
#define EGG_VECTOR3F_DESTRUCTOR
#include <egg/math/eggVector.hpp>
#include "geo/obj/ObjectUtil.hpp"
#include "field/CourseModel.hpp"
#include "item/ItemObj.hpp"
#include "kart/KartObjectProxy.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"
#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>
#include <util/State.hpp>

using EGG::Matrix34f;
using EGG::Vector3f;

namespace Effects {
struct Mgr {
    u8 _00[0x68];
    void** mPlayerEffects; // 0x68
    static Mgr* sInstance;
};
} // namespace Effects

extern "C" bool EffectMgr_isEveryoneLookingForwards(Effects::Mgr*);

namespace EGG {
class Effect {
public:
    Effect(const char* name, int);
    virtual ~Effect();           // 0x08
    virtual void create();       // 0x0c
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void setPos(const Vector3f&); // 0x74
    virtual void vf78();
    virtual void vf7c();
    virtual void calc();         // 0x80
    u8 _04[0x78];
};
} // namespace EGG

namespace Enemy {
class AIControlBase;
}

extern "C" {
extern Vector3f VEC_INFINITY;
extern u32* const lbl_1_rodata_16FAC;
void fn_1_197330(void*);
Vector3f AI_calcLinearTransfo(const Vector3f&, const Vector3f&, f32);
s32 fn_1_237848(void*);
Vector3f Objects_poihanaBase_GetTranslation(void*);
Vector3f fn_1_236F70(void*);
void fn_1_237050(void*);
void fn_1_2370E0(void*, const Vector3f&, f32);
void fn_1_237130(void*, f32);
void fn_1_23717C(void*, f32);
void fn_1_237228(void*);
void fn_1_237324(void*);
}

namespace Util {
struct SequenceStorage {
    u8 storage[0x34];
};
template <class T> class StateSequencer;
template <> class StateSequencer<Enemy::AIControlBase> : public SequenceStorage {
public:
    virtual ~StateSequencer() {}
    virtual void calc();
    virtual void vf_0x10();
    virtual void vf_0x14();
    void setNextState(State<Enemy::AIControlBase>*);
};
} // namespace Util

struct TargetTracker {
    TargetTracker();
    virtual ~TargetTracker();
    virtual void reset();
    virtual void update(const Vector3f&, f32, f32);
    virtual bool tooFar(f32);
    Vector3f getTarget() __attribute__((never_inline)) { return target; }
    Vector3f target; // 0x04
    s32 mode;        // 0x10
    s32 count;       // 0x14
    s32 current;     // 0x18
    s32 candidate;   // 0x1c
    s32 selected;    // 0x20
    f32 distance;    // 0x24
};

struct KartTracker : TargetTracker {
    KartTracker();
    virtual ~KartTracker();
    virtual void reset();
    virtual void update(const Vector3f&, f32, f32);
    virtual bool tooFar(f32);
    bool near;
};

struct PoihanaBase : ObjectCollidable, Util::StateSequencer<Enemy::AIControlBase> {
    PoihanaBase(const System::MapdataGeoObj&, const char*);
    virtual ~PoihanaBase();
    virtual void onStart();
    virtual void update();
    virtual u32 getPropertiesBitfield();
    s32 mSubState;           // 0xE8
    KartTracker* mTracker;   // 0xEC
    Vector3f mUp;            // 0xF0
    Vector3f mForward;       // 0xFC
    Matrix34f mPose;         // 0x108
    Vector3f mAcceleration;  // 0x138
    Vector3f mVelocity;      // 0x144
    Vector3f mDrift;         // 0x150
    Vector3f mFloorNormal;   // 0x15C
    f32 mHeight;             // 0x168
    f32 mRadius;             // 0x16C
    bool mGrounded;          // 0x170

    Vector3f getDrift() __attribute__((never_inline)) { return mDrift; }
    Vector3f getAcceleration() __attribute__((never_inline)) { return mAcceleration; }
    void setAcceleration(const Vector3f& v) { mAcceleration = v; }
    void setVelocity(const Vector3f& v) { mVelocity = v; }
    void setDrift(const Vector3f& v) { mDrift = v; }
    void setRadius(f32 radius) { mRadius = radius; }
    void setHeight(f32 height) { mHeight = height; }
};

static f32 sGravity = -1.2f;
static f32 sRadiusNormal = 100.0f;
static f32 sRadiusTopple = 100.0f;
static f32 sHeightNormal = -160.0f;
static f32 sHeightTopple = 30.0f;
static f32 sWanderMaxDist = 2000.0f;
static f32 sWanderMinDist = 1000.0f;
static f32 sUpLerpIdle = 0.1f;
static f32 sUpLerpTopple = 0.15f;
static f32 sDirLerpIdle = 0.1f;
static f32 sDirLerpChase = 0.4f;
static f32 sWalkSpeed = 7.0f;
static f32 sChaseSpeedMult = 2.7f;
static f32 sWanderArriveDist = 200.0f;
static s16 sChaseCooldownMax = 240;
static s16 sChaseCooldownMin = 30;
static f32 sTrackRange = 7000.0f;
static f32 sTrackFactor = 0.7f;
static f32 sDriftLerpIdle = 0.05f;
static f32 sDriftLerpChase = 1.0f;
static s16 sChaseStartDelay = 18;
static s16 sCatapultNoMoveFrames = 50;
static s16 sToppleRecoverWait = 180;
static s16 sToppleUpDelay = 10;
static s16 sToppleResizeDelay = 20;
static s16 sToppleWalkAnimFrame = 25;
static s16 sToppleEndFrame = 40;
static f32 sToppleHorizSpeed = 10.0f;
static f32 sToppleUpSpeed = 35.0f;
static f32 sRecoverHopSpeed = 15.0f;
static f32 sToppleRotSpeeds[5] = { 0.15f, 0.21f, 0.21f, 0.21f, 0.21f };
static f32 sRecoverAnimRate = 3.0f;
static f32 sRecoverGravity = -0.6f;
static f32 sNoBuryRotSpeed = 0.2f;
static f32 sNoBuryRecoverLerp = 0.2f;
static s16 sNoBuryRecoverFrames = 30;

static inline bool isSmallVec(const Vector3f& v) {
    return (v.x * v.x + v.y * v.y + v.z * v.z) <= FLT_EPSILON;
}
static inline bool isSmallVecZFirst(const Vector3f& v) {
    return (v.z * v.z + (v.x * v.x + v.y * v.y)) <= FLT_EPSILON;
}
static inline bool isBeyondRadius(f32& dist, f32 radius) {
    if (dist > radius) {
        dist = radius;
        return true;
    }
    return false;
}

class ObjPoihana : public PoihanaBase {
public:
    explicit ObjPoihana(const System::MapdataGeoObj& gobj);
    virtual ~ObjPoihana();
    virtual void onStart();
    virtual void update();
    virtual void loadAnimations();
    virtual KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                     ObjectReaction objectReaction, Vector3f& push);
    virtual ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction,
                                         ObjectReaction objectReaction, Vector3f& itemSpeed);

    f32 nextRandom(s32 mult);
    void updateWander(s32* substate);
    void setDirectionToTarget(const Vector3f& target);
    void turnTowardDir(f32 factor);
    void lerpDrift(f32 factor);
    bool isBeyondHomeRadius();

    virtual void onStartIdle();
    virtual void updateIdle();
    virtual void onStartChase();
    virtual void updateChase();
    virtual void onStartCatapult();
    virtual void updateCatapult();
    virtual void onEndCatapult();
    virtual void onStartCatapultNoMove();
    virtual void updateCatapultNoMove();
    virtual void onEndCatapultNoMove();
    virtual void topple();
    virtual void onStartToppleNormal();
    virtual void onStartToppleInverted();
    virtual void updateTopple();
    virtual void onEndTopple();
    virtual void onStartToppleNoBury();
    virtual void updateToppleNoBury();
    virtual void onEndToppleNoBury();

private:
    Util::State<ObjPoihana> mStateIdle;           // 0x174
    Util::State<ObjPoihana> mStateIdleNoMove;     // 0x1A0
    Util::State<ObjPoihana> mStateChase;          // 0x1CC
    Util::State<ObjPoihana> mStateCatapult;       // 0x1F8
    Util::State<ObjPoihana> mStateCatapultNoMove; // 0x224
    Util::State<ObjPoihana> mStateToppleNormal;   // 0x250
    Util::State<ObjPoihana> mStateToppleInverted; // 0x27C
    Util::State<ObjPoihana> mStateToppleNoBury;   // 0x2A8
    Vector3f mWanderTarget;                       // 0x2D4
    Vector3f mDir;                                // 0x2E0
    Vector3f mHome;                               // 0x2EC
    Vector3f mTargetVel;                          // 0x2F8
    Vector3f mKnock;                              // 0x304
    Vector3f mHitPos;                             // 0x310
    Vector3f mKartHitPos;                         // 0x31C
    Vector3f mAxis;                               // 0x328
    f32 mHomeRadius;                              // 0x334
    s32 mLastTarget;                              // 0x338
    s32 mTimer;                                   // 0x33C
    s32 mTimerNoMove;                             // 0x340
    s32 mToppleCount;                             // 0x344
    bool mCatapultTriggered;                      // 0x348
    bool mToppleTriggered;                        // 0x349
    bool mIsToppled;                              // 0x34A
    bool mNoMoveMode;                             // 0x34B
    s32 mNoBurySubState;                          // 0x34C
    f32 mNoBuryVelY;                              // 0x350
    f32 mNoBuryOffY;                              // 0x354
    Vector3f mNoBuryForward;                      // 0x358
    Vector3f mNoBuryUp;                           // 0x364
    EGG::Effect* mEffect;                         // 0x370
};

namespace Field {

// Probably an inline function of a header: the constants of the file start with a zero that nothing reads.
// The link drops this copy. The zero and the 1.0f in the constructor only give the constants their original order.
__declspec(weak) EGG::Vector3f getColumn(const EGG::Matrix34f& mtx, int column) {
  0.0f;
  f32 x = mtx.mtx[0][column];
  f32 y = mtx.mtx[1][column];
  f32 z = mtx.mtx[2][column];
  return EGG::Vector3f(x, y, z);
}

} // namespace Field

// 0x8074816c (0x710B)
ObjPoihana::ObjPoihana(const System::MapdataGeoObj& gobj)
    : PoihanaBase(gobj, "\x83\x7C\x83\x43\x83\x6E\x83\x69")
{
    1.0f; // see getColumn
    mHomeRadius = 4000.0f;
    mLastTarget = -1;
    mNoMoveMode = false;
    mTracker = new KartTracker();
    mStateIdle.setFunctions(this, &ObjPoihana::onStartIdle, &ObjPoihana::updateIdle, 0);
    mStateIdleNoMove.setFunctions(this, 0, &ObjPoihana::updateIdle, 0);
    mStateChase.setFunctions(this, &ObjPoihana::onStartChase, &ObjPoihana::updateChase, 0);
    mStateCatapult.setFunctions(this, &ObjPoihana::onStartCatapult, &ObjPoihana::updateCatapult, &ObjPoihana::onEndCatapult);
    mStateCatapultNoMove.setFunctions(this, &ObjPoihana::onStartCatapultNoMove, &ObjPoihana::updateCatapultNoMove, &ObjPoihana::onEndCatapultNoMove);
    mStateToppleNormal.setFunctions(this, &ObjPoihana::onStartToppleNormal, &ObjPoihana::updateTopple, &ObjPoihana::onEndTopple);
    mStateToppleInverted.setFunctions(this, &ObjPoihana::onStartToppleInverted, &ObjPoihana::updateTopple, &ObjPoihana::onEndTopple);
    mStateToppleNoBury.setFunctions(this, &ObjPoihana::onStartToppleNoBury, &ObjPoihana::updateToppleNoBury, &ObjPoihana::onEndToppleNoBury);
    mEffect = new EGG::Effect("rk_poihanaExclm", 0);
}

// 0x807488bc (0x9CB)
ObjPoihana::~ObjPoihana() {
    delete mTracker;
    mTracker = 0;
}

static inline void playAnm(Object* obj, u16 id, f32 frame, f32 rate) {
    obj->mModel->getAnmDirector()->play(id, frame, rate);
}

// 0x80748958 (0x218B)
void ObjPoihana::onStart() {
    PoihanaBase::onStart();
    mTracker->reset();
    playAnm(this, 0, (f32)mGobj->getSetting(0), 0.0f);
    playAnm(this, 1, 0.0f, 1.0f);
    s16 radiusParam = mGobj->getSetting(1);
    if (radiusParam > 0) {
        mHomeRadius = (f32)radiusParam;
    }
    mHome = Objects_poihanaBase_GetTranslation(this);
    mDir.set(0.0f, 0.0f, 1.0f);
    mTargetVel.setZero();
    mKnock.setZero();
    mHitPos.setZero();
    mKartHitPos.setZero();
    mAxis.set(0.0f, 0.0f, 1.0f);
    mAcceleration = Vector3f(0.0f, sGravity, 0.0f);
    setRadius(sRadiusNormal);
    setHeight(sHeightNormal);
    mCatapultTriggered = false;
    mToppleTriggered = false;
    mIsToppled = false;
    mLastTarget = -1;
    mTimer = 0;
    mTimerNoMove = 0;
    mToppleCount = 0;
    mNoBurySubState = 0;
    mNoBuryVelY = 0.0f;
    mNoBuryOffY = 0.0f;
    mNoBuryForward.setZero();
    mNoBuryUp.setZero();
    MapObjManager* mgr = MapObjManager::spInstance;
    if (mgr->mIsTimeTrial || mgr->mIsOnline) {
        mNoMoveMode = true;
    } else {
        mNoMoveMode = false;
    }
    linkSound(0);
    setNextState((Util::State<Enemy::AIControlBase>*)&mStateIdle);
}

// 0x80748b70 (0x64B)
void ObjPoihana::update() {
    Vector3f pos = Objects_poihanaBase_GetTranslation(this);
    mTracker->update(pos, sTrackRange, sTrackFactor);
    PoihanaBase::update();
}

static inline f32 randomFromPosition(const Vector3f& pos, s32 mult) {
    f32 mag = __fabsf(pos.x + pos.z);
    s32 a = (s32)(0.1f * mag) % 100;
    s32 b = (s32)(100.0f * mag) % 100;
    return 0.01f * (f32)((mult * (a + b)) % 100);
}

// 0x80748bd4 (0x118B)
f32 ObjPoihana::nextRandom(s32 mult) {
    if (mNoMoveMode) {
        return randomFromPosition(Objects_poihanaBase_GetTranslation(this), mult);
    }
    return System::RaceManager::spInstance->random1->nextF32();
}

#pragma legacy_struct_alignment on
// 0x80748cec (0xACB)
void ObjPoihana::loadAnimations() {
    static const char sBodyColor[12] = "body_color";
    static const char sWalk[8] = "walk";
    static const char sOverturn[12] = "overturn";
    static const char sThrow[12] = "throw";
    const char* names[4] __attribute__((aligned(8))) = { sBodyColor, sWalk, sOverturn, sThrow };
    AnmType types[4] __attribute__((aligned(8))) = { (AnmType)3, (AnmType)0, (AnmType)0, (AnmType)0 };
    u8 flags[4] = { 0, 1, 1, 1 };
    linkAnimations(names, types, 4, flags);
}
#pragma legacy_struct_alignment off

// 0x80748d98 (0x5E0B)
void ObjPoihana::updateWander(s32* substate) {
    f32 dist = 0.0f;
    switch (*substate) {
    case 0: {
        Vector3f dir;
        f32 rx = nextRandom(1);
        f32 rz = nextRandom(7);
        dir.z = rz - 0.5f;
        dir.y = 0.0f;
        dir.x = rx - 0.5f;
        dir.normalise2();
        f32 scale = sWanderMinDist + (sWanderMaxDist - sWanderMinDist) * nextRandom(3);
        dir *= scale;
        mWanderTarget = Vec3_add(mHome, dir);
        setDirectionToTarget(mWanderTarget);
        (*substate)++;
        // fall through
    }
    case 1: {
        Vector3f move;
        move = VEC3_sub(mWanderTarget, Objects_poihanaBase_GetTranslation(this));
        move.y = 0.0f;
        if (!isSmallVecZFirst(move)) {
            dist = move.normalise();
        }
        move *= sWalkSpeed;
        mTargetVel = move;
        if (dist < sWanderArriveDist) {
            *substate = 0;
        }
        break;
    }
    }
    fn_1_23717C(this, sUpLerpIdle);
    turnTowardDir(sDirLerpIdle);
    lerpDrift(sDriftLerpIdle);
}

// 0x80749378 (0x18CB)
KartReaction ObjPoihana::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                     ObjectReaction objectReaction, Vector3f& push) {
    switch (objectReaction) {
    case OBJECT_REACTION_4:
    case OBJECT_REACTION_6:
        if (mIsToppled || mToppleTriggered) {
            kartReaction = KART_REACTION_WALL_ALL_SPEED;
        } else if (!kart->isGhost() || System::RaceConfig::spInstance->isTimeAttackReplay()) {
            if (!mCatapultTriggered) {
                mCatapultTriggered = true;
                mKartHitPos = kart->getPos();
                fn_1_197330(Effects::Mgr::sInstance->mPlayerEffects[kart->getPlayerIdx()]);
            }
        }
        break;
    case OBJECT_REACTION_3:
    case OBJECT_REACTION_5:
        if (!mToppleTriggered) {
            mToppleTriggered = true;
            mKnock = VEC3_sub(Objects_poihanaBase_GetTranslation(this), kart->getPos());
            mHitPos = kart->getPos();
            fn_1_800C4(kart, false);
            startSound(0x262);
        }
        break;
    }
    return kartReaction;
}

// 0x80749504 (0x10CB)
ItemReaction ObjPoihana::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction,
                                         ObjectReaction objectReaction, Vector3f& itemSpeed) {
    if (objectReaction == OBJECT_REACTION_3 || objectReaction == OBJECT_REACTION_5) {
        if (!mToppleTriggered) {
            mToppleTriggered = true;
            if (item != 0) {
                mKnock = item->mSpeed;
                mHitPos = item->mPos;
            } else {
                mKnock.set(0.0f, 1.0f, 0.0f);
                Vector3f pos = Objects_poihanaBase_GetTranslation(this);
                Vector3f offset = Vec3_scale(mForward, 100.0f);
                mHitPos = Vec3_add(pos, offset);
            }
            startSound(0x262);
        }
    }
    return itemReaction;
}

// 0x80749610 (0xB4B)
void ObjPoihana::setDirectionToTarget(const Vector3f& target) {
    Vector3f diff = VEC3_sub(target, Objects_poihanaBase_GetTranslation(this));
    diff.y = 0.0f;
    if (!isSmallVecZFirst(diff)) {
        diff.normalise2();
        mDir = diff;
    }
}

// 0x807496c4 (0xD0B)
void ObjPoihana::turnTowardDir(f32 factor) {
    Vector3f axis;
    axis.x = mPose.mtx[0][2];
    axis.y = mPose.mtx[1][2];
    axis.z = mPose.mtx[2][2];
    Vector3f out = AI_calcLinearTransfo(axis, mDir, factor);
    if (isSmallVec(out)) {
        out.set(0.0f, 0.0f, 1.0f);
    } else {
        out.normalise2();
    }
    mForward = out;
}

// 0x80749794 (0x74B)
void ObjPoihana::lerpDrift(f32 factor) {
    Vector3f out = AI_calcLinearTransfo(getDrift(), mTargetVel, factor);
    mDrift = out;
}

// 0x80749824 (0x88B)
bool ObjPoihana::isBeyondHomeRadius() {
    Vector3f diff = VEC3_sub(Objects_poihanaBase_GetTranslation(this), mHome);
    diff.y = 0.0f;
    f32 dist = EGG::Math<f32>::sqrt(diff.z * diff.z + (diff.x * diff.x + diff.y * diff.y));
    return isBeyondRadius(dist, mHomeRadius);
}

// 0x807498ac (0x78B)
void ObjPoihana::onStartIdle() {
    mSubState = 0;
    mTimer = 0;
    mModel->getAnmDirector()->playBlend(1, true, 0.0f, 1.0f);
    fn_1_237130(this, 1.0f);
    mTracker->mode = 1;
}

// 0x80749924 (0x1C4B)
void ObjPoihana::updateIdle() {
    updateWander(&mSubState);
    fn_1_237324(this);
    fn_1_237228(this);
    fn_1_237050(this);
    if (mNoMoveMode) {
        if (mToppleTriggered) {
            setNextState((Util::State<Enemy::AIControlBase>*)&mStateToppleNoBury);
            return;
        }
        if (mCatapultTriggered) {
            setNextState((Util::State<Enemy::AIControlBase>*)&mStateCatapultNoMove);
        }
        return;
    }
    if (mToppleTriggered) {
        setNextState((Util::State<Enemy::AIControlBase>*)&mStateToppleNormal);
        return;
    }
    if (mCatapultTriggered) {
        setNextState((Util::State<Enemy::AIControlBase>*)&mStateCatapult);
        return;
    }
    s32 target = fn_1_237848(mTracker);
    s32 timer = mTimer + 1;
    mTimer = timer;
    s32 maxTimer = sChaseCooldownMax;
    if (timer > maxTimer) {
        timer = maxTimer;
    } else if (timer < 0) {
        timer = 0;
    }
    mTimer = timer;
    if (target < 0) return;
    if (timer < sChaseCooldownMin) return;
    if (timer < maxTimer && mLastTarget == target) return;
    if (isBeyondHomeRadius()) return;
    mLastTarget = target;
    mTracker->mode = 2;
    mTracker->selected = target;
    setNextState((Util::State<Enemy::AIControlBase>*)&mStateChase);
}

// 0x80749ae8 (0x18B)
void ObjPoihana::onStartChase() {
    mSubState = 0;
    mTimer = 0;
    fn_1_237130(this, 0.0f);
}

// 0x80749b00 (0x454B)
void ObjPoihana::updateChase() {
    Vector3f moveVec = VEC3_sub(mTracker->getTarget(), Objects_poihanaBase_GetTranslation(this));
    moveVec.y = 0.0f;
    moveVec.normalise2();

    setDirectionToTarget(mTracker->getTarget());

    bool skipFx = false;
    ClipInfo* clip = getClipInfo();
    if (clip->isClipped()) {
        if (EffectMgr_isEveryoneLookingForwards(Effects::Mgr::sInstance)) {
            skipFx = true;
        }
    }

    s32 substate = mSubState;
    s32 timer = mTimer + 1;
    mTimer = timer;
    switch (substate) {
    case 0:
        moveVec.setZero();
        if (timer > sChaseStartDelay) {
            fn_1_237130(this, sChaseSpeedMult);
            mSubState++;
        }
        if (!skipFx) {
            mEffect->create();
            mEffect->setPos(mPosition);
            mEffect->calc();
        }
        startNewSoundLimited(0x25F, 0.0f);
        break;
    case 1:
        if (!skipFx) {
            mEffect->setPos(mPosition);
            mEffect->calc();
        }
        moveVec *= sWalkSpeed * sChaseSpeedMult;
        break;
    }

    mTargetVel = moveVec;
    fn_1_23717C(this, sUpLerpIdle);
    turnTowardDir(sDirLerpChase);
    lerpDrift(sDriftLerpChase);

    fn_1_237324(this);
    fn_1_237228(this);
    fn_1_237050(this);
    if (mToppleTriggered) {
        setNextState((Util::State<Enemy::AIControlBase>*)&mStateToppleNormal);
        return;
    }
    if (mCatapultTriggered) {
        setNextState((Util::State<Enemy::AIControlBase>*)&mStateCatapult);
        return;
    }
    if (isBeyondHomeRadius() || mTracker->tooFar(sTrackRange)) {
        setNextState((Util::State<Enemy::AIControlBase>*)&mStateIdle);
    }
}

// 0x80749f70 (0x194B)
void ObjPoihana::onStartCatapult() {
    mModel->getAnmDirector()->play(3, 0.0f, 1.0f);
    Vector3f zero(0.0f, 0.0f, 0.0f);
    setDrift(zero);
    mTargetVel = zero;
    setDirectionToTarget(mKartHitPos);
    turnTowardDir(1.0f);
    mTimer = 0;
}

// 0x8074a104 (0x7CB)
void ObjPoihana::updateCatapult() {
    mTimer++;
    fn_1_237324(this);
    fn_1_237228(this);
    fn_1_237050(this);
    if (mToppleTriggered) {
        setNextState((Util::State<Enemy::AIControlBase>*)&mStateToppleNormal);
    } else if (mTimer > 0x50) {
        setNextState((Util::State<Enemy::AIControlBase>*)&mStateIdle);
    }
}

// 0x8074a180 (0xCB)
void ObjPoihana::onEndCatapult() {
    mCatapultTriggered = false;
}

// 0x8074a18c (0x50B)
void ObjPoihana::onStartCatapultNoMove() {
    mModel->getAnmDirector()->play(3, 0.0f, 1.0f);
    mTimerNoMove = 0;
}

// 0x8074a1dc (0xB0B)
void ObjPoihana::updateCatapultNoMove() {
    updateWander(&mSubState);
    fn_1_237324(this);
    fn_1_237228(this);
    fn_1_237050(this);
    bool topple = mToppleTriggered;
    s32 t = mTimerNoMove + 1;
    mTimerNoMove = t;
    if (topple) {
        setNextState((Util::State<Enemy::AIControlBase>*)&mStateToppleNoBury);
    } else if (t > sCatapultNoMoveFrames) {
        mModel->getAnmDirector()->playBlend(1, true, 0.0f, 1.0f);
        setNextState((Util::State<Enemy::AIControlBase>*)&mStateIdleNoMove);
    }
}

// 0x8074a28c (0xCB)
void ObjPoihana::onEndCatapultNoMove() {
    mCatapultTriggered = false;
}

// 0x8074a298 (0x20CB)
void ObjPoihana::topple() {
    mIsToppled = true;
    mModel->getAnmDirector()->play(2, 0.0f, 1.0f);
    mSubState = 0;
    mTimer = 0;
    Vector3f knock = mKnock;
    knock.y = 0.0f;
    knock.normalise2();
    f32 hspd = sToppleHorizSpeed;
    knock.x *= hspd;
    knock.z *= hspd;
    knock.y = sToppleUpSpeed;
    mVelocity = knock;
    mDrift = lbl_802A4100;
    Vector3f up(0.0f, 1.0f, 0.0f);
    Vector3f diff = VEC3_sub(Objects_poihanaBase_GetTranslation(this), mHitPos);
    mAxis = VEC3_fromCross(up, diff);
    mAxis.normalise2();
    if (isSmallVec(mAxis)) {
        mAxis.set(0.0f, 0.0f, 1.0f);
    }
    {
        s32 objId = getId();
        System::RaceConfig* config = System::RaceConfig::spInstance;
        MissionRaceView* rm = (MissionRaceView*)System::RaceManager::spInstance;
        if (config->mRaceScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
            (s32)*(const u16*)((const u8*)config + 0xb9e) == 5) {
            MissionModeView* mode = rm->mMode;
            if (objId < 1 || mode->countsHit((u16)objId)) {
                mode->mHits++;
            }
        }
    }
}

// 0x8074a4a4 (0x18B)
void ObjPoihana::onStartToppleNormal() {
    mToppleCount = 0;
    topple();
}

// 0x8074a4bc (0x1CB)
void ObjPoihana::onStartToppleInverted() {
    mToppleCount++;
    topple();
}

// 0x8074a4d8 (0x248B)
void ObjPoihana::updateTopple() {
    s32 sub = mSubState;
    s32 timer = ++mTimer;
    switch (sub) {
    case 0: {
        s32 idx = mToppleCount;
        if (idx > 3) idx = 3;
        else if (idx < 0) idx = 0;
        fn_1_2370E0(this, mAxis, sToppleRotSpeeds[idx]);
        if (mTimer > 5) {
            mRadius = sRadiusTopple;
            mHeight = sHeightTopple;
            if (mGrounded) {
                mToppleTriggered = false;
                mSubState++;
            }
        }
        break;
    }
    case 1: {
        if (timer > sToppleRecoverWait) {
            Vector3f vel;
            Vector3f acc;
            acc.set(0.0f, sRecoverGravity, 0.0f);
            setAcceleration(acc);
            vel.set(0.0f, sRecoverHopSpeed, 0.0f);
            setVelocity(vel);
            fn_1_237130(this, sRecoverAnimRate);
            mTimer = 0;
            mSubState++;
        }
        if (mToppleTriggered) {
            setNextState((Util::State<Enemy::AIControlBase>*)&mStateToppleInverted);
        }
        break;
    }
    case 2: {
        if (timer > sToppleUpDelay) {
            fn_1_23717C(this, sUpLerpTopple);
        }
        if (mTimer > sToppleResizeDelay) {
            mRadius = sRadiusNormal;
            mHeight = sHeightNormal;
        }
        if (mTimer == sToppleWalkAnimFrame) {
            mModel->getAnmDirector()->playBlend(1, true, 0.0f, 1.0f);
            fn_1_237130(this, 0.0f);
        }
        if (mTimer > sToppleEndFrame) {
            setNextState((Util::State<Enemy::AIControlBase>*)&mStateIdle);
        }
        if (mToppleTriggered) {
            if (mTimer > sToppleResizeDelay) {
                setNextState((Util::State<Enemy::AIControlBase>*)&mStateToppleNormal);
            } else {
                setNextState((Util::State<Enemy::AIControlBase>*)&mStateToppleInverted);
            }
        }
        break;
    }
    }
    fn_1_237324(this);
    fn_1_237228(this);
    fn_1_237050(this);
}

// 0x8074a720 (0x3CB)
void ObjPoihana::onEndTopple() {
    mIsToppled = false;
    setAcceleration(Vector3f(0.0f, sGravity, 0.0f));
}

// 0x8074a75c (0x150B)
void ObjPoihana::onStartToppleNoBury() {
    mIsToppled = true;
    mModel->getAnmDirector()->play(2, 0.0f, 1.0f);
    mNoBurySubState = 0;
    mTimerNoMove = 0;
    mNoBuryVelY = sToppleUpSpeed;
    mNoBuryOffY = 0.0f;
    mNoBuryForward = mForward;
    mNoBuryUp = mUp;
    Vector3f up(0.0f, 1.0f, 0.0f);
    Vector3f delta = VEC3_sub(Objects_poihanaBase_GetTranslation(this), mHitPos);
    mAxis = VEC3_fromCross(up, delta);
    mAxis.normalise2();
    if (isSmallVec(mAxis)) {
        mAxis.set(0.0f, 0.0f, 1.0f);
    }
}

// 0x8074a8ac (0x490B)
void ObjPoihana::updateToppleNoBury() {
    updateWander(&mSubState);
    fn_1_237324(this);
    fn_1_237228(this);
    mTimerNoMove++;
    Vector3f pos = Objects_poihanaBase_GetTranslation(this);
    Vector3f spherePos = fn_1_236F70(this);
    switch (mNoBurySubState) {
    case 0: {
        EGG::Matrix34f_aligned8 rot;
        rot.setAxisRotation(mAxis, sNoBuryRotSpeed);
        PSMTXMultVec(rot.mtx, (Vec*)&mNoBuryForward, (Vec*)&mNoBuryForward);
        PSMTXMultVec(rot.mtx, (Vec*)&mNoBuryUp, (Vec*)&mNoBuryUp);
        Vector3f acc = getAcceleration();
        mNoBuryVelY += acc.y;
        mNoBuryOffY += mNoBuryVelY;
        pos.y += mNoBuryOffY;
        spherePos.y += mNoBuryOffY;
        Field::ColInfo info;
        if (Field::CourseModel::spInstance->checkSphereFull(
                spherePos, VEC_INFINITY, 0x64ebdfff, &info, lbl_1_rodata_16FAC, mRadius, 0)) {
            pos.x += info.tangentOff.x;
            pos.y += info.tangentOff.y;
            pos.z += info.tangentOff.z;
            mTimerNoMove = 0;
            mNoBurySubState++;
            mModel->getAnmDirector()->playBlend(1, true, 0.0f, 1.0f);
            mToppleTriggered = false;
        }
        break;
    }
    case 1: {
        mNoBuryUp = AI_calcLinearTransfo(mNoBuryUp, mUp, sNoBuryRecoverLerp);
        if (isSmallVec(mNoBuryUp)) {
            mNoBuryUp.setUp();
        } else {
            mNoBuryUp.normalise2();
        }
        mNoBuryForward = AI_calcLinearTransfo(mNoBuryForward, mForward, sNoBuryRecoverLerp);
        if (isSmallVec(mNoBuryForward)) {
            mNoBuryForward.setUp();
        } else {
            mNoBuryForward.normalise2();
        }
        if (mToppleTriggered) {
            setNextState((Util::State<Enemy::AIControlBase>*)&mStateToppleNoBury);
        } else if (mTimerNoMove > sNoBuryRecoverFrames) {
            mNoBuryUp = mUp;
            mNoBuryForward = mForward;
            setNextState((Util::State<Enemy::AIControlBase>*)&mStateIdleNoMove);
        }
        break;
    }
    }
    Vector3f right = VEC3_fromCross(mNoBuryUp, mNoBuryForward);
    right.normalise2();
    if (isSmallVec(right)) {
        right.set(1.0f, 0.0f, 0.0f);
    }
    Vector3f fwd = VEC3_fromCross(right, mNoBuryUp);
    fwd.normalise2();
    EGG::Matrix34f_aligned8 mtx;
    mtx.setBase(0, right);
    mtx.setBase(1, mNoBuryUp);
    mtx.setBase(2, fwd);
    mtx.setBase(3, pos);
    setTransformAndPosition(mtx);
}

// 0x8074ad58 (0xCB)
void ObjPoihana::onEndToppleNoBury() {
    mIsToppled = false;
}

inline EGG::Vector3f::~Vector3f() {}
