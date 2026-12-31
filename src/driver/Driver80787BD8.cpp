#include <rk_types.h>

extern "C" {
extern u8 spInstance__15ClipInfoManager[];
extern const f32 lbl_1_rodata_150FC;
void __dl__FPv(u32 p);
f32 fn_1_2777D4(u32 self, u32 arg1, f32 farg0);
u32 ClipInfoMgr_calcAreaType8Refs(u32 self, u32 arg1);
}

// The project already matches these. Machine-translated: keep the match, improve the reading.
// from system/ClipInfoMgr.cpp

// 0x80787bd8 (0xCB) | ClipInfo::__ct
extern "C" void ClipInfo_construct(u8* self) {
    *(s32*)(self) = 0;
}

// from system/ClipInfoMgr.cpp

// 0x80787be4 (0x40B) | ClipInfo::__dt
extern "C" void* ClipInfo_destroy(u8* self, s32 flag) {
    if (self != 0 && flag > 0) {
        __dl__FPv((u32)self);
    }
    return self;
}

// 0x80787c24 (0xE0B) | ClipInfo::Init
extern "C" void ClipInfo_init(u8* self, u32 pos, s32 flag, u16 id, s32 area, s32 areaFlag, s32 player, f32 radius, f32 unused, f32 scale) {
    s32 i;
    f32 sq;

    sq = scale * scale;
    *(u32*)(self + 0x00) = pos;
    *(f32*)(self + 0x04) = radius;
    *(f32*)(self + 0x08) = sq;
    *(f32*)(self + 0x0C) = lbl_1_rodata_150FC;
    self[0x20] = 3;
    *(f32*)(self + 0x10) = lbl_1_rodata_150FC;
    self[0x21] = 3;
    *(f32*)(self + 0x14) = lbl_1_rodata_150FC;
    self[0x22] = 3;
    *(f32*)(self + 0x18) = lbl_1_rodata_150FC;
    self[0x23] = 3;
    if (flag != 0) {
        *(u32*)(self + 0x20) |= 0x10101010;
    }
    if (areaFlag != 0) {
        *(u32*)(self + 0x20) |= 0x40404040;
    }
    if (player != -1) {
        for (i = 0; i < 4; i++) {
            if (player != i) {
                self[0x20 + i] |= 0x80;
            }
        }
    }
    *(u16*)(self + 0x1C) = id;
    *(u8*)(self + 0x1E) = (u8)area;
}

// 0x80787d04 (0x14B)
extern "C" f32 fn_1_277950(u32 self, u32 arg1) {
    return fn_1_2777D4(*(u32*)(spInstance__15ClipInfoManager), arg1, *(f32*)(*(u32*)(u8*)self + 4));
}

// from system/ClipInfoMgr.cpp

// 0x80787d18 (0x38B)
extern "C" f32 fn_1_277964(u32 self) {
    f32 fv1, fv0;
    fv1 = *(f32*)((u8*)self + 0xC);
    fv0 = *(f32*)((u8*)self + 0x10);
    if (fv1 > fv0) {
        fv1 = fv0;
    }
    fv0 = *(f32*)((u8*)self + 0x14);
    if (fv1 > fv0) {
        fv1 = fv0;
    }
    fv0 = *(f32*)((u8*)self + 0x18);
    if (!(fv1 > fv0)) return (f32)fv1;
    fv1 = fv0;
    return (f32)fv1;
}

#pragma push
#pragma opt_propagation off
// 0x80787d50 (0x30B)
extern "C" u32 fn_1_27799C(u32 self) {
    u8 area = *(u8*)(self + 0x1e);
    u32 mask = 0xdededede;
    u32 value = *(u32*)(self + 0x20);
    *(u32*)(self + 0x20) = value & mask;
    if (area) return self;
    return (u32)ClipInfoMgr_calcAreaType8Refs(*(u32*)(spInstance__15ClipInfoManager), self);
}

#pragma pop
