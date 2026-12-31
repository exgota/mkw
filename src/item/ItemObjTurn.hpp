#pragma once

#include <egg/math/eggVector.hpp>

namespace Item {

// Smooth way through a row of points, for objects on a route. It covers the part between the second
// and the third of the four points it knows. The next point pushes out the first one.
class ItemObjTurn {
public:
  enum { POINT_COUNT = 4 };

  void init(const EGG::Vector3f* points, f32 speed);
  void setSpeed(f32 speed);
  void calcPos(EGG::Vector3f& pos);
  // Leaves out y.
  void calcPosFlat(EGG::Vector3f& pos);
  // y changes evenly between the points.
  void calcPosEvenY(EGG::Vector3f& pos);
  // Goes on by one frame. Returns true if the object needs a new point.
  bool advance() {
    mT += mStep;
    return mT >= 1.0f;
  }
  // Returns true if the object is already past the new part as well.
  bool addPoint(const EGG::Vector3f& point);

private:
  void calcCurve();

  EGG::Vector3f mPoints[POINT_COUNT]; // 0x00
  EGG::Vector3f mCurve[POINT_COUNT];  // 0x30, Bezier curve
  f32 mLength;                        // 0x60
  f32 mInvLength;                     // 0x64
  f32 mSpeed;                         // 0x68, way in one frame
  f32 mStep;                          // 0x6c, mSpeed as a part of the length
  f32 mT;                             // 0x70, 0 to 1
};
static_assert(sizeof(ItemObjTurn) == 0x74);

} // namespace Item
