#include <rk_types.h>
#include <string.h>

typedef struct NETMD5Context {
    u32 state[4];
    u64 count;
    u8 buffer[64];
} NETMD5Context;

void ProcessBlock(NETMD5Context* ctx);

static u32 s_md5T[64] = {
    0xD76AA478, 0xE8C7B756, 0x242070DB, 0xC1BDCEEE,
    0xF57C0FAF, 0x4787C62A, 0xA8304613, 0xFD469501,
    0x698098D8, 0x8B44F7AF, 0xFFFF5BB1, 0x895CD7BE,
    0x6B901122, 0xFD987193, 0xA679438E, 0x49B40821,
    0xF61E2562, 0xC040B340, 0x265E5A51, 0xE9B6C7AA,
    0xD62F105D, 0x02441453, 0xD8A1E681, 0xE7D3FBC8,
    0x21E1CDE6, 0xC33707D6, 0xF4D50D87, 0x455A14ED,
    0xA9E3E905, 0xFCEFA3F8, 0x676F02D9, 0x8D2A4C8A,
    0xFFFA3942, 0x8771F681, 0x6D9D6122, 0xFDE5380C,
    0xA4BEEA44, 0x4BDECFA9, 0xF6BB4B60, 0xBEBFBC70,
    0x289B7EC6, 0xEAA127FA, 0xD4EF3085, 0x04881D05,
    0xD9D4D039, 0xE6DB99E5, 0x1FA27CF8, 0xC4AC5665,
    0xF4292244, 0x432AFF97, 0xAB9423A7, 0xFC93A039,
    0x655B59C3, 0x8F0CCC92, 0xFFEFF47D, 0x85845DD1,
    0x6FA87E4F, 0xFE2CE6E0, 0xA3014314, 0x4E0811A1,
    0xF7537E82, 0xBD3AF235, 0x2AD7D2BB, 0xEB86D391,
};

static u32 s_md5Idx[48] = {
    1, 6, 11, 0, 5, 10, 15, 4, 9, 14, 3, 8, 13, 2, 7, 12,
    5, 8, 11, 14, 1, 4, 7, 10, 13, 0, 3, 6, 9, 12, 15, 2,
    0, 7, 14, 5, 12, 3, 10, 1, 8, 15, 6, 13, 4, 11, 2, 9,
};

static u8 s_md5Pad = 0x80;

void NETMD5Init(NETMD5Context* ctx) {
    ctx->state[0] = 0x67452301;
    ctx->state[1] = 0xEFCDAB89;
    ctx->state[2] = 0x98BADCFE;
    ctx->state[3] = 0x10325476;
    ctx->count = 0;
}

void NETMD5Update(NETMD5Context* ctx, const void* data, u32 len) {
    u32 oldLo = (u32)ctx->count;
    u32 idx;
    u32 space;
    const u8* p = (const u8*)data;

    ctx->count += len;
    idx = oldLo & 0x3F;
    space = 64 - idx;

    if (space > len) {
        if (len != 0) {
            memcpy(ctx->buffer + idx, p, len);
        }
        return;
    }

    memcpy(ctx->buffer + idx, p, space);
    ProcessBlock(ctx);
    len -= space;
    p += space;

    {
        s32 blocks = (s32)(len >> 6);
        while (blocks > 0) {
            memcpy(ctx->buffer, p, 64);
            p += 64;
            ProcessBlock(ctx);
            blocks--;
        }
    }

    len &= 0x3F;
    if (len != 0) {
        memcpy(ctx->buffer, p, len);
    }
}

static inline u32 Swap32(u32 v) {
    return ((v & 0xFF000000) >> 24) |
           ((v & 0x00FF0000) >> 8)  |
           ((v & 0x0000FF00) << 8)  |
           ((v & 0x000000FF) << 24);
}

