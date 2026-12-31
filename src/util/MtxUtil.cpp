// Math helpers. This is the whole original file, 0x807DC950 to 0x807DF808. Its first functions (up to
// fn_1_2CDE24) are linked from driver/Driver807DC950.cpp, because five functions of this file need a
// compiler that keeps stores a later store overwrites.
#include "util/MtxUtil.hpp"

#include <stdio.h>

#include <nw4r/math/mathTriangular.hpp>

#include "egg/math/eggQuat.hpp"
#include "system/RaceManager.hpp"

extern "C" {
// Strings of FSqrt, one copy for the whole module.
extern const char lbl_1_data_2B00[]; // "FSqrt: Input is out of the domain."
extern const char lbl_1_data_2B24[]; // "arithmetic.h"

f32 FrSqrt(f32 x);
void VWarning(const char* file, int line, const char* format, ...);

// Normalises v into out and returns the length
f32 ClipInfoMgr_normalizeVector(EGG::Vector3f* out, EGG::Vector3f v);
f32 fn_1_283B50(EGG::Vector3f* out, EGG::Vector3f v);
}

#ifdef __MWERKS__
typedef struct __va_list_struct {
  char gpr;
  char fpr;
  char reserved[2];
  char* input_arg_area;
  char* reg_save_area;
} __va_list[1];
#else
typedef __builtin_va_list __va_list;
#endif

#define NW4R_QNAN (-(0.0f / 0.0f))

namespace nw4r {
namespace math {
namespace detail {
f32 FExp(f32 x);
f32 FLog(f32 x);
} // namespace detail

inline f32 FSqrt(f32 x) {
  if (!(x >= 0.0f)) {
    VWarning(lbl_1_data_2B24, 0x273, lbl_1_data_2B00);
  }
  return x <= 0.0f ? 0.0f : x * FrSqrt(x);
}

inline f32 FExp(f32 x) { return detail::FExp(x); }

inline f32 FLog(f32 x) {
  if (!(x > 0.0f)) {
    VWarning("arithmetic.h", 0x127, "FLog: Input is out of the domain.");
  }
  return x > 0.0f ? detail::FLog(x) : NW4R_QNAN;
}
} // namespace math
} // namespace nw4r

using nw4r::math::FSqrt;
using nw4r::math::VEC3Add;
using nw4r::math::VEC3Cross;
using nw4r::math::VEC3Dot;
using nw4r::math::VEC3LenSq;
using nw4r::math::VEC3Normalize;
using nw4r::math::VEC3Scale;
using nw4r::math::VEC3Sub;

static inline f32 square(f32 x) { return x * x; }

static inline f32 getComponent(const EGG::Vector3f& v, int index) { return (&v.x)[index]; }

static inline void orthoBasis(EGG::Matrix34f& mtx, int c0, int c1, int c2, bool flip) {
  EGG::Vector3f b;
  EGG::Vector3f a;
  mtx.getBase(c0, a);
  VEC3Normalize(&a, &a);
  mtx.setBase(c0, a);
  mtx.getBase(c1, b);
  if (!flip) {
    VEC3Cross(&b, &a, &b);
  } else {
    VEC3Cross(&b, &b, &a);
  }
  VEC3Normalize(&b, &b);
  mtx.setBase(c2, b);
  if (!flip) {
    VEC3Cross(&b, &b, &a);
  } else {
    VEC3Cross(&b, &a, &b);
  }
  mtx.setBase(c1, b);
}

// Rotates the columns by 90 degrees: (a, b) becomes (b, -a)
#define ROTATE_COLUMNS_90(mtx, a, b)                                                              \
  f32 t;                                                                                          \
  t = mtx.mtx[0][a];                                                                              \
  mtx.mtx[0][a] = mtx.mtx[0][b];                                                                  \
  mtx.mtx[0][b] = -t;                                                                             \
  t = mtx.mtx[1][a];                                                                              \
  mtx.mtx[1][a] = mtx.mtx[1][b];                                                                  \
  mtx.mtx[1][b] = -t;                                                                             \
  t = mtx.mtx[2][a];                                                                              \
  mtx.mtx[2][a] = mtx.mtx[2][b];                                                                  \
  mtx.mtx[2][b] = -t;

