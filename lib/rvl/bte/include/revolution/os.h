#ifndef BTE_LOCAL_OS_H
#define BTE_LOCAL_OS_H
#include "revolution/types.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef u32 OSTick;
typedef s64 OSTime;
typedef struct OSContext {
    u32 gpr[32]; u32 cr, lr, ctr, xer; f64 fpr[32]; u32 fpscr_pad, fpscr, srr0, srr1;
    u16 mode, state; u32 gqr[8]; u32 psf_pad; f64 psf[32];
} OSContext;
typedef struct OSAlarm OSAlarm;
typedef void (*OSAlarmHandler)(OSAlarm*, OSContext*);
struct OSAlarm {
    OSAlarmHandler handler;
    u32 tag;
    OSTime fire;
    OSAlarm* prev;
    OSAlarm* next;
    OSTime period;
    OSTime start;
    void* userData;
};
#ifdef __MWERKS__
vu32 OS_BUS_CLOCK_SPEED : 0x800000F8;
#else
extern vu32 OS_BUS_CLOCK_SPEED;
#endif
#define OS_TIME_SPEED (OS_BUS_CLOCK_SPEED / 4)
#define OS_MSEC_TO_TICKS(x) ((x) * (OS_TIME_SPEED / 1000))
#define OSMillisecondsToTicks(msec) ((msec) * (OS_TIME_SPEED / 1000))
#define OSAssert_Line(line_, exp_)
void OSCreateAlarm(OSAlarm*);
void OSSetAlarm(OSAlarm*, OSTime, OSAlarmHandler);
void OSSetPeriodicAlarm(OSAlarm*, OSTime, OSTime, OSAlarmHandler);
void OSCancelAlarm(OSAlarm*);
OSTime OSGetTime(void);
BOOL OSDisableInterrupts(void);
BOOL OSEnableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL);
void OSReport(const char*, ...);
void OSSwitchFiber(u32, u32);
void OSSwitchFiberEx(u32, u32, u32, u32, u32, u32);
#ifdef __cplusplus
}
#endif
#endif
