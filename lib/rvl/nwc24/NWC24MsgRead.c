#include "revolution/nwc24.h"
#include "revolution/nwc24/NWC24Internal.h"

typedef struct NWC24FStream {
    NWC24File* file;
    u32 baseOffset;
    u32 size;
    u32 curOffset;
    u8* buf;
    u32 bufSize;
    u32 bufOffset;
} NWC24FStream;

extern int Util_xtoi(char ch);
extern char* Mail_strncpy(char* pDst, const char* pSrc, size_t maxlen);
extern NWC24Err NWC24iMBoxOpenStoredMsg(NWC24MsgBoxId id, u32 msgId, NWC24File* pFile);
extern NWC24Err NWC24FStreamInit(NWC24FStream* pStrm, NWC24File* pFile, u32 baseOffset, u32 size, u8* pBuf, u32 bufSize);
extern NWC24Err NWC24FStreamSeek(NWC24FStream* pStrm, u32 offset);
extern NWC24Err NWC24FStreamGetPtr(NWC24FStream* pStrm, u8** ppBuf, u32 len);
extern NWC24Err NWC24iSearchHeaderF(NWC24FStream* pStrm, const char* pFieldName, u32 headerSize, u32* pOutOffset, u32* pOutLength);
extern NWC24Err NWC24iExtractAddrSpec(NWC24FStream* pStrm, u32 fieldLen, u32 targetIdx, char* pBuf, u32 bufSize);
extern NWC24Err NWC24Base64Decode(const char* pText, s32 textSize, u8* pData, u32 dataSize, u32* pDataWritten);
extern NWC24Err NWC24DecodeQuotedPrintable(u8* pData, u32 dataSize, u32* pDataWritten, const char* pText, u32 textSize, u32* pTextRead);
extern NWC24Err NWC24ParseCharsetStr(NWC24Charset* pCharset, const char* pStr);
extern NWC24Err NWC24ParseEncodingStr(NWC24Encoding* pEncoding, const char* pStr);
extern NWC24Err NWC24iConvertAddrToUserId(NWC24UserId* pUserId, const char* pAddr, u32 addrLen);

static NWC24Err GetMsgBoxId(const NWC24iMsgObj* pObj, NWC24MsgBoxId* pBoxId);
NWC24Err ReadMsgToInternal(const NWC24iMsgObj* pObj, u32 index, char* pBuf, u32 bufSize) NO_INLINE;
NWC24Err ReadMsgTextInternal(const NWC24MsgObj* pMsg, char* pBuf, u32 bufSize, char* pCharsetBuf, u32 charsetBufSize,
                             NWC24Encoding* pEncoding) NO_INLINE;
NWC24Err ReadBase64Data(NWC24File* pFile, const NWC24Data* pData, u8* pDst, u32 dstSize, u32* pDecodedSize) NO_INLINE;
NWC24Err FUN_801e5094(const NWC24iMsgObj* pObj, NWC24File* pFile, char* pDst, u32 dstSize) NO_INLINE;

NWC24Err NWC24ReadMsgField(const NWC24MsgObj* pMsg, const char* pFieldName, char* pBuf, u32 bufSize) {
    NWC24iMsgObj* pObj = (NWC24iMsgObj*)pMsg;
    NWC24Err err;
    NWC24Err closeErr;
    NWC24MsgBoxId boxId;
    NWC24File file;
    NWC24FStream strm;
    u8* pPtr;
    u32 fieldOff;
    u32 fieldLen;

    if (!NWC24IsMsgLibOpened() && !NWC24IsMsgLibOpenedByTool()) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }

    if (!(pObj->flags & NWC24_MSGOBJ_DELIVERING)) {
        return NWC24_ERR_PROTECTED;
    }

    err = GetMsgBoxId(pObj, &boxId);
    if (err != NWC24_OK) {
        return err;
    }

    err = NWC24iMBoxOpenStoredMsg(boxId, pObj->id, &file);
    if (err != NWC24_OK) {
        return err;
    }

    err = NWC24FStreamInit(&strm, &file, 0, pObj->length, (u8*)NWC24WorkP->WORK_0x400, 0x400);
    if (err != NWC24_OK) {
        goto close_file;
    }

    err = NWC24iSearchHeaderF(&strm, pFieldName, pObj->unk10, &fieldOff, &fieldLen);
    if (err != NWC24_OK) {
        goto close_file;
    }

    if (fieldLen > bufSize) {
        err = NWC24_ERR_OVERFLOW;
        goto close_file;
    }

    err = NWC24FStreamSeek(&strm, fieldOff);
    if (err != NWC24_OK) {
        goto close_file;
    }

    err = NWC24FStreamGetPtr(&strm, &pPtr, fieldLen);
    if (err != NWC24_OK) {
        goto close_file;
    }

    Mail_strncpy(pBuf, (const char*)pPtr, fieldLen);
    pBuf[fieldLen - 2] = '\0';

