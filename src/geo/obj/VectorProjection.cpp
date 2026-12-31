#include <egg/math/eggVector.hpp>
typedef EGG::Vector3f VEC3;

extern "C" VEC3 Vec3_scale(const VEC3&, float);

static inline float projectionFactor(const VEC3& v, const VEC3& axis) {
    float dot = v.z * axis.z + (v.x * axis.x + v.y * axis.y);
    return dot / axis.lenSq();
}

extern "C" VEC3 fn_1_23ACF8(const VEC3& v, const VEC3& axis) {
    return Vec3_scale(axis, projectionFactor(v, axis));
}

extern "C" float fn_1_23AD44(const VEC3& v, const VEC3& axis, VEC3* result) {
    float factor = projectionFactor(v, axis);
    VEC3 projected = Vec3_scale(axis, factor);
    result->x = projected.x;
    result->y = projected.y;
    result->z = projected.z;
    return factor;
}
