#include <rk_types.h>
#include <stdio.h>

extern int printf(const char* fmt, ...);
extern void OSReport(const char* fmt, ...);
extern void OSPanic(const char* file, int line, const char* msg, ...);
extern void OSRegisterVersion(const char* version);

extern void* NHTTPi_GetSystemInfoP(void);
extern void* NHTTPi_GetBgnEndInfoP(void* sysInfo);
extern void* NHTTPi_GetMutexInfoP(void* sysInfo);
extern void* NHTTPi_alloc(u32 size, int align);
extern void NHTTPi_free(void* ptr);
extern void* NHTTPi_memclr(void* ptr, u32 len);
extern void* NHTTPi_memcpy(void* dst, const void* src, u32 len);
extern u32 NHTTPi_strlen(const char* str);
extern int NHTTPi_Base64Encode(char* dst, const char* src);
extern int NHTTPi_GetError(void* bgnEnd);
extern int NHTTPi_Startup(void* sysInfo, void* allocFunc, void* freeFunc, u32 prio);
extern void NHTTPi_CleanupAsync(void* sysInfo, void* callback);
extern void NHTTP_DestroyRequest(void* sysInfo, void* req);
extern int NHTTP_AddHeaderField(void* req, void* bgnEnd, const char* label, const char* value);
extern int NHTTP_AddPostDataAscii(void* req, void* bgnEnd, const char* label, const char* value);
extern int NHTTP_CancelRequestAsync(void* sysInfo, int reqId);
extern void NHTTP_DestroyResponse(void* mutexInfo, void* res);
extern int NHTTPi_OmitConnectionList(void* mutexInfo, void* conn);
extern void* NHTTPi_Connection2Request(void* mutexInfo, void* conn);
extern void* NHTTPi_Connection2Response(void* mutexInfo, void* conn);
extern void* NHTTPi_Request2Connection(void* mutexInfo, void* req);
extern void* NHTTPi_Response2Connection(void* mutexInfo, void* res);
extern void* NHTTPi_GetConnection(void* mutexInfo, void* conn);
extern void* NHTTPi_GetRequest(void* mutexInfo, void* handle);
extern void* NHTTPi_GetResponse(void* mutexInfo, void* handle);
extern u32 NHTTPi_GetVirtualContentLength(void* conn);

typedef struct NHTTPConnectionApi NHTTPConnectionApi;
typedef int (*NHTTPConnCallback)(NHTTPConnectionApi* conn, int event, void* param);
typedef void (*NHTTPReqCallback)(int err, void* res, void* userParam);
typedef int (*NHTTPPostSendFunc)(const char* label, char** buf, u32* len, u32 offset, void* userParam);
typedef void* (*NHTTPBufFullFunc)(void** buf, u32* size, u32 virtualLen, void* allocFunc, void* freeFunc, void* userParam);

extern NHTTPConnectionApi* __NHTTPCreateConnection(const char* url, int method, void* bodyBuf,
                                                   u32 bodyBufSize, NHTTPConnCallback callback,
                                                   void* userParam);
extern int NHTTPStartConnection(NHTTPConnectionApi* conn);
extern int NHTTPGetBodyBuffer(NHTTPConnectionApi* conn, void** bufOut, u32* sizeOut);
extern void* NHTTPGetUserParam(NHTTPConnectionApi* conn);
extern int NHTTPGetConnectionError(NHTTPConnectionApi* conn);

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

typedef struct NHTTPResponseApi {
    int hdrLen;
    u32 bodyLen;
    u8 pad08[0x0C];
    int hasResultCode;
    int resultCode;
    u32 bodyBufSize;
    u8 pad20[0x08];
    void* bodyBuf;
    NHTTPBufFullFunc bufFullCb;
    void* freeCb;
    u8 pad34[0x404];
    void* userParam;
} NHTTPResponseApi;

