#ifndef VF_LOCAL_OS_H
#define VF_LOCAL_OS_H
#include "revolution/types.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef u32 OSTick;
typedef s64 OSTime;
typedef struct OSThread OSThread;
typedef struct OSMutex OSMutex;
typedef struct OSThreadQueue { OSThread* head; OSThread* tail; } OSThreadQueue;
typedef struct OSMutexLink { OSMutex* next; OSMutex* prev; } OSMutexLink;
struct OSMutex {
    OSThreadQueue queue;
    OSThread* thread;
    s32 count;
    OSMutexLink link;
};
typedef struct OSCalendarTime {
    int sec, min, hour, mday, mon, year, wday, yday, msec, usec;
} OSCalendarTime;
void OSInitMutex(OSMutex*);
void OSLockMutex(OSMutex*);
void OSUnlockMutex(OSMutex*);
OSTime OSGetTime(void);
void OSTicksToCalendarTime(OSTime, OSCalendarTime*);
void OSSleepTicks(OSTime);
#ifdef __cplusplus
}
#endif
#endif
