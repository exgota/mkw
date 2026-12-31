#include <rk_types.h>

extern void* NHTTPi_alloc(u32 size, int align);
extern void NHTTPi_free(void* ptr);
extern void NHTTPi_SetError(void* bgnEnd, int err);
extern int NHTTPi_GetError(void* bgnEnd);
extern void* NHTTPi_memcpy(void* dst, const void* src, u32 len);
extern void* NHTTPi_memclr(void* ptr, u32 len);
extern u32 NHTTPi_strlen(const char* str);
extern int NHTTPi_strcmp(const char* s1, const char* s2);
extern int NHTTPi_strnicmp(const char* s1, const char* s2, int len);
extern int NHTTPi_getUrlEncodedSize(const char* str);
extern int NHTTPi_getUrlEncodedSize2(const char* str, int len);
extern int NHTTPi_encodeUrlChar(char* dst, char c);
extern int NHTTPi_strToHex(const char* str, int len);
extern int NHTTPi_strToInt(const char* str, int len);
extern int NHTTPi_intToStr(char* dst, u32 val);

extern void* NHTTPi_GetSystemInfoP(void);
extern void* NHTTPi_GetBgnEndInfoP(void* sysInfo);
extern void* NHTTPi_GetListInfoP(void* sysInfo);
extern void* NHTTPi_GetReqInfoP(void* sysInfo);
extern void* NHTTPi_GetThreadInfoP(void* sysInfo);
extern void* NHTTPi_GetMutexInfoP(void* sysInfo);

extern void NHTTPi_lockReqList(void* mutexInfo);
extern void NHTTPi_unlockReqList(void* mutexInfo);
extern void NHTTPi_idleCommThread(void* threadInfo);

extern void* NHTTPi_getHdrFromList(void* listHead);
extern void* NHTTPi_getReqFromReqQueue(void* listInfo);

extern int NHTTPi_findNextLineHdrRecvBuf(void* res, int start, int end, int* colonPos, int* crlfLen);
extern int NHTTPi_compareTokenN_HdrRecvBuf(void* res, int start, int end, const char* token, char delim);
extern int NHTTPi_loadFromHdrRecvBuf(void* res, char* dst, int offset, int len);
extern int NHTTPi_isRecvBufFull(void* res, u32 bodyLen);
extern int NHTTPi_RecvBuf(void* mutexInfo, void* req, s32 sock, u32 offset, int flags);
extern int NHTTPi_RecvBufN(void* mutexInfo, void* req, s32 sock, u32 offset, int len, int flags);

extern int NHTTPi_getHeaderValue(void* res, const char* label, int* valueOffset);
extern void NHTTPi_destroyRequestObject(void* mutexInfo, void* req);
extern int NHTTPi_checkKeepAlive(s32 sock);

extern s32 NHTTPi_SocOpen(void* req);
extern s32 NHTTPi_SocClose(void* mutexInfo, void* req, s32 sock);
extern s32 NHTTPi_SocConnect(void* bgnEnd, void* mutexInfo, void* req, s32 sock, u32 addr, int port);
extern s32 NHTTPi_SocRecv(void* mutexInfo, void* req, s32 sock, void* buf, int len, int flags);
extern s32 NHTTPi_SocSend(void* req, s32 sock, const void* buf, int len, int flags);
extern s32 NHTTPi_SocSSLConnect(void* bgnEnd, void* mutexInfo, void* req, s32 sock);
extern u32 NHTTPi_resolveHostname(void* req, const char* hostName);

extern void NHTTPi_NotifyCompletion(void* conn);
extern void* NHTTPi_Request2Connection(void* mutexInfo, void* req);
extern void* NHTTPi_Response2Connection(void* mutexInfo, void* res);
extern int NHTTPi_PostSendCallback(void* mutexInfo, void* conn, const char* label, u32 offset);
extern void NHTTPi_BufferFullCallback(void* mutexInfo, void* conn);
extern void NHTTPi_ReceivedCallback(void* mutexInfo, void* conn);
extern void NHTTPi_CompleteCallback(void* mutexInfo, void* conn);
extern void NHTTPi_SetVirtualContentLength(void* conn, u32 len);

static const char sc_postFormData[] = "Content-Disposition: form-data; name=\"";
static const char sc_postBinaryHdr[] =
    "Content-Type: application/octet-stream\r\nContent-Transfer-Encoding: binary\r\n";
static const char sc_postUrlEncodedHdr[] =
    "Content-Type: application/x-www-form-urlencoded\r\n";
static const char sc_postMultipartHdr[] =
    "Content-Type: multipart/form-data; boundary=";

typedef struct NHTTPHdrNode {
    struct NHTTPHdrNode* prev;
    struct NHTTPHdrNode* next;
    const char* label;
    const char* value;
    int valueLen;
    int isBinary;
} NHTTPHdrNode;

typedef struct NHTTPHdrBufBlock {
    struct NHTTPHdrBufBlock* next;
    u8 data[0x200];
} NHTTPHdrBufBlock;

typedef struct NHTTPResponse {
    volatile int hdrLen;
    u32 bodyLen;
    u32 totalBodyLen;
    int contentLength;
    int isComplete;
    int hasResultCode;
    int resultCode;
    u32 bodyBufSize;
    void* unk20;
    void* unk24;
    void* bodyBuf;
    void* postCallback;
    void* freeCallback;
    NHTTPHdrBufBlock* extraHdr;
    char hdrBuf[0x400];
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
    char basicAuth[0x5C];
    int basicAuthLen;
    s32 sslId;
    const char* clientCert;
    u32 clientCertLen;
    const char* privateKey;
    u32 privateKeyLen;
    const char* rootCA;
    u32 rootCALen;
    int useBuiltinClientCert;
    u32 verifyOption;
    int postEncoding;
    void* sslCallbackParam;
    u32 builtinRootCA;
    u32 builtinClientCert;
    char proxyHost[0x100];
    int proxyPort;
    char proxyAuth[0x5C];
    int proxyAuthLen;
    int recvBufSize;
    const char* rawPostData;
    int rawPostLen;
} NHTTPRequest;

typedef struct NHTTPReqQueueNode {
    struct NHTTPReqQueueNode* prev;
    struct NHTTPReqQueueNode* next;
    int id;
    NHTTPRequest* req;
    s32 socketFd;
} NHTTPReqQueueNode;

typedef struct NHTTPRequestInfo {
    NHTTPReqQueueNode* curReqNode;
} NHTTPRequestInfo;

typedef struct NHTTPBgnEndInfo {
    u8 pad00[0x7D0];
    s32 socketFd;
    int sslError;
    int error;
    int isExit;
} NHTTPBgnEndInfo;

typedef struct NHTTPThreadInfo {
    u8 pad00[0x348];
    int isMsgQueueCreated;
    u8 pad34C[0x14];
    char sendBuf[0x100];
} NHTTPThreadInfo;

