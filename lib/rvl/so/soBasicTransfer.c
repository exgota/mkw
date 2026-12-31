// Send and receive workers from the SDK's SOBasic.c, written from the retail code.
#include "so.h"

#include <rvl/ipc/ipcclt.h>

typedef struct {
    void* base;
    u32 length;
} IOSIoVector;

extern s32 IOS_Ioctlv(s32 fd, s32 command, u32 inCount, u32 outCount, IOSIoVector* vectors);
extern void* NETMemCpy(void* dst, const void* src, s32 len);

#define ROUND32(x) (((x) + 0x1F) & ~0x1F)

typedef struct {
    s32 s;
    s32 flags;
    s32 hasAddr;
    u8 addr[0x1C];
} SendToParams;

static inline BOOL IsAligned(const void* buf, int len) {
    return ((u32)buf & 0x1F) == 0 && len % 32 == 0;
}

static inline BOOL IsInMEM2(const void* buf) {
    u32 addr = (u32)buf & 0x1FFFFFFF;
    return addr >= 0x10000000 && addr < 0x18000000;
}

static inline BOOL IsReachable(const void* buf) {
    BOOL result = TRUE;
    if (SOiIsBufferAddrCheck() && !IsInMEM2(buf)) {
        result = FALSE;
    }
    return result;
}

static inline BOOL IsDirect(const void* buf, int len) {
    BOOL result = FALSE;
    if (IsAligned(buf, len) && IsReachable(buf)) {
        result = TRUE;
    }
    return result;
}

// These flags emit functions in reverse source order.
int SendTo(const char* name, int s, const void* buf, int len, int flags,
                const SOSockAddr* sockTo) {
    void* data;
    SendToParams* params;
BOOL direct;
    IOSIoVector* vec;
    int result;
    s32 rmId;

    if ((result = SOiPrepare(name, &rmId)) == SO_SUCCESS) {
        if (sockTo != NULL && (sockTo->len > 8 || sockTo->len < 8)) {
            result = SO_EINVAL;
        } else if (len < 0 || (len > 0 && buf == NULL)) {
            result = SO_EINVAL;
        } else {
            direct = TRUE;

            if (len != 0 && !IsDirect(buf, len)) {
                direct = FALSE;
            }

            vec = (IOSIoVector*)SOiAlloc(0xc, 0x60);
            data = !direct ? SOiAlloc(0xe, ROUND32(len)) : (void*)buf;
            if (vec == NULL || data == NULL) {
                result = SO_ENOMEM;
            } else {
                params = (SendToParams*)((u8*)vec + 0x20);

                params->s = s;
                params->flags = flags;
                if (sockTo == NULL) {
                    params->hasAddr = FALSE;
                } else {
                    params->hasAddr = TRUE;
                    NETMemCpy(params->addr, sockTo, sockTo->len);
                }
                if (!direct) {
                    NETMemCpy(data, buf, len);
                }
                vec[0].base = data;
                vec[0].length = len;
                vec[1].base = params;
                vec[1].length = sizeof(SendToParams);
                result = IOS_Ioctlv(rmId, 0xD, 2, 0, vec);
            }
            if (!direct) {
                SOiFree(0xe, data, ROUND32(len));
            }
            SOiFree(0xc, vec, 0x60);
        }
        result = SOiConclude(name, result);
    }
    return result;
}

int RecvFrom(const char* name, int s, void* buf, int len, int flags, SOSockAddr* sockFrom) {
    s32 size;
    void* data;
BOOL direct;
    s32 rmId;
    IOSIoVector* vec;
    int result;

    if (len > 0x8000) {
        len = 0x8000;
    }

    if ((result = SOiPrepare(name, &rmId)) == SO_SUCCESS) {
        if (sockFrom != NULL && (sockFrom->len > 8 || sockFrom->len < 8)) {
            result = SO_EINVAL;
        } else if (len < 0 || (len > 0 && buf == NULL)) {
            result = SO_EINVAL;
        } else {
            direct = TRUE;

            if (len != 0 && !IsDirect(buf, len)) {
                direct = FALSE;
            }

            size = ROUND32((sockFrom == NULL ? 0 : sockFrom->len) + 0x40);
            vec = (IOSIoVector*)SOiAlloc(0xc, size);
            data = !direct ? SOiAlloc(0xd, ROUND32(len)) : buf;
            if (vec == NULL || data == NULL) {
                result = SO_ENOMEM;
            } else {
                s32* params = (s32*)((u8*)vec + 0x20);
                SOSockAddr* from = (SOSockAddr*)((u8*)params + 0x20);

                params[0] = s;
                params[1] = flags;
                vec[0].base = params;
                vec[0].length = 8;
                vec[1].base = data;
                vec[1].length = len;
                if (sockFrom == NULL) {
                    vec[2].base = NULL;
                    vec[2].length = 0;
                    result = IOS_Ioctlv(rmId, 0xC, 1, 2, vec);
                } else {
                    NETMemCpy(from, sockFrom, sockFrom->len);
                    vec[2].base = from;
                    vec[2].length = sockFrom->len;
                    result = IOS_Ioctlv(rmId, 0xC, 1, 2, vec);
                    if (result >= 0) {
                        NETMemCpy(sockFrom, from,
                                  sockFrom->len > from->len ? from->len : sockFrom->len);
                    }
                }
                if (result >= 0 && !direct) {
                    NETMemCpy(buf, data, len);
                }
            }
            if (!direct) {
                SOiFree(0xd, data, ROUND32(len));
            }
            SOiFree(0xc, vec, size);
        }
        result = SOiConclude(name, result);
    }
    return result;
}
