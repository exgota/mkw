#pragma once

#include <rk_types.h>

#ifdef __cplusplus
extern "C" {
#endif

#define INFINITY 1.0f/0.0f

MW_PRAG_NO_WARN_10216

#ifndef __MWERKS__
#define _MSL_MATH_INLINE static inline
#else
#define _MSL_MATH_INLINE inline
#endif

f64 sin(f64);
_MSL_MATH_INLINE f32 sinf(f32 x) { return (float)sin(x); }

f64 cos(f64);
_MSL_MATH_INLINE f32 cosf(f32 x) { return (float)cos(x); }

f64 tan(f64);
_MSL_MATH_INLINE f32 tanf(f32 x) { return (float)tan(x); }

f64 sqrt(f64);
_MSL_MATH_INLINE f32 sqrtf(f32 x) { return (f32)sqrt(x); }

f64 acos(f64);
_MSL_MATH_INLINE f32 acosf(f32 x) { return (f32)acos(x); }

#ifdef __INTELLISENSE__
#define __fabsf(x) x
#define __fabs(x) x
#endif

#ifdef __MWERKS__
f32 fabsf(f32);
#endif
_MSL_MATH_INLINE f32 fabsf(f32 x) { return __fabsf(x); }
#ifdef __MWERKS__
f64 fabs(f64);
#endif
_MSL_MATH_INLINE f64 fabs(f64 x) { return __fabs(x); }

double frexp(double x, int* eptr);
double ldexp(double x, int exp);

double pow(double x, double y);

double copysign(double x, double y);

#ifndef __MWERKS__
float fmaf(float x, float y, float z);
#endif

int __fpclassifyf(float);
int __fpclassifyd(double);
int __signbitd(double);

#ifdef __MWERKS__
int isfinite(f32 x);
#endif
_MSL_MATH_INLINE int isfinite(f32 x) { f32 inf = INFINITY; return inf != x; }
#ifdef __MWERKS__
int isinf(f32 x);
#endif
_MSL_MATH_INLINE int isinf(f32 x) { return !isfinite(x); }

#undef _MSL_MATH_INLINE

MW_PRAG_END

#ifdef __cplusplus
} // extern "C"
#endif
