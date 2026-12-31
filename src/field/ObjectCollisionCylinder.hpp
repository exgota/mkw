// Adapted from Kinoko (MIT): source/game/field/ObjectCollisionCylinder.hh
#pragma once

#include "ObjectCollisionBase.hpp"

namespace Field {

class ObjectCollisionCylinder : public ObjectCollisionBase {
public:
  ObjectCollisionCylinder(f32 radius, f32 height, const EGG::Vector3f& center);
  virtual ~ObjectCollisionCylinder();

  virtual void transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale);
  virtual void transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale,
                         const EGG::Vector3f& speed);
  virtual const EGG::Vector3f& getSupport(const EGG::Vector3f& v) const;
  virtual f32 getBoundingRadius() const;
  virtual const EGG::Vector3f& getCenter() const;

private:
  u32 _1c;
  f32 mRadius;               // 0x20
  f32 mHeight;               // 0x24
  EGG::Vector3f mPos;        // 0x28
  f32 mScaledRadius;         // 0x34
  f32 mScaledHeight;         // 0x38
  EGG::Vector3f mScaledPos;  // 0x3c
  EGG::Vector3f mCenter;     // 0x48
  EGG::Vector3f mTop;        // 0x54
  EGG::Vector3f mBottom;     // 0x60
};

} // namespace Field
