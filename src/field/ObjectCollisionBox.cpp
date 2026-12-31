// Adapted from Kinoko (MIT): source/game/field/ObjectCollisionBox.cc
#include "ObjectCollisionBox.hpp"

namespace Field {

ObjectCollisionBox::ObjectCollisionBox(f32 x, f32 y, f32 z, const EGG::Vector3f& center)
    : ObjectCollisionConvexHull(8, nullptr) {
  mDimensions.x = x;
  mDimensions.y = y;
  mDimensions.z = z;
  mBoxCenter = center;
  mScale = EGG::Vector3f(1.0f, 1.0f, 1.0f);

  f32 radius = getBoundingRadius();

  setPoint(0, EGG::Vector3f(mBoxCenter.x + (x - radius), mBoxCenter.y + 2.0f * (y - radius),
                            mBoxCenter.z + (z - radius)));
  setPoint(1, EGG::Vector3f(mBoxCenter.x + (x - radius), mBoxCenter.y + 2.0f * (y - radius),
                            mBoxCenter.z - (z - radius)));
  setPoint(2, EGG::Vector3f(mBoxCenter.x + (x - radius), mBoxCenter.y - 2.0f * (y - radius),
                            mBoxCenter.z + (z - radius)));
  setPoint(3, EGG::Vector3f(mBoxCenter.x - (x - radius), mBoxCenter.y + 2.0f * (y - radius),
                            mBoxCenter.z + (z - radius)));
  setPoint(4, EGG::Vector3f(mBoxCenter.x + (x - radius), mBoxCenter.y - 2.0f * (y - radius),
                            mBoxCenter.z - (z - radius)));
  setPoint(5, EGG::Vector3f(mBoxCenter.x - (x - radius), mBoxCenter.y + 2.0f * (y - radius),
                            mBoxCenter.z - (z - radius)));
  setPoint(6, EGG::Vector3f(mBoxCenter.x - (x - radius), mBoxCenter.y - 2.0f * (y - radius),
                            mBoxCenter.z + (z - radius)));
  setPoint(7, EGG::Vector3f(mBoxCenter.x - (x - radius), mBoxCenter.y - 2.0f * (y - radius),
                            mBoxCenter.z - (z - radius)));
}

void ObjectCollisionBox::transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale) {
  f32 radius = getBoundingRadius();
  mScale = scale;

  setPoint(0, EGG::Vector3f(mBoxCenter.x + (mDimensions.x * mScale.x - radius),
                            mBoxCenter.y + 2.0f * (mDimensions.y * mScale.y - radius),
                            mBoxCenter.z + (mDimensions.z * mScale.z - radius)));
  setPoint(1, EGG::Vector3f(mBoxCenter.x + (mDimensions.x * mScale.x - radius),
                            mBoxCenter.y + 2.0f * (mDimensions.y * mScale.y - radius),
                            mBoxCenter.z - (mDimensions.z * mScale.z - radius)));
  setPoint(2, EGG::Vector3f(mBoxCenter.x + (mDimensions.x * mScale.x - radius),
                            mBoxCenter.y - 2.0f * (mDimensions.y * mScale.y - radius),
                            mBoxCenter.z + (mDimensions.z * mScale.z - radius)));
  setPoint(3, EGG::Vector3f(mBoxCenter.x - (mDimensions.x * mScale.x - radius),
                            mBoxCenter.y + 2.0f * (mDimensions.y * mScale.y - radius),
                            mBoxCenter.z + (mDimensions.z * mScale.z - radius)));
  setPoint(4, EGG::Vector3f(mBoxCenter.x + (mDimensions.x * mScale.x - radius),
                            mBoxCenter.y - 2.0f * (mDimensions.y * mScale.y - radius),
                            mBoxCenter.z - (mDimensions.z * mScale.z - radius)));
  setPoint(5, EGG::Vector3f(mBoxCenter.x - (mDimensions.x * mScale.x - radius),
                            mBoxCenter.y + 2.0f * (mDimensions.y * mScale.y - radius),
                            mBoxCenter.z - (mDimensions.z * mScale.z - radius)));
  setPoint(6, EGG::Vector3f(mBoxCenter.x - (mDimensions.x * mScale.x - radius),
                            mBoxCenter.y - 2.0f * (mDimensions.y * mScale.y - radius),
                            mBoxCenter.z + (mDimensions.z * mScale.z - radius)));
  setPoint(7, EGG::Vector3f(mBoxCenter.x - (mDimensions.x * mScale.x - radius),
                            mBoxCenter.y - 2.0f * (mDimensions.y * mScale.y - radius),
                            mBoxCenter.z - (mDimensions.z * mScale.z - radius)));

  ObjectCollisionConvexHull::transform(mat, EGG::Vector3f(1.0f, 1.0f, 1.0f));
}

void ObjectCollisionBox::transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale,
                                   const EGG::Vector3f& speed) {
  f32 radius = getBoundingRadius();
  mScale = scale;

  setPoint(0, EGG::Vector3f(mBoxCenter.x + (mDimensions.x * mScale.x - radius),
                            mBoxCenter.y + 2.0f * (mDimensions.y * mScale.y - radius),
                            mBoxCenter.z + (mDimensions.z * mScale.z - radius)));
  setPoint(1, EGG::Vector3f(mBoxCenter.x + (mDimensions.x * mScale.x - radius),
                            mBoxCenter.y + 2.0f * (mDimensions.y * mScale.y - radius),
                            mBoxCenter.z - (mDimensions.z * mScale.z - radius)));
  setPoint(2, EGG::Vector3f(mBoxCenter.x + (mDimensions.x * mScale.x - radius),
                            mBoxCenter.y - 2.0f * (mDimensions.y * mScale.y - radius),
                            mBoxCenter.z + (mDimensions.z * mScale.z - radius)));
  setPoint(3, EGG::Vector3f(mBoxCenter.x - (mDimensions.x * mScale.x - radius),
                            mBoxCenter.y + 2.0f * (mDimensions.y * mScale.y - radius),
                            mBoxCenter.z + (mDimensions.z * mScale.z - radius)));
  setPoint(4, EGG::Vector3f(mBoxCenter.x + (mDimensions.x * mScale.x - radius),
                            mBoxCenter.y - 2.0f * (mDimensions.y * mScale.y - radius),
                            mBoxCenter.z - (mDimensions.z * mScale.z - radius)));
  setPoint(5, EGG::Vector3f(mBoxCenter.x - (mDimensions.x * mScale.x - radius),
                            mBoxCenter.y + 2.0f * (mDimensions.y * mScale.y - radius),
                            mBoxCenter.z - (mDimensions.z * mScale.z - radius)));
  setPoint(6, EGG::Vector3f(mBoxCenter.x - (mDimensions.x * mScale.x - radius),
                            mBoxCenter.y - 2.0f * (mDimensions.y * mScale.y - radius),
                            mBoxCenter.z + (mDimensions.z * mScale.z - radius)));
  setPoint(7, EGG::Vector3f(mBoxCenter.x - (mDimensions.x * mScale.x - radius),
                            mBoxCenter.y - 2.0f * (mDimensions.y * mScale.y - radius),
                            mBoxCenter.z - (mDimensions.z * mScale.z - radius)));

  ObjectCollisionConvexHull::transform(mat, EGG::Vector3f(1.0f, 1.0f, 1.0f), speed);
}

} // namespace Field
