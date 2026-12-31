typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;

static inline s32 add_bits(s32 a, s32 b) { return a + b; }

extern "C" s32 fn_1_1C7B8(u8* src, s32 nBits, u8* dest, s32 destBitOff, s32 srcBytes) {
    static const u32 sMask[9] = { 0x0, 0x1, 0x3, 0x7, 0xF, 0x1F, 0x3F, 0x7F, 0xFF };
    s32 take;
    s32 destSpace;
    s32 srcBits = srcBytes << 3;
    s32 copied;
    s32 srcBitPos;
    s32 destBit;
    u8* pDest;
    u8* pSrc;
    s32 chunk;
    s32 srcToByteEnd;

    s32 destByte = destBitOff / 8;
    srcBitPos = srcBits - nBits;
    pDest = dest + destByte;
    destBit = destBitOff - (destByte << 3);
    pSrc = src + srcBitPos / 8;

    copied = 0;
    while (copied < nBits) {
        chunk = nBits - copied;
        destSpace = 8 - destBit;
        if (chunk > destSpace) {
            chunk = destSpace;
        }

        srcToByteEnd = ((srcBits - srcBitPos - 1) & 7) + 1;
        take = srcToByteEnd;
        if (chunk < srcToByteEnd) {
            take = chunk;
        }

        s32 srcByte = *pSrc;
        s32 shift = srcToByteEnd - take;
        s32 leftover = chunk - take;
        u8 bits;
        u8 extra = 0;
        bits = ((srcByte >> shift) & sMask[take]) << ((8 - take) - destBit);
        s32 srcBitAfter = add_bits(destBit, take);

        if (leftover > 0) {
            s32 next = pSrc[1];
            extra = ((s32)(next & ~sMask[8 - leftover])) >> srcBitAfter;
        }

        destBit += chunk;
        u8 combined = bits | extra;
        u8 writeMask = sMask[destSpace] & ~sMask[8 - destBit];
        u8 destVal = *pDest;
        *pDest = (destVal & ~writeMask) | (combined & writeMask);
        pDest++;
        copied += chunk;
        srcBitPos += chunk;
        if (take >= srcToByteEnd) {
            pSrc++;
        }
        destBit = 0;
    }
    return destBitOff + nBits;
}

extern "C" s32 fn_1_1C8F0(u8* dest, s32 nBits, u8* src, s32 srcBitOff, s32 destBytes) {
    static const u32 sMask[9] = { 0x0, 0x1, 0x3, 0x7, 0xF, 0x1F, 0x3F, 0x7F, 0xFF };
    s32 take;
    s32 destSpace;
    u8* pSrc = src;
    s32 copied;
    s32 destBit;
    u8* pDest;
    s32 chunk;
    s32 srcToByteEnd;

    s32 destBitPos = (destBytes << 3) - nBits;
    s32 destByte = destBitPos / 8;
    copied = 0;
    s32 srcByte = srcBitOff / 8;
    pDest = dest + destByte;
    destBit = destBitPos - (destByte << 3);
    pSrc += srcByte;

    while (copied < nBits) {
        chunk = nBits - copied;
        destSpace = 8 - destBit;
        if (chunk > destSpace) {
            chunk = destSpace;
        }

        srcToByteEnd = 8 - ((srcBitOff + copied) & 7);
        take = srcToByteEnd;
        if (chunk < srcToByteEnd) {
            take = chunk;
        }

        s32 srcByteVal = *pSrc;
        s32 shift = srcToByteEnd - take;
        s32 leftover = chunk - take;
        u8 bits;
        u8 extra = 0;
        bits = ((srcByteVal >> shift) & sMask[take]) << ((8 - take) - destBit);
        s32 srcBitAfter = add_bits(destBit, take);

        if (leftover > 0) {
            s32 next = pSrc[1];
            extra = ((s32)(next & ~sMask[8 - leftover])) >> srcBitAfter;
        }

        destBit += chunk;
        u8 combined = bits | extra;
        u8 writeMask = sMask[destSpace] & ~sMask[8 - destBit];
        *pDest = combined & writeMask;
        pDest++;
        copied += chunk;
        if (take >= srcToByteEnd) {
            pSrc++;
        }
        destBit = 0;
    }
    return srcBitOff + nBits;
}

extern "C" s32 fn_1_1CA14(s32 expBits, s32 mantBits, u8* dest, s32 bitOff, f32 value) {
    static const u32 sMantMask[24] = {
        0x00000000, 0x00000001, 0x00000003, 0x00000007,
        0x0000000F, 0x0000001F, 0x0000003F, 0x0000007F,
        0x000000FF, 0x000001FF, 0x000003FF, 0x000007FF,
        0x00000FFF, 0x00001FFF, 0x00003FFF, 0x00007FFF,
        0x0000FFFF, 0x0001FFFF, 0x0003FFFF, 0x0007FFFF,
        0x000FFFFF, 0x001FFFFF, 0x003FFFFF, 0x007FFFFF,
    };
    const s32 kMantShift = 23;
    const s32 kExpBias = 127;
    u8 exp;
    u32 mant;
    u32 bits = *(u32*)&value;
    exp = ((bits >> kMantShift) & 0xFF) - kExpBias;
    mant = (bits >> (kMantShift - mantBits)) & sMantMask[mantBits];
    bitOff = fn_1_1C7B8(&exp, expBits, dest, bitOff, 1);
    return fn_1_1C7B8((u8*)&mant, mantBits, dest, bitOff, 4);
}

extern "C" s32 fn_1_1CAA4(f32* out, s32 expBits, s32 mantBits, u8* src, s32 bitOff) {
    const s32 kMantShift = 23;
    const s32 kExpBias = 127;
    struct {
        u8 exp;
        u32 bits;
        u32 mant;
    } tmp;

    tmp.exp = 0;
    tmp.mant = 0;
    bitOff = fn_1_1C8F0(&tmp.exp, expBits, src, bitOff, 1);
    bitOff = fn_1_1C8F0((u8*)&tmp.mant, mantBits, src, bitOff, 4);

    tmp.bits = ((tmp.exp + kExpBias) << kMantShift) | (tmp.mant << (kMantShift - mantBits));
    *out = *(f32*)&tmp.bits;
    return bitOff;
}
