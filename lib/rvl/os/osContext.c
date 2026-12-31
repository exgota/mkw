#include "osContext.h"

#include <rvl/db/db.h>

#include "osError.h"
#include "osException.h"
#include "osInterrupt.h"


#ifdef __MWERKS__
volatile OSContext* __OSCurrentContext AT_ADDRESS(0x800000d4);
volatile OSContext* __OSFPUContext AT_ADDRESS(0x800000d8);
#else
extern volatile OSContext* __OSCurrentContext;
extern volatile OSContext* __OSFPUContext;
#endif

extern void __RAS_OSDisableInterrupts_begin(void);
extern void __RAS_OSDisableInterrupts_end(void);

#ifdef __CWCC__

static asm void __OSLoadFPUContext(u32 unused, register OSContext* ctx) {
  // clang-format off
  nofralloc

  lhz r5, ctx->state
  clrlwi. r5, r5, 31
  beq _exit
  
  lfd f0, ctx->fpscr_pad
  mtfs f0
  mfspr r5, 0x398
  rlwinm. r5, r5, 3, 31, 31
  beq _load_fprs
  
  psq_l f0, OSContext.psf[0](ctx), 0, 0
  psq_l f1, OSContext.psf[1](ctx), 0, 0
  psq_l f2, OSContext.psf[2](ctx), 0, 0
  psq_l f3, OSContext.psf[3](ctx), 0, 0
  psq_l f4, OSContext.psf[4](ctx), 0, 0
  psq_l f5, OSContext.psf[5](ctx), 0, 0
  psq_l f6, OSContext.psf[6](ctx), 0, 0
  psq_l f7, OSContext.psf[7](ctx), 0, 0
  psq_l f8, OSContext.psf[8](ctx), 0, 0
  psq_l f9, OSContext.psf[9](ctx), 0, 0
  psq_l f10, OSContext.psf[10](ctx), 0, 0
  psq_l f11, OSContext.psf[11](ctx), 0, 0
  psq_l f12, OSContext.psf[12](ctx), 0, 0
  psq_l f13, OSContext.psf[13](ctx), 0, 0
  psq_l f14, OSContext.psf[14](ctx), 0, 0
  psq_l f15, OSContext.psf[15](ctx), 0, 0
  psq_l f16, OSContext.psf[16](ctx), 0, 0
  psq_l f17, OSContext.psf[17](ctx), 0, 0
  psq_l f18, OSContext.psf[18](ctx), 0, 0
  psq_l f19, OSContext.psf[19](ctx), 0, 0
  psq_l f20, OSContext.psf[20](ctx), 0, 0
  psq_l f21, OSContext.psf[21](ctx), 0, 0
  psq_l f22, OSContext.psf[22](ctx), 0, 0
  psq_l f23, OSContext.psf[23](ctx), 0, 0
  psq_l f24, OSContext.psf[24](ctx), 0, 0
  psq_l f25, OSContext.psf[25](ctx), 0, 0
  psq_l f26, OSContext.psf[26](ctx), 0, 0
  psq_l f27, OSContext.psf[27](ctx), 0, 0
  psq_l f28, OSContext.psf[28](ctx), 0, 0
  psq_l f29, OSContext.psf[29](ctx), 0, 0
  psq_l f30, OSContext.psf[30](ctx), 0, 0
  psq_l f31, OSContext.psf[31](ctx), 0, 0

_load_fprs:
  lfd f0, ctx->fpr[0]
  lfd f1, ctx->fpr[1]
  lfd f2, ctx->fpr[2]
  lfd f3, ctx->fpr[3]
  lfd f4, ctx->fpr[4]
  lfd f5, ctx->fpr[5]
  lfd f6, ctx->fpr[6]
  lfd f7, ctx->fpr[7]
  lfd f8, ctx->fpr[8]
  lfd f9, ctx->fpr[9]
  lfd f10, ctx->fpr[10]
  lfd f11, ctx->fpr[11]
  lfd f12, ctx->fpr[12]
  lfd f13, ctx->fpr[13]
  lfd f14, ctx->fpr[14]
  lfd f15, ctx->fpr[15]
  lfd f16, ctx->fpr[16]
  lfd f17, ctx->fpr[17]
  lfd f18, ctx->fpr[18]
  lfd f19, ctx->fpr[19]
  lfd f20, ctx->fpr[20]
  lfd f21, ctx->fpr[21]
  lfd f22, ctx->fpr[22]
  lfd f23, ctx->fpr[23]
  lfd f24, ctx->fpr[24]
  lfd f25, ctx->fpr[25]
  lfd f26, ctx->fpr[26]
  lfd f27, ctx->fpr[27]
  lfd f28, ctx->fpr[28]
  lfd f29, ctx->fpr[29]
  lfd f30, ctx->fpr[30]
  lfd f31, ctx->fpr[31]

_exit:
  blr
  // clang-format on
}

