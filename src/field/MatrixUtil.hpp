#pragma once

#include <rk_types.h>

#include <egg/math/eggMath.hpp>
#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>

extern "C" {
EGG::Vector3f VEC3_fromNeg(const EGG::Vector3f& v);
EGG::Vector3f VEC3_fromCross(const EGG::Vector3f& a, const EGG::Vector3f& b);
EGG::Vector3f Vec3_scale(const EGG::Vector3f& v, f32 s);
EGG::Vector3f Vec3_add(const EGG::Vector3f& a, const EGG::Vector3f& b);
EGG::Vector3f VEC3_sub(const EGG::Vector3f& a, const EGG::Vector3f& b);
}

namespace Field {

// The first part of the helpers in field/VectorUtil.hpp. Files whose class header brings its own constants include this
// part before the class and the rest after it.

// Not inlined by the original compiler, so its first user emits it.
inline EGG::Vector3f getColumn(const EGG::Matrix34f& mtx, int column) NEVER_INLINE;

inline void setColumn(EGG::Matrix34f& mtx, int column, const EGG::Vector3f& v) {
  mtx.mtx[0][column] = v.x;
  mtx.mtx[1][column] = v.y;
  mtx.mtx[2][column] = v.z;
}

// Rotation whose third column is `forward` and whose second is `up`, made perpendicular to it.
__declspec(weak) EGG::Matrix34f makeBasis(EGG::Vector3f forward, EGG::Vector3f up) {
  EGG::Matrix34f out;
  forward.normalise2();
  EGG::Vector3f right = VEC3_fromCross(up, forward);
  right.normalise2();
  up = VEC3_fromCross(forward, right);
  setColumn(out, 3, EGG::Vector3f(0.0f, 0.0f, 0.0f));
  setColumn(out, 0, right);
  setColumn(out, 1, up);
  setColumn(out, 2, forward);
  return out;
}

} // namespace Field
