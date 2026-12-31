#include "revolution/nwc24.h"
#include "revolution/nwc24/NWC24Internal.h"

#include <cstdio>
#include <cstring>
#include <mem.h>

extern unsigned long strtoul(const char* str, char** endptr, int base);
extern char* strncat(char* dst, const char* src, size_t n);
extern NWC24Err NWC24CreateVF(const char* pFileName, u32 size);
extern NWC24Err NWC24iCheckStringLength(const char* pStr, u32 minLen, u32 maxLen);
extern s32 NWC24iStrLCpy(char* pDst, const char* pSrc, s32 len);

typedef struct NWC24DlIterEx {
    u32 mode;
    s32 curVal;
    s32 lastVal;
    s32 lastId;
    BOOL isFirst;
    BOOL active;
} NWC24DlIterEx;

typedef s32 (*NWC24DlEntryGetter)(u16 id);

static const char* DLFilePath = "/shared2/wc24/nwc24dl.bin";
static BOOL sUnlimitedMode;

static BOOL IsPrivateId(u16 id);
static BOOL IsMyApp(u32 appId);
static BOOL IsGroupWritable(u16 groupId, u32 flags);
static BOOL IsOctetStreamType(NWC24DlType type);
static BOOL CompareVal(s32 lhs, s32 rhs, BOOL descending);
static NWC24iDlEntry* GetDlTaskEntryHeader(u16 id);
static NWC24Err WriteDlHeader(NWC24File* pFile);
static NWC24Err SeekDlTaskEntry(u16 id, NWC24File* pFile);
static NWC24Err CheckDlEntryAvailable(u16 id);
static NWC24Err WriteDlTaskEntry(NWC24iDlTask* pTask, NWC24File* pFile);
static NWC24Err ReadDlTaskEntry(NWC24iDlTask* pTask, u16 id, NWC24File* pFile);
static NWC24Err ClearDlTaskEntry(u16 id, NWC24File* pFile);
static NWC24Err ReadDlHeader(NWC24File* pFile);
static void InitTaskEntryHeader(u16 id);
static NWC24Err UpdateTaskEntryHeader(const NWC24iDlTask* pTask);
static NWC24Err LoadDlTask(NWC24iDlTask* pTask, u16 id);
static NWC24Err CheckHeader(NWC24iDlHeader* pHeader);
static NWC24Err CheckUrl(const char* pUrl);
static NWC24Err CheckTaskForAdd(const NWC24iDlTask* pTask);
static NWC24Err AllocDlTaskId(NWC24iDlTask* pTask, u32 startId, u16 endId);
static NWC24Err SetNextDlTime(NWC24DlTask* pTask, s64 time);
static NWC24Err SetNextDlTimeFromNow(NWC24DlTask* pTask);
static NWC24Err UpdateNextDlTime(NWC24DlTask* pTask);
static NWC24Err SetLastAccess(NWC24DlTask* pTask, s64 time);
static NWC24Err UpdateLastAccess(NWC24DlTask* pTask);
static NWC24Err ClearDlError(NWC24DlTask* pTask);
static NWC24Err CheckSubTaskBit(const NWC24DlTask* pTask, u8 idx);
static NWC24Err UpdateSubTaskAndStore(NWC24iDlTask* pTask);
static NWC24Err InitDlIterEx(NWC24DlIterEx* pIter, u32 mode);
static s32 GetEntryLastAccess(u16 id);
static s32 GetEntryNextTime(u16 id);
static s32 GetEntryPriority(u16 id);

NWC24Err NWC24iGetDlTaskDir(const NWC24DlTask* pTask, char* pPath, u32 len);
NWC24Err NWC24iGetDlTaskPath(const NWC24DlTask* pTask, char* pPath, u32 len, const char* pFileName);
NWC24Err NWC24UpdateDlTask(NWC24DlTask* pTask);
NWC24Err NWC24PurgeOldestDlTask(void);
NWC24Err StoreDlTask(NWC24iDlTask* pTask) NO_INLINE;
NWC24Err AddTaskInternal(NWC24iDlTask* pTask, u32 startId, u16 endId) NO_INLINE;
NWC24Err DeleteDlTask(NWC24iDlTask* pTask) NO_INLINE;
NWC24Err SeekAndWriteFile(const char* pPath, s32 offset, const void* pData, u32 size, u32 padSize) NO_INLINE;
NWC24Err SearchDlTaskId(u16* pId, u32 appId, u32 userParam, BOOL checkUserParam) NO_INLINE;

NWC24Err NWC24CheckDlTask(const NWC24DlTask* pTask, BOOL wantWrite) {
    NWC24iDlTask* pTaskImpl;
    NWC24iDlHeader* pHeader;

    pTaskImpl = (NWC24iDlTask*)pTask;
    pHeader = NWC24iGetCachedDlHeader();

    if (pTaskImpl == 0) {
        return NWC24_ERR_INVALID_VALUE;
    }

    if (pHeader == 0) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }

#if (VERSION == RMGK01 || VERSION == SHIELD)
    if (pTaskImpl->appId == 0 || pTaskImpl->titleIdLo == 0) {
        return NWC24_ERR_INVALID_VALUE;
    }
    if (wantWrite && !NWC24IsMsgLibOpenedByTool() && !IsMyApp(pTaskImpl->appId)) {
        if (!IsGroupWritable(pTaskImpl->groupId, pTaskImpl->flags)) {
            return NWC24_ERR_PROTECTED;
        }
    }
#endif
    if (pTaskImpl->id != 0xFFFF && pTaskImpl->id >= pHeader->maxTasks) {
        return NWC24_ERR_INVALID_VALUE;
    }

    return NWC24_OK;
}

static BOOL IsGroupWritable(u16 groupId, u32 flags) {
    return (flags & 0x40) && groupId == NWC24GetGroupId();
}