// Makes the columns of mtx orthogonal, keeps the direction of the first axis and scales the columns.
// Macros, because the original has these bodies directly in the functions.
#define RIGHT_HANDED(out, a, b) VEC3Cross(out, a, b)
#define LEFT_HANDED(out, a, b) VEC3Cross(out, b, a)
#define SCALE_ORTHO_BASIS(mtx, scale0, scale1, scale2, axis0, axis1, axis2, CROSS)                \
  EGG::Vector3f v0;                                                                               \
  EGG::Vector3f v1;                                                                               \
  EGG::Vector3f v2;                                                                               \
  mtx.getBase(axis0, v0);                                                                         \
  const f32 len0 = scale0 * VEC3LenSq(&v0);                                                       \
  mtx.getBase(axis1, v1);                                                                         \
  const f32 len1 = scale1 * VEC3LenSq(&v1);                                                       \
  mtx.getBase(axis2, v2);                                                                         \
  const f32 len2 = scale2 * VEC3LenSq(&v2);                                                       \
  if (1.0f != scale0) {                                                                           \
    VEC3Scale(&v0, &v0, FSqrt(scale0));                                                           \
    mtx.setBase(axis0, v0);                                                                       \
  }                                                                                               \
  CROSS(&v2, &v0, &v1);                                                                           \
  f32 len = VEC3LenSq(&v2);                                                                       \
  if (len != len2) {                                                                              \
    VEC3Scale(&v2, &v2, FSqrt(len2 / len));                                                       \
  }                                                                                               \
  mtx.setBase(axis2, v2);                                                                         \
  CROSS(&v1, &v2, &v0);                                                                           \
  len = len0 * len2;                                                                              \
  if (len != len1) {                                                                              \
    VEC3Scale(&v1, &v1, FSqrt(len1 / len));                                                       \
  }                                                                                               \
  mtx.setBase(axis1, v1);

// Rotates the matrix around one of its own axes. The angle is in radians.
#define ROTATE_AROUND_AXIS(mtx, angle)                                                            \
  f32 sin, cos;                                                                                   \
  nw4r::math::SinCosFIdx(&sin, &cos, 40.743664f * angle);                                         \
  EGG::Vector3f v1;                                                                               \
  EGG::Vector3f v2;                                                                               \
  mtx.getBase(axes[1], v1);                                                                       \
  mtx.getBase(axes[0], v2);                                                                       \
  EGG::Vector3f sin1 = v1;                                                                        \
  EGG::Vector3f sin2 = v2;                                                                        \
  VEC3Scale(&v1, &v1, cos);                                                                       \
  VEC3Scale(&sin2, &sin2, sin);                                                                   \
  VEC3Scale(&sin1, &sin1, sin);                                                                   \
  VEC3Add(&v1, &v1, &sin2);                                                                       \
  VEC3Scale(&v2, &v2, cos);                                                                       \
  VEC3Sub(&v2, &v2, &sin1);                                                                       \
  mtx.setBase(axes[1], v1);                                                                       \
  mtx.setBase(axes[0], v2);

static inline f32 projectAndReject(const EGG::Vector3f& v, const EGG::Vector3f& normal,
                                   EGG::Vector3f& along, EGG::Vector3f& rest) {
  const f32 dot = VEC3Dot(&v, &normal);
  const EGG::Vector3f tmp = v;
  VEC3Scale(&along, &normal, dot);
  VEC3Sub(&rest, &tmp, &along);
  return dot;
}

// The original file starts with an unused function that the linker dropped, leaving only its 0.0f
// constant at .rodata:0x0. This weak copy is discarded in favor of StaticRAuto2AD400.cpp.
namespace Field {
struct DrivableColInfo {
  void* drivable;
  EGG::Vector3f distance;
  u32 flags;
  void reset();
};
__declspec(weak) void DrivableColInfo::reset() {
  drivable = 0;
  distance.x = 0.0f;
  flags &= ~1;
}
} // namespace Field

