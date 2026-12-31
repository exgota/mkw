// Adapted from xenoblade (CC0-1.0) - libs/NdevExi2A/include/NdevExi2A/DebuggerDriver.h
#ifndef RVL_SDK_NDEV_EXI2_AD_DEBUGGER_DRIVER_H
#define RVL_SDK_NDEV_EXI2_AD_DEBUGGER_DRIVER_H
#include <types.h>
#include <revolution/OS.h>
#ifdef __cplusplus
extern "C" {
#endif

void DBInitComm(u8** flagOut, OSInterruptHandler handler);
void DBInitInterrupts(void);
u32 DBQueryData(void);
BOOL DBRead(void* dst, u32 size);
BOOL DBWrite(const void* src, u32 size);
void DBOpen(void);
void DBClose(void);

#ifdef __cplusplus
}
#endif
#endif
