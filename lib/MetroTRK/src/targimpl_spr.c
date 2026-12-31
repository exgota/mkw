// Adapted from the CC0 Petari decompilation (MetroTRK targimpl.c).
#include "targimpl_local.h"

void TRK_flush_cache(void* addr, u32 length);

DSError TRKPPCAccessSpecialReg_80020BF8(void* value, u32* accessFunc, BOOL read) {
    typedef void (*AccessFunc)(void*, void*);

    accessFunc[9] = INSTR_BLR;
    TRK_flush_cache(accessFunc, 0x28);
    ((AccessFunc)accessFunc)(value, lbl_802A6480);

    return 0;
}

void TRKTargetSetInputPendingPtr(void* ptr) {
    gTRKState.inputPendingPtr = ptr;
}

void GetThreadInfo(u32* threadCount, u32* threadIndex) {
    u32 count;
    u32 thread;

    *threadCount = 1;
    *threadIndex = 0;
    thread = *(u32*)0x800000DC;

    if (thread == 0xFFFFFFFF || thread == 0 || thread == 0x80000000) {
        return;
    }

    count = 0;
    while (thread != 0) {
        if (thread == *(u32*)0x800000E4) {
            *threadIndex = count;
        }
        thread = *(u32*)(thread + 0x2FC) | 0x80000000;
        count++;
        if (thread == 0xFFFFFFFF || thread == 0 || thread == 0x80000000) {
            break;
        }
    }
    *threadCount = count;
}

// Assembly in the original too: each one is a trap that the debugger catches.
asm DSError TRKAccessFile(void) {
    nofralloc
    twi 31, r0, 0
    blr
}

// Nothing calls these three, so the linker has to be told to keep them.
#pragma force_active on
asm DSError TRKOpenFile(void) {
    nofralloc
    twi 31, r0, 0
    blr
}

asm DSError TRKCloseFile(void) {
    nofralloc
    twi 31, r0, 0
    blr
}

asm DSError TRKPositionFile(void) {
    nofralloc
    twi 31, r0, 0
    blr
}
#pragma force_active reset
