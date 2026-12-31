// Adapted from Kinoko (MIT): source/game/field/ObjectCollisionSphere.cc
#include "ObjectCollisionSphere.hpp"

namespace Field {

ObjectCollisionSphere::ObjectCollisionSphere(f32 radius, const EGG::Vector3f& center)
    : mHasTranslation(false),
      mRadius(radius),
      mPos(center),
      mScaledRadius(radius),
      mScaledPos(center),
      mCenter(center) {}

const EGG::Vector3f& ObjectCollisionSphere::getSupport(const EGG::Vector3f& v) const {
  if (mHasTranslation) {
    return mCenter.dot(v) > mPrevCenter.dot(v) ? mCenter : mPrevCenter;
  }

  return mCenter;
}

void ObjectCollisionSphere::transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale) {
  mHasTranslation = false;

  if (scale.x != 1.0f) {
    mScaledPos = Vec3_scale(mPos, scale.x);
    mScaledRadius = mRadius * scale.x;
  }

  mCenter = mat.multVector(mScaledPos);
}

void ObjectCollisionSphere::transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale,
                                      const EGG::Vector3f& speed) {
  mHasTranslation = true;
  mVelocity = speed;

  if (scale.x != 1.0f) {
    mScaledPos = Vec3_scale(mPos, scale.x);
    mScaledRadius = mRadius * scale.x;
  }

  mCenter = mat.multVector(mScaledPos);
  mPrevCenter = VEC3_sub(mCenter, speed);
}

f32 ObjectCollisionSphere::getBoundingRadius() const {
  return mScaledRadius;
}

ObjectCollisionSphere::~ObjectCollisionSphere() {}

} // namespace Field
