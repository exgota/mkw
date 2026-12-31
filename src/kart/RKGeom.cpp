#include "RKGeom.hpp"

#include <egg/math/eggMath.hpp>
#include <egg/math/eggMatrix.hpp>
#include <rvl/gx/gx.h>
#include <stddef.h>

extern "C" {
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

int vsnprintf(char* s, size_t n, const char* format, __va_list arg);
}

static inline void setMatrixBasis(EGG::Matrix34f& mtx, int col, const EGG::Vector3f& v) {
  mtx.mtx[0][col] = v.x;
  mtx.mtx[1][col] = v.y;
  mtx.mtx[2][col] = v.z;
}

static inline f32 vecLength(const EGG::Vector3f& v) {
  return EGG::Mathf::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

static inline f32 calcPlaneIntersectT(const RKPlane* plane,
                                      const EGG::Vector3f& a,
                                      const EGG::Vector3f& b) {
  f32 t = -1.0f;
  f32 da = plane->normal.dot(a);
  f32 db = plane->normal.dot(b);
  if (da == db) {
    return t;
  }
  t = -(db + plane->dist) / (da - db);
  return t;
}

static inline void calcPlaneLerp(EGG::Vector3f& out,
                                 const EGG::Vector3f& a,
                                 const EGG::Vector3f& b,
                                 f32 t) {
  EGG::Vector3f d = b - a;
  d *= 1.0f - t;
  out.x = a.x + d.x;
  out.y = a.y + d.y;
  out.z = a.z + d.z;
}

extern "C" {

void fn_1_9E400(EGG::Matrix34f& mtx, const EGG::Vector3f& z, const EGG::Vector3f& y) {
  EGG::Vector3f x = y.cross(z);
  x.normalise();
  EGG::Vector3f ny = z.cross(x);
  ny.normalise();
  setMatrixBasis(mtx, 0, x);
  setMatrixBasis(mtx, 1, ny);
  setMatrixBasis(mtx, 2, z);
}

void fn_1_9E51C(EGG::Matrix34f& mtx, const EGG::Vector3f& x, const EGG::Vector3f& y) {
  EGG::Vector3f z = x.cross(y);
  z.normalise();
  EGG::Vector3f ny = z.cross(x);
  ny.normalise();
  setMatrixBasis(mtx, 0, x);
  setMatrixBasis(mtx, 1, ny);
  setMatrixBasis(mtx, 2, z);
}

bool VEC3_perpInPlane(EGG::Vector3f& dst, const EGG::Vector3f& v,
                      const EGG::Vector3f& n, bool normalize) {
  bool ret = false;
  f32 absDot = __fabsf(EGG::Vector3f::dot(n, v));
  if (1.0f != absDot) {
    EGG::Vector3f cross = n.cross(v);
    f32 z = cross.x * n.y - cross.y * n.x;
    f32 y = cross.z * n.x - cross.x * n.z;
    f32 x = cross.y * n.z - cross.z * n.y;
    dst.set(x, y, z);
    if (normalize) {
      dst.normalise();
    }
    ret = true;
  } else {
    dst.setZero();
  }
  return ret;
}

bool fn_1_9E724(EGG::Vector3f& dst, const EGG::Vector3f& v, const EGG::Vector3f& n) {
  bool ret = false;
  if (1.0f != n.dot(v)) {
    dst.set(n.y * v.z - n.z * v.y,
            n.z * v.x - n.x * v.z,
            n.x * v.y - n.y * v.x);
    dst.normalise();
    ret = true;
  } else {
    dst.setZero();
  }
  return ret;
}

} // extern "C"

namespace RKGeom {

void projUnit(EGG::Vector3f& dst, const EGG::Vector3f& v0, const EGG::Vector3f& v1) {
  f32 dot = v1.dot(v0);
  dst.x = v1.x * dot;
  dst.y = v1.y * dot;
  dst.z = v1.z * dot;
}

void rejUnit(EGG::Vector3f& dst, const EGG::Vector3f& v0, const EGG::Vector3f& v1) {
  f32 dot = v1.dot(v0);
  dst.x = v0.x - v1.x * dot;
  dst.y = v0.y - v1.y * dot;
  dst.z = v0.z - v1.z * dot;
}

void projAndRej(EGG::Vector3f& proj, EGG::Vector3f& rej,
                const EGG::Vector3f& v0, const EGG::Vector3f& v1) {
  projUnit(proj, v0, v1);
  rej.x = v0.x - proj.x;
  rej.y = v0.y - proj.y;
  rej.z = v0.z - proj.z;
}

void f32_interpolate(f32 t, f32& dst, const f32& f1, const f32& f2) {
  f32 a = f1;
  dst = a + t * (f2 - a);
}

} // namespace RKGeom

extern "C" {

void fn_1_9E8F4(f32 t, EGG::Vector3f& dst, const EGG::Vector3f& v1, const EGG::Vector3f& v2) {
  dst.x = v1.x;
  dst.y = v1.y;
  dst.z = v1.z;
  EGG::Vector3f diff = v2 - v1;
  dst.x += t * diff.x;
  dst.y += t * diff.y;
  dst.z += t * diff.z;
}

void fn_1_9E960(f32 t, GXColor& dst, const GXColor& c1, const GXColor& c2) {
  dst.r = c1.r;
  dst.g = c1.g;
  dst.b = c1.b;
  dst.a = c1.a;
  dst.r += static_cast<s32>(t * static_cast<f32>(c2.r - c1.r));
  dst.g += static_cast<s32>(t * static_cast<f32>(c2.g - c1.g));
  dst.b += static_cast<s32>(t * static_cast<f32>(c2.b - c1.b));
  dst.a += static_cast<s32>(t * static_cast<f32>(c2.a - c1.a));
}

void fn_1_9EA60(f32 s, GXColor& dst, const GXColor& c) {
  dst.r = static_cast<u8>(static_cast<f32>(c.r) * s);
  dst.g = static_cast<u8>(static_cast<f32>(c.g) * s);
  dst.b = static_cast<u8>(static_cast<f32>(c.b) * s);
  dst.a = static_cast<u8>(static_cast<f32>(c.a) * s);
}

char lbl_1_bss_4310[0x100];

const char* GetPath(const char* fmt, ...) {
  __va_list args;
#ifdef __MWERKS__
  __builtin_va_info(&args);
  vsnprintf(lbl_1_bss_4310, sizeof(lbl_1_bss_4310), fmt, args);
#else
  __builtin_va_start(args, fmt);
  vsnprintf(lbl_1_bss_4310, sizeof(lbl_1_bss_4310), fmt, args);
  __builtin_va_end(args);
#endif
  return lbl_1_bss_4310;
}

} // extern "C"

RKPlane::RKPlane(const EGG::Vector3f& pos, const EGG::Vector3f& normal) {
  vecLength(normal);
  this->normal = normal;
  this->dist = -normal.dot(pos);
}

RKPlane::RKPlane() {
  normal.x = 0.0f;
  normal.y = 0.0f;
  normal.z = 0.0f;
  dist = 0.0f;
}

bool RKPlane::set(const EGG::Vector3f& pos, const EGG::Vector3f& normal) {
  vecLength(normal);
  this->normal = normal;
  this->dist = -normal.dot(pos);
  return true;
}

bool RKPlane::isBehind(const EGG::Vector3f& pos) const {
  bool ret = false;
  if (normal.dot(pos) + dist <= 0.0f) {
    ret = true;
  }
  return ret;
}

f32 RKPlane::calcIntersectT(const EGG::Vector3f& a, const EGG::Vector3f& b) const {
  return calcPlaneIntersectT(this, a, b);
}

void RKPlane::calcLerp(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b,
                       f32 t) const {
  calcPlaneLerp(out, a, b, t);
}

bool RKPlane::intersectSegment(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b) {
  bool ret = false;
  f32 t = calcIntersectT(a, b);
  if (t >= 0.0f && t <= 1.0f) {
    ret = true;
    calcLerp(out, a, b, t);
  }
  return ret;
}