close_file:
    closeErr = NWC24iMBoxCloseMsg(&file);
    if (err == NWC24_OK) {
        err = closeErr;
    }
    return err;
}

NWC24Err NWC24ReadMsgAltName(const NWC24MsgObj* pMsg, u16* pAltName, u32 len) {
    NWC24Err err;
    char* pWork;
    u32 decodedSize;

    pWork = NWC24WorkP->stringWork;
    Mail_memset(pWork, 0, 0x400);

    err = NWC24ReadMsgField(pMsg, "x-wii-altname:", pWork, 0x400);
    if (err != NWC24_OK) {
        return err;
    }

    err = NWC24Base64Decode(pWork, STD_strnlen(pWork, 0x400), (u8*)pAltName, len * 2, &decodedSize);
    if (err != NWC24_OK) {
        return err;
    }

    return NWC24_OK;
}

NWC24Err NWC24ReadMsgMBNoReply(const NWC24MsgObj* pMsg, BOOL* pNoReply) {
    NWC24Err err;
    char* pWork;

    *pNoReply = FALSE;
    pWork = NWC24WorkP->stringWork;
    Mail_memset(pWork, 0, 0x400);

    err = NWC24ReadMsgField(pMsg, "x-wii-mb-noreply:", pWork, 0x400);
    if (err == NWC24_OK) {
        *pNoReply = TRUE;
    } else if (err == NWC24_ERR_NOT_FOUND) {
        err = NWC24_OK;
    }

    return err;
}

NWC24Err NWC24ReadMsgMBRegDate(const NWC24MsgObj* pMsg, u16* pYear, u8* pMonth, u8* pDay) {
    NWC24Err err;
    u32 idx = 0;
    u32 digits = 0;
    u32 val = 0;
    char* p = NWC24WorkP->stringWork;

    Mail_memset(p, 0, 0x400);
    err = NWC24ReadMsgField(pMsg, "x-wii-mb-regdate:", p, 0x3FF);
    if (err != NWC24_OK) {
        return err;
    }

    while (*p == '\t' || *p == ' ') {
        p++;
        idx++;
    }

    while (idx < 0x400) {
        int d = Util_xtoi(*p);
        if (d < 0) {
            break;
        }
        val = (val << 4) | d;
        p++;
        idx++;
        digits++;
    }

    if (digits != 4) {
        err = NWC24_ERR_FORMAT;
    }

    *pYear = (u16)(((val >> 9) & 0x7F) + 2000);
    *pMonth = (u8)((val >> 5) & 0x0F);
    *pDay = (u8)(val & 0x1F);
    return err;
}

NWC24Err NWC24ReadMsgMBDelay(const NWC24MsgObj* pMsg, u8* pDelay) {
    NWC24Err err;
    u32 idx = 0;
    u32 digits = 0;
    u32 val = 0;
    char* p = NWC24WorkP->stringWork;

    Mail_memset(p, 0, 0x400);
    err = NWC24ReadMsgField(pMsg, "x-wii-mb-delay:", p, 0x3FF);
    if (err != NWC24_OK) {
        return err;
    }

    while (*p == '\t' || *p == ' ') {
        p++;
        idx++;
    }

    while (idx < 0x400) {
        int d = Util_xtoi(*p);
        if (d < 0) {
            break;
        }
        val = (val << 4) | d;
        p++;
        idx++;
        digits++;
    }

    if (digits != 2) {
        err = NWC24_ERR_FORMAT;
    }

    *pDelay = (u8)val;
    return err;
}

