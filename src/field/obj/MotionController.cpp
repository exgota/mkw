// First-draft C++ lifted from StaticR disassembly by ppc_draft.py
// TU: field/obj/MotionController.cpp
// .text: 0x80744730..0x80747154 (10788 bytes, 42 functions)
// Disassembly: build/RMCP01/StaticR/asm/field/obj/MotionController.s
// Symbol/class names referenced from Pulsar (MIT, read-only): 5/42 fns
// Pulsar header hints: Input/Controller.hpp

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
extern u8 lbl_1_rodata_13498[]; // 0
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
u32 __ct__Q26System16MotionControllerFv(u32 self);
void* fn_1_235568(u8* self, s32 flag);
u32 MotionController_destroy(u32 self, u32 arg1);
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

// 0x80746c64 (0x4F0B)
#pragma dont_inline on
f32 fn_1_2368B0(u32 self, u32 arg1, u32 arg2, u32 arg3) {
    u8 stack[0x50];
    u32 sv0, sv1, sv2, sv3;
    f32 fs0, fs1, fs2, fv7, fv6, fv5, fv4, fv3, fv2, fv1, fv0;
    sv0 = (u32)lbl_1_data_18B28;
    sv1 = (u32)lbl_1_rodata_13498;
    sv2 = arg1;
    fv6 = *(f32*)(u8*)sv1;
    sv3 = self;
    fv0 = *(f32*)((u8*)sv1 + 4);
    *(f32*)stack = (f32)fv6;
    *(f32*)(stack + 4) = (f32)fv0;
    fv5 = *(f32*)((u8*)arg2 + 0xC);
    fv4 = *(f32*)((u8*)arg2 + 0x10);
    fv3 = *(f32*)((u8*)arg2 + 0x14);
    fv1 = (f32)fv5 * (f32)fv5;
    fv0 = (f32)fv4 * (f32)fv4;
    fs0 = *(f32*)((u8*)self + 0x60);
    fv2 = (f32)fv3 * (f32)fv3;
    fs1 = *(f32*)((u8*)self + 0x64);
    *(f32*)(stack + 8) = (f32)fv5;
    fv0 = (f32)fv1 + (f32)fv0;
    *(f32*)(stack + 0xC) = (f32)fv4;
    fs2 = (f32)fv2 + (f32)fv0;
    *(f32*)(stack + 0x10) = (f32)fv3;
    *(f32*)(stack + 0x20) = (f32)fv5;
    *(f32*)(stack + 0x24) = (f32)fv4;
    *(f32*)(stack + 0x28) = (f32)fv3;
    *(f32*)(u8*)arg1 = (f32)fv5;
    *(f32*)((u8*)arg1 + 4) = (f32)fv4;
    *(f32*)((u8*)arg1 + 8) = (f32)fv3;
    if (fs2 < fv6) {
        self = (u32)lbl_1_data_2B24;
        arg1 = 0x273;
        arg2 = (u32)lbl_1_data_2B00;
        VWarning(self, arg1, arg2, arg3);
    }
    fv7 = *(f32*)(u8*)sv1;
    if (fs2 <= fv7) {
    } else {
        fv1 = fs2;
        fv1 = FrSqrt(fv1);
        fv7 = (f32)fs2 * (f32)fv1;
    }
    fv0 = *(f32*)(u8*)sv1;
    if (!(fv7 > fv0)) goto L_00236A88;
    fv4 = *(f32*)((u8*)sv1 + 0x40);
    if (!(fv7 < fv4)) goto L_00236A88;
    fv0 = *(f32*)(stack + 0x20);
    fv2 = *(f32*)(stack + 0x24);
    fv3 = (f32)fv0 / (f32)fv7;
    fv1 = *(f32*)(stack + 0x28);
    fv0 = *(f32*)((u8*)sv1 + 4);
    *(f32*)(stack + 0x14) = (f32)fv3;
    fv2 = (f32)fv2 / (f32)fv7;
    *(f32*)(stack + 0x18) = (f32)fv2;
    fv1 = (f32)fv1 / (f32)fv7;
    *(f32*)(stack + 0x1C) = (f32)fv1;
    if (fv7 > fv0) {
        fv7 = (f32)fv4 - (f32)fv7;
    }
    fv0 = *(f32*)((u8*)sv0 + 0x34);
    fv1 = *(f32*)(stack + 0x14);
    fv2 = (f32)fv7 * (f32)fv0;
    fv6 = *(f32*)((u8*)sv2 + 0x18);
    fv0 = *(f32*)(stack + 0x18);
    fv3 = *(f32*)((u8*)sv2 + 0x1C);
    fv5 = (f32)fv1 - (f32)fv6;
    fv7 = (f32)fv7 * (f32)fv2;
    fv2 = (f32)fv0 - (f32)fv3;
    fv1 = *(f32*)(stack + 0x1C);
    fv4 = *(f32*)((u8*)sv2 + 0x20);
    fv5 = (f32)fv7 * (f32)fv5;
    fv0 = *(f32*)(u8*)sv1;
    fv2 = (f32)fv7 * (f32)fv2;
    fv1 = (f32)fv1 - (f32)fv4;
    fv6 = (f32)fv6 + (f32)fv5;
    fv5 = (f32)fv3 + (f32)fv2;
    fv3 = (f32)fv7 * (f32)fv1;
    *(f32*)(stack + 0x14) = (f32)fv6;
    fv2 = (f32)fv6 * (f32)fv6;
    fv1 = (f32)fv5 * (f32)fv5;
    *(f32*)(stack + 0x18) = (f32)fv5;
    fv3 = (f32)fv4 + (f32)fv3;
    fv1 = (f32)fv2 + (f32)fv1;
    *(f32*)(stack + 0x1C) = (f32)fv3;
    fv2 = (f32)fv3 * (f32)fv3;
    fv1 = (f32)fv2 + (f32)fv1;
    if (fv0 == fv1) goto L_00236A88;
    fv1 = FrSqrt(fv1);
    fv3 = *(f32*)(stack + 0x14);
    fv2 = *(f32*)(stack + 0x18);
    fv0 = *(f32*)(stack + 0x1C);
    fv3 = (f32)fv1 * (f32)fv3;
    fv2 = (f32)fv1 * (f32)fv2;
    fv0 = (f32)fv1 * (f32)fv0;
    *(f32*)((u8*)sv2 + 0x18) = (f32)fv3;
    *(f32*)((u8*)sv2 + 0x1C) = (f32)fv2;
    *(f32*)((u8*)sv2 + 0x20) = (f32)fv0;
L_00236A88:
    fv0 = *(f32*)((u8*)sv2 + 0x20);
    fv2 = *(f32*)((u8*)sv1 + 0x44);
    fv4 = -fv0;
    fv0 = *(f32*)((u8*)sv2 + 0x18);
    fv1 = *(f32*)((u8*)sv2 + 0x1C);
    fv3 = (f32)fv2 * (f32)fv0;
    fv0 = *(f32*)(u8*)sv1;
    fv2 = (f32)fv2 * (f32)fv1;
    fv1 = (f32)fv4;
    *(f32*)(stack + 0x14) = (f32)fv4;
    fv3 = (f32)fv3 - (f32)fv2;
    fv2 = (f32)fv1 * (f32)fv1;
    *(f32*)(stack + 0x18) = (f32)fv3;
    fv1 = (f32)fv3 * (f32)fv3;
    fv1 = (f32)fv2 + (f32)fv1;
    if (fv0 != fv1) {
        fv1 = FrSqrt(fv1);
        fv2 = *(f32*)(stack + 0x14);
        fv0 = *(f32*)(stack + 0x18);
        fv2 = (f32)fv2 * (f32)fv1;
        fv0 = (f32)fv0 * (f32)fv1;
        *(f32*)((u8*)sv2 + 0x24) = (f32)fv2;
        *(f32*)((u8*)sv2 + 0x28) = (f32)fv0;
    }
    fv1 = *(f32*)((u8*)sv2 + 0x24);
    fv0 = *(f32*)(u8*)sv1;
    if (fv1 < fv0) {
        fv1 = *(f32*)((u8*)sv2 + 0x28);
        fv0 = *(f32*)((u8*)sv2 + 0x38);
        if (!(fv1 < fv0)) goto L_00236B3C;
        fv1 = *(f32*)((u8*)sv2 + 0x24);
        fv0 = *(f32*)((u8*)sv2 + 0x28);
        *(f32*)((u8*)sv2 + 0x34) = (f32)fv1;
        *(f32*)((u8*)sv2 + 0x38) = (f32)fv0;
        goto L_00236B3C;
    }
    fv1 = *(f32*)((u8*)sv2 + 0x28);
    fv0 = *(f32*)((u8*)sv2 + 0x30);
    if (!(fv1 < fv0)) goto L_00236B3C;
    fv1 = *(f32*)((u8*)sv2 + 0x24);
    fv0 = *(f32*)((u8*)sv2 + 0x28);
    *(f32*)((u8*)sv2 + 0x2C) = (f32)fv1;
    *(f32*)((u8*)sv2 + 0x30) = (f32)fv0;
L_00236B3C:
    fv4 = *(f32*)((u8*)sv2 + 0x38);
    if (!(fv4 < fs1)) goto L_00236BF0;
    fv0 = *(f32*)((u8*)sv2 + 0x24);
    fv3 = *(f32*)(u8*)sv1;
    if (fv0 > fv3) {
        fv0 = -fs0;
        *(f32*)((u8*)sv2 + 0x38) = (f32)fs1;
        *(f32*)((u8*)sv2 + 0x34) = (f32)fv0;
        goto L_00236BF0;
    }
    fv0 = *(f32*)((u8*)sv0 + 0x38);
    fv1 = *(f32*)((u8*)sv2 + 0x34);
    fv2 = (f32)fv0 * (f32)fv4;
    fv0 = (f32)fv0 * (f32)fv1;
    fv1 = (f32)fv1 + (f32)fv2;
    fv2 = (f32)fv4 - (f32)fv0;
    *(f32*)(stack + 0x14) = (f32)fv1;
    fv1 = (f32)fv1 * (f32)fv1;
    fv0 = (f32)fv2 * (f32)fv2;
    *(f32*)(stack + 0x18) = (f32)fv2;
    fv1 = (f32)fv1 + (f32)fv0;
    if (fv3 == fv1) goto L_00236BB8;
    fv1 = FrSqrt(fv1);
    fv2 = *(f32*)(stack + 0x14);
    fv0 = *(f32*)(stack + 0x18);
    fv2 = (f32)fv2 * (f32)fv1;
    fv0 = (f32)fv0 * (f32)fv1;
    *(f32*)((u8*)sv2 + 0x34) = (f32)fv2;
    *(f32*)((u8*)sv2 + 0x38) = (f32)fv0;
L_00236BB8:
    fv1 = *(f32*)((u8*)sv2 + 0x38);
    if (!(fv1 > fs1)) goto L_00236BD4;
    fv0 = -fs0;
    *(f32*)((u8*)sv2 + 0x38) = (f32)fs1;
    *(f32*)((u8*)sv2 + 0x34) = (f32)fv0;
    goto L_00236BF0;
L_00236BD4:
    fv0 = *(f32*)((u8*)sv2 + 0x28);
    if (!(fv1 > fv0)) goto L_00236BF0;
    fv1 = *(f32*)((u8*)sv2 + 0x24);
    fv0 = *(f32*)((u8*)sv2 + 0x28);
    *(f32*)((u8*)sv2 + 0x34) = (f32)fv1;
    *(f32*)((u8*)sv2 + 0x38) = (f32)fv0;
L_00236BF0:
    fv4 = *(f32*)((u8*)sv2 + 0x30);
    if (!(fv4 < fs1)) goto L_00236C9C;
    fv0 = *(f32*)((u8*)sv2 + 0x24);
    fv3 = *(f32*)(u8*)sv1;
    if (!(fv0 < fv3)) goto L_00236C18;
    *(f32*)((u8*)sv2 + 0x2C) = (f32)fs0;
    *(f32*)((u8*)sv2 + 0x30) = (f32)fs1;
    goto L_00236C9C;
L_00236C18:
    fv0 = *(f32*)((u8*)sv0 + 0x38);
    fv1 = *(f32*)((u8*)sv2 + 0x2C);
    fv2 = (f32)fv0 * (f32)fv4;
    fv0 = (f32)fv0 * (f32)fv1;
    fv1 = (f32)fv1 - (f32)fv2;
    fv2 = (f32)fv4 + (f32)fv0;
    *(f32*)(stack + 0x14) = (f32)fv1;
    fv1 = (f32)fv1 * (f32)fv1;
    fv0 = (f32)fv2 * (f32)fv2;
    *(f32*)(stack + 0x18) = (f32)fv2;
    fv1 = (f32)fv1 + (f32)fv0;
    if (fv3 == fv1) goto L_00236C68;
    fv1 = FrSqrt(fv1);
    fv2 = *(f32*)(stack + 0x14);
    fv0 = *(f32*)(stack + 0x18);
    fv2 = (f32)fv2 * (f32)fv1;
    fv0 = (f32)fv0 * (f32)fv1;
    *(f32*)((u8*)sv2 + 0x2C) = (f32)fv2;
    *(f32*)((u8*)sv2 + 0x30) = (f32)fv0;
L_00236C68:
    fv1 = *(f32*)((u8*)sv2 + 0x30);
    if (!(fv1 > fs1)) goto L_00236C80;
    *(f32*)((u8*)sv2 + 0x2C) = (f32)fs0;
    *(f32*)((u8*)sv2 + 0x30) = (f32)fs1;
    goto L_00236C9C;
L_00236C80:
    fv0 = *(f32*)((u8*)sv2 + 0x28);
    if (!(fv1 > fv0)) goto L_00236C9C;
    fv1 = *(f32*)((u8*)sv2 + 0x24);
    fv0 = *(f32*)((u8*)sv2 + 0x28);
    *(f32*)((u8*)sv2 + 0x2C) = (f32)fv1;
    *(f32*)((u8*)sv2 + 0x30) = (f32)fv0;
L_00236C9C:
    fv1 = *(f32*)((u8*)sv2 + 0x28);
    fv0 = *(f32*)((u8*)sv0 + 0x30);
    if (!(fv1 < fv0)) goto L_00236CDC;
    fv0 = *(f32*)((u8*)sv3 + 0x68);
    *(f32*)((u8*)sv2 + 0x24) = (f32)fv0;
    fv0 = *(f32*)((u8*)sv3 + 0x6C);
    *(f32*)((u8*)sv2 + 0x28) = (f32)fv0;
    fv0 = *(f32*)((u8*)sv3 + 0x70);
    *(f32*)((u8*)sv2 + 0x34) = (f32)fv0;
    fv0 = *(f32*)((u8*)sv3 + 0x74);
    *(f32*)((u8*)sv2 + 0x38) = (f32)fv0;
    fv0 = *(f32*)((u8*)sv3 + 0x78);
    *(f32*)((u8*)sv2 + 0x2C) = (f32)fv0;
    fv0 = *(f32*)((u8*)sv3 + 0x7C);
    *(f32*)((u8*)sv2 + 0x30) = (f32)fv0;
L_00236CDC:
    fv0 = *(f32*)((u8*)sv2 + 0x24);
    self = (u32)stack;
    *(f32*)((u8*)sv3 + 0x68) = (f32)fv0;
    arg1 = sv2 + 0x24;
    fv1 = *(f32*)((u8*)sv1 + 0x48);
    fv0 = *(f32*)((u8*)sv2 + 0x28);
    *(f32*)((u8*)sv3 + 0x6C) = (f32)fv0;
    fv0 = *(f32*)((u8*)sv2 + 0x34);
    *(f32*)((u8*)sv3 + 0x70) = (f32)fv0;
    fv0 = *(f32*)((u8*)sv2 + 0x38);
    *(f32*)((u8*)sv3 + 0x74) = (f32)fv0;
    fv0 = *(f32*)((u8*)sv2 + 0x2C);
    *(f32*)((u8*)sv3 + 0x78) = (f32)fv0;
    fv0 = *(f32*)((u8*)sv2 + 0x30);
    *(f32*)((u8*)sv3 + 0x7C) = (f32)fv0;
    fv1 = fn_1_2365BC(self, arg1, fv1);
    fv2 = *(f32*)((u8*)sv2 + 0x24);
    fs1 = fv1;
    fv0 = *(f32*)(u8*)sv1;
    if (!(fv2 < fv0)) goto L_00236D50;
    fv1 = *(f32*)((u8*)sv1 + 0x48);
    self = (u32)stack;
    arg1 = sv2 + 0x34;
    fv1 = fn_1_2365BC(self, arg1, fv1);
    fv0 = -fs1;
    fv0 = (f32)fv0 / (f32)fv1;
    *(f32*)((u8*)sv2 + 0x3C) = (f32)fv0;
    goto L_00236D68;
L_00236D50:
    fv1 = *(f32*)((u8*)sv1 + 0x48);
    self = (u32)stack;
    arg1 = sv2 + 0x2C;
    fv1 = fn_1_2365BC(self, arg1, fv1);
    fv0 = (f32)fs1 / (f32)fv1;
    *(f32*)((u8*)sv2 + 0x3C) = (f32)fv0;
L_00236D68:
    sv0 = *(u32*)(stack + 0x44);
    sv1 = *(u32*)(stack + 0x40);
    sv2 = *(u32*)(stack + 0x3C);
    sv3 = *(u32*)(stack + 0x38);
    return (f32)fv1;
}
#pragma dont_inline reset

} // extern "C"