static BOOL IsMyApp(u32 appId) {
    return (appId & 0xFFFFFF00) == (NWC24GetAppId() & 0xFFFFFF00);
}

static BOOL IsPrivateId(u16 id) {
    return id < NWC24iGetCachedDlHeader()->privateTasks;
}

static BOOL IsOctetStreamType(NWC24DlType type) {
    if (type == NWC24_DLTYPE_OCTETSTREAM_V1 || type == NWC24_DLTYPE_OCTETSTREAM_V2) {
        return TRUE;
    }
    return FALSE;
}

static BOOL CompareVal(s32 lhs, s32 rhs, BOOL descending) {
    if (descending) {
        return lhs < rhs;
    }
    return lhs > rhs;
}

static u64 GetMyTitleId(void) {
    char homeDir[NAND_MAX_PATH] = {0};
    u32 titleIdHi;
    u32 titleIdLo;

    NANDGetHomeDir(homeDir);
    homeDir[15] = '\0';
    titleIdHi = strtoul(&homeDir[7], NULL, 16);
    homeDir[24] = '\0';
    titleIdLo = strtoul(&homeDir[16], NULL, 16);
    return ((u64)titleIdHi << 32) | titleIdLo;
}

NWC24Err NWC24InitDlTask(NWC24DlTask* pTask, NWC24DlType type) {
    NWC24iDlTask* pTaskImpl = (NWC24iDlTask*)pTask;
    u64 titleId = GetMyTitleId();

    if (NWC24iGetCachedDlHeader() == NULL) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }
    if (pTaskImpl == NULL) {
        return NWC24_ERR_INVALID_VALUE;
    }
    if (type >= 4) {
        return NWC24_ERR_INVALID_VALUE;
    }

    memset(pTaskImpl, 0, sizeof(NWC24iDlTask));
    pTaskImpl->type = (u8)type;
    pTaskImpl->priority = 0xC0;
    pTaskImpl->appId = NWC24GetAppId();
    pTaskImpl->groupId = NWC24GetGroupId();
    pTaskImpl->titleIdHi = (u32)(titleId >> 32);
    pTaskImpl->titleIdLo = (u32)titleId;
    pTaskImpl->id = 0xFFFF;
    pTaskImpl->count = 1;
    pTaskImpl->interval = 0xB40;
    pTaskImpl->margin = 0x5A0;

    if (IsOctetStreamType(type)) {
        strcpy(pTaskImpl->fileName, "content.bin");
    }

    if (NWC24CheckDlTask(pTask, TRUE) < 0) {
        return NWC24_ERR_FATAL;
    }

    return NWC24_OK;
}

NWC24Err NWC24SetDlId(const NWC24DlTask* pTask, u16* pId) {
    NWC24iDlTask* pTaskImpl = (NWC24iDlTask*)pTask;
    NWC24Err result;

    result = NWC24CheckDlTask(pTask, FALSE);
    if (result != NWC24_OK) {
        return result;
    }
    if (pId == NULL) {
        return NWC24_ERR_INVALID_VALUE;
    }
    if (pTaskImpl->id == 0xFFFF) {
        return NWC24_ERR_INVALID_OPERATION;
    }

    *pId = pTaskImpl->id;
    return NWC24_OK;
}

NWC24Err NWC24GetDlId(NWC24DlTask* pTask, u8 priority) {
    NWC24iDlTask* pTaskImpl = (NWC24iDlTask*)pTask;
    NWC24Err result;

    result = NWC24CheckDlTask(pTask, TRUE);
    if (result != NWC24_OK) {
        return result;
    }
    if (!sUnlimitedMode && !IsPrivateId(pTaskImpl->id) && !(pTaskImpl->flags & 0x40000000) && priority < 0x80) {
        return NWC24_ERR_INVALID_VALUE;
    }

    pTaskImpl->priority = priority;
    return NWC24_OK;
}

NWC24Err NWC24SetDlInterval(NWC24DlTask* pTask, u16 interval) {
    NWC24iDlTask* pTaskImpl = (NWC24iDlTask*)pTask;
    NWC24Err result;

    result = NWC24CheckDlTask(pTask, TRUE);
    if (result != NWC24_OK) {
        return result;
    }
    if (!sUnlimitedMode && !IsPrivateId(pTaskImpl->id) && !(pTaskImpl->flags & 0x40000000)) {
        if (interval < 0x168 || interval > 0x2760) {
            return NWC24_ERR_INVALID_VALUE;
        }
    }

    if (pTaskImpl->interval != interval) {
        pTaskImpl->interval = interval;
        if (pTaskImpl->id != 0xFFFF) {
            SetNextDlTimeFromNow(pTask);
        }
    }

    return NWC24_OK;
}

NWC24Err NWC24GetDlInterval(NWC24DlTask* pTask, u32 serverInterval) {
    NWC24iDlTask* pTaskImpl = (NWC24iDlTask*)pTask;
    NWC24Err result;

    result = NWC24CheckDlTask(pTask, TRUE);
    if (result != NWC24_OK) {
        return result;
    }

    pTaskImpl->serverInterval = serverInterval;
    return NWC24_OK;
}

NWC24Err NWC24SetDlServerInterval(NWC24DlTask* pTask, u16 margin) {
    NWC24iDlTask* pTaskImpl = (NWC24iDlTask*)pTask;
    NWC24Err result;

    result = NWC24CheckDlTask(pTask, TRUE);
    if (result != NWC24_OK) {
        return result;
    }
    if (!sUnlimitedMode && !IsPrivateId(pTaskImpl->id)) {
        if (margin < 0x1E || margin > 0x4EC0) {
            return NWC24_ERR_INVALID_VALUE;
        }
    }

    pTaskImpl->margin = margin;
    return NWC24_OK;
}

