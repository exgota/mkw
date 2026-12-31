// Context restore adapted from the CC0 Petari MetroTRK dolphin_trk_glue.c.
#include <revolution/OS/OSContext.h>
#include <revolution/OS/OSReset.h>

extern void TRKInterruptHandler(u16);

void __TRKreset(void) {
    OSResetSystem(0, 0, 0);
}

asm void TRKLoadContext(OSContext* ctx, u32 value) {
    nofralloc
    lwz r0, OSContext.gprs[0](r3)
    lwz r1, OSContext.gprs[1](r3)
    lwz r2, OSContext.gprs[2](r3)
    lhz r5, OSContext.state(r3)
    rlwinm. r6, r5, 0, 0x1e, 0x1e
    beq restore_nonvolatile
    rlwinm r5, r5, 0, 0x1f, 0x1d
    sth r5, OSContext.state(r3)
    lmw r5, OSContext.gprs[5](r3)
    b restore_special
restore_nonvolatile:
    lmw r13, OSContext.gprs[13](r3)
restore_special:
    mr r31, r3
    mr r3, r4
    lwz r4, OSContext.cr(r31)
    mtcrf 255, r4
    lwz r4, OSContext.lr(r31)
    mtlr r4
    lwz r4, OSContext.ctr(r31)
    mtctr r4
    lwz r4, OSContext.xer(r31)
    mtxer r4
    mfmsr r4
    rlwinm r4, r4, 0, 0x11, 0x0f
    rlwinm r4, r4, 0, 0x1f, 0x1d
    mtmsr r4
    mtsprg 1, r2
    lwz r4, OSContext.gprs[3](r31)
    mtsprg 2, r4
    lwz r4, OSContext.gprs[4](r31)
    mtsprg 3, r4
    lwz r2, OSContext.srr0(r31)
    lwz r4, OSContext.srr1(r31)
    lwz r31, OSContext.gprs[31](r31)
    b TRKInterruptHandler
}
