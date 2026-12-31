#include <rk_types.h>
#include <string.h>
#include <rvl/ipc/ipcclt.h>
#include <rvl/os/os.h>
#include <rvl/os/osInterrupt.h>
#include <rvl/os/osMutex.h>

typedef struct IOSIoVector {
    void* base;
    u32 length;
} IOSIoVector;

extern s32 IOS_Ioctlv(s32 fd, s32 cmd, s32 inCount, s32 outCount, IOSIoVector* vec);
extern void OSRegisterVersion(const char* version);
extern void OS_initMutex(OSMutex* mutex);
extern void OS_lockMutex(OSMutex* mutex);
extern void OS_unlockMutex(OSMutex* mutex);

static const char* __SSL_VERSION = "<< RVL_SDK - SSL \trelease build: Nov  6 2007 23:10:08 (0x4199_60726) >>";
static BOOL s_isRegistered = FALSE;
static BOOL s_isMutexInit = FALSE;

static OSMutex s_mutex ALIGN(32);
static u8 s_clientCert[0x1000] ALIGN(32);
static u8 s_privateKey[0x1000] ALIGN(32);
static u8 s_rootCA[0x1000] ALIGN(32);

static inline void InitCertWork(void) {
    BOOL enabled = OSDisableInterrupts();
    if (!s_isMutexInit) {
        OS_initMutex(&s_mutex);
        memset(s_clientCert, 0, sizeof(s_clientCert));
        memset(s_privateKey, 0, sizeof(s_privateKey));
        memset(s_rootCA, 0, sizeof(s_rootCA));
        s_isMutexInit = TRUE;
    }
    OSRestoreInterrupts(enabled);
}

s32 SSLNew(u32 verifyOption, const char* serverName) {
    s32 fd;
    u32 len;
    const char* p;
    u32 i;
    char nameBuf[0x100] ALIGN(32);
    IOSIoVector vec[3] ALIGN(32);
    s32 retBuf[8] ALIGN(32);
    u32 optBuf[8] ALIGN(32);

    fd = IOS_Open("/dev/net/ssl", 0);
    if (!s_isRegistered) {
        OSRegisterVersion(__SSL_VERSION);
        s_isRegistered = TRUE;
    }

    if (fd < 0) {
        return -1;
    }

    p = serverName;
    i = 0;
    while (i < 0x100 && *p != '\0') {
        i++;
        p++;
    }
    len = p - serverName;
    if (len == 0) {
        return -1;
    }

    memset(nameBuf, 0, sizeof(nameBuf));
    if (len > sizeof(nameBuf)) {
        len = sizeof(nameBuf);
    }
    memcpy(nameBuf, serverName, len);

    retBuf[0] = -1;
    optBuf[0] = verifyOption;
    vec[0].base = retBuf;
    vec[0].length = sizeof(retBuf);
    vec[1].base = optBuf;
    vec[1].length = sizeof(optBuf);
    vec[2].base = nameBuf;
    vec[2].length = sizeof(nameBuf);

    IOS_Ioctlv(fd, 1, 1, 2, vec);
    IOS_Close(fd);
    return *(s32*)vec[0].base;
}

s32 SSLConnect(s32 sslId, s32 socket) {
    s32 fd;
    IOSIoVector vec[3] ALIGN(32);
    s32 idBuf[8] ALIGN(32);
    s32 sockBuf[8] ALIGN(32);
    s32 retBuf[8] ALIGN(32);

    fd = IOS_Open("/dev/net/ssl", 0);
    if (fd < 0) {
        return -1;
    }

    idBuf[0] = sslId;
    sockBuf[0] = socket;
    retBuf[0] = -1;
    vec[0].base = retBuf;
    vec[0].length = sizeof(retBuf);
    vec[1].base = idBuf;
    vec[1].length = sizeof(idBuf);
    vec[2].base = sockBuf;
    vec[2].length = sizeof(sockBuf);

    IOS_Ioctlv(fd, 2, 1, 2, vec);
    IOS_Close(fd);
    return retBuf[0];
}