NWC24Err NWC24ReadMsgFromAddr(const NWC24MsgObj* pMsg, char* pBuf, u32 bufSize) {
    NWC24iMsgObj* pObj = (NWC24iMsgObj*)pMsg;
    NWC24Err err;
    NWC24Err closeErr;
    NWC24MsgBoxId boxId;
    char* pWork;
    NWC24File file;
    NWC24FStream strm;

    if (!NWC24IsMsgLibOpened() && !NWC24IsMsgLibOpenedByTool()) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }

    if (!(pObj->flags & NWC24_MSGOBJ_DELIVERING)) {
        return NWC24_ERR_PROTECTED;
    }

    pWork = NWC24WorkP->stringWork;
    Mail_memset(pWork, 0, 0x400);

    if (!(pObj->flags & NWC24_MSGOBJ_FOR_PUBLIC)) {
        return NWC24_ERR_NOT_SUPPORTED;
    }

    err = GetMsgBoxId(pObj, &boxId);
    if (err != NWC24_OK) {
        return err;
    }

    if (pObj->fromField.size == 0) {
        return NWC24_ERR_NULL;
    }

    err = NWC24iMBoxOpenStoredMsg(boxId, pObj->id, &file);
    if (err != NWC24_OK) {
        return err;
    }

    err = NWC24FStreamInit(&strm, &file, 0, pObj->length, (u8*)pWork, 0x400);
    if (err == NWC24_OK) {
        err = NWC24FStreamSeek(&strm, pObj->fromField.offset);
        if (err == NWC24_OK) {
            err = NWC24iExtractAddrSpec(&strm, pObj->fromField.size, 0, pBuf, bufSize);
        }
    }

    closeErr = NWC24iMBoxCloseMsg(&file);
    return (err != NWC24_OK) ? err : closeErr;
}

NWC24Err NWC24ReadMsgToAddr(const NWC24MsgObj* pMsg, u32 index, char* pBuf, u32 bufSize) {
    NWC24iMsgObj* pObj = (NWC24iMsgObj*)pMsg;
    u32 flags;
    NWC24Err err;

    if (!NWC24IsMsgLibOpened() && !NWC24IsMsgLibOpenedByTool()) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }

    flags = pObj->flags;
    if (!(flags & NWC24_MSGOBJ_DELIVERING)) {
        return NWC24_ERR_PROTECTED;
    }

    if (!(flags & NWC24_MSGOBJ_FOR_PUBLIC)) {
        return NWC24_ERR_NOT_SUPPORTED;
    }

    err = ReadMsgToInternal(pObj, index, pBuf, bufSize);
    return err;
}

NWC24Err NWC24ReadMsgToId(const NWC24MsgObj* pMsg, u32 index, NWC24UserId* pUserId) {
    NWC24iMsgObj* pObj = (NWC24iMsgObj*)pMsg;
    NWC24Err err;
    u32 flags;
    char* pWork;

    if (!NWC24IsMsgLibOpened() && !NWC24IsMsgLibOpenedByTool()) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }

    flags = pObj->flags;
    if (!(flags & NWC24_MSGOBJ_DELIVERING)) {
        return NWC24_ERR_PROTECTED;
    }

    if (!(flags & NWC24_MSGOBJ_FOR_RECIPIENT)) {
        return NWC24_ERR_NOT_SUPPORTED;
    }

    pWork = NWC24WorkP->WORK_0x400;
    err = ReadMsgToInternal(pObj, index, pWork, 0x400);
    if (err != NWC24_OK) {
        return err;
    }

    return NWC24iConvertAddrToUserId(pUserId, pWork, STD_strnlen(pWork, 0x100));
}