static asm void __OSSaveFPUContext(u32 unused, u32 unused1,
                                 register OSContext* ctx) {
  // clang-format off
  nofralloc
  
  lhz r3, ctx->state
  ori r3, r3, OS_CONTEXT_STATE_FP_SAVED
  sth r3, ctx->state

  stfd f0, ctx->fpr[0]
  stfd f1, ctx->fpr[1]
  stfd f2, ctx->fpr[2]
  stfd f3, ctx->fpr[3]
  stfd f4, ctx->fpr[4]
  stfd f5, ctx->fpr[5]
  stfd f6, ctx->fpr[6]
  stfd f7, ctx->fpr[7]
  stfd f8, ctx->fpr[8]
  stfd f9, ctx->fpr[9]
  stfd f10, ctx->fpr[10]
  stfd f11, ctx->fpr[11]
  stfd f12, ctx->fpr[12]
  stfd f13, ctx->fpr[13]
  stfd f14, ctx->fpr[14]
  stfd f15, ctx->fpr[15]
  stfd f16, ctx->fpr[16]
  stfd f17, ctx->fpr[17]
  stfd f18, ctx->fpr[18]
  stfd f19, ctx->fpr[19]
  stfd f20, ctx->fpr[20]
  stfd f21, ctx->fpr[21]
  stfd f22, ctx->fpr[22]
  stfd f23, ctx->fpr[23]
  stfd f24, ctx->fpr[24]
  stfd f25, ctx->fpr[25]
  stfd f26, ctx->fpr[26]
  stfd f27, ctx->fpr[27]
  stfd f28, ctx->fpr[28]
  stfd f29, ctx->fpr[29]
  stfd f30, ctx->fpr[30]
  stfd f31, ctx->fpr[31]

  mffs f0
  stfd f0, ctx->fpscr_pad
  lfd f0, ctx->fpr[0]
  mfspr r3, 0x398
  rlwinm. r3, r3, 3, 31, 31
  beq _exit

  psq_st f0, OSContext.psf[0](ctx), 0, 0
  psq_st f1, OSContext.psf[1](ctx), 0, 0
  psq_st f2, OSContext.psf[2](ctx), 0, 0
  psq_st f3, OSContext.psf[3](ctx), 0, 0
  psq_st f4, OSContext.psf[4](ctx), 0, 0
  psq_st f5, OSContext.psf[5](ctx), 0, 0
  psq_st f6, OSContext.psf[6](ctx), 0, 0
  psq_st f7, OSContext.psf[7](ctx), 0, 0
  psq_st f8, OSContext.psf[8](ctx), 0, 0
  psq_st f9, OSContext.psf[9](ctx), 0, 0
  psq_st f10, OSContext.psf[10](ctx), 0, 0
  psq_st f11, OSContext.psf[11](ctx), 0, 0
  psq_st f12, OSContext.psf[12](ctx), 0, 0
  psq_st f13, OSContext.psf[13](ctx), 0, 0
  psq_st f14, OSContext.psf[14](ctx), 0, 0
  psq_st f15, OSContext.psf[15](ctx), 0, 0
  psq_st f16, OSContext.psf[16](ctx), 0, 0
  psq_st f17, OSContext.psf[17](ctx), 0, 0
  psq_st f18, OSContext.psf[18](ctx), 0, 0
  psq_st f19, OSContext.psf[19](ctx), 0, 0
  psq_st f20, OSContext.psf[20](ctx), 0, 0
  psq_st f21, OSContext.psf[21](ctx), 0, 0
  psq_st f22, OSContext.psf[22](ctx), 0, 0
  psq_st f23, OSContext.psf[23](ctx), 0, 0
  psq_st f24, OSContext.psf[24](ctx), 0, 0
  psq_st f25, OSContext.psf[25](ctx), 0, 0
  psq_st f26, OSContext.psf[26](ctx), 0, 0
  psq_st f27, OSContext.psf[27](ctx), 0, 0
  psq_st f28, OSContext.psf[28](ctx), 0, 0
  psq_st f29, OSContext.psf[29](ctx), 0, 0
  psq_st f30, OSContext.psf[30](ctx), 0, 0
  psq_st f31, OSContext.psf[31](ctx), 0, 0

_exit:
  blr
  // clang-format on
}