typedef struct NHTTPConnection {
    int status;
    int error;
    int sslError;
    int isRunning;
    NHTTPRequest* req;
    NHTTPResponse* res;
    int reqId;
    void* callback;
    struct NHTTPConnection* next;
    char* postBuf;
    u32 postBufLen;
    u32 virtualContentLen;
} NHTTPConnection;

typedef struct NHTTPCommInfo {
    int curReqId;
    char hostName[0x100];
    char dummyBuf[0x200];
    char hdrLineBuf[0x10];
    u32 hostAddr;
    u32 prevHostAddr;
    int port;
    int prevPort;
    int sendBufLen;
    int recvPos;
    int contentLength;
    int error;
    int isRetry;
    int isKeepAlive;
    int isChunked;
} NHTTPCommInfo;

void NHTTPi_InitThreadInfo(NHTTPThreadInfo* info) {
    info->isMsgQueueCreated = 0;
}

void NHTTPi_IsCreateCommThreadMessageQueueOn(NHTTPThreadInfo* info) {
    info->isMsgQueueCreated = 1;
}

int NHTTPi_IsCreateCommThreadMessageQueue(NHTTPThreadInfo* info) {
    return info->isMsgQueueCreated;
}

int NHTTPi_CheckHeaderEnd(const char* buf, int pos) {
    if (buf[(pos - 2) & 3] == '\r' && buf[(pos - 1) & 3] == '\r') {
        return 1;
    }
    if (buf[(pos - 2) & 3] == '\n' && buf[(pos - 1) & 3] == '\n') {
        return 1;
    }
    if (buf[(pos - 4) & 3] == '\r' && buf[(pos - 3) & 3] == '\n' &&
        buf[(pos - 2) & 3] == '\r' && buf[(pos - 1) & 3] == '\n') {
        return 1;
    }
    return 0;
}

int NHTTPi_SaveBuf(NHTTPRequest* req, char* sendBuf, s32 sock, int* sendBufLen,
                   const char* data, int len) {
    int copyLen;
    int rem = len;
    while (rem > 0) {
        if (req->isCancel != 0) {
            return -1;
        }
        copyLen = rem;
        if (copyLen > 0x100 - *sendBufLen) {
            copyLen = 0x100 - *sendBufLen;
        }
        NHTTPi_memcpy(sendBuf + *sendBufLen, data, copyLen);
        data += copyLen;
        rem -= copyLen;
        *sendBufLen += copyLen;
        if (*sendBufLen == 0x100) {
            int sent = NHTTPi_SocSend(req, sock, sendBuf, 0x100, 0);
            if (sent <= 0) {
                return sent;
            }
            *sendBufLen -= sent;
        }
    }
    return len;
}

int NHTTPi_GetPostContentlength(void* mutexInfo, NHTTPRequest* req, const char* label,
                                int* contentLen, int mode) {
    u32 offset = 0;
    NHTTPConnection* conn = (NHTTPConnection*)NHTTPi_Request2Connection(mutexInfo, req);
    if (conn == NULL) {
        return 0;
    }
    conn->postBuf = NULL;

    for (;;) {
        u32 postLen;
        char* postBuf;
        if (req->isCancel != 0) {
            return 0;
        }
        conn->postBufLen = 0;
        if (NHTTPi_PostSendCallback(mutexInfo, conn, label, offset) < 0) {
            return 0;
        }
        postLen = conn->postBufLen;
        postBuf = conn->postBuf;
        if (postLen == 0) {
            break;
        }
        if (postBuf == NULL) {
            return 0;
        }
        offset += postLen;
        switch (mode) {
        case 0:
        case 1:
            *contentLen += postLen;
            break;
        case 2:
            *contentLen += NHTTPi_getUrlEncodedSize2(postBuf, postLen);
            break;
        }
    }
    return 1;
}

int NHTTPi_SendPostData(void* mutexInfo, NHTTPRequest* req, char* sendBuf, const char* label,
                        s32 sock, int* sendBufLen, int mode) {
    u32 offset = 0;
    u32 postLen;
    char* postBuf;
    u32 i;
    NHTTPConnection* conn = (NHTTPConnection*)NHTTPi_Request2Connection(mutexInfo, req);
    if (conn == NULL) return 3;
    conn->postBuf = NULL;
    for (;;) {
        if (req->isCancel != 0) return 3;
        conn->postBufLen = 0;
        if (NHTTPi_PostSendCallback(mutexInfo, conn, label, offset) < 0) return 3;
        postLen = conn->postBufLen;
        postBuf = conn->postBuf;
        if (postLen == 0) break;
        if (postBuf == NULL) return 3;
        offset += postLen;
        switch (mode) {
        case 0: case 1: {
            int ret = NHTTPi_SaveBuf(req, sendBuf, sock, sendBufLen, postBuf, postLen);
            if (ret < 0) return 1;
            if (ret == 0) return 2;
            break;
        }
        case 2: {
            char encBuf[3];
            for (i = 0; i < postLen; i++) {
                int encLen; int ret;
                NHTTPi_memclr(encBuf, 3);
                encLen = NHTTPi_encodeUrlChar(encBuf, postBuf[i]);
                ret = NHTTPi_SaveBuf(req, sendBuf, sock, sendBufLen, encBuf, encLen);
                if (ret < 0) return 1;
                if (ret == 0) return 2;
            }
            break;
        }
        }
    }
    return 0;
}

int NHTTPi_BufFull(void* mutexInfo, NHTTPResponse* res) {
    int ret = 0;
    int isFull = NHTTPi_isRecvBufFull(res, res->bodyLen);
    if (res->bodyBufSize == 0 || res->bodyBuf == NULL || isFull != 0) {
        void* conn = NHTTPi_Response2Connection(mutexInfo, res);
        if (conn != NULL) {
            NHTTPi_BufferFullCallback(mutexInfo, conn);
            if (res->bodyBuf != NULL && res->bodyBufSize != 0 &&
                !NHTTPi_isRecvBufFull(res, res->bodyLen)) {
                ret = 1;
            }
        }
    } else if (!isFull) {
        ret = 1;
    }
    return ret;
}

int NHTTPi_SendData(NHTTPCommInfo* comm, const char* data, int len) {
    void* sysInfo = NHTTPi_GetSystemInfoP();
    NHTTPBgnEndInfo* bgnEnd = (NHTTPBgnEndInfo*)NHTTPi_GetBgnEndInfoP(sysInfo);
    NHTTPThreadInfo* threadInfo = (NHTTPThreadInfo*)NHTTPi_GetThreadInfoP(sysInfo);
    NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(sysInfo);
    NHTTPRequest* req = reqInfo->curReqNode->req;
    char* sendBuf = threadInfo->sendBuf;
    int ret;

    if (len == 0) {
        return 0;
    }
    ret = NHTTPi_SaveBuf(req, sendBuf, bgnEnd->socketFd, &comm->sendBufLen, data, len);
    if (ret < 0) {
        return 1;
    }
    return (ret == 0) ? 2 : 0;
}

