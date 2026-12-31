// Adapted from Kinoko (MIT): source/game/field/ObjectCollisionSphere.hh
#pragma once

#include "ObjectCollisionBase.hpp"

namespace Field {

class ObjectCollisionSphere : public ObjectCollisionBase {
public:
  ObjectCollisionSphere(f32 radius, const EGG::Vector3f& center);
  virtual ~ObjectCollisionSphere();

  virtual void transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale);
  virtual void transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale,
                         const EGG::Vector3f& speed);
  virtual const EGG::Vector3f& getSupport(const EGG::Vector3f& v) const;
  virtual f32 getBoundingRadius() const;

private:
  bool mHasTranslation;      // 0x1c
  f32 mRadius;               // 0x20
  EGG::Vector3f mPos;        // 0x24
  f32 mScaledRadius;         // 0x30
  EGG::Vector3f mScaledPos;  // 0x34
  EGG::Vector3f mCenter;     // 0x40
  EGG::Vector3f mPrevCenter; // 0x4c
};

} // namespace Field
