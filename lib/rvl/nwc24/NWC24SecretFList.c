#include "revolution/nwc24.h"
#include "revolution/nwc24/NWC24Internal.h"

#define SECRET_FRIEND_LIST_MAGIC FOURCC('W', 'c', 'F', 's')
#define SECRET_FRIEND_LIST_VERSION 2

typedef struct SecretFLHeader {
    u32 magic;           // 0x000
    u32 version;         // 0x004
    u32 maxEntries;      // 0x008
    u32 numEntries;      // 0x00C
    u32 reserved[4];     // 0x010
    s32 dwcIds[336];     // 0x020
    u16 timestamps[336]; // 0x560
} SecretFLHeader;

typedef struct SecretFriendInfo {
    NWC24UserId userId; // 0x00
    s32 dwcId;          // 0x08
    u32 appId;          // 0x0C
    u32 timestamp;      // 0x10
    u32 unk_0x14;       // 0x14
    u32 reserved[2];    // 0x18
} SecretFriendInfo;

extern NWC24Err NWC24CheckUserId(NWC24UserId userId);
extern u32 NWC24GetAppId(void);

static const char* FLFilePath = "/shared2/wc24/nwc24fls.bin";

NWC24Err NWC24AddDWCFriendInfo(const SecretFriendInfo* pInfo);
NWC24Err NWC24DeleteDWCFriendInfo(const SecretFriendInfo* pInfo);
NWC24Err NWC24SearchDWCFriendInfo(const SecretFriendInfo* pInfo, u32* pIndex) NO_INLINE;
NWC24Err NWC24AddSecretFriendInfoEx(const SecretFriendInfo* pInfo, u32* pIndex) NO_INLINE;
NWC24Err NWC24SearchFreeSpaceForSecretFriend(u32* pIndex) NO_INLINE;
NWC24Err NWC24SearchOldestSecretFriendInfo(u32* pIndex) NO_INLINE;
NWC24Err NWC24iSearchSecretFriendInfoByDWCIdEx(s32 dwcId, u32* pIndex, u32 startIdx) NO_INLINE;
NWC24Err NWC24iWriteSecretFriendInfo(const SecretFriendInfo* pInfo, u32 index, BOOL overwrite) NO_INLINE;
NWC24Err NWC24UpdateSecretFriendInfo(const SecretFriendInfo* pInfo, u32 index) NO_INLINE;
NWC24Err NWC24DeleteSecretFriendInfo(u32 index) NO_INLINE;
NWC24Err NWC24iReadSecretFriendInfoRaw(void* pInfo, u32 index) NO_INLINE;
static NWC24Err GetCachedSecretFLHeader(NWC24iSecretFLHeader** ppHeader) NO_INLINE;

static NWC24Err ReadSecretFriendInfo(void* pInfo, u32 index) {
    NWC24Err result = NWC24iReadSecretFriendInfoRaw(pInfo, index);
    if (result != NWC24_OK) {
        return result;
    }
    return NWC24_OK;
}

NWC24Err NWC24AddDWCFriendInfo(const SecretFriendInfo* pInfo) {
    NWC24Err result = NWC24CheckUserId(pInfo->userId);
    if (result != NWC24_OK && result != NWC24_ERR_ID_GENERATED) {
        return result;
    }

    if (pInfo->appId != 0) {
        if ((pInfo->appId & ~0xFF) != (NWC24GetAppId() & ~0xFF)) {
            return NWC24_ERR_INVALID_VALUE;
        }
    }

    return NWC24AddSecretFriendInfoEx(pInfo, NULL);
}

NWC24Err NWC24DeleteDWCFriendInfo(const SecretFriendInfo* pInfo) {
    u32 index;
    NWC24Err result;

    if ((pInfo->appId & ~0xFF) != (NWC24GetAppId() & ~0xFF)) {
        return NWC24_ERR_PROTECTED;
    }

    result = NWC24SearchDWCFriendInfo(pInfo, &index);
    if (result == NWC24_OK) {
        result = NWC24DeleteSecretFriendInfo(index);
    }

    return result;
}