static inline int NHTTPi_SendProxyAuthorization(NHTTPCommInfo* comm) {
    NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(NHTTPi_GetSystemInfoP());
    NHTTPRequest* req = reqInfo->curReqNode->req;
    int ret;

    if (req->proxyAuthLen == 0) {
        return 0;
    }
    ret = NHTTPi_SendData(comm, "Proxy-Authorization: Basic ", 27);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, req->proxyAuth, req->proxyAuthLen);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, "\r\n", 2);
    if (ret != 0) {
        return ret;
    }
    return 0;
}

int NHTTPi_SendProxyConnectMethod(NHTTPCommInfo* comm) {
    char portBuf[16];
    void* sysInfo = NHTTPi_GetSystemInfoP();
    NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(sysInfo);
    NHTTPRequest* req = reqInfo->curReqNode->req;
    NHTTPThreadInfo* threadInfo = (NHTTPThreadInfo*)NHTTPi_GetThreadInfoP(sysInfo);
    NHTTPBgnEndInfo* bgnEnd = (NHTTPBgnEndInfo*)NHTTPi_GetBgnEndInfoP(sysInfo);
    char* sendBuf = threadInfo->sendBuf;
    int portLen;
    int ret;

    portLen = NHTTPi_intToStr(portBuf, req->port);

    ret = NHTTPi_SendData(comm, "CONNECT ", 8);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, req->url + 8, req->hostEnd - 8);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, ":", 1);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, portBuf, portLen);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, " HTTP/1.1\r\n", 11);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, "Host: ", 6);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, req->url + 8, req->hostEnd - 8);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, ":", 1);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, portBuf, portLen);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, "\r\n", 2);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, "Content-Length: 0\r\nPragma: no-cache\r\n", 37);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendProxyAuthorization(comm);
    if (ret != 0) {
        return ret;
    }
    NHTTPi_SendData(comm, "\r\n", 2);

    if (comm->sendBufLen > 0) {
        int sent = NHTTPi_SocSend(req, bgnEnd->socketFd, sendBuf, comm->sendBufLen, 0);
        if (sent < 0) {
            return 1;
        }
        if (sent == 0) {
            return 2;
        }
    }
    comm->sendBufLen = 0;
    NHTTPi_memclr(sendBuf, 0x100);
    return 0;
}

int NHTTPi_RecvProxyConnectHeader(NHTTPCommInfo* comm) {
    char buf[0x200];
    void* sysInfo = NHTTPi_GetSystemInfoP();
    NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(sysInfo);
    NHTTPThreadInfo* threadInfo = (NHTTPThreadInfo*)NHTTPi_GetThreadInfoP(sysInfo);
    NHTTPBgnEndInfo* bgnEnd = (NHTTPBgnEndInfo*)NHTTPi_GetBgnEndInfoP(sysInfo);
    void* mutexInfo = NHTTPi_GetMutexInfoP(sysInfo);
    char* sendBuf = threadInfo->sendBuf;
    NHTTPRequest* req = reqInfo->curReqNode->req;
    NHTTPResponse* res = req->res;
    int isOk = 0;
    int total = 0;
    int len;
    (void)comm;

    for (;;) {
        int i;
        int foundEnd;
        len = NHTTPi_SocRecv(mutexInfo, req, bgnEnd->socketFd, buf + total, 0x200 - total, 0);
        total += len;
        res->resultCode = NHTTPi_strToInt(buf + 9, 3);
        if (NHTTPi_strnicmp(buf, "HTTP/", 5) == 0 && buf[8] == ' ' && res->resultCode == 200) {
            isOk = 1;
        }
        i = 0;
        foundEnd = 0;
        for (; i < total; i++) {
            if (i > 1 && buf[i - 1] == '\r' && buf[i] == '\r') {
                foundEnd = 1;
            } else if (i > 1 && buf[i - 1] == '\n' && buf[i] == '\n') {
                foundEnd = 1;
            } else if (i > 3 && buf[i - 3] == '\r' && buf[i - 2] == '\n' &&
                       buf[i - 1] == '\r' && buf[i] == '\n') {
                foundEnd = 1;
            }
        }
        if (foundEnd != 0) {
            return isOk != 0;
        }
        if (len < 0) {
            return 0;
        }
        if (total >= 0x200) {
            int drain = NHTTPi_SocRecv(mutexInfo, req, bgnEnd->socketFd, sendBuf, 1, 0);
            if (drain < 0) {
                return 0;
            }
            if (drain != 0) {
                return 0;
            }
        }
    }
}

int NHTTPi_SendHeaderList(NHTTPCommInfo* comm) {
    NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(NHTTPi_GetSystemInfoP());
    NHTTPRequest* req = reqInfo->curReqNode->req;
    NHTTPHdrNode* node = (NHTTPHdrNode*)NHTTPi_getHdrFromList(&req->hdrList);
    int ret;

    while (node != NULL) {
        ret = NHTTPi_SendData(comm, node->label, NHTTPi_strlen(node->label));
        if (ret != 0) {
            return ret;
        }
        ret = NHTTPi_SendData(comm, ": ", 2);
        if (ret != 0) {
            return ret;
        }
        ret = NHTTPi_SendData(comm, node->value, NHTTPi_strlen(node->value));
        if (ret != 0) {
            return ret;
        }
        ret = NHTTPi_SendData(comm, "\r\n", 2);
        if (ret != 0) {
            return ret;
        }
        NHTTPi_free(node);
        node = (NHTTPHdrNode*)NHTTPi_getHdrFromList(&req->hdrList);
    }
    return 0;
}

int NHTTPi_SendProcPostDataRaw(NHTTPCommInfo* comm) {
    int contentLen;
    char lenBuf[10];
    void* sysInfo = NHTTPi_GetSystemInfoP();
    void* mutexInfo = NHTTPi_GetMutexInfoP(sysInfo);
    NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(sysInfo);
    NHTTPRequest* req = reqInfo->curReqNode->req;
    NHTTPThreadInfo* threadInfo = (NHTTPThreadInfo*)NHTTPi_GetThreadInfoP(sysInfo);
    NHTTPBgnEndInfo* bgnEnd = (NHTTPBgnEndInfo*)NHTTPi_GetBgnEndInfoP(sysInfo);
    char* sendBuf;
    int lenStrLen;
    int ret;

    contentLen = 0;
    sendBuf = threadInfo->sendBuf;

    if (req->rawPostData == NULL) {
        if (!NHTTPi_GetPostContentlength(mutexInfo, req, NULL, &contentLen, 0)) {
            return 3;
        }
    } else {
        contentLen = req->rawPostLen;
    }

    lenStrLen = NHTTPi_intToStr(lenBuf, contentLen);
    ret = NHTTPi_SendData(comm, "Content-Length: ", 16);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, lenBuf, lenStrLen);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, "\r\n", 2);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, "\r\n", 2);
    if (ret != 0) {
        return ret;
    }

    if (req->rawPostData == NULL) {
        ret = NHTTPi_SendPostData(mutexInfo, req, sendBuf, NULL, bgnEnd->socketFd,
                                  &comm->sendBufLen, 0);
        if (ret != 0) {
            return ret;
        }
    } else {
        ret = NHTTPi_SendData(comm, req->rawPostData, req->rawPostLen);
        if (ret != 0) {
            return ret;
        }
    }
    return 0;
}

