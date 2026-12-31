#include "__ppc_eabi_init.h"
#include "macros.h"

#include <decomp.h>

// Extern function references.
// PAL: 0x8019f1a8
extern void __OSFPRInit(void);
// PAL: 0x801a04a0
extern void __OSPSInit(void);
// PAL: 0x801a1ae4
extern void __OSCacheInit(void);

__declspec(section ".init") asm void __init_hardware() {
  // clang-format off
  #ifdef __CWCC__
  nofralloc;
  mfmsr r0;
  ori r0, r0, 0x2000;
  mtmsr r0;
  mflr r31;
  bl __OSPSInit;
  bl __OSFPRInit;
  bl __OSCacheInit;
  mtlr r31;
  blr;
  #endif
  // clang-format on
}

__declspec(section ".init") asm void __flush_cache() {
  // clang-format off
  #ifdef __CWCC__
  nofralloc;
  lis r5, 0xffff;
  ori r5, r5, 0xfff1;
  and r5, r5, r3;
  subf r3, r5, r3;
  add r4, r4, r3;
lbl_80006380:
  dcbst 0, r5;
  sync;
  icbi 0, r5;
  addic r5, r5, 8;
  addic. r4, r4, -8;
  bge lbl_80006380;
  isync;
  blr;
  #endif
  // clang-format on
}

// Below: adapted from the CC0 ogws decompilation (revolution/OS/__ppc_eabi_init.c).
typedef void (*funcptr_t)(void);

extern funcptr_t _ctors[];
extern funcptr_t _dtors[];

void PPCHalt(void);

static void __init_cpp(void);

// Assembly in the SDK: the compiler builds the frame, the body is one call.
asm void __init_user(void) {
  // clang-format off
  #ifdef __CWCC__
    fralloc

    bl __init_cpp

    frfree
    blr
  #endif
  // clang-format on
}

static void __init_cpp(void) {
    funcptr_t* p;

    for (p = _ctors; *p; p++) {
        (*p)();
    }
}

void exit(void) {
    funcptr_t* p;

    for (p = _dtors; *p; p++) {
        (*p)();
    }
    PPCHalt();
}
