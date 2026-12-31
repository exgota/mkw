// Adapted from the CC0 Petari decompilation (MetroTRK targimpl.c).
#include "targimpl_local.h"

typedef unsigned long long u64;

#define SPR_FPECR 1022
#define FP_FPSCR_ACCESS 32
#define FP_FPECR_ACCESS 33

#define INSTR_STW(rSrc, offset, rDest) (0x90000000 | ((rSrc) << 21) | ((rDest) << 16) | (offset))
#define INSTR_LWZ(rDest, offset, rSrc) (0x80000000 | ((rDest) << 21) | ((rSrc) << 16) | (offset))
#define INSTR_MFSPR(rDest, spr) \
    (0x7C000000 | ((rDest) << 21) | (((spr) & 0xFE0) << 6) | (((spr) & 0x1F) << 16) | 0x2A6)
#define INSTR_MTSPR(spr, rSrc) \
    (0x7C000000 | ((rSrc) << 21) | (((spr) & 0xFE0) << 6) | (((spr) & 0x1F) << 16) | 0x3A6)
#define INSTR_STFD(fprSrc, offset, rDest) (0xD8000000 | ((fprSrc) << 21) | ((rDest) << 16) | (offset))
#define INSTR_LFD(fprDest, offset, rSrc) (0xC8000000 | ((fprDest) << 21) | ((rSrc) << 16) | (offset))

typedef struct AccessCode {
    u32 instructions[10];
} AccessCode;

extern const AccessCode lbl_80246FB8;

DSError TRKPPCAccessSpecialReg_80020BF8(void* value, u32* accessFunc, BOOL read);

static inline DSError TRKPPCAccessSPR_inline(void* value, u32 spr, BOOL read) {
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

asm void ReadFPSCR(register void* srcDestPtr) {
    nofralloc
    stwu r1, -0x40(r1)
    stfd f31, 0x10(r1)
    psq_st f31, 0x20(r1), 0, 0
    mffs f31
    stfd f31, 0(r3)
    psq_l f31, 0x20(r1), 0, 0
    lfd f31, 0x10(r1)
    addi r1, r1, 0x40
    blr
}

asm void WriteFPSCR(register void* srcDestPtr) {
    nofralloc
    stwu r1, -0x40(r1)
    stfd f31, 0x10(r1)
    psq_st f31, 0x20(r1), 0, 0
    lfd f31, 0(r3)
    mtfsf 0xff, f31
    psq_l f31, 0x20(r1), 0, 0
    lfd f31, 0x10(r1)
    addi r1, r1, 0x40
    blr
}

DSError TRKPPCAccessFPRegister_80020A30(void* srcDestPtr, u32 fpr, BOOL read) {
    DSError error = 0;
    u32 instructionData1[] = {
        INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP,
        INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP
    };

    if (fpr < FP_FPSCR_ACCESS) {
        if (read) {
            instructionData1[0] = INSTR_STFD(fpr, 0, 3);
        } else {
            instructionData1[0] = INSTR_LFD(fpr, 0, 3);
        }

        error = TRKPPCAccessSpecialReg_80020BF8(srcDestPtr, instructionData1, read);
    } else if (fpr == FP_FPSCR_ACCESS) {
        if (read) {
            ReadFPSCR(srcDestPtr);
        } else {
            WriteFPSCR(srcDestPtr);
        }

        *(u64*)srcDestPtr &= 0xFFFFFFFF;
    } else if (fpr == FP_FPECR_ACCESS) {
        if (!read) {
            *(u32*)srcDestPtr = *((u32*)srcDestPtr + 1);
        }

        error = TRKPPCAccessSPR_inline(srcDestPtr, SPR_FPECR, read);

        if (read) {
            *(u64*)srcDestPtr = (*(u64*)srcDestPtr >> 32) & 0xFFFFFFFF;
        }
    }

    return error;
}
