#pragma legacy_struct_alignment off


// The temporary vectors of this file get their stack slots in the order of a class with a destructor
#define EGG_VECTOR3F_DESTRUCTOR

#include "geo/obj/ObjectMath.hpp"

#include <math.h>
#include <nw4r/math/mathTriangular.hpp>

#include "egg/math/eggMath.hpp"
#include "egg/math/eggQuat.hpp"
#include "geo/course/EggEffect.hpp"

// Strings of the inline functions in nw4r/math, one copy for the whole module.
extern const char lbl_1_data_2B00[]; // "FSqrt: Input is out of the domain."
extern const char lbl_1_data_2B24[]; // "arithmetic.h"
extern const char lbl_1_data_2BD4[]; // "NW4R:Failed assertion x <= 1.f && x >= -1.f"
extern const char lbl_1_data_2C00[]; // "triangular.h"
extern const char lbl_1_data_2C10[]; // "AcosDeg: Input is out of the domain."
extern const char lbl_1_data_2C38[]; // "triangular.h"
extern const char lbl_1_data_2C48[]; // "NW4R:Failed assertion x <= 1.f && x >= -1.f"
extern const char lbl_1_data_2C74[]; // "triangular.h"
extern const char lbl_1_data_2C84[]; // "AcosRad: Input is out of the domain."
extern const char lbl_1_data_2CAC[]; // "triangular.h"

extern "C" {
extern const EGG::Vector3f lbl_802A4100; // zero
extern const EGG::Vector3f RKSystem_ey;
EGG::Vector3f VEC3_fromCross(const EGG::Vector3f& a, const EGG::Vector3f& b);
EGG::Vector3f getColumn__5FieldFRCQ23EGG9Matrix34fi(const EGG::Matrix34f& mtx, s32 column);
void VWarning(const char* file, int line, const char* format, ...);
void Panic(const char* file, int line, const char* format, ...);
f32 FrSqrt(f32 x);
void setScale__Q23EGG6EffectFRCQ23EGG8Vector3f(EGG::Effect* effect, const EGG::Vector3f& scale);
void setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f(EGG::Effect* effect, const EGG::Matrix34f& mtx);
}
void VEC3_fromQuaternionRotated(EGG::Vector3f& out, const EGG::Quatf& q, const EGG::Vector3f& v);

namespace Objects {

extern const u8 sRed[4] = {0xff, 0, 0, 0xff};
extern const u8 sGreen[4] = {0, 0xff, 0, 0xff};
extern const u8 sBlue[4] = {0, 0, 0xff, 0xff};

} // namespace Objects

inline EGG::Vector3f::~Vector3f() {}

