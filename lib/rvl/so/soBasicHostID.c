// SOGetHostID and SOGetHostByName from the SDK's SOBasic.c, written from the retail code.
#include "so.h"

#include <rvl/ipc/ipcclt.h>
#include <string.h>

long SOGetHostID(void) {
    int result;
    long id = 0;
    s32 rmId;

    if ((result = SOiPrepare(0, &rmId)) == SO_SUCCESS) {
        id = IOS_Ioctl(rmId, 0x10, NULL, 0, NULL, 0);
        SOiConclude(0, result);
    }
    return id;
}

static inline void SOiFixupHostEnt(SOHostEnt* hostEnt) {
    s32 diff = (s32)((char*)hostEnt + 0x10) - (s32)hostEnt->name;
    u8** addrList;
    for (addrList = (u8**)((char*)hostEnt + 0x340); *addrList != NULL; addrList++) {
        *(u32*)addrList += diff;
    }
    hostEnt->aliases = (char**)((s32)hostEnt->aliases + diff);
    hostEnt->name = (char*)((s32)hostEnt->name + diff);
    hostEnt->addrList = (u8**)((s32)hostEnt->addrList + diff);
}

SOHostEnt* SOGetHostByName(const char* name) {
    s32 rmId;
    SOHostEnt* ret = NULL;
    char* nameBuf;
    SOHostEnt* hostEnt;
    int result;
    s32 bufSize;

    if (SOiPrepare(0, &rmId) == SO_SUCCESS) {
        if (name == NULL) {
            result = SO_EINVAL;
        } else {
            s32 nameLen = strlen(name);
            bufSize = (nameLen + 1 + 0x1f) & ~0x1f;
            nameBuf = (char*)SOiAlloc(0xc, bufSize);
            hostEnt = (SOHostEnt*)SOiGetSysWork()->_unk10;
            if (nameBuf == NULL) {
                result = SO_ENOMEM;
            } else {
                strcpy(nameBuf, name);
                result = IOS_Ioctl(rmId, 0x11, nameBuf, nameLen + 1, hostEnt, 0x460);
                if (result >= 0) {
                    SOiFixupHostEnt(hostEnt);
                    ret = hostEnt;
                }
                SOiFree(0xc, nameBuf, bufSize);
            }
        }
        SOiConclude(0, result);
    }
    return ret;
}