NWC24Err NWC24SearchDWCFriendInfo(const SecretFriendInfo* pInfo, u32* pIndex) {
    u32 startIdx;
    SecretFriendInfo* pWork;
    u32 foundIdx;
    NWC24Err result;

    if (!NWC24IsMsgLibOpened() && !NWC24IsMsgLibOpenedByTool()) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }

    pWork = (SecretFriendInfo*)((u8*)NWC24WorkP + 0x400);
    startIdx = 0;

    do {
        result = NWC24iSearchSecretFriendInfoByDWCIdEx(pInfo->dwcId, &foundIdx, startIdx);
        if (result == NWC24_OK) {
            result = ReadSecretFriendInfo(pWork, foundIdx);
            if (result != NWC24_OK) {
                return result;
            }

            if ((pWork->appId & ~0xFF) != (pInfo->appId & ~0xFF)) {
                startIdx = foundIdx + 1;
            } else if (pWork->userId != pInfo->userId) {
                startIdx = foundIdx + 1;
            } else {
                *pIndex = foundIdx;
                return NWC24_OK;
            }
        }
    } while (result == NWC24_OK);

    return result;
}

NWC24Err NWC24AddSecretFriendInfoEx(const SecretFriendInfo* pInfo, u32* pIndex) {
    u32 index;
    NWC24Err result;
    SecretFriendInfo* pWork;

    if (!NWC24IsMsgLibOpened() && !NWC24IsMsgLibOpenedByTool()) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }

    if (((u32)pInfo & 0x1F) != 0) {
        return NWC24_ERR_ALIGNMENT;
    }

    pWork = (SecretFriendInfo*)NWC24WorkP;
    result = NWC24iSearchSecretFriendInfoByDWCIdEx(pInfo->dwcId, &index, 0);
    while (result == NWC24_OK) {
        NWC24Err read = ReadSecretFriendInfo(pWork, index);
        if (read != NWC24_OK) {
            return read;
        }

        if ((pWork->appId & ~0xFF) != (NWC24GetAppId() & ~0xFF)) {
            result = NWC24iSearchSecretFriendInfoByDWCIdEx(pInfo->dwcId, &index, index + 1);
            continue;
        }

        if (pWork->userId != pInfo->userId) {
            return NWC24_ERR_FORMAT;
        }

        result = NWC24UpdateSecretFriendInfo(pWork, index);
        if (pIndex != NULL) {
            *pIndex = index;
        }
        return result;
    }

    if (result != NWC24_OK && result != NWC24_ERR_NOT_FOUND) {
        return result;
    }

    result = NWC24SearchFreeSpaceForSecretFriend(&index);
    if (result == NWC24_OK) {
        result = NWC24iWriteSecretFriendInfo(pInfo, index, FALSE);
        if (pIndex != NULL) {
            *pIndex = index;
        }
        return result;
    }

    result = NWC24SearchOldestSecretFriendInfo(&index);
    if (result != NWC24_OK) {
        return result;
    }

    result = NWC24iWriteSecretFriendInfo(pInfo, index, TRUE);
    if (result != NWC24_OK) {
        return result;
    }

    if (pIndex != NULL) {
        *pIndex = index;
    }

    return result;
}

NWC24Err NWC24SearchFreeSpaceForSecretFriend(u32* pIndex) {
    SecretFLHeader* pHeader;
    NWC24Err result;
    u32 i;

    if (!NWC24IsMsgLibOpened() && !NWC24IsMsgLibOpenedByTool()) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }

    result = GetCachedSecretFLHeader((NWC24iSecretFLHeader**)&pHeader);
    if (result != NWC24_OK) {
        return result;
    }

    if (pHeader->numEntries == pHeader->maxEntries) {
        return NWC24_ERR_NOT_FOUND;
    }

    for (i = 0; i < pHeader->maxEntries; i++) {
        if (pHeader->dwcIds[i] == 0) {
            *pIndex = i;
            return NWC24_OK;
        }
    }

    return NWC24_ERR_NOT_FOUND;
}

