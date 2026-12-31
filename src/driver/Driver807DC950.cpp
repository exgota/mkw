// First part of util/MtxUtil.cpp, linked on its own. It uses the constants of that file by name.
#include <egg/math/eggMatrix.hpp>

extern "C" {
// Strings of FSqrt, one copy for the whole module.
extern const char lbl_1_data_2B00[]; // "FSqrt: Input is out of the domain."
extern const char lbl_1_data_2B24[]; // "arithmetic.h"

f32 FrSqrt(f32 x);
void VWarning(const char* file, int line, const char* format, ...);

extern const f32 lbl_1_rodata_17F68;
extern const f32 lbl_1_rodata_17F78;
extern const f32 lbl_1_rodata_17FDC;
}

#define ZERO lbl_1_rodata_17F68
#define HALF lbl_1_rodata_17F78
#define ONE lbl_1_rodata_17FDC

namespace nw4r {
namespace math {
inline f32 FSqrt(f32 x) {
  if (!(x >= ZERO)) {
    VWarning(lbl_1_data_2B24, 0x273, lbl_1_data_2B00);
  }
  return x <= ZERO ? ZERO : x * FrSqrt(x);
}
} // namespace math
} // namespace nw4r

using nw4r::math::FSqrt;
using nw4r::math::VEC3Cross;
using nw4r::math::VEC3LenSq;
using nw4r::math::VEC3Normalize;
using nw4r::math::VEC3Scale;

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
  if (ONE != scale0) {                                                                            \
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

extern "C" {

// Completes one axis to an orthogonal basis
void fn_1_2CC59C(EGG::Vector3f& axis, EGG::Matrix34f& mtx) {
  mtx.setBase(0, axis);
  EGG::Vector3f v;
  if (square(getComponent(axis, 0)) < HALF) {
    f32 x = ZERO;
    const f32 z = axis.y;
    const f32 y = -axis.z;
    v.set(x, y, z);
  } else {
    f32 z = ZERO;
    const f32 y = axis.x;
    const f32 x = -axis.y;
    v.set(x, y, z);
  }
  v.normalise();
  mtx.setBase(1, v);
  VEC3Cross(&v, &axis, &v);
  mtx.setBase(2, v);
}

void fn_1_2CC68C(EGG::Vector3f& axis, EGG::Matrix34f& mtx) {
  mtx.setBase(1, axis);
  EGG::Vector3f v;
  if (square(getComponent(axis, 1)) < HALF) {
    f32 y = ZERO;
    const f32 z = -axis.x;
    const f32 x = axis.z;
    v.set(x, y, z);
  } else {
    f32 x = ZERO;
    const f32 z = axis.y;
    const f32 y = -axis.z;
    v.set(x, y, z);
  }
  v.normalise();
  mtx.setBase(2, v);
  VEC3Cross(&v, &axis, &v);
  mtx.setBase(0, v);
}

void fn_1_2CC77C(EGG::Vector3f& axis, EGG::Matrix34f& mtx) {
  mtx.setBase(2, axis);
  EGG::Vector3f v;
  if (square(getComponent(axis, 2)) < HALF) {
    f32 z = ZERO;
    const f32 y = axis.x;
    const f32 x = -axis.y;
    v.set(x, y, z);
  } else {
    f32 y = ZERO;
    const f32 z = -axis.x;
    const f32 x = axis.z;
    v.set(x, y, z);
  }
  v.normalise();
  mtx.setBase(0, v);
  VEC3Cross(&v, &axis, &v);
  mtx.setBase(1, v);
}

void fn_1_2CC86C(EGG::Matrix34f& mtx) {
  ROTATE_COLUMNS_90(mtx, 1, 2);
}

void fn_1_2CC8AC(EGG::Matrix34f& mtx) {
  ROTATE_COLUMNS_90(mtx, 2, 0);
}

void fn_1_2CC8EC(EGG::Matrix34f& mtx) {
  ROTATE_COLUMNS_90(mtx, 0, 1);
}

void fn_1_2CC92C(EGG::Matrix34f& mtx) {
  ROTATE_COLUMNS_90(mtx, 2, 1);
}

void fn_1_2CC96C(EGG::Matrix34f& mtx) {
  ROTATE_COLUMNS_90(mtx, 0, 2);
}

void fn_1_2CC9AC(EGG::Matrix34f& mtx) {
  ROTATE_COLUMNS_90(mtx, 1, 0);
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

}
