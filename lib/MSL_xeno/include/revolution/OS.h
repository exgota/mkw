#ifndef MSL_XENO_REVOLUTION_OS_H
#define MSL_XENO_REVOLUTION_OS_H

#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

#define __OSCurrHeap __OSCurrentHeap
extern volatile s32 __OSCurrHeap;

u32 OSGetConsoleType(void);
void OSReport(const char* msg, ...);
void* OSGetArenaLo(void);
void* OSGetArenaHi(void);
void OSSetArenaLo(void* addr);
void* OSInitAlloc(void* arenaStart, void* arenaEnd, int maxHeaps);
s32 OSCreateHeap(void* start, void* end);
s32 OSSetCurrentHeap(s32 heap);
void OSFreeToHeap(s32 heap, void* ptr);

#ifdef __cplusplus
}
#endif

#endif
