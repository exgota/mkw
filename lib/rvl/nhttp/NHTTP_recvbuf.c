#include <rk_types.h>

extern void* NHTTPi_memcpy(void* dst, const void* src, u32 len);
extern int NHTTPi_SocRecv(void* a, void* b, void* c, void* buf, int len, int flags);

typedef struct NHTTPHdrBufBlock {
    struct NHTTPHdrBufBlock* next;
    u8 data[0x200];
} NHTTPHdrBufBlock;

typedef struct NHTTPResBuf {
    int hdrLen;
    u8 pad04[0x18];
    volatile u32 bodyBufSize;
    u8 pad20[0x08];
    char* bodyBuf;
    u8 pad2C[0x08];
    NHTTPHdrBufBlock* extraHdr;
    char hdrBuf[0x400];
} NHTTPResBuf;

typedef struct NHTTPReqResHolder {
    u8 pad[0x2C];
    NHTTPResBuf* res;
} NHTTPReqResHolder;

static inline void HdrRecvBufSeek(NHTTPResBuf* res, int start, NHTTPHdrBufBlock** blkP, int* offP) {
    if (start < 0x400) {
        *offP = start;
        *blkP = NULL;
    } else {
        int steps = (start - 0x400) >> 9;
        *blkP = res->extraHdr;
        while (steps-- != 0) {
            *blkP = (*blkP)->next;
        }
        *offP = (start - 0x400) & 0x1FF;
    }
}

static inline int HdrRecvBufGetChar(NHTTPResBuf* res, NHTTPHdrBufBlock** blkP, int* offP) {
    int ret;
    if (*blkP == NULL) {
        if (*offP < 0x400) {
            ret = res->hdrBuf[(*offP)++];
            return ret;
        }
        *blkP = res->extraHdr;
        *offP = 0;
    } else if (*offP == 0x200) {
        *offP = 0;
        *blkP = (*blkP)->next;
    }
    ret = (*blkP)->data[(*offP)++];
    return ret;
}

static inline int ToLower(char c) {
    return ((c >= 'A') & (c <= 'Z')) ? (c + 0x20) : c;
}

int NHTTPi_findNextLineHdrRecvBuf(NHTTPResBuf* res, int start, int end, int* colonPos, int* crlfLen) {
    int pos;
    NHTTPHdrBufBlock* blk;
    int offset;

    if (colonPos != NULL) {
        *colonPos = -1;
    }

    if (start < end) {
        int crNextPos = -1;
        int crFound = 0;

        HdrRecvBufSeek(res, start, &blk, &offset);

        for (pos = start; pos < end; pos++) {
            int c = HdrRecvBufGetChar(res, &blk, &offset);

            if ((char)c == ':') {
                if (colonPos != NULL && *colonPos < 0) {
                    *colonPos = pos;
                }
            }

            if (crFound) {
                if ((char)c == '\n') {
                    crNextPos = (pos == end - 1) ? 0 : (pos + 1);
                    if (crlfLen != NULL) {
                        *crlfLen = 2;
                    }
                }
                return crNextPos;
            }

            if ((char)c == '\r') {
                crFound = 1;
                crNextPos = (pos == end - 1) ? 0 : (pos + 1);
                if (crlfLen != NULL) {
                    *crlfLen = 1;
                }
            }

            if ((char)c == '\n') {
                int ret = (pos == end - 1) ? 0 : (pos + 1);
                if (crlfLen != NULL) {
                    *crlfLen = 1;
                }
                return ret;
            }
        }
    }

    return -1;
}

int NHTTPi_skipSpaceHdrRecvBuf(NHTTPResBuf* res, int start, int end) {
    int pos;
    int offset;
    NHTTPHdrBufBlock* blk;

    if (start < end) {
        HdrRecvBufSeek(res, start, &blk, &offset);

        for (pos = start; pos < end; pos++) {
            int c = HdrRecvBufGetChar(res, &blk, &offset);
            if ((char)c != ' ') {
                return pos;
            }
        }
    }

    return -1;
}

int NHTTPi_compareTokenN_HdrRecvBuf(NHTTPResBuf* res, int start, int end, const char* token, char delim) {
    NHTTPHdrBufBlock* blk;
    int offset;
    int ch;

    if (start < end) {
        HdrRecvBufSeek(res, start, &blk, &offset);
        ch = HdrRecvBufGetChar(res, &blk, &offset);

        while (ToLower((char)ch) == ToLower(*token)) {
            if (*token == '\0' || *token == ' ' || *token == delim || start == end - 1) {
                return 0;
            }
            ch = HdrRecvBufGetChar(res, &blk, &offset);
            start++;
            token++;
        }
    }

    return -1;
}

int NHTTPi_loadFromHdrRecvBuf(NHTTPResBuf* res, char* dst, int offset, int len) {
    if (offset + len <= res->hdrLen) {
        if (len != 0) {
            int chunk;
            if (offset < 0x400) {
                chunk = len;
                if (chunk > 0x400 - offset) {
                    chunk = 0x400 - offset;
                }
                NHTTPi_memcpy(dst, res->hdrBuf + offset, (u32)chunk);
                offset += chunk;
                len -= chunk;
                dst += chunk;
            }

            if (len != 0) {
                NHTTPHdrBufBlock* blk = res->extraHdr;
                int steps;
                offset -= 0x400;
                steps = offset >> 9;
                offset &= 0x1FF;

                while (steps-- != 0) {
                    blk = blk->next;
                }

                while (len != 0) {
                    chunk = len;
                    if (chunk > 0x200 - offset) {
                        chunk = 0x200 - offset;
                    }
                    NHTTPi_memcpy(dst, blk->data + offset, (u32)chunk);
                    offset += chunk;
                    blk = blk->next;
                    offset &= 0x1FF;
                    len -= chunk;
                    dst += chunk;
                }
            }
        }
        return 1;
    }

    return 0;
}

int NHTTPi_isRecvBufFull(NHTTPResBuf* res, u32 recvLen) {
    return (recvLen >= res->bodyBufSize) ? 1 : 0;
}

int NHTTPi_RecvBuf(void* a, NHTTPReqResHolder* holder, void* c, u32 offset, int flags) {
    NHTTPResBuf* res = holder->res;
    return NHTTPi_SocRecv(a, holder, c, res->bodyBuf + offset, (int)(res->bodyBufSize - offset), flags);
}

int NHTTPi_RecvBufN(void* a, NHTTPReqResHolder* holder, void* c, u32 offset, int len, int flags) {
    NHTTPResBuf* res = holder->res;
    if (res->bodyBufSize <= offset) {
        return -1003;
    }
    {
        int remain = (int)(res->bodyBufSize - offset);
        return NHTTPi_SocRecv(a, holder, c, res->bodyBuf + offset, len > remain ? remain : len, flags);
    }
}