void NETMD5GetDigest(NETMD5Context* ctx, void* digest) {
    u64 bitCount = ctx->count << 3;
    u32 idx;
    u32 space;

    NETMD5Update(ctx, &s_md5Pad, 1);

    idx = (u32)ctx->count & 0x3F;
    space = 64 - idx;

    if (space < 8) {
        memset(ctx->buffer + idx, 0, space);
        ProcessBlock(ctx);
        idx = 0;
        space = 64;
    }

    if (space > 8) {
        memset(ctx->buffer + idx, 0, space - 8);
    }

#ifdef __MWERKS__
    *(u32*)(ctx->buffer + 56) = Swap32((u32)bitCount);
    *(u32*)(ctx->buffer + 60) = Swap32((u32)(bitCount >> 32));
    ProcessBlock(ctx);

    __stwbrx(ctx->state[0], digest, 0);
    __stwbrx(ctx->state[1], (u8*)digest + 4, 0);
    __stwbrx(ctx->state[2], (u8*)digest + 8, 0);
    __stwbrx(ctx->state[3], (u8*)digest + 12, 0);
#else
    {
        u8* b = ctx->buffer;
        u8* d = (u8*)digest;
        u32 lo = (u32)bitCount;
        u32 hi = (u32)(bitCount >> 32);
        int i;
        b[56] = (u8)(lo);
        b[57] = (u8)(lo >> 8);
        b[58] = (u8)(lo >> 16);
        b[59] = (u8)(lo >> 24);
        b[60] = (u8)(hi);
        b[61] = (u8)(hi >> 8);
        b[62] = (u8)(hi >> 16);
        b[63] = (u8)(hi >> 24);
        ProcessBlock(ctx);
        for (i = 0; i < 4; i++) {
            u32 s = ctx->state[i];
            d[i * 4 + 0] = (u8)(s);
            d[i * 4 + 1] = (u8)(s >> 8);
            d[i * 4 + 2] = (u8)(s >> 16);
            d[i * 4 + 3] = (u8)(s >> 24);
        }
    }
#endif

    memset(ctx, 0, sizeof(NETMD5Context));
}



#ifdef __MWERKS__
static inline u32 ReadLE32(const void* p) { return __lwbrx((void*)p, 0); }
#else
static inline u32 ReadLE32(const void* p) {
    const u8* b = (const u8*)p;
    return (u32)b[0] | ((u32)b[1] << 8) | ((u32)b[2] << 16) | ((u32)b[3] << 24);
}
#endif
#define ROTL(x, n) (((x) << (n)) | ((x) >> (32 - (n))))
#define F(x, y, z) (((x) & (y)) | (~(x) & (z)))
#define G(x, y, z) (((x) & (z)) | ((y) & ~(z)))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define I(x, y, z) ((y) ^ ((x) | ~(z)))

static inline u32 StepF(u32 a, u32 b, u32 c, u32 d, const u32* q, u32 s, u32 tv) { return b + ROTL(a + F(b, c, d) + ReadLE32(q) + tv, s); }
static inline u32 StepG(u32 a, u32 b, u32 c, u32 d, const u32* q, u32 s, u32 tv) { return b + ROTL(a + G(b, c, d) + ReadLE32(q) + tv, s); }
static inline u32 StepH(u32 a, u32 b, u32 c, u32 d, const u32* q, u32 s, u32 tv) { return b + ROTL(a + H(b, c, d) + ReadLE32(q) + tv, s); }
static inline u32 StepI(u32 a, u32 b, u32 c, u32 d, const u32* q, u32 s, u32 tv) { return b + ROTL(a + I(b, c, d) + ReadLE32(q) + tv, s); }

void ProcessBlock(NETMD5Context* ctx) {
    u32* idx;
    u32 a = ctx->state[0];
    u32 b = ctx->state[1];
    u32 c = ctx->state[2];
    u32 d = ctx->state[3];
    u32* x = (u32*)ctx->buffer;
    u32* t = s_md5T;
    int i;
    idx = x;

    for (i = 0; i < 4; i++) {
        a = StepF(a, b, c, d, idx++, 7, *t++);
        d = StepF(d, a, b, c, idx++, 12, *t++);
        c = StepF(c, d, a, b, idx++, 17, *t++);
        b = StepF(b, c, d, a, idx++, 22, *t++);

    }

    idx = s_md5Idx;
    for (i = 0; i < 4; i++) {
        a = StepG(a, b, c, d, &x[*idx++], 5, *t++);
        d = StepG(d, a, b, c, &x[*idx++], 9, *t++);
        c = StepG(c, d, a, b, &x[*idx++], 14, *t++);
        b = StepG(b, c, d, a, &x[*idx++], 20, *t++);

    }

    for (i = 0; i < 4; i++) {
        a = StepH(a, b, c, d, &x[*idx++], 4, *t++);
        d = StepH(d, a, b, c, &x[*idx++], 11, *t++);
        c = StepH(c, d, a, b, &x[*idx++], 16, *t++);
        b = StepH(b, c, d, a, &x[*idx++], 23, *t++);

    }

    for (i = 0; i < 4; i++) {
        a = StepI(a, b, c, d, &x[*idx++], 6, *t++);
        d = StepI(d, a, b, c, &x[*idx++], 10, *t++);
        c = StepI(c, d, a, b, &x[*idx++], 15, *t++);
        b = StepI(b, c, d, a, &x[*idx++], 21, *t++);

    }

    ctx->state[0] += a;
    ctx->state[1] += b;
    ctx->state[2] += c;
    ctx->state[3] += d;
}
