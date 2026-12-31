#pragma once

#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>
#include <nw4r/math/mathArithmetic.hpp>

// TODO: rename these once the files they live in are decompiled.
extern "C" {
bool ClipInfoMgr_normalizeVector(EGG::Vector3f* out, EGG::Vector3f v);
f32 fn_1_283B50(EGG::Vector3f* out, EGG::Vector3f v);
// Slows v down along nrm and along the wall.
void fn_1_2CE580(EGG::Vector3f* out, const EGG::Vector3f* v, EGG::Vector3f nrm, f32 along, f32 across,
                 f32 power);
void VWarning(const char* file, int line, const char* msg, ...);
extern const char lbl_1_data_2B00[];
extern const char lbl_1_data_2B24[];
void fn_1_2CCD4C(EGG::Matrix34f* mtx);
// Turns a towards b. t is the part of the way.
void fn_1_2CE334(EGG::Vector3f* out, const EGG::Vector3f* a, const EGG::Vector3f* b, f32 t);
void fn_1_2CE46C(const EGG::Vector3f* v, const EGG::Vector3f* nrm, EGG::Vector3f* along);
f32 fn_1_2CE4A4(const EGG::Vector3f* v, const EGG::Vector3f* nrm, EGG::Vector3f* rest);
void fn_1_2CE504(const EGG::Vector3f* v, const EGG::Vector3f* nrm, EGG::Vector3f* along,
                 EGG::Vector3f* rest);
}

extern "C" f32 FrSqrt(f32 x);

namespace Item {

// Returns false and leaves out alone if the vector is too short.
inline bool normalize(EGG::Vector3f& out, const EGG::Vector3f& v) { return ClipInfoMgr_normalizeVector(&out, v); }

// Returns the length of the vector.
inline f32 normalizeLen(EGG::Vector3f& out, const EGG::Vector3f& v) { return fn_1_283B50(&out, v); }

// Makes the axes perpendicular. Keeps the direction of z, then that of y.
inline void orthonormalize(EGG::Matrix34f& mtx) { fn_1_2CCD4C(&mtx); }

struct ItemAxes;

// quat gets the direction of the axes and yaw the part of it that is a turn around the up axis.
void splitYaw(const ItemAxes& axes, EGG::Quatf& quat, EGG::Quatf& yaw);
// The same with yaw as an angle in radians
void splitYaw(const ItemAxes& axes, EGG::Quatf& quat, f32& yaw);
// Turns the axes around their up axis.
void rotateYaw(const ItemAxes& in, ItemAxes& out, u16 angle);

// True if the points are less than 12000 apart.
inline bool isClose(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  return PSVECSquareDistance((const Vec*)&a, (const Vec*)&b) < 144000000.0f;
}

// nw4r's square root, with the check of its debug version
inline f32 checkedSqrt(f32 x) {
  if (!(x >= 0.0f)) {
    VWarning(lbl_1_data_2B24, 0x273, lbl_1_data_2B00);
  }
  return x <= 0.0f ? 0.0f : x * FrSqrt(x);
}

inline f32 clamp(f32 x, f32 low, f32 high) { return x < low ? low : x > high ? high : x; }

inline f32 max(f32 a, f32 b) {
  if (b < a) {
    return a;
  }
  return b;
}

inline f32 min(f32 a, f32 b) { return a < b ? a : b; }

inline bool isPositive(f32 x) { return x > 0.0f; }

// Maps the range x0 to x1 to the range y0 to y1.
inline f32 remap(f32 x, f32 x0, f32 x1, f32 y0, f32 y1) {
  return 0.0f == (x1 -= x0) ? y0 : y0 + (y1 - y0) * (x - x0) / x1;
}

// The value at t on the way from a to b
inline f32 lerp(f32 a, f32 b, f32 t) { return a + t * (b - a); }

inline void normalize(EGG::Vector3f& v) { ClipInfoMgr_normalizeVector(&v, v); }

// Splits v into the part along nrm and the rest.
inline void split(const EGG::Vector3f& v, const EGG::Vector3f& nrm, EGG::Vector3f& along,
                  EGG::Vector3f& rest) {
  fn_1_2CE504(&v, &nrm, &along, &rest);
}

inline void removeParallel(const EGG::Vector3f& v, const EGG::Vector3f& nrm, EGG::Vector3f& rest) {
  fn_1_2CE4A4(&v, &nrm, &rest);
}

inline void add(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b) {
  VEC3Add((nw4r::math::VEC3*)&out, (const nw4r::math::VEC3*)&a, (const nw4r::math::VEC3*)&b);
}

inline void addScaled(EGG::Vector3f& out, const EGG::Vector3f& v, f32 scale) {
  out.x += v.x * scale;
  out.y += v.y * scale;
  out.z += v.z * scale;
}

} // namespace Item
