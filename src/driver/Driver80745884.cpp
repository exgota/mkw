
#include <rk_types.h>
#include <util/State.hpp>

namespace EGG { template <typename T> struct Math { static T sqrt(T); static T frsqrt(T); static T sin(T); static T cos(T); static T acos(T); static T atan2(T); static T atan2(T, T); }; }
namespace Enemy { class AIControlBase; }

// Pure-virtual dispatch interfaces (emit exact MWCC r12 vtable calls)
struct _VC_0_8_2_0_void {
    virtual void call(u32) = 0;
};
struct _VC_0_C_3_0_void {
    virtual void _p0() = 0;
    virtual void call(u32, u32) = 0;
};

struct MotionController;

extern "C" {

// External data / rodata / bss references
extern u8 RKSystem_ex[];
extern u8 __ptmf_null[];
extern u8 lbl_1_bss_555C[];
extern u8 lbl_1_bss_5560[];
extern u8 lbl_1_data_18A20[];
extern u8 lbl_1_data_18A40[];
extern u8 lbl_1_data_18A44[];
extern u8 lbl_1_data_18A4C[];
extern u8 lbl_1_data_18A4E[];
extern u8 lbl_1_data_18A50[];
extern u8 __vt__7AIStuck[];
extern u8 __vt__12ContactTimer[];
extern u8 __vt__13RecoveryState[];
extern u8 lbl_1_data_18B28[];
extern u8 lbl_1_data_18B44[];
extern u8 lbl_1_data_18B4C[];
extern u8 lbl_1_data_18B54[];
extern u8 lbl_1_data_18B98[];
extern u8 lbl_1_data_18BB0[];
extern u8 lbl_1_data_2B00[];
extern u8 lbl_1_data_2B24[];
extern u8 lbl_1_rodata_13468[]; // 0
extern u8 lbl_1_rodata_1346C[];
extern const f32 lbl_1_rodata_13498;
extern u8 lbl_1_rodata_1349C[];
extern u8 lbl_1_rodata_134B0[];
extern u8 lbl_1_rodata_134B8[]; // 1.08
extern u8 lbl_1_rodata_134C0[];
extern u8 lbl_1_rodata_134D4[];
extern u8 lbl_1_rodata_594[];
extern u8 lbl_802A4100[];

// External function declarations
extern f32 AtanFIdx__Q24nw4r4mathFf(f32);
extern f32 CosFIdx__Q24nw4r4mathFf(f32);
extern u32 FUN_80739880__Fv();
extern f32 FrSqrt(f32);
extern u32 KartAIBase_construct(u32);
extern f32 SinFIdx__Q24nw4r4mathFf(f32);
extern f32 VEC3_sub(u32, u32, u32);
extern void VWarning(u32, u32, u32, u32);
extern void __dl__FPv(u32);
extern u32 __nw__FUl(u32);
extern void __ptmf_scall(u32);
extern u32 __ptmf_test(u32);
extern u32 MotionControllerSub_construct(u32);
extern f32 fn_1_20BA68(u32);
extern u32 fn_1_20BCF0(u32, u32, u32);
extern u32 fn_1_20BD90(u32, u32, u32);
extern u32 fn_1_20BDB0(u32, u32, u32);
extern void fn_1_20BDD4(u32, u32, f32);
extern u32 fn_1_20BE3C(u32, u32, u32, u32);
extern f32 fn_1_20BE70(u32);
extern f32 fn_1_20BEEC(u32);
extern u32 fn_1_22B4C0(u32);
extern u32 fn_1_22B4E0(u32);
extern u32 fn_1_22C7C8(u32, u32);
extern f32 fn_1_22D580(u32);
extern u32 fn_1_2334A4(u32, f32);
extern u32 AIBase_hasSameActions(u32, u32);
extern u32 fn_1_63B10(u32, u32, u32, u32);
extern u32 getPos__Q24Kart15KartObjectProxyCFv(u32);
extern u32 isAwardsOrCredits();
extern u32 isDriftingOnGround__Q25Enemy2AIFv(u32);
extern u32 isSwitchingPath__Q25Enemy13AIPathHandlerFv(u32);
extern u32 kartCollide__Q24Kart15KartObjectProxyFv(u32);
extern u32 kartMove__Q24Kart15KartObjectProxyFv(u32);
extern void normalise2__Q23EGG8Vector2fFv(u32);
extern void normalise2__Q23EGG8Vector3fFv(u32);
extern f32 setStickXMirrored__Q26System18KPadRaceInputStateFUc(u32, u32);
extern f32 setStickY__Q26System18KPadRaceInputStateFUc(u32, u32);
extern void setTrick__Q26System18KPadRaceInputStateFQ36System18KPadRaceInputState6eTrick(u32, u32);

// Forward declarations for intra-TU calls
u32 __ct__7AIStuckFPQ25Enemy6AIInfo(u32 self, u32 arg1);
void* __dt__13RecoveryStateFv(u8* self, s32 flag);
u32 __dt__7AIStuckFv(u32 self, u32 arg1);
u32 init__7AIStuckFv(u32 self);
f32 update__7AIStuckFPUc(u32 self, u32 arg1);
bool fn_1_234868(u32 self);
u32 fn_1_234870(u32 self);
f32 distanceMoved__7AIStuckFv(u32 self);
void fn_1_23492C(u8* self);
u32 movingSlowly__7AIStuckFf(u32 self, f32 farg0);
u32 stopped__7AIStuckFv(u32 self);
u32 offPath__7AIStuckFv(u32 self);
void enterDriving__7AIStuckFv(u8* self);
u32 calcDriving__7AIStuckFv(u32 self);
u32 enterRecovery__7AIStuckFv(u32 self);
u32 calcRecovery__7AIStuckFv(u32 self);
u32 exitRecovery__7AIStuckFv(u32 self);
u32 requestRescue__7AIStuckFv(u32 self);
void calcRescue__7AIStuckFv();
void fn_1_235348(u8* self, u32 arg1);
void* __dt__12ContactTimerFv(u8* self, s32 flag);
void fn_1_2353A8(u8* self);
void update__12ContactTimerFv(u32 self);
void enter__13RecoveryStateFv(u32 self);
void update__13RecoveryStateFv(u32 self);
void leave__13RecoveryStateFv(u32 self);
MotionController* __ct__Q26System16MotionControllerFv(MotionController* self);
void* fn_1_235568(u8* self, s32 flag);
MotionController* MotionController_destroy(MotionController* self, s16 flag);
f32 reset__Q26System16MotionControllerFb(u32 self, u32 arg1);
void calcFreestyle__Q26System16MotionControllerFPQ26System18KPadRaceInputStatePC10KPADStatusUl(u32 self, u32 arg1, u32 arg2);
void calcCore__Q26System16MotionControllerFPQ26System18KPadRaceInputStatePC10KPADStatusUl(u32 self, u32 arg1, u32 arg2);
f32 fn_1_235D78(u32 self, u32 arg1, u32 arg2, u32 arg3);
f32 fn_1_235F04(u32 self, u32 arg1, u32 arg2, u32 arg3);
void fn_1_236098(u32 self, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
u32 fn_1_2360E8(u32 self, u32 arg1, u32 arg2, u32 arg3);
u32 fn_1_2361B4(u32 self, u32 arg1, u32 arg2);
bool fn_1_2363A8(f64 farg0, f32 farg1);
u32 fn_1_236408(u32 self, u32 arg1, u32 arg2);
f32 fn_1_2365BC(u32 self, u32 arg1, f64 farg0);
f32 fn_1_236748(u32 self, u32 arg1, u32 arg2);
f32 fn_1_2368B0(u32 self, u32 arg1, u32 arg2, u32 arg3);

struct MotionController {
    u8* vtable;
    void* helper;
    s32 timer;
    s32 dir;
    u8 trickHold;
    u8 driftHold;
    u8 pad12[2];
    f32 unk14;
    u8 pad18[0x40];
    f32 angle;
    f32 unk5C;
    f32 sinAngle;
    f32 cosAngle;
    u8 pad68[0x18];
    u16 buttonMask;
    u8 altScheme;
    u8 pad83;
    s32 unk84;
    s32 unk88;
    s32 unk8C;
};

// 0x80745884 (0x98B) | MotionController::__ct
MotionController* __ct__Q26System16MotionControllerFv(MotionController* self) {
    self->vtable = lbl_1_data_18BB0;
    self->helper = 0;
    self->timer = 0;
    self->dir = 0;
    self->trickHold = 0;
    self->driftHold = 0;
    self->unk14 = lbl_1_rodata_13498;
    self->angle = lbl_1_rodata_13498;
    self->unk5C = lbl_1_rodata_13498;
    self->sinAngle = lbl_1_rodata_13498;
    self->cosAngle = lbl_1_rodata_13498;
    self->buttonMask = 0;
    self->altScheme = 0;
    self->unk84 = 0;
    self->unk88 = 0;
    self->unk8C = 0;
    void* sensor = (void*)__nw__FUl(0x18);
    if (sensor != 0) {
        sensor = (void*)MotionControllerSub_construct((u32)sensor);
    }
    self->helper = sensor;
    return self;
}

// 0x8074591c (0x40B)
void* fn_1_235568(u8* self, s32 flag) {
    if (self != 0 && flag > 0) {
        __dl__FPv((u32)self);
    }
    return self;
}

// 0x8074595c (0x88B) | MotionController::__dt
MotionController* MotionController_destroy(MotionController* self, s16 flag) {
    if (self != 0) {
        void* helper = self->helper;
        self->vtable = lbl_1_data_18BB0;
        if (helper != 0) {
            ((_VC_0_8_2_0_void*)helper)->call(1);
        }
        self->helper = 0;
        if (flag > 0) {
            __dl__FPv((u32)self);
        }
    }
    return self;
}


}
