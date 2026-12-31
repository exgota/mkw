#include <rk_types.h>
#include <stdio.h>

extern int printf(const char* fmt, ...);
extern void OSReport(const char* fmt, ...);
extern void OSPanic(const char* file, int line, const char* msg, ...);
extern s32 NCDGetCurrentIpConfig(void* info);
extern s32 SOClose(s32 fd);

typedef void* (*NHTTPAlloc)(u32 size, int align);
typedef void (*NHTTPFree)(void* ptr);
typedef void (*NHTTPCleanupCallback)(void);

typedef struct NHTTPBgnEndInfo {
    u8 ipConfig[0x7C4];
    NHTTPAlloc allocFunc;
    NHTTPFree freeFunc;
    int isInit;
    s32 socketFd;
    int sslError;
    int error;
    int isExit;
    void* threadStack;
    int unk7E4;
} NHTTPBgnEndInfo;

extern void* NHTTPi_GetSystemInfoP(void);
extern NHTTPBgnEndInfo* NHTTPi_GetBgnEndInfoP(void* sysInfo);
extern void* NHTTPi_GetListInfoP(void* sysInfo);
extern void* NHTTPi_GetReqInfoP(void* sysInfo);
extern void* NHTTPi_GetMutexInfoP(void* sysInfo);
extern void* NHTTPi_GetThreadInfoP(void* sysInfo);
extern void NHTTPi_InitListInfo(void* listInfo);
extern void NHTTPi_InitRequestInfo(void* reqInfo);
extern void NHTTPi_initLockReqList(void* mutexInfo);
extern void NHTTPi_exitLockReqList(void);
extern void NHTTPi_InitConnectionList(void);
extern int NHTTPi_createCommThread(void* threadInfo, u32 prio, void* stack);
extern void NHTTPi_destroyCommThread(void* threadInfo, NHTTPBgnEndInfo* bgnEndInfo);
extern void NHTTPi_CheckCurrentThread(void* threadInfo, int flag);
extern void NHTTPi_cancelAllRequests(void* sysInfo);
extern int NHTTPi_GetConnectionListLength(void);

void NHTTPi_InitBgnEndInfo(NHTTPBgnEndInfo* info) {
    info->sslError = 0;
    info->error = 0;
    info->allocFunc = NULL;
    info->freeFunc = NULL;
    info->isInit = 0;
    info->socketFd = -1;
    info->isExit = 0;
    info->threadStack = NULL;
    info->unk7E4 = 0;
}

void* NHTTPi_alloc(u32 size, int align) {
    NHTTPBgnEndInfo* info = (NHTTPBgnEndInfo*)NHTTPi_GetSystemInfoP();
    if (info->allocFunc != NULL) {
        return info->allocFunc(size, align);
    }
    return NULL;
}

void NHTTPi_free(void* ptr) {
    NHTTPBgnEndInfo* info = (NHTTPBgnEndInfo*)NHTTPi_GetSystemInfoP();
    if (info->freeFunc != NULL) {
        info->freeFunc(ptr);
    }
}

void NHTTPi_SetError(NHTTPBgnEndInfo* info, int err) {
    info->error = err;
}

void NHTTPi_SetSSLError(NHTTPBgnEndInfo* info, int err) {
    info->sslError = err;
}

int NHTTPi_GetError(NHTTPBgnEndInfo* info) {
    return info->sslError;
}

int NHTTPi_Startup(void* sysInfo, NHTTPAlloc allocFunc, NHTTPFree freeFunc, u32 threadPrio) {
    NHTTPBgnEndInfo* bgnEnd = NHTTPi_GetBgnEndInfoP(sysInfo);
    void* listInfo = NHTTPi_GetListInfoP(sysInfo);
    void* reqInfo = NHTTPi_GetReqInfoP(sysInfo);
    void* mutexInfo = NHTTPi_GetMutexInfoP(sysInfo);
    void* threadInfo = NHTTPi_GetThreadInfoP(sysInfo);
    s32 err;

    bgnEnd->allocFunc = allocFunc;
    bgnEnd->freeFunc = freeFunc;
    bgnEnd->error = 0;
    bgnEnd->sslError = 0;
    bgnEnd->isExit = 0;

    NHTTPi_InitListInfo(listInfo);
    NHTTPi_InitRequestInfo(reqInfo);
    NHTTPi_initLockReqList(mutexInfo);
    NHTTPi_InitConnectionList();

    bgnEnd->socketFd = -1;
    bgnEnd->threadStack = NHTTPi_alloc(0x2000, 8);
    if (bgnEnd->threadStack == NULL) {
        bgnEnd->error = 1;
        NHTTPi_exitLockReqList();
        return 0;
    }

    if (!NHTTPi_createCommThread(threadInfo, threadPrio, bgnEnd->threadStack)) {
        bgnEnd->error = 9;
        NHTTPi_free(bgnEnd->threadStack);
        bgnEnd->threadStack = NULL;
        NHTTPi_exitLockReqList();
        return 0;
    }

    err = NCDGetCurrentIpConfig(bgnEnd);
    if (err < 0) {
        OSReport("NCDGetCurrentIpConfig err = %d\n", err);
        OSPanic("NHTTP_bgnend.c", 230, "NCDGetCurrentIpConfig");
    }

    bgnEnd->isInit = 1;
    return 1;
}

void NHTTPi_CleanupAsync(void* sysInfo, NHTTPCleanupCallback callback) {
    NHTTPBgnEndInfo* bgnEnd = NHTTPi_GetBgnEndInfoP(sysInfo);
    void* threadInfo = NHTTPi_GetThreadInfoP(sysInfo);
    int len;

    NHTTPi_CheckCurrentThread(threadInfo, 1);
    NHTTPi_cancelAllRequests(sysInfo);
    NHTTPi_destroyCommThread(threadInfo, bgnEnd);
    NHTTPi_free(bgnEnd->threadStack);
    bgnEnd->threadStack = NULL;
    NHTTPi_exitLockReqList();
    bgnEnd->isInit = 0;

    if (callback != NULL) {
        callback();
    }

    len = NHTTPi_GetConnectionListLength();
    if (len != 0) {
        printf("*warning: %d connections rests! Please free connections.\n", len);
    }

    if (bgnEnd->socketFd >= 0) {
        SOClose(bgnEnd->socketFd);
        bgnEnd->socketFd = -1;
    }
}