// Symbol: OSSaveFPUContext
asm void OSSaveFPUContext(register OSContext* ctx) {
  nofralloc;
  addi r5, ctx, 0;
  b __OSSaveFPUContext;
}

#endif

#ifdef __CWCC__
asm void OSSetCurrentContext(register OSContext *pContext) {
    nofralloc
    addis r4, r0, -0x8000
    stw pContext, 0xD4(r4)
    clrlwi r5, pContext, 2
    stw r5, 0xC0(r4)
    lwz r5, 0xD8(r4)
    cmpw r5, pContext
    bne disableFPU

    lwz r6, pContext->srr1
    ori r6, r6, 0x2000
    stw r6, pContext->srr1

    mfmsr r6
    ori r6, r6, 2
    mtmsr r6
    blr

disableFPU:
    lwz r6, pContext->srr1
    rlwinm r6, r6, 0, 19, 17
    stw r6, pContext->srr1
    mfmsr r6
    rlwinm r6, r6, 0, 19, 17
    ori r6, r6, 2
    mtmsr r6
    isync
    blr
}

#endif

// Symbol: OSGetCurrentContext
OSContext* OSGetCurrentContext(void) { return (OSContext*)__OSCurrentContext; }

#ifdef __CWCC__

asm u32 OSSaveContext(register OSContext* context) {
    nofralloc
    stmw r13, context->gpr[13]

    mfspr   r0, 0x391
    stw     r0, context->gqr[1]
    mfspr   r0, 0x392
    stw     r0, context->gqr[2]
    mfspr   r0, 0x393
    stw     r0, context->gqr[3]
    mfspr   r0, 0x394
    stw     r0, context->gqr[4]
    mfspr   r0, 0x395
    stw     r0, context->gqr[5]
    mfspr   r0, 0x396
    stw     r0, context->gqr[6]
    mfspr   r0, 0x397
    stw     r0, context->gqr[7]

    mfcr    r0
    stw     r0, context->cr

    mflr    r0
    stw     r0, context->lr
    stw     r0, context->srr0

    mfmsr   r0
    stw     r0, context->srr1

    mfctr   r0
    stw     r0, context->ctr

    mfxer   r0
    stw     r0, context->xer

    stw     r1, context->gpr[1]
    stw     r2, context->gpr[2]

    li      r0, 1
    stw     r0, context->gpr[3]
    li      r3, 0
    blr
}

