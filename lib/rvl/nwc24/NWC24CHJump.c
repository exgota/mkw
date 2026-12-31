#include "revolution/nwc24.h"
#include "revolution/nwc24/NWC24Internal.h"

#include <mem.h>

typedef struct NWC24CHJumpBlock {
    u32 offset;
    u32 size;
} NWC24CHJumpBlock;

typedef struct NWC24CHJumpObj {
    u32 magic;
    u32 totalSize;
    u32 numBlocks;
    u32 reserved;
    u64 titleId;
    NWC24CHJumpBlock blocks[1];
} NWC24CHJumpObj;

NWC24Err NWC24InitCHJumpObj(NWC24CHJumpObj* pObj, u32 totalSize) {
    if (totalSize <= 0x20) {
        return NWC24_ERR_INVALID_VALUE;
    }

    pObj->magic = 0x43684A70; // 'ChJp'
    pObj->totalSize = totalSize;
    pObj->numBlocks = 1;
    pObj->reserved = 0;
    pObj->titleId = 0;
    pObj->blocks[0].offset = 0x20;
    pObj->blocks[0].size = totalSize - 0x20;
    memset((u8*)pObj + 0x20, 0, totalSize - 0x20);
    return NWC24_OK;
}

NWC24Err NWC24SetCHJumpTitleId(NWC24CHJumpObj* pObj, u64 titleId) {
    pObj->titleId = titleId;
    return NWC24_OK;
}

NWC24Err NWC24SetCHJumpBlockData(NWC24CHJumpObj* pObj, const void* pData, u32 size, u32 index) {
    NWC24CHJumpBlock* pBlocks = pObj->blocks;
    u8* pDst;

    if (pObj->numBlocks <= index) {
        return NWC24_ERR_INVALID_VALUE;
    }

    pDst = (u8*)pObj + pBlocks[index].offset;
    if (pBlocks[index].size < size) {
        return NWC24_ERR_OVERFLOW;
    }

    memcpy(pDst, pData, size);
    return NWC24_OK;
}
