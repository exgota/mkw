#include "PowerPC_EABI_Support/MSL_C/MSL_Common/mem_funcs.h"

#ifdef __MWERKS__
#define srcCharPtr  ((unsigned char*)pSrc)
#define destCharPtr ((unsigned char*)pDest)
#define srcLongPtr  ((unsigned long*)pSrc)
#define destLongPtr ((unsigned long*)pDest)

//unused
void __copy_mem(){
}

//unused
void __move_mem(){
}

void __copy_longs_aligned(void *pDest, const void *pSrc, unsigned long len) {
    unsigned long i = (-(unsigned long)pDest) & 3;
    srcCharPtr = ((unsigned char *)pSrc) - 1;
    destCharPtr = ((unsigned char *)pDest) - 1;
    
    if (i != 0) {
        len -= i;

        do {
            *++(destCharPtr) = *++(srcCharPtr);
        } while (--i);
    }

    srcLongPtr = ((unsigned long *)(srcCharPtr + 1)) - 1;
    destLongPtr = ((unsigned long *)(destCharPtr + 1)) - 1;

    i = len >> 5;

    if (i != 0) {
        do {
            *++(destLongPtr) = *++(srcLongPtr);
            *++(destLongPtr) = *++(srcLongPtr);
            *++(destLongPtr) = *++(srcLongPtr);
            *++(destLongPtr) = *++(srcLongPtr);
            *++(destLongPtr) = *++(srcLongPtr);
            *++(destLongPtr) = *++(srcLongPtr);
            *++(destLongPtr) = *++(srcLongPtr);
            *++(destLongPtr) = *++(srcLongPtr);
        } while (--i);
    }

    i = (len & 31) >> 2;

    if (i != 0) {
        do {
            *++(destLongPtr) = *++(srcLongPtr);
        } while (--i);
    }

    srcCharPtr = ((unsigned char *) (srcLongPtr + 1)) - 1;
    destCharPtr = ((unsigned char *) (destLongPtr + 1)) - 1;

    len &= 3;
    
    if (len != 0) {
        do
            *++(destCharPtr) = *++(srcCharPtr);
        while (--len);
    }
}

void __copy_longs_rev_aligned(void *pDest, const void *pSrc, unsigned long len) {
    unsigned long i;
    srcCharPtr = ((unsigned char *)pSrc) + len;
    destCharPtr = ((unsigned char *)pDest) + len;
    i = ((unsigned long) destCharPtr) & 3;

    if (i != 0) {
        len -= i;

        do {
            *--destCharPtr = *--srcCharPtr;
        } while(--i);
    }

    i = len >> 5;

    if (i != 0) {
        do {
            *--destLongPtr = *--srcLongPtr;
            *--destLongPtr = *--srcLongPtr;
            *--destLongPtr = *--srcLongPtr;
            *--destLongPtr = *--srcLongPtr;
            *--destLongPtr = *--srcLongPtr;
            *--destLongPtr = *--srcLongPtr;
            *--destLongPtr = *--srcLongPtr;
            *--destLongPtr = *--srcLongPtr;
        } while(--i);
    }

    i = (len & 31) >> 2;

    if (i != 0) {
        do {
            *--destLongPtr = *--srcLongPtr;
        } while(--i);
    }

    len &= 3;

    if (len != 0) {
        do {
            *--destCharPtr = *--srcCharPtr;
        } while(--len);
    }
}

void __copy_longs_unaligned(void *pDest, const void *pSrc, unsigned long len) {
    unsigned long i, v1, v2;
    unsigned int src, ls, rs;

    i = (-(unsigned long)pDest) & 3;
    srcCharPtr = ((unsigned char*)pSrc) - 1;
    destCharPtr = ((unsigned char*)pDest) - 1;

    if (i != 0) {
        len -= i;

        do {
            *++destCharPtr = *++srcCharPtr;
        } while(--i);
    }

    src = ((unsigned int)(srcCharPtr + 1)) & 3;
    ls = src << 3;
    rs = 32 - ls;

    srcCharPtr -= src;

    srcLongPtr = ((unsigned long*)(srcCharPtr + 1)) - 1;
    destLongPtr = ((unsigned long*)(destCharPtr + 1)) - 1;

    i = len >> 3;
    v1 = *++srcLongPtr;

    do {
        v2 = *++srcLongPtr;
        *++destLongPtr = (v1 << ls) | (v2 >> rs);
        v1 = *++srcLongPtr;
        *++destLongPtr = (v2 << ls) | (v1 >> rs);
    } while(--i);

    if (len & 4) {
        v2 = *++srcLongPtr;
        *++destLongPtr = (v1 << ls) | (v2 >> rs);
    }

    srcCharPtr = ((unsigned char *)(srcLongPtr + 1)) - 1;
    destCharPtr = ((unsigned char *)(destLongPtr + 1)) - 1;

    len &= 3;

    if (len != 0) {
        srcCharPtr -= 4 - src;
        do {
            *++destCharPtr = *++srcCharPtr;
        } while(--len);
    }
}

void __copy_longs_rev_unaligned(void* dst, const void* src, unsigned long n) {
    unsigned long i, v1, v2;
    unsigned int src_offset, left_shift, right_shift;
    unsigned char* cps = ((unsigned char*)src) + n;
    unsigned char* cpd = ((unsigned char*)dst) + n;

    i = ((unsigned long)cpd) & 3;
    if (i) {
        n -= i;
        do
            *--cpd = *--cps;
        while (--i);
    }

    src_offset = ((unsigned int)cps) & 3;
    left_shift = src_offset << 3;
    right_shift = 32 - left_shift;
    cps += 4 - src_offset;

    i = n >> 3;
    v1 = *--((unsigned long*)cps);
    do {
        v2 = *--((unsigned long*)cps);
        *--((unsigned long*)cpd) = (v2 << left_shift) | (v1 >> right_shift);
        v1 = *--((unsigned long*)cps);
        *--((unsigned long*)cpd) = (v1 << left_shift) | (v2 >> right_shift);
    } while (--i);

    if (n & 4) {
        v2 = *--((unsigned long*)cps);
        *--((unsigned long*)cpd) = (v2 << left_shift) | (v1 >> right_shift);
    }

    n &= 3;
    if (n) {
        cps += src_offset;
        do
            *--cpd = *--cps;
        while (--n);
    }
}
#else
void __copy_mem(void) {}
void __move_mem(void) {}

void __copy_longs_aligned(void *pDest, const void *pSrc, unsigned long len) {
    unsigned char *d = (unsigned char *)pDest;
    const unsigned char *s = (const unsigned char *)pSrc;
    while (len--) {
        *d++ = *s++;
    }
}

void __copy_longs_rev_aligned(void *pDest, const void *pSrc, unsigned long len) {
    unsigned char *d = (unsigned char *)pDest + len;
    const unsigned char *s = (const unsigned char *)pSrc + len;
    while (len--) {
        *--d = *--s;
    }
}

void __copy_longs_unaligned(void *pDest, const void *pSrc, unsigned long len) {
    __copy_longs_aligned(pDest, pSrc, len);
}

void __copy_longs_rev_unaligned(void *dst, const void *src, unsigned long n) {
    __copy_longs_rev_aligned(dst, src, n);
}
#endif
