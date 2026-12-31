#include "osInterrupt.h"

#include <hardware.h>
#include <string.h>

#include "osException.h"

static __OSInterruptHandler* OSInterruptHandlerTable;
static u32 OSInterruptPrioTable[] = {
    0x00000100, 0x00000040, 0xf8000000, 0x00000200, 0x00000080, 0x00000010,
    0x00003000, 0x00000020, 0x03ff8c00, 0x04000000, 0x00004000, 0xffffffff,
};

#define OS_INTERRUPTTABLE_ADDR 0x3040
#define OS_INTERRUPTMASK_ADDR 0x00C4
#define OS_UINTERRUPTMASK_ADDR 0x00C8

/* static */ void ExternalInterruptHandler(register u8 exception,
                                     register OSContext* context);

#ifdef __CWCC__

// Symbol: OSDisableInterrupts
asm int OSDisableInterrupts(void) {
  nofralloc;
  mfmsr r3;
  rlwinm r4, r3, 0, 0x11, 0xf;
  mtmsr r4;
  rlwinm r3, r3, 0x11, 0x1f, 0x1f;
  blr;
}

// Symbol: OSEnableInterrupts
asm int OSEnableInterrupts(void) {
  nofralloc;
  mfmsr r3;
  ori r4, r3, 0x8000;
  mtmsr r4;
  rlwinm r3, r3, 0x11, 0x1f, 0x1f;
  blr;
}

// Symbol: OSRestoreInterrupts
asm int OSRestoreInterrupts(int level) {
  nofralloc;
  cmpwi r3, 0;
  mfmsr r4;
  beq _disable;
  ori r5, r4, 0x8000;
  b _restore;
_disable:
  rlwinm r5, r4, 0, 0x11, 0xf;
_restore:
  mtmsr r5;
  rlwinm r3, r4, 0x11, 0x1f, 0x1f;
  blr;
}

#endif

// Symbol: __OSSetInterruptHandler
__OSInterruptHandler __OSSetInterruptHandler(s16 interrupt,
                                             __OSInterruptHandler handler) {
  __OSInterruptHandler old = OSInterruptHandlerTable[interrupt];
  OSInterruptHandlerTable[interrupt] = handler;
  return old;
}

// Symbol: __OSGetInterruptHandler
__OSInterruptHandler __OSGetInterruptHandler(s16 interrupt) {
  return OSInterruptHandlerTable[interrupt];
}

inline void* OSPhysicalToCached(u32 addr) { return (void*)(addr + 0x80000000); }

// Symbol: __OSInterruptInit
void __OSInterruptInit(void) {
  OSInterruptHandlerTable = (__OSInterruptHandler*)OSPhysicalToCached(0x3040);
  memset((void*)OSInterruptHandlerTable, 0, 32 * sizeof(__OSInterruptHandler));
  *(u32*)OSPhysicalToCached(0x00C4) = 0;
  *(u32*)OSPhysicalToCached(0x00C8) = 0;
  __PIRegs[0x004 / 4] = 0xf0;
  __ACRRegs[0x034 / 4] = 0x40000000;
  __OSMaskInterrupts(0xfffffff0u);
  __OSSetExceptionHandler(4, ExternalInterruptHandler);
}