typedef struct NHTTPRequestApi {
    int isCancel;
    int isSent;
    int isSSL;
    int useProxy;
    int isRawPost;
    u8 pad14[0x18];
    NHTTPResponseApi* res;
    u8 pad30[0x80];
    const char* clientCert;
    u32 clientCertLen;
    const char* privateKey;
    u32 privateKeyLen;
    const char* rootCA;
    u32 rootCALen;
    int useBuiltinClientCert;
    u32 verifyOption;
    u32 unkD0;
    void* sslCallbackParam;
    u32 builtinRootCA;
    u32 builtinClientCert;
    char proxyHost[0x100];
    int proxyPort;
    char proxyAuth[0x5C];
    int proxyAuthLen;
    int recvBufSize;
    u8 pad248[0x08];
    NHTTPPostSendFunc postSendCb;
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

typedef struct NHTTPProxyEntry {
    u8 useProxy;
    u8 useAuth;
    u8 pad02[2];
    char host[0x100];
    u16 port;
    char user[0x21];
    char pass[0x21];
} NHTTPProxyEntry;

typedef struct NHTTPBgnEndApi {
    u8 pad00[0x28];
    NHTTPProxyEntry httpProxy;
    NHTTPProxyEntry httpsProxy;
} NHTTPBgnEndApi;

static const char* __NHTTPVersion =
    "<< RVL_SDK - NHTTP \trelease build: Oct 11 2007 20:49:15 (0x4199_60726) >>";
static int s_isRegistered;

void NHTTPStartupUnofficial(void) {
    OSRegisterVersion(
        "<< RVL_SDK - NHTTP \trelease build: Oct 11 2007 20:49:15 (0x4199_60726) UNOFFICIAL >>");
}

int NHTTPStartup(void* allocFunc, void* freeFunc, u32 threadPrio) {
    void* sysInfo = NHTTPi_GetSystemInfoP();
    if (!s_isRegistered) {
        OSRegisterVersion(__NHTTPVersion);
        s_isRegistered = 1;
    }
    return NHTTPi_Startup(sysInfo, allocFunc, freeFunc, threadPrio) ? 0 : -1;
}

void NHTTPCleanupAsync(void* callback) {
    void* sysInfo = NHTTPi_GetSystemInfoP();
    NHTTPi_CleanupAsync(sysInfo, callback);
}

int NHTTPGetError(void) {
    return NHTTPi_GetError(NHTTPi_GetSystemInfoP());
}

static inline int TemplatePostSend(void* mutexInfo, NHTTPConnectionApi* c, NHTTPPostSendParam* p) {
    if (c != NULL) {
        NHTTPRequestApi* req = (NHTTPRequestApi*)NHTTPi_Connection2Request(mutexInfo, c);
        if (req != NULL) {
            NHTTPPostSendFunc cb = req->postSendCb;
            if (cb != NULL) {
                return cb(p->label, &p->buf, &p->len, p->offset, NHTTPGetUserParam(c));
            }
        }
    }
    return -1;
}

static inline int TemplateBufFull(void* mutexInfo, NHTTPConnectionApi* c, NHTTPBufParam* p) {
    if (c != NULL) {
        NHTTPResponseApi* res = (NHTTPResponseApi*)NHTTPi_Connection2Response(mutexInfo, c);
        if (res != NULL) {
            NHTTPBufFullFunc cb = res->bufFullCb;
            if (cb != NULL) {
                void* oldBuf = p->buf;
                u32 vlen = NHTTPi_GetVirtualContentLength(c);
                void* userParam = NHTTPGetUserParam(c);
                p->buf = cb(&oldBuf, &p->size, vlen, (void*)NHTTPi_alloc,
                            (void*)NHTTPi_free, userParam);
                if (p->buf != NULL && oldBuf != NULL) {
                    p->offset = 0;
                }
            }
        }
    }
    return 0;
}

static inline int TemplateComplete(void* mutexInfo, NHTTPConnectionApi* c) {
    if (c != NULL) {
        NHTTPReqCallback cb = c->reqCallback;
        if (cb != NULL) {
            NHTTPResponseApi* res = (NHTTPResponseApi*)NHTTPi_Connection2Response(mutexInfo, c);
            if (res != NULL) {
                int err = NHTTPGetConnectionError(c);
                void* userParam = NHTTPGetUserParam(c);
                cb(err, res, userParam);
            }
        }
    }
    return 0;
}

int NHTTPi_TemplateConnectionCallback(NHTTPConnectionApi* conn, int event, void* param) {
    void* mutexInfo = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    NHTTPConnectionApi* c = (NHTTPConnectionApi*)NHTTPi_GetConnection(mutexInfo, conn);
    int ret = 0;

    switch (event) {
    case 1:
        ret = TemplatePostSend(mutexInfo, c, (NHTTPPostSendParam*)param);
        break;
    case 2:
        ret = TemplateBufFull(mutexInfo, c, (NHTTPBufParam*)param);
        break;
    case 3:
        break;
    case 4:
        ret = TemplateComplete(mutexInfo, c);
        break;
    default:
        break;
    }

    return ret;
}

NHTTPRequestApi* __NHTTPCreateRequestEx(const char* url, int method, void* bodyBuf,
                                        u32 bodyBufSize, NHTTPReqCallback callback,
                                        void* userParam, NHTTPBufFullFunc bufFullCb,
                                        void* freeCb);

NHTTPRequestApi* __NHTTPCreateRequest(const char* url, int method, void* bodyBuf,
                                      u32 bodyBufSize, NHTTPReqCallback callback,
                                      void* userParam) {
    return __NHTTPCreateRequestEx(url, method, bodyBuf, bodyBufSize, callback, userParam,
                                  NULL, NULL);
}

NHTTPRequestApi* __NHTTPCreateRequestEx(const char* url, int method, void* bodyBuf,
                                        u32 bodyBufSize, NHTTPReqCallback callback,
                                        void* userParam, NHTTPBufFullFunc bufFullCb,
                                        void* freeCb) {
    NHTTPConnectionApi* conn = __NHTTPCreateConnection(url, method, bodyBuf, bodyBufSize,
                                                       NHTTPi_TemplateConnectionCallback, userParam);
    NHTTPRequestApi* req = NULL;
    if (conn != NULL) {
        void* sysInfo = NHTTPi_GetSystemInfoP();
        void* mutexInfo = NHTTPi_GetMutexInfoP(sysInfo);
        NHTTPConnectionApi* c = (NHTTPConnectionApi*)NHTTPi_GetConnection(mutexInfo, conn);
        req = (NHTTPRequestApi*)NHTTPi_Connection2Request(mutexInfo, c);
        if (req != NULL) {
            if (req->res != NULL) {
                c->reqCallback = callback;
                req->res->bufFullCb = bufFullCb;
                req->res->freeCb = freeCb;
                return req;
            }
            NHTTP_DestroyRequest(sysInfo, req);
            NHTTPi_OmitConnectionList(mutexInfo, c);
            NHTTPi_free(c);
            req = NULL;
        }
    }
    return req;
}

int NHTTPAddHeaderField(void* handle, const char* label, const char* value) {
    void* sysInfo = NHTTPi_GetSystemInfoP();
    NHTTPRequestApi* req = (NHTTPRequestApi*)NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(sysInfo), handle);
    void* bgnEnd = NHTTPi_GetBgnEndInfoP(sysInfo);
    if (req == NULL) {
        return -1;
    }
    if (req->isSent != 0) {
        printf("%s can be called before NHTTPStartConnection()\n", __func__);
        return -1;
    }
    return NHTTP_AddHeaderField(req, bgnEnd, label, value) ? 0 : -1;
}

