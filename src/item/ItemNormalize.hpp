// Header function that item files compile. The linker keeps the copy in ItemPlayerObj.cpp
// (0x80793F04), while its 0.0f and 1.0f stay the first two constants of each file that includes it.
#pragma once

#include <egg/math/eggVector.hpp>

extern "C" DECL_WEAK __declspec(noinline) f32 fn_1_283B50(EGG::Vector3f* out, EGG::Vector3f v) {
  f32 length = PSVECMag((const Vec*)&v);
  if (length > 0.0f) {
    VEC3Scale(out, &v, 1.0f / length);
  }
  return length;
}
