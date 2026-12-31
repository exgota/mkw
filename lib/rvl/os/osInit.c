// Source: ogws (CC0-1.0) - src/revolution/OS/OS.c
// Only the C functions from __OSGetIOSRev to OSExceptionInit live here; the
// SDK file's assembly routines and trailing accessors are split elsewhere.
#include <revolution/BASE.h>
#include <revolution/DB.h>
#include <revolution/DVD.h>
#include <revolution/EXI.h>
#include <revolution/IPC.h>
#include <revolution/OS.h>
#include <revolution/PAD.h>
#include <revolution/SC.h>
#include <revolution/SI.h>

#include <string.h>

OSExecParams __OSRebootParams;
static DVDDriveInfo DriveInfo;
static DVDCommandBlock DriveBlock;
extern u32 PAD_Spec;
extern u8 _stack_addr[];

s64 __OSStartTime;
OSBootInfo* BootInfo;
u32* BI2DebugFlag;
u32 BI2DebugFlagHolder;
char __OSGameNameBuffer[sizeof('ABCD') + 1];
f64 __OSZeroF;
f32 __OSZeroPS[2];
OSExceptionHandler* __OSExceptionTable;
BOOL AreWeInitialized;
DECL_WEAK BOOL __OSIsGcam;
BOOL __OSInNandBoot;
BOOL __OSInIPL;

const char* __OSVersion =
    "<< RVL_SDK - OS \trelease build: Jan 28 2008 09:31:54 (0x4199_60831) >>";

static void OSExceptionInit(void);

void __OSDBINTSTART(void);
void __OSDBINTEND(void);
void __OSDBJUMPDEST(void);
void __OSDBJUMPEND(void);
void __OSEVStart(void);
void __DBVECTOR(void);
void __OSEVSetNumber(void);
void __OSEVEnd(void);


static void DisableWriteGatherPipe(void) {
    PPCMthid2(PPCMfhid2() & ~HID2_WPE);
}

static inline u32 GetHollywoodRev(void) {
    return *(u32*)OSPhysicalToCached(OS_PHYS_HOLLYWOOD_REV);
}

void __OSGetIOSRev(OSIOSRev* rev) {
    u32 version = *(u32*)OSPhysicalToUncached(OS_PHYS_IOS_VERSION);
    u32 builddate = *(u32*)OSPhysicalToUncached(OS_PHYS_IOS_BUILD_DATE);

    rev->idHi = version >> 24 & 0xFF;
    rev->idLo = version >> 16 & 0xFF;
    rev->verMajor = version >> 8 & 0xFF;
    rev->verMinor = version >> 0 & 0xFF;

    rev->buildMon = (builddate >> 16 & 0xF) + (builddate >> 20 & 0xF) * 10;
    rev->buildDay = (builddate >> 8 & 0xF) + (builddate >> 12 & 0xF) * 10;
    rev->buildYear =
        (builddate >> 0 & 0xF) + (builddate >> 4 & 0xF) * 10 + 2000;
}

