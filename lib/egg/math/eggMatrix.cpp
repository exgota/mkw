#define VEC3_DTOR_INLINE
#include <egg/math/eggMatrix.hpp>
#include <rvl/gx/gxTransform.h>
#include <rvl/mtx/mtx.h>

extern "C" {
void calcRPY__Q23EGG9Matrix34fCFv(const EGG::Matrix34f* self,
                                  EGG::Vector3f* out);
}

namespace EGG {

void Matrix34f::inverseToC(Matrix34f& inv) const {
  f32 det = mtx[2][2] * (mtx[0][0] * mtx[1][1]) +
            mtx[2][0] * (mtx[0][1] * mtx[1][2]) +
            mtx[2][1] * (mtx[0][2] * mtx[1][0]) -
            mtx[0][2] * (mtx[2][0] * mtx[1][1]) -
            mtx[2][2] * (mtx[1][0] * mtx[0][1]) -
            mtx[1][2] * (mtx[0][0] * mtx[2][1]);

  if (!det) {
    inv.makeIdentity();
    return;
  }

  f32 invDet = 1.0f / det;

  inv.mtx[0][0] = invDet * (mtx[1][1] * mtx[2][2] - mtx[2][1] * mtx[1][2]);
  inv.mtx[0][1] = invDet * -(mtx[0][1] * mtx[2][2] - mtx[2][1] * mtx[0][2]);
  inv.mtx[0][2] = invDet * (mtx[0][1] * mtx[1][2] - mtx[1][1] * mtx[0][2]);
  inv.mtx[1][0] = invDet * -(mtx[1][0] * mtx[2][2] - mtx[2][0] * mtx[1][2]);
  inv.mtx[1][1] = invDet * (mtx[0][0] * mtx[2][2] - mtx[2][0] * mtx[0][2]);
  inv.mtx[1][2] = invDet * -(mtx[0][0] * mtx[1][2] - mtx[0][2] * mtx[1][0]);
  inv.mtx[2][0] = invDet * (mtx[1][0] * mtx[2][1] - mtx[2][0] * mtx[1][1]);
  inv.mtx[2][1] = invDet * -(mtx[0][0] * mtx[2][1] - mtx[2][0] * mtx[0][1]);
  inv.mtx[2][2] = invDet * (mtx[0][0] * mtx[1][1] - mtx[1][0] * mtx[0][1]);
}

void Matrix34f::inverseTo(Matrix34f& to) const {
  PSMTXInverse(mtx, to.mtx);
}

void Matrix34f::inverseTransposeTo(Matrix34f& to) const {
  PSMTXInvXpose(mtx, to.mtx);
}

void Matrix34f::makeIdentity() {
  makeZero();
  mtx[2][2] = 1.0f;
  mtx[1][1] = 1.0f;
  mtx[0][0] = 1.0f;
}

} // namespace EGG

extern "C" void calcRPY__Q23EGG9Matrix34fCFv(const EGG::Matrix34f* self,
                                             EGG::Vector3f* out) {
  f32 m00 = self->mtx[0][0];
  f32 m10 = self->mtx[1][0];
  f32 m20 = self->mtx[2][0];
  f32 m21 = self->mtx[2][1];
  f32 m22 = self->mtx[2][2];

  f32 a = EGG::Math<f32>::abs(m20);
  if (a > 0.999999f) {
    f32 m01 = self->mtx[0][1];
    f32 m02 = self->mtx[0][2];
    out->x = 0.0f;
    out->y = m20 / a;
    out->y *= -1.5707963705062866f;
    out->z = EGG::Math<f32>::atan2(-m01, -m20 * m02);
  } else {
    out->x = EGG::Math<f32>::atan2(m21, m22);
    out->y = EGG::Math<f32>::asin(-m20);
    out->z = EGG::Math<f32>::atan2(m10, m00);
  }
}