NWC24Err NWC24GetDlServerInterval(NWC24DlTask* pTask, const char* pUrl) {
    NWC24iDlTask* pTaskImpl = (NWC24iDlTask*)pTask;
    NWC24Err result;

    result = NWC24CheckDlTask(pTask, TRUE);
    if (result != NWC24_OK) {
        return result;
    }
    result = CheckUrl(pUrl);
    if (result < 0) {
        return result;
    }
    if (!sUnlimitedMode && (pTaskImpl->flags & 4) && strncmp(pUrl, "http://", 7) == 0) {
        return NWC24_ERR_INVALID_VALUE;
    }

    NWC24iStrLCpy(pTaskImpl->url, pUrl, sizeof(pTaskImpl->url));
    return NWC24_OK;
}

NWC24Err NWC24SetDlRetryMargin(NWC24DlTask* pTask, u32 flags) {
    NWC24iDlTask* pTaskImpl = (NWC24iDlTask*)pTask;
    NWC24Err result;

    result = NWC24CheckDlTask(pTask, TRUE);
    if (result != NWC24_OK) {
        return result;
    }
    if (!sUnlimitedMode && (flags & 4) && strncmp(pTaskImpl->url, "http://", 7) == 0) {
        return NWC24_ERR_INVALID_VALUE;
    }

    switch (pTaskImpl->type) {
    case NWC24_DLTYPE_MULTIPART_V1:
    case NWC24_DLTYPE_OCTETSTREAM_V1:
        if (flags & 0x80000038) {
            return NWC24_ERR_INVALID_OPERATION;
        }
        break;
    case NWC24_DLTYPE_MULTIPART_V2:
    case NWC24_DLTYPE_OCTETSTREAM_V2:
        break;
    default:
        break;
    }

    pTaskImpl->flags = flags;
    return NWC24_OK;
}

NWC24Err NWC24GetDlRetryMargin(NWC24DlTask* pTask, const char* pFileName) {
    NWC24iDlTask* pTaskImpl = (NWC24iDlTask*)pTask;
    NWC24Err result;

    result = NWC24CheckDlTask(pTask, TRUE);
    if (result != NWC24_OK) {
        return result;
    }
    result = NWC24iCheckStringLength(pFileName, 1, sizeof(pTaskImpl->fileName));
    if (result < 0) {
        return result;
    }
    if (!IsOctetStreamType((NWC24DlType)pTaskImpl->type)) {
        return NWC24_ERR_INVALID_OPERATION;
    }

    NWC24iStrLCpy(pTaskImpl->fileName, pFileName, sizeof(pTaskImpl->fileName));
    return NWC24_OK;
}

NWC24Err NWC24SetDlUrl(NWC24DlTask* pTask, s16 count) {
    NWC24iDlTask* pTaskImpl = (NWC24iDlTask*)pTask;
    NWC24Err result;

    result = NWC24CheckDlTask(pTask, TRUE);
    if (result != NWC24_OK) {
        return result;
    }
    if (count < 1 || (!IsPrivateId(pTaskImpl->id) && !(pTaskImpl->flags & 0x40000000) && count > 100)) {
        return NWC24_ERR_INVALID_VALUE;
    }

    pTaskImpl->count = count;
    return NWC24_OK;
}

NWC24Err NWC24GetDlLastUpdate(const NWC24DlTask* pTask, s64* pLastUpdate) {
    NWC24iDlTask* pTaskImpl = (NWC24iDlTask*)pTask;
    NWC24Err result;

    result = NWC24CheckDlTask(pTask, FALSE);
    if (result != NWC24_OK) {
        return result;
    }
    if (pLastUpdate == NULL) {
        return NWC24_ERR_INVALID_VALUE;
    }

    *pLastUpdate = (s32)(pTaskImpl->lastUpdate * 60);
    return NWC24_OK;
}

NWC24Err NWC24SetDlFlags(NWC24DlTask* pTask, u32 userParam) {
    NWC24iDlTask* pTaskImpl = (NWC24iDlTask*)pTask;
    NWC24Err result;

    result = NWC24CheckDlTask(pTask, TRUE);
    if (result != NWC24_OK) {
        return result;
    }

    pTaskImpl->userParam = userParam;
    return NWC24_OK;
}

NWC24Err NWC24DeleteDlTaskForced(NWC24DlTask* pTask) {
    NWC24iDlTask* pTaskImpl;
    NWC24Err result;

    pTaskImpl = (NWC24iDlTask*)pTask;

    result = NWC24CheckDlTask(pTask, FALSE);
    if (result != NWC24_OK) {
        return result;
    }

#if (VERSION == RMGK01 || VERSION == SHIELD)
    result = CheckDlEntryAvailable(pTaskImpl->id);
    if (result < 0) {
        return result;
    }
#endif

    result = DeleteDlTask(pTaskImpl);
    if (result < 0) {
        return result;
    }

    pTaskImpl->id = 0xFFFF;
    return result;
}

NWC24Err NWC24GetDlTask(NWC24DlTask* pTask, u16 id) {
    NWC24iDlTask* pTaskImpl;
    NWC24Err result;

    pTaskImpl = (NWC24iDlTask*)pTask;

    if (NWC24iGetCachedDlHeader() == NULL) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }
    result = CheckDlEntryAvailable(id);
    if (result < 0) {
        return result;
    }

    result = LoadDlTask(pTaskImpl, id);
    if (result < 0) {
        return result;
    }

    return result;
}

NWC24Err NWC24GetDlTaskMine(NWC24DlTask* pTask) {
    u16 id;
    NWC24Err result;

    result = SearchDlTaskId(&id, NWC24GetAppId(), 0, FALSE);
    if (result < 0) {
        return result;
    }

    return NWC24GetDlTask(pTask, id);
}

