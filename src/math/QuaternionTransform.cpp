#include <rk_types.h>

struct QuaternionTransform {
    f32 quaternion[4];
    f32 translation[3];
};

extern "C" {
void C_QUATMtx(f32*, const f32 (*)[4]);
f32 PSQUATDotProduct(const f32*, const f32*);
void PSQUATScale(const f32*, f32*, f32);

void fn_1_2CC514(QuaternionTransform* self, f32 matrix[3][4], const f32* previous) {
    self->translation[0] = matrix[0][3];
    self->translation[1] = matrix[1][3];
    self->translation[2] = matrix[2][3];
    C_QUATMtx(self->quaternion, matrix);
    // Keep successive rotations in the same quaternion hemisphere.
    if (previous && PSQUATDotProduct(self->quaternion, previous) < 0.0f) {
        PSQUATScale(self->quaternion, self->quaternion, -1.0f);
    }
}
}