/* static */ u32 SetInterruptMask(u32 type, u32 mask) {
  u32 miMask;
  u32 dspMask;
  u32 aiMask;
  u32 exi0Mask, exi1Mask, exi2Mask;
  u32 piMask;

  switch (__cntlzw(type)) {
  case 0:
  case 1:
  case 2:
  case 3:
  case 4:
    miMask = 0;
    if (!(mask & (0x80000000u >> 0)))
      miMask |= 0x0001;
    if (!(mask & (0x80000000u >> 1)))
      miMask |= 0x0002;
    if (!(mask & (0x80000000u >> 2)))
      miMask |= 0x0004;
    if (!(mask & (0x80000000u >> 3)))
      miMask |= 0x0008;
    if (!(mask & (0x80000000u >> 4)))
      miMask |= 0x0010;
    __MEMRegs[0x0e] = miMask;
    return type & ~((0x80000000u >> 0) | (0x80000000u >> 1) |
                    (0x80000000u >> 2) | (0x80000000u >> 3) |
                    (0x80000000u >> 4));
  case 5:
  case 6:
  case 7:
    dspMask = __DSPRegs[0x05];
    dspMask &= ~(0x0008 | 0x0010 | 0x0020 | 0x0040 | 0x0080 | 0x0100);
    if (!(mask & (0x80000000u >> 5)))
      dspMask |= 0x0010;
    if (!(mask & (0x80000000u >> 6)))
      dspMask |= 0x0040;
    if (!(mask & (0x80000000u >> 7)))
      dspMask |= 0x0100;
    __DSPRegs[0x05] = dspMask;
    return type &
           ~((0x80000000u >> 5) | (0x80000000u >> 6) | (0x80000000u >> 7));
  case 8:
    aiMask = __AIRegs[0x00];
    aiMask &= ~(0x0004 | 0x0008 | 0x0020);
    if (!(mask & (0x80000000u >> 8)))
      aiMask |= 0x0004;
    __AIRegs[0x00] = aiMask;
    return type & ~(0x80000000u >> 8);
  case 9:
  case 10:
  case 11:
    exi0Mask = __EXIRegs[0x00];
    exi0Mask &= ~(0x0001 | 0x0002 | 0x0004 | 0x0008 | 0x0400 | 0x0800 | 0x2000);
    if (!(mask & (0x80000000u >> 9)))
      exi0Mask |= 0x0001;
    if (!(mask & (0x80000000u >> 10)))
      exi0Mask |= 0x0004;
    if (!(mask & (0x80000000u >> 11)))
      exi0Mask |= 0x0400;
    __EXIRegs[0x00] = exi0Mask;
    return type &
           ~((0x80000000u >> 9) | (0x80000000u >> 10) | (0x80000000u >> 11));
  case 12:
  case 13:
  case 14:
    exi1Mask = __EXIRegs[0x05];
    exi1Mask &= ~(0x0001 | 0x0002 | 0x0004 | 0x0008 | 0x0400 | 0x0800);
    if (!(mask & (0x80000000u >> 12)))
      exi1Mask |= 0x0001;
    if (!(mask & (0x80000000u >> 13)))
      exi1Mask |= 0x0004;
    if (!(mask & (0x80000000u >> 14)))
      exi1Mask |= 0x0400;
    __EXIRegs[0x05] = exi1Mask;
    return type &
           ~((0x80000000u >> 12) | (0x80000000u >> 13) | (0x80000000u >> 14));
  case 15:
  case 16:
    exi2Mask = __EXIRegs[0x0a];
    exi2Mask &= ~(0x0001 | 0x0002 | 0x0004 | 0x0008);
    if (!(mask & (0x80000000u >> 15)))
      exi2Mask |= 0x0001;
    if (!(mask & (0x80000000u >> 16)))
      exi2Mask |= 0x0004;
    __EXIRegs[0x0a] = exi2Mask;
    return type & ~((0x80000000u >> 15) | (0x80000000u >> 16));
  case 17:
  case 18:
  case 19:
  case 20:
  case 21:
  case 22:
  case 23:
  case 24:
  case 25:
  case 26:
  case 27:
    piMask = 0x000000f0;
    if (!(mask & (0x80000000u >> 17)))
      piMask |= 0x00000800;
    if (!(mask & (0x80000000u >> 20)))
      piMask |= 0x00000008;
    if (!(mask & (0x80000000u >> 21)))
      piMask |= 0x00000004;
    if (!(mask & (0x80000000u >> 22)))
      piMask |= 0x00000002;
    if (!(mask & (0x80000000u >> 23)))
      piMask |= 0x00000001;
    if (!(mask & (0x80000000u >> 24)))
      piMask |= 0x00000100;
    if (!(mask & (0x80000000u >> 25)))
      piMask |= 0x00001000;
    if (!(mask & (0x80000000u >> 18)))
      piMask |= 0x00000200;
    if (!(mask & (0x80000000u >> 19)))
      piMask |= 0x00000400;
    if (!(mask & (0x80000000u >> 26)))
      piMask |= 0x00002000;
    if (!(mask & (0x80000000u >> 27)))
      piMask |= 0x00004000;
    __PIRegs[0x01] = piMask;
    return type &
           ~((0x80000000u >> 17) | (0x80000000u >> 18) | (0x80000000u >> 19) |
             (0x80000000u >> 20) | (0x80000000u >> 21) | (0x80000000u >> 22) |
             (0x80000000u >> 23) | (0x80000000u >> 24) | (0x80000000u >> 25) |
             (0x80000000u >> 26) | (0x80000000u >> 27));
  default:
    return type;
  }
}