NWC24Err NWC24GetDlTaskMineEx(NWC24DlTask* pTask, u32 userParam) {
    u16 id;
    NWC24Err result;

    result = SearchDlTaskId(&id, NWC24GetAppId(), userParam, TRUE);
    if (result < 0) {
        return result;
    }

    return NWC24GetDlTask(pTask, id);
}

static inline NWC24iDlHeader* GetIterationHeader(void) {
    if (NWC24WorkP == NULL) {
        return NULL;
    }
    return (NWC24iDlHeader*)NWC24WorkP->dlHeader;
}

NWC24Err NWC24IterateDlTask(u16* pId, BOOL first) {
    u16 id;

    if (NWC24iGetCachedDlHeader() == NULL) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }
    if (pId == NULL) {
        return NWC24_ERR_INVALID_VALUE;
    }

    if (first) {
        *pId = 0;
    } else {
        (*pId)++;
    }

    if (*pId >= NWC24iGetCachedDlHeader()->maxTasks) {
        return NWC24_ERR_DONE;
    }

    for (id = *pId; id < GetIterationHeader()->maxTasks; id++) {
        if (CheckDlEntryAvailable(id) >= 0) {
            *pId = id;
            return NWC24_OK;
        }
    }

    return NWC24_ERR_DONE;
}

NWC24Err NWC24IterateDlTaskEx(NWC24DlIterEx* pIter, u16* pId) {
    BOOL descending;
    BOOL found = FALSE;
    NWC24DlEntryGetter getter;
    u16 id;
    s32 val;

    if (!pIter->active) {
        return NWC24_ERR_INVALID_VALUE;
    }

    descending = (pIter->mode & 0x80000000) != 0;
    switch (pIter->mode & 0xFFFF) {
    case 0:
        getter = GetEntryLastAccess;
        break;
    case 1:
        getter = GetEntryNextTime;
        break;
    case 2:
        getter = GetEntryPriority;
        break;
    default:
        return NWC24_ERR_INVALID_VALUE;
    }

    if (!pIter->isFirst) {
        NWC24Err result;
        for (result = NWC24IterateDlTask(&id, TRUE); result >= 0; result = NWC24IterateDlTask(&id, FALSE)) {
            val = getter(id);
            if (val == pIter->curVal && pIter->lastId < id) {
                *pId = id;
                pIter->curVal = val;
                pIter->lastId = id;
                pIter->lastVal = val;
                return NWC24_OK;
            }
        }
    } else {
        pIter->isFirst = FALSE;
    }

    if (!(pIter->mode & 0x80000000)) {
        pIter->curVal = 0x7FFFFFFF;
    } else {
        pIter->curVal = (s32)0x80000001;
    }

    {
        NWC24Err result;
        for (result = NWC24IterateDlTask(&id, TRUE); result >= 0; result = NWC24IterateDlTask(&id, FALSE)) {
            val = getter(id);
            if (CompareVal(val, pIter->lastVal, descending) && CompareVal(pIter->curVal, val, descending)) {
                found = TRUE;
                *pId = id;
                pIter->curVal = val;
                pIter->lastId = id;
            }
        }
    }

    if (found) {
        pIter->lastVal = pIter->curVal;
        return NWC24_OK;
    }

    pIter->active = FALSE;
    return NWC24_ERR_DONE;
}

NWC24Err NWC24UpdateDlTask(NWC24DlTask* pTask) {
    NWC24iDlTask* pTaskImpl = (NWC24iDlTask*)pTask;
    NWC24Err result;

    result = NWC24CheckDlTask(pTask, TRUE);
    if (result != NWC24_OK) {
        return result;
    }
    if (pTaskImpl->id == 0xFFFF || pTaskImpl->id >= NWC24iGetCachedDlHeader()->maxTasks) {
        return NWC24_ERR_INVALID_VALUE;
    }

    result = UpdateLastAccess(pTask);
    if (result < 0) {
        return result;
    }

    ClearDlError(pTask);

    if (pTaskImpl->type == 0xFF) {
        return NWC24_ERR_INVALID_VALUE;
    }

    return UpdateSubTaskAndStore(pTaskImpl);
}



NWC24Err NWC24DeleteDlTask(NWC24DlTask* pTask) {
    NWC24Err result;

    if (NWC24GetAppId() != NWC24i_APP_ID_IPL) {
        result = NWC24CheckDlTask(pTask, TRUE);
        if (result != NWC24_OK) {
            return result;
        }
    }

    return NWC24DeleteDlTaskForced(pTask);
}

NWC24Err NWC24AddDlTask(NWC24DlTask* pTask) {
    NWC24Err result;

    result = CheckHeader(NWC24iGetCachedDlHeader());
    if (result < 0) {
        return result;
    }

    return AddTaskInternal((NWC24iDlTask*)pTask, NWC24iGetCachedDlHeader()->privateTasks, NWC24iGetCachedDlHeader()->maxTasks);
}

NWC24Err NWC24PurgeOldestDlTask(void) {
    NWC24DlIterEx iter;
    u16 id;
    NWC24DlTask task;
    NWC24Err result;

    result = InitDlIterEx(&iter, 0);
    if (result < 0) {
        return result;
    }

    while ((result = NWC24IterateDlTaskEx(&iter, &id)) == NWC24_OK) {
        if (!IsPrivateId(id)) {
            break;
        }
    }

    if (result >= 0) {
        result = NWC24GetDlTask(&task, id);
        if (result < 0) {
            return result;
        }
        result = NWC24DeleteDlTaskForced(&task);
        if (result < 0) {
            return result;
        }
    } else if (result == NWC24_ERR_DONE) {
        result = NWC24_ERR_FAILED;
    }
    return result;
}