NWC24Err ReadMsgToInternal(const NWC24iMsgObj* pObj, u32 index, char* pBuf, u32 bufSize) {
    NWC24Err err;
    NWC24Err closeErr;
    NWC24MsgBoxId boxId;
    char* pWork;
    NWC24File file;
    NWC24FStream strm;

    if (index >= pObj->numTo) {
        return NWC24_ERR_NOT_FOUND;
    }

    pWork = NWC24WorkP->stringWork;
    Mail_memset(pWork, 0, 0x400);

    err = GetMsgBoxId(pObj, &boxId);
    if (err != NWC24_OK) {
        return err;
    }

    if (pObj->toField.size == 0) {
        return NWC24_ERR_NULL;
    }

    err = NWC24iMBoxOpenStoredMsg(boxId, pObj->id, &file);
    if (err != NWC24_OK) {
        return err;
    }

    err = NWC24FStreamInit(&strm, &file, 0, pObj->length, (u8*)pWork, 0x400);
    if (err == NWC24_OK) {
        err = NWC24FStreamSeek(&strm, pObj->toField.offset);
        if (err == NWC24_OK) {
            err = NWC24iExtractAddrSpec(&strm, pObj->toField.size, index, pBuf, bufSize);
        }
    }

    closeErr = NWC24iMBoxCloseMsg(&file);
    return (err != NWC24_OK) ? err : closeErr;
}

NWC24Err NWC24ReadMsgSubject(const NWC24MsgObj* pMsg, char* pBuf, u32 bufSize) {
    NWC24iMsgObj* pObj = (NWC24iMsgObj*)pMsg;
    NWC24Err err;
    NWC24Err closeErr;
    NWC24MsgBoxId boxId;
    u32 readSize;
    NWC24File file;

    if (!NWC24IsMsgLibOpened() && !NWC24IsMsgLibOpenedByTool()) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }

    if (!(pObj->flags & NWC24_MSGOBJ_DELIVERING)) {
        return NWC24_ERR_PROTECTED;
    }

    err = GetMsgBoxId(pObj, &boxId);
    if (err != NWC24_OK) {
        return err;
    }

    readSize = pObj->subject.size;
    if (readSize == 0) {
        return NWC24_ERR_NULL;
    }

    err = NWC24iMBoxOpenStoredMsg(boxId, pObj->id, &file);
    if (err != NWC24_OK) {
        return err;
    }

    if (readSize > bufSize - 1) {
        readSize = bufSize - 1;
    }

    NWC24FSeek(&file, pObj->subject.offset, NWC24_SEEK_BEG);
    err = NWC24FRead(pBuf, readSize, &file);
    if (err == NWC24_OK) {
        pBuf[readSize] = '\0';
        if (pObj->subject.size > bufSize - 1) {
            err = NWC24_ERR_OVERFLOW;
        }
    }

    closeErr = NWC24iMBoxCloseMsg(&file);
    if (err == NWC24_OK) {
        err = closeErr;
    }
    return err;
}

NWC24Err NWC24ReadMsgText(const NWC24MsgObj* pMsg, char* pBuf, u32 bufSize, NWC24Charset* pCharset, NWC24Encoding* pEncoding) {
    NWC24Err err;
    char* pCharsetBuf = NWC24WorkP->stringWork + 0x20;

    err = ReadMsgTextInternal(pMsg, pBuf, bufSize, pCharsetBuf, 0x40, pEncoding);
    if (err == NWC24_OK) {
        err = NWC24ParseCharsetStr(pCharset, pCharsetBuf);
    }
    return err;
}

