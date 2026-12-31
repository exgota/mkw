// Adapted from the CC0 ogws decompilation (revolution/OS/OSMemory.c).
#include <revolution/OS.h>

u32 OSGetPhysicalMem1Size(void) {
    return OS_PHYSICAL_MEM1_SIZE;
}

u32 OSGetPhysicalMem2Size(void) {
    return OS_PHYSICAL_MEM2_SIZE;
}

u32 OSGetConsoleSimulatedMem1Size(void) {
    return OS_SIMULATED_MEM1_SIZE;
}

u32 OSGetConsoleSimulatedMem2Size(void) {
    return OS_SIMULATED_MEM2_SIZE;
}

BOOL OnShutdown(BOOL final, u32 event) {
#pragma unused(event)

    if (final) {
        MI_HW_REGS[MI_PROT_MEM0] = 0xFF;
        __OSMaskInterrupts(
            OS_INTR_MASK(OS_INTR_MEM_0) | OS_INTR_MASK(OS_INTR_MEM_1) |
            OS_INTR_MASK(OS_INTR_MEM_2) | OS_INTR_MASK(OS_INTR_MEM_3));
    }

    return TRUE;
}

void MEMIntrruptHandler(s16 intr, OSContext* ctx) {
#pragma unused(intr)

    u32 dsisr = MI_HW_REGS[MI_INTSR];
    u32 dar = (MI_HW_REGS[MI_ADDRHI] & 0x3ff) << 0x10 | MI_HW_REGS[MI_ADDRLO];
    MI_HW_REGS[MI_REG_0x20] = 0;

    if (__OSErrorTable[OS_ERROR_PROTECTION] != NULL) {
        __OSErrorTable[OS_ERROR_PROTECTION](OS_ERROR_PROTECTION, ctx, dsisr,
                                            dar);
    } else {
        __OSUnhandledException(OS_ERROR_PROTECTION, ctx, dsisr, dar);
    }
}
