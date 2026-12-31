// Adapted from Kinoko (MIT): source/game/field/ObjectCollisionKart.hh
#pragma once

#include "ObjectCollisionConvexHull.hpp"

namespace Kart {
class KartObjectProxy;
} // namespace Kart

namespace Field {

class ObjectCollisionKart {
public:
  ObjectCollisionKart();
  virtual ~ObjectCollisionKart();
  virtual void init(u32 idx);
  virtual u32 checkCollision(const EGG::Matrix34f& mat, const EGG::Vector3f& v);
  /// Collides with an object instead of with karts.
  bool check(ObjectCollisionBase& other);

private:
  ObjectCollisionConvexHull* mHull;   // 0x04
  Kart::KartObjectProxy* mKartObject; // 0x08
  u32 mPlayerIdx;                     // 0x0c
};

} // namespace Field
