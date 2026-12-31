// Adapted from Kinoko (MIT): source/game/field/ObjectCollisionCylinder.cc
#include "ObjectCollisionCylinder.hpp"

extern "C" EGG::Vector3f RKSystem_ey;

namespace Field {

ObjectCollisionCylinder::ObjectCollisionCylinder(f32 radius, f32 height,
                                                 const EGG::Vector3f& center)
    : mRadius(radius),
      mHeight(height),
      mPos(center),
      mScaledRadius(radius),
      mScaledHeight(height),
      mScaledPos(center),
      mCenter(center),
      mTop(Vec3_add(center, Vec3_scale(RKSystem_ey, height))),
      mBottom(VEC3_sub(center, Vec3_scale(RKSystem_ey, height))) {}

const EGG::Vector3f& ObjectCollisionCylinder::getSupport(const EGG::Vector3f& v) const {
  return mTop.dot(v) > mBottom.dot(v) ? mTop : mBottom;
}

void ObjectCollisionCylinder::transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale) {
  mScaledPos = Vec3_scale(mPos, scale.x);
  mScaledHeight = mHeight * scale.y;
  mScaledRadius = mRadius * scale.x;

  mCenter = mat.multVector(mScaledPos);
  mTop = mat.multVector(Vec3_add(mScaledPos, Vec3_scale(RKSystem_ey, mScaledHeight)));
  mBottom = mat.multVector(VEC3_sub(mScaledPos, Vec3_scale(RKSystem_ey, mScaledHeight)));
}

void ObjectCollisionCylinder::transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale,
                                        const EGG::Vector3f& speed) {
  mVelocity = speed;
  mScaledPos = Vec3_scale(mPos, scale.x);
  mScaledHeight = mHeight * scale.y;
  mScaledRadius = mRadius * scale.x;

  mCenter = mat.multVector(mScaledPos);
  mTop = mat.multVector(Vec3_add(mScaledPos, Vec3_scale(RKSystem_ey, mScaledHeight)));
  mBottom = mat.multVector(VEC3_sub(mScaledPos, Vec3_scale(RKSystem_ey, mScaledHeight)));
}

const EGG::Vector3f& ObjectCollisionCylinder::getCenter() const {
  return mCenter;
}

f32 ObjectCollisionCylinder::getBoundingRadius() const {
  return mScaledRadius;
}

ObjectCollisionCylinder::~ObjectCollisionCylinder() {}

} // namespace Field
