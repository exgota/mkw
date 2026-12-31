#pragma once

#include <egg/math/eggQuat.hpp>

#include "item/ItemObj.hpp"

namespace Item {

// The shortest turn from the Y axis to up
void setQuatFromUp(EGG::Quatf& quat, const EGG::Vector3f& up);
// The shortest turn from the Z axis to front
void setQuatFromFront(EGG::Quatf& quat, const EGG::Vector3f& front);
// All angles are in radians.
void setQuatFromYaw(EGG::Quatf& quat, f32 yaw);
void setQuatFromYawUp(EGG::Quatf& quat, const EGG::Vector3f& up, f32 yaw);
void setQuat(EGG::Quatf& quat, const ItemAxes& axes);
void setQuat(EGG::Quatf& quat, const EGG::Vector3f& axis, f32 angle);
void rotateQuat(EGG::Quatf& quat, const EGG::Vector3f& axis, f32 angle);

} // namespace Item