asm void OSLoadContext(register OSContext* context) {
    nofralloc

    lis r4, OSDisableInterrupts@ha
    lwz r6, context->srr0
    addi r5, r4, OSDisableInterrupts@l
    cmplw r6, r5
    ble notInRAS
    lis r4, OSDisableInterrupts+0xc@ha
    addi r0, r4, OSDisableInterrupts+0xc@l
    cmplw r6, r0
    bge notInRAS
    stw r5, context->srr0

notInRAS:
    lwz r0, context->gpr[0]
    lwz r1, context->gpr[1]
    lwz r2, context->gpr[2]
    lhz r4, context->state
    rlwinm. r5, r4, 0, 30, 30
    beq notexc
    rlwinm  r4, r4, 0, 31, 29
    sth r4, context->state
    lmw r5, context->gpr[5]
    b misc

notexc:
    lmw r13, context->gpr[13]

misc:
    lwz r4, context->gqr[1]
    mtspr 0x391, r4
    lwz r4, context->gqr[2]
    mtspr 0x392, r4
    lwz r4, context->gqr[3]
    mtspr 0x393, r4
    lwz r4, context->gqr[4]
    mtspr 0x394, r4
    lwz r4, context->gqr[5]
    mtspr 0x395, r4
    lwz r4, context->gqr[6]
    mtspr 0x396, r4
    lwz r4, context->gqr[7]
    mtspr 0x397, r4

    lwz r4, context->cr
    mtcr r4
    lwz r4, context->lr
    mtlr r4
    lwz r4, context->ctr
    mtctr r4
    lwz r4, context->xer
    mtxer r4

    mfmsr r4
    rlwinm r4, r4, 0, 17, 15
    rlwinm r4, r4, 0, 31, 29
    mtmsr r4

    lwz r4, context->srr0
    mtsrr0 r4
    lwz r4, context->srr1
    mtsrr1 r4

    lwz r4, context->gpr[4]
    lwz r3, context->gpr[3]
    rfi
}


// Symbol: OSGetStackPointer
asm u32 OSGetStackPointer(void) {
  nofralloc;
  mr r3, r1;
  blr;
}

#endif

#ifdef __CWCC__
asm int OSSwitchFiber(register u32 pc, register u32 newsp) {
    nofralloc
    mflr r0
    mr r5, r1
    stwu r5, -8(newsp)
    mr r1, newsp
    stw r0, 4(r5)
    mtlr pc
    blrl

    lwz r5, 0(r1)
    lwz r0, 4(r5)
    mtlr r0
    mr r1, r5
    blr
}

asm int OSSwitchFiberEx(register u32 arg0, register u32 arg1, register u32 arg2, register u32 arg3, register u32 pc, register u32 newsp) {
    nofralloc
    mflr r0
    mr r9, r1
    stwu r9, -8(newsp)
    mr r1, newsp
    stw r0, 4(r9)
    mtlr pc
    blrl

    lwz r5, 0(r1)
    lwz r0, 4(r5)
    mtlr r0

    mr r1, r5
    blr
}

#endif

// Symbol: OSClearContext
void OSClearContext(OSContext* context) {
  context->mode = 0;
  context->state = 0;
  if (context == __OSFPUContext)
    __OSFPUContext = NULL;
}

#ifdef __CWCC__
asm void OSInitContext(register OSContext* context, register u32 pc, register u32 newsp) {
    nofralloc
    stw     pc,  0x198(context)
    stw     newsp,  context->gpr[1]
    li      r11, 0
    ori     r11, r11, 0x9032
    stw     r11, 0x19C(context)
    li      r0,  0x0
    stw     r0,  0x80(context)
    stw     r0,  0x8C(context)
    stw     r2,  context->gpr[2]
    stw     r13, context->gpr[13]

    stw     r0,  context->gpr[3]
    stw     r0,  context->gpr[4]
    stw     r0,  context->gpr[5]
    stw     r0,  context->gpr[6]
    stw     r0,  context->gpr[7]
    stw     r0,  context->gpr[8]
    stw     r0,  context->gpr[9]
    stw     r0,  context->gpr[10]
    stw     r0,  context->gpr[11]
    stw     r0,  context->gpr[12]

    stw     r0,  context->gpr[14]
    stw     r0,  context->gpr[15]
    stw     r0,  context->gpr[16]
    stw     r0,  context->gpr[17]
    stw     r0,  context->gpr[18]
    stw     r0,  context->gpr[19]
    stw     r0,  context->gpr[20]
    stw     r0,  context->gpr[21]
    stw     r0,  context->gpr[22]
    stw     r0,  context->gpr[23]
    stw     r0,  context->gpr[24]
    stw     r0,  context->gpr[25]
    stw     r0,  context->gpr[26]
    stw     r0,  context->gpr[27]
    stw     r0,  context->gpr[28]
    stw     r0,  context->gpr[29]
    stw     r0,  context->gpr[30]
    stw     r0,  context->gpr[31]
    stw     r0,  context->gqr[0]
    stw     r0,  context->gqr[1]
    stw     r0,  context->gqr[2]
    stw     r0,  context->gqr[3]
    stw     r0,  context->gqr[4]
    stw     r0,  context->gqr[5]
    stw     r0,  context->gqr[6]
    stw     r0,  context->gqr[7]
    b       OSClearContext
}