int NHTTPi_SendProcPostDataBinary(NHTTPCommInfo* comm) {
    int contentLen;
    char lenBuf[10];
    void* sysInfo = NHTTPi_GetSystemInfoP();
    void* mutexInfo = NHTTPi_GetMutexInfoP(sysInfo);
    NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(sysInfo);
    NHTTPRequest* req = reqInfo->curReqNode->req;
    NHTTPThreadInfo* threadInfo = (NHTTPThreadInfo*)NHTTPi_GetThreadInfoP(sysInfo);
    NHTTPBgnEndInfo* bgnEnd = (NHTTPBgnEndInfo*)NHTTPi_GetBgnEndInfoP(sysInfo);
    char* sendBuf;
    NHTTPHdrNode* node;
    int lenStrLen;
    int ret;

    contentLen = 0;
    sendBuf = threadInfo->sendBuf;

    node = req->postList;
    while (node != NULL) {
        contentLen += 22;
        contentLen += (int)NHTTPi_strlen(node->label) + 41;
        if (node->isBinary != 0) {
            contentLen += 75;
        }
        contentLen += 2;
        if (node->value == NULL) {
            if (!NHTTPi_GetPostContentlength(mutexInfo, req, node->label, &contentLen, 1)) {
                return 3;
            }
        } else {
            contentLen += node->valueLen;
        }
        contentLen += 2;
        if (node == req->postList->prev) {
            break;
        }
        node = node->next;
    }
    contentLen += 24;

    lenStrLen = NHTTPi_intToStr(lenBuf, contentLen);
    ret = NHTTPi_SendData(comm, sc_postMultipartHdr, 44);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, req->boundary + 2, 18);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, "\r\n", 2);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, "Content-Length: ", 16);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, lenBuf, lenStrLen);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, "\r\n", 2);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, "\r\n", 2);
    if (ret != 0) {
        return ret;
    }

    node = req->postList;
    while (node != NULL) {
        ret = NHTTPi_SendData(comm, req->boundary, 20);
        if (ret != 0) {
            return ret;
        }
        ret = NHTTPi_SendData(comm, "\r\n", 2);
        if (ret != 0) {
            return ret;
        }
        ret = NHTTPi_SendData(comm, sc_postFormData, 38);
        if (ret != 0) {
            return ret;
        }
        ret = NHTTPi_SendData(comm, node->label, NHTTPi_strlen(node->label));
        if (ret != 0) {
            return ret;
        }
        ret = NHTTPi_SendData(comm, "\"\r\n", 3);
        if (ret != 0) {
            return ret;
        }
        if (node->isBinary != 0) {
            ret = NHTTPi_SendData(comm, sc_postBinaryHdr, 75);
            if (ret != 0) {
                return ret;
            }
        }
        ret = NHTTPi_SendData(comm, "\r\n", 2);
        if (ret != 0) {
            return ret;
        }
        if (node->value == NULL) {
            ret = NHTTPi_SendPostData(mutexInfo, req, sendBuf, node->label, bgnEnd->socketFd,
                                      &comm->sendBufLen, 1);
            if (ret != 0) {
                return ret;
            }
        } else {
            ret = NHTTPi_SendData(comm, node->value, node->valueLen);
            if (ret != 0) {
                return ret;
            }
        }
        ret = NHTTPi_SendData(comm, "\r\n", 2);
        if (ret != 0) {
            return ret;
        }
        if (node == req->postList->prev) {
            break;
        }
        node = node->next;
    }

    ret = NHTTPi_SendData(comm, req->boundary, 20);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, "--\r\n", 4);
    if (ret != 0) {
        return ret;
    }
    return 0;
}

int NHTTPi_SendProcPostDataAscii(NHTTPCommInfo* comm) {
    int contentLen;
    char buf[10];
    void* sysInfo = NHTTPi_GetSystemInfoP();
    void* mutexInfo = NHTTPi_GetMutexInfoP(sysInfo);
    NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(sysInfo);
    NHTTPRequest* req = reqInfo->curReqNode->req;
    NHTTPThreadInfo* threadInfo = (NHTTPThreadInfo*)NHTTPi_GetThreadInfoP(sysInfo);
    NHTTPBgnEndInfo* bgnEnd = (NHTTPBgnEndInfo*)NHTTPi_GetBgnEndInfoP(sysInfo);
    char* sendBuf;
    NHTTPHdrNode* node;
    int lenStrLen;
    int ret;

    contentLen = 0;
    sendBuf = threadInfo->sendBuf;

    node = req->postList;
    while (node != NULL) {
        int labelLen = NHTTPi_getUrlEncodedSize(node->label);
        contentLen = (contentLen + labelLen) + 1;
        if (node->value == NULL) {
            if (!NHTTPi_GetPostContentlength(mutexInfo, req, node->label, &contentLen, 2)) {
                return 3;
            }
        } else {
            contentLen += NHTTPi_getUrlEncodedSize(node->value);
        }
        if (node == req->postList->prev) {
            break;
        }
        contentLen += 1;
        node = node->next;
    }

    lenStrLen = NHTTPi_intToStr(buf, contentLen);
    ret = NHTTPi_SendData(comm, sc_postUrlEncodedHdr, 49);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, "Content-Length: ", 16);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, buf, lenStrLen);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, "\r\n", 2);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, "\r\n", 2);
    if (ret != 0) {
        return ret;
    }

    node = req->postList;
    while (node != NULL) {
        int i;
        for (i = 0; node->label[i] != '\0'; i++) {
            int encLen = NHTTPi_encodeUrlChar(buf, node->label[i]);
            ret = NHTTPi_SendData(comm, buf, encLen);
            if (ret != 0) {
                return ret;
            }
        }
        ret = NHTTPi_SendData(comm, "=", 1);
        if (ret != 0) {
            return ret;
        }
        if (node->value == NULL) {
            ret = NHTTPi_SendPostData(mutexInfo, req, sendBuf, node->label, bgnEnd->socketFd,
                                      &comm->sendBufLen, 2);
            if (ret != 0) {
                return ret;
            }
        } else {
            for (i = 0; node->value[i] != '\0'; i++) {
                int encLen = NHTTPi_encodeUrlChar(buf, node->value[i]);
                ret = NHTTPi_SendData(comm, buf, encLen);
                if (ret != 0) {
                    return ret;
                }
            }
        }
        if (node == req->postList->prev) {
            break;
        }
        ret = NHTTPi_SendData(comm, "&", 1);
        if (ret != 0) {
            return ret;
        }
        node = node->next;
    }
    return 0;
}

