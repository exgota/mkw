#include <rk_types.h>

extern s32 SOSocket2(int domain, int type, int proto);
extern s32 SOSetSockOpt(s32 s, int level, int optname, const void* optval, int optlen);
extern s32 SOClose(s32 s);
extern u16 SOHtoNs(u16 hostshort);
extern s32 SOConnect(s32 s, const void* addr);
extern s32 SORecv(s32 s, void* buf, int len, int flags);
extern s32 SOSend(s32 s, const void* buf, int len, int flags);
extern s32 SOShutdown(s32 s, int how);
extern s32 SOGetAddrInfo(const char* node, const char* service, const void* hints, void** res);
extern void SOFreeAddrInfo_801EE324(void* res);

extern s32 SSLNew(u32 verifyOption, const char* serverName);
extern s32 SSLShutdown(s32 sslId);
extern s32 SSLSetBuiltinClientCert(s32 sslId, u32 index);
extern s32 SSLSetClientCert(s32 sslId, const char* cert, u32 certLen, const char* key, u32 keyLen);
extern s32 SSLSetRootCA(s32 sslId, const char* ca, u32 caLen);
extern s32 SSLSetBuiltinRootCA(s32 sslId, u32 index);
extern s32 SSLConnect(s32 sslId, s32 sock);
extern s32 SSLDoHandshake(s32 sslId);
extern s32 SSLRead(s32 sslId, void* buf, int len);
extern s32 SSLWrite(s32 sslId, const void* buf, int len);

extern void NHTTPi_lockReqList(void* mutexInfo);
extern void NHTTPi_unlockReqList(void* mutexInfo);
extern void* NHTTPi_Request2Connection(void* sysInfo, void* req);
extern void NHTTPi_SetSSLError(void* bgnEnd, int err);
extern void* NHTTPi_memcpy(void* dst, const void* src, u32 len);
extern void* NHTTPi_memclr(void* ptr, u32 len);

typedef struct NHTTPSockAddrIn {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} NHTTPSockAddrIn;

typedef struct NHTTPAddrInfo {
    int flags;
    int family;
    int sockType;
    int protocol;
    u32 addrLen;
    char* canonName;
    NHTTPSockAddrIn* addr;
    struct NHTTPAddrInfo* next;
} NHTTPAddrInfo;

typedef struct NHTTPBgnEndSoc {
    u8 pad[0x7E4];
    void (*sslCallback)(s32 sslId, void* param);
} NHTTPBgnEndSoc;

typedef struct NHTTPReqSoc {
    int isCancel;
    u32 unk04;
    int isSSL;
    int useProxy;
    u8 pad10[0x18];
    const char* hostName;
    u8 pad2C[0x80];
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
    u32 builtinRootCA;
    u32 builtinClientCert;
} NHTTPReqSoc;

typedef struct NHTTPConnSoc {
    u32 unk00;
    int error;
    int sslError;
    u8 pad0C[0x34];
    u8 recvBuf[0x8000];
    u32 recvBufOff;
    u32 recvBufLen;
} NHTTPConnSoc;

typedef struct NHTTPConnOpen {
    u8 pad[0x244];
    int recvBufSize;
} NHTTPConnOpen;

s32 NHTTPi_SocSSLConnect(NHTTPBgnEndSoc* bgnEnd, void* sysInfo, NHTTPReqSoc* req, s32 sock);

s32 NHTTPi_SocOpen(NHTTPConnOpen* conn) {
    s32 sock = SOSocket2(2, 1, 0);
    int opt = 0;

    if (conn != NULL) {
        opt = conn->recvBufSize;
    }

    if (sock >= 0 && opt != 0) {
        SOSetSockOpt(sock, 0xFFFF, 0x1002, &opt, sizeof(opt));
    }
    return sock;
}

