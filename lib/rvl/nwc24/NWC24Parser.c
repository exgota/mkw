#include "revolution/nwc24.h"
#include "revolution/nwc24/NWC24Internal.h"

extern int Util_xtoi(char ch);
extern int Mail_tolower(int ch);
extern char NWC24FStreamGetc(void* pStream);
extern NWC24Err NWC24FStreamSeek(void* pStream, u32 pos);
extern NWC24Err NWC24FStreamGetPtr(void* pStream, char** ppBuf, u32 size);

NWC24Err ExtractWiiAddr(NWC24UserId* pUserId, u32* pAppId, u32* pGroupId, const char* pAddr, u32 addrLen);
s32 StrCmpMultiNCS(const char* pStr, const char** ppTable, s32 count);
s32 GetFieldLengthF(void* pStream);

static const char* MIMETypeStr[] = {
    "application/octet-stream",
    "application/x-wii-minidata",
    "application/x-wii-msgboard",
    "image/jpeg",
    "image/x-wii-picture",
    "multipart/alternative",
    "multipart/mixed",
    "multipart/related",
    "text/html",
    "text/plain",
};

static NWC24MIMEType MIMETypeConv[] = {
    NWC24_APP_OCTET_STREAM, NWC24_APP_WII_MINIDATA,  NWC24_APP_WII_MSGBOARD,    NWC24_IMG_JPEG, NWC24_IMG_WII_PICTURE,
    NWC24_MUL_ALTERNATIVE,    NWC24_MUL_MIXED, NWC24_MUL_RELATED, NWC24_TXT_HTML,  NWC24_TXT_PLAIN,
};

static const char* MIMETypeSuffix[] = {
    "dat", "wii", "wii", "jpg", "wii", "???", "???", "???", "htm", "txt",
};

static const char* CharsetStr[] = {
    "euc-jp",     "iso-2022-jp", "iso-8859-1", "iso-8859-10", "iso-8859-15", "iso-8859-2", "iso-8859-3", "iso-8859-5",
    "iso-8859-7", "iso-8859-9",  "shift_jis",  "us-ascii",    "utf-16be",    "utf-32be",   "utf-8",      "windows-1252",
};

static NWC24Charset CharsetConv[] = {
    NWC24_EUC_JP,     NWC24_ISO_2022_JP, NWC24_ISO_8859_1, NWC24_ISO_8859_10,  NWC24_ISO_8859_15, NWC24_ISO_8859_2,
    NWC24_ISO_8859_3, NWC24_ISO_8859_5,  NWC24_ISO_8859_7, NWC24_ISO_8859_9,   NWC24_SHIFT_JIS,   NWC24_US_ASCII,
    NWC24_UTF_16BE,   NWC24_UTF_32BE,    NWC24_UTF_8,      NWC24_WINDOWS_1252,
};

static const char* EncodingStr[] = {
    "7bit",
    "8bit",
    "base64",
    "quoted-printable",
};

static NWC24Encoding EncodingConv[] = {
    NWC24_ENC_7BIT,
    NWC24_ENC_8BIT,
    NWC24_ENC_BASE64,
    NWC24_ENC_QUOTED_PRINTABLE,
};

const char* NWC24GetMIMETypeStr(NWC24MIMEType type) {
    NWC24MIMEType* pConv;
    int i;

    for (i = 0; i < ARRAY_SIZE(MIMETypeConv); i++) {
        pConv = MIMETypeConv;
        (void)(pConv && !pConv);

        if (type == pConv[i]) {
            return MIMETypeStr[i];
        }
    }

    return NULL;
}

const char* NWC24iGetMIMETypeSuffix(NWC24MIMEType type) {
    int i;

    for (i = 0; i < ARRAY_SIZE(MIMETypeConv); i++) {
        if (type == MIMETypeConv[i]) {
            return MIMETypeSuffix[i];
        }
    }

    return NULL;
}

const char* NWC24GetCharsetStr(NWC24Charset charset) {
    int i;

    for (i = 0; i < ARRAY_SIZE(CharsetConv); i++) {
        if (charset == CharsetConv[i]) {
            return CharsetStr[i];
        }
    }

    return NULL;
}

