// Class layouts and names adapted from Pulsar (MIT, MarioKartWii/Lakitu/LakituPlayer.hpp)
// and Kinoko (MIT, game/field/jugem/JugemMove.hh, JugemMove.cc).
#define EGG_VECTOR3F_DESTRUCTOR
#include <egg/math/eggVector.hpp>

#include <egg/math/eggMath.hpp>
#include <egg/math/eggMatrix.hpp>
#include <field/CourseModel.hpp>
#include <geo/BoxColManager.hpp>
#include <geo/MapObjManager.hpp>
#include <geo/Object.hpp>
#include <kart/KartDynamics.hpp>
#include <kart/KartObjectProxy.hpp>
#include <nw4r/math/mathTriangular.hpp>
#include <nw4r/math/mathTypes.hpp>
#include <race/LakituMovement.hpp>
#include <rvl/mtx/mtx.h>

using namespace Lakitu;

extern void VEC3_fromQuaternionRotated(EGG::Vector3f& out, const EGG::Quatf& q,
                                       const EGG::Vector3f& v);

extern "C" {
extern const EGG::Vector3f lbl_802A4148;
extern u32* lbl_1_rodata_16FAC;
EGG::Vector3f VEC3_fromCross(const EGG::Vector3f&, const EGG::Vector3f&);

EGG::Vector3f lbl_1_bss_51EC(30.0f, 0.0f, 60.0f);
EGG::Vector3f lbl_1_bss_5204(0.0f, 100.0f, 0.0f);
EGG::Vector3f lbl_1_bss_521C(0.0f, 40.0f, 0.0f);
}

inline EGG::Vector3f::~Vector3f() {}

namespace {
struct VectorStorage {
  u32 words[3];
};
inline void copyVector(EGG::Vector3f* output, const EGG::Vector3f* input) {
  *(VectorStorage*)output = *(const VectorStorage*)input;
}
inline void copy(EGG::Vector3f& v, const EGG::Vector3f& a) {
  v.x = a.x;
  v.y = a.y;
  v.z = a.z;
}
inline f32 magnitude(f32 x) { return __fabsf(x); }
inline f32 radiansToIndex(f32 angle) { return 40.743664f * angle; }
inline f32 unit(f32 value) {
  if (value > 1.0f) value = 1.0f;
  else if (value < 0.0f) value = 0.0f;
  return value;
}
inline void multiply(EGG::Vector3f& v, f32 s) {
  v.x *= s;
  v.y *= s;
  v.z *= s;
}
inline void add(EGG::Vector3f& v, const EGG::Vector3f& w) {
  v.x += w.x;
  v.y += w.y;
  v.z += w.z;
}
inline void translate(EGG::Matrix34f& matrix, const EGG::Vector3f& v) {
  matrix.mtx[0][3] = v.x;
  matrix.mtx[1][3] = v.y;
  matrix.mtx[2][3] = v.z;
}
inline bool isZero(const EGG::Vector3f& dir) {
  return dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y) <= 1.1920929e-7f;
}
inline f32 lengthOf(const EGG::Vector3f& v) {
  return EGG::Math<f32>::sqrt(v.z * v.z + (v.x * v.x + v.y * v.y));
}
inline ParamsSubSub* newCurve(int capacity) {
  ParamsSubSub* curve = static_cast<ParamsSubSub*>(operator new(sizeof(ParamsSubSub)));
  if (curve) curve = __ct__8KeyTrackFUl(curve, capacity);
  return curve;
}
inline void setDirection(Movement* self, EGG::Vector3f& dir, bool snap) {
  if (isZero(dir)) dir.set(0.0f, 0.0f, 1.0f);
  if (snap) copy(self->currForward, dir);
  copy(self->targetForward, dir);
}
inline EGG::Vector3f lerpVec(const EGG::Vector3f& a, const EGG::Vector3f& b, f32 t) {
  EGG::Vector3f out;
  AI_calcLinearTransfo(&out, &a, &b, t);
  return out;
}
inline void extendBounds(EGG::Vector3f& min, EGG::Vector3f& max, const EGG::Vector3f& push) {
  nw4r::math::VEC3Minimize(&min, &min, &push);
  nw4r::math::VEC3Maximize(&max, &max, &push);
}
} // namespace

