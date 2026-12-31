#pragma once

#include <rk_types.h>

#include "mathCast.hpp"

namespace nw4r {
namespace math {

namespace detail {
struct SinCosSample {
  f32 sin_val;
  f32 cos_val;
  f32 sin_delta;
  f32 cos_delta;
};

extern const SinCosSample gSinCosTbl[256 + 1];
} // namespace detail

// PAL 0x80085110
f32 SinFIdx(f32 fidx);

// PAL 0x80085180
f32 CosFIdx(f32 fidx);

// PAL 0x800851e0
void SinCosFIdx(MWREG f32*, MWREG f32*, MWREG f32);

inline f32 SinDeg(f32 deg) { return SinFIdx(deg * (256.0f / 360.0f)); }
inline f32 CosDeg(f32 deg) { return CosFIdx(deg * (256.0f / 360.0f)); }

inline f32 SinRad(f32 rad) { return SinFIdx(rad * (128.0f / 3.14159265358979323846f)); }
inline f32 CosRad(f32 rad) { return CosFIdx(rad * (128.0f / 3.14159265358979323846f)); }

inline void SinCosDeg(f32* pSin, f32* pCos, f32 deg) {
  SinCosFIdx(pSin, pCos, deg * (256.0f / 360.0f));
}

// Angles as fractions of 0x10000
inline f32 SinIdx(u16 idx) { return SinFIdx((1.0f / 256.0f) * u16_to_f32(idx)); }

inline void SinCosIdx(f32* pSin, f32* pCos, u16 idx) {
  SinCosFIdx(pSin, pCos, (1.0f / 256.0f) * u16_to_f32(idx));
}

// PAL 0x80085250
f32 AtanFIdx(f32);

// PAL: 0x800853c0
f32 Atan2FIdx(f32, f32);

inline f32 Atan2Deg(f32 y, f32 x) { return (360.0f / 256.0f) * Atan2FIdx(y, x); }

} // namespace math
} // namespace nw4r