void NHTTPi_ThreadReqEnd(NHTTPCommInfo* comm) {
    void* sysInfo = NHTTPi_GetSystemInfoP();
    NHTTPBgnEndInfo* bgnEnd = (NHTTPBgnEndInfo*)NHTTPi_GetBgnEndInfoP(sysInfo);
    NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(sysInfo);
    void* mutexInfo = NHTTPi_GetMutexInfoP(sysInfo);
    NHTTPRequest* req = reqInfo->curReqNode->req;
    NHTTPResponse* res = req->res;
    NHTTPConnection* conn = (NHTTPConnection*)NHTTPi_Request2Connection(mutexInfo, req);

    if (req->isCancel != 0) {
        comm->error = 8;
        comm->isKeepAlive = 0;
    }
    if (comm->isKeepAlive == 0 && bgnEnd->socketFd >= 0) {
        if (NHTTPi_SocClose(mutexInfo, req, bgnEnd->socketFd) < 0) {
            comm->error = 10;
        }
        bgnEnd->socketFd = -1;
    }
    if (comm->error == 0) {
        res->isComplete = 1;
    } else {
        res->isComplete = 0;
        NHTTPi_SetError(bgnEnd, comm->error);
        if (res->bodyBuf == (void*)comm->dummyBuf) {
            res->bodyBuf = NULL;
            res->bodyBufSize = 0;
        }
    }
    if (conn != NULL) {
        conn->error = comm->error;
    }
    NHTTPi_lockReqList(mutexInfo);
    NHTTPi_free(reqInfo->curReqNode);
    reqInfo->curReqNode = NULL;
    NHTTPi_unlockReqList(mutexInfo);
    NHTTPi_destroyRequestObject(mutexInfo, req);
    if (conn != NULL && res->isComplete != 0) {
        conn->status = 5;
    }
    NHTTPi_CompleteCallback(mutexInfo, conn);
    if (conn != NULL) {
        NHTTPi_NotifyCompletion(conn);
    }
}

int NHTTPi_ThreadExecReqQueue(NHTTPCommInfo* comm) {
    void* sysInfo = NHTTPi_GetSystemInfoP();
    void* mutexInfo = NHTTPi_GetMutexInfoP(sysInfo);
    NHTTPReqQueueNode* node;

    NHTTPi_lockReqList(mutexInfo);
    node = (NHTTPReqQueueNode*)NHTTPi_getReqFromReqQueue(NHTTPi_GetListInfoP(sysInfo));
    if (node != NULL) {
        NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(sysInfo);
        comm->curReqId = node->id;
        reqInfo->curReqNode = node;
    } else {
        comm->curReqId = -1;
    }
    NHTTPi_unlockReqList(mutexInfo);

    if (comm->curReqId < 0) {
        NHTTPi_idleCommThread(NHTTPi_GetThreadInfoP(sysInfo));
        return 0;
    }
    return 1;
}

int NHTTPi_ThreadHostAddrProc(NHTTPCommInfo* comm) {
    NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(NHTTPi_GetSystemInfoP());
    NHTTPRequest* req = reqInfo->curReqNode->req;
    const char* host = req->hostName;

    if (req->useProxy != 0) {
        host = req->proxyHost;
    }

    if (NHTTPi_strlen(host) == 0 || NHTTPi_strcmp(host, comm->hostName) != 0) {
        comm->hostAddr = NHTTPi_resolveHostname(req, host);
        if (comm->hostAddr == 0) {
            if (req->useProxy != 0) {
                comm->error = 12;
                return 0;
            }
            comm->error = 4;
            return 0;
        }
    } else {
        comm->hostAddr = comm->prevHostAddr;
    }

    NHTTPi_memclr(comm->hostName, 0x100);
    NHTTPi_memcpy(comm->hostName, host, NHTTPi_strlen(host));

    comm->port = req->port;
    if (req->useProxy != 0) {
        comm->port = req->proxyPort;
    }

    if (comm->hostAddr != comm->prevHostAddr || comm->port != comm->prevPort || req->isSSL == 1) {
        comm->isKeepAlive = 0;
    }

    comm->prevHostAddr = comm->hostAddr;
    comm->prevPort = comm->port;
    return 1;
}

int NHTTPi_ThreadConnectProc(NHTTPCommInfo* comm) {
    void* sysInfo = NHTTPi_GetSystemInfoP();
    NHTTPBgnEndInfo* bgnEnd = (NHTTPBgnEndInfo*)NHTTPi_GetBgnEndInfoP(sysInfo);
    NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(sysInfo);
    NHTTPRequest* req = reqInfo->curReqNode->req;
    void* mutexInfo = NHTTPi_GetMutexInfoP(sysInfo);
    int keepAliveClosed = 0;

    if (comm->isKeepAlive == 1) {
        if (NHTTPi_checkKeepAlive(bgnEnd->socketFd) == -1) {
            comm->isKeepAlive = 0;
            keepAliveClosed = 1;
        }
    }

    if (comm->isKeepAlive == 0) {
        if (bgnEnd->socketFd >= 0) {
            if (NHTTPi_SocClose(mutexInfo, req, bgnEnd->socketFd) < 0 && keepAliveClosed == 0) {
                bgnEnd->socketFd = -1;
                comm->error = 10;
                return 0;
            }
        }
        bgnEnd->socketFd = NHTTPi_SocOpen(req);
        if (bgnEnd->socketFd < 0) {
            comm->error = 3;
            return 0;
        }
        NHTTPi_lockReqList(mutexInfo);
        reqInfo->curReqNode->socketFd = bgnEnd->socketFd;
        NHTTPi_unlockReqList(mutexInfo);

        if (req->isCancel != 0) {
            return 0;
        }
        if (NHTTPi_SocConnect(bgnEnd, mutexInfo, req, bgnEnd->socketFd, comm->hostAddr, comm->port) < 0) {
            if (req->useProxy != 0) {
                comm->error = 13;
                return 0;
            }
            if (NHTTPi_GetError(bgnEnd) != 0) {
                comm->error = 14;
                return 0;
            }
            comm->error = 5;
            return 0;
        }
    } else {
        NHTTPi_lockReqList(mutexInfo);
        reqInfo->curReqNode->socketFd = bgnEnd->socketFd;
        NHTTPi_unlockReqList(mutexInfo);
    }
    return 1;
}

int NHTTPi_ThreadProxyProc(NHTTPCommInfo* comm) {
    void* sysInfo = NHTTPi_GetSystemInfoP();
    NHTTPBgnEndInfo* bgnEnd = (NHTTPBgnEndInfo*)NHTTPi_GetBgnEndInfoP(sysInfo);
    NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(sysInfo);
    void* mutexInfo = NHTTPi_GetMutexInfoP(sysInfo);
    NHTTPRequest* req = reqInfo->curReqNode->req;

    comm->error = 10;
    comm->sendBufLen = 0;

    if (req->isSSL != 0 && req->useProxy != 0) {
        int ret = NHTTPi_SendProxyConnectMethod(comm);
        if (ret != 0) {
            return ret;
        }
        if (!NHTTPi_RecvProxyConnectHeader(comm)) {
            return 1;
        }
        ret = NHTTPi_SocSSLConnect(bgnEnd, mutexInfo, req, bgnEnd->socketFd);
        if (ret != 0) {
            if (ret == -1004) {
                if (NHTTPi_GetError(bgnEnd) != 0) {
                    comm->error = 16;
                }
                return 1;
            }
            if (ret == -1005) {
                if (NHTTPi_GetError(bgnEnd) != 0) {
                    comm->error = 17;
                }
                return 1;
            }
            if (NHTTPi_GetError(bgnEnd) != 0) {
                comm->error = 14;
            }
            return 1;
        }
    }
    return 0;
}

