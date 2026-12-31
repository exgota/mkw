#include <rk_types.h>

extern void* NHTTPi_GetSystemInfoP(void);
extern void* NHTTPi_GetBgnEndInfoP(void* sysInfo);
extern void* NHTTPi_GetMutexInfoP(void* sysInfo);
extern void* NHTTPi_alloc(u32 size, int align);
extern void NHTTPi_free(void* ptr);
extern void* NHTTPi_memclr(void* ptr, u32 len);
extern void NHTTPi_SetError(void* bgnEnd, int err);
extern void* NHTTP_CreateRequest(void* bgnEnd, const char* url, int method, void* bodyBuf,
                                 u32 bodyBufSize, void* userParam, void* postCallback,
                                 void* freeCallback);
extern int NHTTP_SendRequestAsync(void* sysInfo, void* req);
extern int NHTTPi_CommitConnectionList(void* mutexInfo, void* conn);
extern void* NHTTPi_Connection2Response(void* mutexInfo, void* conn);
extern void* NHTTPi_GetConnection(void* mutexInfo, void* conn);
extern void NHTTPi_SetVirtualContentLength(void* conn, u32 len);

typedef struct NHTTPConnectionApi NHTTPConnectionApi;
typedef int (*NHTTPConnCallback)(NHTTPConnectionApi* conn, int event, void* param);
typedef void (*NHTTPReqCallback)(int err, void* res, void* userParam);

typedef struct NHTTPResponseApi {
    int hdrLen;
    u32 bodyLen;
    u8 pad08[0x0C];
    int hasResultCode;
    int resultCode;
    u32 bodyBufSize;
    u8 pad20[0x08];
    void* bodyBuf;
    void* bufFullCb;
    void* freeCb;
    u8 pad34[0x404];
    void* userParam;
} NHTTPResponseApi;

typedef struct NHTTPRequestApi {
    u8 pad00[0x2C];
    NHTTPResponseApi* res;
} NHTTPRequestApi;

struct NHTTPConnectionApi {
    int status;
    int error;
    int sslError;
    int isRunning;
    NHTTPRequestApi* req;
    NHTTPResponseApi* res;
    int reqId;
    NHTTPConnCallback callback;
    struct NHTTPConnectionApi* next;
    char* postBuf;
    u32 postBufLen;
    u32 virtualContentLen;
    NHTTPReqCallback reqCallback;
    u8 pad34[0x0C];
    u8 recvBuf[0x8000];
    u32 recvBufOff;
    u32 recvBufLen;
    u8 pad8048[0x18];
};

NHTTPConnectionApi* __NHTTPCreateConnection(const char* url, int method, void* bodyBuf,
                                            u32 bodyBufSize, NHTTPConnCallback callback,
                                            void* userParam) {
    NHTTPConnectionApi* conn;
    void* sysInfo = NHTTPi_GetSystemInfoP();
    void* bgnEnd = NHTTPi_GetBgnEndInfoP(sysInfo);
    void* mutexInfo = NHTTPi_GetMutexInfoP(sysInfo);

    conn = (NHTTPConnectionApi*)NHTTPi_alloc(sizeof(NHTTPConnectionApi), 32);
    if (conn == NULL) {
        NHTTPi_SetError(bgnEnd, 1);
        return NULL;
    }
    NHTTPi_memclr(conn, sizeof(NHTTPConnectionApi));

    conn->req = (NHTTPRequestApi*)NHTTP_CreateRequest(bgnEnd, url, method, bodyBuf, bodyBufSize,
                                                      userParam, NULL, NULL);
    if (conn->req == NULL) {
        NHTTPi_free(conn);
        return NULL;
    }

    conn->res = conn->req->res;
    conn->status = 0;
    conn->callback = callback;
    conn->postBuf = NULL;
    conn->postBufLen = 0;
    conn->reqId = -1;
    NHTTPi_CommitConnectionList(mutexInfo, conn);
    conn->error = 15;
    conn->sslError = 0;
    conn->isRunning = 1;
    NHTTPi_SetVirtualContentLength(conn, 0);
    conn->reqCallback = NULL;
    conn->recvBufOff = 0;
    conn->recvBufLen = 0;
    NHTTPi_memclr(conn->recvBuf, 0x8000);
    return conn;
}

int NHTTPStartConnection(NHTTPConnectionApi* conn) {
    void* sysInfo = NHTTPi_GetSystemInfoP();
    void* mutexInfo = NHTTPi_GetMutexInfoP(sysInfo);
    NHTTPConnectionApi* c = (NHTTPConnectionApi*)NHTTPi_GetConnection(mutexInfo, conn);
    if (c == NULL) {
        return -1;
    }
    if (c->req == NULL) {
        return -1;
    }
    c->reqId = NHTTP_SendRequestAsync(sysInfo, c->req);
    if (c->reqId >= 0) {
        c->status = 1;
    }
    return 0;
}

int NHTTPGetBodyBuffer(NHTTPConnectionApi* conn, void** bufOut, u32* sizeOut) {
    void* mutexInfo = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    NHTTPConnectionApi* c = (NHTTPConnectionApi*)NHTTPi_GetConnection(mutexInfo, conn);
    if (c != NULL) {
        NHTTPResponseApi* res = (NHTTPResponseApi*)NHTTPi_Connection2Response(mutexInfo, c);
        if (res != NULL) {
            *bufOut = res->bodyBuf;
            *sizeOut = res->bodyBufSize;
            return (int)res->bodyLen;
        }
        return -1;
    }
    return -1;
}

void* NHTTPGetUserParam(NHTTPConnectionApi* conn) {
    void* mutexInfo = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    NHTTPConnectionApi* c = (NHTTPConnectionApi*)NHTTPi_GetConnection(mutexInfo, conn);
    if (c != NULL) {
        NHTTPResponseApi* res = (NHTTPResponseApi*)NHTTPi_Connection2Response(mutexInfo, c);
        if (res != NULL) {
            return res->userParam;
        }
        return NULL;
    }
    return NULL;
}

int NHTTPGetConnectionError(NHTTPConnectionApi* conn) {
    void* mutexInfo = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    NHTTPConnectionApi* c = (NHTTPConnectionApi*)NHTTPi_GetConnection(mutexInfo, conn);
    if (c != NULL) {
        return c->error;
    }
    return -1;
}
