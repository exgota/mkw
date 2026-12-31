/*!
 * @file
 * @brief TODO
 */

#include <float.h>
#include <decomp.h>
#define VEC3_DTOR_INLINE
#include <egg/math/eggQuat.hpp>

namespace EGG {

#undef FLT_EPSILON
#define FLT_EPSILON 1.192092896e-07F

// Symbol: set__Q23EGG5QuatfFffff
void Quatf::set(float a, float b, float c, float d) {
  w = a;
  x = b;
  y = c;
  z = d;
}

void Quatf::setRPY(const Vector3f& euler) {
  f32 cosZ = EGG::Mathf::cos(0.5f * euler.z);
  f32 cosY = EGG::Mathf::cos(0.5f * euler.y);
  f32 cosX = EGG::Mathf::cos(0.5f * euler.x);

  f32 sinZ = EGG::Mathf::sin(0.5f * euler.z);
  f32 sinY = EGG::Mathf::sin(0.5f * euler.y);
  f32 sinX = EGG::Mathf::sin(0.5f * euler.x);

  f32 cZcY = cosZ * cosY;
  f32 sZsY = sinZ * sinY;
  this->w = cZcY * cosX + sZsY * sinX;
  this->x = cZcY * sinX - sZsY * cosX;
  f32 cZsY = cosZ * sinY;
  f32 sZcY = sinZ * cosY;
  this->y = cZsY * cosX + sZcY * sinX;
  this->z = sZcY * cosX - cZsY * sinX;
}

void Quatf::setRPY(float x, float y, float z) {
  // doesn't match without inlining the function above
  Vector3f vec;
  vec.x = x;
  vec.y = y;
  vec.z = z;
  this->setRPY(vec);
}

void Quatf::setAxisRotation(const Vector3f &axis, f32 rot) {
  // Only the constants of unused code are left here
  2.0f;
  0.0f;

  const f32 half_angle = rot * 0.5f;
  const f32 cos = Math<f32>::cos(half_angle);
  const f32 sin = Math<f32>::sin(half_angle);
  set(cos, sin * axis.x, sin * axis.y, sin * axis.z);
}


float Quatf::squareNorm() {
  return axisSquareNorm() + w*w;
}

void Quatf::normalise() {
  f32 sqNorm = squareNorm();
  if (sqNorm > FLT_EPSILON) {
    f32 mag = Math<f32>::sqrt(sqNorm);
    if (mag > 0.0f) {
        multScalar(Math<f32>::inv(mag));
    }
  }
}

void Quatf::inverse(Quatf& out) {
  Quatf conj = conjugate();
  f32 sqNorm = squareNorm();
  if (sqNorm > 0.0f) {
    f32 sqNormInv = 1.0f / sqNorm;
    out.x = sqNormInv * conj.x;
    out.y = sqNormInv * conj.y;
    out.z = sqNormInv * conj.z;
    out.w = sqNormInv * conj.w;
  } else {
    out.w = conj.w;
    out.x = conj.x;
    out.y = conj.y;
    out.z = conj.z;
  }
}

void Quatf::rotateVector(const Vector3f& vec, Vector3f& ret) const {
  Quatf conj = conjugate();
  Quatf res;
  vecMul(*this, vec, res);
  quatMul(res, res, conj);
  ret.set(res.x, res.y, res.z);
}

void Quatf::rotateVectorInv(const Vector3f& vec, Vector3f& ret) const {
  Quatf conj = conjugate();
  Quatf res;
  vecMul(conj, vec, res);
  quatMul(res, res, *this);
  ret.set(res.x, res.y, res.z);
}

static inline void addScaled(Quatf& out, const Vector3f& v, f32 scale) {
  out.x += scale * v.x;
  out.y += scale * v.y;
  out.z += scale * v.z;
}

void Quatf::vecMul(const Quatf& q, const Vector3f& v, Quatf& out) const {
  out.w = -(q.x * v.x + q.y * v.y + q.z * v.z);
  // The cross product goes into out first. The final code only has the sums,
  // but these stores decide the order of the instructions.
  f32 z = q.x * v.y - q.y * v.x;
  f32 y = q.z * v.x - q.x * v.z;
  f32 x = q.y * v.z - q.z * v.y;
  out.x = x;
  out.y = y;
  out.z = z;
  addScaled(out, v, q.w);
}

void Quatf::slerpTo(const EGG::Quatf &q1, f32 t, EGG::Quatf &dst) const {
  f32 dot = x * q1.x + y * q1.y + z * q1.z + w * q1.w;

  if (dot > 1.0f) {
    dot = 1.0f;
  } else if (dot < -1.0f) {
    dot = -1.0f;
  }

  bool bDot;
  if (dot < 0.0) {
    dot = -dot;
    bDot = true;
  } else {
    dot = dot;
    bDot = false;
  }

  f32 acos = Mathf::acos(dot);
  f32 sin = Mathf::sin(acos);

  f32 s;
  f32 recip;
  if (Mathf::abs(sin) < 0.00001f) {
    s = 1.0f - t;
    recip = t;
  } else {
    f32 invSin = 1.0f / sin;
    f32 tmp0 = t * acos;
    s = invSin * Mathf::sin(acos - tmp0);
    recip = invSin * Mathf::sin(tmp0);
  }

  if (bDot) recip = -recip;
  dst.x = s * x + recip * q1.x;
  dst.y = s * y + recip * q1.y;
  dst.z = s * z + recip * q1.z;
  dst.w = s * w + recip * q1.w;
}

extern "C" EGG::Vector3f Vector3f_cross(const EGG::Vector3f*, const EGG::Vector3f*);

void Quatf::makeVectorRotation(const Vector3f& v0, const Vector3f& v1) {
  Vector3f cross = Vector3f_cross(&v0, &v1);
  f32 t0 = (v0.dot(v1) + 1.0f) * 2.0f;
  if (t0 < 0.0f) {
    t0 = 0.0f;
  }
  f32 s = Math<f32>::sqrt(t0);
  if (s <= FLT_EPSILON) {
    setIdentity();
  } else {
    f32 inv = 1.0f / s;
    set(s * 0.5f, cross.x * inv, cross.y * inv, cross.z * inv);
  }
}

} // namespace EGG
