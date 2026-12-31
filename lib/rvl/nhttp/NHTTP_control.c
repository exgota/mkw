#include <rk_types.h>
#include <rvl/os/osMutex.h>

extern int printf(const char* fmt, ...);
extern void OSInitCond(void* cond);
extern void OSSignalCond(void* cond);
extern void NHTTPi_lockReqList(void* mutexInfo);
extern void NHTTPi_unlockReqList(void* mutexInfo);
extern void NHTTPi_InitBgnEndInfo(void* info);
extern void NHTTPi_InitListInfo(void* info);
extern void NHTTPi_InitRequestInfo(void* info);
extern void NHTTPi_InitMutexInfo(void* info);
extern void NHTTPi_InitThreadInfo(void* info);

typedef struct NHTTPSyncInfo {
    int isInit;
    OSMutex mutex;
    u8 cond[0x24];
} NHTTPSyncInfo;

typedef struct NHTTPSystemInfo {
    u8 bgnEnd[0x800];
    u8 list[0x008];
    u8 req[0x004];
    u8 mutex[0x034];
    u8 thread[0x460];
} NHTTPSystemInfo;

typedef struct NHTTPResCtrl {
    u32 unk00;
    u32 bodyLen;
    u8 pad08[0x14];
    u32 bodyBufSize;
    u8 pad20[0x08];
    void* bodyBuf;
} NHTTPResCtrl;

typedef struct NHTTPPostSendParam {
    const char* label;
    char* buf;
    u32 len;
    u32 offset;
} NHTTPPostSendParam;

typedef struct NHTTPBufParam {
    void* buf;
    u32 size;
    u32 offset;
} NHTTPBufParam;

typedef int (*NHTTPConnectionCallback)(void* conn, int event, void* param);

typedef struct NHTTPConnection {
    u32 unk00;
    int error;
    int sslError;
    int isRunning;
    void* req;
    NHTTPResCtrl* res;
    void* userParam;
    NHTTPConnectionCallback callback;
    struct NHTTPConnection* next;
    char* postBuf;
    u32 postBufLen;
    u32 virtualContentLen;
} NHTTPConnection;

static NHTTPSyncInfo s_syncInfo;
static NHTTPSystemInfo s_systemInfo;
static NHTTPSystemInfo* s_systemInfoP;
static NHTTPConnection* s_connectionList;

void NHTTPi_NotifyCompletion(NHTTPConnection* conn) {
    NHTTPSyncInfo* sync = &s_syncInfo;
    if (sync->isInit == 0) {
        OSInitMutex(&sync->mutex);
        OSInitCond(sync->cond);
        sync->isInit = 1;
    }
    OSLockMutex(&sync->mutex);
    conn->isRunning = 0;
    OSSignalCond(sync->cond);
    OSUnlockMutex(&sync->mutex);
}

NHTTPConnection* NHTTPi_ControlConnectionList(void* mutexInfo, void* key, u32 op) {
    NHTTPConnection* result = NULL;
    NHTTPConnection** prevPtr;

    NHTTPi_lockReqList(mutexInfo);

    if (op == 3) {
        NHTTPConnection* conn = (NHTTPConnection*)key;
        result = conn;
        conn->next = s_connectionList;
        s_connectionList = conn;
    } else {
        prevPtr = &s_connectionList;
        while (*prevPtr != NULL) {
            NHTTPConnection* cur = *prevPtr;
            switch (op) {
            case 0:
                if (cur == key) {
                    result = cur;
                }
                break;
            case 1:
                if (cur->req == key) {
                    result = cur;
                }
                break;
            case 2:
                if (cur->res == key) {
                    result = cur;
                }
                break;
            case 4:
                if (cur == key) {
                    result = cur;
                    *prevPtr = cur->next;
                }
                break;
            }
            if (result != NULL) {
                break;
            }
            prevPtr = &(*prevPtr)->next;
        }
    }

    NHTTPi_unlockReqList(mutexInfo);
    return result;
}

int NHTTPi_CommitConnectionList(void* mutexInfo, NHTTPConnection* conn) {
    return -(NHTTPi_ControlConnectionList(mutexInfo, conn, 3) == (void*)0);
}

int NHTTPi_OmitConnectionList(void* mutexInfo, NHTTPConnection* conn) {
    return -(NHTTPi_ControlConnectionList(mutexInfo, conn, 4) == (void*)0);
}

void* NHTTPi_Connection2Request(void* mutexInfo, NHTTPConnection* conn) {
    NHTTPConnection* c = NHTTPi_ControlConnectionList(mutexInfo, conn, 0);
    if (c != NULL) {
        return c->req;
    }
    return NULL;
}

NHTTPResCtrl* NHTTPi_Connection2Response(void* mutexInfo, NHTTPConnection* conn) {
    NHTTPConnection* c = NHTTPi_ControlConnectionList(mutexInfo, conn, 0);
    if (c != NULL) {
        return c->res;
    }
    return NULL;
}

NHTTPConnection* NHTTPi_Request2Connection(void* mutexInfo, void* req) {
    return NHTTPi_ControlConnectionList(mutexInfo, req, 1);
}

NHTTPConnection* NHTTPi_Response2Connection(void* mutexInfo, void* res) {
    return NHTTPi_ControlConnectionList(mutexInfo, res, 2);
}

NHTTPConnection* NHTTPi_GetConnection(void* mutexInfo, NHTTPConnection* conn) {
    return NHTTPi_ControlConnectionList(mutexInfo, conn, 0);
}