// Symbol: __OSMaskInterrupts
u32 __OSMaskInterrupts(u32 global) {
  int enabled;
  u32 prev;
  u32 local;
  u32 mask;

  enabled = OSDisableInterrupts();
  prev = *(u32*)OSPhysicalToCached(OS_INTERRUPTMASK_ADDR);
  local = *(u32*)OSPhysicalToCached(OS_UINTERRUPTMASK_ADDR);
  mask = ~(prev | local) & global;
  global |= prev;
  *(u32*)OSPhysicalToCached(OS_INTERRUPTMASK_ADDR) = global;
  while (mask)
    mask = SetInterruptMask(mask, global | local);
  OSRestoreInterrupts(enabled);
  return prev;
}

// Symbol: __OSUnmaskInterrupts
u32 __OSUnmaskInterrupts(u32 global) {
  int enabled;
  u32 prev;
  u32 local;
  u32 mask;

  enabled = OSDisableInterrupts();
  prev = *(u32*)OSPhysicalToCached(OS_INTERRUPTMASK_ADDR);
  local = *(u32*)OSPhysicalToCached(OS_UINTERRUPTMASK_ADDR);
  mask = global & (prev | local);
  global = prev & ~global;
  *(u32*)OSPhysicalToCached(OS_INTERRUPTMASK_ADDR) = global;
  while (mask)
    mask = SetInterruptMask(mask, global | local);
  OSRestoreInterrupts(enabled);
  return prev;
}

volatile OSTime __OSLastInterruptTime;
volatile s16 __OSLastInterrupt;
volatile u32 __OSLastInterruptSrr0;