extern "C" {

// Completes one axis to an orthogonal basis
void fn_1_2CC59C(EGG::Vector3f& axis, EGG::Matrix34f& mtx) {
  static const int axes[3] = {2, 1, 0};
  mtx.setBase(axes[2], axis);
  EGG::Vector3f v;
  if (square(getComponent(axis, axes[2])) < 0.5f) {
    f32 x = 0.0f;
    const f32 z = axis.y;
    const f32 y = -axis.z;
    v.set(x, y, z);
  } else {
    f32 z = 0.0f;
    const f32 y = axis.x;
    const f32 x = -axis.y;
    v.set(x, y, z);
  }
  v.normalise();
  mtx.setBase(axes[1], v);
  VEC3Cross(&v, &axis, &v);
  mtx.setBase(axes[0], v);
}

void fn_1_2CC68C(EGG::Vector3f& axis, EGG::Matrix34f& mtx) {
  static const int axes[3] = {0, 2, 1};
  mtx.setBase(axes[2], axis);
  EGG::Vector3f v;
  if (square(getComponent(axis, axes[2])) < 0.5f) {
    f32 y = 0.0f;
    const f32 z = -axis.x;
    const f32 x = axis.z;
    v.set(x, y, z);
  } else {
    f32 x = 0.0f;
    const f32 z = axis.y;
    const f32 y = -axis.z;
    v.set(x, y, z);
  }
  v.normalise();
  mtx.setBase(axes[1], v);
  VEC3Cross(&v, &axis, &v);
  mtx.setBase(axes[0], v);
}

void fn_1_2CC77C(EGG::Vector3f& axis, EGG::Matrix34f& mtx) {
  static const int axes[3] = {1, 0, 2};
  mtx.setBase(axes[2], axis);
  EGG::Vector3f v;
  if (square(getComponent(axis, axes[2])) < 0.5f) {
    f32 z = 0.0f;
    const f32 y = axis.x;
    const f32 x = -axis.y;
    v.set(x, y, z);
  } else {
    f32 y = 0.0f;
    const f32 z = -axis.x;
    const f32 x = axis.z;
    v.set(x, y, z);
  }
  v.normalise();
  mtx.setBase(axes[1], v);
  VEC3Cross(&v, &axis, &v);
  mtx.setBase(axes[0], v);
}

void fn_1_2CC86C(EGG::Matrix34f& mtx) {
  static const int axes[3] = {2, 1, 0};
  ROTATE_COLUMNS_90(mtx, axes[1], axes[0]);
}

void fn_1_2CC8AC(EGG::Matrix34f& mtx) {
  static const int axes[3] = {0, 2, 1};
  ROTATE_COLUMNS_90(mtx, axes[1], axes[0]);
}

void fn_1_2CC8EC(EGG::Matrix34f& mtx) {
  static const int axes[3] = {1, 0, 2};
  ROTATE_COLUMNS_90(mtx, axes[1], axes[0]);
}

void fn_1_2CC92C(EGG::Matrix34f& mtx) {
  static const int axes[3] = {2, 1, 0};
  ROTATE_COLUMNS_90(mtx, axes[0], axes[1]);
}

void fn_1_2CC96C(EGG::Matrix34f& mtx) {
  static const int axes[3] = {0, 2, 1};
  ROTATE_COLUMNS_90(mtx, axes[0], axes[1]);
}

void fn_1_2CC9AC(EGG::Matrix34f& mtx) {
  static const int axes[3] = {1, 0, 2};
  ROTATE_COLUMNS_90(mtx, axes[0], axes[1]);
}

void fn_1_2CC9EC(EGG::Matrix34f& mtx) { orthoBasis(mtx, 0, 1, 2, false); }
void fn_1_2CCAC4(EGG::Matrix34f& mtx) { orthoBasis(mtx, 1, 2, 0, false); }
void fn_1_2CCB9C(EGG::Matrix34f& mtx) { orthoBasis(mtx, 2, 0, 1, false); }
void fn_1_2CCC74(EGG::Matrix34f& mtx) { orthoBasis(mtx, 1, 0, 2, true); }
void fn_1_2CCD4C(EGG::Matrix34f& mtx) { orthoBasis(mtx, 2, 1, 0, true); }
void fn_1_2CCE24(EGG::Matrix34f& mtx) { orthoBasis(mtx, 0, 2, 1, true); }

void fn_1_2CCEFC(EGG::Matrix34f& mtx, EGG::Vector3f& scale) {
  SCALE_ORTHO_BASIS(mtx, scale.x, scale.y, scale.z, 0, 1, 2, RIGHT_HANDED);
}

void fn_1_2CD204(EGG::Matrix34f& mtx, EGG::Vector3f& scale) {
  SCALE_ORTHO_BASIS(mtx, scale.y, scale.z, scale.x, 1, 2, 0, RIGHT_HANDED);
}

void fn_1_2CD50C(EGG::Matrix34f& mtx, EGG::Vector3f& scale) {
  SCALE_ORTHO_BASIS(mtx, scale.z, scale.x, scale.y, 2, 0, 1, RIGHT_HANDED);
}

void fn_1_2CD814(EGG::Matrix34f& mtx, EGG::Vector3f& scale) {
  SCALE_ORTHO_BASIS(mtx, scale.y, scale.x, scale.z, 1, 0, 2, LEFT_HANDED);
}

void fn_1_2CDB1C(EGG::Matrix34f& mtx, EGG::Vector3f& scale) {
  SCALE_ORTHO_BASIS(mtx, scale.z, scale.y, scale.x, 2, 1, 0, LEFT_HANDED);
}

void fn_1_2CDE24(EGG::Matrix34f& mtx, EGG::Vector3f& scale) {
  SCALE_ORTHO_BASIS(mtx, scale.x, scale.z, scale.y, 0, 2, 1, LEFT_HANDED);
}

// Quaternion that rotates from onto to (unit vectors)
void fn_1_2CE12C(EGG::Quatf& q, const EGG::Vector3f& from, const EGG::Vector3f& to) {
  EGG::Vector3f cross;
  VEC3Cross(&cross, &from, &to);
  const f32 dot = VEC3Dot(&from, &to);
  const f32 s = FSqrt(2.0f * (1.0f + dot));
  if (s > 0.0f) {
    const f32 inv = 1.0f / s;
    q.x = cross.x * inv;
    q.y = cross.y * inv;
    q.z = cross.z * inv;
    q.w = 0.5f * s;
  } else {
    q.x = 0.0f;
    q.y = 0.0f;
    q.z = 0.0f;
    q.w = 1.0f;
  }
}

// Formats into a static buffer
const char* lim_sprintf(const char* format, ...) {
  static const int size = 0x100;
  static char buffer[size];
  __va_list args;
#ifdef __MWERKS__
  __builtin_va_info(&args);
  vsnprintf(buffer, size, format, (va_list)args);
#else
  __builtin_va_start(args, format);
  vsnprintf(buffer, size, format, args);
  __builtin_va_end(args);
#endif
  return buffer;
}

// Blend of two directions: a linear interpolation with a correction for opposite vectors
EGG::Vector3f fn_1_2CE334(const EGG::Vector3f& from, const EGG::Vector3f& to, f32 t) {
  const f32 d = -VEC3Dot(&from, &to);
  f32 t1 = (1.0f - d) * t;
  if (t1 > 1.0f) {
    t1 = 1.0f;
  }
  f32 t0 = 1.0f - t1;
  f32 k = 0.5f * (t1 * t0);
  k = (1.0f + d) * k;
  t1 += k;
  t0 += k;
  EGG::Vector3f out;
  EGG::Vector3f tmp;
  VEC3Scale(&out, &from, t0);
  VEC3Scale(&tmp, &to, t1);
  VEC3Add(&out, &out, &tmp);
  return out;
}

// The same blend towards the y axis
void fn_1_2CE3F4(EGG::Vector3f& v, f32 t) {
  const f32 d = -v.y;
  f32 t1 = (1.0f - d) * t;
  if (t1 > 1.0f) {
    t1 = 1.0f;
  }
  f32 t0 = 1.0f - t1;
  f32 k = 0.5f * (t1 * t0);
  k = (1.0f + d) * k;
  t0 += k;
  t1 += k;
  VEC3Scale(&v, &v, t0);
  v.y += t1;
}

// Component along normal. Returns the length along it.
f32 fn_1_2CE46C(const EGG::Vector3f& v, const EGG::Vector3f& normal, EGG::Vector3f& along) {
  const f32 dot = VEC3Dot(&v, &normal);
  VEC3Scale(&along, &normal, dot);
  return dot;
}

// Component perpendicular to normal
f32 fn_1_2CE4A4(const EGG::Vector3f& v, const EGG::Vector3f& normal, EGG::Vector3f& rest) {
  EGG::Vector3f along;
  const f32 dot = VEC3Dot(&v, &normal);
  VEC3Scale(&along, &normal, dot);
  VEC3Sub(&rest, &v, &along);
  return dot;
}

// Splits v into the components along and perpendicular to normal
f32 fn_1_2CE504(const EGG::Vector3f& v, const EGG::Vector3f& normal, EGG::Vector3f& along,
                 EGG::Vector3f& rest) {
  const f32 dot = VEC3Dot(&v, &normal);
  const EGG::Vector3f tmp = v;
  VEC3Scale(&along, &normal, dot);
  VEC3Sub(&rest, &tmp, &along);
  return dot;
}

// Bounce off a wall: scales the component along the wall by across, reflects the other one by along,
// and pushes away with at least minSpeed
void fn_1_2CE580(EGG::Vector3f& out, const EGG::Vector3f& v, EGG::Vector3f& normal, f32 across,
                 f32 along, f32 minSpeed) {
  bool clamped;
  if (normal.y > 0.0f) {
    normal.y = 0.0f;
    clamped = true;
  } else {
    clamped = false;
  }
  if (clamped) {
    if (fn_1_283B50(&normal, normal) <= 0.0f) {
      out = v;
      return;
    }
  }
  EGG::Vector3f proj;
  projectAndReject(v, normal, proj, out);
  VEC3Scale(&out, &out, across);
  VEC3Scale(&proj, &proj, -along);
  const f32 speedSq = proj.x * proj.x + proj.z * proj.z;
  bool slow = speedSq < minSpeed * minSpeed;
  if (slow) {
    VEC3Scale(&proj, &normal, minSpeed);
  }
  VEC3Add(&out, &out, &proj);
}

// World to local position
EGG::Vector3f fn_1_2CE770(const EGG::Matrix34f& mtx, const EGG::Vector3f& v) {
  EGG::Vector3f d(v.x - mtx.mtx[0][3], v.y - mtx.mtx[1][3], v.z - mtx.mtx[2][3]);
  EGG::Vector3f out;
  out.x = d.x * mtx.mtx[0][0] + d.y * mtx.mtx[1][0] + d.z * mtx.mtx[2][0];
  out.y = d.x * mtx.mtx[0][1] + d.y * mtx.mtx[1][1] + d.z * mtx.mtx[2][1];
  out.z = d.x * mtx.mtx[0][2] + d.y * mtx.mtx[1][2] + d.z * mtx.mtx[2][2];
  return out;
}

// Applies to v the rotation that takes from onto to
void fn_1_2CE818(const EGG::Vector3f& from, const EGG::Vector3f& to, const EGG::Vector3f& v,
                 EGG::Vector3f& out) {
  const f32 dot = VEC3Dot(&from, &to);
  if (dot < -1.0f) {
    VEC3Scale(&out, &v, -1.0f);
    return;
  }
  EGG::Vector3f tmp;
  VEC3Cross(&tmp, &from, &to);
  VEC3Scale(&out, &tmp, VEC3Dot(&v, &tmp) / (1.0f + dot));
  VEC3Cross(&tmp, &tmp, &v);
  VEC3Add(&out, &out, &tmp);
  VEC3Scale(&tmp, &v, dot);
  VEC3Add(&out, &out, &tmp);
}

void PSMTXRotRad_807DED14(EGG::Matrix34f& mtx, f32 angle) {
  static const int axes[3] = {2, 1, 0};
  ROTATE_AROUND_AXIS(mtx, angle);
}

void fn_1_2CEAD8(EGG::Matrix34f& mtx, f32 angle) {
  static const int axes[3] = {0, 2, 1};
  ROTATE_AROUND_AXIS(mtx, angle);
}

}

