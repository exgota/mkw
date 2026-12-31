// Adapted from the CC0 Petari decompilation (RVL_SDK/os/OS.c).
#include <revolution/OS.h>

#ifdef __CWCC__

extern void __OSDBINTSTART(void);
extern void __OSDBINTEND(void);
extern void __OSDBJUMPDEST(void);
extern void __OSDBJUMPSTART(void);
extern void __OSDBJUMPEND(void);
extern void __OSEVStart(void);
extern void __DBVECTOR(void);
extern void __OSEVSetNumber(void);
extern void __OSEVEnd(void);
extern OSExceptionHandler* __OSExceptionTable;

static asm void __OSDBIntegrator(void) {
    // clang-format off
    nofralloc
entry __OSDBINTSTART
    li r5, 0x40
    mflr r3
    stw r3, 0xC(r5)
    lwz r3, 0x8(r5)
    oris r3, r3, 0x8000
    mtlr r3
    li r3, 0x30
    mtmsr r3
    blr
entry __OSDBINTEND
    // clang-format on
}

static asm void __OSDBJump(void) {
    // clang-format off
    nofralloc
entry __OSDBJUMPSTART
    bla __OSDBJUMPDEST
entry __OSDBJUMPEND
    // clang-format on
}

OSExceptionHandler __OSSetExceptionHandler(u8 ex, OSExceptionHandler handler) {
    OSExceptionHandler cur;
    cur = __OSExceptionTable[ex];
    __OSExceptionTable[ex] = handler;
    return cur;
}

OSExceptionHandler __OSGetExceptionHandler(u8 ex) {
    return __OSExceptionTable[ex];
}

static asm void OSExceptionVector(void) {
    // clang-format off
    nofralloc
entry __OSEVStart
    mtsprg 0, r4
    lwz r4, 0xC0
    stw r3, 12(r4)
    mfsprg r3, 0
    stw r3, 16(r4)
    stw r5, 20(r4)
    lhz r3, 418(r4)
    ori r3, r3, 2
    sth r3, 418(r4)

    mfcr r3
    stw r3, 128(r4)
    mflr r3
    stw r3, 132(r4)
    mfctr r3
entry __OSDBJUMPDEST
    stw r3, 136(r4)
    mfxer r3
    stw r3, 140(r4)
    mfsrr0 r3
    stw r3, 408(r4)
    mfsrr1 r3
    stw r3, 412(r4)
    mr r5, r3

entry __DBVECTOR
    nop

    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3

entry __OSEVSetNumber
    addi r3, 0, 0

    lwz r4, 0xD4
    rlwinm. r5, r5, 0, 30, 30
    bne recover
    addis r5, 0, OSDefaultExceptionHandler@ha
    addi r5, r5, OSDefaultExceptionHandler@l
    mtsrr0 r5
    rfi

recover:
    rlwinm r5, r3, 2, 22, 29
    lwz r5, 0x3000(r5)
    mtsrr0 r5

    rfi

entry __OSEVEnd
    nop
    // clang-format on
}

asm void OSDefaultExceptionHandler(register u8 exception, register OSContext* context) {
    // clang-format off
    nofralloc
    stw r0, 0(context)
    stw r1, 4(context)
    stw r2, 8(context)
    stmw r6, 0x18(context)

    mfspr r0, 0x391
    stw r0, 0x1A8(context)

    mfspr r0, 0x392
    stw r0, 0x1AC(context)

    mfspr r0, 0x393
    stw r0, 0x1B0(context)

    mfspr r0, 0x394
    stw r0, 0x1B4(context)

    mfspr r0, 0x395
    stw r0, 0x1B8(context)

    mfspr r0, 0x396
    stw r0, 0x1BC(context)

    mfspr r0, 0x397
    stw r0, 0x1C0(context)

    mfdsisr r5
    mfdar r6
    stwu r1, -8(r1)
    b __OSUnhandledException
    // clang-format on
}

void __OSPSInit(void) {
    PPCMthid2(PPCMfhid2() | 0xA0000000);
    ICFlashInvalidate();
    __sync();

    asm {
        li r3, 0
        mtspr 0x390, r3
        mtspr 0x391, r3
        mtspr 0x392, r3
        mtspr 0x393, r3
        mtspr 0x394, r3
        mtspr 0x395, r3
        mtspr 0x396, r3
        mtspr 0x397, r3
    }
}

#endif
