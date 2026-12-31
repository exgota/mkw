#include "revolution/nwc24.h"
#include "revolution/nwc24/NWC24Internal.h"

typedef struct NWC24FStream {
    NWC24File* file;
    u8* buf;
    u32 bufSize;
    u32 bufOffset;
    u32 baseOffset;
    u32 curOffset;
    u32 size;
} NWC24FStream;

static inline NWC24Err LoadStreamBuffer(NWC24FStream* pStrm) {
    NWC24Err err;
    u32 readSize;
    u32 remain;

    err = NWC24FSeek(pStrm->file, pStrm->bufOffset, NWC24_SEEK_BEG);
    if (err != NWC24_OK) {
        return err;
    }

    remain = (pStrm->baseOffset + pStrm->size) - pStrm->bufOffset;
    readSize = pStrm->bufSize;
    if (readSize > remain) {
        readSize = (remain + 31) & ~31;
    }

    return NWC24FRead(pStrm->buf, readSize, pStrm->file);
}

NWC24Err NWC24FStreamInit(NWC24FStream* pStrm, NWC24File* pFile, u32 baseOffset, u32 size, u8* pBuf, u32 bufSize) {
    pStrm->baseOffset = baseOffset;
    pStrm->file = pFile;
    pStrm->size = size;
    pStrm->buf = pBuf;
    pStrm->bufSize = bufSize;
    pStrm->curOffset = 0;
    pStrm->bufOffset = baseOffset & ~31;
    return LoadStreamBuffer(pStrm);
}

u8 NWC24FStreamGetc(NWC24FStream* pStrm) {
    u32 filePos;
    NWC24Err err;
    u8 c;

    if (pStrm->curOffset >= pStrm->size) {
        return 0;
    }

    filePos = pStrm->curOffset + pStrm->baseOffset;
    if (pStrm->bufOffset > filePos || pStrm->bufOffset + pStrm->bufSize <= filePos) {
        pStrm->bufOffset = filePos & ~31;
        err = LoadStreamBuffer(pStrm);
        if (err != NWC24_OK) {
            return 0;
        }
    }

    c = pStrm->buf[filePos - pStrm->bufOffset];
    pStrm->curOffset++;
    return c;
}

NWC24Err NWC24FStreamSeek(NWC24FStream* pStrm, u32 offset) {
    if (offset < pStrm->size) {
        pStrm->curOffset = offset;
        return NWC24_OK;
    }
    return NWC24_ERR_OVERFLOW;
}

NWC24Err NWC24FStreamGetPtr(NWC24FStream* pStrm, u8** ppBuf, u32 len) {
    u32 filePos;
    u32 bufPos;
    NWC24Err err;

    if (pStrm->curOffset + len > pStrm->size) {
        return NWC24_ERR_OVERFLOW;
    }

    filePos = pStrm->curOffset + pStrm->baseOffset;
    if (filePos < pStrm->bufOffset || (filePos - pStrm->bufOffset) + len >= pStrm->bufSize) {
        pStrm->bufOffset = filePos & ~31;
        err = LoadStreamBuffer(pStrm);
        if (err != NWC24_OK) {
            return err;
        }
    }

    bufPos = filePos - pStrm->bufOffset;
    if (len + bufPos >= pStrm->bufSize) {
        return NWC24_ERR_OVERFLOW;
    }

    *ppBuf = pStrm->buf + bufPos;
    return NWC24_OK;
}