NWC24Err NWC24ParseCharsetStr(NWC24Charset* pCharset, const char* pStr) {
    s32 idx = StrCmpMultiNCS(pStr, CharsetStr, ARRAY_SIZE(CharsetStr));
    if (idx < 0) {
        *pCharset = NWC24_CHARSET_UNKNOWN;
        return NWC24_ERR_NOT_SUPPORTED;
    }

    *pCharset = CharsetConv[idx];
    return NWC24_OK;
}

const char* NWC24GetEncodingStr(NWC24Encoding encoding) {
    int i;

    for (i = 0; i < ARRAY_SIZE(EncodingConv); i++) {
        if (encoding == EncodingConv[i]) {
            return EncodingStr[i];
        }
    }

    return NULL;
}

NWC24Err NWC24ParseEncodingStr(NWC24Encoding* pEncoding, const char* pStr) {
    s32 idx = StrCmpMultiNCS(pStr, EncodingStr, ARRAY_SIZE(EncodingStr));
    if (idx < 0) {
        *pEncoding = (NWC24Encoding)0;
        return NWC24_ERR_NOT_SUPPORTED;
    }

    *pEncoding = EncodingConv[idx];
    return NWC24_OK;
}

NWC24Err NWC24iConvertAddrToUserId(NWC24UserId* pUserId, const char* pAddr, u32 addrLen) {
    u32 dummy1;
    u32 dummy2;
    return ExtractWiiAddr(pUserId, &dummy1, &dummy2, pAddr, addrLen);
}

NWC24Err ExtractWiiAddr(NWC24UserId* pUserId, u32* pAppId, u32* pGroupId, const char* pAddr, u32 addrLen) {
    const char* p;
    u32 pos;
    u64 userId;
    NWC24Err result;
    u32 i;
    s32 digit;
    const char* pDomain;
    u32 domainLen;

    pos = 0;
    *pUserId = pos;
    *pAppId = pos;
    *pGroupId = pos;
    userId = 0;
    result = NWC24_OK;

    if (*pAddr != 'w') {
        return NWC24_ERR_FORMAT;
    }
    p = pAddr + 1;
    pos++;

    for (i = 0; i < 16; i++) {
        char c = *p;
        if (c < '0' || c > '9') {
            result = NWC24_ERR_FORMAT;
        } else {
            userId = userId * 10 + (c - '0');
        }
        pos++;
        p++;
        if (pos >= addrLen) {
            return NWC24_ERR_FORMAT;
        }
    }

    if (*p == '-') {
        while (1) {
            pos++;
            p++;
            if (pos >= addrLen) {
                return NWC24_ERR_FORMAT;
            }
            digit = Util_xtoi(*p);
            if (digit < 0) {
                break;
            }
            *pAppId = (*pAppId << 4) | digit;
        }

        if (*p == '-') {
            while (1) {
                pos++;
                p++;
                if (pos >= addrLen) {
                    return NWC24_ERR_FORMAT;
                }
                digit = Util_xtoi(*p);
                if (digit < 0) {
                    break;
                }
                *pGroupId = (*pGroupId << 4) | digit;
            }
        }

        while (*p != '@') {
            pos++;
            p++;
            if (pos >= addrLen) {
                return NWC24_ERR_FORMAT;
            }
        }
    }

    pDomain = NWC24GetAccountDomain();
    domainLen = Mail_strlen(pDomain);
    for (i = 0; i < domainLen; i++) {
        if (*p != *pDomain) {
            result = NWC24_ERR_FORMAT;
        }
        pos++;
        p++;
        if (pos > addrLen) {
            return NWC24_ERR_FORMAT;
        }
        pDomain++;
    }

    if (addrLen - pos > 2) {
        return NWC24_ERR_FORMAT;
    }

    if (*p != '\r' && *p != ' ' && *p != '\0') {
        return NWC24_ERR_FORMAT;
    }

    *pUserId = userId;
    return result;
}

