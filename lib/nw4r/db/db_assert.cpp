#include "common.h"
#include "nw4r/db/db_console.h"
#include "nw4r/db/db_directPrint.h"
#include "rvl/OS.h"

extern "C" {
void VISetPreRetraceCallback(void*);
void VISetPostRetraceCallback(void*);
void PPCHalt(void);
void OSVReport(const char*, va_list);
}

namespace nw4r {
namespace db {

static u32 sWarningTime = 0;
static ConsoleHandle sAssertionConsole = NULL;
static bool sDispWarningAuto = true;

} // namespace db
} // namespace nw4r

using namespace nw4r::db;

static inline s32 Console_ShowLatestLine(ConsoleHandle console) {
    u16 viewLines = console->viewLines;
    s32 baseLine = Console_GetTotalLines(console) - viewLines;
    if (baseLine < 0) {
        baseLine = 0;
    }
    console->viewTopLine = baseLine;
    return baseLine;
}

extern "C" {

void db_Assertion_Printf_(const char* pFmt, ...) {
    va_list argv;
    va_start(argv, pFmt);

    if (sAssertionConsole != NULL) {
        Console_VFPrintf(CONSOLE_OUTPUT_ALL, sAssertionConsole, pFmt, argv);
    } else {
        OSVReport(pFmt, argv);
    }

    va_end(argv);
}

void PrintExceptionTrace(u32 sp) {
    db_Assertion_Printf_("-------------------------------- TRACE\n");
    db_Assertion_Printf_("Address:   BackChain   LR save\n");

#ifdef __MWERKS__
    u32* it = reinterpret_cast<u32*>(sp);
    u32 i;

    for (i = 0; i < 16; i++) {
        if (it == NULL || reinterpret_cast<u32>(it) == 0xFFFFFFFF) {
            break;
        }

        if (!(reinterpret_cast<u32>(it) & 0x80000000)) {
            break;
        }

        db_Assertion_Printf_("%08X:  %08X    %08X ", it, it[0], it[1]);
        db_Assertion_Printf_("\n");

        it = reinterpret_cast<u32*>(*it);
    }
#else
    (void)sp;
#endif
}

void VPanic(const char* pFile, int line, const char* pFmt,
            va_list argv, bool halt) {
#ifdef __MWERKS__
    // C has no way to read the stack pointer
    register u32 sp_;
    asm {
        mr sp_, r1
        lwz sp_, 0(sp_) // skip the frame of VPanic
    }
#else
    u32 sp_ = 0;
#endif

    OSDisableInterrupts();
    OSDisableScheduler();

    VISetPreRetraceCallback(NULL);
    VISetPostRetraceCallback(NULL);

    if (sAssertionConsole != NULL) {
        detail::DirectPrint_SetupFB(NULL);
    }

    PrintExceptionTrace(sp_);

    if (sAssertionConsole != NULL) {
        Console_Printf(sAssertionConsole, "%s:%d Panic:", pFile, line);
        Console_VFPrintf(CONSOLE_OUTPUT_ALL, sAssertionConsole, pFmt, argv);
        Console_Printf(sAssertionConsole, "\n");

        Console_ShowLatestLine(sAssertionConsole);
        Console_SetVisible(sAssertionConsole, true);
        Console_DrawDirect(sAssertionConsole);
    } else {
        OSReport("%s:%d Panic:", pFile, line);
        OSVReport(pFmt, argv);
        OSReport("\n");
    }

    if (halt) {
        PPCHalt();
    }
}

void Panic(const char* pFile, int line, const char* pFmt, ...) {
    va_list argv;
    va_start(argv, pFmt);
    VPanic(pFile, line, pFmt, argv, true);
    va_end(argv);

    PPCHalt();
}

void db_WarningAlarmFunc_(OSAlarm* /* pAlarm */, OSContext* /* pContext */);

static OSAlarm& GetWarningAlarm_() {
    static bool sInitializedAlarm = false;
    static OSAlarm sWarningAlarm;

    if (!sInitializedAlarm) {
        OSCreateAlarm(&sWarningAlarm);
        sInitializedAlarm = true;
    }

    return sWarningAlarm;
}

static void Assertion_ShowConsole_(u32 time) {
    if (sAssertionConsole == NULL) {
        return;
    }

    OSAlarm& rAlarm = GetWarningAlarm_();

    OSCancelAlarm(&rAlarm);
    Console_SetVisible(sAssertionConsole, true);

    if (time > 0) {
        OSSetAlarm(&rAlarm, time, db_WarningAlarmFunc_);
    }
}

static void VWarning_(const char* pFile, int line, const char* pFmt,
                      va_list argv) {
    if (sAssertionConsole != NULL) {
        Console_Printf(sAssertionConsole, "%s:%d Warning:", pFile, line);
        Console_VFPrintf(CONSOLE_OUTPUT_ALL, sAssertionConsole, pFmt, argv);
        Console_Printf(sAssertionConsole, "\n");

        Console_ShowLatestLine(sAssertionConsole);

        if (sDispWarningAuto) {
            Assertion_ShowConsole_(sWarningTime);
        }
    } else {
        OSReport("%s:%d Warning:", pFile, line);
        OSVReport(pFmt, argv);
        OSReport("\n");
    }
}

void VWarning(const char* pFile, int line, const char* pFmt, ...) {
    va_list argv;
    va_start(argv, pFmt);
    VWarning_(pFile, line, pFmt, argv);
    va_end(argv);
}

void db_WarningAlarmFunc_(OSAlarm* /* pAlarm */, OSContext* /* pContext */) {
    if (sAssertionConsole != NULL) {
        Console_SetVisible(sAssertionConsole, false);
    }
}

} // extern "C"
