#pragma once

// C versions of the PowerPC intrinsics that MWCC has built in, for all other compilers.
// This header has no includes, because the library trees that use it have their own types.
// A port that brings its own versions defines HOST_INTRINSICS_PROVIDED.

#if !defined(__MWERKS__) && !defined(HOST_INTRINSICS_PROVIDED)

static inline int __cntlzw(unsigned int x) {
    if (x == 0) {
        return 32;
    }
#if defined(__clang__) || defined(__GNUC__)
    return __builtin_clz(x);
#else
    int n = 0;
    while ((x & 0x80000000u) == 0) {
        x <<= 1;
        n++;
    }
    return n;
#endif
}

static inline int __abs(int x) { return x < 0 ? -x : x; }

static inline double __fabs(double x) {
#if defined(__clang__) || defined(__GNUC__)
    return __builtin_fabs(x);
#else
    return x < 0.0 ? -x : (x == 0.0 ? 0.0 : x);
#endif
}

static inline float __fabsf(float x) {
#if defined(__clang__) || defined(__GNUC__)
    return __builtin_fabsf(x);
#else
    return x < 0.0f ? -x : (x == 0.0f ? 0.0f : x);
#endif
}

static inline unsigned int __host_ppc_mask(int mb, int me) {
    unsigned int start = 0xFFFFFFFFu >> (mb & 31);
    unsigned int end = 0xFFFFFFFFu << (31 - (me & 31));
    return (mb <= me) ? (start & end) : (start | end);
}

static inline unsigned int __host_ppc_rotl32(unsigned int x, int sh) {
    unsigned int s = (unsigned int)(sh & 31);
    return s == 0 ? x : ((x << s) | (x >> (32 - s)));
}

static inline int __rlwinm(int src, int sh, int mb, int me) {
    return (int)(__host_ppc_rotl32((unsigned int)src, sh) & __host_ppc_mask(mb, me));
}

static inline int __rlwimi(int dst, int src, int sh, int mb, int me) {
    unsigned int mask = __host_ppc_mask(mb, me);
    return (int)(((unsigned int)dst & ~mask) | (__host_ppc_rotl32((unsigned int)src, sh) & mask));
}

#endif