namespace Objects {

static inline f32 sinRad(f32 angle) { return nw4r::math::SinFIdx(40.743664f * angle); }
static inline f32 cosRad(f32 angle) { return nw4r::math::CosFIdx(40.743664f * angle); }

static inline f32 acosRad(f32 x) {
  bool isValid = x <= 1.0f && x >= -1.0f;
  if (!isValid) {
    VWarning(lbl_1_data_2CAC, 0xf2, lbl_1_data_2C84);
  }
  bool isValidAssert = x <= 1.0f && x >= -1.0f;
  if (!isValidAssert) {
    Panic(lbl_1_data_2C74, 0xf3, lbl_1_data_2C48);
  }
  return (f32)acos(x);
}

static inline f32 acosDeg(f32 x) {
  bool isValid = x <= 1.0f && x >= -1.0f;
  if (!isValid) {
    VWarning(lbl_1_data_2C38, 0x11e, lbl_1_data_2C10);
  }
  bool isValidAssert = x <= 1.0f && x >= -1.0f;
  if (!isValidAssert) {
    Panic(lbl_1_data_2C00, 0x11f, lbl_1_data_2BD4);
  }
  return 57.29578f * (f32)acos(x);
}

static inline f32 squareRoot(f32 x) {
  if (!(x >= 0.0f)) {
    VWarning(lbl_1_data_2B24, 0x273, lbl_1_data_2B00);
  }
  return x <= 0.0f ? 0.0f : x * FrSqrt(x);
}

static inline void setColumn(EGG::Matrix34f& mtx, s32 column, const EGG::Vector3f& v) {
  mtx.mtx[0][column] = v.x;
  mtx.mtx[1][column] = v.y;
  mtx.mtx[2][column] = v.z;
}

static inline void project(const EGG::Vector3f& start, const EGG::Vector3f& end, const EGG::Vector3f& p, f32& t) {
  EGG::Vector3f line = VEC3_sub(end, start);
  EGG::Vector3f offset = VEC3_sub(p, start);
  t = line.dot(offset) / line.squaredLength();
}
static inline f32 length(const EGG::Vector3f& v) { return EGG::Math<f32>::sqrt(v.squaredLength()); }

struct PointXZ {
  PointXZ(f32 x_, f32 z_) : x(x_), z(z_) {}
  f32 x, z;
};

f32 crossXZ(const EGG::Vector3f& p0, const EGG::Vector3f& p1, const EGG::Vector3f& p2) {
  PointXZ a(p0.x, p0.z);
  PointXZ b(p1.x, p1.z);
  PointXZ c(p2.x, p2.z);
  return (c.x - b.x) * (a.z - b.z) - (a.x - b.x) * (c.z - b.z);
}

void rotateAroundY(const EGG::Vector3f& v, EGG::Vector3f& out, f32 angle) {
  EGG::Quatf q;
  q.set(cosRad(0.5f * angle), 0.0f, sinRad(0.5f * angle), 0.0f);
  EGG::Vector3f flat = v;
  flat.y = 0.0f;
  EGG::Vector3f rotated;
  VEC3_fromQuaternionRotated(rotated, q, flat);
  out = rotated;
}

void rotateAroundX(const EGG::Vector3f& v, EGG::Vector3f& out, f32 angle) {
  EGG::Quatf q;
  q.set(0.0f, sinRad(0.5f * angle), cosRad(0.5f * angle), 0.0f);
  EGG::Vector3f flat = v;
  flat.x = 0.0f;
  EGG::Vector3f rotated;
  VEC3_fromQuaternionRotated(rotated, q, flat);
  out = rotated;
}

void rotateAroundAxis(const EGG::Vector3f& axis, EGG::Vector3f& v, f32 angle) {
  EGG::Matrix34f mtx;
  setColumn(mtx, 3, lbl_802A4100);
  mtx.setAxisRotation(axis, angle);
  v = mtx.multVector(v);
}

f32 getSlopeAngle(const EGG::Vector3f& v) {
  EGG::Vector3f flat(v.x, 0.0f, v.z);
  flat.normalise2();
  f32 cosine = flat.dot(v);
  if (cosine < -1.0f) {
    cosine = -1.0f;
  } else if (cosine > 1.0f) {
    cosine = 1.0f;
  }
  return acosDeg(cosine);
}

void makeForwardMatrix(const EGG::Vector3f& forward, EGG::Matrix34f& out) {
  EGG::Vector3f direction = forward;
  if (fabsf(direction.y) < 0.001f) {
    direction.y = 0.001f;
  }
  EGG::Vector3f flat(forward.x, 0.0f, forward.z);
  flat.normalise2();
  EGG::Vector3f right;
  if (direction.y > 0.0f) {
    right = VEC3_fromNeg(VEC3_fromCross(flat, direction));
  } else {
    right = VEC3_fromCross(flat, direction);
  }
  right.normalise2();
  EGG::Vector3f up = VEC3_fromCross(direction, right);
  setColumn(out, 3, lbl_802A4100);
  setColumn(out, 0, right);
  setColumn(out, 1, up);
  setColumn(out, 2, direction);
}

void makeRotationBetween(const EGG::Vector3f& from, const EGG::Vector3f& to, EGG::Matrix34f& out) {
  EGG::Vector3f axis = VEC3_fromCross(to, from);
  axis.normalise2();
  out.setAxisRotation(axis, -acosRad(from.dot(to)));
}

void rotateBetween(const EGG::Vector3f& from, const EGG::Vector3f& to, EGG::Vector3f& out) {
  EGG::Vector3f axis = VEC3_fromCross(to, from);
  axis.normalise2();
  f32 angle = acosRad(from.dot(to));
  EGG::Matrix34f mtx;
  setColumn(mtx, 3, lbl_802A4100);
  mtx.setAxisRotation(axis, angle);
  out = mtx.multVector(to);
}

void rotateVector(const EGG::Matrix34f& mtx, const EGG::Vector3f& v, EGG::Vector3f& out) {
  EGG::Matrix34f rotation = mtx;
  setColumn(rotation, 3, lbl_802A4100);
  out = rotation.multVector(v);
}

void makeUpForwardMatrix(const EGG::Vector3f& up, const EGG::Vector3f& forward, EGG::Matrix34f& out) {
  EGG::Vector3f direction = VEC3_sub(forward, Vec3_scale(up, forward.dot(up)));
  direction.normalise2();
  EGG::Vector3f right = VEC3_fromCross(up, direction);
  setColumn(out, 0, right);
  setColumn(out, 1, up);
  setColumn(out, 2, direction);
}

void tiltVector(const EGG::Vector3f& v, EGG::Vector3f& out, f32 angle, f32 heading) {
  EGG::Vector3f direction = v;
  if (fabsf(direction.y) < 0.001f) {
    direction.y = 0.001f;
  }
  EGG::Vector3f flat = direction;
  flat.y = 0.0f;
  EGG::Vector3f right;
  if (direction.y > 0.0f) {
    right = VEC3_fromCross(flat, direction);
  } else {
    right = VEC3_fromCross(direction, flat);
  }
  EGG::Matrix34f headingMtx;
  setColumn(headingMtx, 3, lbl_802A4100);
  headingMtx.setAxisRotation(direction, heading - 1.5707964f);
  EGG::Vector3f axis = headingMtx.multVector(right);
  EGG::Matrix34f tiltMtx;
  setColumn(tiltMtx, 3, lbl_802A4100);
  tiltMtx.setAxisRotation(axis, angle);
  out = tiltMtx.multVector(direction);
}

void rotateAroundPivot(const EGG::Matrix34f& mtx, const EGG::Vector3f& pivot, const EGG::Vector3f& axis,
                       EGG::Matrix34f& out, f32 angle) {
  EGG::Matrix34f rotation;
  rotation.setAxisRotation(axis, angle);
  setColumn(rotation, 3, lbl_802A4100);
  EGG::Vector3f rotatedPivot = rotation.multVector(pivot);
  EGG::Matrix34f base = mtx;
  setColumn(base, 3, lbl_802A4100);
  rotation.multiplyTo(base, out);
  EGG::Vector3f position = getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 3);
  EGG::Vector3f pivotPosition = Vec3_add(position, pivot);
  setColumn(out, 3, VEC3_sub(pivotPosition, rotatedPivot));
}

