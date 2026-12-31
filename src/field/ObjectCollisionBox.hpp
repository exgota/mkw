// Adapted from Kinoko (MIT): source/game/field/ObjectCollisionBox.hh
#pragma once

#include "ObjectCollisionConvexHull.hpp"

namespace Field {

class ObjectCollisionBox : public ObjectCollisionConvexHull {
public:
  ObjectCollisionBox(f32 x, f32 y, f32 z, const EGG::Vector3f& center);
  virtual ~ObjectCollisionBox() {}

  virtual void transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale);
  virtual void transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale,
                         const EGG::Vector3f& speed);

  void setCenter(const EGG::Vector3f& center) { mBoxCenter = center; }

private:
  EGG::Vector3f mDimensions; // 0x44
  EGG::Vector3f mBoxCenter;  // 0x50
  EGG::Vector3f mScale;      // 0x5c
};

} // namespace Field
