#include <rk_types.h>

extern void* NHTTPi_alloc(u32 size, int align);
extern void NHTTPi_free(void* ptr);
extern void NHTTPi_SetError(void* bgnEnd, int err);
extern void* NHTTPi_memcpy(void* dst, const void* src, u32 len);
extern void* NHTTPi_memclr(void* ptr, u32 len);
extern u32 NHTTPi_strlen(const char* str);
extern int NHTTPi_strnicmp(const char* s1, const char* s2, int len);
extern int NHTTPi_strToHex(const char* str, int len);
extern int NHTTPi_strtonum(const char* str, int len);
extern int NHTTPi_findNextLineHdrRecvBuf(const void* res, int start, int end, int* colonPos, int* crlfLen);
extern int NHTTPi_skipSpaceHdrRecvBuf(const void* res, int start, int end);
extern int NHTTPi_compareTokenN_HdrRecvBuf(const void* res, int start, int end, const char* token, char delim);
extern void* NHTTPi_GetBgnEndInfoP(void* sysInfo);
extern void* NHTTPi_GetListInfoP(void* sysInfo);
extern void* NHTTPi_GetReqInfoP(void* sysInfo);
extern void* NHTTPi_GetThreadInfoP(void* sysInfo);
extern void* NHTTPi_GetMutexInfoP(void* sysInfo);
extern void NHTTPi_lockReqList(void* mutexInfo);
extern void NHTTPi_unlockReqList(void* mutexInfo);
extern void NHTTPi_kickCommThread(void* threadInfo);
extern int NHTTPi_setReqQueue(void* listInfo, void* req);
extern int NHTTPi_freeReqQueue(void* listInfo, void* mutexInfo, int id);
extern void NHTTPi_allFreeReqQueue(void* listInfo, void* mutexInfo);
extern void NHTTPi_SocCancel(void* mutexInfo, void* req, s32 sock);
extern void* NHTTPi_Request2Connection(void* mutexInfo, void* req);
extern void* NHTTPi_Response2Connection(void* mutexInfo, void* res);
extern s32 SORecv(s32 s, void* buf, int len, int flags);

extern const char NHTTPi_defaultBoundary[];

typedef struct NHTTPHdrNode {
    struct NHTTPHdrNode* prev;
    struct NHTTPHdrNode* next;
    const char* label;
    const char* value;
    int valueLen;
    int unk14;
} NHTTPHdrNode;

typedef struct NHTTPReqQueueNode {
    struct NHTTPReqQueueNode* prev;
    struct NHTTPReqQueueNode* next;
    int id;
    struct NHTTPRequest* req;
    s32 socketFd;
} NHTTPReqQueueNode;

typedef struct NHTTPRequestInfo {
    volatile NHTTPReqQueueNode* curReqNode;
} NHTTPRequestInfo;

typedef struct NHTTPHdrBufBlock {
    struct NHTTPHdrBufBlock* next;
    char data[0x200];
} NHTTPHdrBufBlock;

typedef void (*NHTTPFreeBodyCallback)(void* bodyBuf, void (*freeFunc)(void*), void* userParam);

typedef struct NHTTPResponse {
    int hdrLen;
    u8 pad04[0x18];
    u32 bodyBufSize;
    void* unk20;
    void* unk24;
    void* bodyBuf;
    void* postCallback;
    NHTTPFreeBodyCallback freeCallback;
    NHTTPHdrBufBlock* extraHdr;
    char hdrBuf[0x400];
    void* userParam;
} NHTTPResponse;

typedef struct NHTTPRequest {
    int isCancel;
    int isSent;
    int isSSL;
    int useProxy;
    int isRawPost;
    int hostEnd;
    int pathStart;
    int method;
    int port;
    char* url;
    char* hostName;
    NHTTPResponse* res;
    NHTTPHdrNode* hdrList;
    NHTTPHdrNode* postList;
    char boundary[20];
    u8 pad4C[0x60];
    s32 sslId;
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
    u8 padD8[0x16C];
    int recvBufSize;
    u8 pad248[0x0C];
} NHTTPRequest;

typedef struct NHTTPConnectionPartial {
    u8 pad00[0x10];
    NHTTPRequest* req;
    NHTTPResponse* res;
} NHTTPConnectionPartial;

void NHTTPi_InitRequestInfo(NHTTPRequestInfo* info) {
    info->curReqNode = NULL;
}