void removeScale(const EGG::Matrix34f& mtx, EGG::Matrix34f& out) {
  EGG::Vector3f right = getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 0);
  EGG::Vector3f up = getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 1);
  EGG::Vector3f forward = getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 2);
  right.normalise2();
  up.normalise2();
  forward.normalise2();
  setColumn(out, 0, right);
  setColumn(out, 1, up);
  setColumn(out, 2, forward);
  setColumn(out, 3, getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 3));
}

void makeRailMatrix(const Field::RailInterpolator* rail, EGG::Matrix34f& out) {
  makeForwardMatrix(rail->getCurTangentDir(), out);
  setColumn(out, 3, rail->getCurPos());
}

void makeRailMatrixBehind(const Field::RailInterpolator* rail, EGG::Matrix34f& out, f32 distance) {
  EGG::Vector3f position;
  EGG::Vector3f direction;
  rail->evalPositionAndTangentBehind(distance, position, direction);
  makeForwardMatrix(direction, out);
  setColumn(out, 3, position);
}

static inline void checkCorner(const EGG::Vector3f& p0, const EGG::Vector3f& p1, const EGG::Vector3f& p2,
                    const EGG::Vector3f& p, bool& out) {
  bool isConvex = crossXZ(p1, p0, p2) <= 0.0f;
  if (isConvex) {
    bool first = crossXZ(p, p0, p1) <= 0.0f;
    bool second = crossXZ(p, p1, p2) <= 0.0f;
    out = first || second;
  } else {
    bool first = crossXZ(p, p0, p1) > 0.0f;
    bool second = crossXZ(p, p1, p2) > 0.0f;
    out = first || second;
  }
}

