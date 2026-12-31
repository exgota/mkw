// Adapted from the CC0 Xenoblade decompilation (MetroTRK targimpl.c / ppc_mem.h).
#include "targimpl_local.h"

u32 __TRK_get_MSR_8001F5C0(void);
void __TRK_set_MSR_8001F5C8(u32 val);

static inline u8 ppc_readbyte1(const u8* ptr) {
    u32* alignedPtr = (u32*)((u32)ptr & ~3);
    return (u8)(*alignedPtr >> ((3 - ((u32)ptr - (u32)alignedPtr)) << 3));
}

static inline void ppc_writebyte1(u8* ptr, u8 val) {
    u32* alignedPtr = (u32*)((u32)ptr & ~3);
    u32 v = *alignedPtr;
    u32 mask = 0xff << ((3 - ((u32)ptr - (u32)alignedPtr)) << 3);
    u32 shift = (3 - ((u32)ptr - (u32)alignedPtr)) << 3;
    *alignedPtr = (v & ~mask) | (mask & (val << shift));
}

void TRK_ppc_memcpy(void* dest, const void* src, int n, u32 param_4, u32 param_5) {
    u32 msr;
    u8* srcTemp = (u8*)src;
    u8* destTemp = (u8*)dest;

    msr = __TRK_get_MSR_8001F5C0();

    while (n != 0) {
        u8 val;
        __TRK_set_MSR_8001F5C8(param_5);
        val = ppc_readbyte1(srcTemp);
        asm { sync }

        __TRK_set_MSR_8001F5C8(param_4);
        ppc_writebyte1(destTemp, val);
        asm { sync }

        srcTemp++;
        destTemp++;
        n--;
    }

    __TRK_set_MSR_8001F5C8(msr);
}
