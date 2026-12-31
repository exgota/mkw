#define NW4R_MATH_BROADWAY
#include "item/ItemQuat.hpp"

#include <egg/math/eggMatrix.hpp>
#include <nw4r/math/mathTriangular.hpp>

#include "geo/obj/SphereTest.hpp"
#include "item/ItemMath.hpp"

namespace Item {

inline f32 radToFIdx(f32 rad) { return (128.0f / 3.1415927f) * rad; }

void setQuatFromUp(EGG::Quatf& quat, const EGG::Vector3f& up) {
  f32 s = checkedSqrt(2.0f * (1.0f + up.y));
  f32 inv = 1.0f / s;
  quat.y = 0.0f;
  quat.w = 0.5f * s;
  quat.x = up.z * inv;
  quat.z = -up.x * inv;
}

void setQuatFromFront(EGG::Quatf& quat, const EGG::Vector3f& front) {
  f32 s = checkedSqrt(2.0f * (1.0f + front.z));
  f32 inv = 1.0f / s;
  quat.z = 0.0f;
  quat.w = 0.5f * s;
  quat.y = front.x * inv;
  quat.x = -front.y * inv;
}

void setQuatFromYaw(EGG::Quatf& quat, f32 yaw) {
  nw4r::math::SinCosFIdx(&quat.y, &quat.w, radToFIdx(yaw *= 0.5f));
  quat.x = 0.0f;
  quat.z = 0.0f;
}

void setQuatFromYawUp(EGG::Quatf& quat, const EGG::Vector3f& up, f32 yaw) {
  f32 half = yaw;
  half *= 0.5f;
  f32 s = checkedSqrt(2.0f * (1.0f + up.y));
  f32 sin, cos;
  nw4r::math::SinCosFIdx(&sin, &cos, radToFIdx(half));
  f32 inv = 1.0f / s;
  f32 w = 0.5f * s;
  quat.y = w * sin;
  f32 x = up.z * inv;
  f32 z = -up.x * inv;
  quat.w = w * cos;
  quat.x = x * cos;
  quat.z = x * sin;
  quat.x -= z * sin;
  quat.z += z * cos;
}

void setQuat(EGG::Quatf& quat, const ItemAxes& axes) {
  EGG::Matrix34f mtx(axes.mSide.x, axes.mUp.x, axes.mFront.x, 0.0f,
                     axes.mSide.y, axes.mUp.y, axes.mFront.y, 0.0f,
                     axes.mSide.z, axes.mUp.z, axes.mFront.z, 0.0f);
  C_QUATMtx((Quaternion*)&quat, mtx.mtx);
}

void setQuat(EGG::Quatf& quat, const EGG::Vector3f& axis, f32 angle) {
  f32 sin;
  nw4r::math::SinCosFIdx(&sin, &quat.w, radToFIdx(angle *= 0.5f));
  VEC3Scale((nw4r::math::VEC3*)&quat, &axis, sin);
}

void rotateQuat(EGG::Quatf& quat, const EGG::Vector3f& axis, f32 angle) {
  EGG::Quatf turn;
  setQuat(turn, axis, angle);
  PSQUATMultiply((const Quaternion*)&turn, (const Quaternion*)&quat, (Quaternion*)&quat);
}

} // namespace Item