f32 findNearestRailPoint(const Field::Rail* rail, const EGG::Vector3f& position, EGG::Vector3f& out) {
  f32 farthest = 20000.0f; // Never used, but its constant is in the original
  const Field::RailPoint* points = rail->getPoints();
  u16 count = rail->getPointCount();
  if (count == 2) {
    f32 t;
    project(points[0].pos, points[1].pos, position, t);
    if (t >= 0.0f && t < 1.0f) {
      EGG::Vector3f line = VEC3_sub(points[1].pos, points[0].pos);
      out = Vec3_add(points[0].pos, Vec3_fromScale(line, t));
      return length(VEC3_sub(position, out));
    }
    f32 distance = length(VEC3_sub(position, points[0].pos));
    f32 endDistance = length(VEC3_sub(position, points[count - 1].pos));
    if (distance <= endDistance) {
      out = points[0].pos;
    } else {
      distance = endDistance;
      out = points[count - 1].pos;
    }
    return distance;
  }

  f32 t0;
  f32 t1;
  f32 segmentT;
  f32 bestT = 0.0f;
  f32 best = -1.0f;
  s32 bestIdx = -1;
  s32 bestOffset = -1;
  for (u16 i = 0; i < count - 2; i++) {
    bool isInside;
    checkCorner(points[i].pos, points[i + 1].pos, points[i + 2].pos, position, isInside);
    if (isInside) {
      project(points[i].pos, points[i + 1].pos, position, t0);
      project(points[i + 1].pos, points[i + 2].pos, position, t1);
      if (t0 >= 0.0f && t0 < 1.0f) {
        EGG::Vector3f line = VEC3_sub(points[i + 1].pos, points[i].pos);
        f32 distance = length(VEC3_sub(position, Vec3_add(points[i].pos, Vec3_fromScale(line, t0))));
        if (best == -1.0f || distance < best) {
          bestT = t0;
          best = distance;
          bestIdx = i;
          bestOffset = 0;
          EGG::Vector3f nearest = Vec3_add(
              points[bestIdx].pos, Vec3_fromScale(VEC3_sub(points[bestIdx + 1].pos, points[bestIdx].pos), bestT));
        }
      } else if (t1 >= 0.0f && t1 < 1.0f) {
        EGG::Vector3f line = VEC3_sub(points[i + 2].pos, points[i + 1].pos);
        f32 distance = length(VEC3_sub(position, Vec3_add(points[i + 1].pos, Vec3_fromScale(line, t1))));
        if (best == -1.0f || distance < best) {
          bestT = t1;
          best = distance;
          bestIdx = i;
          bestOffset = 1;
          EGG::Vector3f nearest =
              Vec3_add(points[bestIdx + 1].pos,
                       Vec3_fromScale(VEC3_sub(points[bestIdx + 2].pos, points[bestIdx + 1].pos), bestT));
        }
      } else {
        f32 t;
        project(points[i].pos, points[i + 2].pos, position, t);
        if (t >= 0.0f && t < 1.0f) {
          f32 distance = length(VEC3_sub(position, points[i + 1].pos));
          if (best == -1.0f || distance < best) {
            best = distance;
            bestIdx = i;
            bestT = 0.0f;
            bestOffset = 1;
            EGG::Vector3f nearest =
                Vec3_add(points[bestIdx + 1].pos,
                         Vec3_fromScale(VEC3_sub(points[bestIdx + 2].pos, points[bestIdx + 1].pos), bestT));
          }
        }
      }
    } else {
      project(points[i].pos, points[i + 2].pos, position, t0);
      if (t0 >= 0.0f && t0 < 0.5f) {
        segmentT = 2.0f * t0;
        EGG::Vector3f line = VEC3_sub(points[i + 1].pos, points[i].pos);
        f32 distance = length(VEC3_sub(position, Vec3_add(points[i].pos, Vec3_fromScale(line, segmentT))));
        bestT = 2.0f * t0;
        best = distance;
        bestIdx = i;
        bestOffset = 0;
        EGG::Vector3f nearest = Vec3_add(
            points[bestIdx].pos, Vec3_fromScale(VEC3_sub(points[bestIdx + 1].pos, points[bestIdx].pos), bestT));
      } else if (t0 >= 0.5f && t0 < 1.0f) {
        segmentT = 2.0f * (t0 - 0.5f);
        EGG::Vector3f line = VEC3_sub(points[i + 2].pos, points[i + 1].pos);
        f32 distance = length(VEC3_sub(position, Vec3_add(points[i + 1].pos, Vec3_fromScale(line, segmentT))));
        bestT = segmentT;
        best = distance;
        bestIdx = i;
        bestOffset = 1;
        EGG::Vector3f nearest =
            Vec3_add(points[bestIdx + 1].pos,
                     Vec3_fromScale(VEC3_sub(points[bestIdx + 2].pos, points[bestIdx + 1].pos), bestT));
      }
    }
  }

  if (best >= 0.0f) {
    s32 idx = bestIdx + bestOffset;
    out = Vec3_add(points[idx].pos, Vec3_fromScale(VEC3_sub(points[idx + 1].pos, points[idx].pos), bestT));
  } else {
    best = length(VEC3_sub(position, points[0].pos));
    f32 endDistance = length(VEC3_sub(position, points[count - 1].pos));
    if (best <= endDistance) {
      out = points[0].pos;
    } else {
      best = endDistance;
      out = points[count - 1].pos;
    }
  }
  return best;
}