void* NHTTPi_GetRequest(void* mutexInfo, void* handle) {
    NHTTPConnection* c = NHTTPi_ControlConnectionList(mutexInfo, handle, 0);
    if (c != NULL) {
        return c->req;
    }
    return handle;
}

void* NHTTPi_GetResponse(void* mutexInfo, void* handle) {
    NHTTPConnection* c = NHTTPi_ControlConnectionList(mutexInfo, handle, 0);
    if (c != NULL) {
        return c->res;
    }
    return handle;
}

int NHTTPi_GetConnectionListLength(void) {
    NHTTPConnection* p = s_connectionList;
    int len = 0;
    while (p != NULL) {
        p = p->next;
        len++;
    }
    return len;
}

static inline void SetPostBuf(void* mutexInfo, NHTTPConnection* conn, char* buf, u32 len) {
    NHTTPConnection* c = NHTTPi_GetConnection(mutexInfo, conn);
    if (c != NULL) {
        c->postBuf = buf;
        c->postBufLen = len;
    }
}

int NHTTPi_PostSendCallback(void* mutexInfo, NHTTPConnection* conn, const char* label, u32 offset) {
    int ret = -1;
    NHTTPPostSendParam param;

    if (NHTTPi_GetConnection(mutexInfo, conn) != NULL) {
        if (NHTTPi_Connection2Response(mutexInfo, conn) != NULL && conn->callback != NULL) {
            param.label = label;
            param.buf = conn->postBuf;
            param.len = conn->postBufLen;
            param.offset = offset;
            ret = conn->callback(conn, 1, &param);
            SetPostBuf(mutexInfo, conn, param.buf, param.len);
        }
    }
    return ret;
}

static inline void SetBodyBuf(void* mutexInfo, NHTTPConnection* conn, void* buf, u32 size, u32 offset) {
    NHTTPConnection* c = NHTTPi_GetConnection(mutexInfo, conn);
    if (c != NULL) {
        NHTTPResCtrl* res = NHTTPi_Connection2Response(mutexInfo, c);
        if (res != NULL) {
            res->bodyBuf = buf;
            res->bodyBufSize = size;
            res->bodyLen = offset;
        }
    }
}

void NHTTPi_BufferFullCallback(void* mutexInfo, NHTTPConnection* conn) {
    NHTTPResCtrl* res;
    NHTTPBufParam param;

    if (NHTTPi_GetConnection(mutexInfo, conn) != NULL) {
        res = NHTTPi_Connection2Response(mutexInfo, conn);
        if (res != NULL && conn->callback != NULL) {
            param.buf = res->bodyBuf;
            param.size = res->bodyBufSize;
            param.offset = res->bodyLen;
            conn->callback(conn, 2, &param);
            SetBodyBuf(mutexInfo, conn, param.buf, param.size, param.offset);
        }
    }
}

void NHTTPi_ReceivedCallback(void* mutexInfo, NHTTPConnection* conn) {
    NHTTPResCtrl* res;
    NHTTPBufParam param;

    if (NHTTPi_GetConnection(mutexInfo, conn) != NULL) {
        res = NHTTPi_Connection2Response(mutexInfo, conn);
        if (res != NULL && conn->callback != NULL) {
            param.buf = res->bodyBuf;
            param.size = res->bodyBufSize;
            param.offset = res->bodyLen;
            conn->callback(conn, 3, &param);
            SetBodyBuf(mutexInfo, conn, param.buf, param.size, param.offset);
        }
    }
}

void NHTTPi_CompleteCallback(void* mutexInfo, NHTTPConnection* conn) {
    if (NHTTPi_GetConnection(mutexInfo, conn) != NULL) {
        if (conn->callback != NULL) {
            conn->callback(conn, 4, NULL);
        }
    }
}

NHTTPSystemInfo* NHTTPi_GetSystemInfoP(void) {
    if (s_systemInfoP == NULL) {
        s_systemInfoP = &s_systemInfo;
        NHTTPi_InitBgnEndInfo(s_systemInfo.bgnEnd);
        NHTTPi_InitListInfo(s_systemInfo.list);
        NHTTPi_InitRequestInfo(s_systemInfo.req);
        NHTTPi_InitMutexInfo(s_systemInfo.mutex);
        NHTTPi_InitThreadInfo(s_systemInfo.thread);
    }
    return s_systemInfoP;
}

void* NHTTPi_GetBgnEndInfoP(NHTTPSystemInfo* sys) {
    return sys->bgnEnd;
}

void* NHTTPi_GetListInfoP(NHTTPSystemInfo* sys) {
    return sys->list;
}

void* NHTTPi_GetReqInfoP(NHTTPSystemInfo* sys) {
    return sys->req;
}

void* NHTTPi_GetThreadInfoP(NHTTPSystemInfo* sys) {
    return sys->thread;
}

void* NHTTPi_GetMutexInfoP(NHTTPSystemInfo* sys) {
    return sys->mutex;
}

void NHTTPi_SetVirtualContentLength(NHTTPConnection* conn, u32 len) {
    if (conn != NULL) {
        conn->virtualContentLen = len;
    }
}

u32 NHTTPi_GetVirtualContentLength(NHTTPConnection* conn) {
    if (conn != NULL) {
        return conn->virtualContentLen;
    }
    return 0;
}

void NHTTPi_InitConnectionList(void) {
    if (s_connectionList != NULL) {
        int len = NHTTPi_GetConnectionListLength();
        if (len != 0) {
            printf("*warning: %d connections rests! Please free connections.\n", len);
        }
    }
    s_connectionList = NULL;
}