#endif

// Symbol: OSDumpContext
void OSDumpContext(OSContext* context) {
  OSReport(
      "------------------------- Context 0x%08x -------------------------\n",
      context);
  for (u32 i = 0; i < 16; ++i)
    OSReport("r%-2d  = 0x%08x (%14d)  r%-2d  = 0x%08x (%14d)\n", i,
             context->gpr[i], context->gpr[i], i + 16, context->gpr[i + 16],
             context->gpr[i + 16]);
  OSReport("LR   = 0x%08x                   CR   = 0x%08x\n", context->lr,
           context->cr);
  OSReport("SRR0 = 0x%08x                   SRR1 = 0x%08x\n", context->srr0,
           context->srr1);
  OSReport("\nGQRs----------\n");
  for (u32 i = 0; i < 4; ++i)
    OSReport("gqr%d = 0x%08x \t gqr%d = 0x%08x\n", i, context->gqr[i], i + 4,
             context->gqr[i + 4]);
  u32 i;
  if (context->state & 0x1u) {
    int interrupts = OSDisableInterrupts();
    OSContext* oldCtx = OSGetCurrentContext();
    OSContext newCtx;
    OSClearContext(&newCtx);
    OSSetCurrentContext(&newCtx);
    OSReport("\n\nFPRs----------\n");
    for (i = 0; i < 32; i += 2)
      OSReport("fr%d \t= %d \t fr%d \t= %d\n", i, (u32)context->fpr[i], i + 1,
               (u32)context->fpr[i + 1]);
    OSReport("\n\nPSFs----------\n");
    for (i = 0; i < 32; i += 2)
      OSReport("ps%d \t= 0x%x \t ps%d \t= 0x%x\n", i, (u32)context->psf[i],
               i + 1, (u32)context->psf[i + 1]);
    OSClearContext(&newCtx);
    OSSetCurrentContext(oldCtx);
    OSRestoreInterrupts(interrupts);
  }
  OSReport("\nAddress:      Back Chain    LR Save\n");
  u32* p;
  for (i = 0, p = (u32*)context->gpr[1]; p && (u32)p != 0xffffffff && i++ < 16;
       p = (u32*)*p) {
    OSReport("0x%08x:   0x%08x    0x%08x\n", p, p[0], p[1]);
  }
}

#ifdef __CWCC__
static asm void OSSwitchFPUContext(register u8 ex, register OSContext *pContext) {
    nofralloc
    mfmsr r5
    ori r5, r5, 0x2000
    mtmsr r5
    isync

    lwz r5, 412(pContext)
    ori r5, r5, 0x2000
    mtsrr1 r5

    lis r3, -0x8000
    lwz r5, 0xD8(r3)
    stw pContext, 0xD8(r3)
    cmpw r5, r4
    beq restore

    cmpwi r5, 0
    beq loadFPU
    bl __OSSaveFPUContext

    loadFPU:
        bl __OSLoadFPUContext

    restore:
        lwz     r3, 0x80(pContext)
        mtcr    r3
        lwz     r3, 0x84(pContext)
        mtlr    r3
        lwz     r3, 0x198(pContext)
        mtsrr0  r3
        lwz     r3, 0x88(pContext)
        mtctr   r3
        lwz     r3, 0x8C(pContext)
        mtxer   r3

        lhz r3, pContext->state
        rlwinm r3, r3,0, 31, 29
        sth r3, pContext->state

        lwz r5, 0x14(pContext)
        lwz r3, 0xC(pContext)
        lwz r4, 0x10(pContext)
        rfi
}

void __OSContextInit(void) {
    __OSSetExceptionHandler(7, OSSwitchFPUContext);
    __OSFPUContext = NULL;
    DBPrintf("FPU-unavailable handler installed\n");
}