NWC24Err ReadMsgTextInternal(const NWC24MsgObj* pMsg, char* pBuf, u32 bufSize, char* pCharsetBuf, u32 charsetBufSize,
                             NWC24Encoding* pEncoding) {
    NWC24Err result = NWC24_OK;
    NWC24Err err;
    NWC24Err closeErr;
    NWC24MsgBoxId boxId;
    u32 readSize;
    char* pWork;
    NWC24File file;
    u32 decodedSize;
    NWC24iMsgObj* pObj = (NWC24iMsgObj*)pMsg;

    if (!NWC24IsMsgLibOpened() && !NWC24IsMsgLibOpenedByTool()) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }

    if (!(pObj->flags & NWC24_MSGOBJ_DELIVERING)) {
        return NWC24_ERR_PROTECTED;
    }

    pWork = NWC24WorkP->stringWork;
    *pEncoding = NWC24_ENC_7BIT;

    err = GetMsgBoxId(pObj, &boxId);
    if (err != NWC24_OK) {
        return err;
    }

    readSize = (pObj->dwcId.offset != 0) ? pObj->dwcId.offset : pObj->text.size;
    if (readSize == 0) {
        return NWC24_ERR_NULL;
    }

    if (readSize > bufSize - 1) {
        readSize = bufSize - 1;
        result = NWC24_ERR_OVERFLOW;
    }

    err = NWC24iMBoxOpenStoredMsg(boxId, pObj->id, &file);
    if (err != NWC24_OK) {
        return err;
    }

    Mail_memset(pCharsetBuf, 0, charsetBufSize);
    if (pObj->contentType.size >= charsetBufSize) {
        err = NWC24_ERR_OVERFLOW;
        goto close_file;
    }

    if (pObj->contentType.size != 0) {
        NWC24FSeek(&file, pObj->contentType.offset, NWC24_SEEK_BEG);
        err = NWC24FRead(pCharsetBuf, pObj->contentType.size, &file);
        if (err != NWC24_OK) {
            goto close_file;
        }
    }

    if (pObj->txEncoding.size != 0 && pObj->txEncoding.size < 0x20) {
        Mail_memset(pWork, 0, 0x20);
        NWC24FSeek(&file, pObj->txEncoding.offset, NWC24_SEEK_BEG);
        err = NWC24FRead(pWork, pObj->txEncoding.size, &file);
        if (err != NWC24_OK) {
            goto close_file;
        }

        err = NWC24ParseEncodingStr(pEncoding, pWork);
        if (err != NWC24_OK) {
            goto close_file;
        }
    }

    NWC24FSeek(&file, pObj->text.offset, NWC24_SEEK_BEG);
    switch (*pEncoding) {
        case NWC24_ENC_7BIT:
        case NWC24_ENC_8BIT:
            err = NWC24FRead(pBuf, readSize, &file);
            pBuf[readSize] = '\0';
            break;

        case NWC24_ENC_BASE64: {
            NWC24Err b64Err;
            decodedSize = 0;
            b64Err = ReadBase64Data(&file, &pObj->text, (u8*)pBuf, readSize, &decodedSize);
            if (b64Err == NWC24_OK && decodedSize != pObj->dwcId.offset) {
                b64Err = NWC24_ERR_FORMAT;
            }
            err = b64Err;
            pBuf[readSize] = '\0';
            break;
        }

        case NWC24_ENC_QUOTED_PRINTABLE:
            err = FUN_801e5094(pObj, &file, pBuf, readSize);
            break;

        default:
            pBuf[0] = '\0';
            err = NWC24_ERR_NOT_SUPPORTED;
            break;
    }

close_file:
    closeErr = NWC24iMBoxCloseMsg(&file);
    if (err != NWC24_OK) {
        closeErr = err;
    }
    if (closeErr != NWC24_OK) {
        result = closeErr;
    }
    return result;
}

NWC24Err NWC24ReadMsgAttached(const NWC24MsgObj* pMsg, u32 index, u8* pBuf, u32 bufSize) {
    NWC24iMsgObj* pObj = (NWC24iMsgObj*)pMsg;
    NWC24Err err;
    NWC24Err closeErr;
    NWC24MsgBoxId boxId;
    NWC24File file;
    u32 decodedSize;

    if (!NWC24IsMsgLibOpened() && !NWC24IsMsgLibOpenedByTool()) {
        return NWC24_ERR_LIB_NOT_OPENED;
    }

    if (!(pObj->flags & NWC24_MSGOBJ_DELIVERING)) {
        return NWC24_ERR_PROTECTED;
    }

    if (index >= pObj->numAttached) {
        return NWC24_ERR_NOT_FOUND;
    }

    err = GetMsgBoxId(pObj, &boxId);
    if (err != NWC24_OK) {
        return err;
    }

    if (pObj->attached[index].size == 0 || ((const NWC24iMsgObj*)pMsg)->attachedSize[index] == 0) {
        return NWC24_ERR_NULL;
    }

    err = NWC24iMBoxOpenStoredMsg(boxId, pObj->id, &file);
    if (err != NWC24_OK) {
        return err;
    }

    decodedSize = 0;
    err = ReadBase64Data(&file, &pObj->attached[index], pBuf, bufSize, &decodedSize);
    if (err == NWC24_OK && decodedSize != pObj->attachedSize[index]) {
        err = NWC24_ERR_FORMAT;
    }

    closeErr = NWC24iMBoxCloseMsg(&file);
    if (err == NWC24_OK) {
        err = closeErr;
    }
    return err;
}