int NHTTPAddPostDataAscii(void* handle, const char* label, const char* value) {
    void* sysInfo = NHTTPi_GetSystemInfoP();
    NHTTPRequestApi* req = (NHTTPRequestApi*)NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(sysInfo), handle);
    void* bgnEnd = NHTTPi_GetBgnEndInfoP(sysInfo);
    if (req == NULL) {
        return -1;
    }
    if (req->isSent != 0) {
        printf("%s can be called before NHTTPStartConnection()\n", __func__);
        return -1;
    }
    return NHTTP_AddPostDataAscii(req, bgnEnd, label, value) ? 0 : -1;
}

int NHTTPAddPostDataBinary(void* handle) {
    (void)handle;
    printf("%s can be called before NHTTPStartConnection()\n", __func__);
    return -1;
}

int NHTTPAddPostDataRaw(void* handle) {
    (void)handle;
    printf("%s can be called before NHTTPStartConnection()\n", __func__);
    printf("already called NHTTPAddPostDataAscii or NHTTPAddPostDataBinary (exclusive fucntion)\n");
    return -1;
}

int NHTTPSetPostDataEncoding(void* handle) {
    (void)handle;
    printf("%s can be called before NHTTPStartConnection()\n", __func__);
    return -1;
}

int NHTTPSendRequestAsync(void* req) {
    void* mutexInfo = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    NHTTPConnectionApi* c = (NHTTPConnectionApi*)NHTTPi_Request2Connection(mutexInfo, req);
    if (c != NULL && NHTTPStartConnection(c) == 0) {
        return c->reqId;
    }
    return -1;
}

int NHTTPCancelRequestAsync(int reqId) {
    void* sysInfo = NHTTPi_GetSystemInfoP();
    return NHTTP_CancelRequestAsync(sysInfo, reqId) ? 0 : -1;
}

void NHTTPDestroyResponse(void* res) {
    void* mutexInfo = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    NHTTPConnectionApi* c = (NHTTPConnectionApi*)NHTTPi_Response2Connection(mutexInfo, res);
    if (c != NULL) {
        if (NHTTPi_Connection2Response(mutexInfo, c) != NULL) {
            NHTTP_DestroyResponse(mutexInfo, c->res);
        }
        NHTTPi_OmitConnectionList(mutexInfo, c);
        NHTTPi_free(c);
    }
}

int NHTTPGetBodyAll(void* res, void** bufOut) {
    void* mutexInfo = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    NHTTPConnectionApi* c = (NHTTPConnectionApi*)NHTTPi_Response2Connection(mutexInfo, res);
    if (c != NULL) {
        u32 size = 0;
        return NHTTPGetBodyBuffer(c, bufOut, &size);
    }
    return -1;
}