NWC24Err NWC24SearchOldestSecretFriendInfo(u32* pIndex) {
    SecretFLHeader* pHeader;
    NWC24Err result;
    u32 i;
    u32 oldestTime;
    u32 oldestIdx;

    if (!NWC24IsMsgLibOpened() && !NWC24IsMsgLibOpenedByTool()) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }

    result = GetCachedSecretFLHeader((NWC24iSecretFLHeader**)&pHeader);
    if (result != NWC24_OK) {
        return result;
    }

    if (pHeader->maxEntries == 0) {
        *pIndex = 0;
        return NWC24_ERR_NULL;
    }

    oldestIdx = 0;
    oldestTime = 0xFFFF;
    for (i = 0; i < pHeader->maxEntries; i++) {
        if (pHeader->timestamps[i] < oldestTime) {
            oldestTime = pHeader->timestamps[i];
            oldestIdx = i;
        }
    }

    *pIndex = oldestIdx;
    return NWC24_OK;
}

NWC24Err NWC24iSearchSecretFriendInfoByDWCIdEx(s32 dwcId, u32* pIndex, u32 startIdx) {
    SecretFLHeader* pHeader;
    NWC24Err result;
    u32 i;

    if (!NWC24IsMsgLibOpened() && !NWC24IsMsgLibOpenedByTool()) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }

    if (dwcId == 0) {
        return NWC24_ERR_INVALID_VALUE;
    }

    result = GetCachedSecretFLHeader((NWC24iSecretFLHeader**)&pHeader);
    if (result != NWC24_OK) {
        return result;
    }

    for (i = startIdx; i < pHeader->maxEntries; i++) {
        if (dwcId == pHeader->dwcIds[i]) {
            *pIndex = i;
            return NWC24_OK;
        }
    }

    return NWC24_ERR_NOT_FOUND;
}

NWC24Err NWC24iWriteSecretFriendInfo(const SecretFriendInfo* pInfo, u32 index, BOOL overwrite) {
    SecretFLHeader* pHeader;
    s64 uTime;
    NWC24File file;
    NWC24Err result;
    NWC24Err writeErr;
    NWC24Err closeErr;
    SecretFriendInfo* pWork;
    u32 incCount = 1;

    if (!NWC24IsMsgLibOpened() && !NWC24IsMsgLibOpenedByTool()) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }

    if (((u32)pInfo & 0x1F) != 0) {
        return NWC24_ERR_ALIGNMENT;
    }

    result = GetCachedSecretFLHeader((NWC24iSecretFLHeader**)&pHeader);
    if (result != NWC24_OK) {
        return result;
    }

    if (index >= pHeader->maxEntries) {
        return NWC24_ERR_INVALID_VALUE;
    }

    if (pHeader->dwcIds[index] != 0) {
        if (!overwrite) {
            return NWC24_ERR_FULL;
        }
        incCount = 0;
    }

    pWork = (SecretFriendInfo*)((u8*)NWC24WorkP + 0x400);
    Mail_memset(pWork, 0, sizeof(SecretFriendInfo));
    *pWork = *pInfo;

    pWork->timestamp = (NWC24iGetUniversalTime(&uTime) == NWC24_OK) ? (u32)uTime : 0x10000;

    if ((pWork->appId & ~0xFF) != (NWC24GetAppId() & ~0xFF)) {
        pWork->appId = NWC24GetAppId();
    }

    pWork->unk_0x14 = 0;

    result = NWC24FOpen(&file, FLFilePath, NWC24_OPEN_NAND_RW);
    if (result != NWC24_OK) {
        return result;
    }

    NWC24FSeek(&file, index * 0x20 + 0x800, NWC24_SEEK_BEG);
    pHeader->dwcIds[index] = pWork->dwcId;
    pHeader->timestamps[index] = (u16)(pWork->timestamp >> 16);

    writeErr = NWC24FWrite(pWork, sizeof(SecretFriendInfo), &file);
    if (writeErr == NWC24_OK) {
        pHeader->numEntries += incCount;
        NWC24FSeek(&file, 0, NWC24_SEEK_BEG);
        writeErr = NWC24FWrite(pHeader, sizeof(NWC24iSecretFLHeader), &file);
    }

    closeErr = NWC24FClose(&file);
    if (writeErr != NWC24_OK) {
        return writeErr;
    }
    return closeErr;
}

