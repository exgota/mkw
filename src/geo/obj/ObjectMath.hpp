/// Rotation, parabola and route helpers of the course objects (0x806B38A8).
#pragma once

#include "egg/math/eggMatrix.hpp"
#include "field/Rail.hpp"

namespace Objects {

/// Twice the signed area of the triangle p0 p1 p2, seen from above.
f32 crossXZ(const EGG::Vector3f& p0, const EGG::Vector3f& p1, const EGG::Vector3f& p2);

/// Drops the height of `v` and turns it around the vertical axis (angle in radians).
void rotateAroundY(const EGG::Vector3f& v, EGG::Vector3f& out, f32 angle);
void rotateAroundX(const EGG::Vector3f& v, EGG::Vector3f& out, f32 angle);
/// Turns `v` around `axis` (angle in radians).
void rotateAroundAxis(const EGG::Vector3f& axis, EGG::Vector3f& v, f32 angle);
/// Angle in degrees between `v` and the ground plane.
f32 getSlopeAngle(const EGG::Vector3f& v);

/// Rotation matrix that looks along `forward`, position zero.
void makeForwardMatrix(const EGG::Vector3f& forward, EGG::Matrix34f& out);
/// Rotation matrix that turns `from` into `to`.
void makeRotationBetween(const EGG::Vector3f& from, const EGG::Vector3f& to, EGG::Matrix34f& out);
/// Applies the rotation between `from` and `to` to `to`.
void rotateBetween(const EGG::Vector3f& from, const EGG::Vector3f& to, EGG::Vector3f& out);
/// Applies only the rotation of `mtx`.
void rotateVector(const EGG::Matrix34f& mtx, const EGG::Vector3f& v, EGG::Vector3f& out);
/// Rotation matrix with the given up axis and a forward axis close to `forward`. Keeps the position.
void makeUpForwardMatrix(const EGG::Vector3f& up, const EGG::Vector3f& forward, EGG::Matrix34f& out);
/// Tilts `v` by `angle` in the direction `heading` (both in radians).
void tiltVector(const EGG::Vector3f& v, EGG::Vector3f& out, f32 angle, f32 heading);
/// Turns `mtx` around `axis` through a pivot given relative to its position.
void rotateAroundPivot(const EGG::Matrix34f& mtx, const EGG::Vector3f& pivot, const EGG::Vector3f& axis,
                       EGG::Matrix34f& out, f32 angle);
void removeScale(const EGG::Matrix34f& mtx, EGG::Matrix34f& out);

/// Matrix at the current position of a route, looking along it.
void makeRailMatrix(const Field::RailInterpolator* rail, EGG::Matrix34f& out);
void makeRailMatrixBehind(const Field::RailInterpolator* rail, EGG::Matrix34f& out, f32 distance);
/// Finds the point of a route that is nearest to `position` and returns the distance.
f32 findNearestRailPoint(const Field::Rail* rail, const EGG::Vector3f& position, EGG::Vector3f& out);
/// Seen from above, is `p` on the inner side of the corner p0 p1 p2?
bool isInsideCorner(const EGG::Vector3f& p0, const EGG::Vector3f& p1, const EGG::Vector3f& p2,
                    const EGG::Vector3f& p);
/// Position of `p` along the line from `start` (0) to `end` (1).
f32 projectOnLine(const EGG::Vector3f& start, const EGG::Vector3f& end, const EGG::Vector3f& p);
/// Upright matrix at `position` that looks along `forward`, limited to a 45 degree slope.
void makeUprightMatrix(const EGG::Vector3f& position, const EGG::Vector3f& forward, EGG::Matrix34f& out);

/// Height on a jump after `frame` frames: v * t - a * t^2 / 2.
f32 calcParabola(u32 frame, f32 speed, f32 accel);
/// Start speed and gravity of a jump that reaches `height` after `frames` frames.
void makeParabola(f32& speed, f32& accel, f32 frames, f32 height);

void drawDebugPoint();
void drawDebugLine();
void drawDebugCircle();
void drawDebugSphere();
void drawDebugAxes(const EGG::Matrix34f& mtx);

void createEffect(const char* name, const EGG::Vector3f& position);
void createEffect(const char* name, const EGG::Matrix34f& mtx);
void createEffect(const char* name, const EGG::Vector3f& position, const EGG::Vector3f& scale);
void createEffect(const char* name, const EGG::Matrix34f& mtx, const EGG::Vector3f& scale);

} // namespace Objects