NHTTPRequest* NHTTP_CreateRequest(void* bgnEnd, const char* url, int method, void* bodyBuf,
                                  u32 bodyBufSize, void* userParam, void* postCallback,
                                  NHTTPFreeBodyCallback freeCallback) {
    char urlBuf[256];
    int urlLen;
    int schemeLen;
    int remLen;
    int i;
    int pctCount;
    int dstIdx;
    int inPath;
    char* p;
    int hexState;
    int allocLen;
    int hostLen;
    NHTTPRequest* req = NULL;

    if (method >= 3 || method < 0) {
        NHTTPi_SetError(bgnEnd, 11);
        goto error;
    }

    req = (NHTTPRequest*)NHTTPi_alloc(sizeof(NHTTPRequest), 4);
    if (req == NULL) {
        NHTTPi_SetError(bgnEnd, 1);
        goto error;
    }
    NHTTPi_memclr(req, sizeof(NHTTPRequest));

    req->res = (NHTTPResponse*)NHTTPi_alloc(sizeof(NHTTPResponse), 4);
    if (req->res == NULL) {
        NHTTPi_SetError(bgnEnd, 1);
        goto error;
    }
    NHTTPi_memclr(req->res, sizeof(NHTTPResponse));

    req->res->bodyBuf = bodyBuf;
    req->res->bodyBufSize = bodyBufSize;
    req->res->postCallback = postCallback;
    req->res->freeCallback = freeCallback;

    urlLen = (int)NHTTPi_strlen(url);
    if (urlLen <= 7) {
        NHTTPi_SetError(bgnEnd, 4);
        goto error;
    }

    NHTTPi_memclr(urlBuf, (u32)urlLen);
    NHTTPi_memcpy(urlBuf, url, (u32)urlLen);

    req->port = 80;
    schemeLen = 7;
    if (NHTTPi_strnicmp(urlBuf, "http://", 7) != 0) {
        if (NHTTPi_strnicmp(urlBuf, "https://", 8) != 0) {
            NHTTPi_SetError(bgnEnd, 4);
            goto error;
        }
        req->isSSL = 1;
        schemeLen = 8;
        req->port = 443;
    }

    remLen = urlLen - schemeLen;
    p = urlBuf + schemeLen;
    if (remLen <= 0) {
        NHTTPi_SetError(bgnEnd, 4);
        goto error;
    }

    i = 0;
    pctCount = 0;
    hexState = 0;
    while (i < remLen && p[i] != '/') {
        if (hexState == 2) {
            hexState--;
        } else if (hexState == 1) {
            char ch = (char)NHTTPi_strToHex(&p[i - 1], 2);
            hexState--;
            if (ch < 0) {
                NHTTPi_SetError(bgnEnd, 4);
                goto error;
            }
            if (ch == '/') {
                pctCount--;
                break;
            }
        } else {
            if (p[i] == '%') {
                hexState = 2;
                pctCount++;
            }
        }
        i++;
    }

    if (hexState != 0) {
        NHTTPi_SetError(bgnEnd, 4);
        goto error;
    }

    allocLen = (schemeLen + remLen) - pctCount * 2 + 1;
    req->url = (char*)NHTTPi_alloc((u32)allocLen, 4);
    if (req->url == NULL) {
        NHTTPi_SetError(bgnEnd, 1);
        goto error;
    }
    NHTTPi_memclr(req->url, (u32)allocLen);
    NHTTPi_memcpy(req->url, urlBuf, (u32)schemeLen);

    i = 0;
    dstIdx = 0;
    hexState = 0;
    inPath = 0;
    while (i < remLen) {
        if (hexState == 2) {
            hexState--;
        } else if (hexState == 1) {
            char ch = (char)NHTTPi_strToHex(&p[i - 1], 2);
            hexState--;
            req->url[dstIdx + schemeLen - 1] = ch;
            if (ch == '/') {
                inPath = 1;
            }
        } else {
            char c = p[i];
            if (c == '/') {
                inPath = 1;
            }
            if ((inPath == 0) & (c == '%')) {
                hexState = 2;
            } else {
                req->url[dstIdx + schemeLen] = c;
            }
            dstIdx++;
        }
        i++;
    }
    req->url[schemeLen + dstIdx] = '\0';

    {
        char* hostPtr = req->url + schemeLen;
        int k;
        for (k = 0; k < dstIdx; k++) {
            if (hostPtr[k] == '/' || hostPtr[k] == ':') {
                req->hostEnd = k + schemeLen;
                break;
            }
        }

        if (k == dstIdx) {
            req->hostEnd = k + schemeLen;
            req->pathStart = k + schemeLen;
        } else if (hostPtr[k] == '/') {
            req->pathStart = req->hostEnd;
        } else if (hostPtr[k] == ':') {
            for (; k < dstIdx; k++) {
                if (hostPtr[k] == '/') {
                    req->pathStart = k + schemeLen;
                    break;
                }
            }
            if (k == dstIdx) {
                req->pathStart = k + schemeLen;
            } else {
                int portStart = req->hostEnd + 1;
                int port = NHTTPi_strtonum(req->url + portStart, req->pathStart - portStart);
                if (port < 0) {
                    port = req->port;
                } else if (port > 0xFFFF) {
                    NHTTPi_SetError(bgnEnd, 4);
                    goto error;
                }
                req->port = (u16)port;
            }
        }
    }

    hostLen = req->hostEnd - (req->isSSL ? 8 : 7);
    req->hostName = (char*)NHTTPi_alloc((u32)(hostLen + 1), 4);
    if (req->hostName == NULL) {
        NHTTPi_SetError(bgnEnd, 1);
        goto error;
    }
    NHTTPi_memclr(req->hostName, (u32)(hostLen + 1));
    NHTTPi_memcpy(req->hostName, req->url + (req->isSSL ? 8 : 7), (u32)hostLen);

    NHTTPi_memcpy(req->boundary, NHTTPi_defaultBoundary, 20);
    req->method = method;
    req->sslId = 0;
    req->clientCert = NULL;
    req->clientCertLen = 0;
    req->privateKey = NULL;
    req->privateKeyLen = 0;
    req->rootCA = NULL;
    req->rootCALen = 0;
    req->useBuiltinClientCert = 0;
    req->verifyOption = 0;
    req->sslCallbackParam = NULL;
    req->res->userParam = userParam;
    req->useProxy = 0;
    req->recvBufSize = 0;
    return req;

error:
    if (req != NULL) {
        if (req->url != NULL) {
            NHTTPi_free(req->url);
        }
        if (req->hostName != NULL) {
            NHTTPi_free(req->hostName);
        }
        if (req->res != NULL) {
            NHTTPi_free(req->res);
        }
        NHTTPi_free(req);
    }
    return NULL;
}

