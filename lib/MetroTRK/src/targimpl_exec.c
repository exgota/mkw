// Adapted from the CC0 Petari decompilation (MetroTRK targimpl.c).
#include "targimpl_local.h"

typedef struct CommandReply {
    u32 length;
    u8 commandID;
    u32 PC;
    u32 instruction;
    u32 exceptionID;
    u32 threadCount;
    u32 threadIndex;
    u8 pad[0x24];
} CommandReply;

#define INSTR_STW(rSrc, offset, rDest) (0x90000000 | (rSrc << 21) | (rDest << 16) | offset)
#define INSTR_LWZ(rDest, offset, rSrc) (0x80000000 | (rDest << 21) | (rSrc << 16) | offset)
#define INSTR_PSQ_ST(psr, offset, rDest, w, gqr) \
    (0xF0000000 | (psr << 21) | (rDest << 16) | (w << 15) | (gqr << 12) | offset)
#define INSTR_PSQ_L(psr, offset, rSrc, w, gqr) \
    (0xE0000000 | (psr << 21) | (rSrc << 16) | (w << 15) | (gqr << 12) | offset)
#define INSTR_MFSPR(rDest, spr) \
    (0x7C000000 | (rDest << 21) | ((spr & 0xFE0) << 6) | ((spr & 0x1F) << 16) | 0x2A6)
#define INSTR_MTSPR(spr, rSrc) \
    (0x7C000000 | (rSrc << 21) | ((spr & 0xFE0) << 6) | ((spr & 0x1F) << 16) | 0x3A6)

void TRKTargetSetStopped(u32 stopped);
DSError TRKDoNotifyStopped(int cmdId);
void* TRK_memset(void* dest, int val, size_t count);
void TRK_flush_cache(u32 addr, u32 length);
DSError HandleOpenFileSupportRequest(const char* path, u8 mode, u32* handle, int* ioResult);
DSError HandleCloseFileSupportRequest(int handle, int* ioResult);
DSError HandlePositionFileSupportRequest(u32 handle, u32* offset, u8 origin, int* ioResult);
DSError TRK_SuppAccessFile(u32 handle, u8* data, size_t* count, int* ioResult, BOOL needReply,
                           BOOL read);
void GetThreadInfo(u32* threadCount, u32* threadIndex);
DSError TRKPPCAccessSpecialReg_80020BF8(void* value, u32* accessFunc, BOOL read);
BOOL TRKTargetCheckStep(void);

static inline DSError TRKTargetEnableTrace(BOOL val) {
    if (val) {
        gTRKCPUState.Extended1.unk48[2] = (gTRKCPUState.Extended1.unk48[2] | 0x400);
    } else {
        gTRKCPUState.Extended1.unk48[2] = (gTRKCPUState.Extended1.unk48[2] & ~0x400);
    }
    return 0;
}

static inline BOOL TRKTargetStepDone(void) {
    BOOL result = 1;

    if (lbl_802A63D4.active && ((u16)gTRKCPUState.exceptionID) == 0xd00) {
        switch (lbl_802A63D4.type) {
        case DSSTEP_IntoCount:
            if (lbl_802A63D4.count > 0) {
                result = 0;
            }
            break;
        case DSSTEP_IntoRange:
            if (gTRKCPUState.Default.PC >= lbl_802A63D4.rangeStart &&
                gTRKCPUState.Default.PC <= lbl_802A63D4.rangeEnd) {
                result = 0;
            }
            break;
        default:
            break;
        }
    }

    return result;
}

static inline DSError TRKTargetDoStep(void) {
    lbl_802A63D4.active = 1;
    TRKTargetEnableTrace(1);

    if (lbl_802A63D4.type == DSSTEP_IntoCount || lbl_802A63D4.type == DSSTEP_OverCount) {
        lbl_802A63D4.count--;
    }

    TRKTargetSetStopped(0);
    return 0;
}

DSError TRKTargetInterrupt(TRKEvent* event) {
    DSError error = 0;

    switch (event->eventType) {
    case 3:
    case 4:
        if (TRKTargetCheckStep() == 0) {
            TRKTargetSetStopped(1);
            error = TRKDoNotifyStopped(0x90);
        }
        break;
    default:
        break;
    }

    return error;
}

DSError TRKTargetAddStopInfo(MessageBuffer* b) {
    CommandReply reply;
    u32 instruction;
    u32 threadCount;
    u32 threadIndex;
    DSError error;
    int i;

    TRK_memset(&reply, 0, 0x40);
    reply.length = 0xD4;
    reply.commandID = 0x90;
    reply.PC = gTRKCPUState.Default.PC;
    GetThreadInfo(&threadCount, &threadIndex);
    reply.threadCount = threadCount;
    reply.threadIndex = threadIndex;
    TRKTargetReadInstruction(&instruction, gTRKCPUState.Default.PC);
    reply.instruction = instruction;
    reply.exceptionID = gTRKCPUState.exceptionID & 0xFFFF;
    error = TRKAppendBuffer_ui8(b, (u8*)&reply, 0x40);

    if (error == 0) {
        for (i = 0; i < 32; i++) {
            error = TRKAppendBuffer1_ui32(b, gTRKCPUState.Default.GPR[i]);
        }
        error = TRKAppendBuffer1_ui32(b, gTRKCPUState.Default.PC);
        error = TRKAppendBuffer1_ui32(b, gTRKCPUState.Default.LR);
        error = TRKAppendBuffer1_ui32(b, gTRKCPUState.Default.CR);
        error = TRKAppendBuffer1_ui32(b, gTRKCPUState.Default.CTR);
        error = TRKAppendBuffer1_ui32(b, gTRKCPUState.Default.XER);
    }

    return error;
}

