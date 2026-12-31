#include <rk_types.h>

typedef struct CXUncompContextLZ {
    u8* destp;          // 0x00
    s32 destCount;      // 0x04
    s32 forceDestCount; // 0x08
    s32 length;         // 0x0C
    u8 lengthFlg;       // 0x10
    u8 flags;           // 0x11
    u8 flagIndex;       // 0x12
    u8 headerSize;      // 0x13
    u8 exFormat;        // 0x14
} CXUncompContextLZ;

void CXInitUncompContextLZ(CXUncompContextLZ* context, void* dest) {
    context->destp = (u8*)dest;
    context->destCount = 0;
    context->flags = 0;
    context->flagIndex = 0;
    context->length = 0;
    context->lengthFlg = 3;
    context->headerSize = 8;
    context->exFormat = 0;
    context->forceDestCount = 0;
}

static inline u32 CXiReadHeader(u8* headerSize, s32* destCount, const u8* srcp, u32 srcSize, s32 forceDestCount) {
    u32 readLen = 0;

    while (*headerSize > 0) {
        --(*headerSize);
        if (*headerSize <= 3) {
            *destCount |= (*srcp << ((3 - *headerSize) * 8));
        } else if (*headerSize <= 6) {
            *destCount |= (*srcp << ((6 - *headerSize) * 8));
        }
        ++srcp;
        ++readLen;
        if (*headerSize == 4 && *destCount > 0) {
            *headerSize = 0;
        }
        if (--srcSize == 0 && *headerSize > 0) {
            return readLen;
        }
    }

    if (forceDestCount > 0 && forceDestCount < *destCount) {
        *destCount = forceDestCount;
    }

    return readLen;
}

s32 CXReadUncompLZ(CXUncompContextLZ* context, const void* data, u32 len) {
    const u8* srcp = (const u8*)data;
    s32 dstOffset;

    if (context->headerSize > 0) {
        u32 read_len;

        if (context->headerSize == 8) {
            if ((*srcp & 0xF0) != 0x10) {
                return -1;
            }
            context->exFormat = (u8)(*srcp & 0x0F);
            if (context->exFormat != 0 && context->exFormat != 1) {
                return -1;
            }
        }

        read_len = CXiReadHeader(&context->headerSize, &context->destCount, srcp, len, context->forceDestCount);
        srcp += read_len;
        len -= read_len;
        if (len == 0) {
            return (context->headerSize == 0) ? context->destCount : -1;
        }
    }

    while (context->destCount > 0) {
        while (context->flagIndex > 0) {
            if (len == 0) {
                return context->destCount;
            }

            if (!(context->flags & 0x80)) {
                *context->destp++ = *srcp++;
                context->destCount--;
                len--;
            } else {
                while (context->lengthFlg > 0) {
                    --context->lengthFlg;
                    if (!context->exFormat) {
                        context->length = *srcp++;
                        context->length += (3 << 4);
                        context->lengthFlg = 0;
                    } else {
                        switch (context->lengthFlg) {
                        case 2:
                            context->length = *srcp++;
                            if ((context->length >> 4) == 1) {
                                context->length = ((context->length & 0xF) << 16) + ((0xFF + 0xF + 3) << 4);
                            } else if ((context->length >> 4) == 0) {
                                context->length = ((context->length & 0xF) << 8) + ((0xF + 2) << 4);
                                context->lengthFlg = 1;
                            } else {
                                context->length += (1 << 4);
                                context->lengthFlg = 0;
                            }
                            break;
                        case 1:
                            context->length += (*srcp++ << 8);
                            break;
                        case 0:
                            context->length += *srcp++;
                            break;
                        }
                    }

                    if (--len == 0) {
                        return context->destCount;
                    }
                }

                dstOffset = (context->length & 0xF) << 8;
                context->length >>= 4;
                dstOffset = (dstOffset | *srcp++) + 1;
                len--;
                context->lengthFlg = 3;

                if (context->length > context->destCount) {
                    if (context->forceDestCount == 0) {
                        return -4;
                    }
                    context->length = context->destCount;
                }

                while (context->length > 0) {
                    *context->destp = *(context->destp - dstOffset);
                    context->destp++;
                    context->destCount--;
                    context->length--;
                }
            }

            if (context->destCount == 0) {
                goto end;
            }

            context->flags <<= 1;
            context->flagIndex--;
        }

        if (len == 0) {
            return context->destCount;
        }

        len--;
        context->flagIndex = 8;
        context->flags = *srcp++;
    }

end:
    if (context->forceDestCount == 0 && len > 0x20) {
        return -3;
    }

    return 0;
}