NWC24Err NWC24iExtractAddrSpec(void* pStream, u32 fieldLen, u32 targetIdx, char* pBuf, u32 bufSize) {
    NWC24Err result = NWC24_ERR_NOT_FOUND;
    u32 rem = fieldLen;
    u32 curIdx = 0;
    u32 outPos = 0;
    u32 quoteFlags = 0;
    s32 atCount = 0;

    while (rem != 0) {
        char c = NWC24FStreamGetc(pStream);
        if (c == ',' && quoteFlags == 0) {
            curIdx++;
            if (curIdx > targetIdx) {
                result = NWC24_OK;
                break;
            }
            atCount = 0;
        } else if (c == '"') {
            quoteFlags ^= 1;
        } else if (c == ')') {
            quoteFlags &= ~2;
        } else if (c == '(') {
            quoteFlags |= 2;
        } else if (quoteFlags == 0 && curIdx >= targetIdx) {
            if (c != ' ' && c != '\t' && c != '\r' && c != '\n') {
                if (c == '<') {
                    outPos = 0;
                } else if (c == '>') {
                    result = NWC24_OK;
                    break;
                } else if (outPos >= bufSize - 1) {
                    result = NWC24_ERR_OVERFLOW;
                    break;
                } else {
                    if (c == '@') {
                        atCount++;
                    }
                    pBuf[outPos++] = c;
                }
            }
        }
        rem--;
    }

    if (rem == 0 && (s32)outPos > 0) {
        result = NWC24_OK;
    }

    if (result == NWC24_OK) {
        pBuf[outPos] = '\0';
        if (atCount != 1) {
            result = NWC24_ERR_FORMAT;
        }
    }

    return result;
}

static BOOL StrCmpHeadNCS(const char* p1, const char* p2) {
    while (1) {
        char c = (char)Mail_tolower(*p1);
        if (c == *p2) {
            p2++;
            p1++;
            if (*p2 == '\0') {
                return TRUE;
            }
        } else {
            return FALSE;
        }
    }
}

NWC24Err NWC24iSearchHeaderF(void* pStream, const char* pFieldName, u32 headerSize, u32* pOutOffset, u32* pOutLength) {
    char* pBuf;
    s32 fieldLen;
    u32 total;
    u32 offset = 0;
    NWC24Err result = NWC24_ERR_NOT_FOUND;

    NWC24FStreamSeek(pStream, 0);

    for (total = 0; total < headerSize; total += fieldLen) {
        fieldLen = GetFieldLengthF(pStream);
        if (fieldLen < 0) {
            result = NWC24_ERR_FORMAT;
            break;
        }

        NWC24FStreamSeek(pStream, offset);
        NWC24FStreamGetPtr(pStream, &pBuf, fieldLen);

        if (StrCmpHeadNCS(pBuf, pFieldName)) {
            u32 nameLen = Mail_strlen(pFieldName);
            *pOutOffset = offset + nameLen;
            *pOutLength = fieldLen - nameLen;
            result = NWC24_OK;
            break;
        }

        offset += fieldLen;
        NWC24FStreamSeek(pStream, offset);
    }

    return result;
}

s32 StrCmpMultiNCS(const char* pStr, const char** ppTable, s32 count) {
    const char** ppCur = ppTable;
    s32 i;
    const char* pEntry;
    const char* pCur;
    s32 result = -1;

    for (i = 0; i < count; ppCur++, i++) {
        pEntry = *ppCur;
        pCur = pStr;

        while (1) {
            u8 c = (u8)Mail_tolower((u8)*pCur);
            if (c > (u8)*pEntry) {
                break;
            }
            if (c < (u8)*pEntry) {
                return result;
            }
            pEntry++;
            pCur++;
            if (*pEntry == '\0') {
                result = i;
            }
        }
    }

    return result;
}

s32 GetFieldLengthF(void* pStream) {
    s32 totalLen = 0;
    u32 crlfState = 0;
    u32 lineLen = 0;

    while (1) {
        char c = NWC24FStreamGetc(pStream);
        if (crlfState == 2) {
            lineLen = 0;
            if (c != '\t' && c != ' ') {
                break;
            }
        }

        if (c == '\r') {
            crlfState |= 1;
        } else if (c == '\n') {
            crlfState <<= 1;
        } else {
            crlfState = 0;
            lineLen++;
        }

        if (lineLen >= 1000) {
            totalLen = -1;
            break;
        }

        totalLen++;
    }

    return totalLen;
}
