#include <rk_types.h>

extern "C" {
void KartAIBase_construct(void*);
short lbl_1_data_17CA0 = 80;
short lbl_1_data_17CA2[5] = {200, 120, 120, 40, 160};
}

namespace Enemy { class AIControlBase; struct AIInfo; struct AIItemBase; }

namespace Util {
struct StateBase {
    StateBase() {}
    virtual ~StateBase();
    virtual void enter() = 0;
    virtual void calc() = 0;
    virtual void leave() = 0;
};
template <class T> struct State;
template <> struct State<Enemy::AIItemBase> : public StateBase {
    typedef void (Enemy::AIItemBase::*StateFunction)();
    Enemy::AIItemBase* mpStateSequencer;
    StateFunction mInit;
    StateFunction mUpdate;
    StateFunction mExit;
    inline State() {
        mpStateSequencer = 0;
        mInit = 0;
        mUpdate = 0;
        mExit = 0;
    }
    virtual ~State();
    virtual void enter();
    virtual void calc();
    virtual void leave();
    inline void setFunctions(Enemy::AIItemBase* owner, StateFunction init, StateFunction update, StateFunction exit) {
        mpStateSequencer = owner;
        mInit = init;
        mUpdate = update;
        mExit = exit;
    }
};
template <class T> struct StateSequencer;
struct SequencerStorage {
    u8 storage[0x34];
    SequencerStorage() { KartAIBase_construct(this); }
};
template <> struct StateSequencer<Enemy::AIControlBase> : public SequencerStorage {
    virtual ~StateSequencer();
    virtual void calc();
    virtual void vf_0x10();
    virtual void vf_0x14();
    void reset();
    void setNextState(State<Enemy::AIControlBase>*);
};
}

namespace Enemy {
struct AIItemBase : public Util::StateSequencer<AIControlBase> {
    AIItemBase(const AIInfo& info);
    virtual ~AIItemBase();
    virtual void vf_18();
    virtual void vf_1C();
    virtual void vf_20();
    virtual void vf_24();
    virtual void vf_28();
    virtual void vf_2C();
    virtual void vf_30();
    virtual void vf_34();
    virtual void vf_38();
    virtual void vf_3C();
    virtual void vf_40();
    virtual void vf_44();
    virtual void vf_48();
    virtual void vf_4C();
    virtual void vf_50();
    virtual void vf_54();
    virtual void vf_58();
    virtual void vf_5C();
    virtual void vf_60();
    virtual void vf_64();
    virtual void vf_68();
    Util::State<AIItemBase> mState0;
    Util::State<AIItemBase> mState1;
    Util::State<AIItemBase> mState2;
    Util::State<AIItemBase> mState3;
    Util::State<AIItemBase> mState4;
    Util::State<AIItemBase> mState5;
    Util::State<AIItemBase> mState6;
    Util::State<AIItemBase> mState7;
    const AIInfo* mpInfo;
};
AIItemBase::AIItemBase(const AIInfo& info) : mpInfo(&info) {
    mState0.setFunctions(this, &AIItemBase::vf_24, &AIItemBase::vf_28, 0);
    mState1.setFunctions(this, &AIItemBase::vf_2C, &AIItemBase::vf_30, 0);
    mState2.setFunctions(this, &AIItemBase::vf_34, &AIItemBase::vf_38, 0);
    mState3.setFunctions(this, &AIItemBase::vf_3C, &AIItemBase::vf_40, &AIItemBase::vf_44);
    mState4.setFunctions(this, &AIItemBase::vf_48, &AIItemBase::vf_4C, 0);
    mState5.setFunctions(this, &AIItemBase::vf_50, &AIItemBase::vf_54, 0);
    mState6.setFunctions(this, &AIItemBase::vf_58, &AIItemBase::vf_5C, 0);
    mState7.setFunctions(this, &AIItemBase::vf_60, &AIItemBase::vf_64, 0);
    reset();
}
}

