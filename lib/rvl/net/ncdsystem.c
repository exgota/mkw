#include "revolution/ipc.h"
#include "revolution/ipc/ipcclt.h"
#include "revolution/os.h"
#include "revolution/types.h"

extern void* memcpy(void* dst, const void* src, unsigned long n);
extern void* memset(void* dst, int val, unsigned long n);
extern void OSRegisterVersion(const char* version);
extern void* IPCGetBufferLo(void);
extern void* IPCGetBufferHi(void);
extern void IPCSetBufferLo(void* lo);

typedef struct NCDIfConfig {
    u8 type;
    u8 linkTimeout;
    u8 netif[0x15C];
} NCDIfConfig;

typedef struct NCDIpConfig {
    s32 useDhcp;
    s32 useProxy;
    u8 ip[0x14];
    u8 adjust[0x0C];
    u8 proxy[0x79C];
} NCDIpConfig;

typedef struct NCDProfile {
    u8 flags;
    u8 pad[3];
    u8 ip[0x14];
    u8 adjust[0x0C];
    u8 proxy[0x79C];
    union {
        u8 wired[4];
        struct {
            u8 pad0[2];
            u8 mode;
            u8 pad1[0x159];
        } wireless;
    } netif;
} NCDProfile;

typedef struct NCDConfig {
    u8 header[6];
    u8 linkTimeout;
    u8 pad7;
    NCDProfile profiles[3];
} NCDConfig;

const char* lbl_80385CE0 =
    "<< RVL_SDK - NCD \trelease build: Dec 10 2007 10:02:22 (0x4199_60831) >>";

union {
    OSMutex mutex;
    u32 raw[8];
} lbl_803560A0 ATTRIBUTE_ALIGN(32);
s32 lbl_803560C0[8] ATTRIBUTE_ALIGN(32);
IOSIoVector s_vec[4] ATTRIBUTE_ALIGN(32);

NCDConfig* lbl_80386C8C;
u32 lbl_80386C88;

s32 ExecConfigCommand(const char* funcName, void* config, s32 cmd);
void LockRight(void);

s32 NCDGetCurrentIfConfig(NCDIfConfig* ifConfig) {
    s32 ret = 0;

    (void)&lbl_803560A0.mutex;
    if (ifConfig == NULL) {
        return -3;
    }

    LockRight();
    ret = ExecConfigCommand("NCDGetCurrentIfConfig", NULL, 3);
    if (ret == 0) {
        NCDConfig* cfg = lbl_80386C8C;
        s32 idx = lbl_803560C0[1];

        if (idx < 0 || idx >= 3) {
            ret = -7;
        } else {
            NCDProfile* prof = &cfg->profiles[idx];
            if (prof->flags & 1) {
                ifConfig->type = 2;
                memcpy(ifConfig->netif, prof->netif.wired, 4);
            } else {
                ifConfig->type = 1;
                memcpy(ifConfig->netif, &prof->netif.wireless, 0x15C);
            }
            ifConfig->linkTimeout = cfg->linkTimeout;
        }
    }

    OSUnlockMutex(&lbl_803560A0.mutex);
    return ret;
}

s32 NCDGetCurrentIpConfig(NCDIpConfig* ipConfig) {
    s32 ret = 0;

    if (ipConfig == NULL) {
        return -3;
    }

    LockRight();
    ret = ExecConfigCommand("NCDGetCurrentIpConfig", NULL, 3);
    if (ret == 0) {
        NCDConfig* cfg = lbl_80386C8C;
        s32 idx = lbl_803560C0[1];

        if (idx < 0 || idx >= 3) {
            ret = -7;
        } else {
            memcpy(ipConfig->adjust, cfg->profiles[idx].adjust, 0x0C);
            if (cfg->profiles[idx].flags & 6) {
                ipConfig->useDhcp = 1;
                memcpy(ipConfig->ip, cfg->profiles[idx].ip, 0x14);
            } else {
                ipConfig->useDhcp = 0;
                memcpy(ipConfig->ip, cfg->profiles[idx].ip, 0x14);
            }
            if (cfg->profiles[idx].flags & 0x10) {
                ipConfig->useProxy = 1;
                memcpy(ipConfig->proxy, cfg->profiles[idx].proxy, 0x79C);
            } else {
                ipConfig->useProxy = 0;
                memset(ipConfig->proxy, 0, 0x79C);
            }
        }
    }

    OSUnlockMutex(&lbl_803560A0.mutex);
    return ret;
}

s32 NCDGetLinkStatus(void) {
    s32 ret = 0;
    IOSFd fd;

    if (!OSGetCurrentThread()) {
        return -5;
    }

    LockRight();
    fd = IOS_Open("/dev/net/ncd/manage", 0);
    if (fd < 0) {
        if (fd == -6) {
            ret = -8;
        } else {
            ret = -2;
        }
    } else {
        s_vec[0].base = (u8*)lbl_803560C0;
        s_vec[0].length = 0x20;
        if (IOS_Ioctlv(fd, 7, 0, 1, s_vec) < 0) {
            ret = -2;
        } else {
            ret = lbl_803560C0[0];
            if (ret == 0) {
                if (lbl_803560C0[1] >= 0) {
                    ret = lbl_803560C0[1];
                } else {
                    ret = -1;
                }
            }
        }
        if (IOS_Close(fd) < 0) {
            ret = -1;
        }
    }

    OSUnlockMutex(&lbl_803560A0.mutex);
    return ret;
}

