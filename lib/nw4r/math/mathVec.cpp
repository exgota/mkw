// Adapted from the CC0 ogws decompilation (src/nw4r/math/math_types.cpp).
#include "mathTypes.hpp"

namespace nw4r {
namespace math {

VEC3* VEC3Maximize(VEC3* pOut, const VEC3* pA, const VEC3* pB) {
#ifdef __MWERKS__
  register f32 fx, fy;
  register f32 dt, work;

  fx = pA->x;
  fy = pB->x;
  dt = fx - fy;
  asm { fsel work, dt, fx, fy }
  pOut->x = work;

  fx = pA->y;
  fy = pB->y;
  dt = fx - fy;
  asm { fsel work, dt, fx, fy }
  pOut->y = work;

  fx = pA->z;
  fy = pB->z;
  dt = fx - fy;
  asm { fsel work, dt, fx, fy }
  pOut->z = work;
#else
  const f32 ax = pA->x, bx = pB->x;
  const f32 ay = pA->y, by = pB->y;
  const f32 az = pA->z, bz = pB->z;
  pOut->x = (ax - bx) >= 0.0f ? ax : bx;
  pOut->y = (ay - by) >= 0.0f ? ay : by;
  pOut->z = (az - bz) >= 0.0f ? az : bz;
#endif

  return pOut;
}

VEC3* VEC3Minimize(VEC3* pOut, const VEC3* pA, const VEC3* pB) {
#ifdef __MWERKS__
  register f32 fx, fy;
  register f32 dt, work;

  fx = pA->x;
  fy = pB->x;
  dt = fy - fx;
  asm { fsel work, dt, fx, fy }
  pOut->x = work;

  fx = pA->y;
  fy = pB->y;
  dt = fy - fx;
  asm { fsel work, dt, fx, fy }
  pOut->y = work;

  fx = pA->z;
  fy = pB->z;
  dt = fy - fx;
  asm { fsel work, dt, fx, fy }
  pOut->z = work;
#else
  const f32 ax = pA->x, bx = pB->x;
  const f32 ay = pA->y, by = pB->y;
  const f32 az = pA->z, bz = pB->z;
  pOut->x = (bx - ax) >= 0.0f ? ax : bx;
  pOut->y = (by - ay) >= 0.0f ? ay : by;
  pOut->z = (bz - az) >= 0.0f ? az : bz;
#endif

  return pOut;
}

} // namespace math
} // namespace nw4r