NWC24Err NWC24iGetDlTaskDir(const NWC24DlTask* pTask, char* pPath, u32 len) {
    const NWC24iDlTask* pTaskImpl = (const NWC24iDlTask*)pTask;
    NWC24Err result = NWC24CheckDlTask(pTask, FALSE);
    if (result != NWC24_OK) {
        return result;
    }
    if (pTaskImpl->appId == 0) {
        return NWC24_ERR_INVALID_VALUE;
    }
    snprintf(pPath, len, "/title/%08x/%08x/data", pTaskImpl->titleIdHi, pTaskImpl->titleIdLo);
    return NWC24_OK;
}

NWC24Err NWC24iGetDlTaskPath(const NWC24DlTask* pTask, char* pPath, u32 len, const char* pFileName) {
    const NWC24iDlTask* pTaskImpl = (const NWC24iDlTask*)pTask;
    NWC24Err result = NWC24CheckDlTask(pTask, FALSE);
    if (result != NWC24_OK) {
        return result;
    }
    if (pTaskImpl->appId == 0) {
        return NWC24_ERR_INVALID_VALUE;
    }
    result = NWC24iGetDlTaskDir(pTask, pPath, len);
    if (result < 0) {
        return result;
    }
    {
        u32 curLen = strlen(pPath);
        snprintf(pPath + curLen, len - curLen, "/%s", pFileName);
    }
    return NWC24_OK;
}

NWC24Err NWC24GetDlVfPath(char* pPath, u32 len) {
    const char* vfName = "wc24dl.vff";

    if (len < 43) {
        return NWC24_ERR_NOMEM;
    }
    if (NANDGetHomeDir(pPath) != NAND_RESULT_OK) {
        return NWC24_ERR_FILE_OTHER;
    }

    strcat(pPath, "/");
    strncat(pPath, vfName, 12);
    return NWC24_OK;
}

NWC24Err NWC24CreateDlVf(NWC24DlTask* pTask, u32 size) {
    static char sVfPath[128];
    NWC24Err result;

    result = NWC24CheckDlTask(pTask, TRUE);
    if (result != NWC24_OK) {
        return result;
    }
    if (size < 0x2800) {
        return NWC24_ERR_INVALID_VALUE;
    }

    NWC24iGetDlTaskPath(pTask, sVfPath, sizeof(sVfPath), "wc24dl.vff");
    return NWC24CreateVF(sVfPath, size);
}

NWC24Err NWC24SetDlPublicKey(NWC24DlTask* pTask, const void* pKey) {
    char path[NAND_MAX_PATH];
    NWC24Err result;
    s32 nandResult;

    result = NWC24CheckDlTask(pTask, TRUE);
    if (result != NWC24_OK) {
        return result;
    }
    if (pKey == NULL) {
        return NWC24_ERR_INVALID_VALUE;
    }

    result = NWC24iGetDlTaskPath(pTask, path, sizeof(path), "wc24pubk.mod");
    if (result < 0) {
        return result;
    }

    nandResult = NANDCreate(path, NAND_PERM_RUSR | NAND_PERM_WUSR | NAND_PERM_RGRP | NAND_PERM_WGRP | NAND_PERM_ROTH, 0);
    if (nandResult != NAND_RESULT_OK && nandResult != NAND_RESULT_EXISTS) {
        return NWC24_ERR_FILE_OTHER;
    }

    return SeekAndWriteFile(path, 0, pKey, 0x100, 0);
}

NWC24Err NWC24DeleteDlTasksForOptOut(u32 appId, BOOL allApps) {
    NWC24Err lastErr;
    NWC24DlTask task;
    NWC24iDlTask* pTaskImpl = (NWC24iDlTask*)&task;
    NWC24Err err = NWC24_OK;
    u16 id = 0;
    NWC24Err iterResult;

    lastErr = NWC24_OK;

    for (iterResult = NWC24IterateDlTask(&id, TRUE); iterResult >= 0; iterResult = NWC24IterateDlTask(&id, FALSE)) {
        if (lastErr != NWC24_OK) {
            err = lastErr;
        }
        lastErr = err;

        err = NWC24GetDlTask(&task, id);
        if (err >= 0 && pTaskImpl->optFlags != 0) {
            if (allApps || appId == pTaskImpl->appId) {
                err = NWC24DeleteDlTaskForced(&task);
            }
        }
    }

    return lastErr;
}

NWC24Err NWC24iOpenDlTaskList(void) {
    NWC24Err result;

    result = NWC24iLoadDlHeader();

    if (result >= 0) {
        NWC24iSynchronizeRtcCounter(FALSE);
        result = NWC24iCheckDlHeaderConsistency(NWC24iGetCachedDlHeader(), FALSE);

        if (result >= 0) {
            return NWC24_OK;
        }
    }

    return result;
}

NWC24Err NWC24iCloseDlTaskList(void) {
    return NWC24_OK;
}

NWC24iDlHeader* NWC24iGetCachedDlHeader(void) {
    if (NWC24WorkP != 0)
        return (NWC24iDlHeader*)NWC24WorkP->dlHeader;
    else
        return 0;
}

NWC24Err NWC24iCheckDlHeaderConsistency(NWC24iDlHeader* pHeader, BOOL clear) {
    NWC24iDlTask* pTaskImpl;
    NWC24DlTask task;
    u16 i;

    pTaskImpl = (NWC24iDlTask*)&task;

    for (i = 0; i < pHeader->maxTasks; i++) {
        if (CheckDlEntryAvailable(i) == NWC24_OK && clear) {
            if (NWC24GetDlTask(&task, i) < 0) {
                NWC24DeleteDlTaskForced(&task);
            } else if (!IsPrivateId(i) && pTaskImpl->count == 0) {
                NWC24DeleteDlTaskForced(&task);
            }
        }
    }

    return NWC24_OK;
}

