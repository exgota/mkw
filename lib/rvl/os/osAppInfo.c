// Source: ogws (CC0-1.0) - src/revolution/OS/OS.c, the C accessors that follow
// its assembly routines.
#include <rk_types.h>

#include <rvl/os/osError.h>

extern char __OSVersionFormat[4];
extern char __OSGameNameBuffer[5];
extern BOOL __OSInIPL;

u32 __OSGetDIConfig(void) {
    return *(volatile u32*)0xCD006024 & 0xFF;
}

void OSRegisterVersion(const char* ver) {
    OSReport(__OSVersionFormat, ver);
}

static const char* AppGameNameForSysMenu = "HAEA";

const char* OSGetAppGamename(void) {
    int i;
    const char* name = (const char*)0x80003194;

    if (__OSInIPL) {
        name = AppGameNameForSysMenu;
    } else if (name[0] < '0' || (name[0] > '9' && name[0] < 'A') ||
               name[0] > 'Z') {
        name = (const char*)0x80003180;
    }

    for (i = 0; i < 4; i++) {
        __OSGameNameBuffer[i] = name[i];
    }
    __OSGameNameBuffer[4] = '\0';

    return __OSGameNameBuffer;
}

u8 OSGetAppType(void) {
    if (__OSInIPL) {
        return 0x40;
    }

    return *(u8*)0x80003184;
}
