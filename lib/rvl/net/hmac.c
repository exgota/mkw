#include <rk_types.h>
#include <string.h>

extern void OSReport(const char* fmt, ...);

typedef struct NETDigestInterface {
    u32 digestLen;
    u32 blockLen;
    u32 ctxSize;
    u32 reserved;
    void (*init)(void* ctx);
    void (*update)(void* ctx, const void* data, u32 len);
    void (*getDigest)(void* ctx, void* digest);
} NETDigestInterface;

typedef struct NETHMACContext {
    NETDigestInterface iface;
    u32 keyLen;
    u8 hashCtx[0x60];
    u8 key[0x40];
} NETHMACContext;

static inline void InitPadAndHash(NETHMACContext* ctx, u8 padByte) {
    u8 pad[64];
    void* hashCtx = ctx->hashCtx;
    u32 keyLen = ctx->keyLen;
    u32 i;

    for (i = 0; i < keyLen; i++) {
        pad[i] = ctx->key[i] ^ padByte;
    }
    memset(pad + keyLen, padByte, ctx->iface.blockLen - keyLen);

    ctx->iface.init(hashCtx);
    ctx->iface.update(hashCtx, pad, ctx->iface.blockLen);
}

void NETHMACInit(NETHMACContext* ctx, const NETDigestInterface* iface, const void* key, u32 keyLen) {
    void* hashCtx = ctx->hashCtx;

    ctx->iface = *iface;

    if (ctx->iface.ctxSize > sizeof(ctx->hashCtx) || ctx->iface.blockLen > sizeof(ctx->key)) {
        OSReport("%s(%d):[warning in %s]", "hmac.c", 100, __func__);
        OSReport("specified interface needs too large workmemory.");
        OSReport("\n");
        return;
    }

    if (keyLen <= ctx->iface.blockLen) {
        memcpy(ctx->key, key, keyLen);
        ctx->keyLen = keyLen;
    } else {
        ctx->iface.init(hashCtx);
        ctx->iface.update(hashCtx, key, keyLen);
        ctx->iface.getDigest(hashCtx, ctx->key);
        ctx->keyLen = ctx->iface.digestLen;
    }

    InitPadAndHash(ctx, 0x36);
}

void NETHMACUpdate(NETHMACContext* ctx, const void* data, u32 len) {
    ctx->iface.update(ctx->hashCtx, data, len);
}

void FUN_801d2d18(NETHMACContext* ctx, void* digest) {
    u8 inner[64];
    void* hashCtx = ctx->hashCtx;

    ctx->iface.getDigest(hashCtx, inner);
    InitPadAndHash(ctx, 0x5C);
    ctx->iface.update(hashCtx, inner, ctx->iface.digestLen);
    ctx->iface.getDigest(hashCtx, digest);
}
