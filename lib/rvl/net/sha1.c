#include <rk_types.h>
#include <string.h>

typedef struct NETSHA1Context {
    u32 h[5];
    u8 block[64];
    u32 blockLen;
    u32 blocksLo;
    u32 blocksHi;
} NETSHA1Context;

typedef struct NETDigestInterface {
    u32 digestLen;
    u32 blockLen;
    u32 ctxSize;
    u32 reserved;
    void (*init)(void* ctx);
    void (*update)(void* ctx, const void* data, u32 len);
    void (*getDigest)(void* ctx, void* digest);
} NETDigestInterface;

void NETSHA1iProcessBlock(NETSHA1Context* ctx);

static const u8 s_sha1Pad = 0x80;
static const u8 s_sha1Zero[8] = {0};

void NETSHA1Init(NETSHA1Context* ctx) {
    ctx->blocksLo = 0;
    ctx->blocksHi = 0;
    ctx->blockLen = 0;
    ctx->h[0] = 0x67452301;
    ctx->h[1] = 0xEFCDAB89;
    ctx->h[2] = 0x98BADCFE;
    ctx->h[3] = 0x10325476;
    ctx->h[4] = 0xC3D2E1F0;
}

void NETSHA1Update(NETSHA1Context* ctx, const void* data, u32 len) {
    u32 n;

    while (len != 0) {
        n = 64 - ctx->blockLen;
        if (n > len) {
            n = len;
        }
        memcpy(ctx->block + ctx->blockLen, data, n);
        data = (const u8*)data + n;
        len -= n;
        ctx->blockLen += n;
        if (ctx->blockLen >= 64) {
            NETSHA1iProcessBlock(ctx);
            ctx->blockLen = 0;
            if (++ctx->blocksLo == 0) {
                ctx->blocksHi++;
            }
        }
    }
}

void NETSHA1GetDigest(NETSHA1Context* ctx, void* digest) {
    u32 bitLen[2];
    u32 padLen;

    bitLen[1] = (ctx->blocksLo << 9) + (ctx->blockLen << 3);
    bitLen[0] = (ctx->blocksHi << 9) + (ctx->blocksLo >> 23);

    NETSHA1Update(ctx, &s_sha1Pad, 1);

    if (64 - ctx->blockLen < 8) {
        NETSHA1Update(ctx, s_sha1Zero, 64 - ctx->blockLen);
    }

    padLen = 56 - ctx->blockLen;
    while (padLen != 0) {
        u32 n = 64 - ctx->blockLen;
        if (n > padLen) {
            n = padLen;
        }
        memset(ctx->block + ctx->blockLen, 0, n);
        padLen -= n;
        ctx->blockLen += n;
        if (ctx->blockLen >= 64) {
            NETSHA1iProcessBlock(ctx);
            ctx->blockLen = 0;
            if (++ctx->blocksLo == 0) {
                ctx->blocksHi++;
            }
        }
    }

    NETSHA1Update(ctx, bitLen, 8);
    memcpy(digest, ctx->h, 20);
}

static const NETDigestInterface s_sha1Interface = {
    20,
    64,
    sizeof(NETSHA1Context),
    0,
    (void (*)(void*))NETSHA1Init,
    (void (*)(void*, const void*, u32))NETSHA1Update,
    (void (*)(void*, void*))NETSHA1GetDigest,
};

const NETDigestInterface* FUN_801d2724(void) {
    return &s_sha1Interface;
}

#define ROTL32(x, n) (((x) << (n)) | ((x) >> (32 - (n))))
#define SHA1_STEP(t, f, k)                                                         \
    do {                                                                           \
        u32 tmp = (f) + (k);                                                       \
        if ((t) >= 16) {                                                           \
            w[(t) & 15] = ROTL32((w[((t) - 3) & 15] ^ w[((t) - 8) & 15]) ^         \
                                 (w[((t) - 16) & 15] ^ w[((t) - 14) & 15]), 1);    \
        }                                                                          \
        tmp = ROTL32(a, 5) + tmp + e + w[(t) & 15];                                \
        e = d;                                                                     \
        d = c;                                                                     \
        c = ROTL32(b, 30);                                                         \
        b = a;                                                                     \
        a = tmp;                                                                   \
    } while (0)

void NETSHA1iProcessBlock(NETSHA1Context* ctx) {
    u32 w[16];
    u32 a = ctx->h[0];
    u32 b = ctx->h[1];
    u32 c = ctx->h[2];
    u32 d = ctx->h[3];
    u32 e = ctx->h[4];
    int t;

    for (t = 0; t < 16; t++) {
        w[t] = ((u32*)ctx->block)[t];
    }

    for (t = 0; t < 20; t++) {
        SHA1_STEP(t, (b & c) | (~b & d), 0x5A827999);
    }
    for (; t < 40; t++) {
        SHA1_STEP(t, b ^ c ^ d, 0x6ED9EBA1);
    }
    for (; t < 60; t++) {
        SHA1_STEP(t, (b & c) | (b & d) | (c & d), 0x8F1BBCDC);
    }
    for (; t < 80; t++) {
        SHA1_STEP(t, b ^ c ^ d, 0xCA62C1D6);
    }

    ctx->h[0] += a;
    ctx->h[1] += b;
    ctx->h[2] += c;
    ctx->h[3] += d;
    ctx->h[4] += e;
}