s32 SSLDoHandshake(s32 sslId) {
    s32 fd;
    IOSIoVector vec[4] ALIGN(32);
    s32 idBuf[8] ALIGN(32);
    s32 retBuf[8] ALIGN(32);

    fd = IOS_Open("/dev/net/ssl", 0);
    if (fd < 0) {
        return -1;
    }

    idBuf[0] = sslId;
    retBuf[0] = -1;
    vec[0].base = retBuf;
    vec[0].length = sizeof(retBuf);
    vec[1].base = idBuf;
    vec[1].length = sizeof(idBuf);

    IOS_Ioctlv(fd, 3, 1, 1, vec);
    IOS_Close(fd);
    return retBuf[0];
}

s32 SSLRead(s32 sslId, u8* pBuf, u32 bufSize) {
    s32 fd;
    s32 ret;
    u32 headLen;
    s32 total;
    u8 tmpBuf[0x20] ALIGN(32);

    fd = IOS_Open("/dev/net/ssl", 0);
    ret = -1;
    if (fd < 0) {
        return -1;
    }

    if (bufSize > 0x8000) {
        bufSize = 0x8000;
    }

    if (((u32)pBuf & 0x1F) != 0) {
        headLen = 0x20 - ((u32)pBuf & 0x1F);
    } else {
        headLen = 0;
    }

    total = 0;
    memset(tmpBuf, 0, sizeof(tmpBuf));

    if (headLen != 0) {
        s32 retBuf[8] ALIGN(32);
        s32 idBuf[8] ALIGN(32);
        IOSIoVector vec[3] ALIGN(32);

        if (headLen > bufSize) {
            headLen = bufSize;
        }
        idBuf[0] = sslId;
        retBuf[0] = -1;
        vec[0].base = retBuf;
        vec[0].length = sizeof(retBuf);
        vec[1].base = tmpBuf;
        vec[1].length = headLen;
        vec[2].base = idBuf;
        vec[2].length = sizeof(idBuf);
        IOS_Ioctlv(fd, 4, 2, 1, vec);
        ret = retBuf[0];
        if (ret > 0) {
            total = ret;
            memcpy(pBuf, tmpBuf, ret);
            if ((u32)ret < headLen) {
                IOS_Close(fd);
                return total;
            }
            pBuf += ret;
            bufSize -= ret;
        } else {
            IOS_Close(fd);
            return ret;
        }
    }

    if (bufSize != 0) {
        u32 midLen = bufSize & ~0x1F;
        if (midLen != 0) {
            s32 retBuf[8] ALIGN(32);
            s32 idBuf[8] ALIGN(32);
            IOSIoVector vec[3] ALIGN(32);

            idBuf[0] = sslId;
            retBuf[0] = -1;
            vec[0].base = retBuf;
            vec[0].length = sizeof(retBuf);
            vec[1].base = pBuf;
            vec[1].length = midLen;
            vec[2].base = idBuf;
            vec[2].length = sizeof(idBuf);
            IOS_Ioctlv(fd, 4, 2, 1, vec);
            ret = retBuf[0];
            if (ret > 0) {
                total += ret;
                if ((u32)ret < midLen) {
                    IOS_Close(fd);
                    return total;
                }
                pBuf += ret;
                bufSize -= ret;
            } else {
                IOS_Close(fd);
                if (total > 0) {
                    return total;
                }
                return ret;
            }
        }
    }

    if (bufSize != 0) {
        u32 tailLen = bufSize & 0x1F;
        if (tailLen != 0) {
            s32 retBuf[8] ALIGN(32);
            s32 idBuf[8] ALIGN(32);
            IOSIoVector vec[3] ALIGN(32);

            memset(tmpBuf, 0, sizeof(tmpBuf));
            idBuf[0] = sslId;
            retBuf[0] = -1;
            vec[0].base = retBuf;
            vec[0].length = sizeof(retBuf);
            vec[1].base = tmpBuf;
            vec[1].length = tailLen;
            vec[2].base = idBuf;
            vec[2].length = sizeof(idBuf);
            IOS_Ioctlv(fd, 4, 2, 1, vec);
            ret = retBuf[0];
            if (ret > 0) {
                total += ret;
                memcpy(pBuf, tmpBuf, ret);
            } else {
                IOS_Close(fd);
                if (total > 0) {
                    return total;
                }
                return ret;
            }
        }
    }

    if (total > 0) {
        ret = total;
    }
    IOS_Close(fd);
    return ret;
}