NWC24Err NWC24iLoadDlHeader(void) {
    NWC24File file;
    NWC24Err result;
    NWC24Err close;
    NWC24Err ret;
    u32 length;

    length = 0;

    result = NWC24FOpen(&file, DLFilePath, NWC24_OPEN_NAND_R);
    if (result < 0) {
        return result;
    }

    result = ReadDlHeader(&file);
    if (result < 0) {
        return result;
    }

    result = NWC24FGetLength(&file, &length);
    if (result >= 0) {
        result = CheckHeader(NWC24iGetCachedDlHeader());
    }

    close = NWC24FClose(&file);

    if (result != NWC24_OK) {
        ret = result;
    } else {
        ret = close;
    }

    return ret;
}

NWC24Err NWC24SetDlOptOutFlags(NWC24DlTask* pTask, u8 optFlags) {
    NWC24iDlTask* pTaskImpl = (NWC24iDlTask*)pTask;
    NWC24Err result;

    result = NWC24CheckDlTask(pTask, TRUE);
    if (result != NWC24_OK) {
        return result;
    }
    if ((optFlags & 1) && (optFlags & 2)) {
        return NWC24_ERR_INVALID_VALUE;
    }

    pTaskImpl->optFlags = optFlags;
    return NWC24_OK;
}

NWC24Err NWC24GetDlOptOutFlags(NWC24DlTask* pTask, u8 rootCaId) {
    NWC24iDlTask* pTaskImpl = (NWC24iDlTask*)pTask;
    NWC24Err result;

    result = NWC24CheckDlTask(pTask, TRUE);
    if (result != NWC24_OK) {
        return result;
    }
    if (rootCaId > 4) {
        return NWC24_ERR_INVALID_VALUE;
    }
    if (rootCaId != 0 && pTaskImpl->type <= 1) {
        return NWC24_ERR_NOT_SUPPORTED;
    }

    pTaskImpl->rootCaId = rootCaId;
    return NWC24_OK;
}

static NWC24iDlEntry* GetDlTaskEntryHeader(u16 id) {
    return &NWC24iGetCachedDlHeader()->entries[id];
}

static NWC24Err WriteDlHeader(NWC24File* pFile) {
    NWC24Err result;

    result = NWC24FSeek(pFile, 0, NWC24_SEEK_BEG);
    if (result < 0) {
        return result;
    }

    result = NWC24FWrite(NWC24iGetCachedDlHeader(), sizeof(NWC24iDlHeader), pFile);
    if (result < 0) {
        return result;
    }

    return NWC24_OK;
}

static NWC24Err SeekDlTaskEntry(u16 id, NWC24File* pFile) {
    NWC24iDlHeader* pHeader = NWC24iGetCachedDlHeader();
    if (pHeader->maxTasks > NWC24i_DL_TASK_MAX || id >= pHeader->maxTasks) {
        return NWC24_ERR_INVALID_VALUE;
    }
    return NWC24FSeek(pFile, sizeof(NWC24iDlHeader) + id * sizeof(NWC24iDlTask), NWC24_SEEK_BEG);
}

static NWC24Err CheckDlEntryAvailable(u16 id) {
    if (id >= NWC24iGetCachedDlHeader()->maxTasks || id == 0xFFFF) {
        return NWC24_ERR_INVALID_VALUE;
    }

    if (GetDlTaskEntryHeader(id)->app == 0) {
        return NWC24_ERR_NOT_FOUND;
    }

    return NWC24_OK;
}

static NWC24Err WriteDlTaskEntry(NWC24iDlTask* pTask, NWC24File* pFile) {
    NWC24Err result;

    result = SeekDlTaskEntry(pTask->id, pFile);
    if (result < 0) {
        return result;
    }

    memcpy(NWC24WorkP->dlTask, pTask, sizeof(NWC24iDlTask));
    result = NWC24FWrite(NWC24WorkP->dlTask, sizeof(NWC24iDlTask), pFile);
    if (result < 0) {
        return result;
    }

    return NWC24_OK;
}

static NWC24Err ReadDlTaskEntry(NWC24iDlTask* pTask, u16 id, NWC24File* pFile) {
    NWC24Err result;

    result = SeekDlTaskEntry(id, pFile);
    if (result < 0) {
        return result;
    }

    result = NWC24FRead(pTask, sizeof(NWC24iDlTask), pFile);
    if (result < 0) {
        return result;
    }

    return NWC24_OK;
}

static NWC24Err ClearDlTaskEntry(u16 id, NWC24File* pFile) {
    NWC24iDlTask* pTask = (NWC24iDlTask*)NWC24WorkP->dlTask;

    memset(pTask, 0, sizeof(NWC24iDlTask));
    pTask->type = 0xFF;
    pTask->id = id;

    InitTaskEntryHeader(id);
    return WriteDlTaskEntry(pTask, pFile);
}

static NWC24Err ReadDlHeader(NWC24File* pFile) {
    NWC24Err result;

    result = NWC24FSeek(pFile, 0, NWC24_SEEK_BEG);
    if (result < 0) {
        return result;
    }

    result = NWC24FRead(&NWC24WorkP->dlHeader, sizeof(NWC24iDlHeader), pFile);
    if (result < 0) {
        return result;
    }

    return NWC24_OK;
}

static void InitTaskEntryHeader(u16 id) {
    NWC24iDlHeader* pHeader = (NWC24iDlHeader*)NWC24WorkP->dlHeader;
    memset(&pHeader->entries[id], 0, sizeof(NWC24iDlEntry));
}

static NWC24Err UpdateTaskEntryHeader(const NWC24iDlTask* pTask) {
    NWC24iDlEntry* pEntry = GetDlTaskEntryHeader(pTask->id);
    pEntry->app = pTask->appId;
    pEntry->flags = pTask->priority;
    return NWC24_OK;
}

