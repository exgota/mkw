#include "revolution/nwc24.h"
#include "revolution/nwc24/NWC24Internal.h"

typedef struct NWC24SearchCond {
    u32 searched;      // 0x00
    u32 readIdx;       // 0x04
    u32 totalFound;    // 0x08
    u32 remainCount;   // 0x0C
    u32 flags;         // 0x10
    NWC24MsgType type; // 0x14
    NWC24UserId userId;// 0x18
    u32 appId;         // 0x20
    u32 tagCond;       // 0x24
    u8 padding[0x18];  // 0x28..0x3F
} NWC24SearchCond;

typedef struct NWC24iSearchEntry {
    u32 msgId;     // 0x00
    u32 flags;     // 0x04
    u32 unk_0x08;  // 0x08
    u32 appId;     // 0x0C
    u32 unk_0x10;  // 0x10
    u32 tag;       // 0x14
    u32 unk_0x18;  // 0x18
    u32 unk_0x1C;  // 0x1C
    u64 fromId;    // 0x20
    u8 rest[0x58]; // 0x28..0x7F
} NWC24iSearchEntry;

extern NWC24Err NWC24GetNumMsgs(NWC24MsgType type, u32* pNumMsgs);
extern NWC24Err NWC24GetMsgObj(NWC24MsgObj* pMsg, NWC24MsgType type, u32 msgId);
extern BOOL NWC24iIsMsgObjReadable(const void* pEntry);

NWC24Err NWC24iSearchMain(NWC24SearchCond* pCond, u32* pIdList) NO_INLINE;
BOOL NWC24iSearchMatching(const NWC24SearchCond* pCond, const NWC24iSearchEntry* pEntry) NO_INLINE;

static NWC24SearchCond l_searchCond ATTRIBUTE_ALIGN(32);
static NWC24iSearchEntry l_searchEntry ATTRIBUTE_ALIGN(32);

NWC24Err FUN_801e51c8(void) {
    if (!NWC24IsMsgLibOpened() && !NWC24IsMsgLibOpenedByTool()) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }

    l_searchCond.searched = 0;
    l_searchCond.readIdx = 0;
    l_searchCond.totalFound = 0;
    l_searchCond.remainCount = 0;
    l_searchCond.flags = 0;
    l_searchCond.type = NWC24_MSGTYPE_RVL_APP;
    l_searchCond.userId = 0;
    l_searchCond.appId = 0;
    l_searchCond.tagCond = 0;
    return NWC24_OK;
}

NWC24Err NWC24SetSearchCondMsgBox(NWC24MsgType type) {
    if (!NWC24IsMsgLibOpened() && !NWC24IsMsgLibOpenedByTool()) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }

    if (type != NWC24_MSGTYPE_RVL_MENU_SHARED && type != NWC24_MSGTYPE_RVL_APP) {
        return NWC24_ERR_INVALID_VALUE;
    }

    l_searchCond.type = type;
    return NWC24_OK;
}

NWC24Err NWC24SearchMsgs(NWC24MsgObj* pMsgList, u32 maxMsgs, u32* pNumFound, u32* pNumRemain) {
    NWC24SearchCond* pCond = &l_searchCond;
    u32 i;
    u32* pIdList;
    NWC24Err result;

    if (!NWC24IsMsgLibOpened() && !NWC24IsMsgLibOpenedByTool()) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }

    *pNumFound = 0;
    *pNumRemain = 0;

    pIdList = (u32*)((u8*)NWC24WorkP + 0x1A00);

    if (pMsgList == 0 && maxMsgs != 0) {
        return NWC24_ERR_NULL;
    }

    if (pCond->searched == 0) {
        Mail_memset(pIdList, 0, 0x1000);
        result = NWC24iSearchMain(pCond, pIdList);
        if (result != NWC24_OK) {
            return result;
        }
        pCond->searched = 1;
    }

    if (pCond->remainCount == 0) {
        return NWC24_OK;
    }

    for (i = 0; i < pCond->remainCount; i++) {
        if (i >= maxMsgs) {
            break;
        }

        result = NWC24GetMsgObj(pMsgList, pCond->type, pIdList[pCond->readIdx++]);
        if (result != NWC24_OK) {
            return result;
        }

        (*pNumFound)++;
        pMsgList++;
    }

    pCond->remainCount -= *pNumFound;
    *pNumRemain = pCond->remainCount;
    return NWC24_OK;
}