void NHTTPi_SocClose(void* mutexInfo, NHTTPReqSoc* req, s32 sock) {
    NHTTPi_lockReqList(mutexInfo);
    if (req->sslId > 0) {
        SSLShutdown(req->sslId);
        req->sslId = -1;
    }
    NHTTPi_unlockReqList(mutexInfo);
    SOClose(sock);
}

s32 NHTTPi_SocConnect(NHTTPBgnEndSoc* bgnEnd, void* sysInfo, NHTTPReqSoc* req, s32 sock, u32 ip, int port) {
    NHTTPSockAddrIn addr;
    addr.len = sizeof(NHTTPSockAddrIn);
    addr.family = 2;
    addr.port = SOHtoNs((u16)port);
    addr.addr = ip;

    if (SOConnect(sock, &addr) < 0) {
        s32 ret = -1001;
        if (req->isCancel != 0) {
            ret = -1002;
        }
        return ret;
    }

    if (req->isSSL != 0 && req->useProxy == 0) {
        return NHTTPi_SocSSLConnect(bgnEnd, sysInfo, req, sock);
    }

    return 0;
}

s32 NHTTPi_SocSSLConnect(NHTTPBgnEndSoc* bgnEnd, void* sysInfo, NHTTPReqSoc* req, s32 sock) {
    int done = 0;
    s32 ret;

    req->sslId = SSLNew(req->verifyOption, req->hostName);
    if (bgnEnd->sslCallback != NULL && req->sslCallbackParam != NULL) {
        bgnEnd->sslCallback(req->sslId, req->sslCallbackParam);
    }

    if (req->useBuiltinClientCert == 1) {
        if (SSLSetBuiltinClientCert(req->sslId, req->builtinClientCert) != 0) {
            return -1005;
        }
    } else if (req->clientCert != NULL && req->privateKey != NULL) {
        if (SSLSetClientCert(req->sslId, req->clientCert, req->clientCertLen,
                             req->privateKey, req->privateKeyLen) != 0) {
            return -1005;
        }
    }

    if (req->rootCA != NULL) {
        if (SSLSetRootCA(req->sslId, req->rootCA, req->rootCALen) != 0) {
            return -1004;
        }
    } else {
        if (SSLSetBuiltinRootCA(req->sslId, req->builtinRootCA) != 0) {
            return -1004;
        }
    }

    ret = SSLConnect(req->sslId, sock);
    if (ret < -1) {
        return -1001;
    }

    while (!done) {
        NHTTPConnSoc* conn = (NHTTPConnSoc*)NHTTPi_Request2Connection(sysInfo, req);
        s32 hs = SSLDoHandshake(req->sslId);
        NHTTPi_SetSSLError(bgnEnd, hs);
        if (conn != NULL) {
            conn->sslError = hs;
        }
        switch (hs) {
        case 0:
            done = 1;
            break;
        case -7:
        case -3:
        case -2:
            break;
        default:
            return -1001;
        }
    }

    return 0;
}

s32 NHTTPi_SocRecv_sub(NHTTPConnSoc* conn, s32 sock, void* buf, int len, int flags) {
    u8* recvBuf = conn->recvBuf;
    int ret = 0;

    if (len > 0) {
        if (conn->recvBufLen == 0) {
            s32 n = SORecv(sock, recvBuf, 0x8000, flags);
            if (n > 0) {
                conn->recvBufLen = (u32)n;
                conn->recvBufOff = 0;
            } else {
                return n;
            }
        }

        if (conn->recvBufLen != 0) {
            u32 copyLen = ((u32)len > conn->recvBufLen) ? conn->recvBufLen : (u32)len;
            NHTTPi_memcpy(buf, recvBuf + conn->recvBufOff, copyLen);
            conn->recvBufLen -= copyLen;
            if (conn->recvBufLen == 0) {
                NHTTPi_memclr(recvBuf, 0x8000);
                conn->recvBufOff = 0;
            } else {
                conn->recvBufOff += copyLen;
            }
            ret = (int)copyLen;
        }
    }

    return ret;
}