namespace EGG {

Matrix34f::Matrix34f(f32 xx, f32 xy, f32 xz, f32 xw, f32 yx, f32 yy, f32 yz,
                     f32 yw, f32 zx, f32 zy, f32 zz, f32 zw) {
  mtx[0][0] = xx;
  mtx[0][1] = xy;
  mtx[0][2] = xz;
  mtx[0][3] = xw;
  mtx[1][0] = yx;
  mtx[1][1] = yy;
  mtx[1][2] = yz;
  mtx[1][3] = yw;
  mtx[2][0] = zx;
  mtx[2][1] = zy;
  mtx[2][2] = zz;
  mtx[2][3] = zw;
}

void Matrix34f::makeSRT(const Vector3f& s, const Vector3f& r,
                        const Vector3f& t) {
  const f32 sin[3] = {Math<f32>::sin(r.x), Math<f32>::sin(r.y),
                      Math<f32>::sin(r.z)};
  const f32 cos[3] = {Math<f32>::cos(r.x), Math<f32>::cos(r.y),
                      Math<f32>::cos(r.z)};

  const f32 c0_c2 = cos[0] * cos[2];
  const f32 s0_s1 = sin[0] * sin[1];
  const f32 c0_s2 = cos[0] * sin[2];

  mtx[0][0] = s.x * (cos[1] * cos[2]);
  mtx[1][0] = s.x * (cos[1] * sin[2]);
  mtx[2][0] = s.x * (-sin[1]);

  mtx[0][1] = s.y * ((s0_s1 * cos[2]) - c0_s2);
  mtx[1][1] = s.y * ((s0_s1 * sin[2]) + c0_c2);
  mtx[2][1] = s.y * (sin[0] * cos[1]);

  mtx[0][2] = s.z * ((c0_c2 * sin[1]) + (sin[0] * sin[2]));
  mtx[1][2] = s.z * ((c0_s2 * sin[1]) - (sin[0] * cos[2]));
  mtx[2][2] = s.z * (cos[0] * cos[1]);

  mtx[0][3] = t.x;
  mtx[1][3] = t.y;
  mtx[2][3] = t.z;
}

void Matrix34f::makeRT(const Vector3f& r, const Vector3f& t) {
  const f32 sin[3] = {Math<f32>::sin(r.x), Math<f32>::sin(r.y),
                      Math<f32>::sin(r.z)};
  const f32 cos[3] = {Math<f32>::cos(r.x), Math<f32>::cos(r.y),
                      Math<f32>::cos(r.z)};

  const f32 c0_c2 = cos[0] * cos[2];
  const f32 s0_s1 = sin[0] * sin[1];
  const f32 c0_s2 = cos[0] * sin[2];

  mtx[0][0] = (cos[1] * cos[2]);
  mtx[1][0] = (cos[1] * sin[2]);
  mtx[2][0] = (-sin[1]);

  mtx[0][1] = (s0_s1 * cos[2]) - c0_s2;
  mtx[1][1] = (s0_s1 * sin[2]) + c0_c2;
  mtx[2][1] = (sin[0] * cos[1]);

  mtx[0][2] = (c0_c2 * sin[1]) + (sin[0] * sin[2]);
  mtx[1][2] = (c0_s2 * sin[1]) - (sin[0] * cos[2]);
  mtx[2][2] = (cos[0] * cos[1]);

  mtx[0][3] = t.x;
  mtx[1][3] = t.y;
  mtx[2][3] = t.z;
}

void Matrix34f::makeR(const Vector3f& r) {
  const f32 sin[3] = {Math<f32>::sin(r.x), Math<f32>::sin(r.y),
                      Math<f32>::sin(r.z)};
  const f32 cos[3] = {Math<f32>::cos(r.x), Math<f32>::cos(r.y),
                      Math<f32>::cos(r.z)};

  const f32 c0_c2 = cos[0] * cos[2];
  const f32 s0_s1 = sin[0] * sin[1];
  const f32 c0_s2 = cos[0] * sin[2];

  mtx[0][0] = (cos[1] * cos[2]);
  mtx[1][0] = (cos[1] * sin[2]);
  mtx[2][0] = (-sin[1]);

  mtx[0][1] = (s0_s1 * cos[2]) - c0_s2;
  mtx[1][1] = (s0_s1 * sin[2]) + c0_c2;
  mtx[2][1] = (sin[0] * cos[1]);

  mtx[0][2] = (c0_c2 * sin[1]) + (sin[0] * sin[2]);
  mtx[1][2] = (c0_s2 * sin[1]) - (sin[0] * cos[2]);
  mtx[2][2] = (cos[0] * cos[1]);

  mtx[0][3] = 0.0f;
  mtx[1][3] = 0.0f;
  mtx[2][3] = 0.0f;
}

void Matrix34f::makeST(const Vector3f& s, const Vector3f& t) {
  mtx[0][0] = s.x;
  mtx[1][0] = 0.0f;
  mtx[2][0] = 0.0f;
  mtx[0][1] = 0.0f;
  mtx[1][1] = s.y;
  mtx[2][1] = 0.0f;
  mtx[0][2] = 0.0f;
  mtx[1][2] = 0.0f;
  mtx[2][2] = s.z;
  mtx[0][3] = t.x;
  mtx[1][3] = t.y;
  mtx[2][3] = t.z;
}

void Matrix34f::makeQT(const Quatf& q, const Vector3f& t) {
  f32 yy = 2.0f * q.y * q.y;
  f32 zz = 2.0f * q.z * q.z;
  f32 xx = 2.0f * q.x * q.x;
  f32 xy = 2.0f * q.x * q.y;
  f32 xz = 2.0f * q.x * q.z;
  f32 yz = 2.0f * q.y * q.z;
  f32 wz = 2.0f * q.w * q.z;
  f32 wx = 2.0f * q.w * q.x;
  f32 wy = 2.0f * q.w * q.y;

  mtx[0][0] = 1.0f - yy - zz;
  mtx[0][1] = xy - wz;
  mtx[0][2] = xz + wy;

  mtx[1][0] = xy + wz;
  mtx[1][1] = 1.0f - xx - zz;
  mtx[1][2] = yz - wx;

  mtx[2][0] = xz - wy;
  mtx[2][1] = yz + wx;
  mtx[2][2] = 1.0f - xx - yy;

  mtx[0][3] = t.x;
  mtx[1][3] = t.y;
  mtx[2][3] = t.z;
}

void Matrix34f::makeQ(const Quatf& q) {
  f32 yy = 2.0f * q.y * q.y;
  f32 zz = 2.0f * q.z * q.z;
  f32 xx = 2.0f * q.x * q.x;
  f32 xy = 2.0f * q.x * q.y;
  f32 xz = 2.0f * q.x * q.z;
  f32 yz = 2.0f * q.y * q.z;
  f32 wz = 2.0f * q.w * q.z;
  f32 wx = 2.0f * q.w * q.x;
  f32 wy = 2.0f * q.w * q.y;

  mtx[0][0] = 1.0f - yy - zz;
  mtx[0][1] = xy - wz;
  mtx[0][2] = xz + wy;

  mtx[1][0] = xy + wz;
  mtx[1][1] = 1.0f - xx - zz;
  mtx[1][2] = yz - wx;

  mtx[2][0] = xz - wy;
  mtx[2][1] = yz + wx;
  mtx[2][2] = 1.0f - xx - yy;

  mtx[0][3] = 0.0f;
  mtx[1][3] = 0.0f;
  mtx[2][3] = 0.0f;
}

void Matrix34f::makeS(const Vector3f& s) {
  mtx[0][0] = s.x;
  mtx[0][1] = 0.0f;
  mtx[0][2] = 0.0f;
  mtx[1][0] = 0.0f;
  mtx[1][1] = s.y;
  mtx[1][2] = 0.0f;
  mtx[2][0] = 0.0f;
  mtx[2][1] = 0.0f;
  mtx[2][2] = s.z;
  mtx[0][3] = 0.0f;
  mtx[1][3] = 0.0f;
  mtx[2][3] = 0.0f;
}

void Matrix34f::makeT(const Vector3f& t) {
  mtx[0][0] = 1.0f;
  mtx[0][1] = 0.0f;
  mtx[0][2] = 0.0f;
  mtx[1][0] = 0.0f;
  mtx[1][1] = 1.0f;
  mtx[1][2] = 0.0f;
  mtx[2][0] = 0.0f;
  mtx[2][1] = 0.0f;
  mtx[2][2] = 1.0f;
  mtx[0][3] = t.x;
  mtx[1][3] = t.y;
  mtx[2][3] = t.z;
}

void Matrix34f::fromQuat(const Quatf& q) {
  f32 w = q.w;
  mtx[0][0] = 1.0f - 2.0f * q.y * q.y - 2.0f * q.z * q.z;
  mtx[0][1] = 2.0f * q.x * q.y - 2.0f * w * q.z;
  mtx[0][2] = 2.0f * q.x * q.z + 2.0f * w * q.y;

  mtx[1][0] = 2.0f * q.x * q.y + 2.0f * w * q.z;
  mtx[1][1] = 1.0f - 2.0f * q.x * q.x - 2.0f * q.z * q.z;
  mtx[1][2] = 2.0f * q.y * q.z - 2.0f * w * q.x;

  mtx[2][0] = 2.0f * q.x * q.z - 2.0f * w * q.y;
  mtx[2][1] = 2.0f * q.y * q.z + 2.0f * w * q.x;
  mtx[2][2] = 1.0f - 2.0f * q.x * q.x - 2.0f * q.y * q.y;

  mtx[2][3] = 0.0f;
  mtx[1][3] = 0.0f;
  mtx[0][3] = 0.0f;
}

void Matrix34f::setAxisRotation(const Vector3f& axis, f32 rot) {
  Quatf q;
  q.setAxisRotation(axis, rot);
  makeQ(q);
}

Vector3f Matrix34f::multVector(const Vector3f& vec) const {
  Vector3f ret;
  PSMTXMultVec(mtx, reinterpret_cast<const Vec*>(&vec),
               reinterpret_cast<Vec*>(&ret));
  return ret;
}

void Matrix34f::loadPosMtx(u32 posMtxId) {
  GXLoadPosMtxImm(mtx, posMtxId);
}

void Matrix34f::multiplyTo(const Matrix34f& m2, Matrix34f& to) const {
  PSMTXConcat(mtx, m2.mtx, to.mtx);
}

Matrix34f Matrix34f::ident(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                           0.0f, 0.0f, 1.0f, 0.0f);

} // namespace EGG
