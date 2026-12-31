#define NW4R_MATH_BROADWAY
#include "item/ItemObjTurn.hpp"

#include <string.h>

#include "field/VectorDivide.hpp"
#include "item/ItemMath.hpp"

namespace Item {

// Straight pieces used to measure the length of a curve
enum { SAMPLE_COUNT = 8 };

void ItemObjTurn::init(const EGG::Vector3f* points, f32 speed) {
  mPoints[0] = points[0];
  mPoints[1] = points[1];
  mPoints[2] = points[2];
  mPoints[3] = points[3];
  calcCurve();
  setSpeed(speed);
  mT = 0.0f;
}

void ItemObjTurn::setSpeed(f32 speed) {
  mSpeed = speed;
  mStep = speed * mInvLength;
}

void ItemObjTurn::calcPos(EGG::Vector3f& pos) {
  f32 t = mT;
  f32 s = 1.0f - t;
  f32 st = 3.0f * t * s;
  f32 a = s * (s * s);
  f32 b = st * s;
  f32 c = st * t;
  f32 d = t * (t * t);
  VEC3Scale(&pos, &mCurve[0], a);
  addScaled(pos, mCurve[1], b);
  addScaled(pos, mCurve[2], c);
  addScaled(pos, mCurve[3], d);
}

inline void addScaledFlat(EGG::Vector3f& out, const EGG::Vector3f& v, f32 scale) {
  out.x += v.x * scale;
  out.z += v.z * scale;
}

// Point of a Bezier curve without y
inline void calcFlat(EGG::Vector3f& pos, const EGG::Vector3f* p, f32 t) {
  f32 s = 1.0f - t;
  f32 st = 3.0f * t * s;
  f32 a = s * (s * s);
  f32 b = st * s;
  f32 c = st * t;
  f32 d = t * (t * t);
  pos.x = p[0].x * a;
  pos.z = p[0].z * a;
  addScaledFlat(pos, p[1], b);
  addScaledFlat(pos, p[2], c);
  addScaledFlat(pos, p[3], d);
}

void ItemObjTurn::calcPosFlat(EGG::Vector3f& pos) {
  f32 t = mT;
  f32 s = 1.0f - t;
  f32 st = 3.0f * t * s;
  f32 a = s * (s * s);
  f32 b = st * s;
  f32 c = st * t;
  f32 d = t * (t * t);
  pos.x = mCurve[0].x * a;
  pos.z = mCurve[0].z * a;
  addScaledFlat(pos, mCurve[1], b);
  addScaledFlat(pos, mCurve[2], c);
  addScaledFlat(pos, mCurve[3], d);
}

void ItemObjTurn::calcPosEvenY(EGG::Vector3f& pos) {
  calcFlat(pos, mCurve, mT);
  pos.y = lerp(mCurve[0].y, mCurve[3].y, mT);
}

inline void setSum(EGG::Vector3f& out, const EGG::Vector3f& base, const EGG::Vector3f& v,
                   f32 scale) {
  out.x = base.x + v.x * scale;
  out.y = base.y + v.y * scale;
  out.z = base.z + v.z * scale;
}

void ItemObjTurn::calcCurve() {
  mCurve[0] = mPoints[1];
  mCurve[3] = mPoints[2];

  EGG::Vector3f dir;
  VEC3Sub(&dir, &mPoints[2], &mPoints[1]);
  f32 length = fn_1_283B50(&dir, dir);

  EGG::Vector3f before;
  VEC3Sub(&before, &mPoints[2], &mPoints[0]);
  fn_1_283B50(&before, before);
  setSum(mCurve[1], mCurve[0], before, length / 3.0f);

  EGG::Vector3f after;
  VEC3Sub(&after, &mPoints[3], &mPoints[1]);
  fn_1_283B50(&after, after);
  setSum(mCurve[2], mCurve[3], after, -length / 3.0f);

  EGG::Vector3f first;
  EGG::Vector3f second;
  EGG::Vector3f* last = &first;
  EGG::Vector3f* pos = &second;

  mT = 0.0f;
  calcPos(*last);
  mLength = 0.0f;
  for (s32 i = 0; i < SAMPLE_COUNT; i++) {
    mT += 1.0f / SAMPLE_COUNT;
    calcPos(*pos);
    mLength += checkedSqrt(PSVECSquareDistance((const Vec*)last, (const Vec*)pos));
    EGG::Vector3f* tmp = last;
    last = pos;
    pos = tmp;
  }
  mInvLength = mLength > 0.0f ? 1.0f / mLength : 1.0f;
}

bool ItemObjTurn::addPoint(const EGG::Vector3f& point) {
  memmove(mPoints, &mPoints[1], sizeof(EGG::Vector3f) * (POINT_COUNT - 1));
  mPoints[3] = point;
  mT -= 1.0f;
  f32 way = mT * mLength;
  calcCurve();
  mT = way * mInvLength;
  mStep = mSpeed * mInvLength;
  return mT >= 1.0f;
}

// Number and share of the pieces in calcCurve. Nothing reads them.
extern const s32 sampleCount = SAMPLE_COUNT;
extern const f32 sampleShare = 1.0f / SAMPLE_COUNT;

} // namespace Item