static inline void freeNodeList(NHTTPHdrNode* node) {
    while (node != NULL) {
        NHTTPHdrNode* prev = node->prev;
        if (node != prev) {
            NHTTPHdrNode* pp = prev->prev;
            NHTTPi_free(prev);
            node->prev = pp;
        } else {
            NHTTPi_free(node);
            node = NULL;
        }
    }
}

static inline void destroyRequestObjectCore(void* mutexInfo, NHTTPRequest* req) {
    NHTTPConnectionPartial* conn = (NHTTPConnectionPartial*)NHTTPi_Request2Connection(mutexInfo, req);
    if (conn != NULL) {
        conn->req = NULL;
    }
    freeNodeList(req->hdrList);
    freeNodeList(req->postList);
    NHTTPi_free(req->url);
    NHTTPi_free(req->hostName);
    NHTTPi_free(req);
}

void NHTTP_DestroyRequest(void* sysInfo, NHTTPRequest* req) {
    void* mutexInfo = NHTTPi_GetMutexInfoP(sysInfo);
    NHTTPConnectionPartial* conn = (NHTTPConnectionPartial*)NHTTPi_Request2Connection(mutexInfo, req);
    if (conn != NULL) {
        conn->res = NULL;
    }
    NHTTPi_free(req->res);
    destroyRequestObjectCore(mutexInfo, req);
}

int NHTTPi_destroyRequestObject(void* mutexInfo, NHTTPRequest* req) {
    destroyRequestObjectCore(mutexInfo, req);
    return 1;
}

int NHTTP_SendRequestAsync(void* sysInfo, NHTTPRequest* req) {
    void* bgnEnd = NHTTPi_GetBgnEndInfoP(sysInfo);
    void* threadInfo = NHTTPi_GetThreadInfoP(sysInfo);
    void* mutexInfo = NHTTPi_GetMutexInfoP(sysInfo);
    int reqId;

    if (req->isSent != 0) {
        NHTTPi_SetError(bgnEnd, 11);
        return -1;
    }

    NHTTPi_lockReqList(mutexInfo);
    reqId = NHTTPi_setReqQueue(NHTTPi_GetListInfoP(sysInfo), req);
    if (reqId >= 0) {
        req->isSent = 1;
        NHTTPi_kickCommThread(threadInfo);
    } else {
        NHTTPi_SetError(bgnEnd, 1);
    }
    NHTTPi_unlockReqList(mutexInfo);
    return reqId;
}