NWC24Err ReadBase64Data(NWC24File* pFile, const NWC24Data* pData, u8* pDst, u32 dstSize, u32* pDecodedSize) {
    s32 chunk;
    s32 remain;
    u32 offset;
    char* pWork;
    u8* pOut;
    u32 totalOut;
    s32 parseLen;
    BOOL done;
    NWC24Err err;
    u32 outSize;
    char* p;
    s32 i;

    pWork = NWC24WorkP->WORK_0x400;
    remain = (s32)pData->size;
    offset = pData->offset;
    pOut = pDst;
    totalOut = 0;
    err = NWC24_OK;
    done = FALSE;

    while (remain > 0 && !done) {
        chunk = (remain > 0x400) ? 0x400 : remain;

        NWC24FSeek(pFile, offset, NWC24_SEEK_BEG);
        err = NWC24FRead(pWork, chunk, pFile);
        if (err != NWC24_OK) {
            break;
        }

        parseLen = 0;
        p = pWork;
        for (i = 0; i < chunk; i++) {
            if (*p == '\r') {
                parseLen = i;
            }
            if (*p == '=') {
                parseLen = i + 1;
                done = TRUE;
                err = NWC24_OK;
                break;
            }
            p++;
        }

        if (parseLen == 0) {
            break;
        }

        err = NWC24Base64Decode(pWork, parseLen, pOut, dstSize - totalOut, &outSize);
        if (err != NWC24_OK) {
            break;
        }

        offset += parseLen;
        remain -= parseLen;
        totalOut += outSize;
        pOut += outSize;
    }

    if (err == NWC24_OK) {
        *pDecodedSize = totalOut;
    }
    return err;
}

NWC24Err FUN_801e5094(const NWC24iMsgObj* pObj, NWC24File* pFile, char* pDst, u32 dstSize) {
    s32 chunk;
    s32 remain;
    u32 offset;
    char* pWork;
    char* pOut;
    u32 totalOut;
    NWC24Err err;
    u32 inRead;
    u32 outWritten;

    remain = (s32)pObj->text.size;
    offset = pObj->text.offset;
    pWork = NWC24WorkP->WORK_0x400;
    pOut = pDst;
    totalOut = 0;
    err = NWC24_OK;

    while (remain > 0) {
        chunk = (remain > 0x400) ? 0x400 : remain;

        NWC24FSeek(pFile, offset, NWC24_SEEK_BEG);
        err = NWC24FRead(pWork, chunk, pFile);
        if (err != NWC24_OK) {
            break;
        }

        inRead = chunk;
        if (chunk == 0x400) {
            if (pWork[chunk - 1] == '=') {
                chunk -= 1;
                inRead = chunk;
            } else if (pWork[chunk - 2] == '=') {
                chunk -= 2;
                inRead = chunk;
            }
        }

        err = NWC24DecodeQuotedPrintable((u8*)pOut, dstSize - totalOut, &outWritten, pWork, chunk, &inRead);
        if (err != NWC24_OK && err != NWC24_ERR_OVERFLOW) {
            break;
        }

        {
            u32 written = outWritten;
            err = NWC24_OK;
            pOut += written;
            *pOut = '\0';
            totalOut += written;
        }
        offset += inRead;
        remain -= inRead;
    }

    if (err == NWC24_OK && totalOut > pObj->dwcId.offset) {
        err = NWC24_ERR_FORMAT;
    }
    return err;
}

static NWC24Err GetMsgBoxId(const NWC24iMsgObj* pObj, NWC24MsgBoxId* pBoxId) {
    u32 flags = pObj->flags;
    if (flags & NWC24_MSGOBJ_TO_SEND) {
        *pBoxId = NWC24_MSGBOX_SEND;
    } else if (flags & NWC24_MSGOBJ_TO_RECV) {
        *pBoxId = NWC24_MSGBOX_RECV;
    } else {
        return NWC24_ERR_INVALID_VALUE;
    }
    return NWC24_OK;
}