extern "C" {
f32 lbl_1_data_168F8 = 1.5f;
f32 unk168FC = 0.1f, unk16900 = 20.0f, unk16904 = 0.02f;
f32 unk16908 = 80.0f, unk1690C = 30.0f, phaseStepX = 0.04f, phaseStepY = 0.08f;
f32 lbl_1_data_16918 = 0.08f, nearTurnRate = 0.03f, nearDistance = 250.0f;
f32 unk16924 = 100.0f, unk16928 = 200.0f, unk1692C = 0.5f, unk16930 = 0.75f;
f32 unk16934 = 25.0f, unk16938 = 8.0f, unk1693C = 0.4f, unk16940 = 0.8f;
f32 unk16944 = 200.0f, unk16948 = 300.0f, lbl_1_data_1694C = 130.0f;
f32 lbl_1_data_16950 = 100.0f, unk16954 = 5.0f, unk16958 = 0.2f, unk1695C = 0.1f;
s16 unk16960 = 120, unk16962 = 10;
f32 lbl_1_data_16964 = 0.2f, initialValue = 0.8f, targetValue = 1.0f;
f32 durationA = 10.0f, durationB = 20.0f, durationC = 10.0f, finalValue = 1.0f, finalDuration = 20.0f;
s16 curveMode = 1;

void LakituMovement_updateRotation(Movement*, EGG::Matrix34f*) __attribute__((never_inline));
EGG::Vector3f fn_1_20FDFC(Movement*, EGG::Matrix34f*) __attribute__((never_inline));
void fn_1_20F8CC(Movement*, const EGG::Vector3f&, EGG::Vector3f*, EGG::Vector3f*, f32);
void LakituMovement_updateExtMtx(Movement*, EGG::Matrix34f*);
void LakituMovement_updateScale(ParamsSub*, EGG::Matrix34f*);
void fn_1_20F678(Movement*, bool, const EGG::Vector3f*, const EGG::Vector3f*);
bool fn_1_20F894(Movement*, int);
bool fn_1_20F8A8(Movement*, int);

Movement* LakituMovement_construct(Movement* self, Kart::KartObjectProxy* kart) {
  self->kartPlayer = kart;
  self->sub = nullptr;
  ParamsSub* params = static_cast<ParamsSub*>(operator new(sizeof(ParamsSub)));
  if (params) {
    params->unk_0C = 0.0f;
    params->unk_10 = 0.0f;
    params->unk_14 = 0.0f;
    params->unk_1C = false;
    params->sub[0] = newCurve(2);
    params->sub[1] = newCurve(3);
    params->sub[2] = newCurve(3);
  }
  self->sub = params;
  return self;
}

Movement* fn_1_20E6CC(Movement* self, int freeMemory) {
  if (self) {
    ParamsSub* params = self->sub;
    if (params) {
      delete params->sub[0];
      params->sub[0] = nullptr;
      delete params->sub[1];
      params->sub[1] = nullptr;
      delete params->sub[2];
      params->sub[2] = nullptr;
      operator delete(params);
    }
    self->sub = nullptr;
    if (freeMemory > 0) operator delete(self);
  }
  return self;
}

void LakituMovement_reset(Movement* self) {
  for (int i = 0; i < 3; ++i) self->matrix[i].makeIdentity();
  self->transfoMtx.makeIdentity();
  self->xOscillation = 0.0f;
  self->yOscillation = 0.0f;
  self->isOscillating = true;
  self->position.setZero();
  self->translation.setZero();
  copy(self->kartPosition, self->kartPlayer->getPos());
  self->vel.setZero();
  self->riseVel.setZero();
  self->smoothedVel.setZero();
  self->basePosition.setZero();
  self->currForward.set(0.0f, 0.0f, 1.0f);
  self->targetForward.set(0.0f, 0.0f, 1.0f);
  self->isAwayOrDescending = false;
  self->velInterpRate = 1.0f;
  self->forwardInterpRate = lbl_1_data_16918;
  self->unk_148 = true;
  self->unk_14C = 0.0f;
  self->isRising = false;
  self->unk_151 = false;
  self->unk_154 = 0;
  self->unk_158 = 0;
  self->unk_15C = 1.0f;
  self->unk_160 = 1.0f;
  ParamsSub* params = self->sub;
  if (params) params->reset();
}

void fn_1_20E910(Movement* self) {
  ParamsSub* p = self->sub;
  if (!p) return;
  p->reset();
  p->sub[0]->lastUpdatedSubSubSub = 0;
  fn_1_23BC94(p->sub[0], finalValue);
  fn_1_23BD00(p->sub[0], finalValue, finalDuration, 0);
  p->extend(finalDuration);
  p->sub[1]->lastUpdatedSubSubSub = 0;
  fn_1_23BC94(p->sub[1], 0.0f);
  fn_1_23BD00(p->sub[1], 0.0f, finalDuration, 0);
  p->extend(finalDuration);
  p->sub[2]->lastUpdatedSubSubSub = 0;
  fn_1_23BC94(p->sub[2], 0.0f);
  fn_1_23BD00(p->sub[2], 1.0f, finalDuration, curveMode);
  p->extend(finalDuration);
  p->unk_1C = true;
  p->unk_10 = 1.0f;
}

void fn_1_20EA6C(Movement* self) {
  ParamsSub* p = self->sub;
  if (!p) return;
  p->reset();
  p->sub[0]->lastUpdatedSubSubSub = 0;
  fn_1_23BC94(p->sub[0], 0.0f);
  fn_1_23BD00(p->sub[0], initialValue, durationA, 0);
  p->extend(durationA);
  p->sub[1]->lastUpdatedSubSubSub = 0;
  fn_1_23BC94(p->sub[1], 0.0f);
  fn_1_23BD00(p->sub[1], 1.0f, durationB, 0);
  fn_1_23BD00(p->sub[1], 0.0f, durationC, 0);
  p->extend(durationA);
  p->sub[2]->lastUpdatedSubSubSub = 0;
  fn_1_23BC94(p->sub[2], 1.0f);
  fn_1_23BD00(p->sub[2], 1.0f, durationB, 0);
  fn_1_23BD00(p->sub[2], 0.0f, durationC, curveMode);
  p->extend(durationB + durationC);
  p->unk_1C = false;
  p->unk_10 = targetValue;
}

void fn_1_20EBF4(Movement* self, const EGG::Vector3f* target, bool snap) {
  copy(self->position, *target);
  if (snap) copy(self->translation, self->position);
}

void LakituMovement_setBasePosition(Movement* self, const EGG::Vector3f* position) {
  copy(self->basePosition, *position);
}

void fn_1_20EC40(Movement* self, const EGG::Vector3f* position, f32 t) {
  EGG::Vector3f result;
  AI_calcLinearTransfo(&result, &self->position, position, t);
  copy(self->basePosition, result);
}

void AI_calcLinearTransfo(EGG::Vector3f* output, const EGG::Vector3f* start, const EGG::Vector3f* end, f32 t) {
  EGG::Vector3f diff = VEC3_sub(*end, *start);
  EGG::Vector3f scaled = Vec3_scale(diff, t);
  EGG::Vector3f result = Vec3_add(*start, scaled);
  copyVector(output, &result);
}

void fn_1_20ED18(Movement* self, bool snap) {
  EGG::Vector3f position = self->kartPlayer->getPos();
  EGG::Vector3f dir = VEC3_sub(position, self->position);
  dir.y = 0.0f;
  f32 distance = dir.normalise();
  setDirection(self, dir, snap);
  if (distance < nearDistance) self->forwardInterpRate = nearTurnRate;
  else self->forwardInterpRate = lbl_1_data_16918;
}

void fn_1_20EE50(Movement* self, bool snap) {
  EGG::Vector3f dir;
  VEC3_fromQuaternionRotated(dir, self->kartPlayer->kartDynamics()->mainRot, lbl_802A4148);
  dir.y = 0.0f;
  dir.x *= -1.0f;
  dir.y *= -1.0f;
  dir.z *= -1.0f;
  dir.normalise2();
  setDirection(self, dir, snap);
}

void fn_1_20EF68(Movement* self, bool snap) {
  EGG::Vector3f dir = self->vel;
  dir.normalise2();
  setDirection(self, dir, snap);
}

void LakituMovement_update(Movement* self) {
  EGG::Matrix34f result;
  EGG::Vector3f position = self->kartPlayer->getPos();
  f32 t = unit((__fabsf(self->basePosition.y - self->position.y) - unk16944) / (unk16948 - unk16944));
  f32 baseFollow = unk1693C + t * (unk16940 - unk1693C);
  f32 follow = baseFollow + self->unk_14C;
  follow = unit(follow);
  EGG::Vector3f delta = VEC3_sub(position, self->kartPosition);
  delta.y = follow * (position.y - self->kartPosition.y);
  EGG::Vector3f difference = VEC3_sub(VEC3_sub(self->basePosition, delta), self->position);
  EGG::Vector3f step;
  copyVector(&step, &difference);
  f32 distance = step.normalise();
  multiply(step, distance > unk16928 ? unk16930 : unk1692C);
  f32 limit;
  if (self->isAwayOrDescending) {
    self->velInterpRate += unk16904;
    if (self->velInterpRate > 1.0f) self->velInterpRate = 1.0f;
    copy(self->vel, lerpVec(step, difference, self->velInterpRate));
    limit = unk16934;
  } else {
    self->velInterpRate = 0.0f;
    if (distance > unk16924) add(self->vel, step);
    else {
      if (self->vel.x * step.x < 0) self->vel.x += step.x;
      if (self->vel.y * step.y < 0) self->vel.y += step.y;
      if (self->vel.z * step.z < 0) self->vel.z += step.z;
    }
    limit = unk16938;
  }
  f32 speed = self->vel.normalise();
  if (self->unk_148 && speed > limit) speed = limit;
  multiply(self->vel, speed);
  if (!self->isRising && !self->unk_151) add(self->position, delta);

  EGG::Vector3f oscillation;
  oscillation.set(0.0f, 0.0f, 0.0f);
  if (!self->unk_151) {
    LakituMovement_updateRotation(self, &self->matrix[1]);
    copy(oscillation, fn_1_20FDFC(self, &self->matrix[1]));
  }
  if (self->unk_148) {
    EGG::Vector3f offset;
    copyVector(&offset, &lbl_1_bss_51EC);
    PSMTXMultVec(self->matrix[1].mtx, offset, offset);
    fn_1_20F8CC(self, Vec3_add(Vec3_add(Vec3_add(self->position, self->vel), oscillation), offset), &self->translation, &self->vel, 1.0f);
  }
  if (self->unk_151) {
    oscillation.setZero();
    self->vel.setZero();
    self->smoothedVel.setZero();
  } else if (self->isRising) {
    EGG::Vector3f horizontal;
    horizontal.set(delta.x, 0.0f, delta.z);
    add(self->position, self->riseVel);
    add(self->position, horizontal);
    self->isRising = false;
  } else {
    add(self->position, self->vel);
  }

  EGG::Vector3f world = Vec3_add(self->position, oscillation);
  LakituMovement_updateExtMtx(self, &self->matrix[0]);
  if (self->sub) LakituMovement_updateScale(self->sub, &self->matrix[2]);
  translate(self->matrix[1], lbl_1_bss_521C);
  translate(self->matrix[0], world);
  result.makeIdentity();
  int i = 0;
  EGG::Matrix34f* m = self->matrix;
  do {
    PSMTXConcat(result.mtx, m->mtx, result.mtx);
    ++i;
    ++m;
  } while (i < 3);
  for (int k = 0; k < 12; ++k) self->transfoMtx.arr[k] = result.arr[k];
  self->translation.set(self->transfoMtx.mtx[0][3], self->transfoMtx.mtx[1][3], self->transfoMtx.mtx[2][3]);
  copy(self->kartPosition, position);
}

void fn_1_20F678(Movement* self, bool hit, const EGG::Vector3f* point, const EGG::Vector3f* normal) {
  switch (self->unk_154) {
  case 0:
    self->unk_15C = 1.0f;
    self->unk_160 = 1.0f;
    if (hit) {
      EGG::Vector3f dir = *normal;
      EGG::Vector3f pos = *point;
      EGG::Vector3f adjustment = Vec3_scale(dir, lbl_1_data_1694C - dir.normalise());
      pos.x -= adjustment.x;
      pos.y -= adjustment.y;
      pos.z -= adjustment.z;
      self->position.set(self->translation.x, pos.y + unk16954, self->translation.z);
      self->unk_151 = true;
      self->unk_158 = 0;
      ++self->unk_154;
    }
    break;
  case 1:
    self->unk_160 -= unk16958;
    if (self->unk_160 < 0.1f) self->unk_160 = 0.1f;
    self->unk_15C += unk16958;
    if (self->unk_15C > 2.0f) self->unk_15C = 2.0f;
    if (++self->unk_158 > unk16960) {
      self->xOscillation = 1.5707964f;
      self->yOscillation = 0.0f;
      self->unk_151 = false;
      self->unk_158 = 0;
      ++self->unk_154;
    }
    break;
  case 2:
    self->unk_160 += unk1695C;
    if (self->unk_160 > 1.0f) self->unk_160 = 1.0f;
    self->unk_15C -= unk1695C;
    if (self->unk_15C < 1.0f) self->unk_15C = 1.0f;
    if (++self->unk_158 > unk16962) {
      self->unk_15C = 1.0f;
      self->unk_160 = 1.0f;
      self->unk_154 = 0;
    }
    break;
  }
}

bool fn_1_20F894(Movement*, int type) {
  bool result = true;
  if (type == 0x148) result = false;
  return result;
}

bool fn_1_20F8A8(Movement*, int type) {
  bool result = false;
  if (type == 0xcf || type == 0xdb || type == 0x19d) result = true;
  return result;
}

void fn_1_20F8CC(Movement* self, const EGG::Vector3f& position, EGG::Vector3f* previous, EGG::Vector3f* velocity, f32 weight) {
  f32 radius = lbl_1_data_1694C;
  Field::ColInfoPartial collision;
  collision.bboxLow.set(0.0f, 0.0f, 0.0f);
  collision.bboxHigh.set(0.0f, 0.0f, 0.0f);
  EGG::Vector3f min, max, push, normal, direction;
  min.set(0.0f, 0.0f, 0.0f);
  max.set(0.0f, 0.0f, 0.0f);
  push.set(0.0f, 0.0f, 0.0f);
  normal.set(0.0f, 0.0f, 0.0f);
  direction.set(0.0f, 0.0f, 0.0f);

  bool hit = false;
  if (Field::CourseModel::spInstance->checkSpherePartial(
          position, *previous, 0x64ebffff, &collision, lbl_1_rodata_16FAC, radius, 0)) {
    copy(push, collision.tangentOff);
    copy(normal, push);
    normal.normalise();
    EGG::Vector3f scaled = Vec3_scale(push, weight);
    extendBounds(min, max, scaled);
  }
  f32 objectRadius = lbl_1_data_1694C;
  BoxColManager::spInstance->initIterators(position, objectRadius, 12);
  int count = MapObjManager::spInstance->checkSphereCollision(position, lbl_1_data_1694C);
  for (int i = 0; i < count; ++i) {
    EGG::Vector3f* offset;
    Object* object = MapObjManager::spInstance->_40[i];
    if ((s32)object->mType == 1 || !fn_1_20F894(self, object->getId())) continue;
    offset = &MapObjManager::spInstance->mCollisionSpeeds[i];
    copy(direction, *offset);
    direction.normalise2();
    if (magnitude(normal.y) > 0.9f && magnitude(direction.y) > 0.7f && normal.y * direction.y < 0.0f &&
        fn_1_20F8A8(self, object->getId())) hit = true;
    extendBounds(min, max, *offset);
  }
  EGG::Vector3f diff = VEC3_sub(position, self->kartPlayer->getPos());
  f32 length = diff.normalise();
  f32 clearance = lbl_1_data_16950 + lbl_1_data_1694C;
  if (length < clearance) {
    multiply(diff, clearance - length);
    extendBounds(min, max, diff);
  }
  EGG::Vector3f correction = Vec3_add(min, max);
  add(*velocity, correction);
  fn_1_20F678(self, hit, &position, &push);
}

void LakituMovement_updateRotation(Movement* self, EGG::Matrix34f* matrix) {
  EGG::Vector3f forward, up, right;
  EGG::Vector3f result;
  AI_calcLinearTransfo(&result, &self->currForward, &self->targetForward, self->forwardInterpRate);
  copy(self->currForward, result);
  self->currForward.normalise2();
  up.set(0.0f, 1.0f, 0.0f);
  copy(forward, self->currForward);
  if (isZero(forward)) forward.set(0.0f, 0.0f, 1.0f);
  copy(right, VEC3_fromCross(up, forward));
  right.normalise2();
  copy(forward, VEC3_fromCross(right, up));
  forward.normalise2();
  matrix->makeIdentity();
  matrix->mtx[0][0] = right.x;
  matrix->mtx[1][0] = right.y;
  matrix->mtx[2][0] = right.z;
  matrix->mtx[0][1] = up.x;
  matrix->mtx[1][1] = up.y;
  matrix->mtx[2][1] = up.z;
  matrix->mtx[0][2] = forward.x;
  matrix->mtx[1][2] = forward.y;
  matrix->mtx[2][2] = forward.z;
}

EGG::Vector3f fn_1_20FDFC(Movement* self, EGG::Matrix34f* matrix) {
  self->xOscillation += phaseStepX;
  self->yOscillation += phaseStepY;
  if (self->xOscillation > 6.2831855f) self->xOscillation -= 6.2831855f;
  if (self->yOscillation > 6.2831855f) self->yOscillation -= 6.2831855f;
  f32 x = unk16908 * nw4r::math::CosFIdx(radiansToIndex(self->xOscillation));
  f32 angle = self->yOscillation;
  f32 y = unk1690C * nw4r::math::SinFIdx(40.743664f * angle);
  EGG::Vector3f v;
  v.set(0.0f, 0.0f, 0.0f);
  if (self->isOscillating) v.set(x, y, 0.0f);
  PSMTXMultVec(matrix->mtx, v, v);
  return v;
}

void LakituMovement_updateExtMtx(Movement* self, EGG::Matrix34f* matrix) {
  copy(self->smoothedVel, lerpVec(self->smoothedVel, self->vel, unk168FC));
  f32 speed = self->smoothedVel.normalise();
  if (speed > unk16900) speed = unk16900;
  multiply(self->smoothedVel, speed);
  EGG::Vector3f scaled = Vec3_scale(self->smoothedVel, lbl_1_data_168F8);
  EGG::Vector3f up = VEC3_sub(lbl_1_bss_5204, scaled);
  f32 ratio = lengthOf(up) / lengthOf(lbl_1_bss_5204);
  up.normalise2();
  multiply(up, ratio);
  if (isZero(up)) up.set(0.0f, 1.0f, 0.0f);
  up.y *= self->unk_160;
  EGG::Vector3f right, forward;
  right.set(self->unk_15C, 0.0f, 0.0f);
  forward.set(0.0f, 0.0f, self->unk_15C);
  matrix->makeIdentity();
  matrix->mtx[0][0] = right.x;
  matrix->mtx[1][0] = right.y;
  matrix->mtx[2][0] = right.z;
  matrix->mtx[0][1] = up.x;
  matrix->mtx[1][1] = up.y;
  matrix->mtx[2][1] = up.z;
  matrix->mtx[0][2] = forward.x;
  matrix->mtx[1][2] = forward.y;
  matrix->mtx[2][2] = forward.z;
}

void fn_1_210138(Movement* self, EGG::Matrix34f* m) {
  if (self->sub) LakituMovement_updateScale(self->sub, m);
}

void fn_1_21014C(Movement* self) {
  EGG::Matrix34f result;
  result.makeIdentity();
  for (int i = 0; i < 3; ++i) PSMTXConcat(result.mtx, self->matrix[i].mtx, result.mtx);
  self->transfoMtx.copyFrom(result);
}

ParamsSub* fn_1_210214(ParamsSub* p) {
  p->unk_0C = 0.0f;
  p->unk_10 = 0.0f;
  p->unk_14 = 0.0f;
  p->unk_1C = false;
  p->sub[0] = newCurve(2);
  p->sub[1] = newCurve(3);
  p->sub[2] = newCurve(3);
  return p;
}

ParamsSub* fn_1_2102B0(ParamsSub* p, int freeMemory) {
  if (p) {
    delete p->sub[0];
    p->sub[0] = nullptr;
    delete p->sub[1];
    p->sub[1] = nullptr;
    delete p->sub[2];
    p->sub[2] = nullptr;
    if (freeMemory > 0) operator delete(p);
  }
  return p;
}

void fn_1_210378(ParamsSub* p) { p->reset(); }

void fn_1_210398(ParamsSub* p) {
  p->reset();
  p->sub[0]->lastUpdatedSubSubSub = 0;
  fn_1_23BC94(p->sub[0], finalValue);
  fn_1_23BD00(p->sub[0], finalValue, finalDuration, 0);
  p->extend(finalDuration);
  p->sub[1]->lastUpdatedSubSubSub = 0;
  fn_1_23BC94(p->sub[1], 0.0f);
  fn_1_23BD00(p->sub[1], 0.0f, finalDuration, 0);
  p->extend(finalDuration);
  p->sub[2]->lastUpdatedSubSubSub = 0;
  fn_1_23BC94(p->sub[2], 0.0f);
  fn_1_23BD00(p->sub[2], 1.0f, finalDuration, curveMode);
  p->extend(finalDuration);
  p->unk_1C = true;
  p->unk_10 = 1.0f;
}

void fn_1_2104EC(ParamsSub* p) {
  p->reset();
  p->sub[0]->lastUpdatedSubSubSub = 0;
  fn_1_23BC94(p->sub[0], 0.0f);
  fn_1_23BD00(p->sub[0], initialValue, durationA, 0);
  p->extend(durationA);
  p->sub[1]->lastUpdatedSubSubSub = 0;
  fn_1_23BC94(p->sub[1], 0.0f);
  fn_1_23BD00(p->sub[1], 1.0f, durationB, 0);
  fn_1_23BD00(p->sub[1], 0.0f, durationC, 0);
  p->extend(durationA);
  p->sub[2]->lastUpdatedSubSubSub = 0;
  fn_1_23BC94(p->sub[2], 1.0f);
  fn_1_23BD00(p->sub[2], 1.0f, durationB, 0);
  fn_1_23BD00(p->sub[2], 0.0f, durationC, curveMode);
  p->extend(durationB + durationC);
  p->unk_1C = false;
  p->unk_10 = targetValue;
}

void LakituMovement_updateScale(ParamsSub* p, EGG::Matrix34f* m) {
  if (p->unk_10 == 0.0f) {
    if (p->unk_1C) m->makeIdentity();
    else m->makeZero();
    return;
  }
  f32 step = fn_1_23BE2C(p->sub[0], p->unk_0C);
  f32 amplitude = fn_1_23BE2C(p->sub[1], p->unk_0C);
  f32 radius = fn_1_23BE2C(p->sub[2], p->unk_0C);
  amplitude = lbl_1_data_16964 * amplitude;
  EGG::Vector3f up, scale;
  up.set(0.0f, 1.0f, 0.0f);
  f32 angle = p->unk_18;
  up.x = amplitude * nw4r::math::CosFIdx(40.743664f * angle);
  up.y = 1.0f;
  up.z = amplitude * nw4r::math::SinFIdx(radiansToIndex(p->unk_18));
  p->unk_18 += step;
  if (p->unk_18 > 6.2831855f) p->unk_18 -= 6.2831855f;
  scale.set(radius, 1.0f, radius);
  m->makeS(scale);
  m->mtx[0][1] = up.x;
  m->mtx[1][1] = up.y;
  m->mtx[2][1] = up.z;
  p->unk_0C += p->unk_10;
  if (p->unk_10 > 0.0f) {
    if (p->unk_0C > p->unk_14) p->unk_10 = 0.0f;
  } else if (p->unk_10 < 0.0f && p->unk_0C < 0.0f) p->unk_10 = 0.0f;
}

void fn_1_210858(ParamsSub* p) {
  p->sub[0]->lastUpdatedSubSubSub = 0;
  fn_1_23BC94(p->sub[0], finalValue);
  fn_1_23BD00(p->sub[0], finalValue, finalDuration, 0);
  p->extend(finalDuration);
  p->sub[1]->lastUpdatedSubSubSub = 0;
  fn_1_23BC94(p->sub[1], 0.0f);
  fn_1_23BD00(p->sub[1], 0.0f, finalDuration, 0);
  p->extend(finalDuration);
  p->sub[2]->lastUpdatedSubSubSub = 0;
  fn_1_23BC94(p->sub[2], 0.0f);
  fn_1_23BD00(p->sub[2], 1.0f, finalDuration, curveMode);
  p->extend(finalDuration);
}

void fn_1_21097C(ParamsSub* p) {
  p->sub[0]->lastUpdatedSubSubSub = 0;
  fn_1_23BC94(p->sub[0], 0.0f);
  fn_1_23BD00(p->sub[0], initialValue, durationA, 0);
  p->extend(durationA);
  p->sub[1]->lastUpdatedSubSubSub = 0;
  fn_1_23BC94(p->sub[1], 0.0f);
  fn_1_23BD00(p->sub[1], 1.0f, durationB, 0);
  fn_1_23BD00(p->sub[1], 0.0f, durationC, 0);
  p->extend(durationA);
  p->sub[2]->lastUpdatedSubSubSub = 0;
  fn_1_23BC94(p->sub[2], 1.0f);
  fn_1_23BD00(p->sub[2], 1.0f, durationB, 0);
  fn_1_23BD00(p->sub[2], 0.0f, durationC, curveMode);
  p->extend(durationB + durationC);
}
}