static inline int NHTTPi_SendBasicAuthorization(NHTTPCommInfo* comm) {
    NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(NHTTPi_GetSystemInfoP());
    NHTTPRequest* req = reqInfo->curReqNode->req;
    int ret;

    if (req->basicAuthLen == 0) {
        return 0;
    }
    ret = NHTTPi_SendData(comm, "Authorization: Basic ", 21);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, req->basicAuth, req->basicAuthLen);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, "\r\n", 2);
    if (ret != 0) {
        return ret;
    }
    return 0;
}

int NHTTPi_ThreadSendProc(NHTTPCommInfo* comm) {
    void* sysInfo = NHTTPi_GetSystemInfoP();
    NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(sysInfo);
    NHTTPRequest* req = reqInfo->curReqNode->req;
    void* mutexInfo = NHTTPi_GetMutexInfoP(sysInfo);
    NHTTPBgnEndInfo* bgnEnd = (NHTTPBgnEndInfo*)NHTTPi_GetBgnEndInfoP(sysInfo);
    NHTTPConnection* conn = (NHTTPConnection*)NHTTPi_Request2Connection(mutexInfo, req);
    NHTTPThreadInfo* threadInfo = (NHTTPThreadInfo*)NHTTPi_GetThreadInfoP(sysInfo);
    char* sendBuf = threadInfo->sendBuf;
    int finalRet;
    int urlLen = (int)NHTTPi_strlen(req->url);
    int ret = 0;
    int schemeLen;

    comm->error = 10;
    if (conn != NULL) {
        conn->status = 2;
    }
    comm->sendBufLen = 0;

    switch (req->method) {
    case 0:
        ret = NHTTPi_SendData(comm, "GET ", 4);
        break;
    case 1:
        ret = NHTTPi_SendData(comm, "POST ", 5);
        break;
    case 2:
        ret = NHTTPi_SendData(comm, "HEAD ", 5);
        break;
    }
    if (ret != 0) {
        return ret;
    }

    if (req->useProxy != 0 && req->isSSL == 0) {
        ret = NHTTPi_SendData(comm, req->url, urlLen);
        if (ret != 0) {
            return ret;
        }
    } else if (urlLen > req->pathStart) {
        ret = NHTTPi_SendData(comm, req->url + req->pathStart, urlLen - req->pathStart);
        if (ret != 0) {
            return ret;
        }
    } else {
        ret = NHTTPi_SendData(comm, "/", 1);
        if (ret != 0) {
            return ret;
        }
    }

    ret = NHTTPi_SendData(comm, " HTTP/1.1\r\n", 11);
    if (ret != 0) {
        return ret;
    }

    schemeLen = (req->isSSL != 0) ? 8 : 7;
    ret = NHTTPi_SendData(comm, "Host: ", 6);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, req->url + schemeLen, req->hostEnd - schemeLen);
    if (ret != 0) {
        return ret;
    }
    ret = NHTTPi_SendData(comm, "\r\n", 2);
    if (ret != 0) {
        return ret;
    }

    if (req->useProxy != 0 && req->isSSL == 0) {
        ret = NHTTPi_SendProxyAuthorization(comm);
        if (ret != 0) {
            return ret;
        }
    }

    ret = NHTTPi_SendBasicAuthorization(comm);
    if (ret != 0) {
        return ret;
    }

    ret = NHTTPi_SendHeaderList(comm);
    if (ret != 0) {
        return ret;
    }

    if (req->method == 1) {
        if (req->isRawPost != 0) {
            ret = NHTTPi_SendProcPostDataRaw(comm);
        } else {
            int isBinary;
            if (req->postEncoding == 0) {
                NHTTPHdrNode* node = req->postList;
                isBinary = 0;
                while (node != NULL) {
                    if (node->isBinary != 0) {
                        isBinary = 1;
                        break;
                    }
                    if (node == req->postList->prev) {
                        break;
                    }
                    node = node->next;
                }
            } else {
                isBinary = (req->postEncoding == 2);
            }
            if (isBinary != 0) {
                ret = NHTTPi_SendProcPostDataBinary(comm);
            } else {
                ret = NHTTPi_SendProcPostDataAscii(comm);
            }
        }
        if (ret != 0) {
            if (ret == 3) {
                comm->error = 3;
            }
            return ret;
        }
    } else {
        ret = NHTTPi_SendData(comm, "\r\n", 2);
        if (ret != 0) {
            return ret;
        }
    }

    finalRet = 0;
    if (comm->sendBufLen > 0) {
        int sent = NHTTPi_SocSend(req, bgnEnd->socketFd, sendBuf, comm->sendBufLen, 0);
        comm->sendBufLen = 0;
        NHTTPi_memclr(sendBuf, 0x100);
        if (sent < 0) {
            finalRet = 1;
        }
        if (sent == 0) {
            finalRet = 2;
        }
    }
    comm->sendBufLen = 0;
    NHTTPi_memclr(sendBuf, 0x100);
    return finalRet;
}

int NHTTPi_ThreadRecvHeaderProc(NHTTPCommInfo* comm) {
    void* sysInfo = NHTTPi_GetSystemInfoP();
    NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(sysInfo);
    NHTTPRequest* req = reqInfo->curReqNode->req;
    NHTTPResponse* res = req->res;
    void* mutexInfo = NHTTPi_GetMutexInfoP(sysInfo);
    NHTTPConnection* conn = (NHTTPConnection*)NHTTPi_Request2Connection(mutexInfo, req);
    NHTTPBgnEndInfo* bgnEnd = (NHTTPBgnEndInfo*)NHTTPi_GetBgnEndInfoP(sysInfo);
    char endBuf[4] = {0, 0, 0, 0};
    NHTTPHdrBufBlock* block;

    if (conn != NULL) {
        conn->status = 3;
    }

    res->hdrLen = 0;
    NHTTPi_memclr(comm->hdrLineBuf, 0xE);
    block = res->extraHdr;
    comm->recvPos = 0;

    for (;;) {
        int recvLen;
        if (req->isCancel != 0) {
            return 0;
        }
        if (comm->recvPos < 0x400) {
            recvLen = NHTTPi_SocRecv(mutexInfo, req, bgnEnd->socketFd,
                                     &res->hdrBuf[comm->recvPos], 1, 0);
            endBuf[comm->recvPos & 3] = res->hdrBuf[comm->recvPos];
        } else {
            int blkOff = comm->recvPos & 0x1FF;
            if (blkOff == 0) {
                if (block != NULL) {
                    block->next = (NHTTPHdrBufBlock*)NHTTPi_alloc(sizeof(NHTTPHdrBufBlock), 4);
                    block = block->next;
                } else {
                    block = (NHTTPHdrBufBlock*)NHTTPi_alloc(sizeof(NHTTPHdrBufBlock), 4);
                    res->extraHdr = block;
                }
                if (block == NULL) {
                    comm->error = 1;
                    return 0;
                }
                block->next = NULL;
            }
            recvLen = NHTTPi_SocRecv(mutexInfo, req, bgnEnd->socketFd,
                                     &block->data[blkOff], 1, 0);
            endBuf[comm->recvPos & 3] = (char)block->data[blkOff];
        }
        if (recvLen <= 0) {
            comm->error = 10;
            return 0;
        }
        comm->recvPos += recvLen;
        if (NHTTPi_CheckHeaderEnd(endBuf, comm->recvPos)) {
            break;
        }
    }

    res->hdrLen = comm->recvPos;
    if (res->hdrLen == 0) {
        comm->error = 7;
        return 0;
    }
    return 1;
}

