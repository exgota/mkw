// Address lookup and socket option calls from the SDK's SOBasic.c, written from the retail code.
#include "so.h"

#include <rvl/ipc/ipcclt.h>
#include <rvl/os/osInterrupt.h>
#include <string.h>

typedef struct {
    void* base;
    u32 length;
} IOSIoVector;

extern s32 IOS_Ioctlv(s32 fd, s32 command, u32 inCount, u32 outCount, IOSIoVector* vectors);
extern void* NETMemCpy(void* dst, const void* src, s32 len);
extern void* NETMemSet(void* dst, int value, s32 len);

#define ROUND32(x) (((x) + 0x1F) & ~0x1F)

int SOGetAddrInfo(const char* nodeName, const char* servName, const SOAddrInfo* hints,
                  SOAddrInfo** res) {
s32 size;
    s32 rmId;
    SOAddrInfo* info;
    IOSIoVector* vec;
    int result;

    if ((result = SOiPrepare(0, &rmId)) == SO_SUCCESS) {
        // The service length is taken from the node name, as in the retail code.
        s32 servLen = servName == NULL ? 0 : strlen(nodeName) + 1;
        s32 nodeLen = nodeName == NULL ? 0 : strlen(nodeName) + 1;
        size = ROUND32(ROUND32(nodeLen) + ROUND32(servLen) + 0x40);
        vec = (IOSIoVector*)SOiAlloc(0xc, size);

        if (vec == NULL) {
            result = SO_ENOMEM;
        } else {
            info = (SOAddrInfo*)SOiAlloc(0xa, 0x840);

            if (info == NULL) {
                SOiFree(0xc, vec, size);
                result = SO_ENOMEM;
            } else {
                char* node = (char*)vec + 0x20;
                char* serv = node + ROUND32(nodeName == NULL ? 0 : strlen(nodeName) + 1);
                SOAddrInfo* hint =
                    (SOAddrInfo*)(serv + ROUND32(servName == NULL ? 0 : strlen(nodeName) + 1));

                if (nodeName != NULL) {
                    strcpy(node, nodeName);
                }
                vec[0].base = nodeName != NULL ? node : NULL;
                vec[0].length = nodeName == NULL ? 0 : strlen(nodeName);
                if (servName != NULL) {
                    strcpy(serv, servName);
                }
                vec[1].base = servName != NULL ? serv : NULL;
                vec[1].length = servName == NULL ? 0 : strlen(servName);
                if (hints != NULL) {
                    NETMemCpy(hint, hints, sizeof(SOAddrInfo));
                } else {
                    NETMemSet(hint, 0, sizeof(SOAddrInfo));
                }
                if (hint->family == 0) {
                    hint->family = SO_PF_INET;
                }
                if (hint->family == SO_PF_INET6) {
                    *res = NULL;
                    result = SO_EPROTONOSUPPORT;
                    SOiFree(0xa, info, 0x840);
                } else {
                    vec[2].base = hint;
                    vec[2].length = sizeof(SOAddrInfo);
                    vec[3].base = info;
                    vec[3].length = 0x834;
                    result = IOS_Ioctlv(rmId, 0x18, 3, 1, vec);
                    if (result >= 0) {
                        u8* addr;

                        *res = info;
                        addr = (u8*)info + 0x460;
                        while (info != NULL) {
                            info->addr = addr;
                            if (info->next != NULL) {
                                info->next = (SOAddrInfo*)((u8*)info + sizeof(SOAddrInfo));
                            }
                            info = info->next;
                            addr += 0x1C;
                        }
                    } else {
                        *res = NULL;
                        SOiFree(0xa, info, 0x840);
                    }
                }
                SOiFree(0xc, vec, size);
            }
        }
        result = SOiConclude(0, result);
    }
    return result;
}

// SOFreeAddrInfo; kept under its address name because NHTTP calls it by that symbol.
void SOFreeAddrInfo_801EE324(SOAddrInfo* head) {
    BOOL enabled = OSDisableInterrupts();

    if (SOiIsInitialized() == TRUE && head != NULL) {
        SOiFree(0xa, head, 0x840);
    }
    OSRestoreInterrupts(enabled);
}

int SOSetSockOpt(int s, int level, int optname, const void* optval, int optlen) {
    int result;
    s32 rmId;

    if ((result = SOiPrepare(0, &rmId)) == SO_SUCCESS) {
        if (optlen < 0 || optlen > 0x14) {
            result = SO_EINVAL;
        } else {
            s32* p = (s32*)SOiAlloc(0xc, 0x40);

            if (p == NULL) {
                result = SO_ENOMEM;
            } else {
                p[0] = s;
                p[1] = level;
                p[2] = optname;
                p[3] = optlen;
                if (optval != NULL) {
                    NETMemCpy(&p[4], optval, optlen);
                } else {
                    NETMemSet(&p[4], 0, optlen);
                }
                result = IOS_Ioctl(rmId, 9, p, 0x24, NULL, 0);
                SOiFree(0xc, p, 0x40);
            }
        }
        result = SOiConclude(0, result);
    }
    return result;
}
