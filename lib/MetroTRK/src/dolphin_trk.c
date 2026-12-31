// Adapted from the CC0 Petari decompilation (MetroTRK dolphin_trk.c).
// Address translation fragment (precedes __TRK_copy_vectors).
#include "targimpl_local.h"

u32 lbl_80386060; // lc_base
extern void EnableEXI2Interrupts(void);

#define DBAT3U (gTRKCPUState.Extended1.unk48[18])

void EnableMetroTRKInterrupts(void) { EnableEXI2Interrupts(); }

u32 TRKTargetTranslate(u32 addr) {
    if (addr >= lbl_80386060 && addr < lbl_80386060 + 0x4000 && (DBAT3U & 3) != 0) {
        return addr;
    }
    if (addr < 0x3000000) {
        return (addr & 0x3FFFFFFF) | 0x80000000;
    } else if (addr < 0x10000000) {
        return addr;
    } else if (addr < 0x1C000000) {
        return (addr & 0x3FFFFFFF) | 0x90000000;
    }
    return addr;
}
