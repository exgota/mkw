#include "so.h"

#include <rvl/ipc/ipcclt.h>

extern void OSRegisterVersion(const char* version);
extern void* NETMemCpy(void* dst, const void* src, s32 len);

const char* __SOCKET_VERSION = "<< RVL_SDK - SOCKET \trelease build: Dec 10 "
                               "2007 10:02:35 (0x4199_60831) >>";

char lbl_802A2544[] = "%d.%d.%d.%d";

static int SO_Initialized = 0;

typedef struct NETSoBind {
    int s;
    int hasAddr;
    u8 addr[0x1C];
} NETSoBind;

int SOSocket2(int pf, int type, int protocol) {
    int result;
    s32 rmId;

    if ((result = SOiPrepare(0, &rmId)) == SO_SUCCESS) {
        if (pf == SO_PF_INET6) {
            result = SO_EAFNOSUPPORT;
        } else {
            NETSoSocket* soc = (NETSoSocket*)SOiAlloc(0xc, 0x20);
            if (soc == NULL) {
                result = SO_ENOMEM;
            } else {
                soc->af = pf;
                soc->type = type;
                soc->protocol = protocol;
                result = (int)IOS_Ioctl(rmId, NET_SO_SOCKET, (void*)soc, sizeof(NETSoSocket), NULL, 0);
                SOiFree(0xc, soc, 0x20);
            }
        }
        result = SOiConclude(0, result);
    }
    return result;
}

int SOSocket(int pf, int type, int protocol) {
    NETSoSocket* soc;
    int result;
    s32 rmId;

    if (!SO_Initialized) {
        OSRegisterVersion(__SOCKET_VERSION);
        SO_Initialized = 1;
    }

    if ((result = SOiPrepare(0, &rmId)) == SO_SUCCESS) {
        if (pf == SO_PF_INET6) {
            result = SO_EAFNOSUPPORT;
        } else {
            soc = (NETSoSocket*)SOiAlloc(0xc, 0x20);
            if (soc == NULL) {
                result = SO_ENOMEM;
            } else {
                soc->af = pf;
                soc->type = type;
                soc->protocol = protocol;
                result = (int)IOS_Ioctl(rmId, NET_SO_SOCKET, (void*)soc, sizeof(NETSoSocket), NULL, 0);
                SOiFree(0xc, soc, 0x20);
            }
        }
        result = SOiConclude(0, result);
    }
    return result;
}

int SOClose(int s) {
    int result;
    s32 rmId;

    if ((result = SOiPrepare(0, &rmId)) == SO_SUCCESS) {
        int* p = (int*)SOiAlloc(0xc, 0x20);
        if (p == NULL) {
            result = SO_ENOMEM;
        } else {
            *p = s;
            result = (int)IOS_Ioctl(rmId, 3, p, sizeof(int), NULL, 0);
            SOiFree(0xc, p, 0x20);
        }
        result = SOiConclude(0, result);
    }
    return result;
}

int SOBind(int s, const void* sockAddr) {
    int result;
    s32 rmId;

    if ((result = SOiPrepare(0, &rmId)) == SO_SUCCESS) {
        if (sockAddr == NULL || ((const SOSockAddr*)sockAddr)->len > 8 || ((const SOSockAddr*)sockAddr)->len < 8) {
            result = SO_EINVAL;
        } else {
            NETSoBind* p = (NETSoBind*)SOiAlloc(0xc, 0x40);
            if (p == NULL) {
                result = SO_ENOMEM;
            } else {
                p->s = s;
                p->hasAddr = 1;
                NETMemCpy(p->addr, sockAddr, ((const SOSockAddr*)sockAddr)->len);
                result = (int)IOS_Ioctl(rmId, 2, p, sizeof(NETSoBind), NULL, 0);
                SOiFree(0xc, p, 0x40);
            }
        }
        result = SOiConclude(0, result);
    }
    return result;
}

int SOConnect(int s, const void* sockAddr) {
    int result;
    s32 rmId;

    if ((result = SOiPrepare(0, &rmId)) == SO_SUCCESS) {
        if (sockAddr == NULL || ((const SOSockAddr*)sockAddr)->len > 8 || ((const SOSockAddr*)sockAddr)->len < 8) {
            result = SO_EINVAL;
        } else {
            NETSoBind* p = (NETSoBind*)SOiAlloc(0xc, 0x40);
            if (p == NULL) {
                result = SO_ENOMEM;
            } else {
                p->s = s;
                p->hasAddr = 1;
                NETMemCpy(p->addr, sockAddr, ((const SOSockAddr*)sockAddr)->len);
                result = (int)IOS_Ioctl(rmId, 4, p, sizeof(NETSoBind), NULL, 0);
                SOiFree(0xc, p, 0x40);
            }
        }
        result = SOiConclude(0, result);
    }
    return result;
}
