// Adapted from Kinoko (MIT): source/game/field/ObjectCollisionConvexHull.cc
#include "ObjectCollisionConvexHull.hpp"

#include <string.h>

namespace Field {

ObjectCollisionConvexHull::ObjectCollisionConvexHull(u32 count, const EGG::Vector3f* points)
    : mInitRadius(70.0f), mCount(count), mScaledRadius(70.0f) {
  mPoints = new EGG::Vector3f[count];
  mWorldPoints = new EGG::Vector3f[mCount];
  if (points != nullptr) {
    memcpy(mPoints, points, count * sizeof(EGG::Vector3f));
  }
}

ObjectCollisionConvexHull::~ObjectCollisionConvexHull() {
  delete[] mPoints;
  delete[] mWorldPoints;
}

const EGG::Vector3f& ObjectCollisionConvexHull::getSupport(const EGG::Vector3f& v) const {
  u8 bestIdx = 0;
  f32 maxDot = v.dot(mWorldPoints[0]);

  for (u8 i = 1; i < mCount; i++) {
    f32 d = v.dot(mWorldPoints[i]);
    if (maxDot < d) {
      maxDot = d;
      bestIdx = i;
    }
  }

  return mWorldPoints[bestIdx];
}

void ObjectCollisionConvexHull::transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale) {
  if (scale.x != 1.0f) {
    EGG::Matrix34f_aligned8 temp;
    temp.makeS(EGG::Vector3f(scale.x, scale.x, scale.x));
    mat.multiplyTo(temp, temp);

    for (u8 i = 0; i < mCount; i++) {
      nw4r::math::VEC3Transform(&mWorldPoints[i], &temp, &mPoints[i]);
    }
  } else {
    for (u8 i = 0; i < mCount; i++) {
      nw4r::math::VEC3Transform(&mWorldPoints[i], &mat, &mPoints[i]);
    }
  }
}

void ObjectCollisionConvexHull::transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale,
                                          const EGG::Vector3f& speed) {
  mVelocity = speed;

  if (scale.x != 0.0f) {
    EGG::Matrix34f_aligned8 temp;
    temp.makeS(EGG::Vector3f(scale.x, scale.x, scale.x));
    mat.multiplyTo(temp, temp);

    for (u8 i = 0; i < mCount; i++) {
      nw4r::math::VEC3Transform(&mWorldPoints[i], &temp, &mPoints[i]);
    }
  } else {
    for (u8 i = 0; i < mCount; i++) {
      nw4r::math::VEC3Transform(&mWorldPoints[i], &mat, &mPoints[i]);
    }
  }
}

} // namespace Field