// Symbol: __OSDispatchInterrupt
void __OSDispatchInterrupt(u8 exception, OSContext* context) {
  u32 intsr = __PIRegs[0];
  intsr &= ~0x00010000;
  u32 mask = __PIRegs[1];
  if (intsr == 0 || (intsr & mask) == 0)
    OSLoadContext(context);
  u32 reg;
  u32 bits = 0;
  if (intsr & 0x00000080) {
    reg = __MEMRegs[0x0000000f];
    if (reg & 0x00000001)
      bits |= (0x80000000u >> 0);
    if (reg & 0x00000002)
      bits |= (0x80000000u >> 1);
    if (reg & 0x00000004)
      bits |= (0x80000000u >> 2);
    if (reg & 0x00000008)
      bits |= (0x80000000u >> 3);
    if (reg & 0x00000010)
      bits |= (0x80000000u >> 4);
  }
  if (intsr & 0x00000040) {
    reg = __DSPRegs[0x00000005];
    if (reg & 0x00000008)
      bits |= (0x80000000u >> 5);
    if (reg & 0x00000020)
      bits |= (0x80000000u >> 6);
    if (reg & 0x00000080)
      bits |= (0x80000000u >> 7);
  }
  if (intsr & 0x00000020) {
    reg = __AIRegs[0x00000000];
    if (reg & 0x00000008)
      bits |= (0x80000000u >> 8);
  }
  if (intsr & 0x00000010) {
    reg = __EXIRegs[0x00000000];
    if (reg & 0x00000002)
      bits |= (0x80000000u >> 9);
    if (reg & 0x00000008)
      bits |= (0x80000000u >> 10);
    if (reg & 0x00000800)
      bits |= (0x80000000u >> 11);
    reg = __EXIRegs[0x00000005];
    if (reg & 0x00000002)
      bits |= (0x80000000u >> 12);
    if (reg & 0x00000008)
      bits |= (0x80000000u >> 13);
    if (reg & 0x00000800)
      bits |= (0x80000000u >> 14);
    reg = __EXIRegs[0x0000000a];
    if (reg & 0x00000002)
      bits |= (0x80000000u >> 15);
    if (reg & 0x00000008)
      bits |= (0x80000000u >> 16);
  }
  if (intsr & 0x00002000)
    bits |= (0x80000000u >> 26);
  if (intsr & 0x00001000)
    bits |= (0x80000000u >> 25);
  if (intsr & 0x00000400)
    bits |= (0x80000000u >> 19);
  if (intsr & 0x00000200)
    bits |= (0x80000000u >> 18);
  if (intsr & 0x00000100)
    bits |= (0x80000000u >> 24);
  if (intsr & 0x00000008)
    bits |= (0x80000000u >> 20);
  if (intsr & 0x00000004)
    bits |= (0x80000000u >> 21);
  if (intsr & 0x00000002)
    bits |= (0x80000000u >> 22);
  if (intsr & 0x00000800)
    bits |= (0x80000000u >> 17);
  if (intsr & 0x00000001)
    bits |= (0x80000000u >> 23);
  if (intsr & 0x00004000)
    bits |= (0x80000000u >> 27);
  u32 local5 = bits & ~(*(u32*)OSPhysicalToCached(0x00C4) |
                        *(u32*)OSPhysicalToCached(0x00C8));
  if (local5) {
    u32* prio;
    s16 interrupt;
    for (prio = OSInterruptPrioTable;; ++prio) {
      if (local5 & *prio) {
        interrupt = (u32)__cntlzw(local5 & *prio);
        break;
      }
    }
    __OSInterruptHandler handler = __OSGetInterruptHandler(interrupt);
    if (handler) {
      if (4 < interrupt) {
        __OSLastInterrupt = interrupt;
        __OSLastInterruptTime = OSGetTime();
        __OSLastInterruptSrr0 = context->srr0;
      }
      OSDisableScheduler();
      handler(interrupt, context);
      OSEnableScheduler();
      __OSReschedule();
      OSLoadContext(context);
    }
  }
  OSLoadContext(context);
}

#ifdef __CWCC__

// Symbol: ExternalInterruptHandler
static asm void ExternalInterruptHandler(register u8 exception,
                                         register OSContext* context) {
  nofralloc;
  stw r0, 0(r4);
  stw r1, 4(r4);
  stw r2, 8(r4);
  stmw r6, 0x18(r4);
  mfspr r0, 0x391;
  stw r0, 0x1a8(r4);
  mfspr r0, 0x392;
  stw r0, 0x1ac(r4);
  mfspr r0, 0x393;
  stw r0, 0x1b0(r4);
  mfspr r0, 0x394;
  stw r0, 0x1b4(r4);
  mfspr r0, 0x395;
  stw r0, 0x1b8(r4);
  mfspr r0, 0x396;
  stw r0, 0x1bc(r4);
  mfspr r0, 0x397;
  stw r0, 0x1c0(r4);
  stwu r1, -8(r1);
  b __OSDispatchInterrupt;
}

#endif