int NHTTPGetResultCode(void* handle) {
    void* mutexInfo = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    NHTTPResponseApi* res = (NHTTPResponseApi*)NHTTPi_GetResponse(mutexInfo, handle);
    if (res == NULL) {
        return -1;
    }
    if (res->hasResultCode != 0) {
        return res->resultCode;
    }
    return -1;
}

int NHTTPSetVerifyOption(void* handle, u32 verifyOption) {
    void* mutexInfo = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    NHTTPRequestApi* req = (NHTTPRequestApi*)NHTTPi_GetRequest(mutexInfo, handle);
    if (req == NULL) {
        return -1;
    }
    req->verifyOption = verifyOption;
    return 0;
}

int NHTTPSetProxy(void* handle, const char* host, int port, const char* user, const char* pass) {
    char authBuf[65];
    void* mutexInfo = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    NHTTPRequestApi* req = (NHTTPRequestApi*)NHTTPi_GetRequest(mutexInfo, handle);
    u32 hostLen;

    if (req == NULL || host == NULL) {
        return -1;
    }
    hostLen = NHTTPi_strlen(host);
    if ((int)hostLen > 256) {
        printf("proxy-address exceeded 256 characters\n");
        return -1;
    }
    NHTTPi_memcpy(req->proxyHost, host, hostLen);
    req->proxyPort = port;

    if (user != NULL && pass != NULL) {
        u32 userLen = NHTTPi_strlen(user);
        u32 passLen = NHTTPi_strlen(pass);
        if ((int)userLen > 32) {
            printf("username exceeded 32 characters\n");
            return -1;
        }
        if ((int)passLen > 32) {
            printf("password exceeded 32 characters\n");
            return -1;
        }
        NHTTPi_memclr(authBuf, 65);
        NHTTPi_memcpy(authBuf, user, userLen);
        NHTTPi_memcpy(&authBuf[userLen], ":", 1);
        NHTTPi_memcpy(&authBuf[userLen + 1], pass, passLen);
        req->proxyAuthLen = NHTTPi_Base64Encode(req->proxyAuth, authBuf);
    }

    req->useProxy = 1;
    return 0;
}

int NHTTPSetProxyDefault(void* handle) {
    void* sysInfo = NHTTPi_GetSystemInfoP();
    NHTTPRequestApi* req = (NHTTPRequestApi*)NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(sysInfo), handle);
    NHTTPBgnEndApi* bgnEnd = (NHTTPBgnEndApi*)NHTTPi_GetBgnEndInfoP(sysInfo);
    NHTTPProxyEntry* proxy;

    if (req->isSSL != 0) {
        proxy = &bgnEnd->httpsProxy;
    } else {
        proxy = &bgnEnd->httpProxy;
    }

    if (proxy->useProxy == 1) {
        const char* user = NULL;
        const char* pass = NULL;
        int ret;
        if (proxy->useAuth == 1) {
            user = proxy->user;
            pass = proxy->pass;
        }
        OSReport("Using proxy server %s:%d (%s/%s).\n", proxy->host, proxy->port,
                 user != NULL ? user : "[no-auth]",
                 pass != NULL ? pass : "[no-auth]");
        ret = NHTTPSetProxy(req, proxy->host, proxy->port, user, pass);
        if (ret < 0) {
            OSReport("NHTTPSetProxy failed.(%d)\n", ret);
            OSPanic("d_nhttp.c", 893, "NHTTPSetProxy");
        } else {
            return 0;
        }
    }
    return -1;
}

int NHTTPSetRootCADefault(void* handle) {
    void* mutexInfo = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    NHTTPRequestApi* req = (NHTTPRequestApi*)NHTTPi_GetRequest(mutexInfo, handle);
    int ret;
    if (req == NULL) {
        ret = -1;
    } else {
        req->builtinRootCA = 0;
        req->rootCA = NULL;
        req->rootCALen = 0;
        ret = 0;
    }
    return ret;
}

int NHTTPSetClientCertDefault(void* handle) {
    void* mutexInfo = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    NHTTPRequestApi* req = (NHTTPRequestApi*)NHTTPi_GetRequest(mutexInfo, handle);
    int ret;
    if (req == NULL) {
        ret = -1;
    } else {
        req->builtinClientCert = 0;
        req->useBuiltinClientCert = 1;
        req->clientCert = NULL;
        req->clientCertLen = 0;
        req->privateKey = NULL;
        req->privateKeyLen = 0;
        ret = 0;
    }
    return ret;
}

int NHTTPDisableVerifyOptionForDebug(void* handle) {
    (void)handle;
    printf("%s can be called before NHTTPStartConnection()\n", __func__);
    return -1;
}
