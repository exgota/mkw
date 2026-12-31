// Interface option lookup from the SDK's SOBasic.c, written from the retail code.
#include "so.h"

#include <rvl/ipc/ipcclt.h>

typedef struct {
    void* base;
    u32 length;
} IOSIoVector;

extern s32 IOS_Ioctlv(s32 fd, s32 command, u32 inCount, u32 outCount, IOSIoVector* vectors);
extern void* NETMemCpy(void* dst, const void* src, s32 len);

#define ROUND32(x) (((x) + 0x1F) & ~0x1F)

int SOGetInterfaceOpt(IPInterface* interface, int level, int optname, void* optval, int* optlen) {
    s32 size;
    int result;
    s32 rmId;
    int isTemp;
    void* buf;

    (void)interface;

    if ((result = SOiPrepareTempRm(NULL, &rmId, &isTemp)) == SO_SUCCESS) {
        if (optname == SO_CONFIG_FILTER_INPUT || optname == SO_CONFIG_FILTER_OUTPUT) {
            result = SO_EINVAL;
        } else {
            size = ROUND32(0x60 + ((optlen == NULL || *optlen < 0) ? 0 : *optlen));
            buf = SOiAlloc(0xc, size);
            if (buf == NULL) {
                result = SO_ENOMEM;
            } else {
                IOSIoVector* vec = (IOSIoVector*)buf;
                s32* inBuf = (s32*)((u8*)buf + 0x20);
                s32* outLen = (s32*)((u8*)inBuf + 0x20);
                void* outVal = (u8*)outLen + 0x20;

                inBuf[0] = level;
                inBuf[1] = optname;
                *outLen = (optlen == NULL || *optlen < 0) ? 0 : *optlen;

                vec[0].base = inBuf;
                vec[0].length = 8;
                vec[1].base = outVal;
                vec[1].length = (optlen == NULL || *optlen < 0) ? 0 : *optlen;
                vec[2].base = outLen;
                vec[2].length = 4;

                result = IOS_Ioctlv(rmId, 0x1c, 1, 2, vec);
                if (result >= 0 && optlen != NULL) {
                    if (*optlen >= *outLen) {
                        if (optval != NULL) {
                            NETMemCpy(optval, outVal, *outLen);
                        }
                        *optlen = *outLen;
                    } else {
                        *optlen = *outLen;
                        result = SO_EINVAL;
                    }
                }
                SOiFree(0xc, buf, size);
            }
        }
        result = SOiConcludeTempRm(NULL, result, isTemp);
    }
    return result;
}
