#include <nw4r/math/mathTypes.hpp>

using nw4r::math::VEC3;
using nw4r::math::VEC3Dot;

extern "C" {
VEC3 VEC3_sub(const VEC3&, const VEC3&);
VEC3 Vec3_add(const VEC3&, const VEC3&);
VEC3 Vec3_fromScale(float, const VEC3&);


static inline VEC3 addScaled(const VEC3& a, float scale, const VEC3& edge) {
    return Vec3_add(a, Vec3_fromScale(scale, edge));
}

namespace output {
#ifdef __MWERKS__
void Vec3_add(VEC3*, const VEC3&, const VEC3&);
void Vec3_scale(VEC3*, const VEC3&, float);
#else
static inline void Vec3_add(VEC3* out, const VEC3& a, const VEC3& b) {
    *out = ::Vec3_add(a, b);
}
static inline void Vec3_scale(VEC3* out, const VEC3& a, float s) {
    *out = ::Vec3_fromScale(s, a);
}
#endif
}

static inline VEC3 interior(const VEC3& a, const VEC3& ab, const VEC3& ac,
                           float vb, float vc, double inverse) {
    VEC3 second, partial, first;
    output::Vec3_scale(&first, ab, vb * inverse);
    output::Vec3_add(&partial, a, first);
    output::Vec3_scale(&second, ac, vc * inverse);
    return Vec3_add(partial, second);
}

// Closest point on triangle ABC, tested by vertex and edge regions.
VEC3 fn_1_352A70(const VEC3& a, const VEC3& b, const VEC3& c, const VEC3& point) {
    VEC3 ab = VEC3_sub(b, a);
    VEC3 ac = VEC3_sub(c, a);
    VEC3 ap = VEC3_sub(point, a);
    float d1 = VEC3Dot(&ab, &ap);
    float d2 = VEC3Dot(&ac, &ap);
    if (d1 <= 0.0f && d2 <= 0.0f)
        return a;

    VEC3 bp = VEC3_sub(point, b);
    float d3 = VEC3Dot(&ab, &bp);
    float d4 = VEC3Dot(&ac, &bp);
    if (d3 >= 0.0f && d4 <= d3)
        return b;

    float vc = d1 * d4 - d3 * d2;
    if (vc <= 0.0f && d1 >= 0.0f && d3 <= 0.0f)
        return Vec3_add(a, Vec3_fromScale(d1 / (d1 - d3), ab));

    VEC3 cp = VEC3_sub(point, c);
    float d5 = VEC3Dot(&ab, &cp);
    float d6 = VEC3Dot(&ac, &cp);
    if (d6 >= 0.0f && d5 <= d6)
        return c;

    float vb = d5 * d2 - d1 * d6;
    if (vb <= 0.0f && d2 >= 0.0f && d6 <= 0.0f)
        return Vec3_add(a, Vec3_fromScale(d2 / (d2 - d6), ac));

    float va = d3 * d6 - d5 * d4;
    if (va <= 0.0f && d4 - d3 >= 0.0f && d5 - d6 >= 0.0f) {
        return addScaled(b, (d4 - d3) / ((d4 - d3) + (d5 - d6)), VEC3_sub(c, b));
    }

    double inverse = 1.0 / (va + vb + vc);
    return interior(a, ab, ac, vb, vc, inverse);
}
}
