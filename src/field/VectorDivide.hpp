#pragma once

#include <egg/math/eggVector.hpp>

// One more of the helpers that the original game defines in a header, like those in field/VectorUtil.hpp. Files that
// include it have the 1.0f of this function at the start of their constants, even when they do not call it.

extern "C" DECL_WEAK __declspec(noinline) EGG::Vector3f Vec3_div(const EGG::Vector3f& v, f32 s) {
  f32 inverse = 1.0f / s;
  return EGG::Vector3f(v.x * inverse, v.y * inverse, v.z * inverse);
}
