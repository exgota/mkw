#include "revolution/nwc24.h"
#include "revolution/nwc24/NWC24Internal.h"

typedef struct NWC24ScdStat {
    s32 result;
    u32 unk_0x04;
    u32 unk_0x08;
    u32 newMsgFlags;
    u32 unk_0x10;
    u32 lastErrIndex;
    u32 unk_0x18[11];
    u32 unk_0x44;
    u32 unk_0x48;
    u32 unk_0x4C[13];
    s32 errorCodes[32];
} NWC24ScdStat;

extern NWC24Err NWC24iGetSchedulerStat(void* pStat, u32 size);

s32 AnalyzeErrorCode(s32 errCode, u32 flags, s32* pWeight);
void ReadSavedErrorCode(s32* pErrorCode) NO_INLINE;

s32 FUN_801dd230(s32* pErrorCode, u32 flags) {
    NWC24ScdStat* pStat = (NWC24ScdStat*)((u8*)NWC24WorkP + 0x400);
    s32 weightSum = 0;
    NWC24Err err;
    u32 count;
    u32 i;
    s32 idx;
    s32 weight;
    s32 savedCode;

    *pErrorCode = 0;

    if (flags & 4) {
        return 0;
    }

    err = NWC24iGetSchedulerStat(pStat, sizeof(NWC24ScdStat));
    if (err == NWC24_ERR_FATAL || err == NWC24_ERR_NOMEM || err == NWC24_ERR_INTERNAL_IPC) {
        *pErrorCode = err - 109100;
        return -1;
    }

    if (err != NWC24_OK) {
        return 0;
    }

    if (flags & 1) {
        if ((pStat->unk_0x44 & 3) == 3) {
            return 0;
        }
    } else if (flags & 2) {
        if ((pStat->unk_0x48 & 0xF) == 0xF) {
            return 0;
        }
    }

    count = pStat->lastErrIndex < 32 ? pStat->lastErrIndex : 32;
    idx = (s32)(pStat->lastErrIndex + 31) % 32;

    for (i = 0; i < count; i++) {
        s32 res = AnalyzeErrorCode(pStat->errorCodes[idx], flags, &weight);
        if (res != 0) {
            weightSum += weight;
            if ((u32)weightSum >= 60) {
                *pErrorCode = pStat->errorCodes[idx];
                return res;
            }
        }

        idx--;
        if (idx < 0) {
            idx = 31;
        }
    }

    if (count == 0) {
        ReadSavedErrorCode(&savedCode);
        if (savedCode < 0) {
            s32 res = AnalyzeErrorCode(savedCode, flags, &weight);
            *pErrorCode = savedCode;
            return res;
        }
    }

    *pErrorCode = 0;
    return 0;
}

s32 AnalyzeErrorCode(s32 errCode, u32 flags, s32* pWeight) {
    s8 digits[6];
    s32 i;
    s32 absCode;

    *pWeight = 0;
    absCode = -errCode;

    for (i = 0; i < 6; i++) {
        digits[i] = absCode % 10;
        absCode /= 10;
    }

    if (digits[5] == 0 && digits[4] == 5) {
        *pWeight = 60;
        return -31;
    }

    if (digits[3] == 7) {
        if (!(flags & 2)) {
            return 0;
        }
    } else {
        if (!(flags & 1)) {
            return 0;
        }
    }

    if (digits[5] == 1 && digits[4] == 1) {
        if (digits[2] == 1) {
            return 0;
        }
        if (digits[2] == 4 && digits[1] == 0 && digits[0] == 7) {
            *pWeight = 60;
            return -31;
        }
        if (!(flags & 1)) {
            return 0;
        }
        *pWeight = 30;
        return -32;
    }

    if (digits[5] == 1 && digits[4] == 0) {
        s32 last2;

        if (!(flags & 1)) {
            return 0;
        }

        last2 = digits[1] * 10 + digits[0];
        switch (digits[2]) {
        case 0:
            if (last2 >= 70) {
                return 0;
            }
            *pWeight = 60;
            switch (last2) {
            case 0:
            case 1:
            case 2:
            case 3:
                return -1;
            case 30:
            case 31:
                return -31;
            case 32:
                return -32;
            default:
                return 0;
            }
        case 2:
            switch (-last2) {
            case -1:
                *pWeight = 60;
                return -1;
            case -11:
            case -45:
                return 0;
            case -31:
            case -33:
            case -44:
                *pWeight = 60;
                return -31;
            case -32:
                *pWeight = 20;
                return -32;
            default:
                return 0;
            }
        case 3:
            switch (last2) {
            case 1:
            case 2:
            case 3:
            case 4:
            case 9:
            case 10:
            case 11:
            case 12:
                *pWeight = 30;
                return -31;
            case 5:
            case 13:
                *pWeight = 30;
                return -32;
            case 6:
            case 7:
            case 8:
                *pWeight = 20;
                return -32;
            default:
                return 0;
            }
        case 4:
            switch (last2) {
            case 9:
            case 10:
            case 11:
            case 12:
                *pWeight = 60;
                return -32;
            default:
                *pWeight = 20;
                return -31;
            }
        default:
            break;
        }
    }

    return 0;
}

void ReadSavedErrorCode(s32* pErrorCode) {
    NWC24File file;
    s32* pWork;

    *pErrorCode = 0;
    pWork = (s32*)NWC24WorkP;

    if (NWC24FOpen(&file, "/shared2/wc24/misc.bin", NWC24_OPEN_NAND_R) < 0) {
        return;
    }

    if (NWC24FSeek(&file, 0x40, NWC24_SEEK_BEG) >= 0) {
        if (NWC24FRead(pWork, 0x20, &file) >= 0) {
            int i;
            for (i = 0; i < 2; i++) {
                *pErrorCode = pWork[i];
                if (*pErrorCode < 0) {
                    break;
                }
            }
        }
    }

    NWC24FClose(&file);
}