namespace EGG { template <typename T> struct Math { static T sqrt(T); static T frsqrt(T); static T sin(T); static T cos(T); static T acos(T); static T atan2(T); static T atan2(T, T); }; }

// Pure-virtual dispatch interfaces (emit exact MWCC r12 vtable calls)
struct _VC_0_8_2_0_void {
    virtual void call(u32) = 0;
};
struct _VC_0_C_1_0_void {
    virtual void _p0() = 0;
    virtual void call() = 0;
};
struct _VC_0_C_2_0_void {
    virtual void _p0() = 0;
    virtual void call(u32) = 0;
};
struct _VC_0_10_1_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void call() = 0;
};
struct _VC_0_14_1_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void call() = 0;
};
struct _VC_0_14_2_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void call(u32) = 0;
};
struct _VC_0_18_1_0_int {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual u32 call() = 0;
};
struct _VC_0_18_2_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual void call(u32) = 0;
};
struct DrivingDispatch40 {
    u8 pad[0x34];
    virtual void s08() = 0;
    virtual void s0c() = 0;
    virtual void s10() = 0;
    virtual void s14() = 0;
    virtual void s18() = 0;
    virtual void s1c() = 0;
    virtual void s20() = 0;
    virtual void s24() = 0;
    virtual void s28() = 0;
    virtual void s2c() = 0;
    virtual void s30() = 0;
    virtual void s34() = 0;
    virtual void s38() = 0;
    virtual void s3c() = 0;
    virtual u32 s40() = 0;
};

