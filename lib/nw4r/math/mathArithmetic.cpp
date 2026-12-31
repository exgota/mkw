// Adapted from the CC0 ogws decompilation (src/nw4r/math/math_arithmetic.cpp).
#include <rk_types.h>
#include "mathCast.hpp"

namespace nw4r {
namespace math {

struct ExpSample {
    f32 exp_val;
    f32 exp_delta;
};

struct LogSample {
    f32 log_val;
    f32 log_delta;
};

} // namespace math
} // namespace nw4r

extern "C" {
extern nw4r::math::ExpSample lbl_80273838[];
extern nw4r::math::LogSample lbl_80273940[];
}

namespace nw4r {
namespace math {
namespace {

const f32 LN_2 = 0.69314718056f;

inline u32 F32AsU32(f32 x) {
    return *reinterpret_cast<u32*>(&x);
}

inline f32 U32AsF32(u32 x) {
    return *reinterpret_cast<f32*>(&x);
}

inline s32 FGetExpPart(f32 x) {
    s32 s = F32AsU32(x);
    return ((s >> 23) & 0xFF) - 127;
}

inline f32 FGetMantPart(f32 x) {
    u32 u = F32AsU32(x);
    return U32AsF32((u & 0x807FFFFF) | 0x3F800000);
}

f32 FExpLn2(f32 x) {
    f32 fidx = (16.0f / LN_2) * (LN_2 + x);
    u16 whole = f32_to_u16(fidx);
    f32 frac = fidx - u16_to_f32(whole);
    return lbl_80273838[whole].exp_val + frac * lbl_80273838[whole].exp_delta;
}

f32 FLog1_2(f32 x) {
    f32 fidx = 256.0f * (x - 1.0f);
    u16 whole = f32_to_u16(fidx);
    f32 frac = fidx - u16_to_f32(whole);
    return lbl_80273940[whole].log_val + frac * lbl_80273940[whole].log_delta;
}

} // namespace

namespace detail {

f32 FExp(f32 x) {
    s16 k = F32ToS16((1.0f / LN_2) * x);
    f32 kf = S16ToF32(k);
    f32 expxn = FExpLn2(x - LN_2 * kf);
    u32 expx = F32AsU32(expxn);
    return U32AsF32(((k << 23) + expx) & 0x7FFFFFFF);
}

f32 FLog(f32 x) {
    s32 exp = FGetExpPart(x);
    f32 xn = FGetMantPart(x);
    f32 kf = S16ToF32(exp);
    f32 logxn = FLog1_2(xn);
    return logxn + LN_2 * kf;
}

} // namespace detail

extern "C" f32 FrSqrt(register f32 x) {
    register f32 rsqrt;
    register f32 c_half = 0.5f, c_three = 3.0f;
    register f32 work0, work1;
#ifdef __CWCC__
    asm {
        frsqrte rsqrt, x
        fmuls work0, rsqrt, rsqrt
        fmuls work1, rsqrt, c_half
        fnmsubs work0, work0, x, c_three
        fmuls work1, work0, work1
    }
#else
    work1 = 1.0f;
#endif
    return work1;
}

extern "C" f32 lbl_80085070(f32 p1, f32 t1, f32 p2, f32 t2, f32 s) {
    f32 ss = s * s;
    f32 s2_s = ss - s;
    f32 s3_s2 = s2_s * s;
    f32 s3_2s2_s = s3_s2 - s2_s;
    f32 h = ss - 2.0f * s3_s2;
    return p1 - h * p1 + h * p2 + s3_2s2_s * t1 + s3_s2 * t2;
}

u32 CntBit1(u32 x) {
    x = x - ((x >> 1) & 0x55555555);
    x = (x & 0x33333333) + ((x >> 2) & 0x33333333);
    x = (x + (x >> 4)) & 0x0F0F0F0F;
    x = x + (x >> 8);
    x = x + (x >> 16);
    return x & 0x3F;
}

} // namespace math
} // namespace nw4r