int NHTTP_CancelRequestAsync(void* sysInfo, int reqId) {
    int ret = 0;
    NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(sysInfo);
    void* mutexInfo = NHTTPi_GetMutexInfoP(sysInfo);
    volatile NHTTPReqQueueNode* cur = reqInfo->curReqNode;

    NHTTPi_lockReqList(mutexInfo);
    if (cur != NULL && cur->id == reqId && cur->req->isCancel == 0) {
        cur->req->isCancel = 1;
        NHTTPi_SocCancel(mutexInfo, cur->req, cur->socketFd);
        ret = 1;
    }
    if (!ret) {
        ret = NHTTPi_freeReqQueue(NHTTPi_GetListInfoP(sysInfo), mutexInfo, reqId);
    }
    NHTTPi_unlockReqList(mutexInfo);
    return ret;
}

void NHTTPi_cancelAllRequests(void* sysInfo) {
    NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(sysInfo);
    void* listInfo = NHTTPi_GetListInfoP(sysInfo);
    void* mutexInfo = NHTTPi_GetMutexInfoP(sysInfo);
    volatile NHTTPReqQueueNode* cur = reqInfo->curReqNode;

    NHTTPi_lockReqList(mutexInfo);
    if (cur != NULL && cur->req->isCancel == 0) {
        cur->req->isCancel = 1;
        NHTTPi_SocCancel(mutexInfo, cur->req, cur->socketFd);
    }
    NHTTPi_allFreeReqQueue(listInfo, mutexInfo);
    NHTTPi_unlockReqList(mutexInfo);
}

void NHTTP_DestroyResponse(void* mutexInfo, NHTTPResponse* res) {
    NHTTPConnectionPartial* conn;

    while (res->extraHdr != NULL) {
        NHTTPHdrBufBlock* next = res->extraHdr->next;
        NHTTPi_free(res->extraHdr);
        res->extraHdr = next;
    }

    if (res->unk20 != NULL) {
        NHTTPi_free(res->unk20);
    }
    if (res->unk24 != NULL) {
        NHTTPi_free(res->unk24);
    }
    if (res->freeCallback != NULL) {
        res->freeCallback(res->bodyBuf, NHTTPi_free, res->userParam);
        res->bodyBuf = NULL;
        res->bodyBufSize = 0;
    }

    conn = (NHTTPConnectionPartial*)NHTTPi_Response2Connection(mutexInfo, res);
    if (conn != NULL) {
        conn->res = NULL;
    }
    NHTTPi_free(res);
}

int NHTTPi_getHeaderValue(const NHTTPResponse* res, const char* label, int* outOffset) {
    int colonPos;
    int crlfLen = 0;
    int lineStart = NHTTPi_findNextLineHdrRecvBuf(res, 12, res->hdrLen, &colonPos, &crlfLen);

    while (lineStart > 0) {
        int nextLine = NHTTPi_findNextLineHdrRecvBuf(res, lineStart, res->hdrLen, &colonPos, &crlfLen);
        if (colonPos > 0 && NHTTPi_compareTokenN_HdrRecvBuf(res, lineStart, colonPos, label, '\0') == 0) {
            if (colonPos + 1 < ((const volatile NHTTPResponse*)res)->hdrLen) {
                int valEnd = NHTTPi_findNextLineHdrRecvBuf(res, colonPos + 1, res->hdrLen, NULL, &crlfLen);
                int valStart;
                if (valEnd <= 0) {
                    valEnd = res->hdrLen;
                } else {
                    if (valEnd < crlfLen) {
                        return -1;
                    }
                    valEnd -= crlfLen;
                }
                valStart = NHTTPi_skipSpaceHdrRecvBuf(res, colonPos + 1, valEnd);
                if (valStart < 0) {
                    valStart = valEnd;
                }
                *outOffset = valStart;
                return valEnd - valStart;
            } else {
                return 0;
            }
        }
        lineStart = nextLine;
    }
    return -1;
}

int NHTTPi_checkKeepAlive(s32 sock) {
    int ret = 0;
    char dummy;
    if (sock == -1) {
        ret = -1;
    } else {
        if (SORecv(sock, &dummy, 1, 4) != -6) {
            ret = -1;
        }
    }
    return ret;
}
