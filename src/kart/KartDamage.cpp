// Adapted with reference to Kinoko (https://github.com/vabold/Kinoko, MIT License)
// source/game/kart/KartAction.{hh,cc} and Pulsar (https://github.com/MelgMKW/Pulsar, MIT License)
// GameSource/MarioKartWii/Kart/KartDamage.hpp

#define EGG_VECTOR3F_DESTRUCTOR

#include <rk_types.h>
#include <decomp.h>

#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggQuat.hpp>
#include <egg/math/eggVector.hpp>
#include <nw4r/math/mathTriangular.hpp>
#include <rvl/mtx/mtx.h>

#include <effect/Items.hpp>
#include <item/ItemManager.hpp>
#include <kart/KartCollide.hpp>
#include <kart/KartDynamics.hpp>
#include <kart/KartMove.hpp>
#include <kart/KartObjectManager.hpp>
#include <kart/KartObjectProxy.hpp>
#include <kart/KartPhysics.hpp>
#include <kart/KartState.hpp>
#include <kart/RKGeom.hpp>
#include <sound/ObjectActor.hpp>
#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>

namespace {

struct ActionParams {
    f32 startSpeedMult; // +0x00
    f32 calcSpeedMult;  // +0x04
    s16 priority;       // +0x08
    u16 pad;
};

struct RotationParams {
    f32 initRotSpeed;      // +0x00
    f32 minRotSpeed;       // +0x04
    f32 minDecayRate;      // +0x08
    f32 decayRateDelta;    // +0x0C
    f32 slowdownThreshold; // +0x10
    f32 finalAngle;        // +0x14
};

struct FloatConst {
    f32 val;
};

struct PtmfRaw {
    s32 thisDelta;
    s32 vtableOffset;
    void* fn;
};

static inline void clampMin(f32 minVal, f32& val) {
    if (minVal > val) {
        val = minVal;
    }
}

static inline bool decPowDuration(s16& val) {
    s16& ref = val;
    ref--;
    if (ref < 0) {
        ref = 0;
        return true;
    }
    return false;
}

static inline f32 absF32(f32 x) {
    return __fabsf(x);
}

static inline void setCross(EGG::Vector3f& dst, const EGG::Vector3f& a, const EGG::Vector3f& b) {
    dst.set(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

static inline s16 getKartMovePowDodgeTimer(const Kart::KartMove* move) {
    return *reinterpret_cast<const s16*>(reinterpret_cast<const u8*>(move) + 0x152);
}

} // namespace

class KartDamage : public Kart::KartObjectProxy {
public:
    virtual ~KartDamage() = 0;                                         // +0x08
    virtual bool setDamage(s32, u32, bool, s32*, u32, u32) = 0;        // +0x0C
    virtual bool vf10() = 0;                                           // +0x10
    virtual void vf14() = 0;                                           // +0x14
    virtual void calcSideFromHitDepth() = 0;                           // +0x18
    virtual void calcSideFromHitDepthAndTranslation() = 0;             // +0x1C

    EGG::Vector3f mLaunchDir;               // +0x10
    s32 mCurrentAction;                     // +0x1C
    u32 mSpinType;                          // +0x20
    f32 mRotationSide;                      // +0x24
    f32 mUnk28;                             // +0x28
    f32 mLandingRotAngle;                   // +0x2C
    EGG::Vector3f mHitDepth;                // +0x30
    EGG::Vector3f mRotAxis;                 // +0x3C
    EGG::Vector3f mVelocity;                // +0x48
    f32 mPitchRotVel;                       // +0x54
    f32 mPitch;                             // +0x58
    f32 mPitchTraveled;                     // +0x5C
    EGG::Vector3f mWobbleAxis0;             // +0x60
    EGG::Vector3f mWobbleAxis1;             // +0x6C
    s32 mGroundStartLaunchTimer;            // +0x78
    f32 mWobbleSin;                         // +0x7C
    f32 mWobblePhase;                       // +0x80
    f32 mWobbleAccum;                       // +0x84
    f32 mStartPosY2;                        // +0x88
    void (KartDamage::*mOnStart)(u32);      // +0x8C
    bool (KartDamage::*mOnCalc)();          // +0x98
    void (KartDamage::*mOnEnd)(bool);       // +0xA4
    EGG::Quatf mRotation;                   // +0xB0
    const ActionParams* mActionParams;      // +0xC0
    u32 mFrame;                             // +0xC4
    u32 mCrushActionDuration;               // +0xC8
    u16 mFlags;                             // +0xCC
    u16 _CE;                                // +0xCE
    f32 mRotAngle;                          // +0xD0
    f32 mRotAngVel;                         // +0xD4
    f32 mDecayRate;                         // +0xD8
    f32 mDecayRateDelta;                    // +0xDC
    f32 mFinalRotAngle;                     // +0xE0
    const RotationParams* mRotationParams;  // +0xE4
    EGG::Vector3f mUp;                      // +0xE8
    s16 mFlipBounceFrames;                  // +0xF4
    s16 mPriority;                          // +0xF6
    bool mAffectedByPOW;                    // +0xF8
    u8 _F9[3];
    f32 mStartPosY;                         // +0xFC

    inline void setFlag(u16 mask, bool on) {
        if (on) {
            mFlags |= mask;
        } else {
            mFlags &= ~mask;
        }
    }
};
static_assert(sizeof(KartDamage) == 0x100);

static const FloatConst sZero = { 0.0f };
static const FloatConst sOne = { 1.0f };

static const RotationParams sRotationParams[5] = {
    { 10.0f, 1.5f, 0.9f, 0.005f,  0.6f, 360.0f  },
    { 11.0f, 1.5f, 0.9f, 0.0028f, 0.7f, 720.0f  },
    { 11.0f, 1.5f, 0.9f, 0.0028f, 0.8f, 1080.0f },
    { 7.0f,  1.5f, 0.9f, 0.005f,  0.6f, 450.0f  },
    { 9.0f,  1.5f, 0.9f, 0.0028f, 0.7f, 810.0f  },
};

static EGG::Vector3f sUnkVec(-0.5f, sZero.val, sOne.val);
static bool sIsPOWSmashing;
static s16 sPOWSmashDuration;
static u8 sPOWState;

inline EGG::Vector3f::~Vector3f() {}

extern "C" {

// External data references
extern const EGG::Vector3f RKSystem_ex;
extern const EGG::Vector3f RKSystem_ey;
extern const EGG::Vector3f lbl_802A4100;
extern const EGG::Vector3f lbl_802A4148;

extern void* lbl_1_data_23F8[8];
extern void* lbl_1_data_2418[8];
extern void* lbl_1_data_2438[8];

// External function declarations
extern void* PlayerPointers_getRacedataFactoryFlags(Kart::KartObjectProxy*);
extern bool PlayerPointers_isBike(const Kart::KartObjectProxy*);
extern void __ct__Q24Kart15KartObjectProxyFv(Kart::KartObjectProxy*);
extern void EffectPlayer_createSpinEffect(Effects::Player*, u32, bool);
extern void fn_1_1970C8(Effects::Player*);
extern void fn_1_19A5D4(Effects::Player*);
extern u32 CharacterActor_playCollisionVoice(void*, s32);
extern u32 fn_1_63B10(Kart::KartCollide*, s32, s32, s32);
extern void activateCrush__Q24Kart8KartMoveFUs(Kart::KartMove*, s16);
extern void fn_1_715F4(Kart::KartMove*);
extern void fn_1_7D0B0(void*, s32);
extern void fn_1_7D0C8(void*, u8, u32);
extern void fn_1_80068(Kart::KartObjectProxy*, s32, bool, f32);
extern void* KartObjectProxy_getCharacterActor(Kart::KartObjectProxy*);
extern void KartObjectProxy_getBodyMatCol1_80590C6C(Kart::KartObjectProxy*, EGG::Vector3f*);
extern f32 fn_1_80ABC(Kart::KartObjectProxy*);
extern void fn_1_80AD8(Kart::KartObjectProxy*);
extern void fn_1_80BE8(Kart::KartObjectProxy*, u32);
extern void fn_1_80C90(Kart::KartObjectProxy*, s32, s32, s32);
extern void fn_1_80C9C(Kart::KartObjectProxy*, u32, u32, u32);
extern u32 fn_1_81440(Kart::KartObjectProxy*, s32);

// Forward declarations for intra-TU calls
KartDamage* PlayerSub14_construct(KartDamage* self);
void* fn_1_56FA8(KartDamage* self, s32 flag);
void PlayerSub14_reset(KartDamage* self);
void PlayerSub14_updateCollisionEffect(KartDamage* self);
void PlayerSub14_setAffectedByPOW(KartDamage* self, bool val);
void PlayerSub14_setPOWParams_805674FC(KartDamage* self, u32 arg1);
void PlayerSub14_setPOWParams_80567524(u32 arg1);
bool PlayerSub14_shouldReceivePOWDamage(const KartDamage* self);
void PlayerSub14_resetPOWParams();
void PlayerSub14_updatePOWParams();
bool PlayerSub14_update(KartDamage* self, s32 dmg, u32 arg2, u32 force, s32* outDmg, u32 arg5);
bool PlayerSub14_updateCurDamage(KartDamage* self);
void PlayerSub14_endCurDamage(KartDamage* self, bool newActionStarting);
void fn_1_577E4(KartDamage* self);
void fn_1_578B4(KartDamage* self);
void PlayerSub14_updateCollisionSpeed(KartDamage* self);
void PlayerSub14_applySpinDamage(KartDamage* self, u32 spinType, s32 playerObjIdx);
void PlayerSub14_applyBananaDamage(KartDamage* self, s32 playerObjIdx);
void PlayerSub14_applyGoombaDamage(KartDamage* self, s32 playerObjIdx);
void PlayerSub14_applyFireDamage(KartDamage* self, s32 playerObjIdx);
void PlayerSub14_applyShockDamage(KartDamage* self, s32 playerObjIdx);
void PlayerSub14_applyZapperDamage(KartDamage* self, s32 playerObjIdx);
void PlayerSub14_applyPOWDamage(KartDamage* self, s32 playerObjIdx);
void fn_1_57DE4(KartDamage* self);
bool PlayerSub14_updateSpinOutdamage(KartDamage* self);
void PlayerSub14_onSpinOutDamageEnd(KartDamage* self, bool resetRot);
bool PlayerSub14_updatePOWDamage(KartDamage* self);
bool PlayerSub14_vf_0x10(KartDamage* self);
void PlayerSub14_onPOWDamageEnd(KartDamage* self, bool resetRot);
void PlayerSub14_applyShellFIBDamage(KartDamage* self, s32 playerObjIdx);
void PlayerSub14_onShellFIBDamageEnd(KartDamage* self, bool resetRot);
void PlayerSub14_applyStarDamage(KartDamage* self, s32 playerObjIdx);
void PlayerSub14_applyKnockback(KartDamage* self, s32 dirType, f32 extVelScalar, f32 extVelKart, f32 extVelBike, f32 numRotations);
bool PlayerSub14_updateKnockbackDamage(KartDamage* self);
void fn_1_5888C(KartDamage* self, bool resetRot);
void PlayerSub14_onStarCarDamageEnd(KartDamage* self, bool resetRot);
void PlayerSub14_applyChompDamage(KartDamage* self, s32 playerObjIdx);
bool PlayerSub14_updateBigKnockbackDamage(KartDamage* self);
void PlayerSub14_onBigKnockbackDamageEnd(KartDamage* self, bool resetRot);
void PlayerSub14_applyCarDamage(KartDamage* self, s32 playerObjIdx);
void PlayerSub14_applyBulletDamage(KartDamage* self, s32 playerObjIdx);
void PlayerSub14_applyLaunchDamage(KartDamage* self, s32 playerObjIdx);
bool PlayerSub14_updateLaunchDamage(KartDamage* self);
void PlayerSub14_onLaunchDamageEnd();
void fn_1_59318(KartDamage* self, u32 extraDuration, s32 playerObjIdx);
void PlayerSub14_applyThwompDamage(KartDamage* self, s32 playerObjIdx);
void PlayerSub14_applyMegaDamage(KartDamage* self, s32 playerObjIdx);
void PlayerSub14_applySquishRespawnDamage(KartDamage* self, s32 playerObjIdx);
void PlayerSub14_applyCarSquishDamage(KartDamage* self, s32 playerObjIdx);
bool PlayerSub14_updateSquishDamage(KartDamage* self);
void PlayerSub14_onSquishDamageEnd(KartDamage* self);
void PlayerSub14_applyDrivingDirKnockback(KartDamage* self);
void PlayerSub14_applySidewaysKnockback(KartDamage* self);
void fn_1_59998(KartDamage* self, EGG::Vector3f* out);
void fn_1_599F0(EGG::Quatf* out, EGG::Quatf* q);
void fn_1_59A00(KartDamage* self, s32 idx);
bool fn_1_59A48(KartDamage* self);
void fn_1_59AE8(KartDamage* self);
bool fn_1_59B78(KartDamage* self, s32 dmg, u32 a2, u32 a3, s32* outDmg, u32 a5, bool a6);
bool fn_1_59BFC(KartDamage* self, s32 dmg, u32 a2, u32 a3, s32* outDmg, u32 a5);
bool fn_1_59C98(KartDamage* self);
void PlayerSub14_vf_0x14();
void* PlayerSub14Remote_destroy(KartDamage* self, s32 flag);
void* PlayerSub14_destroy(KartDamage* self, s32 flag);
void* PlayerSub14RealLocal_destroy(KartDamage* self, s32 flag);

static ActionParams sActionParams[18] = {
    { 0.98f, 0.98f, 1, 0 },
    { 0.98f, 0.98f, 2, 0 },
    { 0.96f, 0.96f, 4, 0 },
    { 0.0f,  0.96f, 4, 0 },
    { 0.0f,  0.98f, 4, 0 },
    { 0.0f,  0.96f, 4, 0 },
    { 0.0f,  0.96f, 4, 0 },
    { 0.0f,  0.0f,  6, 0 },
    { 0.0f,  0.99f, 6, 0 },
    { 0.98f, 0.98f, 3, 0 },
    { 0.98f, 0.98f, 3, 0 },
    { 1.0f,  1.0f,  5, 0 },
    { 0.0f,  0.0f,  3, 0 },
    { 0.0f,  0.0f,  3, 0 },
    { 0.0f,  0.0f,  3, 0 },
    { 0.98f, 0.98f, 3, 0 },
    { 0.0f,  0.0f,  3, 0 },
    { 0.98f, 0.98f, 3, 0 },
};

static ActionParams sPowActionParams = { 0.96f, 0.96f, 3, 0 };

static PtmfRaw sOnStart[18] = {
    { 0, -1, (void*)&PlayerSub14_applyBananaDamage },
    { 0, -1, (void*)&PlayerSub14_applyGoombaDamage },
    { 0, -1, (void*)&PlayerSub14_applyShellFIBDamage },
    { 0, -1, (void*)&PlayerSub14_applyStarDamage },
    { 0, -1, (void*)&PlayerSub14_applyChompDamage },
    { 0, -1, (void*)&PlayerSub14_applyCarDamage },
    { 0, -1, (void*)&PlayerSub14_applyBulletDamage },
    { 0, -1, (void*)&PlayerSub14_applyLaunchDamage },
    { 0, -1, (void*)&PlayerSub14_applyLaunchDamage },
    { 0, -1, (void*)&PlayerSub14_applyFireDamage },
    { 0, -1, (void*)&PlayerSub14_applyShockDamage },
    { 0, -1, (void*)&PlayerSub14_applyPOWDamage },
    { 0, -1, (void*)&PlayerSub14_applyThwompDamage },
    { 0, -1, (void*)&PlayerSub14_applyMegaDamage },
    { 0, -1, (void*)&PlayerSub14_applyCarSquishDamage },
    { 0, -1, (void*)&PlayerSub14_applyZapperDamage },
    { 0, -1, (void*)&PlayerSub14_applySquishRespawnDamage },
    { 0, -1, (void*)&PlayerSub14_applyShockDamage },
};

static PtmfRaw sOnCalc[18] = {
    { 0, -1, (void*)&PlayerSub14_updateSpinOutdamage },
    { 0, -1, (void*)&PlayerSub14_updateSpinOutdamage },
    { 0, -1, (void*)&PlayerSub14_updateKnockbackDamage },
    { 0, -1, (void*)&PlayerSub14_updateKnockbackDamage },
    { 0, -1, (void*)&PlayerSub14_updateBigKnockbackDamage },
    { 0, -1, (void*)&PlayerSub14_updateKnockbackDamage },
    { 0, -1, (void*)&PlayerSub14_updateBigKnockbackDamage },
    { 0, -1, (void*)&PlayerSub14_updateLaunchDamage },
    { 0, -1, (void*)&PlayerSub14_updateLaunchDamage },
    { 0, -1, (void*)&PlayerSub14_updateSpinOutdamage },
    { 0, -1, (void*)&PlayerSub14_updateSpinOutdamage },
    { 0, -1, (void*)&PlayerSub14_updatePOWDamage },
    { 0, -1, (void*)&PlayerSub14_updateSquishDamage },
    { 0, -1, (void*)&PlayerSub14_updateSquishDamage },
    { 0, -1, (void*)&PlayerSub14_updateSquishDamage },
    { 0, -1, (void*)&PlayerSub14_updateSpinOutdamage },
    { 0, -1, (void*)&PlayerSub14_updateSquishDamage },
    { 0, -1, (void*)&PlayerSub14_updateSpinOutdamage },
};

static PtmfRaw sOnEnd[18] = {
    { 0, -1, (void*)&PlayerSub14_onSpinOutDamageEnd },
    { 0, -1, (void*)&PlayerSub14_onSpinOutDamageEnd },
    { 0, -1, (void*)&PlayerSub14_onShellFIBDamageEnd },
    { 0, -1, (void*)&PlayerSub14_onStarCarDamageEnd },
    { 0, -1, (void*)&PlayerSub14_onBigKnockbackDamageEnd },
    { 0, -1, (void*)&PlayerSub14_onStarCarDamageEnd },
    { 0, -1, (void*)&PlayerSub14_onBigKnockbackDamageEnd },
    { 0, -1, (void*)&PlayerSub14_onLaunchDamageEnd },
    { 0, -1, (void*)&PlayerSub14_onLaunchDamageEnd },
    { 0, -1, (void*)&PlayerSub14_onSpinOutDamageEnd },
    { 0, -1, (void*)&PlayerSub14_onSpinOutDamageEnd },
    { 0, -1, (void*)&PlayerSub14_onPOWDamageEnd },
    { 0, -1, (void*)&PlayerSub14_onSquishDamageEnd },
    { 0, -1, (void*)&PlayerSub14_onSquishDamageEnd },
    { 0, -1, (void*)&PlayerSub14_onSquishDamageEnd },
    { 0, -1, (void*)&PlayerSub14_onSpinOutDamageEnd },
    { 0, -1, (void*)&PlayerSub14_onSquishDamageEnd },
    { 0, -1, (void*)&PlayerSub14_onSpinOutDamageEnd },
};

static inline bool isBattleMode() {
    u32 mode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
    return (u32)(mode - 3) <= 7u && ((1 << (mode - 3)) & 0xC1);
}

static inline void setRotationInline(KartDamage* self, s32 idx) {
    self->mRotationParams = &sRotationParams[idx - 1];
    self->mFinalRotAngle = self->mRotationParams->finalAngle;
    self->mRotAngVel = self->mRotationParams->initRotSpeed;
    self->mDecayRateDelta = self->mRotationParams->decayRateDelta;
    self->mRotAngle = sZero.val;
    self->mDecayRate = sOne.val;
}

static inline bool calcRotationInline(KartDamage* self) {
    const RotationParams* rp = self->mRotationParams;
    bool finished = false;
    if (rp != nullptr) {
        if (self->mRotAngle > self->mFinalRotAngle * rp->slowdownThreshold) {
            clampMin(rp->minRotSpeed, self->mRotAngVel *= self->mDecayRate);
            clampMin(self->mRotationParams->minDecayRate, self->mDecayRate -= self->mDecayRateDelta);
        }
        if (self->mFinalRotAngle < (self->mRotAngle += self->mRotAngVel)) {
            self->mRotAngle = self->mFinalRotAngle;
            finished = true;
        } else {
            finished = false;
        }
    }
    return finished;
}

static inline void blendUp(EGG::Vector3f& up, const EGG::Vector3f& target, f32 factor) {
    EGG::Vector3f delta;
    delta.x = target.x - up.x;
    delta.y = target.y - up.y;
    delta.z = target.z - up.z;
    // Keep the scaled components on the stack before adding them to the up vector.
    static_cast<volatile f32&>(delta.x) = delta.x * factor;
    static_cast<volatile f32&>(delta.y) = delta.y * factor;
    static_cast<volatile f32&>(delta.z) = delta.z * factor;
    up += delta;
}

static inline void calcUpInline(KartDamage* self) {
    blendUp(self->mUp, self->kartMove()->up(), 0.3f);
    self->mUp.normalise();
}

static inline void activateCrushInline(KartDamage* self, u32 extraDuration, s32 playerObjIdx) {
    // Symbols/KartMove.hpp declare u16, but the original call site sign-extends s16.
    activateCrush__Q24Kart8KartMoveFUs(self->kartMove(), (s16)(self->mCrushActionDuration + extraDuration));
    self->kartState()->set(Kart::KART_FLAG_CRUSHED_2);
    Item::ItemManager::spInstance->getPlayer(self->getPlayerIdx())->loseItems(playerObjIdx);
    fn_1_80068(self, 0x22, true, sOne.val);
}

// 0x805672cc (0x90B) | Kart::Damage::__ct
#pragma push
#pragma opt_propagation off
KartDamage* PlayerSub14_construct(KartDamage* self) {
    __ct__Q24Kart15KartObjectProxyFv(self);
    *(void**)((u8*)self + 0xC) = lbl_1_data_2438;
    u32 flags = 0;
    self->mCurrentAction = -1;
    self->mFlags = flags;
    self->mHitDepth = lbl_802A4148;
    self->mVelocity = lbl_802A4148;
    self->mFlags = 0;
    self->mRotationParams = nullptr;
    self->mAffectedByPOW = false;
    return self;
}
#pragma pop

// 0x8056735c (0x40B)
void* fn_1_56FA8(KartDamage* self, s32 flag) {
    if (self != nullptr && flag > 0) {
        ::operator delete(self);
    }
    return self;
}

// 0x8056739c (0x14B) | Kart::Damage::Reset
void PlayerSub14_reset(KartDamage* self) {
    self->mCurrentAction = -1;
    self->mFlags = 0;
}

static inline void endActionInline(KartDamage* self) {
    self->kartState()->field(1) &= ~1u;
    self->kartState()->field(0) &= ~0x02000000u;
    Kart::KartDynamics* dyn = self->kartDynamics();
    dyn->_forceUpright = true;
    u32 mode;
    bool battle = ((mode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode) - 3) <= 7u &&
                  ((1 << (mode - 3)) & 0xC1);
    if (battle && (self->mFlags & 2) == 0) {
        fn_1_715F4(self->kartMove());
    }
    self->mCurrentAction = -1;
    self->mPriority = 0;
    self->mFlags = 0;
    fn_1_80C9C(self, 2, 0, 1);
}

// 0x805673b0 (0x144B) | Kart::Damage::Update
void PlayerSub14_updateCollisionEffect(KartDamage* self) {
    if (self->mCurrentAction == -1) {
        return;
    }
    if (self->mOnCalc == nullptr) {
        return;
    }
    self->mFrame++;
    if ((self->*(self->mOnCalc))()) {
        if (self->mCurrentAction != -1 && self->mOnEnd != nullptr) {
            (self->*(self->mOnEnd))(false);
            endActionInline(self);
        }
    }
}

// 0x805674f4 (0x8B) | Kart::Damage::SetAffectedByPOW
void PlayerSub14_setAffectedByPOW(KartDamage* self, bool val) {
    self->mAffectedByPOW = val;
}

// 0x805674fc (0x28B) | Kart::Damage::SetPOWParams
void PlayerSub14_setPOWParams_805674FC(KartDamage* self, u32 arg1) {
    (void)self;
    if (arg1 != 2) return;
    sIsPOWSmashing = true;
    sPOWSmashDuration = 0xF;
    sPOWState = (u8)arg1;
}

// 0x80567524 (0x28B) | Kart::Damage::SetPOWParams(static)
void PlayerSub14_setPOWParams_80567524(u32 arg1) {
    if (arg1 != 2) return;
    sIsPOWSmashing = true;
    sPOWSmashDuration = 0xF;
    sPOWState = (u8)arg1;
}

// 0x8056754c (0x2CB) | Kart::Damage::ShouldReceivePOWDamage
bool PlayerSub14_shouldReceivePOWDamage(const KartDamage* self) {
    bool ret = false;
    if (sIsPOWSmashing && self->mAffectedByPOW) {
        ret = true;
    }
    return ret;
}

// 0x80567578 (0x1CB) | Kart::Damage::ResetPOWParams
void PlayerSub14_resetPOWParams() {
    sIsPOWSmashing = false;
    sPOWSmashDuration = 0;
    sPOWState = 0;
}

// 0x80567594 (0x48B) | Kart::Damage::UpdatePOWParams
void PlayerSub14_updatePOWParams() {
    if (decPowDuration(sPOWSmashDuration)) {
        sIsPOWSmashing = false;
    }
}

// 0x805675dc (0x478B) | Kart::Damage::SetDamage
bool PlayerSub14_update(KartDamage* self, s32 dmg, u32 arg2, u32 force, s32* outDmg, u32 arg5) {
    bool b5, b4, b3, b2, b1, b0;
    bool btlEnd;
    bool ret = false;
    b5 = true;
    b4 = true;
    b3 = true;
    b2 = true;
    b1 = true;
    b0 = true;

    Kart::KartState* st = self->accessor()->mKartState;
    if ((st->field(1) & 0x102u) == 0 && (st->field(2) & 0x020C6000u) == 0) {
        b0 = false;
    }
    if (!b0 && (st->field(0) & 0x10u) == 0) {
        b1 = false;
    }
    if (!b1 && (st->field(2) & 0x100u) == 0) {
        b2 = false;
    }
    if (!b2) {
        btlEnd = false;
        if (isBattleMode() && System::RaceManager::spInstance->isAtLeastStage((System::RaceStage)4)) {
            btlEnd = true;
        }
        if (!btlEnd) {
            b3 = false;
        }
    }
    if (!b3 && (self->kartState()->field(1) & 0x80000010u) == 0) {
        b4 = false;
    }
    if (!b4 && !self->kartState()->on(Kart::KART_FLAG_IN_A_BULLET)) {
        b5 = false;
    }

    bool canStart = !b5;
    if (canStart && force == 0) {
        canStart = !self->kartState()->on(Kart::KART_FLAG_MEGA);
    }

    if (canStart) {
        if (self->kartState()->on(Kart::KART_FLAG_ZIPPER_STICK)) {
            if ((u32)(dmg - 2) <= 4u) {
                dmg = 1;
            }
        }

        s32 curAction = self->mCurrentAction;
        if (curAction == -1 || (!isBattleMode() && sActionParams[dmg].priority > self->mPriority)) {
            if (curAction != -1 && self->mOnEnd != nullptr) {
                (self->*(self->mOnEnd))(true);
                endActionInline(self);
            }

            self->mCurrentAction = dmg;
            self->mActionParams = &sActionParams[dmg];
            self->mPriority = self->mActionParams->priority;
            self->mOnStart = reinterpret_cast<void (KartDamage::* const*)(u32)>(sOnStart)[dmg];
            self->mOnCalc = reinterpret_cast<bool (KartDamage::* const*)()>(sOnCalc)[dmg];
            self->mOnEnd = reinterpret_cast<void (KartDamage::* const*)(bool)>(sOnEnd)[dmg];
            self->kartState()->set(Kart::KART_FLAG_HIT_ITEM_OR_OBJ);
            self->mFrame = 0;
            self->mFlags = 0;
            self->mUp = self->kartMove()->up();
            self->kartMove()->clear();
            CharacterActor_playCollisionVoice(KartObjectProxy_getCharacterActor(self), self->mCurrentAction);
            fn_1_80C90(self, 2, 0, 1);

            f32 curSpd = self->kartMove()->speed();
            f32 nextSpd = self->mActionParams->startSpeedMult * curSpd;
            self->kartMove()->setSpeed(nextSpd);
            if (sZero.val == self->mActionParams->startSpeedMult) {
                self->kartMove()->clearDrift();
            }

            (self->*(self->mOnStart))(arg5);
            ret = true;
        }
    }

    if (outDmg != nullptr) {
        *outDmg = dmg;
    }
    return ret;
}

// 0x80567a54 (0x34B) | Kart::Damage::UpdateCurDamage
bool PlayerSub14_updateCurDamage(KartDamage* self) {
    self->mFrame++;
    return (self->*(self->mOnCalc))();
}

// 0x80567a88 (0x110B) | Kart::Damage::EndCurDamage
void PlayerSub14_endCurDamage(KartDamage* self, bool newActionStarting) {
    if (self->mCurrentAction == -1) return;
    if (self->mOnEnd != nullptr) {
        (self->*(self->mOnEnd))(newActionStarting);
        endActionInline(self);
    }
}

// 0x80567b98 (0xD0B)
void fn_1_577E4(KartDamage* self) {
    endActionInline(self);
}

// 0x80567c68 (0x7CB)
void fn_1_578B4(KartDamage* self) {
    f32 curSpd = self->kartMove()->speed();
    f32 spd = self->mActionParams->startSpeedMult * curSpd;
    self->kartMove()->setSpeed(spd);
    if (sZero.val == self->mActionParams->startSpeedMult) {
        self->kartMove()->clearDrift();
    }
}

// 0x80567ce4 (0x58B) | Kart::Damage::UpdateCurDamageSpeed
void PlayerSub14_updateCollisionSpeed(KartDamage* self) {
    f32 curSpd = self->kartMove()->speed();
    f32 nextSpd = self->mActionParams->calcSpeedMult * curSpd;
    self->kartMove()->setSpeed(nextSpd);
}

// 0x80567d3c (0x22CB) | Kart::Damage::ApplySpinDamage
void PlayerSub14_applySpinDamage(KartDamage* self, u32 spinType, s32 playerObjIdx) {
    self->mSpinType = spinType;
    self->mRotation.set(sOne.val, sZero.val, sZero.val, sZero.val);
    EGG::Vector3f dir = self->kartMove()->dir();
    if (self->getVehicleSpeed() < sZero.val) {
        dir.x = -dir.x;
        dir.y = -dir.y;
        dir.z = -dir.z;
    }
    EGG::Vector3f bodyUp;
    EGG::Vector3f bodyFront;
    KartObjectProxy_getBodyMatCol1_80590C6C(self, &bodyUp);
    self->getBodyFront(bodyFront);
    self->mRotationSide = (dir.cross(bodyFront).dot(bodyUp) > sZero.val) ? sOne.val : -1.0f;
    setRotationInline(self, (s32)spinType);
    Item::ItemManager::spInstance->getPlayer(self->getPlayerIdx())->releaseObjs(true, playerObjIdx);
    EffectPlayer_createSpinEffect(Effects::Mgr::sInstance->mPlayers[self->getPlayerIdx()], spinType, self->mRotationSide > sZero.val);
    reinterpret_cast<Audio::RaceActor*>(self->kartSnd())->startSoundLimited(0x1A8, sZero.val);
    self->mFlags |= 8;
}

// 0x80567f68 (0x4CB) | Kart::Damage::ApplyBananaDamage
void PlayerSub14_applyBananaDamage(KartDamage* self, s32 playerObjIdx) {
    PlayerSub14_applySpinDamage(self, 1, playerObjIdx);
    fn_1_80068(self, 9, true, sOne.val);
}

// 0x80567fb4 (0x4CB) | Kart::Damage::ApplyGoombaDamage
void PlayerSub14_applyGoombaDamage(KartDamage* self, s32 playerObjIdx) {
    PlayerSub14_applySpinDamage(self, 2, playerObjIdx);
    fn_1_80068(self, 0xA, true, sOne.val);
}

// 0x80568000 (0x4CB) | Kart::Damage::ApplyFireDamage
void PlayerSub14_applyFireDamage(KartDamage* self, s32 playerObjIdx) {
    PlayerSub14_applySpinDamage(self, 2, playerObjIdx);
    fn_1_80068(self, 0xA, true, sOne.val);
}

// 0x8056804c (0xCB) | Kart::Damage::ApplyShockDamage
void PlayerSub14_applyShockDamage(KartDamage* self, s32 playerObjIdx) {
    PlayerSub14_applySpinDamage(self, 2, playerObjIdx);
}

// 0x80568058 (0xCB) | Kart::Damage::ApplyZapperDamage
void PlayerSub14_applyZapperDamage(KartDamage* self, s32 playerObjIdx) {
    PlayerSub14_applySpinDamage(self, 1, playerObjIdx);
}

// 0x80568064 (0x134B) | Kart::Damage::ApplyPOWDamage
void PlayerSub14_applyPOWDamage(KartDamage* self, s32 playerObjIdx) {
    u32 spinType = 3;
    if (getKartMovePowDodgeTimer(self->kartMove()) > 0) {
        self->mFlags |= 2;
        spinType = 1;
        if (self->kartState()->on(Kart::KART_FLAG_ONLINE_LOCAL)) {
            fn_1_81440(self, 0);
        }
    }
    PlayerSub14_applySpinDamage(self, spinType, playerObjIdx);
    EGG::Vector3f impulse(sZero.val, 20.0f, sZero.val);
    self->kartDynamics()->externalVel += impulse;
    fn_1_80068(self, 0xA, true, sOne.val);
    Item::ItemManager::spInstance->getPlayer(self->getPlayerIdx())->loseItems(playerObjIdx);
    fn_1_80BE8(self, 2);
}

// 0x80568198 (0x6CB)
void fn_1_57DE4(KartDamage* self) {
    EGG::Vector3f impulse(sZero.val, 20.0f, sZero.val);
    self->kartDynamics()->externalVel += impulse;
}

// 0x80568204 (0x178B) | Kart::Damage::UpdateSpinOutdamage
bool PlayerSub14_updateSpinOutdamage(KartDamage* self) {
    bool done = false;
    calcUpInline(self);
    if (calcRotationInline(self)) {
        done = true;
    }
    self->mRotation.setAxisRotation(self->mUp, 0.017453292f * (self->mRotAngle * self->mRotationSide));
    self->kartPhysics()->addInstantaneousExtraRot(self->mRotation);
    return done;
}

// 0x8056837c (0x3CB) | Kart::Damage::OnSpinOutDamageEnd
void PlayerSub14_onSpinOutDamageEnd(KartDamage* self, bool resetRot) {
    if (resetRot) {
        self->kartPhysics()->addDecayingExtraRot(self->mRotation);
    }
}

// 0x805683b8 (0x1A0B) | Kart::Damage::UpdatePOWDamage
bool PlayerSub14_updatePOWDamage(KartDamage* self) {
    bool done = false;
    if (self->mRotAngle > 360.0f) {
        self->mActionParams = &sPowActionParams;
    }
    calcUpInline(self);
    if (calcRotationInline(self)) {
        done = true;
    }
    self->mRotation.setAxisRotation(self->mUp, 0.017453292f * (self->mRotAngle * self->mRotationSide));
    self->kartPhysics()->addInstantaneousExtraRot(self->mRotation);
    return done;
}

// 0x80568558 (0xC8B) | Kart::Damage::vf_0x10
static inline bool vf10Inline(KartDamage* self) {
    bool ret = false;
    if (self->mSpinType >= 3) {
        f32 curAngle = self->mRotAngle;
        if (curAngle <= 360.0f) {
            self->mSpinType = 1;
            self->mFlags |= 2;
            setRotationInline(self, (s32)self->mSpinType);
            static_cast<volatile f32&>(self->mRotAngle) = curAngle;
            ret = true;
            if (self->kartState()->on(Kart::KART_FLAG_ONLINE_LOCAL)) {
                fn_1_81440(self, 0);
            }
        }
    }
    return ret;
}

bool PlayerSub14_vf_0x10(KartDamage* self) {
    return vf10Inline(self);
}

// 0x80568620 (0x3CB) | Kart::Damage::OnPOWDamageEnd
void PlayerSub14_onPOWDamageEnd(KartDamage* self, bool resetRot) {
    if (resetRot) {
        self->kartPhysics()->addDecayingExtraRot(self->mRotation);
    }
}

// 0x8056865c (0x80B) | Kart::Damage::ApplyShellFIBDamage
void PlayerSub14_applyShellFIBDamage(KartDamage* self, s32 playerObjIdx) {
    PlayerSub14_applyKnockback(self, 0, sZero.val, 30.0f, 30.0f, sOne.val);
    Item::ItemManager::spInstance->getPlayer(self->getPlayerIdx())->releaseObjs(true, playerObjIdx);
}

// 0x805686dc (0x3CB) | Kart::Damage::OnShellFIBDamageEnd
void PlayerSub14_onShellFIBDamageEnd(KartDamage* self, bool resetRot) {
    if (resetRot) {
        self->kartPhysics()->addDecayingExtraRot(self->mRotation);
    }
}

// 0x80568718 (0x7CB) | Kart::Damage::ApplyStarDamage
void PlayerSub14_applyStarDamage(KartDamage* self, s32 playerObjIdx) {
    PlayerSub14_applyKnockback(self, 1, 25.0f, 30.0f, 30.0f, sOne.val);
    Item::ItemManager::spInstance->getPlayer(self->getPlayerIdx())->loseItems(playerObjIdx);
}

// 0x80568794 (0x314B) | Kart::Damage::ApplyKnockback
void PlayerSub14_applyKnockback(KartDamage* self, s32 dirType, f32 extVelScalar, f32 extVelKart, f32 extVelBike, f32 numRotations) {
    self->mUnk28 = sZero.val;
    self->mLandingRotAngle = 360.0f * numRotations;
    EGG::Vector3f newExtVel = lbl_802A4100;
    newExtVel.y += !PlayerPointers_isBike(self) ? extVelKart : extVelBike;

    if (dirType == 0) {
        self->mHitDepth = self->kartMove()->dir();
        self->calcSideFromHitDepth();
    } else if (dirType == 1) {
        self->calcSideFromHitDepth();
        newExtVel.x += extVelScalar * self->mLaunchDir.x;
        newExtVel.y += extVelScalar * self->mLaunchDir.y;
        newExtVel.z += extVelScalar * self->mLaunchDir.z;
    } else if (dirType == 2) {
        self->calcSideFromHitDepthAndTranslation();
        newExtVel.x += extVelScalar * self->mLaunchDir.x;
        newExtVel.y += extVelScalar * self->mLaunchDir.y;
        newExtVel.z += extVelScalar * self->mLaunchDir.z;
    }

    setRotationInline(self, (s32)(3.0f + numRotations));

    setCross(self->mRotAxis, self->kartMove()->smoothedUp(), self->mLaunchDir);
    self->mGroundStartLaunchTimer = 0;

    EGG::Vector3f bodyFront;
    self->getBodyFront(bodyFront);

    self->kartDynamics()->externalVel += newExtVel;
    fn_1_1970C8(Effects::Mgr::sInstance->mPlayers[self->getPlayerIdx()]);
    if (numRotations > sOne.val) {
        fn_1_80068(self, 0xC, true, sOne.val);
    } else {
        fn_1_80068(self, 0xB, true, sOne.val);
    }
}

// 0x80568aa8 (0x198B) | Kart::Damage::UpdateKnockbackDamage
bool PlayerSub14_updateKnockbackDamage(KartDamage* self) {
    bool done = false;
    if ((self->mFlags & 1) == 0) {
        calcRotationInline(self);
        if (self->mRotAngle >= self->mLandingRotAngle && self->kartState()->on(Kart::KART_FLAG_TOUCHING_GROUND)) {
            self->mFlags |= 1;
            if (!PlayerPointers_isBike(self)) {
                Kart::KartDynamics* dyn = self->kartDynamics();
                u32 zero = 0;
                dyn->_forceUpright = (bool)zero;
            }
            self->kartPhysics()->addDecayingExtraRot(self->mRotation);
        }
    }
    if (self->mFrame >= 100) {
        done = true;
        if ((self->mFlags & 1) == 0) {
            self->kartPhysics()->addDecayingExtraRot(self->mRotation);
        }
    } else if ((self->mFlags & 1) == 0) {
        self->mRotation.setAxisRotation(self->mRotAxis, 0.017453292f * self->mRotAngle);
        self->kartPhysics()->addInstantaneousExtraRot(self->mRotation);
    }
    return done;
}

// 0x80568c40 (0x3CB)
void fn_1_5888C(KartDamage* self, bool resetRot) {
    if (resetRot) {
        self->kartPhysics()->addDecayingExtraRot(self->mRotation);
    }
}

// 0x80568c7c (0x3CB) | Kart::Damage::OnStarCarDamageEnd
void PlayerSub14_onStarCarDamageEnd(KartDamage* self, bool resetRot) {
    if (resetRot) {
        self->kartPhysics()->addDecayingExtraRot(self->mRotation);
    }
}

// 0x80568cb8 (0x7CB) | Kart::Damage::ApplyChompDamage
void PlayerSub14_applyChompDamage(KartDamage* self, s32 playerObjIdx) {
    PlayerSub14_applyKnockback(self, 1, 25.0f, 30.0f, 30.0f, 2.0f);
    Item::ItemManager::spInstance->getPlayer(self->getPlayerIdx())->loseItems(playerObjIdx);
}

// 0x80568d34 (0x234B) | Kart::Damage::UpdateBigKnockbackDamage
bool PlayerSub14_updateBigKnockbackDamage(KartDamage* self) {
    bool done = false;
    if (self->kartState()->on(Kart::KART_FLAG_GROUND_START)) {
        if (self->mGroundStartLaunchTimer == 0) {
            EGG::Vector3f extVel = self->kartDynamics()->externalVel;
            extVel.y = 25.0f;
            self->kartDynamics()->externalVel = extVel;
        }
        self->mGroundStartLaunchTimer++;
        reinterpret_cast<Audio::RaceActor*>(self->kartSnd())->startNewSoundLimited(0x17F, sZero.val);
    }
    if ((self->mFlags & 1) == 0) {
        calcRotationInline(self);
        if (self->mRotAngle >= self->mLandingRotAngle && self->kartState()->on(Kart::KART_FLAG_TOUCHING_GROUND)) {
            self->mFlags |= 1;
            if (!PlayerPointers_isBike(self)) {
                Kart::KartDynamics* dyn = self->kartDynamics();
                u32 zero = 0;
                dyn->_forceUpright = (bool)zero;
            }
            self->kartPhysics()->addDecayingExtraRot(self->mRotation);
        }
    }
    if (self->mFrame >= 140) {
        done = true;
        if ((self->mFlags & 1) == 0) {
            self->kartPhysics()->addDecayingExtraRot(self->mRotation);
        }
    } else if ((self->mFlags & 1) == 0) {
        self->mRotation.setAxisRotation(self->mRotAxis, 0.017453292f * self->mRotAngle);
        self->kartPhysics()->addInstantaneousExtraRot(self->mRotation);
    }
    return done;
}

// 0x80568f68 (0x3CB) | Kart::Damage::OnBigKnockbackDamageEnd
void PlayerSub14_onBigKnockbackDamageEnd(KartDamage* self, bool resetRot) {
    if (resetRot) {
        self->kartPhysics()->addDecayingExtraRot(self->mRotation);
    }
}

// 0x80568fa4 (0x80B) | Kart::Damage::ApplyCarDamage
void PlayerSub14_applyCarDamage(KartDamage* self, s32 playerObjIdx) {
    PlayerSub14_applyKnockback(self, 2, 13.0f, 40.0f, 45.0f, sOne.val);
    Item::ItemManager::spInstance->getPlayer(self->getPlayerIdx())->releaseObjs(false, playerObjIdx);
}

// 0x80569024 (0x7CB) | Kart::Damage::ApplyBulletDamage
void PlayerSub14_applyBulletDamage(KartDamage* self, s32 playerObjIdx) {
    PlayerSub14_applyKnockback(self, 2, 25.0f, 30.0f, 30.0f, 2.0f);
    Item::ItemManager::spInstance->getPlayer(self->getPlayerIdx())->loseItems(playerObjIdx);
}

// 0x805690a0 (0x214B) | Kart::Damage::ApplyLaunchDamage
void PlayerSub14_applyLaunchDamage(KartDamage* self, s32 playerObjIdx) {
    EGG::Vector3f initVel(sZero.val, 60.0f, sZero.val);
    self->kartDynamics()->externalVel = initVel;
    self->kartDynamics()->angVel0 = EGG::Vector3f::zero;
    s32 animId = 0x24;
    if (self->mCurrentAction == 8) {
        self->calcSideFromHitDepth();
        EGG::Vector3f launchVel = Vec3_scale(self->mLaunchDir, -20.0f);
        self->kartDynamics()->externalVel += launchVel;
        animId = 0xE;
        reinterpret_cast<Audio::RaceActor*>(self->kartSnd())->startNewSoundLimited(0x261, sZero.val);
    }
    self->mStartPosY = self->getPos().y;
    Item::ItemManager::spInstance->getPlayer(self->getPlayerIdx())->loseItems(playerObjIdx);
    self->mPitchTraveled = sZero.val;
    self->mPitch = sZero.val;
    self->mPitchRotVel = 22.0f;
    self->mWobbleSin = sZero.val;
    self->mWobblePhase = sZero.val;
    self->mWobbleAccum = sZero.val;
    self->mStartPosY2 = self->getPos().y;
    self->mWobbleAxis0 = RKSystem_ex;
    self->mWobbleAxis1 = lbl_802A4148;
    fn_1_80068(self, animId, true, sOne.val);
    fn_1_80ABC(self);
    self->mFlipBounceFrames = 0;
    self->kartState()->set(Kart::KART_FLAG_LARGE_FLIP_HIT);
}

// 0x805692b4 (0x414B) | Kart::Damage::UpdateLaunchDamage
bool PlayerSub14_updateLaunchDamage(KartDamage* self) {
    self->setFlag(0x10, self->getPos().y >= 30.0f + self->mStartPosY);

    bool stuntRot = false;
    bool decayingRot = false;
    if ((self->mFlags & 4) == 0) {
        if (self->mPitchTraveled < 720.0f) {
            self->mPitch -= self->mPitchRotVel;
            self->mPitchTraveled += self->mPitchRotVel;
            self->mPitchRotVel *= (self->mPitchRotVel > sOne.val) ? 0.971f : sOne.val;
        } else {
            self->mPitch = sZero.val;
        }

        if (absF32(self->mWobbleAccum) < 360.0f) {
            self->mWobblePhase += 4.0f;
            self->mWobbleAccum += 4.0f;
            self->mWobbleSin = nw4r::math::SinFIdx((256.0f / 360.0f) * self->mWobblePhase);
        } else {
            self->mWobbleSin = sZero.val;
            self->mWobblePhase = sZero.val;
        }

        EGG::Matrix34f mat;
        EGG::Vector3f rotAxis;
        mat.setAxisRotation(self->mWobbleAxis1, 0.017453292f * (18.1f * self->mWobbleSin));
        PSMTXMultVec(mat.mtx, self->mWobbleAxis0, rotAxis);
        self->mRotation.setAxisRotation(rotAxis, 0.017453292f * self->mPitch);
        stuntRot = true;
    } else {
        self->mFlipBounceFrames++;
    }

    bool actionEnded = false;
    if ((self->mFlags & 0x20) == 0 && self->kartState()->on(Kart::KART_FLAG_TOUCHING_GROUND)) {
        if (self->kartMove()->up().y > sZero.val && self->mFrame > 50) {
            self->mFlags |= 0x20;
            EGG::Vector3f proj;
            RKGeom::projUnit(proj, self->kartMove()->up(), RKSystem_ey);
            proj.x *= 5.0f;
            proj.y *= 5.0f;
            proj.z *= 5.0f;
            self->kartDynamics()->externalVel = proj;
        }
    }

    if (self->mFrame >= 60) {
        self->empty();
    }

    if ((self->mCurrentAction != 8 && self->mFrame < 10) || !self->kartState()->on(Kart::KART_FLAG_TOUCHING_GROUND)) {
        EGG::Vector3f ev = self->kartDynamics()->externalVel;
        ev.z = sZero.val;
        ev.x = sZero.val;
        self->kartDynamics()->externalVel = ev;
    }

    if ((self->kartState()->on(Kart::KART_FLAG_TOUCHING_GROUND) &&
         self->kartMove()->up().dot(RKSystem_ey) > sZero.val) ||
        self->mFrame > 300) {
        if (self->mFrame >= 40) {
            self->kartState()->reset(Kart::KART_FLAG_LARGE_FLIP_HIT);
        }
        if (self->mFrame > 120 || ((self->mFlags & 4) != 0 && self->mFlipBounceFrames > 30)) {
            actionEnded = true;
        } else if ((self->mFlags & 4) == 0 && (u32)(self->mFrame - 40) <= 40u) {
            decayingRot = true;
            self->mFlags |= 4;
            self->kartState()->reset(Kart::KART_FLAG_LARGE_FLIP_HIT);
        }
        if ((self->mFlags & 4) != 0 || self->mFrame > 60) {
            fn_1_80AD8(self);
        }
    }

    if (decayingRot) {
        self->kartPhysics()->addDecayingSpecialRot(self->mRotation);
    } else if (stuntRot) {
        self->kartPhysics()->addInstantaneousSpecialRot(self->mRotation);
    }

    return actionEnded;
}

// 0x805696c8 (0x4B) | Kart::Damage::OnLaunchDamageEnd
void PlayerSub14_onLaunchDamageEnd() {}

// 0x805696cc (0xA8B)
void fn_1_59318(KartDamage* self, u32 extraDuration, s32 playerObjIdx) {
    activateCrushInline(self, extraDuration, playerObjIdx);
}

// 0x80569774 (0xA4B) | Kart::Damage::ApplyThwompDamage
void PlayerSub14_applyThwompDamage(KartDamage* self, s32 playerObjIdx) {
    self->mCrushActionDuration = 90;
    activateCrushInline(self, 480, playerObjIdx);
}

// 0x80569818 (0xA4B) | Kart::Damage::ApplyMegaDamage
void PlayerSub14_applyMegaDamage(KartDamage* self, s32 playerObjIdx) {
    self->mCrushActionDuration = 20;
    activateCrushInline(self, 480, playerObjIdx);
}

// 0x805698bc (0xBCB) | Kart::Damage::ApplySquishRespawnDamage
void PlayerSub14_applySquishRespawnDamage(KartDamage* self, s32 playerObjIdx) {
    self->mCrushActionDuration = 160;
    activateCrushInline(self, 480, playerObjIdx);
    fn_1_63B10(self->kartCollide(), 1, 0, 0);
}

// 0x80569978 (0xA4B) | Kart::Damage::ApplyCarSquishDamage
void PlayerSub14_applyCarSquishDamage(KartDamage* self, s32 playerObjIdx) {
    self->mCrushActionDuration = 30;
    activateCrushInline(self, 240, playerObjIdx);
}

// 0x80569a1c (0xB4B) | Kart::Damage::UpdateSquishDamage
bool PlayerSub14_updateSquishDamage(KartDamage* self) {
    bool done = false;
    EGG::Vector3f extVel = self->kartDynamics()->externalVel;
    if (extVel.y > sZero.val) {
        extVel.y = sZero.val;
    }
    self->kartDynamics()->externalVel = extVel;
    if (self->mFrame > self->mCrushActionDuration) {
        done = true;
        self->kartState()->reset(Kart::KART_FLAG_CRUSHED_2);
    }
    return done;
}

// 0x80569ad0 (0x18B) | Kart::Damage::OnSquishDamageEnd
void PlayerSub14_onSquishDamageEnd(KartDamage* self) {
    self->kartState()->reset(Kart::KART_FLAG_CRUSHED_2);
}

// 0x80569ae8 (0xACB) | Kart::Damage::ApplyDrivingDirKnockback
void PlayerSub14_applyDrivingDirKnockback(KartDamage* self) {
    self->mHitDepth.normalise();
    VEC3_perpInPlane(self->mLaunchDir, self->mHitDepth, self->kartMove()->smoothedUp(), true);
    if (self->mLaunchDir.isSmall()) {
        self->mLaunchDir = RKSystem_ey;
    }
}

// 0x80569b94 (0x1B8B) | Kart::Damage::ApplySidewaysKnockback
void PlayerSub14_applySidewaysKnockback(KartDamage* self) {
    self->calcSideFromHitDepth();
    EGG::Vector3f cross = self->mVelocity.cross(self->mLaunchDir);
    f32 sign = (cross.y > sZero.val) ? sOne.val : -1.0f;
    EGG::Vector3f worldSide = RKSystem_ey.cross(self->mVelocity);
    worldSide.normalise();
    VEC3_perpInPlane(self->mLaunchDir, worldSide, self->kartMove()->smoothedUp(), true);
    if (self->mLaunchDir.isSmall()) {
        self->mLaunchDir = RKSystem_ey;
    } else {
        self->mLaunchDir *= sign;
    }
}

// 0x80569d4c (0x58B)
void fn_1_59998(KartDamage* self, EGG::Vector3f* out) {
    EGG::Quatf inv;
    fn_1_599F0(&inv, &self->kartDynamics()->mainRot);
    inv.rotateVector(self->mRotAxis, *out);
}

// 0x80569da4 (0x10B)
#pragma dont_inline on
void fn_1_599F0(EGG::Quatf* out, EGG::Quatf* q) {
    q->inverse(*out);
}
#pragma dont_inline reset

// 0x80569db4 (0x48B)
void fn_1_59A00(KartDamage* self, s32 idx) {
    setRotationInline(self, idx);
}

// 0x80569dfc (0xA0B)
bool fn_1_59A48(KartDamage* self) {
    return calcRotationInline(self);
}

// 0x80569e9c (0x90B)
void fn_1_59AE8(KartDamage* self) {
    calcUpInline(self);
}

// 0x80569f2c (0x84B)
bool fn_1_59B78(KartDamage* self, s32 dmg, u32 a2, u32 a3, s32* outDmg, u32 a5, bool a6) {
    (void)outDmg;
    s32 applied = dmg;
    bool ok = PlayerSub14_update(self, dmg, a2, a3, &applied, a5);
    if (ok) {
        if (a6 && applied == 7) {
            applied = 1;
        }
        fn_1_7D0B0(PlayerPointers_getRacedataFactoryFlags(self), applied);
    }
    return ok;
}

// 0x80569fb0 (0x9CB)
bool fn_1_59BFC(KartDamage* self, s32 dmg, u32 a2, u32 a3, s32* outDmg, u32 a5) {
    (void)outDmg;
    if (a2 != 0) {
        s32 applied = dmg;
        bool ok = PlayerSub14_update(self, dmg, a2, a3, &applied, a5);
        if (ok) {
            if (applied == 0xC) {
                Kart::KartObject* obj = Kart::KartObjectManager::spInstance->getFirstLocal();
                u8 idx = self->getPlayerIdx();
                fn_1_7D0C8(PlayerPointers_getRacedataFactoryFlags(obj), idx, 1);
            }
        }
        return ok;
    }
    return false;
}

// 0x8056a04c (0x118B)
bool fn_1_59C98(KartDamage* self) {
    if (self->mCurrentAction == 0xB) {
        if (!vf10Inline(self)) {
            self->kartPhysics()->addDecayingExtraRot(self->mRotation);
            fn_1_19A5D4(Effects::Mgr::sInstance->mPlayers[self->getPlayerIdx()]);
        }
    }
    return true;
}

// 0x8056a164 (0x4B) | Kart::Damage::vf_0x14
void PlayerSub14_vf_0x14() {}

// 0x8056a168 (0x40B)
void* PlayerSub14Remote_destroy(KartDamage* self, s32 flag) {
    if (self != nullptr && flag > 0) {
        ::operator delete(self);
    }
    return self;
}

// 0x8056a1a8 (0x40B) | Kart::Damage::__dt
void* PlayerSub14_destroy(KartDamage* self, s32 flag) {
    if (self != nullptr && flag > 0) {
        ::operator delete(self);
    }
    return self;
}

// 0x8056a1e8 (0x40B)
void* PlayerSub14RealLocal_destroy(KartDamage* self, s32 flag) {
    if (self != nullptr && flag > 0) {
        ::operator delete(self);
    }
    return self;
}

void* lbl_1_data_23F8[8] = {
    nullptr,
    nullptr,
    (void*)&PlayerSub14Remote_destroy,
    (void*)&fn_1_59BFC,
    (void*)&fn_1_59C98,
    (void*)&PlayerSub14_vf_0x14,
    (void*)&PlayerSub14_applyDrivingDirKnockback,
    (void*)&PlayerSub14_applySidewaysKnockback,
};

void* lbl_1_data_2418[8] = {
    nullptr,
    nullptr,
    (void*)&PlayerSub14RealLocal_destroy,
    (void*)&fn_1_59B78,
    (void*)&PlayerSub14_vf_0x10,
    (void*)&PlayerSub14_vf_0x14,
    (void*)&PlayerSub14_applyDrivingDirKnockback,
    (void*)&PlayerSub14_applySidewaysKnockback,
};

void* lbl_1_data_2438[8] = {
    nullptr,
    nullptr,
    (void*)&PlayerSub14_destroy,
    (void*)&PlayerSub14_update,
    (void*)&PlayerSub14_vf_0x10,
    (void*)&PlayerSub14_vf_0x14,
    (void*)&PlayerSub14_applyDrivingDirKnockback,
    (void*)&PlayerSub14_applySidewaysKnockback,
};

} // extern "C"
