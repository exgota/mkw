// The functions that follow the static initializer of Driver8078041C.cpp.
#include <rk_types.h>

extern "C" {
extern void* lbl_1_data_1EB28[];

void CalcWorldCB_execCallbackB(u32 self, u32 arg1);
u32 CalcWorldCB_destroy_807828B0(u32 self, s32 flag);
}

// 0x807829c8 (0x8B)
#pragma push
#pragma inline_max_auto_size(0)
extern "C" void CalcWorldCB_execCallbackB_thunk(u32 self, u32 arg1) {
    self = self - 8;
    CalcWorldCB_execCallbackB(self, arg1);
    return;
}
#pragma pop

// 0x807829d0 (0x8B)
#pragma push
#pragma inline_max_auto_size(0)
extern "C" u32 CalcWorldCB_destroy_807829D0(u32 self, u32 arg1) {
    self = self - 8;
    return (u32)CalcWorldCB_destroy_807828B0(self, arg1);
}
#pragma pop

// 0x807829d8 (0x10B)
extern "C" void fn_1_272624(u8* self) {
    *(void**)self = lbl_1_data_1EB28;
}

// 0x807829e8 (0x40B)
extern "C" u32 fn_1_272634(u32 self, s32 flag) {
    if (self != 0 && flag > 0) {
        ::operator delete((void*)self);
    }
    return self;
}

// 0x80782a28 (0x4B)
extern "C" void fn_1_272674() {}

extern "C" {
void* lbl_1_data_1EB28[] = {
    0,
    0,
    (void*)fn_1_272674,
};
}
