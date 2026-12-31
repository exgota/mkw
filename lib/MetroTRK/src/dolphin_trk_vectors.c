// Adapted from the CC0 Petari decompilation (MetroTRK dolphin_trk.c).
// Vector copy and target initialization fragment.
#include "targimpl_local.h"

extern u32 lbl_80386060; // lc_base
extern u32 lbl_80271940[]; // TRK_ISR_OFFSETS
extern u8 gTRKInterruptVectorTable[];
extern void* TRK_memcpy(void* dst, const void* src, size_t n);
extern void TRK_flush_cache(void* addr, size_t n);
extern u32 __TRK_get_MSR_8001F5C0(void);

#define DBAT3U (gTRKCPUState.Extended1.unk48[18])
#define EXCEPTIONMASK_ADDR 0x80000044

static inline u32 TRKTargetTranslate_local(u32 addr) {
    if (addr >= lbl_80386060 && addr < lbl_80386060 + 0x4000 && (DBAT3U & 3) != 0) {
        return addr;
    }
    if ((void*)addr < (void*)0x3000000) {
        return (addr & 0x3FFFFFFF) | 0x80000000;
    } else if ((void*)addr >= (void*)0x10000000 && (void*)addr < (void*)0x1C000000) {
        return (addr & 0x3FFFFFFF) | 0x90000000;
    }
    return addr;
}

static inline void TRK_copy_vector(u32 offset) {
    void* destPtr = (void*)TRKTargetTranslate_local(offset);
    TRK_memcpy(destPtr, (void*)(gTRKInterruptVectorTable + offset), 0x100);
    TRK_flush_cache(destPtr, 0x100);
}

void __TRK_copy_vectors(void) {
    u32 r3 = lbl_80386060;
    u32* isrOffsetPtr;
    int i;
    u32 r29;

    if (r3 <= 0x44 && r3 + 0x4000 > 0x44 && (DBAT3U & 3)) {
        r3 = 0x44;
    } else {
        r3 = EXCEPTIONMASK_ADDR;
    }

    i = 0;
    r29 = *(u32*)r3;
    isrOffsetPtr = lbl_80271940;

    do {
        if ((r29 & (1 << i)) && i != 4) {
            TRK_copy_vector(isrOffsetPtr[i]);
        }

        i++;
    } while (i <= 14);
}

DSError TRKInitializeTarget(void) {
    gTRKState.isStopped = 1;
    gTRKState.msr = __TRK_get_MSR_8001F5C0();
    lbl_80386060 = 0xE0000000;
    return 0;
}