s32 SSLWrite(s32 sslId, const u8* pBuf, u32 bufSize) {
    s32 fd;
    s32 ret;
    u32 headLen;
    s32 total;
    u8 tmpBuf[0x20] ALIGN(32);

    fd = IOS_Open("/dev/net/ssl", 0);
    ret = -1;
    if (fd < 0) {
        return -1;
    }

    if (((u32)pBuf & 0x1F) != 0) {
        headLen = 0x20 - ((u32)pBuf & 0x1F);
    } else {
        headLen = 0;
    }

    total = 0;
    memset(tmpBuf, 0, sizeof(tmpBuf));

    if (headLen != 0) {
        s32 retBuf[8] ALIGN(32);
        s32 idBuf[8] ALIGN(32);
        IOSIoVector vec[3] ALIGN(32);

        if (headLen > bufSize) {
            headLen = bufSize;
        }
        memcpy(tmpBuf, pBuf, headLen);
        idBuf[0] = sslId;
        retBuf[0] = -1;
        vec[0].base = retBuf;
        vec[0].length = sizeof(retBuf);
        vec[1].base = idBuf;
        vec[1].length = sizeof(idBuf);
        vec[2].base = tmpBuf;
        vec[2].length = headLen;
        IOS_Ioctlv(fd, 5, 1, 2, vec);
        ret = retBuf[0];
        if (ret > 0) {
            total = ret;
            if ((u32)ret < headLen) {
                IOS_Close(fd);
                return ret;
            }
            pBuf += ret;
            bufSize -= ret;
        } else {
            IOS_Close(fd);
            return ret;
        }
    }

    if (bufSize != 0) {
        u32 midLen = bufSize & ~0x1F;
        if (midLen != 0) {
            s32 retBuf[8] ALIGN(32);
            s32 idBuf[8] ALIGN(32);
            IOSIoVector vec[3] ALIGN(32);

            idBuf[0] = sslId;
            retBuf[0] = -1;
            vec[0].base = retBuf;
            vec[0].length = sizeof(retBuf);
            vec[1].base = idBuf;
            vec[1].length = sizeof(idBuf);
            vec[2].base = (void*)pBuf;
            vec[2].length = midLen;
            IOS_Ioctlv(fd, 5, 1, 2, vec);
            ret = retBuf[0];
            if (ret > 0) {
                total += ret;
                if ((u32)ret < midLen) {
                    IOS_Close(fd);
                    return total;
                }
                pBuf += ret;
                bufSize -= ret;
            } else {
                IOS_Close(fd);
                if (total > 0) {
                    return total;
                }
                return ret;
            }
        }
    }

    if (bufSize != 0) {
        u32 tailLen = bufSize & 0x1F;
        if (tailLen != 0) {
            s32 retBuf[8] ALIGN(32);
            s32 idBuf[8] ALIGN(32);
            IOSIoVector vec[3] ALIGN(32);

            memset(tmpBuf, 0, sizeof(tmpBuf));
            memcpy(tmpBuf, pBuf, tailLen);
            idBuf[0] = sslId;
            retBuf[0] = -1;
            vec[0].base = retBuf;
            vec[0].length = sizeof(retBuf);
            vec[1].base = idBuf;
            vec[1].length = sizeof(idBuf);
            vec[2].base = tmpBuf;
            vec[2].length = tailLen;
            IOS_Ioctlv(fd, 5, 1, 2, vec);
            ret = retBuf[0];
            if (ret > 0) {
                total += ret;
            } else {
                IOS_Close(fd);
                if (total > 0) {
                    return total;
                }
                return ret;
            }
        }
    }

    if (total > 0) {
        ret = total;
    }
    IOS_Close(fd);
    return ret;
}

s32 SSLShutdown(s32 sslId) {
    s32 fd;
    IOSIoVector vec[4] ALIGN(32);
    s32 idBuf[8] ALIGN(32);
    s32 retBuf[8] ALIGN(32);

    fd = IOS_Open("/dev/net/ssl", 0);
    if (fd < 0) {
        return -1;
    }

    idBuf[0] = sslId;
    retBuf[0] = -1;
    vec[0].base = retBuf;
    vec[0].length = sizeof(retBuf);
    vec[1].base = idBuf;
    vec[1].length = sizeof(idBuf);

    IOS_Ioctlv(fd, 6, 1, 1, vec);
    IOS_Close(fd);
    return retBuf[0];
}

