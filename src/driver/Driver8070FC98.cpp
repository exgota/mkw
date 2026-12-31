#include <rk_types.h>

extern "C" bool AudioRSARPlayer_isDemo();
extern "C" f32 lbl_1_rodata_12760;
extern "C" f32 lbl_1_rodata_12764;

// Audio::ItemAlterationMgr::Init
extern "C" void AudioItemAlterationMgr_init(u32 self) {
    f32 finalValue, initial;
    if (!AudioRSARPlayer_isDemo()) {
        initial = lbl_1_rodata_12760;
        u32 state = 3;
        finalValue = lbl_1_rodata_12764;
        *(u32*)((u8*)self + 0x10) = state;
        *(f32*)((u8*)self + 0x20) = initial;
        *(f32*)((u8*)self + 0x24) = initial;
        *(f32*)((u8*)self + 0x28) = finalValue;
    }
}

#pragma push
#pragma optimize_tail_call off
// Audio::ItemAlterationMgr::IsDemo
extern "C" bool AudioItemAlterationMgr_isDemo() {
    return AudioRSARPlayer_isDemo();
}
#pragma pop