s32 NCDiGetWirelessMacAddress(u8* macAddr) {
    s32 ret = 0;
    IOSFd fd;

    if (macAddr == NULL) {
        return -3;
    }
    if (!OSGetCurrentThread()) {
        return -5;
    }

    LockRight();
    fd = IOS_Open("/dev/net/ncd/manage", 0);
    if (fd < 0) {
        if (fd == -6) {
            ret = -8;
        } else {
            ret = -2;
        }
    } else {
        s_vec[0].base = (u8*)lbl_803560C0;
        s_vec[0].length = 0x20;
        s_vec[1].base = (u8*)lbl_80386C8C;
        s_vec[1].length = 6;
        if (IOS_Ioctlv(fd, 8, 0, 2, s_vec) < 0) {
            ret = -2;
        } else {
            ret = lbl_803560C0[0];
            if (ret == 0) {
                memcpy(macAddr, lbl_80386C8C, 6);
            }
        }
        if (IOS_Close(fd) < 0) {
            ret = -1;
        }
    }

    OSUnlockMutex(&lbl_803560A0.mutex);
    return ret;
}

s32 NCDiGetEnabledConfigList(u32* wiredList, u32* wirelessList, u32* aoosList) {
    s32 ret;
    u32 wired = 0;
    u32 wireless = 0;
    u32 aoos = 0;

    LockRight();
    ret = ExecConfigCommand("NCDiGetEnabledConfigList", NULL, 3);
    if (ret == 0) {
        u8 flags;
        s32 i;
        for (i = 0; i < 3; i++) {
            NCDProfile* prof = &lbl_80386C8C->profiles[i];
            flags = prof->flags;
            if (flags & 0x80) {
                if (flags & 1) {
                    wired |= (1 << i);
                } else {
                    if (prof->netif.wireless.mode != 1) {
                        wireless |= (1 << i);
                    }
                    if (prof->netif.wireless.mode == 1) {
                        aoos |= (1 << i);
                    }
                }
            }
        }
    }

    OSUnlockMutex(&lbl_803560A0.mutex);
    if (wiredList) {
        *wiredList = wired;
    }
    if (wirelessList) {
        *wirelessList = wireless;
    }
    if (aoosList) {
        *aoosList = aoos;
    }
    return ret;
}

s32 ExecConfigCommand(const char* funcName, void* config, s32 cmd) {
    s32 ret = 0;
    IOSFd fd;
    (void)funcName;

    if (!OSGetCurrentThread()) {
        return -5;
    }

    LockRight();
    fd = IOS_Open("/dev/net/ncd/manage", 0);
    if (fd < 0) {
        if (fd == -6) {
            ret = -8;
        } else {
            ret = -2;
        }
    } else {
        s_vec[0].base = (u8*)lbl_80386C8C;
        s_vec[0].length = sizeof(NCDConfig);
        s_vec[1].base = (u8*)lbl_803560C0;
        s_vec[1].length = 0x20;
        switch (cmd) {
        case 3:
        case 5:
            if (IOS_Ioctlv(fd, cmd, 0, 2, s_vec) < 0) {
                ret = -2;
            } else {
                ret = lbl_803560C0[0];
                if (ret == 0 && config != NULL) {
                    memcpy(config, lbl_80386C8C, sizeof(NCDConfig));
                }
            }
            break;
        case 4:
        case 6:
            if (config != NULL) {
                memcpy(lbl_80386C8C, config, sizeof(NCDConfig));
            }
            if (IOS_Ioctlv(fd, cmd, 1, 1, s_vec) < 0) {
                ret = -2;
            } else {
                ret = lbl_803560C0[0];
            }
            break;
        }
        if (IOS_Close(fd) < 0) {
            ret = -1;
        }
    }

    OSUnlockMutex(&lbl_803560A0.mutex);
    return ret;
}

void LockRight(void) {
    BOOL enabled = OSDisableInterrupts();
    if (!(lbl_80386C88 & 1)) {
        u8* buf;
        OSRegisterVersion(lbl_80385CE0);
        OSInitMutex(&lbl_803560A0.mutex);
        buf = (u8*)(((u32)IPCGetBufferLo() + 0x1F) & ~0x1F);
        if ((u32)((u8*)IPCGetBufferHi() - buf) < 0x1B60) {
            OSPanic("ncdsystem.c", 0x5B1,
                    "Could not reserve heap for NCD library from IPC arena");
        }
        IPCSetBufferLo(buf + 0x1B60);
        lbl_80386C8C = (NCDConfig*)buf;
        memset(lbl_80386C8C, 0, 0x1B60);
        memset(lbl_803560C0, 0, 0x20);
        memset(s_vec, 0, 0x20);
        lbl_80386C88 |= 1;
    }
    OSRestoreInterrupts(enabled);
    OSLockMutex(&lbl_803560A0.mutex);
}
