#pragma once

#include <egg/math/eggMatrix.hpp>

// Rotates the matrix around its own Z axis. The angle is in degrees.
void rotateMtxZ(EGG::Matrix34f& mtx, f32 angle);
