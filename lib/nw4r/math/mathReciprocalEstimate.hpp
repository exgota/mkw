#pragma once

// The PowerPC `fres` and `frsqrte` instructions for compilers that don't target the Wii's CPU.
// Lookup tables adapted from Kinoko (MIT, Copyright (c) 2022-2026 vabold), source/egg/math/Math.hh

#if defined(__has_include)
#if __has_include(<stdint.h>)
#include <stdint.h>
#define NW4R_MATH_HAS_STDINT 1
#endif
#else
#include <stdint.h>
#define NW4R_MATH_HAS_STDINT 1
#endif
#include <string.h>

namespace nw4r {
namespace math {
namespace detail {

#ifndef NW4R_MATH_HAS_STDINT
#ifdef __INT32_TYPE__
typedef __INT32_TYPE__ int32_t;
typedef __UINT32_TYPE__ uint32_t;
typedef __INT64_TYPE__ int64_t;
typedef __UINT64_TYPE__ uint64_t;
#else
typedef int int32_t;
typedef unsigned int uint32_t;
typedef long long int64_t;
typedef unsigned long long uint64_t;
#endif
#endif

// One entry for each value of the top five mantissa bits
struct ReciprocalEstimateEntry {
    int32_t base;  // Estimate at the start of the entry's range
    int32_t slope; // Decrease for each step of the next ten mantissa bits
};

// Estimates 1 / x to about 12 bits, exactly as the hardware does
inline float ReciprocalEstimate(float x) {
    static const ReciprocalEstimateEntry table[32] = {
        {0xFFF000, 0x3E1}, {0xF07000, 0x3A7}, {0xE1D400, 0x371}, {0xD41000, 0x340},
        {0xC71000, 0x313}, {0xBAC400, 0x2EA}, {0xAF2000, 0x2C4}, {0xA41000, 0x2A0},
        {0x999000, 0x27F}, {0x8F9400, 0x261}, {0x861000, 0x245}, {0x7D0000, 0x22A},
        {0x745800, 0x212}, {0x6C1000, 0x1FB}, {0x642800, 0x1E5}, {0x5C9400, 0x1D1},
        {0x555000, 0x1BE}, {0x4E5800, 0x1AC}, {0x47AC00, 0x19B}, {0x413C00, 0x18B},
        {0x3B1000, 0x17C}, {0x352000, 0x16E}, {0x2F5C00, 0x15B}, {0x29F000, 0x15B},
        {0x248800, 0x143}, {0x1F7C00, 0x143}, {0x1A7000, 0x12D}, {0x15BC00, 0x12D},
        {0x110800, 0x11A}, {0x0CA000, 0x11A}, {0x083800, 0x108}, {0x041800, 0x106},
    };

    uint32_t bits;
    memcpy(&bits, &x, sizeof(bits));
    const uint32_t sign = bits & 0x80000000u;
    int32_t exponent = static_cast<int32_t>((bits >> 23) & 0xFFu);
    uint32_t mantissa = bits & 0x7FFFFFu;

    if (exponent == 0xFF && mantissa != 0) {
        return x; // NaN
    }

    if (exponent == 0) {
        if (mantissa == 0) {
            bits = sign | 0x7F800000u; // 1 / 0 is infinity
            memcpy(&x, &bits, sizeof(x));
            return x;
        }

        // Normalize the denormal
        exponent = 1;
        while (!(mantissa & 0x800000u)) {
            mantissa <<= 1;
            exponent--;
        }
        mantissa &= 0x7FFFFFu;
    }

    if (exponent < -1) {
        bits = sign | 0x7F7FFFFFu; // Too large: the largest finite number
    } else if (exponent >= 253) {
        bits = sign; // Too small: zero
    } else {
        const ReciprocalEstimateEntry &entry = table[mantissa >> 18];
        const int32_t estimate =
            entry.base - entry.slope * static_cast<int32_t>((mantissa >> 8) & 0x3FFu);
        bits = sign | static_cast<uint32_t>(253 - exponent) << 23 |
               static_cast<uint32_t>(estimate) >> 1;
    }

    memcpy(&x, &bits, sizeof(x));
    return x;
}

// One entry for each value of the lowest exponent bit and top four mantissa bits
struct ReciprocalSqrtEstimateEntry {
    uint64_t base; // Estimate at the start of the entry's range
    int64_t dec;   // Change per step of the next eleven mantissa bits
};

// Rounds a double to the 25-bit mantissa precision the Wii's FPU uses for a
// single-precision multiply operand (relevant when an operand came from `frsqrte`).
inline double Force25Bit(double x) {
    uint64_t bits;
    memcpy(&bits, &x, sizeof(bits));
    bits = (bits & 0xFFFFFFFFF8000000ULL) + (bits & 0x8000000ULL);
    memcpy(&x, &bits, sizeof(x));
    return x;
}

// Estimates 1 / sqrt(x) as the PowerPC `frsqrte` instruction does (double result)
inline double ReciprocalSqrtEstimate(double val) {
    static const ReciprocalSqrtEstimateEntry table[32] = {
        {0x69FA000000000ULL, -0x15A0000000LL}, {0x5F2E000000000ULL, -0x13CC000000LL},
        {0x554A000000000ULL, -0x1234000000LL}, {0x4C30000000000ULL, -0x10D4000000LL},
        {0x43C8000000000ULL, -0x0F9C000000LL}, {0x3BFC000000000ULL, -0x0E88000000LL},
        {0x34B8000000000ULL, -0x0D94000000LL}, {0x2DF0000000000ULL, -0x0CB8000000LL},
        {0x2794000000000ULL, -0x0BF0000000LL}, {0x219C000000000ULL, -0x0B40000000LL},
        {0x1BFC000000000ULL, -0x0AA0000000LL}, {0x16AE000000000ULL, -0x0A0C000000LL},
        {0x11A8000000000ULL, -0x0984000000LL}, {0x0CE6000000000ULL, -0x090C000000LL},
        {0x0862000000000ULL, -0x0898000000LL}, {0x0416000000000ULL, -0x082C000000LL},
        {0xFFE8000000000ULL, -0x1E90000000LL}, {0xF0A4000000000ULL, -0x1C00000000LL},
        {0xE2A8000000000ULL, -0x19C0000000LL}, {0xD5C8000000000ULL, -0x17C8000000LL},
        {0xC9E4000000000ULL, -0x1610000000LL}, {0xBEDC000000000ULL, -0x1490000000LL},
        {0xB498000000000ULL, -0x1330000000LL}, {0xAB00000000000ULL, -0x11F8000000LL},
        {0xA204000000000ULL, -0x10E8000000LL}, {0x9994000000000ULL, -0x0FE8000000LL},
        {0x91A0000000000ULL, -0x0F08000000LL}, {0x8A1C000000000ULL, -0x0E38000000LL},
        {0x8304000000000ULL, -0x0D78000000LL}, {0x7C48000000000ULL, -0x0CC8000000LL},
        {0x75E4000000000ULL, -0x0C28000000LL}, {0x6FD0000000000ULL, -0x0B98000000LL},
    };

    const uint64_t kMantissaMask = 0x000FFFFFFFFFFFFFULL;
    const uint64_t kExponentMask = 0x7FF0000000000000ULL;
    const uint64_t kSignMask = 0x8000000000000000ULL;

    uint64_t bits;
    memcpy(&bits, &val, sizeof(bits));

    uint64_t mantissa = bits & kMantissaMask;
    int64_t exponent = static_cast<int64_t>(bits & kExponentMask);
    const uint64_t sign = bits & kSignMask;

    if (mantissa == 0 && exponent == 0) {
        bits = sign | kExponentMask; // 1 / sqrt(+-0) is +-infinity
        memcpy(&val, &bits, sizeof(val));
        return val;
    }

    if (exponent == static_cast<int64_t>(kExponentMask)) {
        if (mantissa == 0) {
            bits = sign ? 0x7FF8000000000000ULL : 0ULL; // -inf -> QNaN, +inf -> +0
            memcpy(&val, &bits, sizeof(val));
            return val;
        }
        return val; // NaN
    }

    if (sign != 0) {
        bits = 0x7FF8000000000000ULL; // Negative -> QNaN
        memcpy(&val, &bits, sizeof(val));
        return val;
    }

    if (exponent == 0) {
        uint32_t shift = 0;
        while ((mantissa & (1ULL << 52)) == 0) {
            mantissa <<= 1;
            shift++;
        }
        mantissa &= kMantissaMask;
        exponent -= static_cast<int64_t>(shift - 1) << 52;
    }

    const uint32_t key =
        static_cast<uint32_t>((static_cast<uint64_t>(exponent) | mantissa) >> 37);
    const uint64_t newExp =
        (static_cast<uint64_t>((0xBFCLL << 52) - exponent) >> 1) & kExponentMask;
    const ReciprocalSqrtEstimateEntry &entry = table[0x1Fu & (key >> 11)];
    const uint64_t newMantissa =
        static_cast<uint64_t>(static_cast<int64_t>(entry.base) +
                              entry.dec * static_cast<int64_t>(key & 0x7FFu));

    bits = newExp | newMantissa;
    memcpy(&val, &bits, sizeof(val));
    return val;
}

} // namespace detail
} // namespace math
} // namespace nw4r
