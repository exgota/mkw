#ifndef MSL_MATH_DOUBLE_H
#define MSL_MATH_DOUBLE_H
#include <types.h>
#ifdef __cplusplus
extern "C" {
#endif


double atan(double x);
double ceil(double x);
double copysign(double x, double y);
double cos(double x);
double floor(double x);
double frexp(double x, int* eptr);
double ldexp(double value, int exp);
double modf(double x, double* iptr);
double sin(double x);
double tan(double x);
double acos(double x);
double asin(double x);
double atan2(double y, double x);
double fmod(double x, double y);
double pow(double x, double y);
double sqrt(double x);
double log(double x);

#ifndef __MWERKS__
#define _MSL_MATH_DOUBLE_INLINE static inline
#else
#define _MSL_MATH_DOUBLE_INLINE inline
#endif

_MSL_MATH_DOUBLE_INLINE float acosf(float x) {
    return acos(x);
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

float sqrtf(float x);

_MSL_MATH_DOUBLE_INLINE float tanf(float x) {
    return tan(x);
}
_MSL_MATH_DOUBLE_INLINE float floorf(float x) {
    return floor(x);
}
_MSL_MATH_DOUBLE_INLINE float fmodf(float x, float y) {
    return fmod(x, y);
}

_MSL_MATH_DOUBLE_INLINE float modff(float x, float* iptr) {
    float frac;
    double intg;

    x = (double)x;
    frac = modf(x, &intg);
    *iptr = intg;

    return frac;
}

#undef _MSL_MATH_DOUBLE_INLINE

float fabsf(float);

#ifdef __cplusplus
}
#endif
#endif
