// Header function that every file with this header compiles. The linker keeps the first copy of the module,
// but its 0.0f stays the first constant of each file, before those of the classes that follow.
#pragma once

#include <egg/math/eggVector.hpp>

namespace EGG {

/// True if the second sphere contains the whole first one.
DECL_WEAK bool isSphereContainedInOther(const Vector3f& p1, f32 r1, const Vector3f& p2, f32 r2) {
  bool isContained = false;
  f32 distance = r2 - r1;
  if (distance >= 0.0f && PSVECSquareDistance((const Vec*)&p2, (const Vec*)&p1) < distance * distance) {
    isContained = true;
  }
  return isContained;
}

} // namespace EGG