static NWC24Err LoadDlTask(NWC24iDlTask* pTask, u16 id) {
    NWC24File file;
    NWC24Err result;
    NWC24Err close;
    NWC24Err ret;

    result = NWC24FOpen(&file, DLFilePath, NWC24_OPEN_NAND_RBUFF);
    if (result < 0) {
        return result;
    }

    result = ReadDlTaskEntry(pTask, id, &file);
    close = NWC24FClose(&file);

    if (result != NWC24_OK) {
        ret = result;
    } else {
        ret = close;
    }

    return ret;
}

NWC24Err StoreDlTask(NWC24iDlTask* pTask) {
    NWC24File file;
    NWC24Err result;
    NWC24Err close;
    NWC24Err ret;

    result = NWC24FOpen(&file, DLFilePath, NWC24_OPEN_NAND_RW);
    if (result < 0) {
        return result;
    }

    result = WriteDlTaskEntry(pTask, &file);
    if (result >= 0) {
        result = UpdateTaskEntryHeader(pTask);
        if (result >= 0) {
            result = WriteDlHeader(&file);
        }
    }

    close = NWC24FClose(&file);

    if (result != NWC24_OK) {
        ret = result;
    } else {
        ret = close;
    }

    return ret;
}

NWC24Err AddTaskInternal(NWC24iDlTask* pTask, u32 startId, u16 endId) {
    NWC24Err result;

    result = NWC24CheckDlTask((NWC24DlTask*)pTask, TRUE);
    if (result != NWC24_OK) {
        return result;
    }

    result = CheckTaskForAdd(pTask);
    if (result < 0) {
        return result;
    }

    for (;;) {
        if (pTask->id != 0xFFFF) {
            return NWC24UpdateDlTask((NWC24DlTask*)pTask);
        }

        result = AllocDlTaskId(pTask, startId, endId);
        if (result >= 0) {
            result = UpdateNextDlTime((NWC24DlTask*)pTask);
        } else if (result == NWC24_ERR_FULL) {
            result = NWC24PurgeOldestDlTask();
            if (result < 0) {
                return result;
            }
        } else {
            if (result < 0) {
                return result;
            }
        }
    }
}

NWC24Err DeleteDlTask(NWC24iDlTask* pTask) {
    NWC24File file;
    NWC24Err result;
    NWC24Err close;
    NWC24Err ret;

    result = NWC24FOpen(&file, DLFilePath, NWC24_OPEN_NAND_RW);
    if (result < 0) {
        return result;
    }

    result = ClearDlTaskEntry(pTask->id, &file);
    if (result >= 0) {
        InitTaskEntryHeader(pTask->id);
        result = WriteDlHeader(&file);
    }

    close = NWC24FClose(&file);

    if (result != NWC24_OK) {
        ret = result;
    } else {
        ret = close;
    }

    return ret;
}

NWC24Err SeekAndWriteFile(const char* pPath, s32 offset, const void* pData, u32 size, u32 padSize) {
    NWC24File file;
    NWC24Err result;
    NWC24Err close;
    NWC24Err ret;
    u32 i;

    result = NWC24FOpen(&file, pPath, NWC24_OPEN_NAND_WBUFF);
    if (result < 0) {
        return result;
    }

    result = NWC24FSeek(&file, offset, NWC24_SEEK_BEG);
    if (result < 0) {
        return result;
    }

    if (pData != NULL && size != 0) {
        result = NWC24FWrite(pData, size, &file);
    }

    for (i = 0; i < padSize; i++) {
        u8 zero = 0;
        result = NWC24FWrite(&zero, 1, &file);
        if (result < 0) {
            break;
        }
    }

    close = NWC24FClose(&file);

    if (result != NWC24_OK) {
        ret = result;
    } else {
        ret = close;
    }

    return ret;
}

NWC24Err SearchDlTaskId(u16* pId, u32 appId, u32 userParam, BOOL checkUserParam) {
    NWC24DlTask task;
    NWC24iDlTask* pTaskImpl = (NWC24iDlTask*)&task;
    NWC24Err result;

    if (NWC24iGetCachedDlHeader() == NULL) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }
    if (pId == NULL || appId == 0) {
        return NWC24_ERR_INVALID_VALUE;
    }

    for (result = NWC24IterateDlTask(pId, TRUE); result >= 0; result = NWC24IterateDlTask(pId, FALSE)) {
        if (appId == GetDlTaskEntryHeader(*pId)->app) {
            if (checkUserParam) {
                if (NWC24GetDlTask(&task, *pId) < 0 || pTaskImpl->userParam != userParam) {
                    continue;
                }
            }
            return NWC24_OK;
        }
    }

    return NWC24_ERR_NOT_FOUND;
}

static NWC24Err CheckHeader(NWC24iDlHeader* pHeader) {
    NWC24File file;
    if (pHeader->maxTasks == 0 && pHeader->maxSubTasks != 0) {
        pHeader->maxTasks = pHeader->maxSubTasks;
        if (pHeader->maxSubTasks > 32) {
            pHeader->maxSubTasks = 32;
        }
        if (NWC24FOpen(&file, DLFilePath, NWC24_OPEN_NAND_RW) >= 0) {
            WriteDlHeader(&file);
            NWC24FClose(&file);
        }
    }

    if (pHeader->maxTasks < 1 || pHeader->privateTasks < 1 || pHeader->maxTasks < pHeader->privateTasks) {
        return NWC24_ERR_BROKEN;
    }

    return NWC24_OK;
}

static NWC24Err CheckUrl(const char* pUrl) {
    NWC24Err result = NWC24iCheckStringLength(pUrl, 7, 256);
    if (result < 0) {
        return result;
    }
    if (strncmp(pUrl, "http://", 7) != 0 && strncmp(pUrl, "https://", 8) != 0) {
        return NWC24_ERR_FORMAT;
    }
    return NWC24_OK;
}