int NHTTPi_ThreadParseHeaderProc(NHTTPCommInfo* comm) {
    int colonPos;
    int valOff;
    void* sysInfo = NHTTPi_GetSystemInfoP();
    NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(sysInfo);
    NHTTPRequest* req = reqInfo->curReqNode->req;
    NHTTPResponse* res = req->res;
    NHTTPThreadInfo* threadInfo = (NHTTPThreadInfo*)NHTTPi_GetThreadInfoP(sysInfo);
    char* tmpBuf = threadInfo->sendBuf;

    if (!NHTTPi_loadFromHdrRecvBuf(res, comm->hdrLineBuf, 0, 0xE)) {
        comm->error = 7;
        return 0;
    }
    if (NHTTPi_strnicmp(comm->hdrLineBuf, "HTTP/", 5) != 0) {
        comm->error = 7;
        return 0;
    }
    if (comm->hdrLineBuf[8] != ' ') {
        comm->error = 7;
        return 0;
    }
    res->resultCode = NHTTPi_strToInt(&comm->hdrLineBuf[9], 3);
    if (res->resultCode < 0) {
        comm->error = 7;
        return 0;
    }
    if (NHTTPi_findNextLineHdrRecvBuf(res, 12, res->hdrLen, &colonPos, NULL) < 0) {
        comm->error = 7;
        return 0;
    }

    comm->contentLength = NHTTPi_getHeaderValue(res, "Content-Length", &valOff);
    if (comm->contentLength == 0) {
        comm->error = 0;
        return 0;
    }
    if (comm->contentLength > 0x100) {
        comm->error = 7;
        return 0;
    }
    if (comm->contentLength > 0) {
        if (!NHTTPi_loadFromHdrRecvBuf(res, tmpBuf, valOff, comm->contentLength)) {
            comm->error = 7;
            return 0;
        }
        comm->contentLength = NHTTPi_strToInt(tmpBuf, comm->contentLength);
        if (comm->contentLength < 0) {
            comm->error = 7;
            return 0;
        }
        res->contentLength = comm->contentLength;
    } else {
        res->contentLength = -1;
    }

    if (req->isSSL != 0) {
        comm->isKeepAlive = 0;
    } else {
        int connLen = NHTTPi_getHeaderValue(res, "Connection", &valOff);
        if (connLen == 0) {
            comm->error = 7;
            comm->isKeepAlive = 0;
            return 0;
        }
        if (NHTTPi_strnicmp(comm->hdrLineBuf, "HTTP/1.1", 8) == 0) {
            comm->isKeepAlive = 1;
        } else {
            comm->isKeepAlive = 0;
        }
        if (connLen <= 0x100 && connLen > 0) {
            if (NHTTPi_compareTokenN_HdrRecvBuf(res, valOff, valOff + connLen, "Keep-Alive", '\0') == 0) {
                comm->isKeepAlive = 1;
            }
            if (NHTTPi_compareTokenN_HdrRecvBuf(res, valOff, valOff + connLen, "Close", '\0') == 0) {
                comm->isKeepAlive = 0;
            }
        }
    }

    comm->isChunked = NHTTPi_getHeaderValue(res, "Transfer-Encoding", &valOff);
    if (comm->isChunked == 0) {
        comm->error = 7;
        return 0;
    }
    if (comm->isChunked > 0x100) {
        comm->isChunked = 0;
    } else {
        comm->isChunked =
            (comm->isChunked > 0)
                ? (NHTTPi_compareTokenN_HdrRecvBuf(res, valOff, valOff + comm->isChunked, "chunked", ';') == 0)
                : 0;
    }

    comm->error = 0;
    res->hasResultCode = 1;
    return 1;
}

static inline int NHTTPi_SkipToCRLF(void* mutexInfo, NHTTPRequest* req, s32 sock) {
    char crlf[2];
    int i;
    int total = 0;
    crlf[0] = 0;
    crlf[1] = 0;
    i = 0;

    while (crlf[i & 1] != '\r' || crlf[(i - 1) & 1] != '\n') {
        int len = NHTTPi_SocRecv(mutexInfo, req, sock, &crlf[i & 1], 1, 0);
        if (len <= 0) {
            return len;
        }
        total += len;
        i++;
    }
    return total;
}

