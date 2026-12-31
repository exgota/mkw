#include <rk_types.h>

extern s32 NCDiGetEnabledConfigList(u32* wired, u32* wireless, u32* ao);
extern void OSReport(const char* fmt, ...);

static inline s32 FindLowestBit(u32 mask) {
    s32 i = 0;
    u32 bit = 1;
    for (; i < 32; i++) {
        if (mask & bit) {
            return i;
        }
        bit <<= 1;
    }
    return -1;
}

s32 NETiGetConnectionTypeFromConfigList(u32 wired, u32 wireless, u32 ao) {
    s32 ret = 99;

    if (wired != 0) {
        if (wireless == 0 && ao == 0) {
            ret = FindLowestBit(wired) + 20;
        }
    } else if (wireless != 0) {
        if (ao == 0) {
            ret = FindLowestBit(wireless) + 30;
        }
    } else if (ao != 0) {
        ret = FindLowestBit(ao) + 40;
    }

    return ret;
}

s32 GetStartupErrorCode(s32 soErr, s32 connType);

s32 NETGetStartupErrorCode(s32 soErr) {
    u32 ao;
    u32 wireless;
    u32 wired;
    s32 connType = 99;

    if (NCDiGetEnabledConfigList(&wired, &wireless, &ao) >= 0) {
        connType = NETiGetConnectionTypeFromConfigList(wired, wireless, ao);
    }

    if (connType < 0) {
        soErr = (s32)0x80000000;
        connType = 99;
    }

    return GetStartupErrorCode(soErr, connType) - connType;
}

s32 GetStartupErrorCode(s32 soErr, s32 connType) {
    if (soErr >= 0) {
        return 0;
    }

    switch (soErr) {
    case -45:
        return -50200;
    case -28:
        return -50300;
    case -62:
        return -50400;
    case -111:
        return -52700;
    case -121:
        if (connType >= 20 && connType < 30) {
            return -51400;
        }
        return -51000;
    case -112:
    case -76:
    case -48:
    case -39:
        if (connType >= 20 && connType < 30) {
            return -51400;
        }
        return -51300;
    case -102:
    case -101:
    case -100:
        return -52000;
    case (s32)0x80000000:
        return -50100;
    default:
        OSReport("Unknown SOStartup Error: %d\n", soErr);
        return -50100;
    }
}