static NWC24Err CheckTaskForAdd(const NWC24iDlTask* pTask) {
    NWC24Err result;
    if (pTask->id >= NWC24iGetCachedDlHeader()->maxTasks && pTask->id != 0xFFFF) {
        return NWC24_ERR_INVALID_VALUE;
    }
    result = CheckUrl(pTask->url);
    if (result < 0) {
        return result;
    }
    return NWC24_OK;
}

static NWC24Err AllocDlTaskId(NWC24iDlTask* pTask, u32 startId, u16 endId) {
    NWC24iDlHeader* pHeader = NWC24iGetCachedDlHeader();
    u32 id;

    if (pTask == NULL || startId > endId || startId >= pHeader->maxTasks || endId > pHeader->maxTasks) {
        return NWC24_ERR_INVALID_VALUE;
    }

    for (id = startId; (u16)id < endId; id++) {
        if (GetDlTaskEntryHeader(id)->app == 0) {
            pTask->id = id;
            return NWC24_OK;
        }
    }

    return NWC24_ERR_FULL;
}

static NWC24Err SetNextDlTime(NWC24DlTask* pTask, s64 time) {
    const NWC24iDlTask* pTaskImpl = (const NWC24iDlTask*)pTask;
    u16 id;
    NWC24Err result = NWC24CheckDlTask(pTask, FALSE);
    if (result != NWC24_OK) {
        return result;
    }
    id = pTaskImpl->id;
    if (id == 0xFFFF) {
        return NWC24_ERR_FAILED;
    }
    GetDlTaskEntryHeader(id)->nextTime = (u32)(time / 60);
    return NWC24_OK;
}

static NWC24Err SetNextDlTimeFromNow(NWC24DlTask* pTask) {
    NWC24iDlTask* pTaskImpl = (NWC24iDlTask*)pTask;
    s64 now = 0;
    NWC24Err result = NWC24iGetUniversalTime(&now);
    if (result < 0) {
        return result;
    }
    return SetNextDlTime(pTask, now + pTaskImpl->interval * 60);
}

static NWC24Err UpdateNextDlTime(NWC24DlTask* pTask) {
    NWC24Err result = SetNextDlTimeFromNow(pTask);
    if (result < 0) {
        return result;
    }
    return NWC24_OK;
}

static NWC24Err SetLastAccess(NWC24DlTask* pTask, s64 time) {
    const NWC24iDlTask* pTaskImpl = (const NWC24iDlTask*)pTask;
    u16 id;
    NWC24Err result = NWC24CheckDlTask(pTask, FALSE);
    if (result != NWC24_OK) {
        return result;
    }
    id = pTaskImpl->id;
    if (id == 0xFFFF) {
        return NWC24_ERR_FAILED;
    }
    GetDlTaskEntryHeader(id)->lastAccess = (u32)(time / 60);
    return NWC24_OK;
}

static NWC24Err UpdateLastAccess(NWC24DlTask* pTask) {
    s64 now;
    NWC24Err result = NWC24iGetUniversalTime(&now);
    if (result >= 0) {
        result = SetLastAccess(pTask, now);
        if (result < 0) {
            return result;
        }
    }
    return result;
}

static NWC24Err ClearDlError(NWC24DlTask* pTask) {
    NWC24iDlTask* pTaskImpl = (NWC24iDlTask*)pTask;
    NWC24Err result = NWC24CheckDlTask(pTask, TRUE);
    if (result != NWC24_OK) {
        return result;
    }
    pTaskImpl->lastError = 0;
    pTaskImpl->errorCount = 0;
    return NWC24_OK;
}

static NWC24Err CheckSubTaskBit(const NWC24DlTask* pTask, u8 idx) {
    const NWC24iDlTask* pTaskImpl = (const NWC24iDlTask*)pTask;
    NWC24Err result = NWC24CheckDlTask(pTask, FALSE);
    if (result != NWC24_OK) {
        return result;
    }
    if (pTaskImpl->subTaskType == 0) {
        return NWC24_ERR_INVALID_OPERATION;
    }
    if (pTaskImpl->subTaskMask == 0) {
        return NWC24_ERR_FATAL;
    }
    if (idx > 31) {
        return NWC24_ERR_INVALID_VALUE;
    }
    if (((1 << idx) & pTaskImpl->subTaskMask) == 0) {
        return NWC24_ERR_DISABLED;
    }
    return NWC24_OK;
}

static NWC24Err UpdateSubTaskAndStore(NWC24iDlTask* pTask) {
    NWC24Err result;
    if (pTask->subTaskType == NWC24_DL_STTYPE_INCREMENT) {
        while ((result = CheckSubTaskBit((NWC24DlTask*)pTask, pTask->subTaskCounter)) == NWC24_ERR_DISABLED) {
            pTask->subTaskCounter = (pTask->subTaskCounter + 1) & 0x1F;
        }
        if (result < 0) {
            return result;
        }
    }
    return StoreDlTask(pTask);
}

static NWC24Err InitDlIterEx(NWC24DlIterEx* pIter, u32 mode) {
    memset(pIter, 0, sizeof(NWC24DlIterEx));
    if (!(mode & 0x80000000)) {
        pIter->curVal = 0x7FFFFFFF;
        pIter->lastVal = (s32)0x80000001;
    } else {
        pIter->curVal = (s32)0x80000001;
        pIter->lastVal = 0x7FFFFFFF;
    }
    pIter->mode = mode;
    pIter->lastId = -1;
    pIter->isFirst = TRUE;
    pIter->active = TRUE;
    return NWC24_OK;
}

static s32 GetEntryLastAccess(u16 id) {
    return (s32)GetDlTaskEntryHeader(id)->lastAccess;
}

static s32 GetEntryNextTime(u16 id) {
    return (s32)GetDlTaskEntryHeader(id)->nextTime;
}

static s32 GetEntryPriority(u16 id) {
    return (s32)GetDlTaskEntryHeader(id)->flags;
}