NWC24Err NWC24iSearchMain(NWC24SearchCond* pCond, u32* pIdList) {
    u32 numMsgs;
    NWC24File file;
    u32 matched;
    NWC24Err result;
    NWC24Err readErr;
    char* pPath;
    u32* pMbcHeader;
    u32 offset;

    matched = 0;
    pCond->totalFound = 0;
    pCond->remainCount = 0;

    result = NWC24GetNumMsgs(pCond->type, &numMsgs);
    if (result != NWC24_OK) {
        return result;
    }

    if (numMsgs == 0) {
        return NWC24_OK;
    }

    if (pCond->type == NWC24_MSGTYPE_RVL_MENU_SHARED) {
        pMbcHeader = (u32*)((u8*)NWC24WorkP + 0x1700);
    } else if (pCond->type == NWC24_MSGTYPE_RVL_APP) {
        pMbcHeader = (u32*)((u8*)NWC24WorkP + 0x1780);
    }

    pPath = (char*)((u8*)NWC24WorkP + 0x800);
    result = NWC24iMBoxGetCtrlFilePath(pCond->type, pPath, 0x100);
    if (result != NWC24_OK) {
        return result;
    }

    result = NWC24FOpen(&file, pPath, NWC24_OPEN_NAND_R);
    if (result != NWC24_OK) {
        return result;
    }

    readErr = NWC24_ERR_BROKEN;
    for (offset = 0x80; offset < pMbcHeader[5]; offset += 0x80) {
        NWC24FSeek(&file, offset, NWC24_SEEK_BEG);
        result = NWC24FRead(&l_searchEntry, sizeof(l_searchEntry), &file);
        if (result != NWC24_OK) {
            readErr = result;
            break;
        }

        if (l_searchEntry.msgId == 0 || l_searchEntry.msgId > 1000000) {
            continue;
        }

        if (NWC24iSearchMatching(pCond, &l_searchEntry)) {
            pIdList[pCond->totalFound++] = l_searchEntry.msgId;
        }

        matched++;
        if (matched == numMsgs) {
            readErr = NWC24_OK;
            break;
        }
    }

    NWC24FClose(&file);
    if (readErr != NWC24_OK) {
        (void)0;
    } else {
        (void)0;
    }
    pCond->remainCount = pCond->totalFound;
    return NWC24_OK;
}

BOOL NWC24iSearchMatching(const NWC24SearchCond* pCond, const NWC24iSearchEntry* pEntry) {
    u32 flags;

    if (!NWC24iIsMsgObjReadable(pEntry)) {
        return FALSE;
    }

    flags = pCond->flags;
    if (flags & 1) {
        if (!(pEntry->flags & 8)) {
            return FALSE;
        }
    }

    if (!(flags & 2)) {
        if (pEntry->flags & 2) {
            return FALSE;
        }
    }

    if (flags & 0x20) {
        if (pCond->appId != pEntry->appId) {
            return FALSE;
        }
    }

    if (flags & 0x10) {
        if (!(pEntry->flags & 1)) {
            return FALSE;
        }
        if (pCond->userId != pEntry->fromId) {
            return FALSE;
        }
    }

    if (flags & 0x100) {
        u32 op = pCond->tagCond >> 16;
        u32 entryTag = pEntry->tag & 0xFFFF;
        u32 condTag = pCond->tagCond & 0xFFFF;
        BOOL ok;

        switch (op) {
        case 0:
            ok = (entryTag != condTag);
            break;
        case 1:
            ok = (entryTag == condTag);
            break;
        case 2:
            ok = (entryTag <= condTag);
            break;
        case 3:
            ok = (entryTag >= condTag);
            break;
        case 4:
            ok = ((entryTag & condTag) != 0);
            break;
        default:
            ok = FALSE;
            break;
        }

        if (!ok) {
            return FALSE;
        }
    }

    return TRUE;
}
