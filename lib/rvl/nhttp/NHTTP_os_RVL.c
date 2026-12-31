#include <rk_types.h>
#include <rvl/os/osMutex.h>
#include <rvl/os/osThread.h>

extern void OSReport(const char* fmt, ...);
extern void OSPanic(const char* file, int line, const char* msg, ...);
extern void OSInitMessageQueue(void* mq, void* msgArray, s32 msgCount);
extern int OSSendMessage(void* mq, void* msg, s32 flags);
extern int OSReceiveMessage(void* mq, void** msg, s32 flags);

extern int NHTTPi_IsCreateCommThreadMessageQueue(void* threadInfo);
extern void NHTTPi_IsCreateCommThreadMessageQueueOn(void* threadInfo);
extern void NHTTPi_CommThreadProcMain(void);

typedef struct NHTTPMutexInfo {
    OSMutex mutex;
    int isInit;
} NHTTPMutexInfo;

typedef struct NHTTPThreadInfo {
    u8 msgQueue[0x20];
    void* msgBuf[3];
    u8 pad2C[4];
    OSThread thread;
} NHTTPThreadInfo;

typedef struct NHTTPBgnEndInfoPartial {
    u8 pad[0x7DC];
    int isExit;
} NHTTPBgnEndInfoPartial;

void* NHTTPi_CommThreadProc(void* arg);

void NHTTPi_InitMutexInfo(NHTTPMutexInfo* info) {
    info->isInit = 0;
}

void NHTTPi_initLockReqList(NHTTPMutexInfo* info) {
    if (!info->isInit) {
        OSInitMutex(&info->mutex);
        info->isInit = 1;
    }
}

void NHTTPi_exitLockReqList(void) {
}

void NHTTPi_lockReqList(NHTTPMutexInfo* info) {
    OSLockMutex(&info->mutex);
}

void NHTTPi_unlockReqList(NHTTPMutexInfo* info) {
    OSUnlockMutex(&info->mutex);
}

int NHTTPi_createCommThread(NHTTPThreadInfo* info, u32 prio, void* stack) {
    if (!NHTTPi_IsCreateCommThreadMessageQueue(info)) {
        OSInitMessageQueue(info->msgQueue, info->msgBuf, 3);
        NHTTPi_IsCreateCommThreadMessageQueueOn(info);
    }

    OSCreateThread(&info->thread, NHTTPi_CommThreadProc, NULL,
                   (u8*)stack + 0x2000, 0x2000, prio, 0);
    OSResumeThread(&info->thread);
    return 1;
}

void NHTTPi_destroyCommThread(NHTTPThreadInfo* info, NHTTPBgnEndInfoPartial* bgnEnd) {
    bgnEnd->isExit = 1;
    OSSendMessage(info->msgQueue, NULL, 0);
    OSJoinThread(&info->thread, NULL);
}

void NHTTPi_idleCommThread(NHTTPThreadInfo* info) {
    void* msg;
    OSReceiveMessage(info->msgQueue, &msg, 1);
}

void NHTTPi_kickCommThread(NHTTPThreadInfo* info) {
    OSSendMessage(info->msgQueue, NULL, 0);
}

void NHTTPi_CheckCurrentThread(NHTTPThreadInfo* info, int isNotComm) {
    OSThread* cur = OSGetCurrentThread();
    OSThread* comm = &info->thread;
    if (cur != NULL) {
        if ((isNotComm == 0 && cur != comm) ||
            (isNotComm != 0 && cur == comm)) {
            OSReport("%s:illegal thread\n", __func__);
            OSPanic("NHTTP_os_RVL.c", 223, "halt\n");
        }
    }
}

void* NHTTPi_CommThreadProc(void* arg) {
    NHTTPi_CommThreadProcMain();
    return NULL;
}