int NHTTPi_ThreadRecvBodyProc(NHTTPCommInfo* comm) {
    void* sysInfo = NHTTPi_GetSystemInfoP();
    NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(sysInfo);
    NHTTPRequest* req = reqInfo->curReqNode->req;
    NHTTPResponse* res = req->res;
    NHTTPBgnEndInfo* bgnEnd = (NHTTPBgnEndInfo*)NHTTPi_GetBgnEndInfoP(sysInfo);
    void* mutexInfo = NHTTPi_GetMutexInfoP(sysInfo);
    NHTTPConnection* conn = (NHTTPConnection*)NHTTPi_Request2Connection(mutexInfo, req);
    NHTTPThreadInfo* threadInfo = (NHTTPThreadInfo*)NHTTPi_GetThreadInfoP(sysInfo);
    char* tmpBuf = threadInfo->sendBuf;

    if (req->method == 2 || res->resultCode == 204 || res->resultCode == 304 ||
        (res->resultCode >= 100 && res->resultCode < 200)) {
        return 1;
    }

    NHTTPi_SetVirtualContentLength(conn, 0);
    if (conn != NULL) {
        conn->status = 4;
    }

    if (comm->contentLength >= 0) {
        NHTTPi_SetVirtualContentLength(conn, comm->contentLength);
        while (comm->contentLength > 0) {
            int len;
            if (comm->error != 6) {
                if (!NHTTPi_BufFull(mutexInfo, res)) {
                    comm->error = 6;
                    res->bodyBuf = comm->dummyBuf;
                    res->bodyBufSize = 0x200;
                }
            }
            if (comm->error == 6) {
                len = NHTTPi_RecvBufN(mutexInfo, req, bgnEnd->socketFd, 0, comm->contentLength, 0);
            } else {
                len = NHTTPi_RecvBufN(mutexInfo, req, bgnEnd->socketFd, res->bodyLen, comm->contentLength, 0);
            }
            if (len < 0) {
                return 0;
            }
            if (len == 0) {
                break;
            }
            if (comm->error != 6) {
                res->bodyLen += len;
                res->totalBodyLen += len;
            }
            comm->contentLength -= len;
        }
        if (comm->error != 6) {
            if (comm->contentLength != 0) {
                comm->error = NHTTPi_isRecvBufFull(res, res->bodyLen) ? 6 : 10;
            } else {
                comm->error = 0;
            }
        }
    } else {
        comm->error = 10;
        if (comm->isChunked != 0) {
            int chunkSize = -1;
            for (;;) {
                char prevTwo[2];
                prevTwo[0] = 0;
                prevTwo[1] = 0;
                comm->recvPos = 0;
                while (comm->recvPos < 0x100) {
                    int len = NHTTPi_SocRecv(mutexInfo, req, bgnEnd->socketFd,
                                             &tmpBuf[comm->recvPos], 1, 0);
                    char c;
                    int pos;
                    if (len < 0) {
                        return 0;
                    }
                    pos = comm->recvPos;
                    prevTwo[pos & 1] = tmpBuf[pos];
                    c = prevTwo[pos & 1];
                    if (c == ';' || (c == '\n' && prevTwo[(pos - 1) & 1] == '\r')) {
                        if (c == '\n') {
                            pos--;
                        } else {
                            if (NHTTPi_SkipToCRLF(mutexInfo, req, bgnEnd->socketFd) <= 0) {
                                return 0;
                            }
                        }
                        if (pos == 0) {
                            return 0;
                        }
                        chunkSize = NHTTPi_strToHex(tmpBuf, pos);
                        if (chunkSize < 0) {
                            return 0;
                        }
                        break;
                    }
                    comm->recvPos++;
                }
                if (comm->recvPos == 0x100) {
                    comm->error = 7;
                    return 0;
                }
                if (chunkSize <= 0) {
                    break;
                }
                NHTTPi_SetVirtualContentLength(conn, chunkSize);
                while (chunkSize > 0) {
                    int len;
                    if (comm->error != 6) {
                        if (!NHTTPi_BufFull(mutexInfo, res)) {
                            comm->error = 6;
                            res->bodyBuf = comm->dummyBuf;
                            res->bodyBufSize = 0x200;
                        }
                    }
                    if (comm->error == 6) {
                        len = NHTTPi_RecvBufN(mutexInfo, req, bgnEnd->socketFd, 0, chunkSize, 0);
                    } else {
                        len = NHTTPi_RecvBufN(mutexInfo, req, bgnEnd->socketFd, res->bodyLen, chunkSize, 0);
                    }
                    if (len <= 0) {
                        return 0;
                    }
                    res->bodyLen += len;
                    res->totalBodyLen += len;
                    chunkSize -= len;
                    if (chunkSize == 0) {
                        if (NHTTPi_SocRecv(mutexInfo, req, bgnEnd->socketFd, tmpBuf, 2, 0) <= 0) {
                            return 0;
                        }
                    }
                }
            }
            NHTTPi_SkipToCRLF(mutexInfo, req, bgnEnd->socketFd);
            comm->error = 0;
        } else {
            for (;;) {
                int len;
                if (!NHTTPi_BufFull(mutexInfo, res)) {
                    comm->error = 6;
                    res->bodyBuf = comm->dummyBuf;
                    res->bodyBufSize = 0x200;
                }
                if (comm->error == 6) {
                    len = NHTTPi_RecvBuf(mutexInfo, req, bgnEnd->socketFd, 0, 0);
                } else {
                    len = NHTTPi_RecvBuf(mutexInfo, req, bgnEnd->socketFd, res->bodyLen, 0);
                }
                if (len < 0) {
                    return 0;
                }
                if (len == 0) {
                    if (comm->error != 6) {
                        comm->error = 0;
                    }
                    break;
                }
                res->bodyLen += len;
                res->totalBodyLen += len;
            }
        }
    }

    {
        void* rconn = NHTTPi_Response2Connection(mutexInfo, res);
        if (comm->error == 0 && rconn != NULL) {
            NHTTPi_ReceivedCallback(mutexInfo, rconn);
        }
    }
    return 1;
}

void NHTTPi_CommThreadProcMain(void) {
    NHTTPCommInfo comm;
    void* sysInfo = NHTTPi_GetSystemInfoP();
    NHTTPBgnEndInfo* bgnEnd = (NHTTPBgnEndInfo*)NHTTPi_GetBgnEndInfoP(sysInfo);
    NHTTPRequestInfo* reqInfo = (NHTTPRequestInfo*)NHTTPi_GetReqInfoP(sysInfo);

    comm.curReqId = -1;
    NHTTPi_memclr(comm.hostName, 0x100);
    NHTTPi_memclr(comm.dummyBuf, 0x200);
    comm.hostAddr = (u32)-1;
    comm.prevHostAddr = (u32)-1;
    comm.sendBufLen = 0;
    comm.isKeepAlive = 0;
    comm.isChunked = 0;
    comm.isRetry = 0;
    comm.contentLength = 0;
    comm.error = 0;

    while (bgnEnd->isExit == 0) {
        if (comm.isRetry == 0) {
            if (!NHTTPi_ThreadExecReqQueue(&comm)) {
                continue;
            }
            if (reqInfo->curReqNode->req->isCancel != 0) {
                NHTTPi_ThreadReqEnd(&comm);
                continue;
            }
            if (!NHTTPi_ThreadHostAddrProc(&comm)) {
                NHTTPi_ThreadReqEnd(&comm);
                continue;
            }
        }

        if (comm.isRetry == 1) {
            comm.isRetry = 0;
        }

        if (!NHTTPi_ThreadConnectProc(&comm)) {
            NHTTPi_ThreadReqEnd(&comm);
            continue;
        }

        switch (NHTTPi_ThreadProxyProc(&comm)) {
        case 2:
            comm.isRetry = 1;
            continue;
        case 1:
            NHTTPi_ThreadReqEnd(&comm);
            continue;
        case 0:
        default:
            break;
        }

        switch (NHTTPi_ThreadSendProc(&comm)) {
        case 2:
            comm.isRetry = 1;
            continue;
        case 1:
        case 3:
            NHTTPi_ThreadReqEnd(&comm);
            continue;
        case 0:
        default:
            break;
        }

        if (reqInfo->curReqNode->req->isCancel != 0) {
            NHTTPi_ThreadReqEnd(&comm);
            continue;
        }
        if (!NHTTPi_ThreadRecvHeaderProc(&comm)) {
            NHTTPi_ThreadReqEnd(&comm);
            continue;
        }
        if (!NHTTPi_ThreadParseHeaderProc(&comm)) {
            NHTTPi_ThreadReqEnd(&comm);
            continue;
        }
        NHTTPi_ThreadRecvBodyProc(&comm);
        NHTTPi_ThreadReqEnd(&comm);
    }
}
