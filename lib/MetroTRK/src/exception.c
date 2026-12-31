// The debugger's PowerPC exception vectors, copied to low memory by TRK_copy_vector.
// This was an assembly file in the original library: one entry point every 0x100 bytes, in vector order.

#pragma function_align 256
#pragma force_active on
#pragma section RX ".init" ".init"

#define VECTOR __declspec(section ".init")

extern void TRKInterruptHandler();
extern void __TRKreset();

// Saves r2-r4, then returns from the exception into TRKInterruptHandler with address translation on and the vector number in r3.
// clang-format off
#define HANDLE_INTERRUPT(vector) \
  mtsprg 1, r2; \
  mtsprg 2, r3; \
  mtsprg 3, r4; \
  mfsrr0 r2; \
  mfsrr1 r4; \
  mfmsr r3; \
  ori r3, r3, 0x30; \
  mtsrr1 r3; \
  lis r3, TRKInterruptHandler@h; \
  ori r3, r3, TRKInterruptHandler@l; \
  mtsrr0 r3; \
  li r3, vector; \
  rfi

// The processor swaps in its temporary registers (MSR bit 0x20000) on a table miss. Swap them back first.
#define HANDLE_TABLE_MISS(vector) \
  mtsprg 1, r2; \
  mfcr r2; \
  mtsprg 2, r2; \
  mfmsr r2; \
  andis. r2, r2, 2; \
  beq registersRestored; \
  mfmsr r2; \
  xoris r2, r2, 2; \
  sync; \
  mtmsr r2; \
  sync; \
  mtsprg 1, r2; \
registersRestored: \
  mfsprg r2, 2; \
  mtcrf 0xff, r2; \
  mfsprg r2, 1; \
  HANDLE_INTERRUPT(vector)

VECTOR const char gTRKInterruptVectorTable[0x100] = "Metrowerks Target Resident Kernel for PowerPC";

VECTOR asm void interrupt_system_reset() {
  nofralloc
  b __TRKreset
}

VECTOR asm void interrupt_machine_check() {
  nofralloc
  mtsprg 1, r2
  mfsrr0 r2
  icbi 0, r2
  mfdar r2
  dcbi 0, r2
  mfsprg r2, 1
  HANDLE_INTERRUPT(0x200)
}

VECTOR asm void interrupt_data_storage() {
  nofralloc
  HANDLE_INTERRUPT(0x300)
}

VECTOR asm void interrupt_instruction_storage() {
  nofralloc
  HANDLE_INTERRUPT(0x400)
}

VECTOR asm void interrupt_external_interrupt() {
  nofralloc
  HANDLE_INTERRUPT(0x500)
}

VECTOR asm void interrupt_alignment() {
  nofralloc
  HANDLE_INTERRUPT(0x600)
}

VECTOR asm void interrupt_program() {
  nofralloc
  HANDLE_INTERRUPT(0x700)
}

VECTOR asm void interrupt_floating_point_unavailable() {
  nofralloc
  HANDLE_INTERRUPT(0x800)
}

VECTOR asm void interrupt_decrementer() {
  nofralloc
  HANDLE_INTERRUPT(0x900)
}

VECTOR __attribute__((aligned(256))) const unsigned char unusedVectorsA00[0x200] = {0};

VECTOR asm void interrupt_system_call() {
  nofralloc
  HANDLE_INTERRUPT(0xc00)
}

VECTOR asm void interrupt_trace() {
  nofralloc
  HANDLE_INTERRUPT(0xd00)
}

VECTOR asm void interrupt_floating_point_assist() {
  nofralloc
  HANDLE_INTERRUPT(0xe00)
}

// Two vectors share this slot: the performance monitor at 0xf00 and AltiVec unavailable at 0xf20.
VECTOR asm void interrupt_unknown_4f00() {
  nofralloc
  b performanceMonitor
  opword 0
  opword 0
  opword 0
  opword 0
  opword 0
  opword 0
  opword 0
  HANDLE_INTERRUPT(0xf20)
performanceMonitor:
  HANDLE_INTERRUPT(0xf00)
}

VECTOR asm void interrupt_software_emulation() {
  nofralloc
  HANDLE_TABLE_MISS(0x1000)
}

VECTOR asm void interrupt_instruction_tlb_miss() {
  nofralloc
  HANDLE_TABLE_MISS(0x1100)
}

VECTOR asm void interrupt_data_tlb_miss() {
  nofralloc
  HANDLE_TABLE_MISS(0x1200)
}

VECTOR asm void interrupt_instruction_tlb_error() {
  nofralloc
  HANDLE_INTERRUPT(0x1300)
}

VECTOR asm void interrupt_data_tlb_error() {
  nofralloc
  HANDLE_INTERRUPT(0x1400)
}

VECTOR __attribute__((aligned(256))) const unsigned char unusedVector1500[0x100] = {0};

VECTOR asm void interrupt_reserved_5600() {
  nofralloc
  HANDLE_INTERRUPT(0x1600)
}

VECTOR asm void interrupt_reserved_5700() {
  nofralloc
  HANDLE_INTERRUPT(0x1700)
}

VECTOR __attribute__((aligned(256))) const unsigned char unusedVectors1800[0x400] = {0};

VECTOR asm void interrupt_data_breakpoint() {
  nofralloc
  HANDLE_INTERRUPT(0x1c00)
}

VECTOR asm void interrupt_instruction_breakpoint() {
  nofralloc
  HANDLE_INTERRUPT(0x1d00)
}

VECTOR asm void interrupt_peripheral_breakpoint() {
  nofralloc
  HANDLE_INTERRUPT(0x1e00)
}

VECTOR asm void interrupt_non_maskable_development_port() {
  nofralloc
  HANDLE_INTERRUPT(0x1f00)
}