bool isInsideCorner(const EGG::Vector3f& p0, const EGG::Vector3f& p1, const EGG::Vector3f& p2,
                    const EGG::Vector3f& p) {
  bool isConvex = crossXZ(p1, p0, p2) <= 0.0f;
  if (isConvex) {
    bool first = crossXZ(p, p0, p1) <= 0.0f;
    bool second = crossXZ(p, p1, p2) <= 0.0f;
    return first || second;
  } else {
    bool first = crossXZ(p, p0, p1) > 0.0f;
    bool second = crossXZ(p, p1, p2) > 0.0f;
    return first || second;
  }
}

f32 projectOnLine(const EGG::Vector3f& start, const EGG::Vector3f& end, const EGG::Vector3f& p) {
  EGG::Vector3f line = VEC3_sub(end, start);
  EGG::Vector3f offset = VEC3_sub(p, start);
  return line.dot(offset) / line.squaredLength();
}

// Same as getSlopeAngle, but the cosine stays in a variable of the caller
static inline f32 slopeAngle(const EGG::Vector3f& v, f32& cosine) {
  EGG::Vector3f flat(v.x, 0.0f, v.z);
  flat.normalise2();
  cosine = flat.dot(v);
  if (cosine < -1.0f) {
    cosine = -1.0f;
  } else if (cosine > 1.0f) {
    cosine = 1.0f;
  }
  return acosDeg(cosine);
}

