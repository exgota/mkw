// Adapted from the CC0 Petari MetroTRK Processor/ppc/Generic/targimpl.c.
#include "targimpl_local.h"

u16 TRK_saved_exceptionID_803860A0;
extern u8 gTRKSaveState[0x94];
void TRKExceptionHandler(u16);
void TRKSaveExtended1Block(void);
void TRKPostInterruptEvent(void);
void TRKUARTInterruptHandler(void);

// The transport callback saves LR in the last word of gTRKCPUState (0x42c).
asm void TRKInterruptHandler(u16) {
    // clang-format off
    nofralloc
    mtsrr0 r2
    mtsrr1 r4
    mfsprg r4, 3
    mfcr r2
    mtsprg 3, r2
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, TRKState.msr(r2)
    ori r2, r2, 0x8002
    xori r2, r2, 0x8002
    sync
    mtmsr r2
    sync
    lis r2, TRK_saved_exceptionID_803860A0@h
    ori r2, r2, TRK_saved_exceptionID_803860A0@l
    sth r3, 0(r2)
    cmpwi r3, 0x500
    bne dispatch_exception
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    mflr r3
    stw r3, 0x42c(r2)
    bl TRKUARTInterruptHandler
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    lwz r3, 0x42c(r2)
    mtlr r3
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, TRKState.inputPendingPtr(r2)
    lbz r2, 0(r2)
    cmpwi r2, 0
    beq resume_interrupted_context
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    lbz r2, TRKExceptionStatus.inTRK(r2)
    cmpwi r2, 1
    beq resume_interrupted_context
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    li r3, 1
    stb r3, TRKState.inputActivated(r2)
    b dispatch_exception
resume_interrupted_context:
    lis r2, gTRKSaveState@h
    ori r2, r2, gTRKSaveState@l
    lwz r3, Default_PPC.CR(r2)
    mtcrf 0xff, r3
    lwz r3, Default_PPC.GPR[3](r2)
    lwz r2, Default_PPC.GPR[2](r2)
    rfi
dispatch_exception:
    lis r2, TRK_saved_exceptionID_803860A0@h
    ori r2, r2, TRK_saved_exceptionID_803860A0@l
    lhz r3, 0(r2)
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    lbz r2, TRKExceptionStatus.inTRK(r2)
    cmpwi r2, 0
    bne TRKExceptionHandler
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    stw r0, ProcessorState_PPC.Default.GPR[0](r2)
    stw r1, ProcessorState_PPC.Default.GPR[1](r2)
    mfsprg r0, 1
    stw r0, ProcessorState_PPC.Default.GPR[2](r2)
    sth r3, ProcessorState_PPC.exceptionID(r2)
    sth r3, (ProcessorState_PPC.exceptionID + 2)(r2)
    mfsprg r0, 2
    stw r0, ProcessorState_PPC.Default.GPR[3](r2)
    stmw r4, ProcessorState_PPC.Default.GPR[4](r2)
    mfsrr0 r27
    mflr r28
    mfsprg r29, 3
    mfctr r30
    mfxer r31
    stmw r27, ProcessorState_PPC.Default.PC(r2)
    bl TRKSaveExtended1Block
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    li r3, 1
    stb r3, TRKExceptionStatus.inTRK(r2)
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

asm void TRKExceptionHandler(u16) {
    // clang-format off
    nofralloc
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    sth r3, TRKExceptionStatus.exceptionInfo.exceptionID(r2)
    mfsrr0 r3
    stw r3, TRKExceptionStatus.exceptionInfo.PC(r2)
    lhz r3, TRKExceptionStatus.exceptionInfo.exceptionID(r2)
    cmpwi r3, 0x200
    beq skip_faulting_instruction
    cmpwi r3, 0x300
    beq skip_faulting_instruction
    cmpwi r3, 0x400
    beq skip_faulting_instruction
    cmpwi r3, 0x600
    beq skip_faulting_instruction
    cmpwi r3, 0x700
    beq skip_faulting_instruction
    cmpwi r3, 0x800
    beq skip_faulting_instruction
    cmpwi r3, 0x1000
    beq skip_faulting_instruction
    cmpwi r3, 0x1100
    beq skip_faulting_instruction
    cmpwi r3, 0x1200
    beq skip_faulting_instruction
    cmpwi r3, 0x1300
    beq skip_faulting_instruction
    b return_from_exception
skip_faulting_instruction:
    mfsrr0 r3
    addi r3, r3, 0x4
    mtsrr0 r3
return_from_exception:
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    li r3, 0x1
    stb r3, TRKExceptionStatus.exceptionDetected(r2)
    mfsprg r3, 3
    mtcrf 0xff, r3
    mfsprg r2, 1
    mfsprg r3, 2
    rfi
    // clang-format on
}