void TRKTargetAddExceptionInfo(MessageBuffer* b) {
    CommandReply reply;
    u32 instruction;

    TRK_memset(&reply, 0, 0x40);
    reply.length = 0x40;
    reply.commandID = 0x91;
    reply.PC = gTRKExceptionStatus.exceptionInfo.PC;
    TRKTargetReadInstruction(&instruction, gTRKExceptionStatus.exceptionInfo.PC);
    reply.instruction = instruction;
    reply.exceptionID = gTRKExceptionStatus.exceptionInfo.exceptionID;
    TRKAppendBuffer_ui8(b, (u8*)&reply, 0x40);
}

BOOL TRKTargetCheckStep(void) {
    if (lbl_802A63D4.active) {
        TRKTargetEnableTrace(0);

        if (TRKTargetStepDone()) {
            lbl_802A63D4.active = 0;
        } else {
            TRKTargetDoStep();
        }
    }

    return lbl_802A63D4.active;
}

DSError TRKTargetSingleStep(u32 count, BOOL stepOver) {
    DSError error = 0;

    if (stepOver) {
        error = 0x703;
    } else {
        lbl_802A63D4.type = DSSTEP_IntoCount;
        lbl_802A63D4.count = count;
        error = TRKTargetDoStep();
    }

    return error;
}

DSError TRKTargetStepOutOfRange(u32 rangeStart, u32 rangeEnd, BOOL stepOver) {
    DSError error = 0;

    if (stepOver) {
        error = 0x703;
    } else {
        lbl_802A63D4.type = DSSTEP_IntoRange;
        lbl_802A63D4.rangeStart = rangeStart;
        lbl_802A63D4.rangeEnd = rangeEnd;
        error = TRKTargetDoStep();
    }

    return error;
}

u32 TRKTargetGetPC(void) {
    return gTRKCPUState.Default.PC;
}

DSError TRKTargetSupportRequest(void) {
    int ioResult;
    size_t* length;
    int commandId;
    DSError error;
    u32 position;
    TRKEvent event;

    commandId = gTRKCPUState.Default.GPR[3];
    if (commandId != 0xD1 && commandId != 0xD0 && commandId != 0xD2 && commandId != 0xD3 &&
        commandId != 0xD4) {
        TRKConstructEvent(&event, 4);
        TRKPostEvent(&event);
        return 0;
    } else if (commandId == 0xD2) {
        error = HandleOpenFileSupportRequest((const char*)gTRKCPUState.Default.GPR[4],
                                             gTRKCPUState.Default.GPR[5],
                                             (u32*)gTRKCPUState.Default.GPR[6], &ioResult);

        if (ioResult == 0 && error != 0) {
            ioResult = 1;
        }

        gTRKCPUState.Default.GPR[3] = ioResult;
    } else if (commandId == 0xD3) {
        error = HandleCloseFileSupportRequest(gTRKCPUState.Default.GPR[4], &ioResult);

        if (ioResult == 0 && error != 0) {
            ioResult = 1;
        }

        gTRKCPUState.Default.GPR[3] = ioResult;
    } else if (commandId == 0xD4) {
        position = *(u32*)gTRKCPUState.Default.GPR[5];
        error = HandlePositionFileSupportRequest(gTRKCPUState.Default.GPR[4], &position,
                                                 gTRKCPUState.Default.GPR[6], &ioResult);

        if (ioResult == 0 && error != 0) {
            ioResult = 1;
        }

        gTRKCPUState.Default.GPR[3] = ioResult;
        *(u32*)gTRKCPUState.Default.GPR[5] = position;
    } else {
        length = (size_t*)gTRKCPUState.Default.GPR[5];
        error = TRK_SuppAccessFile(gTRKCPUState.Default.GPR[4], (u8*)gTRKCPUState.Default.GPR[6],
                                   length, &ioResult, 1, commandId == 0xD1);

        if (ioResult == 0 && error != 0) {
            ioResult = 1;
        }

        gTRKCPUState.Default.GPR[3] = ioResult;

        if (commandId == 0xD1) {
            TRK_flush_cache(gTRKCPUState.Default.GPR[6], *length);
        }
    }

    gTRKCPUState.Default.PC += 4;
    return error;
}

BOOL TRKTargetStopped(void) {
    return gTRKState.isStopped;
}

void TRKTargetSetStopped(u32 stopped) {
    gTRKState.isStopped = stopped;
}

u32 TRKTargetStop(void) {
    gTRKState.isStopped = 1;
    return 0;
}

/* Named so that the unsplit register routines after this unit can reach them. */
typedef struct AccessCode {
    u32 instructions[10];
} AccessCode;

const AccessCode lbl_80246FB8 = {{INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP,
                                  INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP}};
const AccessCode lbl_80246FE0 = {{INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP,
                                  INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP}};

DSError TRKPPCAccessSPR_80020864(void* value, u32 spr, BOOL read) {
    AccessCode code = lbl_80246FB8;

    if (read) {
        code.instructions[0] = INSTR_MFSPR(4, spr);
        code.instructions[1] = INSTR_STW(4, 0, 3);
    } else {
        code.instructions[0] = INSTR_LWZ(4, 0, 3);
        code.instructions[1] = INSTR_MTSPR(spr, 4);
    }

    return TRKPPCAccessSpecialReg_80020BF8(value, code.instructions, read);
}

DSError TRKPPCAccessPairedSingleRegister_80020940(void* value, u32 psr, BOOL read) {
    AccessCode code = lbl_80246FE0;

    if (read) {
        code.instructions[0] = INSTR_PSQ_ST(psr, 0, 3, 0, 0);
    } else {
        code.instructions[0] = INSTR_PSQ_L(psr, 0, 3, 0, 0);
    }

    return TRKPPCAccessSpecialReg_80020BF8(value, code.instructions, read);
}
