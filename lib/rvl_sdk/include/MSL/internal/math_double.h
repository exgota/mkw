#ifndef MSL_MATH_DOUBLE_H
#define MSL_MATH_DOUBLE_H
#include <types.h>

#include <internal/fdlibm_public.h>
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __MWERKS__
#define _MSL_MATH_DOUBLE_INLINE static inline
#else
#define _MSL_MATH_DOUBLE_INLINE inline
#endif

_MSL_MATH_DOUBLE_INLINE float acosf(float x) {
    return acos(x);
}
_MSL_MATH_DOUBLE_INLINE float asinf(float x) {
    return asin(x);
}
_MSL_MATH_DOUBLE_INLINE float atan2f(float x, float y) {
    return atan2(x, y);
}
_MSL_MATH_DOUBLE_INLINE float ceilf(float x) {
    return ceil(x);
}
_MSL_MATH_DOUBLE_INLINE float cosf(float x) {
    return cos(x);
}
_MSL_MATH_DOUBLE_INLINE float sinf(float x) {
    return sin(x);
}
_MSL_MATH_DOUBLE_INLINE float sqrtf(float x) {
    return sqrt(x);
}
_MSL_MATH_DOUBLE_INLINE float tanf(float x) {
    return tan(x);
}
_MSL_MATH_DOUBLE_INLINE float floorf(float x) {
    return floor(x);
}
_MSL_MATH_DOUBLE_INLINE float fmodf(float x, float y) {
    return fmod(x, y);
}

_MSL_MATH_DOUBLE_INLINE float ldexpf(float value, int exp) {
    return ldexp(value, exp);
}

_MSL_MATH_DOUBLE_INLINE float modff(float x, float* iptr) {
    float frac;
    double intg;

    frac = modf(x, &intg);
    *iptr = intg;

    return frac;
}

_MSL_MATH_DOUBLE_INLINE float fabsf(float x) {
    return __fabs(x);
}

#undef _MSL_MATH_DOUBLE_INLINE

#ifdef __cplusplus
}
#endif
#endif