asm void OSFillFPUContext(register OSContext* context) {
    nofralloc
    mfmsr   r5
    ori     r5, r5, 0x2000
    mtmsr   r5
    isync

    stfd    f0,  context->fpr[0]
    stfd    f1,  context->fpr[1]
    stfd    f2,  context->fpr[2]
    stfd    f3,  context->fpr[3]
    stfd    f4,  context->fpr[4]
    stfd    f5,  context->fpr[5]
    stfd    f6,  context->fpr[6]
    stfd    f7,  context->fpr[7]
    stfd    f8,  context->fpr[8]
    stfd    f9,  context->fpr[9]
    stfd    f10, context->fpr[10]
    stfd    f11, context->fpr[11]
    stfd    f12, context->fpr[12]
    stfd    f13, context->fpr[13]
    stfd    f14, context->fpr[14]
    stfd    f15, context->fpr[15]
    stfd    f16, context->fpr[16]
    stfd    f17, context->fpr[17]
    stfd    f18, context->fpr[18]
    stfd    f19, context->fpr[19]
    stfd    f20, context->fpr[20]
    stfd    f21, context->fpr[21]
    stfd    f22, context->fpr[22]
    stfd    f23, context->fpr[23]
    stfd    f24, context->fpr[24]
    stfd    f25, context->fpr[25]
    stfd    f26, context->fpr[26]
    stfd    f27, context->fpr[27]
    stfd    f28, context->fpr[28]
    stfd    f29, context->fpr[29]
    stfd    f30, context->fpr[30]
    stfd    f31, context->fpr[31]
    mffs    f0
    stfd    f0,  0x190(context)
    lfd     f0,  context->fpr[0]
    mfspr   r5, 0x398
    rlwinm. r5, r5, 3, 31, 31
    bc      12, 2, _return
    psq_st  f0, OSContext.psf[0](context), 0, 0
    psq_st  f1, OSContext.psf[1](context), 0, 0
    psq_st  f2, OSContext.psf[2](context), 0, 0
    psq_st  f3, OSContext.psf[3](context), 0, 0
    psq_st  f4, OSContext.psf[4](context), 0, 0
    psq_st  f5, OSContext.psf[5](context), 0, 0
    psq_st  f6, OSContext.psf[6](context), 0, 0
    psq_st  f7, OSContext.psf[7](context), 0, 0
    psq_st  f8, OSContext.psf[8](context), 0, 0
    psq_st  f9, OSContext.psf[9](context), 0, 0
    psq_st  f10, OSContext.psf[10](context), 0, 0
    psq_st  f11, OSContext.psf[11](context), 0, 0
    psq_st  f12, OSContext.psf[12](context), 0, 0
    psq_st  f13, OSContext.psf[13](context), 0, 0
    psq_st  f14, OSContext.psf[14](context), 0, 0
    psq_st  f15, OSContext.psf[15](context), 0, 0
    psq_st  f16, OSContext.psf[16](context), 0, 0
    psq_st  f17, OSContext.psf[17](context), 0, 0
    psq_st  f18, OSContext.psf[18](context), 0, 0
    psq_st  f19, OSContext.psf[19](context), 0, 0
    psq_st  f20, OSContext.psf[20](context), 0, 0
    psq_st  f21, OSContext.psf[21](context), 0, 0
    psq_st  f22, OSContext.psf[22](context), 0, 0
    psq_st  f23, OSContext.psf[23](context), 0, 0
    psq_st  f24, OSContext.psf[24](context), 0, 0
    psq_st  f25, OSContext.psf[25](context), 0, 0
    psq_st  f26, OSContext.psf[26](context), 0, 0
    psq_st  f27, OSContext.psf[27](context), 0, 0
    psq_st  f28, OSContext.psf[28](context), 0, 0
    psq_st  f29, OSContext.psf[29](context), 0, 0
    psq_st  f30, OSContext.psf[30](context), 0, 0
    psq_st  f31, OSContext.psf[31](context), 0, 0

_return:
    blr
}

#endif
