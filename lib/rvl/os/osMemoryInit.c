// Adapted from the CC0 ogws decompilation (revolution/OS/OSMemory.c).
// The BAT configuration routines are assembly and stay unsplit.
#include <revolution/OS.h>

BOOL OnShutdown(BOOL final, u32 event);

OSShutdownFunctionInfo ShutdownFunctionInfo_80290658 = {OnShutdown, 127, NULL, NULL};
void MEMIntrruptHandler(s16 intr, OSContext* ctx);
void ConfigMEM1_24MB(void);
void ConfigMEM1_48MB(void);
void ConfigMEM2_52MB(void);
void ConfigMEM2_56MB(void);
void ConfigMEM2_64MB(void);
void ConfigMEM2_112MB(void);
void ConfigMEM2_128MB(void);
void ConfigMEM_ES1_0(void);
void RealMode(void* config);

static void BATConfig(void) {
    u32 mem1sim;
    u32 mem1phys;
    void* mem2end;

    if (OS_HOLLYWOOD_REV == 0) {
        if (OSGetPhysicalMem1Size == 0) {
            RealMode(ConfigMEM_ES1_0);
            return;
        }
    }

    mem1sim = OS_SIMULATED_MEM1_SIZE;
    mem1phys = OS_PHYSICAL_MEM1_SIZE;
    if (OS_SIMULATED_MEM1_SIZE < mem1phys &&
        mem1sim == OS_MEM_MB_TO_B(24)) {
        DCInvalidateRange((void*)0x81800000, OS_MEM_MB_TO_B(24));
        MI_HW_REGS[MI_REG_0x28] = 2;
    }

    if (mem1sim <= OS_MEM_MB_TO_B(24)) {
        RealMode(ConfigMEM1_24MB);
    } else if (mem1sim <= OS_MEM_MB_TO_B(48)) {
        RealMode(ConfigMEM1_48MB);
    }

    mem2end = *(void**)OSPhysicalToCached(OS_PHYS_ACCESSIBLE_MEM2_END);
    if (OS_SIMULATED_MEM2_SIZE <= OS_MEM_MB_TO_B(64)) {
        if (mem2end <= (void*)0x93400000) {
            RealMode(ConfigMEM2_52MB);
        } else if ((char*)mem2end <= (char*)0x93400000 + OS_MEM_MB_TO_B(4)) {
            RealMode(ConfigMEM2_56MB);
        } else {
            RealMode(ConfigMEM2_64MB);
        }
    } else if (OS_SIMULATED_MEM2_SIZE <= OS_MEM_MB_TO_B(128)) {
        if (mem2end <= (void*)0x97000000) {
            RealMode(ConfigMEM2_112MB);
        } else {
            RealMode(ConfigMEM2_128MB);
        }
    }
}

void __OSInitMemoryProtection(void) {
    BOOL enabled = OSDisableInterrupts();

    MI_HW_REGS[MI_REG_0x20] = 0;
    MI_HW_REGS[MI_PROT_MEM0] = 0xFF;

    __OSMaskInterrupts(
        OS_INTR_MASK(OS_INTR_MEM_0) | OS_INTR_MASK(OS_INTR_MEM_1) |
        OS_INTR_MASK(OS_INTR_MEM_2) | OS_INTR_MASK(OS_INTR_MEM_3));
    __OSSetInterruptHandler(OS_INTR_MEM_0, MEMIntrruptHandler);
    __OSSetInterruptHandler(OS_INTR_MEM_1, MEMIntrruptHandler);
    __OSSetInterruptHandler(OS_INTR_MEM_2, MEMIntrruptHandler);
    __OSSetInterruptHandler(OS_INTR_MEM_3, MEMIntrruptHandler);
    __OSSetInterruptHandler(OS_INTR_MEM_ADDRESS, MEMIntrruptHandler);
    OSRegisterShutdownFunction(&ShutdownFunctionInfo_80290658);

    BATConfig();
    __OSUnmaskInterrupts(OS_INTR_MASK(OS_INTR_MEM_ADDRESS));

    OSRestoreInterrupts(enabled);
}