u32 OSGetConsoleType(void) {
    u32 hollywood;
    u32 mem2size;

    if (BootInfo == NULL || BootInfo->consoleType == 0) {
        return 0x10000002;
    }

    hollywood = GetHollywoodRev();

    if (OS_DVD_DEVICE_CODE & DVD_DEVICE_CODE_READ) {
        switch (OS_DVD_DEVICE_CODE & ~DVD_DEVICE_CODE_READ) {
        case 0x0002:
        case 0x0003:
        case 0x0203:
            switch (hollywood) {
            case 0x00000000:
                return 0x00000010;
            case 0x00000001:
                return OS_CONSOLE_RVL_PP_1;
            case 0x00000002:
                return OS_CONSOLE_RVL_PP_2_1;
            case 0x00000010:
                return 0x00000020;
            case 0x00000011:
                return 0x00000021;
            }

            if (hollywood > 0x00000011) {
                return 0x00000021;
            }

        case 0x0202:
        case 0x0201:
            switch (hollywood) {
            case 0x00000000:
                return OS_CONSOLE_NDEV_1_0;
            case 0x00000001:
                return OS_CONSOLE_NDEV_1_1;
            case 0x00000002:
                return OS_CONSOLE_NDEV_1_2;
            case 0x00000010:
                return OS_CONSOLE_NDEV_2_0;
            case 0x00000011:
                return OS_CONSOLE_NDEV_2_1;
            }

            if (hollywood > 0x00000011) {
                return OS_CONSOLE_NDEV_2_1;
            }

        case 0x0300:
            return 0x00000100;
        }
    }

    mem2size = OSGetPhysicalMem2Size();

    switch (hollywood) {
    case 0x00000000:
        if (mem2size == OS_MEM_MB_TO_B(64)) {
            return 0x00000010;
        }
        return 0x10000010;
    case 0x00000001:
        if (mem2size == OS_MEM_MB_TO_B(64)) {
            return OS_CONSOLE_RVL_PP_1;
        }
        return 0x10000011;
    case 0x00000002:
        if (mem2size == OS_MEM_MB_TO_B(64)) {
            return OS_CONSOLE_RVL_PP_2_1;
        }
        return 0x10000012;
    case 0x00000010:
        if (mem2size == OS_MEM_MB_TO_B(64)) {
            return 0x00000020;
        }
        return 0x10000020;
    case 0x00000011:
        if (mem2size == OS_MEM_MB_TO_B(64)) {
            return 0x00000021;
        }
        return OS_CONSOLE_NDEV_2_1;
    }

    if (hollywood > 0x00000011) {
        if (mem2size == OS_MEM_MB_TO_B(64)) {
            return 0x00000021;
        }
        return OS_CONSOLE_NDEV_2_1;
    }

    return BootInfo->consoleType;
}

static void MemClear(void* mem, u32 size) {
    void* flush = (0x40000 < size) ? (u8*)((u32)mem + (size - 0x40000)) : mem;
    DCZeroRange(mem, size);
    DCFlushRange(flush, 0x40000);
}