NWC24Err NWC24UpdateSecretFriendInfo(const SecretFriendInfo* pInfo, u32 index) {
    SecretFLHeader* pHeader;
    s64 uTime;
    NWC24File file;
    NWC24Err result;
    NWC24Err closeErr;
    SecretFriendInfo* pWork;

    if (!NWC24IsMsgLibOpened() && !NWC24IsMsgLibOpenedByTool()) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }

    if (((u32)pInfo & 0x1F) != 0) {
        return NWC24_ERR_ALIGNMENT;
    }

    result = GetCachedSecretFLHeader((NWC24iSecretFLHeader**)&pHeader);
    if (result != NWC24_OK) {
        return result;
    }

    if (index >= pHeader->maxEntries) {
        return NWC24_ERR_INVALID_VALUE;
    }

    if (pHeader->dwcIds[index] == 0) {
        return NWC24_ERR_NULL;
    }

    pWork = (SecretFriendInfo*)((u8*)NWC24WorkP + 0x400);
    Mail_memset(pWork, 0, sizeof(SecretFriendInfo));
    *pWork = *pInfo;

    pWork->timestamp = (NWC24iGetUniversalTime(&uTime) == NWC24_OK) ? (u32)uTime : 0x10000;

    result = NWC24FOpen(&file, FLFilePath, NWC24_OPEN_NAND_RW);
    if (result != NWC24_OK) {
        return result;
    }

    NWC24FSeek(&file, index * 0x20 + 0x800, NWC24_SEEK_BEG);
    pHeader->dwcIds[index] = pWork->dwcId;
    pHeader->timestamps[index] = (u16)(pWork->timestamp >> 16);

    result = NWC24FWrite(pWork, sizeof(SecretFriendInfo), &file);
    if (result == NWC24_OK) {
        NWC24FSeek(&file, 0, NWC24_SEEK_BEG);
        result = NWC24FWrite(pHeader, sizeof(NWC24iSecretFLHeader), &file);
    }

    closeErr = NWC24FClose(&file);
    if (result != NWC24_OK) {
        return result;
    }
    return closeErr;
}

NWC24Err NWC24DeleteSecretFriendInfo(u32 index) {
    SecretFLHeader* pHeader;
    NWC24File file;
    NWC24Err result;
    NWC24Err writeErr;
    NWC24Err closeErr;
    SecretFriendInfo* pWork;

    if (!NWC24IsMsgLibOpened() && !NWC24IsMsgLibOpenedByTool()) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }

    result = GetCachedSecretFLHeader((NWC24iSecretFLHeader**)&pHeader);
    if (result != NWC24_OK) {
        return result;
    }

    if (index >= pHeader->maxEntries) {
        return NWC24_ERR_INVALID_VALUE;
    }

    if (pHeader->dwcIds[index] == 0) {
        return NWC24_ERR_NULL;
    }

    pWork = (SecretFriendInfo*)((u8*)NWC24WorkP + 0x400);
    Mail_memset(pWork, 0, sizeof(SecretFriendInfo));

    result = NWC24FOpen(&file, FLFilePath, NWC24_OPEN_NAND_RW);
    if (result != NWC24_OK) {
        return result;
    }

    NWC24FSeek(&file, index * 0x20 + 0x800, NWC24_SEEK_BEG);
    writeErr = NWC24FWrite(pWork, sizeof(SecretFriendInfo), &file);
    if (writeErr == NWC24_OK) {
        pHeader->dwcIds[index] = 0;
        pHeader->timestamps[index] = 0;
        pHeader->numEntries--;
        NWC24FSeek(&file, 0, NWC24_SEEK_BEG);
        writeErr = NWC24FWrite(pHeader, sizeof(NWC24iSecretFLHeader), &file);
    }

    closeErr = NWC24FClose(&file);
    if (writeErr != NWC24_OK) {
        return writeErr;
    }
    return closeErr;
}