void rotateMtxZ(EGG::Matrix34f& mtx, f32 angle) {
  static const int axes[3] = {1, 0, 2};
  ROTATE_AROUND_AXIS(mtx, angle);
}

extern "C" {

// |x|^-power with the sign of x
f32 fn_1_2CEDC8(f32 power, f32 x) {
  const f32 abs = nw4r::math::FAbs(x);
  if (abs < 0.001f) {
    return 0.0f;
  }
  const f32 result = nw4r::math::FExp(1.442695f * (-power * nw4r::math::FLog(abs)));
  return x < 0.0f ? -result : result;
}

static inline f32 floor16(f32 x) {
  if (x < 0.0f) {
    x -= 1.0f;
  }
  return x;
}

#ifdef __MWERKS__
static inline s16 toS16(register f32 x) {
  f32 buffer;
  register f32* p = &buffer;
  register s16 result;
  asm {
    psq_st x, 0(p), 1, 5
    lha result, 0(p)
  }
  return result;
}
#else
static inline s16 toS16(f32 x) {
  if (!(x > -32768.0f)) {
    return -32768;
  }
  return x >= 32767.0f ? 32767 : static_cast<s16>(x);
}
#endif

static inline f32 inverseLerp(f32 x, f32 from, f32 to) { return (x - from) / (to - from); }

// Finds the two keys around x, where [begin, end] covers the keys [first, last]. Returns the
// position between them.
f32 fn_1_2CEEAC(int first, int last, int* pFrom, int* pTo, f32 begin, f32 end, f32 x) {
  const f32 range = end - begin;
  f32 index;
  if (0.0f == range) {
    index = first;
  } else {
    index = first + ((f32)last - (f32)first) * (x - begin) / range;
  }
  *pFrom = toS16(floor16(index));
  *pTo = toS16(floor16(index)) + 1;
  if (*pTo <= first) {
    *pTo = first;
    *pFrom = first;
    return 0.0f;
  }
  if (*pFrom >= last) {
    *pTo = last;
    *pFrom = last;
    return 1.0f;
  }
  return inverseLerp(index, *pFrom, *pTo);
}

// Moves a rotation towards the identity
void fn_1_2CF010(EGG::Quatf& out, const EGG::Quatf& q, f32 t) {
  PSQUATScale((const Quaternion*)&q, (Quaternion*)&out, t);
  out.w += 1.0f - t;
  PSQUATNormalize((const Quaternion*)&out, (Quaternion*)&out);
}

// Picks count different numbers below range
void fn_1_2CF07C(int range, int count, bool* used, int* out) {
  for (int i = 0; i < range; i++) {
    used[i] = false;
  }
  while (--count >= 0) {
    int pick = System::RaceManager::spInstance->random2->nextU32(range);
    for (int j = 0;; j++) {
      if (!used[j] && --pick < 0) {
        used[j] = true;
        range--;
        out[count] = j;
        break;
      }
    }
  }
}

// Normalises the three axes
void fn_1_2CF1B8(EGG::Matrix34f& mtx) {
  EGG::Vector3f v;
  mtx.getBase(0, v);
  ClipInfoMgr_normalizeVector(&v, v);
  mtx.setBase(0, v);
  mtx.getBase(1, v);
  ClipInfoMgr_normalizeVector(&v, v);
  mtx.setBase(1, v);
  mtx.getBase(2, v);
  ClipInfoMgr_normalizeVector(&v, v);
  mtx.setBase(2, v);
}

// Direction of v with its height replaced by y (unit vector)
void fn_1_2CF2DC(EGG::Vector3f& out, const EGG::Vector3f& v, f32 y) {
  const f32 x = v.x;
  const f32 z = v.z;
  const f32 lenSq = x * x + z * z;
  if (lenSq > 0.0f) {
    const f32 ratio = (1.0f - y * y) / lenSq;
    const f32 scale = FSqrt(ratio);
    const f32 x = v.x * scale;
    const f32 z = v.z * scale;
    out.set(x, y, z);
  } else {
    out.set(0.0f, y > 0.0f ? 1.0f : -1.0f, 0.0f);
  }
}

// Exponential approach: 1 - e^(-x / scale)
f32 fn_1_2CF400(f32 scale, f32 x) {
  if (x > 16.0f * scale) {
    return 1.0f;
  }
  return 1.0f - nw4r::math::FExp(-x / scale);
}

}
