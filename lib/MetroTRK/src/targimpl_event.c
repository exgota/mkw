// Adapted from the CC0 Petari decompilation (MetroTRK targimpl.c).
#include "targimpl_local.h"

void TRKRestoreExtended1Block(void);
void TRKInterruptHandlerEnableInterrupts(void);

void TRKPostInterruptEvent(void) {
    int eventType;
    int instruction;
    TRKEvent event;

    if (gTRKState.inputActivated) {
        gTRKState.inputActivated = 0;
    } else {
        switch ((u16)gTRKCPUState.exceptionID) {
        case 0x700:
        case 0xd00:
            TRKTargetReadInstruction(&instruction, gTRKCPUState.Default.PC);

            if (instruction == 0xfe00000) {
                eventType = 5;
            } else {
                eventType = 3;
            }
            break;
        default:
            eventType = 4;
            break;
        }

        TRKConstructEvent(&event, eventType);
        TRKPostEvent(&event);
    }
}

asm void TRKSwapAndGo(void) {
    // clang-format off
    nofralloc
    lis r3, gTRKState@h
    ori r3, r3, gTRKState@l
    stmw r0, TRKState.gpr[0](r3)
    mfmsr r0
    stw r0, TRKState.msr(r3)
    mflr r0
    stw r0, TRKState.lr(r3)
    mfctr r0
    stw r0, TRKState.ctr(r3)
    mfxer r0
    stw r0, TRKState.xer(r3)
    mfdsisr r0
    stw r0, TRKState.dsisr(r3)
    mfdar r0
    stw r0, TRKState.dar(r3)
    li r1, -0x7ffe
    nor r1, r1, r1
    mfmsr r3
    and r3, r3, r1
    mtmsr r3
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, TRKState.inputPendingPtr(r2)
    lbz r2, 0(r2)
    cmpwi r2, 0
    beq restore_context
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    li r3, 1
    stb r3, TRKState.inputActivated(r2)
    b TRKInterruptHandlerEnableInterrupts
restore_context:
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    li r3, 0
    stb r3, TRKExceptionStatus.inTRK(r2)
    bl TRKRestoreExtended1Block
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    lmw r27, ProcessorState_PPC.Default.PC(r2)
    mtsrr0 r27
    mtlr r28
    mtcrf 0xff, r29
    mtctr r30
    mtxer r31
    lmw r3, ProcessorState_PPC.Default.GPR[3](r2)
    lwz r0, ProcessorState_PPC.Default.GPR[0](r2)
    lwz r1, ProcessorState_PPC.Default.GPR[1](r2)
    lwz r2, ProcessorState_PPC.Default.GPR[2](r2)
    rfi
    // clang-format on
}

asm void TRKInterruptHandlerEnableInterrupts(void) {
    // clang-format off
    nofralloc
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r0, TRKState.msr(r2)
    sync
    mtmsr r0
    sync
    lwz r0, TRKState.lr(r2)
    mtlr r0
    lwz r0, TRKState.ctr(r2)
    mtctr r0
    lwz r0, TRKState.xer(r2)
    mtxer r0
    lwz r0, TRKState.dsisr(r2)
    mtdsisr r0
    lwz r0, TRKState.dar(r2)
    mtdar r0
    lmw r3, TRKState.gpr[3](r2)
    lwz r0, TRKState.gpr[0](r2)
    lwz r1, TRKState.gpr[1](r2)
    lwz r2, TRKState.gpr[2](r2)
    b TRKPostInterruptEvent
    // clang-format on
}