s32 SSLSetClientCert(s32 sslId, const u8* clientCert, u32 clientCertSize, const u8* privateKey, u32 privateKeySize) {
    s32 fd;
    IOSIoVector vec[4] ALIGN(32);
    s32 retBuf[8] ALIGN(32);
    s32 idBuf[8] ALIGN(32);

    fd = IOS_Open("/dev/net/ssl", 0);
    if (fd < 0) {
        return -1;
    }

    InitCertWork();
    OS_lockMutex(&s_mutex);
    memcpy(s_clientCert, clientCert, clientCertSize);
    memcpy(s_privateKey, privateKey, privateKeySize);

    retBuf[0] = -1;
    idBuf[0] = sslId;
    vec[0].base = retBuf;
    vec[0].length = sizeof(retBuf);
    vec[1].base = idBuf;
    vec[1].length = sizeof(idBuf);
    vec[2].base = s_clientCert;
    vec[2].length = clientCertSize;
    vec[3].base = s_privateKey;
    vec[3].length = privateKeySize;

    IOS_Ioctlv(fd, 7, 1, 3, vec);
    OS_unlockMutex(&s_mutex);
    IOS_Close(fd);
    return retBuf[0];
}

s32 SSLSetRootCA(s32 sslId, const u8* rootCA, u32 rootCASize) {
    s32 fd;
    IOSIoVector vec[3] ALIGN(32);
    s32 retBuf[8] ALIGN(32);
    s32 idBuf[8] ALIGN(32);

    fd = IOS_Open("/dev/net/ssl", 0);
    if (fd < 0) {
        return -1;
    }

    InitCertWork();
    OS_lockMutex(&s_mutex);
    memcpy(s_rootCA, rootCA, rootCASize);

    idBuf[0] = sslId;
    retBuf[0] = -1;
    vec[0].base = retBuf;
    vec[0].length = sizeof(retBuf);
    vec[1].base = idBuf;
    vec[1].length = sizeof(idBuf);
    vec[2].base = s_rootCA;
    vec[2].length = rootCASize;

    IOS_Ioctlv(fd, 10, 1, 2, vec);
    OS_unlockMutex(&s_mutex);
    IOS_Close(fd);
    return retBuf[0];
}

s32 SSLSetBuiltinRootCA(s32 sslId, u32 rootCAId) {
    s32 fd;
    IOSIoVector vec[3] ALIGN(32);
    s32 retBuf[8] ALIGN(32);
    s32 idBuf[8] ALIGN(32);
    u32 caBuf[8] ALIGN(32);

    fd = IOS_Open("/dev/net/ssl", 0);
    if (fd < 0) {
        return -1;
    }

    idBuf[0] = sslId;
    retBuf[0] = -1;
    caBuf[0] = rootCAId;
    vec[0].base = retBuf;
    vec[0].length = sizeof(retBuf);
    vec[1].base = idBuf;
    vec[1].length = sizeof(idBuf);
    vec[2].base = caBuf;
    vec[2].length = sizeof(caBuf);

    IOS_Ioctlv(fd, 13, 1, 2, vec);
    IOS_Close(fd);
    return retBuf[0];
}

s32 SSLSetBuiltinClientCert(s32 sslId, u32 clientCertId) {
    s32 fd;
    IOSIoVector vec[3] ALIGN(32);
    s32 retBuf[8] ALIGN(32);
    s32 idBuf[8] ALIGN(32);
    u32 certBuf[8] ALIGN(32);

    fd = IOS_Open("/dev/net/ssl", 0);
    if (fd < 0) {
        return -1;
    }

    idBuf[0] = sslId;
    retBuf[0] = -1;
    certBuf[0] = clientCertId;
    vec[0].base = retBuf;
    vec[0].length = sizeof(retBuf);
    vec[1].base = idBuf;
    vec[1].length = sizeof(idBuf);
    vec[2].base = certBuf;
    vec[2].length = sizeof(certBuf);

    IOS_Ioctlv(fd, 14, 1, 2, vec);
    IOS_Close(fd);
    return retBuf[0];
}