static void ClearArena(void) DECOMP_DONT_INLINE {
    // System reset
    if (!((OSGetResetCode() >> 31) & 1)) {
        MemClear(OSGetArenaLo(), (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
    }
    // Region doesn't exist, or begins somewhere outside of MEM1
    else if (__OSRebootParams.regionStart == NULL ||
             !OSIsMEM1Region(__OSRebootParams.regionStart)) {
        MemClear(OSGetArenaLo(), (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
    }
    // Region begins after arena begins
    else if (OSGetArenaLo() < __OSRebootParams.regionStart) {
        // Region is outside of arena
        if (OSGetArenaHi() <= __OSRebootParams.regionStart) {
            MemClear(OSGetArenaLo(), (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
        }
        // Region begins in arena
        else {
            // Clear arena area before region
            MemClear(OSGetArenaLo(),
                     (u32)__OSRebootParams.regionStart - (u32)OSGetArenaLo());

            // Region ends inside arena
            if (OSGetArenaHi() > __OSRebootParams.regionEnd) {
                // Clear arena area after region
                MemClear(__OSRebootParams.regionEnd,
                         (u32)OSGetArenaHi() - (u32)__OSRebootParams.regionEnd);
            }
        }
    }
}

static void ClearMEM2Arena(void) DECOMP_DONT_INLINE {
    // System reset
    if (!((OSGetResetCode() >> 31) & 1)) {
        MemClear(OSGetMEM2ArenaLo(),
                 (u32)OSGetMEM2ArenaHi() - (u32)OSGetMEM2ArenaLo());
    }
    // Region doesn't exist, or begins somewhere outside of MEM2
    else if (__OSRebootParams.regionStart == NULL ||
             !OSIsMEM2Region(__OSRebootParams.regionStart)) {
        MemClear(OSGetMEM2ArenaLo(),
                 (u32)OSGetMEM2ArenaHi() - (u32)OSGetMEM2ArenaLo());
    }
    // Region begins after arena begins
    else if (OSGetMEM2ArenaLo() < __OSRebootParams.regionStart) {
        // Region is outside of arena
        if (OSGetMEM2ArenaHi() <= __OSRebootParams.regionStart) {
            MemClear(OSGetMEM2ArenaLo(),
                     (u32)OSGetMEM2ArenaHi() - (u32)OSGetMEM2ArenaLo());
        }
        // Region begins in arena
        else {
            // Clear arena area before region
            MemClear(OSGetMEM2ArenaLo(), (u32)__OSRebootParams.regionStart -
                                             (u32)OSGetMEM2ArenaLo());
            // Region ends inside arena
            if (OSGetMEM2ArenaHi() > __OSRebootParams.regionEnd) {
                // Clear arena area after region
                MemClear(__OSRebootParams.regionEnd,
                         (u32)OSGetMEM2ArenaHi() -
                             (u32)__OSRebootParams.regionEnd);
            }
        }
    }
}

static void InquiryCallback(s32 result, DVDCommandBlock* block) {
#pragma unused(result)

    switch (block->state) {
    case DVD_STATE_IDLE:
        OS_DVD_DEVICE_CODE = MAKE_DVD_DEVICE_CODE(DriveInfo.deviceCode);
        break;
    default:
        OS_DVD_DEVICE_CODE = 0x0001;
        break;
    }
}

static void CheckTargets(void) {
    switch (*(u8*)OSPhysicalToCached(OS_PHYS_BOOT_PROGRAM_TARGET)) {
    case 0x81:
        OSReport("OS ERROR: boot program is not for RVL target. Please use "
                 "correct boot program.\n");
        // clang-format off
#line 1150
        OSPanic("OS.c", __LINE__, "Failed to run app");
        // clang-format on
        break;
    case 0x80:
    default:
        break;
    }

    switch (*(u8*)OSPhysicalToCached(OS_PHYS_APPLOADER_TARGET)) {
    case 0x81:
        OSReport("OS ERROR: apploader[D].img is not for RVL target. Please use "
                 "correct apploader[D].img.\n");
        // clang-format off
#line 1168
        OSPanic("OS.c", __LINE__, "Failed to run app");
        // clang-format on
        break;
    case 0x80:
    default:
        break;
    }
}

static void ReportOSInfo(void) {
    OSConsoleType type;
    OSIOSRev rev;
    u32 category;
    u32 tdev;

    OSReport("\nRevolution OS\n");
    OSReport("Kernel built : %s %s\n", "Jan 28 2008", "09:31:54");

    OSReport("Console Type : ");
    type = OSGetConsoleType();
    category = type & OS_CONSOLE_MASK;
    switch (category) {
    case OS_CONSOLE_MASK_RVL:
        switch (type) {
        case 0x00000011:
            OSReport("Pre-production board 1\n");
            break;
        case 0x00000012:
            OSReport("Pre-production board 2-1\n");
            break;
        case 0x00000020:
            OSReport("Pre-production board 2-2\n");
            break;
        case 0x00000100:
            OSReport("RVA 1\n");
            break;
        default:
            OSReport("Retail %d\n", type);
            break;
        }
        break;
    case OS_CONSOLE_MASK_EMU:
        switch (type) {
        case OS_CONSOLE_NDEV_2_1:
            OSReport("NDEV 2.1\n");
            break;
        case OS_CONSOLE_NDEV_2_0:
            OSReport("NDEV 2.0\n");
            break;
        case OS_CONSOLE_NDEV_1_2:
            OSReport("NDEV 1.2\n");
            break;
        case OS_CONSOLE_NDEV_1_1:
            OSReport("NDEV 1.1\n");
            break;
        case OS_CONSOLE_NDEV_1_0:
            OSReport("NDEV 1.0\n");
            break;
        case 0x10000008:
            OSReport("Revolution Emulator\n");
            break;
        default:
            OSReport("Emulation platform (%08x)\n", type);
            break;
        }
        break;
    case OS_CONSOLE_MASK_TDEV:
        tdev = type & 0x0FFFFFFF;
        OSReport("TDEV-based emulation HW%d\n", tdev - 3);
        break;
    default:
        OSReport("%08x\n", type);
        break;
    }

    __OSGetIOSRev(&rev);
    OSReport("Firmware     : %d.%d.%d ", rev.idLo, rev.verMajor, rev.verMinor);
    OSReport("(%d/%d/%d)\n", rev.buildMon, rev.buildDay, rev.buildYear);

    OSReport("Memory %d MB\n", OS_MEM_B_TO_MB(OSGetConsoleSimulatedMem1Size() +
                                              OSGetConsoleSimulatedMem2Size()));
    OSReport("MEM1 Arena : 0x%x - 0x%x\n", OSGetMEM1ArenaLo(),
             OSGetMEM1ArenaHi());
    OSReport("MEM2 Arena : 0x%x - 0x%x\n", OSGetMEM2ArenaLo(),
             OSGetMEM2ArenaHi());
}

// Shared with OSRegisterVersion, which follows the assembly routines.
char __OSVersionFormat[] = "%s\n";

static inline u8 GetAppType(void) {
    if (__OSInIPL) {
        return 0x40;
    }
    return *(u8*)0x80003184;
}

void OSInit(void) {
    OSBI2* bi2;
    void* mem1lo;
    void* mem1hi;
    void* mem2lo;
    void* mem2hi;

    if (!AreWeInitialized) {
        AreWeInitialized = TRUE;

        __OSStartTime = __OSGetSystemTime();
        OSDisableInterrupts();
        __OSGetExecParams(&__OSRebootParams);

        PPCMtmmcr0(0);
        PPCMtmmcr1(0);
        PPCMtpmc1(0);
        PPCMtpmc2(0);
        PPCMtpmc3(0);
        PPCMtpmc4(0);
        PPCMthid4(HID4_H4A | HID4_SBE | HID4_PS1_CTL | (1 << 23) |
                  HID4_L2_CCFI);
        PPCDisableSpeculation();
        PPCSetFpNonIEEEMode();

        BootInfo = (OSBootInfo*)OSPhysicalToCached(OS_PHYS_BOOT_INFO);
        BI2DebugFlag = NULL;
        __DVDLongFileNameFlag = FALSE;

        // DVD BI2 information
        bi2 = *(OSBI2**)OSPhysicalToCached(OS_PHYS_DVD_BI2);
        if (bi2 != NULL) {
            // Use from DVD and update OS globals
            BI2DebugFlag = &bi2->debugFlag;
            PAD_Spec = bi2->padSpec;
            *(u8*)OSPhysicalToCached(OS_PHYS_BI2_DEBUG_FLAG) = *BI2DebugFlag;
            *(u8*)OSPhysicalToCached(OS_PHYS_PAD_SPEC) = PAD_Spec;
        } else if (BootInfo->arenaHi != NULL) {
            // Use from OS globals
            BI2DebugFlagHolder =
                *(u8*)OSPhysicalToCached(OS_PHYS_BI2_DEBUG_FLAG);
            BI2DebugFlag = &BI2DebugFlagHolder;
            PAD_Spec = *(u8*)OSPhysicalToCached(OS_PHYS_PAD_SPEC);
        }

        __DVDLongFileNameFlag = TRUE;

        // Initialize MEM1 arena lo
        mem1lo = *(void**)OSPhysicalToCached(OS_PHYS_USABLE_MEM1_START);
        if (mem1lo == NULL) {
            // Use the linker-generated arena if it is in MEM1...
            if (OSIsMEM1Region(__ArenaLo)) {
                // ...and if the OS boot info does not specify one
                mem1lo =
                    BootInfo->arenaLo == NULL ? __ArenaLo : BootInfo->arenaLo;

                /**
                 * Linker generates stack/arena in this order:
                 * 1. Program stack (32K)
                 * 2. Debug stack (8K)
                 * 3. Program arena
                 *
                 * By using the end of the debug stack as the arena start,
                 * we can avoid wasting the 8K allocated for the debug stack
                 * (if there is no debugger attached).
                 *
                 * If the arena instead starts in MEM2, this optimization is
                 * also performed.
                 */
                // Retail reloads BootInfo here.
                if ((*(OSBootInfo* volatile*)&BootInfo)->arenaLo == NULL &&
                    BI2DebugFlag != NULL &&
                    *BI2DebugFlag < 2) {
                    mem1lo = ROUND_UP_PTR(_stack_addr, 32);
                }
            } else {
                // ???
                mem1lo = (void*)0x80004000;
            }
        }
        OSSetMEM1ArenaLo(mem1lo);

        // Initialize MEM1 arena hi
        mem1hi = *(void**)OSPhysicalToCached(OS_PHYS_USABLE_MEM1_END);
        if (mem1hi == NULL) {
            // Use the linker-generated arena if OS boot info does not specify
            // one
            mem1hi = BootInfo->arenaHi == NULL ? __ArenaHi : BootInfo->arenaHi;
        }
        OSSetMEM1ArenaHi(mem1hi);

        // Initialize MEM2 arena lo
        mem2lo = *(void**)OSPhysicalToCached(OS_PHYS_USABLE_MEM2_START);
        if (mem2lo != NULL) {
            // Use the linker-generated arena if it is in MEM2
            if (OSIsMEM2Region(__ArenaLo)) {
                mem2lo = __ArenaLo;

                // Use debugger stack if it would be wasted
                if (BI2DebugFlag != NULL && *BI2DebugFlag < 2) {
                    mem2lo = ROUND_UP_PTR(_stack_addr, 32);
                }
            }
            // First 2K of MEM2 is reserved?
            else if (mem2lo >= (void*)0x90000000 &&
                     mem2lo < (void*)0x90000800) {
                mem2lo = (void*)0x90000800;
            }
            OSSetMEM2ArenaLo(mem2lo);
        }

        // Initialize MEM2 arena hi
        mem2hi = *(void**)OSPhysicalToCached(OS_PHYS_USABLE_MEM2_END);
        if (mem2hi != NULL) {
            OSSetMEM2ArenaHi(mem2hi);
        }

        // Initialize other modules
        __OSInitIPCBuffer();
        OSExceptionInit();
        __OSInitSystemCall();
        __OSInitAlarm();
        __OSModuleInit();
        __OSInterruptInit();
        __OSContextInit();
        __OSCacheInit();
        EXIInit();
        SIInit();
        __OSInitSram();
        __OSThreadInit();
        __OSInitAudioSystem();

        DisableWriteGatherPipe();

        if (!__OSInIPL) {
            __OSInitMemoryProtection();
        }

        ReportOSInfo();
        OSReport(__OSVersionFormat, __OSVersion);

        // Check for debugger just like earlier
        if (BI2DebugFlag != NULL && *BI2DebugFlag >= 2) {
            EnableMetroTRKInterrupts();
        }

        if (!__OSInNandBoot && !__OSInReboot) {
            ClearArena();
            ClearMEM2Arena();
        }
        OSEnableInterrupts();
        IPCCltInit();

        if (!__OSInNandBoot && !__OSInReboot) {
            __OSInitSTM();

            SCInit();
            while (SCCheckStatus() == SC_STATUS_BUSY) {
                ;
            }

            __OSInitNet();
        }

        if (!__OSInIPL) {
            CheckTargets();
            DVDInit();

            if (__OSIsGcam) {
                OS_DVD_DEVICE_CODE = MAKE_DVD_DEVICE_CODE(0x1000);
            } else if (OS_DVD_DEVICE_CODE == 0) {
                DCInvalidateRange(&DriveInfo, sizeof(DVDDriveInfo));
                DVDInquiryAsync(&DriveBlock, &DriveInfo, InquiryCallback);
            }

            if (GetAppType() == 0x80 && !__OSInReboot && !__DVDCheckDevice()) {
                OSReturnToMenu();
            }
        }

        if (!__OSInIPL && !__OSInNandBoot) {
            __OSInitPlayTime();
        }

        if (!__OSInIPL && !__OSInNandBoot && !__OSInReboot) {
            __OSStartPlayRecord();
        }
    }
}

// Physical addresses
// (Must be defined down here because of data pooling)
static u32 __OSExceptionLocations[OS_EXC_MAX] = {
    0x0100, 0x0200, 0x0300, 0x0400, 0x0500, 0x0600, 0x0700, 0x0800,
    0x0900, 0x0C00, 0x0D00, 0x0F00, 0x1300, 0x1400, 0x1700};

static inline OSExceptionHandler SetExceptionHandler(u8 type,
                                                     OSExceptionHandler handler) {
    OSExceptionHandler old = __OSExceptionTable[type];
    __OSExceptionTable[type] = handler;
    return old;
}

static void OSExceptionInit(void) {
    u32* dst;
    u8 i;
    u32* pInst;
    u32 inst;
    void* vectorCode;
    u32 vectorSize;
    int j;
    u32* code;

    // Instruction that will be modified
    pInst = (u32*)__OSEVSetNumber;
    inst = *pInst;

    // OS exception vector
    vectorCode = __OSEVStart;
    vectorSize = (u32)__OSEVEnd - (u32)__OSEVStart;

    dst = (u32*)OSPhysicalToCached(OS_PHYS_DB_INTEGRATOR_HOOK);
    // Code is empty if DB integrator has not yet been installed
    if (*dst == 0) {
        DBPrintf("Installing OSDBIntegrator\n");
        memcpy(dst, __OSDBINTSTART, (u32)__OSDBINTEND - (u32)__OSDBINTSTART);
        DCFlushRangeNoSync(dst, (u32)__OSDBINTEND - (u32)__OSDBINTSTART);
        __sync();
        ICInvalidateRange(dst, (u32)__OSDBINTEND - (u32)__OSDBINTSTART);
    }

    for (i = 0; i < OS_EXC_MAX; i++) {
        if (BI2DebugFlag != NULL && *BI2DebugFlag >= 2 &&
            __DBIsExceptionMarked(i)) {
            DBPrintf(">>> OSINIT: exception %d commandeered by TRK\n", i);
        } else {
            // Modify li instruction with exception ID
            *pInst = inst | i;

            if (__DBIsExceptionMarked(i)) {
                DBPrintf(">>> OSINIT: exception %d vectored to debugger\n", i);
                memcpy(__DBVECTOR, __OSDBINTEND,
                       (u32)__OSDBJUMPEND - (u32)__OSDBINTEND);
            } else {
                code = (u32*)__DBVECTOR;
                for (j = 0; j < (u32)__OSDBJUMPEND - (u32)__OSDBINTEND;
                     j += sizeof(u32), code++) {
                    // Write nop
                    *code = 0x60000000;
                }
            }

            dst = OSPhysicalToCached(__OSExceptionLocations[i]);
            memcpy(dst, vectorCode, vectorSize);
            DCFlushRangeNoSync(dst, vectorSize);
            __sync();
            ICInvalidateRange(dst, vectorSize);
        }
    }

    __OSExceptionTable =
        (OSExceptionHandler*)OSPhysicalToCached(OS_PHYS_EXCEPTION_TABLE);
    for (i = 0; i < OS_EXC_MAX; i++) {
        SetExceptionHandler(i, OSDefaultExceptionHandler);
    }

    // Restore original instruction
    *pInst = inst;
    DBPrintf("Exceptions initialized...\n");
}

