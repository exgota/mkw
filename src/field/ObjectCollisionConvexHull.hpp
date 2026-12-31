// Adapted from Kinoko (MIT): source/game/field/ObjectCollisionConvexHull.hh
#pragma once

#include "ObjectCollisionBase.hpp"

namespace Field {

class ObjectCollisionConvexHull : public ObjectCollisionBase {
public:
  ObjectCollisionConvexHull(u32 count, const EGG::Vector3f* points);
  virtual ~ObjectCollisionConvexHull();

  virtual void transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale);
  virtual void transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale,
                         const EGG::Vector3f& speed);
  virtual const EGG::Vector3f& getSupport(const EGG::Vector3f& v) const;
  virtual f32 getBoundingRadius() const { return mScaledRadius; }
  virtual const EGG::Vector3f& getCenter() const { return mCenter; }
  virtual void setBoundingRadius(f32 val) { mScaledRadius = val; }
  virtual f32 getInitRadius() const { return mInitRadius; }

  inline void setPoint(u32 idx, const EGG::Vector3f& pt) {
    mPoints[idx] = pt;
    mDirty = true;
  }

protected:
  f32 mInitRadius;             // 0x1c
  bool mDirty;                 // 0x20
  u8 mCount;                   // 0x21
  EGG::Vector3f* mPoints;      // 0x24
  EGG::Vector3f* mWorldPoints; // 0x28
  f32 mScaledRadius;           // 0x2c
  u8 _30[8];                   // 0x30
  EGG::Vector3f mCenter;       // 0x38
};

} // namespace Field