s32 NHTTPi_SocRecv(void* sysInfo, NHTTPReqSoc* req, s32 sock, void* buf, int len, int flags) {
    s32 ret;

    if (req->sslId > 0) {
        ret = SSLRead(req->sslId, buf, len);
    } else {
        NHTTPConnSoc* conn = (NHTTPConnSoc*)NHTTPi_Request2Connection(sysInfo, req);
        if (conn != NULL) {
            ret = NHTTPi_SocRecv_sub(conn, sock, buf, len, flags);
        } else {
            return -1001;
        }
    }

    if (ret < 0) {
        if (req->isCancel != 0) {
            return -1002;
        }
        if (req->sslId > 0) {
            if (ret == -7 || ret == -6) {
                return 0;
            }
        } else {
            if (ret == -56) {
                return 0;
            }
        }
        return -1001;
    }

    return ret;
}

s32 NHTTPi_SocSend_sub(s32 sock, const char* buf, int len, int flags) {
    u8 alignBuf[32] __attribute__((aligned(32)));
    u32 prefix;
    int sent;

    if (((u32)buf & 0x1F) != 0) {
        prefix = 32 - ((u32)buf & 0x1F);
    } else {
        prefix = 0;
    }

    sent = 0;
    NHTTPi_memclr(alignBuf, 32);

    if (prefix != 0) {
        s32 n;
        if (prefix > (u32)len) {
            prefix = (u32)len;
        }
        NHTTPi_memcpy(alignBuf, buf, prefix);
        n = SOSend(sock, alignBuf, (int)prefix, flags);
        if (n > 0) {
            sent = n;
            if ((u32)n < prefix) {
                return n;
            }
            buf += n;
            len -= n;
        } else {
            return n;
        }
    }

    if (len > 0) {
        u32 alignedLen = (u32)len & ~0x1FU;
        if (alignedLen != 0) {
            s32 n = SOSend(sock, buf, (int)alignedLen, flags);
            if (n > 0) {
                sent += n;
                if ((u32)n < alignedLen) {
                    return sent;
                }
                buf += n;
                len -= n;
            } else {
                if (sent > 0) {
                    return sent;
                }
                return n;
            }
        }
    }

    if (len > 0) {
        u32 rem = (u32)len & 0x1FU;
        if (rem != 0) {
            s32 n;
            NHTTPi_memclr(alignBuf, 32);
            NHTTPi_memcpy(alignBuf, buf, rem);
            n = SOSend(sock, alignBuf, (int)rem, flags);
            if (n > 0) {
                sent += n;
            } else {
                if (sent > 0) {
                    return sent;
                }
                return n;
            }
        }
    }

    return sent;
}

s32 NHTTPi_SocSend(const NHTTPReqSoc* req, s32 sock, const char* buf, int len, int flags) {
    s32 ret;

    if (req->sslId > 0) {
        ret = SSLWrite(req->sslId, buf, len);
    } else {
        ret = NHTTPi_SocSend_sub(sock, buf, len, flags);
    }

    if (ret < 0) {
        if (req->isCancel != 0) {
            return -1002;
        }
        if (req->sslId > 0) {
            if (ret == -7 || ret == -6) {
                return 0;
            }
        } else {
            if (ret == -56) {
                return 0;
            }
        }
        return -1001;
    }

    return ret;
}

void NHTTPi_SocCancel(void* mutexInfo, void* req, s32 sock) {
    NHTTPi_lockReqList(mutexInfo);
    if (sock >= 0) {
        SOShutdown(sock, 2);
    }
    NHTTPi_unlockReqList(mutexInfo);
}

u32 NHTTPi_resolveHostname(void* unused, const char* hostname) {
    u32 ip = 0;
    NHTTPAddrInfo* ai;

    if (SOGetAddrInfo(hostname, NULL, NULL, (void**)&ai) == 0) {
        NHTTPi_memcpy(&ip, &ai->addr->addr, 4);
        SOFreeAddrInfo_801EE324(ai);
    } else {
        ip = 0;
    }

    return ip;
}