struct DrivingDispatch40Ptr {
    u8 pad[0x34];
    virtual void s08() = 0; virtual void s0c() = 0; virtual void s10() = 0; virtual void s14() = 0;
    virtual void s18() = 0; virtual void s1c() = 0; virtual void s20() = 0; virtual void s24() = 0;
    virtual void s28() = 0; virtual void s2c() = 0; virtual void s30() = 0; virtual void s34() = 0;
    virtual void s38() = 0; virtual void s3c() = 0;
    virtual u8* s40() = 0;
};
struct FlagNode { u8 pad[0xBC]; bool flag; };
inline void setFlag(u32 p) { *(u8*)(p + 0xBC) = 1; }
extern "C" {
// External data / rodata / bss references
extern u8 __ptmf_null[];
extern u8 __vt__Q26System18KPadRaceInputState[];
extern u8 lbl_1_bss_54F8[];
extern u8 lbl_1_bss_54FC[];
extern u8 lbl_1_data_17998[];
extern u8 lbl_1_data_179A4[];
extern u8 lbl_1_data_179A8[];
extern u8 lbl_1_data_179AC[];
extern u8 lbl_1_data_179AE[];
extern u8 lbl_1_data_179B0[];
extern u8 lbl_1_data_179BC[];
extern u8 lbl_1_data_179C8[];
extern u8 lbl_1_data_17A38[];
extern u8 lbl_1_data_17A68[];
extern u8 lbl_1_data_17A84[];
extern u8 lbl_1_data_17A88[];
extern u8 lbl_1_data_17AA4[];
extern u8 sStartFrames__5Enemy[];
extern u8 __vt__Q25Enemy8AIEngine[];
extern u8 lbl_1_data_17BC0[];
extern u8 __vt__Q25Enemy12AIEngineBike[];
extern u8 __vt__Q25Enemy12AIEngineKart[];
extern u8 lbl_1_rodata_12F50[]; // 0
extern u8 lbl_1_rodata_12F54[]; // 0.5
extern u8 lbl_1_rodata_12F58[]; // 4503601774854144
extern u8 lbl_1_rodata_12F60[];
extern u8 lbl_1_rodata_12F68[]; // 0
extern u8 lbl_1_rodata_12F6C[];
extern u8 lbl_1_rodata_12F7C[];
extern u8 lbl_1_rodata_12F84[]; // 100
extern u8 lbl_1_rodata_12F88[];
extern u8 lbl_1_rodata_594[];
extern u8 lbl_802A4148[];
extern u8 spInstance__Q25Enemy9AIManager[];
extern u8 spInstance__Q26System11RaceManager[];
extern u8 spInstance__Q26System9CourseMap[];

// External function declarations
extern u32 AiHolder_getCpuMode(u32);
extern u32 AiHolder_getRealPlayer(u32, u32);
extern u32 FUN_80739880__Fv();
extern u32 PlayerPointers_getVehicleType(u32);
extern u32 isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(u32, u32);
extern f32 VEC3_fromCross(u32, u32, u32);
extern u32 VEC3_fromQuaternionRotated__FRQ23EGG8Vector3fRCQ23EGG5QuatfRCQ23EGG8Vector3f(u32, u32, u32);
extern f32 VEC3_sub(u32, u32, u32);
extern u32 __ct__Q25Enemy13AIControlBaseFRCQ25Enemy6AIInfo(u32, u32);
extern void __ct__Q25Enemy13AIControlDemoFRCQ25Enemy6AIInfo(u32, u32);
extern void __ct__Q25Enemy14AITrickHandlerFPQ25Enemy6AIInfo(u32, u32);
extern void __ct__Q25Enemy18AITrickHandlerBikeFPQ25Enemy6AIInfo(u32, u32);
extern void __ct__Q25Enemy24AITrickHandlerBikeUnusedFPQ25Enemy6AIInfo(u32, u32);
extern void __dl__FPv(u32);
extern u32 __dt__Q25Enemy13AIControlBaseFv(u32, u32);
extern u32 __nw__FUl(u32);
extern void __ptmf_scall(u32);
extern u32 __ptmf_test(u32);
extern void doUpdate___Q25Enemy13AIControlBaseFRCQ25Enemy9DriveInfo(u32, u32);
extern u32 AI_calcLinearTransfo(u32, u32, u32, f32);
extern u32 __ct__Q25Enemy11AIBlockLineFRCQ25Enemy6AIInfo(u32, u32);
extern u32 start__Q25Enemy11AIBlockLineFv(u32);
extern u32 __ct__Q25Enemy15AIControlBattleFRCQ25Enemy6AIInfo(u32, u32);
extern u32 __ct__Q25Enemy17AIControlHoneBallFRCQ25Enemy6AIInfo(u32, u32);
extern u32 __ct__Q25Enemy15AIControlBananaFRCQ25Enemy6AIInfo(u32, u32);
extern void fn_1_2237AC(u32);
extern u32 __ct__Q25Enemy10AIItemRaceFRCQ25Enemy6AIInfo(u32, u32);
extern u32 __ct__Q25Enemy8AILookAtFRCQ25Enemy6AIInfo(u32, u32);
extern u32 __ct__Q25Enemy14AILookAtBattleFRCQ25Enemy6AIInfo(u32, u32);
extern u32 __ct__Q25Enemy14AILookAtUnusedFRCQ25Enemy6AIInfo(u32, u32);
extern u32 __ct__Q25Enemy12AILookAtDemoFRCQ25Enemy6AIInfo(u32, u32);
extern f32 fn_1_22C8F4(u32);
extern u32 AIParamActionCalculator_construct(u32, u32);
extern u32 fn_1_22EFC8(u32, u32);
extern u32 fn_1_22F120(u32);
extern u32 __ct__Q25Enemy11AISpeedBaseFRCQ25Enemy6AIInfo(u32, u32);
extern f32 __ct__Q25Enemy11AISpeedRaceFRCQ25Enemy6AIInfo(u32, u32);
extern u32 __ct__Q25Enemy13AISpeedBattleFRCQ25Enemy6AIInfo(u32, u32);
extern u32 __ct__Q25Enemy15AISpeedBossRaceFRCQ25Enemy6AIInfo(u32, u32);
extern u32 __ct__Q25Enemy11AISpeedDemoFRCQ25Enemy6AIInfo(u32, u32);
extern void fn_1_23ACF8(u32, u32, u32);
extern void RaceinfoPlayer_copyCPUInputs(u32);
extern void fn_1_8C3E4(u32, u32, u32);
extern u32 getLocalPlayerCount();
extern u32 getPlayerIdx__Q24Kart15KartObjectProxyCFv(u32);
extern u32 getPos__Q24Kart15KartObjectProxyCFv(u32);
extern u32 getStage__Q26System9CourseMapCFv(u32);
extern u32 initAfterManager__Q25Enemy13AIControlBaseFv(u32);
extern void init__Q25Enemy13AIControlBaseFv(u32);
extern u32 isAICPU__Q25Enemy2AIFv(u32);
extern u32 isAutoDrift__Q25Enemy2AIFv(u32);
extern u32 isAwardsOrCredits();
extern u32 isBattle();
extern u32 isCPU__Q25Enemy2AIFv(u32);
extern u32 isDriftingOnGround__Q25Enemy2AIFv(u32);
extern u32 isGhost__Q25Enemy2AIFv(u32);
extern u32 isHopping__Q25Enemy2AIFv(u32);
extern u32 isInBullet__Q25Enemy2AIFv(u32);
extern u32 isMissionTournament();
extern u32 isOnGround__Q25Enemy2AIFv(u32);
extern u32 isOnline();
extern u32 isVs();
extern u32 kartDynamics__Q24Kart15KartObjectProxyFv(u32);
extern u32 kartMove__Q24Kart15KartObjectProxyFv(u32);
extern u32 kartPhysicsEngine__Q24Kart15KartObjectProxyFv(u32);
extern f32 makeVectorRotation__Q23EGG5QuatfFRCQ23EGG8Vector3fRCQ23EGG8Vector3f(u32, u32, u32);
extern void normalise2__Q23EGG8Vector3fFv(u32);
extern f32 normalise__Q23EGG5QuatfFv(u32);
extern u32 onOutOfBoundsInner__Q25Enemy13AIControlBaseFRCQ26System17MapdataJugemPoint(u32, u32);
extern void reset__Q26System18KPadRaceInputStateFv(u32);
extern void setAxisRotation__Q23EGG5QuatfFRCQ23EGG8Vector3ff(u32, u32, f32);
extern f32 setStickXUnmirrored__Q26System18KPadRaceInputStateFUc(u32, u32);

// Forward declarations for intra-TU calls
u32 __ct__Q25Enemy13AIControlRaceFRCQ25Enemy6AIInfo(u32 self, u32 arg1);
void* AICPUDrivingAction_destroy(u8* self, s32 flag);
u32 __dt__Q25Enemy13AIControlRaceFv(u32 self, u32 arg1);
u32 init__Q25Enemy13AIControlRaceFv(u32 self);
void initAfterManager__Q25Enemy13AIControlRaceFv(u32 self);
void setCpuModeArg__Q25Enemy13AIControlRaceFRQ35Enemy13AIPathHandler7InitArg(u32 self, u32 arg1);
u32 onOutOfBoundsInner__Q25Enemy13AIControlRaceFRCQ26System17MapdataJugemPoint(u32 self, u32 arg1);
u32 update__Q25Enemy13AIControlRaceFv(u32 self);
void doUpdate___Q25Enemy13AIControlRaceFRCQ25Enemy9DriveInfo(u32 self, u32 arg1);
void fn_1_220528(u32 self, u32 arg1);
void stateInitRun__Q25Enemy13AIControlRaceFv();
void stateRun__Q25Enemy13AIControlRaceFv();
void AICPUDrivingAction_onStart(u32 self);
void AICPUDrivingAction_update(u32 self);
void AICPUDrivingAction_onEnd(u32 self);
u32 fn_1_22078C(u8* self, u32 arg1);
void* fn_1_2207AC(u8* self, s32 flag);
void fn_1_2207EC(u8* self);
void fn_1_220824(u32 self, u32 arg1);
bool fn_1_2209EC(u32 self);
f32 fn_1_220A00(u32 self, u32 arg1);
void fn_1_220AE8(u32 self, u32 arg1);
bool fn_1_220C50(u32 self);
u32 fn_1_220C84(u32 self);
f32 fn_1_220C90(u32 self, u32 arg1, u32 arg2, u32 arg3, f32 farg0);
f32 fn_1_220D94(u32 self, u32 arg1, f32 farg0);
f32 fn_1_220E50(u32 self, u32 arg1, u32 arg2);
void fn_1_220F1C(u32 self, u32 arg1, u32 arg2, u32 arg3, f32 farg0);
void fn_1_2210EC(u32 self, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
f32 fn_1_221384(u32 self);
u32 fn_1_2213C8(u8* self, u32 arg1);
void* fn_1_2213F4(u8* self, s32 flag);
void fn_1_221434(u32 self, u32 arg1);
void __ct__Q25Enemy6AIInfoFv(u8* self);
void reset__Q25Enemy6AIInfoFv(u8* self);
void setAction__Q25Enemy6AIInfoFUs(u32 self, u32 arg1);
void resetAction__Q25Enemy6AIInfoFUs(u32 self, u32 arg1);
void setStickX__Q25Enemy6AIInfoFf(u32 self, f32 farg0);
u32 __ct__Q25Enemy8AIEngineFRCQ25Enemy2AI(u32 self, u32 arg1);
void* fn_1_221FAC(u8* self, s32 flag);
u32 __dt__Q25Enemy8AIEngineFv(u32 self, u32 arg1);
u32 init__Q25Enemy8AIEngineFv(u32 self);
void update__Q25Enemy8AIEngineFPCQ26System24MapdataEnemyPathAccessor(u32 self);
void forceRecalculation__Q25Enemy8AIEngineFb(u8* self, u8 val);
void endRace__Q25Enemy8AIEngineFv(u8* self);
void onOutOfBounds__Q25Enemy8AIEngineFRCQ26System17MapdataJugemPoint(u32 self, u32 arg1);
void resetInput__Q25Enemy8AIEngineFv(u32 self);
void applyInput__Q25Enemy8AIEngineFv(u32 self);
void updateForceRecalculation__Q25Enemy8AIEngineFv(u32 self);
void stateInitReady__Q25Enemy8AIEngineFv(u32 self);
void stateReady__Q25Enemy8AIEngineFv(u32 self);
void stateInitRunCPU__Q25Enemy8AIEngineFv();
void stateRunCPU__Q25Enemy8AIEngineFv(u32 self);
void stateInitRunHuman__Q25Enemy8AIEngineFv();
u32 stateRunHuman__Q25Enemy8AIEngineFv(u32 self);
void stateInitGhostIdle__Q25Enemy8AIEngineFv();
void stateGhostIdle__Q25Enemy8AIEngineFv();
void stateInitAfterGoal__Q25Enemy8AIEngineFv(u32 self);
void stateExitAfterGoal__Q25Enemy8AIEngineFv();
void stateAfterGoal__Q25Enemy8AIEngineFv(u32 self);
void stateInitStop__Q25Enemy8AIEngineFv(u32 self);
void stateStop__Q25Enemy8AIEngineFv(u32 self);
void fn_1_222D40(u32 self);
void fn_1_222D88(u32 self);
void fn_1_222DB8(u32 self);
u32 __ct__Q25Enemy12AIEngineBikeFRCQ25Enemy2AI(u32 self, u32 arg1);
void* __dt__Q25Enemy12AIEngineBikeFv(u8* self, s32 flag);
s32 init__Q25Enemy12AIEngineBikeFv(u8* self);
void update__Q25Enemy12AIEngineBikeFPCQ26System24MapdataEnemyPathAccessor(u8* self);
void onOutOfBounds__Q25Enemy12AIEngineBikeFRCQ26System17MapdataJugemPoint(u8* self, s32 arg1);
void stateInitRunCPU__Q25Enemy12AIEngineBikeFv();
void stateRunCPU__Q25Enemy12AIEngineBikeFv(u8* self);
u32 __ct__Q25Enemy12AIEngineKartFRCQ25Enemy2AI(u32 self, u32 arg1);
void* __dt__Q25Enemy12AIEngineKartFv(u8* self, s32 flag);
void init__Q25Enemy12AIEngineKartFv(u32 self);
void update__Q25Enemy12AIEngineKartFPCQ26System24MapdataEnemyPathAccessor(u8* self);
void onOutOfBounds__Q25Enemy12AIEngineKartFRCQ26System17MapdataJugemPoint(u8* self, s32 arg1);
void stateInitRunCPU__Q25Enemy12AIEngineKartFv();
void stateRunCPU__Q25Enemy12AIEngineKartFv(u8* self);
extern u32 AIBase_hasSameActions(u32, u32);

// 0x807332fc (0x58B) | AI::PlayerKart::__dt
// vtable: __vt__Q25Enemy12AIEngineKart+0x8

// 0x80733354 (0x64B) | AI::PlayerKart::Init
// vtable: __vt__Q25Enemy12AIEngineKart+0x18

// 0x807333b8 (0x4B) | AI::PlayerKart::Update
// vtable: __vt__Q25Enemy12AIEngineKart+0x1C

// 0x807333bc (0x4B) | AI::PlayerKart::vf_0x20
// vtable: __vt__Q25Enemy12AIEngineKart+0x20

// 0x807333c0 (0x4B) | AI::PlayerKart::OnStartAction1
// vtable: __vt__Q25Enemy12AIEngineKart+0x2C

// 0x807333c4 (0x4B) | AI::PlayerKart::UpdateAction1
// vtable: __vt__Q25Enemy12AIEngineKart+0x30

void* fn_1_2236C8(u8* self, s32 flag) {
    if (self != 0 && flag > 0) {
        __dl__FPv((u32)self);
    }
    return self;
}

// 0x80733abc (0x40B)
void* fn_1_223708(u8* self, s32 flag) {
    if (self != 0 && flag > 0) {
        __dl__FPv((u32)self);
    }
    return self;
}

// 0x80733afc (0x20B)
void fn_1_223748(u32 self) {
    u32 v0 = 0;
    *(u32*)((u8*)self + 0x19C) = v0;
    *(u8*)((u8*)self + 0x1A0) = (u8)v0;
    *(u8*)((u8*)self + 0x1A1) = (u8)v0;
    *(u8*)((u8*)self + 0x1A2) = (u8)v0;
    *(u32*)((u8*)self + 0x1A4) = v0;
    ((Util::StateSequencer<Enemy::AIControlBase>*)self)->setNextState((Util::State<Enemy::AIControlBase>*)(self + 0x38));
}

// 0x80733b1c (0x44B)
void fn_1_223768(u32 self) {
    u32 sv0;
    u32 v0, v9;
    u32 ctr;
    sv0 = self;
    ((Util::StateSequencer<Enemy::AIControlBase>*)self)->calc();
    v0 = 0;
    *(u8*)((u8*)sv0 + 0x1A0) = (u8)v0;
    *(u8*)((u8*)sv0 + 0x1A2) = (u8)v0;
    return;
}

// 0x80733b60 (0x44B)
void fn_1_2237AC(u32 self) {
    if (AIBase_hasSameActions(self, self + 0x16C) == 0) {
        ((Util::StateSequencer<Enemy::AIControlBase>*)self)->setNextState((Util::State<Enemy::AIControlBase>*)(self + 0x38));
    }
}

// 0x80733ba4 (0x8B)
u32 fn_1_2237F0(u32 self) {
    return AIBase_hasSameActions(self, self + 0x38);
}

// 0x80733bac (0x8B)
u32 fn_1_2237F8(u32 self) {
    return AIBase_hasSameActions(self, self + 0x90);
}

// 0x80733bb4 (0x8B)
u32 fn_1_223800(u32 self) {
    return AIBase_hasSameActions(self, self + 0x64);
}

// 0x80733bbc (0x8B)
u32 fn_1_223808(u32 self) {
    return AIBase_hasSameActions(self, self + 0xBC);
}

// 0x80733bc4 (0x8B)

}
