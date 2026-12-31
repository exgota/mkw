#pragma once

#include <rk_types.h>

#include <egg/math/eggMath.hpp>
#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>

#include "field/CourseModel.hpp"
#include "field/MatrixUtil.hpp"

extern EGG::Vector3f VEC_INFINITY;

namespace Field {

// Vector, matrix and ground helpers that the original game defines in a header. Every file that
// includes it gets a weak copy of each function; the linker keeps one and drops the rest, but the
// constants of the dropped copies stay in that file. This is why so many original files start
// their constants with 0, 1.19209e-07, -1, 299, 1.9, 10 and 0.5.

inline int nextAxis(int axis) { return axis == 2 ? 0 : axis + 1; }

// Turns `mtx` so that its column `axis` points along `dir`, keeping the others close to before.
DECL_WEAK EGG::Matrix34f withAxis(const EGG::Matrix34f& mtx, int axis, EGG::Vector3f dir) {
  EGG::Matrix34f result;
  result.mtx[0][3] = 0.0f;
  result.mtx[1][3] = 0.0f;
  result.mtx[2][3] = 0.0f;
  int second = nextAxis(axis);
  int third = nextAxis(second);
  if (dir.isSmall())
    return mtx;
  dir.normalise2();
  setColumn(result, axis, dir);
  dir = VEC3_fromCross(getColumn(mtx, third), getColumn(result, axis));
  if (dir.isSmall())
    return mtx;
  dir.normalise2();
  setColumn(result, second, dir);
  dir = VEC3_fromCross(getColumn(result, axis), getColumn(result, second));
  setColumn(result, third, dir);
  return result;
}

inline EGG::Vector3f getColumn(const EGG::Matrix34f& mtx, int column) {
  f32 x = mtx.mtx[0][column];
  f32 y = mtx.mtx[1][column];
  f32 z = mtx.mtx[2][column];
  return EGG::Vector3f(x, y, z);
}

EGG::Vector3f castSphere(EGG::Vector3f pos, EGG::Vector3f dir, u32 typeMask,
                         ColInfoPartial* colInfo, u32* typeMaskOut, u32 start, f32 radius);

// Height of the ground below `pos`.
DECL_WEAK f32 getGroundHeight(const EGG::Vector3f& pos, u32 start, f32 radius) {
  ColInfoPartial colInfo;
  colInfo.bboxLow.x = 0.0f;
  colInfo.bboxLow.y = 0.0f;
  colInfo.bboxLow.z = 0.0f;
  colInfo.bboxHigh.x = 0.0f;
  colInfo.bboxHigh.y = 0.0f;
  colInfo.bboxHigh.z = 0.0f;
  u32 typeMaskOut = 0;
  return castSphere(pos, EGG::Vector3f(0.0f, -1.0f, 0.0f), 0x20E80FFF, &colInfo, &typeMaskOut, start,
                    radius).y - radius;
}

// Two classes that are only known by the destructors the original header leaves behind here.
struct Unk80537C54 {
  ~Unk80537C54();
};
DECL_WEAK Unk80537C54::~Unk80537C54() {}

struct Unk80537C94 {
  ~Unk80537C94();
};
DECL_WEAK Unk80537C94::~Unk80537C94() {}

inline f32 minimum(f32 a, f32 b) { return a > b ? b : a; }

// Moves a sphere along `dir` until it touches the course, or falls below height 0.
DECL_WEAK EGG::Vector3f castSphere(EGG::Vector3f pos, EGG::Vector3f dir, u32 typeMask,
                                          ColInfoPartial* colInfo, u32* typeMaskOut, u32 start,
                                          f32 radius) {
  dir.normalise2();
  f32 distance = minimum(1.9f * radius, 299.0f);
  EGG::Vector3f step = Vec3_scale(VEC3_fromNeg(dir), distance);
  u32 i = 0;
  // Back out of the ground first, then come down again in ever smaller steps.
  for (; i < 1000 && 0.0f <= pos.y; i++) {
    if (!CourseModel::spInstance->checkSpherePartial(pos, VEC_INFINITY, typeMask, colInfo,
                                                     typeMaskOut, radius, start)) {
      bool isNear = false;
      step = Vec3_scale(dir, distance);
      for (; i < 1000 && 0.0f <= pos.y; i++) {
        if (CourseModel::spInstance->checkSpherePartial(Vec3_add(pos, step), pos, typeMask, colInfo,
                                                        typeMaskOut, radius, start)) {
          isNear = true;
          if (EGG::Math<f32>::sqrt(step.squaredLength()) < 10.0f)
            return Vec3_add(Vec3_add(pos, step), colInfo->tangentOff);
        } else {
          pos += step;
        }
        if (isNear)
          step *= 0.5f;
      }
      break;
    }
    pos += step;
  }
  return pos;
}

// `v` made as long as is missing from `length`, or zero.
DECL_WEAK EGG::Vector3f getMissingLength(EGG::Vector3f v, f32 length) {
  f32 missing = length - EGG::Math<f32>::sqrt(v.squaredLength());
  if (0.0f < missing && !v.isSmall()) {
    v.normalise2();
    return Vec3_scale(v, missing);
  }
  return EGG::Vector3f(0.0f, 0.0f, 0.0f);
}

// `v` made as long as it exceeds `length`, or zero.
DECL_WEAK EGG::Vector3f getExcessLength(EGG::Vector3f v, f32 length) {
  f32 excess = EGG::Math<f32>::sqrt(v.squaredLength()) - length;
  if (0.0f < excess && !v.isSmall()) {
    v.normalise2();
    return Vec3_scale(v, excess);
  }
  return EGG::Vector3f(0.0f, 0.0f, 0.0f);
}

// Part of `v` along the unit vector `normal`.
DECL_WEAK EGG::Vector3f projectOnto(const EGG::Vector3f& v, const EGG::Vector3f& normal) {
  return Vec3_scale(normal, normal.dot(v));
}

// Part of `v` in the plane of the unit vector `normal`.
DECL_WEAK EGG::Vector3f rejectFrom(const EGG::Vector3f& v, const EGG::Vector3f& normal) {
  return VEC3_sub(v, Vec3_scale(normal, normal.dot(v)));
}

// Bounces `v` off a surface when it moves into it.
DECL_WEAK EGG::Vector3f reflect(const EGG::Vector3f& v, const EGG::Vector3f& normal,
                                       f32 restitution) {
  if (v.isSmall())
    return EGG::Vector3f(0.0f, 0.0f, 0.0f);
  f32 speed = -normal.dot(v);
  return 0.0f < speed ? Vec3_add(v, Vec3_scale(normal, speed + speed * restitution)) : v;
}

// The point at `t` on the way between two others. Like getColumn, its first user emits it.
inline EGG::Vector3f interpolate(const EGG::Vector3f& from, const EGG::Vector3f& to, f32 t) NEVER_INLINE;
inline EGG::Vector3f interpolate(const EGG::Vector3f& from, const EGG::Vector3f& to, f32 t) {
  EGG::Vector3f delta = VEC3_sub(to, from);
  EGG::Vector3f offset = Vec3_scale(delta, t);
  return Vec3_add(from, offset);
}

} // namespace Field
