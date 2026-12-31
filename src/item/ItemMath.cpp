#define NW4R_MATH_BROADWAY
#include "item/ItemMath.hpp"

#include <nw4r/math/mathTriangular.hpp>

#include "geo/obj/SphereTest.hpp"
#include "item/ItemObj.hpp"
#include "item/ItemQuat.hpp"

namespace Item {

inline f32 atan2Rad(f32 y, f32 x) {
  return (3.1415927f / 128.0f) * nw4r::math::Atan2FIdx(y, x);
}

void splitYaw(const ItemAxes& axes, EGG::Quatf& quat, EGG::Quatf& yaw) {
  setQuat(quat, axes);
  setQuatFromUp(yaw, axes.mUp);
  PSQUATInverse((const Quaternion*)&yaw, (Quaternion*)&yaw);
  PSQUATMultiply((const Quaternion*)&yaw, (const Quaternion*)&quat, (Quaternion*)&yaw);
}

void splitYaw(const ItemAxes& axes, EGG::Quatf& quat, f32& yaw) {
  EGG::Quatf turn;
  setQuat(quat, axes);
  setQuatFromUp(turn, axes.mUp);
  PSQUATInverse((const Quaternion*)&turn, (Quaternion*)&turn);
  PSQUATMultiply((const Quaternion*)&turn, (const Quaternion*)&quat, (Quaternion*)&turn);
  f32 half = atan2Rad(turn.y, turn.w);
  half *= 2.0f;
  yaw = half;
}

void rotateYaw(const ItemAxes& in, ItemAxes& out, u16 angle) {
  f32 sin, cos;
  nw4r::math::SinCosIdx(&sin, &cos, angle);
  VEC3Scale(&out.mSide, &in.mSide, cos);
  addScaled(out.mSide, in.mFront, -sin);
  VEC3Scale(&out.mFront, &in.mSide, sin);
  addScaled(out.mFront, in.mFront, cos);
  out.mUp = in.mUp;
}

} // namespace Item