void makeUprightMatrix(const EGG::Vector3f& position, const EGG::Vector3f& forward, EGG::Matrix34f& out) {
  EGG::Vector3f direction = forward;
  f32 slopeCosine;
  if (slopeAngle(direction, slopeCosine) > 45.0f) {
    EGG::Vector3f flat(direction.x, 0.0f, direction.z);
    flat.normalise2();
    if (fabsf(direction.y) < 0.9f) {
      // Written through a reference: naming the vector directly changes how the compiler merges the two branches
      EGG::Vector3f& gentle = direction;
      if (gentle.x > 0.0f) {
        gentle.x = 0.3f;
      } else {
        gentle.x = -0.3f;
      }
      if (gentle.z > 0.0f) {
        gentle.z = 0.3f;
      } else {
        gentle.z = -0.3f;
      }
      direction.normalise2();
    }
    EGG::Vector3f axis = VEC3_fromCross(flat, direction);
    rotateAroundAxis(axis, flat, 0.7853982f);
    direction = flat;
    direction.normalise2();
  }
  EGG::Vector3f right = VEC3_fromCross(RKSystem_ey, direction);
  f32 cosine = RKSystem_ey.dot(direction);
  f32 sine = squareRoot(1.0f - cosine * cosine);
  EGG::Vector3f flatForward = Vec3_scale(VEC3_fromCross(right, RKSystem_ey), sine);
  setColumn(out, 0, right);
  setColumn(out, 1, RKSystem_ey);
  setColumn(out, 2, flatForward);
  setColumn(out, 3, position);
}

f32 calcParabola(u32 frame, f32 speed, f32 accel) { return speed * frame - 0.5f * accel * frame * frame; }

void makeParabola(f32& speed, f32& accel, f32 frames, f32 height) {
  speed = 2.0f * height / frames;
  accel = speed * speed / (2.0f * height);
}

void drawDebugPoint() {}
void drawDebugLine() {}
void drawDebugCircle() {}
void drawDebugSphere() {}

static inline void drawAxis(const EGG::Vector3f& start, const EGG::Vector3f& end, const u8* color) {}

void drawDebugAxes(const EGG::Matrix34f& mtx) {
  EGG::Vector3f start0 = getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 3);
  EGG::Vector3f right = getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 0);
  drawAxis(start0, right, sRed);
  EGG::Vector3f start1 = getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 3);
  EGG::Vector3f up = getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 1);
  drawAxis(start1, up, sGreen);
  EGG::Vector3f start2 = getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 3);
  EGG::Vector3f forward = getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 2);
  drawAxis(start2, forward, sBlue);
}

void createEffect(const char* name, const EGG::Vector3f& position) {
  EGG::Effect effect(name, 0);
  effect.create();
  effect.setPos(position);
  effect.calc();
}

void createEffect(const char* name, const EGG::Matrix34f& mtx) {
  EGG::Effect effect(name, 0);
  effect.create();
  setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f(&effect, mtx);
  effect.calc();
}

void createEffect(const char* name, const EGG::Vector3f& position, const EGG::Vector3f& scale) {
  EGG::Effect effect(name, 0);
  effect.create();
  effect.setPos(position);
  setScale__Q23EGG6EffectFRCQ23EGG8Vector3f(&effect, scale);
  effect.calc();
}

void createEffect(const char* name, const EGG::Matrix34f& mtx, const EGG::Vector3f& scale) {
  EGG::Effect effect(name, 0);
  effect.create();
  setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f(&effect, mtx);
  setScale__Q23EGG6EffectFRCQ23EGG8Vector3f(&effect, scale);
  effect.calc();
}

} // namespace Objects
