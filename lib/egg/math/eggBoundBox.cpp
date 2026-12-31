// Source:
// https://github.com/doldecomp/ogws/blob/master/src/egg/math/eggBoundBox.cpp

#include <egg/math/eggVector.hpp>

namespace EGG {

struct BoundBox2f {
  Vector2f min;
  Vector2f max;

  BoundBox2f();
  void resetBound();
};

BoundBox2f::BoundBox2f() {
  resetBound();
}

void BoundBox2f::resetBound() {
  f32 maxVal = 3.4028234663852886e+38f;
  min.set(maxVal, maxVal);
  max.set(-maxVal, -maxVal);
}

} // namespace EGG
