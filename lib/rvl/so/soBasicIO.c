// Socket calls that follow SOGetSockName in the SDK's SOBasic.c, written from the retail code.
#include "so.h"

#include <MSL_xeno/include/stl/stdarg.h>
#include <rvl/ipc/ipcclt.h>
#include <rvl/os/osThread.h>
#include <string.h>

extern void* NETMemCpy(void* dst, const void* src, s32 len);
extern int sprintf(char* dst, const char* format, ...);
extern int RecvFrom(const char* name, int s, void* buf, int len, int flags, void* sockFrom);
extern int SendTo(const char* name, int s, const void* buf, int len, int flags, const void* sockTo);

extern char lbl_802A2544[];

char lbl_80357238[0x28];

int SORecvFrom(int s, void* buf, int len, int flags, void* sockFrom) {
    return RecvFrom(0, s, buf, len, flags, sockFrom);
}

int SORecv(int s, void* buf, int len, int flags) {
    return RecvFrom(0, s, buf, len, flags, NULL);
}

int SOSendTo(int s, const void* buf, int len, int flags, const void* sockTo) {
    return SendTo(0, s, buf, len, flags, sockTo);
}

int SOSend(int s, const void* buf, int len, int flags) {
    return SendTo(0, s, buf, len, flags, NULL);
}

int SOFcntl(int s, int cmd, ...) {
    int result;
    int arg;
    s32 rmId;
    va_list args;

    va_start(args, cmd);
    arg = va_arg(args, int);
    va_end(args);

    if ((result = SOiPrepare(0, &rmId)) == SO_SUCCESS) {
        int* p = (int*)SOiAlloc(0xc, 0x20);
        if (p == NULL) {
            result = SO_ENOMEM;
        } else {
            p[0] = s;
            p[1] = cmd;
            p[2] = arg;
            result = IOS_Ioctl(rmId, 5, p, 3 * sizeof(int), NULL, 0);
            SOiFree(0xc, p, 0x20);
        }
        result = SOiConclude(0, result);
    }
    return result;
}

int SOShutdown(int s, int how) {
    int result;
    s32 rmId;

    if ((result = SOiPrepare(0, &rmId)) == SO_SUCCESS) {
        int* p = (int*)SOiAlloc(0xc, 0x20);
        if (p == NULL) {
            result = SO_ENOMEM;
        } else {
            p[0] = s;
            p[1] = how;
            result = IOS_Ioctl(rmId, 0xE, p, 2 * sizeof(int), NULL, 0);
            SOiFree(0xc, p, 0x20);
        }
        result = SOiConclude(0, result);
    }
    return result;
}

int SOPoll(SOPollFD fds[], unsigned nfds, OSTime timeout) {
    s32 size;
    s32 fdsSize;
    int result;
    s32 rmId;

    if ((result = SOiPrepare(0, &rmId)) == SO_SUCCESS) {
        if (fds == NULL) {
            result = SO_EINVAL;
        } else {
            OSTime* p;

            fdsSize = nfds * sizeof(SOPollFD);
            size = (fdsSize + 0x3F) & ~0x1F;
            p = (OSTime*)SOiAlloc(0xc, size);
            if (p == NULL) {
                result = SO_ENOMEM;
            } else {
                SOPollFD* copy = (SOPollFD*)((u8*)p + 0x20);

                if (timeout <= SO_INFTIM) {
                    NETMemCpy(p, &timeout, sizeof(OSTime));
                } else {
                    *p = OSTicksToMilliseconds(timeout);
                }
                NETMemCpy(copy, fds, fdsSize);
                result = IOS_Ioctl(rmId, 0xB, p, sizeof(OSTime), copy, fdsSize);
                if (result >= 0) {
                    NETMemCpy(fds, copy, fdsSize);
                }
                SOiFree(0xc, p, size);
            }
        }
        result = SOiConclude(0, result);
    }
    return result;
}

int SOInetAtoN(const char* cp, SOInAddr* inp) {
    s32 size;
    int result;
    s32 rmId;
    int tempRm;

    if ((result = SOiPrepareTempRm(0, &rmId, &tempRm)) == SO_SUCCESS) {
        if (cp == NULL) {
            result = SO_EINVAL;
        } else {
            u8* p;

            size = (strlen(cp) + 0x40) & ~0x1F;
            p = (u8*)SOiAlloc(0xc, size);
            if (p == NULL) {
                result = SO_ENOMEM;
            } else {
                char* str = (char*)(p + 0x20);

                if (cp != NULL) {
                    strcpy(str, cp);
                }
                result = IOS_Ioctl(rmId, 0x15, str, strlen(cp), p, sizeof(SOInAddr));
                if (result >= 0 && inp != NULL) {
                    NETMemCpy(inp, p, sizeof(SOInAddr));
                }
                SOiFree(0xc, p, size);
            }
        }
        result = SOiConcludeTempRm(0, result, tempRm);
    }
    return result;
}

char* SOInetNtoA(SOInAddr in) {
    u8* bytes = (u8*)&in;

    sprintf(lbl_80357238, lbl_802A2544, bytes[0], bytes[1], bytes[2], bytes[3]);
    return lbl_80357238;
}

u32 SONtoHl(u32 netlong) {
    return netlong;
}

u16 SONtoHs(u16 netshort) {
    return netshort;
}

u32 SOHtoNl(u32 hostlong) {
    return hostlong;
}

u16 SOHtoNs(u16 hostshort) {
    return hostshort;
}