NWC24Err NWC24iOpenSecretFriendList(void) {
    NWC24iSecretFLHeader* pHeader = (NWC24iSecretFLHeader*)NWC24WorkP->secretFlHeader;

    Mail_memset(pHeader, 0, sizeof(NWC24iSecretFLHeader));
    return GetCachedSecretFLHeader(&pHeader);
}

NWC24Err NWC24iReadSecretFriendInfoRaw(void* pInfo, u32 index) {
    NWC24File file;
    NWC24Err result;
    NWC24Err read;
    NWC24Err close;
    NWC24iSecretFLHeader* pHeader;

    if (!NWC24IsMsgLibOpened() && !NWC24IsMsgLibOpenedByTool()) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }

    if (((u32)pInfo & 0x1F) != 0) {
        return NWC24_ERR_ALIGNMENT;
    }

    result = GetCachedSecretFLHeader(&pHeader);
    if (result != NWC24_OK) {
        return result;
    }

    if (index >= *(u32*)(&pHeader->UNK_0x8[0])) {
        return NWC24_ERR_INVALID_VALUE;
    }

    if (((u32*)(&pHeader->UNK_0x8[0x18]))[index] == 0) {
        return NWC24_ERR_NULL;
    }

    result = NWC24FOpen(&file, FLFilePath, NWC24_OPEN_NAND_RBUFF);
    if (result != NWC24_OK) {
        return result;
    }

    NWC24FSeek(&file, index * 0x20 + 0x800, NWC24_SEEK_BEG);
    read = NWC24FRead(pInfo, 0x20, &file);
    close = NWC24FClose(&file);

    if (read != NWC24_OK) {
        result = read;
    } else {
        result = close;
    }

    if (result != NWC24_OK) {
        return result;
    }

    return NWC24_OK;
}

static NWC24Err GetCachedSecretFLHeader(NWC24iSecretFLHeader** ppHeader) {
    NWC24File file;
    NWC24Err result;
    NWC24Err read;
    NWC24Err close;

    *ppHeader = (NWC24iSecretFLHeader*)NWC24WorkP->secretFlHeader;

    if ((*ppHeader)->magic != SECRET_FRIEND_LIST_MAGIC) {
        result = NWC24FOpen(&file, FLFilePath, NWC24_OPEN_NAND_R);
        if (result != NWC24_OK) {
            return result;
        }

        NWC24FSeek(&file, 0, NWC24_SEEK_BEG);
        read = NWC24FRead(*ppHeader, sizeof(NWC24iSecretFLHeader), &file);
        close = NWC24FClose(&file);

        if (read != NWC24_OK) {
            result = read;
        } else {
            result = close;
        }

        if (result != NWC24_OK) {
            return result;
        }

        if ((*ppHeader)->magic != SECRET_FRIEND_LIST_MAGIC) {
            return NWC24_ERR_BROKEN;
        }

        if ((*ppHeader)->version != SECRET_FRIEND_LIST_VERSION) {
            return NWC24_ERR_VER_MISMATCH;
        }
    }

    return NWC24_OK;
}
