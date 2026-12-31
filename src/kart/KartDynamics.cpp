// Portions adapted from Kinoko (MIT License):
// https://github.com/vabold/Kinoko

#include "KartDynamics.hpp"
#include "RKGeom.hpp"

#include <float.h>
#include <math.h>

extern "C" EGG::Vector3f RKSystem_ey; // 0x802a4130
extern "C" const EGG::Vector3f lbl_802A4148;
extern void VEC3_fromQuaternionRotated(EGG::Vector3f& out, const EGG::Quatf& q,
                                       const EGG::Vector3f& v);

namespace Kart {

// Empty, so the destructors of the derived classes contain no call to it
inline KartDynamics::~KartDynamics() {}

extern f32 sDefaultMaxSpeed;

struct QuatCopy {
  EGG::Vector3f v;
  f32 w;
};

static inline bool isSmallScalar(f32 x) {
  return x <= FLT_EPSILON;
}

static inline void clamp(float& x, float min, float max) {
  if (min > x) {
    x = min;
  } else if (max < x) {
    x = max;
  }
}

static inline EGG::Vector3f crossZYX(const EGG::Vector3f& a,
                                     const EGG::Vector3f& b) {
  f32 x;
  f32 y;
  f32 z;
  z = a.x * b.y - a.y * b.x;
  y = a.z * b.x - a.x * b.z;
  x = a.y * b.z - a.z * b.y;
  return EGG::Vector3f(x, y, z);
}

static inline void multMtx33(EGG::Vector3f& out, const EGG::Matrix34f& M,
                             const EGG::Vector3f& v) {
  f32 outZ = (M.mtx[2][0] * v.x) + (M.mtx[2][1] * v.y) + (M.mtx[2][2] * v.z);
  f32 outY = (M.mtx[1][0] * v.x) + (M.mtx[1][1] * v.y) + (M.mtx[1][2] * v.z);
  f32 outX = (M.mtx[0][0] * v.x) + (M.mtx[0][1] * v.y) + (M.mtx[0][2] * v.z);
  out.z = outZ;
  out.y = outY;
  out.x = outX;
}

static inline void multMtx33Set(EGG::Vector3f& out, const EGG::Matrix34f& M,
                                const EGG::Vector3f& v) {
  f32 x, y, z;
  z = (M.mtx[2][0] * v.x) + (M.mtx[2][1] * v.y) + (M.mtx[2][2] * v.z);
  y = (M.mtx[1][0] * v.x) + (M.mtx[1][1] * v.y) + (M.mtx[1][2] * v.z);
  x = (M.mtx[0][0] * v.x) + (M.mtx[0][1] * v.y) + (M.mtx[0][2] * v.z);
  out.set(x, y, z);
}

static inline void addVec3(EGG::Vector3f& out, const EGG::Vector3f& a,
                           const EGG::Vector3f& b) {
  out.x = a.x + b.x;
  out.y = a.y + b.y;
  out.z = a.z + b.z;
}

static inline EGG::Vector3f mult33CtorZYX(const EGG::Matrix34f& M,
                                          const EGG::Vector3f& v) {
  f32 z = (M.mtx[2][0] * v.x) + (M.mtx[2][1] * v.y) + (M.mtx[2][2] * v.z);
  f32 y = (M.mtx[1][0] * v.x) + (M.mtx[1][1] * v.y) + (M.mtx[1][2] * v.z);
  f32 x = (M.mtx[0][0] * v.x) + (M.mtx[0][1] * v.y) + (M.mtx[0][2] * v.z);
  return EGG::Vector3f(x, y, z);
}

static inline void addScaled4(EGG::Vector3f& out, const EGG::Vector3f& a, f32 s,
                              const EGG::Vector3f& b) {
  out.x = a.x + s * b.x;
  out.y = a.y + s * b.y;
  out.z = a.z + s * b.z;
}

static inline EGG::Vector3f rotateQuatVec(const EGG::Quatf& q,
                                          const EGG::Vector3f& v) {
  EGG::Vector3f out;
  VEC3_fromQuaternionRotated(out, q, v);
  return out;
}

KartDynamicsKart::KartDynamicsKart() {
  0.0f; // to make 0.0f appear before 1.0f in rodata
  this->angVel0Factor = 1.0f;
  this->inertiaTensor.makeIdentity();
  this->invInertiaTensor.makeIdentity();
  this->setDefault();
}

void KartDynamics::setDefault() {
  this->pos.setZero();
  this->externalVel.setZero();
  this->acceleration.setZero();
  this->externalVelBody.setZero();
  this->_98.setZero();
  this->angVel0.setZero();
  this->movingRoadVel.setZero();
  this->angVel1.setZero();
  this->movingWaterVel.setZero();
  this->speed.setZero();
  this->speedNorm = 0.0f;
  this->angVel2.setZero();
  this->mainRot.setIdentity();
  this->fullRot.setIdentity();
  this->totalForce.setZero();
  this->totalTorque.setZero();
  this->specialRot.setIdentity();
  this->extraRot.setIdentity();
  this->gravity = -1.0f;
  this->internalVel.setZero();

  this->up.setUp();
  this->_forceUpright = true;
  this->noGravity = false;
  this->isHit = false;
  this->force0xVelY = false;
  this->inBullet = false;
  this->stabilizationFactor = 0.1f;
  this->upInterpolated = RKSystem_ey;
  this->speedFix = 0.0f;
  this->_18c.setZero();
  this->_198.setZero();
  this->angVel0YFactor = 0.0f;
  this->scale.x = 1.0f;
  this->scale.y = 1.0f;
  this->scale.z = 1.0f;
}

void KartDynamics::reset() {
  this->externalVel.setZero();
  this->acceleration.setZero();
  this->externalVelBody.setZero();
  this->_98.setZero();
  this->angVel0.setZero();
  this->movingRoadVel.setZero();
  this->angVel1.setZero();
  this->movingWaterVel.setZero();
  this->angVel2.setZero();
  this->totalForce.setZero();
  this->totalTorque.setZero();
  this->internalVel.setZero();
}

void KartDynamics::init() {
  this->setDefault();
}

void KartDynamics::setBspParams(const EGG::Vector3f& m, const EGG::Vector3f& n,
                                bool skipInertia, float angVel0Factor) {
  this->angVel0Factor = angVel0Factor;
  if (skipInertia) {
    return;
  }
  this->setInertia(m, n);
}

void KartDynamics::setInertia(const EGG::Vector3f& m, const EGG::Vector3f& n) {
  this->inertiaTensor.makeZero();
  float den = 1 / 12.0f;
  float x = (m.y * m.y + m.z * m.z) * den;
  float y = (m.z * m.z + m.x * m.x) * den;
  float z = (m.x * m.x + m.y * m.y) * den;
  this->inertiaTensor(0, 0) = x + (n.y * n.y + n.z * n.z);
  this->inertiaTensor(1, 1) = y + (n.z * n.z + n.x * n.x);
  this->inertiaTensor(2, 2) = z + (n.x * n.x + n.y * n.y);
  this->updateInertiaTensorInverse();
}

void KartDynamics::updateInertiaTensorInverse() {
  this->inertiaTensor.inverseToC(this->invInertiaTensor);
}

extern "C" void fn_1_A4B90(KartDynamics* self) {
  EGG::Vector3f iw;
  multMtx33Set(iw, self->inertiaTensor, self->angVel0);
  EGG::Vector3f wCrossIw = self->angVel0.cross(iw);
  EGG::Vector3f rhs;
  rhs.x = self->totalTorque.x;
  rhs.y = self->totalTorque.y;
  rhs.z = self->totalTorque.z;
  rhs -= wCrossIw;
  self->getAngAcc(self->_98, rhs);
}

void KartDynamics::composeQuat(EGG::Quatf& dst, const EGG::Quatf& q1,
                               const EGG::Vector3f& v) {
  dst.set(
      -(q1.x * v.x + q1.y * v.y + q1.z * v.z),
      q1.w * v.x + q1.y * v.z - q1.z * v.y,
      q1.w * v.y + q1.z * v.x - q1.x * v.z,
      q1.w * v.z + q1.x * v.y - q1.y * v.x);
}

void KartDynamics::calc(float dt, float maxSpeed, int air) {
  if (!this->noGravity) {
    this->totalForce.y += this->gravity;
  }
  this->acceleration = this->totalForce;

  EGG::Vector3f accDt = this->acceleration;
  accDt *= dt;
  this->externalVel += accDt;
  if (this->isHit && this->externalVel.y > 0.0f) {
    this->externalVel.y = 0.0f;
  }
  if (this->force0xVelY) {
    this->externalVel.y = 0.0f;
  }

  this->externalVel *= 0.998f;
  this->angVel0 *= 0.98f;

  EGG::Vector3f kartBack = lbl_802A4148;
  kartBack = rotateQuatVec(this->mainRot, kartBack);

  EGG::Vector3f kartBackHorizontal;
  kartBackHorizontal.x = kartBack.x;
  kartBackHorizontal.z = kartBack.z;
  kartBackHorizontal.y = 0.0f;
  if (!kartBackHorizontal.isSmall()) {
    kartBackHorizontal.normalise();
    EGG::Vector3f speedBack;
    RKGeom::projAndRej(speedBack, this->externalVel, this->externalVel,
                       kartBackHorizontal);
    f32 speedSq = speedBack.squaredLength();
    f32 backNorm =
        isSmallScalar(speedSq) ? 0.0f : EGG::Mathf::sqrt(speedSq);
    this->speedFix = backNorm * kartBack.dot(kartBackHorizontal);
    if (speedBack.dot(kartBackHorizontal) < 0.0f) {
      this->speedFix = -this->speedFix;
    }
  }

  EGG::Vector3f extVelDt = this->externalVel;
  extVelDt *= dt;
  if (air && sDefaultMaxSpeed < this->internalVel.y) {
    this->internalVel.y = sDefaultMaxSpeed;
  }
  this->speed.x = extVelDt.x + this->internalVel.x;
  this->speed.y = extVelDt.y + this->internalVel.y;
  this->speed.z = extVelDt.z + this->internalVel.z;
  this->speed += this->movingRoadVel;
  this->speed += this->movingWaterVel;
  this->speedNorm = this->speed.normalise();
  if (this->scale.z > 1.0f) {
    maxSpeed *= this->scale.z;
  }
  if (maxSpeed < this->speedNorm) {
    this->speedNorm = maxSpeed;
  }
  this->speed *= this->speedNorm;
  this->pos += this->speed;

  EGG::Vector3f t1 = mult33CtorZYX(this->invInertiaTensor, this->totalTorque);
  t1.x *= dt;
  t1.y *= dt;
  t1.z *= dt;
  EGG::Vector3f t2;
  EGG::Vector3f tmp;
  addVec3(tmp, this->totalTorque, t1);
  multMtx33(t2, this->invInertiaTensor, tmp);
  t2.x *= dt;
  t2.y *= dt;
  t2.z *= dt;
  tmp.y = t1.y + t2.y;
  tmp.z = t1.z + t2.z;
  tmp.x = t1.x + t2.x;
  tmp *= 0.5f;
  this->angVel0 += tmp;

  if (this->_forceUpright) {
    this->forceUpright();
  }
  clamp(this->angVel0.x, -0.4f, 0.4f);
  clamp(this->angVel0.y, -0.4f, 0.4f);
  clamp(this->angVel0.z, -0.8f, 0.8f);

  this->angVel0.y *= this->angVel0YFactor;
  EGG::Vector3f angVel;
  angVel.x = this->angVel2.x + this->angVel1.x;
  angVel.y = this->angVel2.y + this->angVel1.y;
  angVel.z = this->angVel2.z + this->angVel1.z;
  addScaled4(angVel, angVel, this->angVel0Factor, this->angVel0);
  if (!angVel.isSmall()) {
    EGG::Quatf drot;
    this->composeQuat(drot, this->mainRot, angVel);
    drot.multScalar(0.5f * dt);
    this->mainRot += drot;

    if (fabsf(this->mainRot.squareNorm()) > FLT_EPSILON) {
      this->mainRot.normalise();
    } else {
      this->mainRot.setIdentity();
    }
  }

  if (this->_forceUpright) {
    this->stabilize();
  }
  if (fabsf(this->mainRot.squareNorm()) > FLT_EPSILON) {
    this->mainRot.normalise();
  } else {
    this->mainRot.setIdentity();
  }

  EGG::Quatf::quatMul(this->fullRot, this->extraRot, this->mainRot);
  EGG::Quatf::quatMul(this->fullRot, this->fullRot, this->specialRot);
  this->fullRot.normalise();
  this->mainRot.rotateVectorInv(this->externalVel, this->externalVelBody);
  this->totalForce.setZero();
  this->totalTorque.setZero();
  this->angVel2.setZero();
}

void KartDynamics::forceUpright() {}

void KartDynamics::stabilize() {
  EGG::Vector3f up = this->up;
  EGG::Vector3f top;
  this->mainRot.rotateVector(RKSystem_ey, top);
  f32 dot = top.dot(up);
  EGG::Quatf curRot;
  *(QuatCopy*)&curRot = *(const QuatCopy*)&this->mainRot;
  if (fabsf(dot) < 0.9999f) {
    EGG::Quatf rot;
    rot.makeVectorRotation(top, up);
    EGG::Quatf target;
    EGG::Quatf::quatMul(target, rot, curRot);
    curRot.slerpTo(target, this->stabilizationFactor, this->mainRot);
  }
}

void KartDynamics::applyWrenchScaled(const EGG::Vector3f& r,
                                     const EGG::Vector3f& F,
                                     float bumpDeviation) {
  EGG::Vector3f localR = r;
  localR.lenSq(); // unused result; it matches, but the original call is a guess
  this->totalForce += F;
  EGG::Vector3f fBody;
  this->fullRot.rotateVectorInv(F, fBody);
  EGG::Vector3f dr = r - this->pos;
  EGG::Vector3f rBody;
  this->fullRot.rotateVectorInv(dr, rBody);
  EGG::Vector3f torque = EGG::Vector3f::cross(rBody, fBody);
  torque.x *= bumpDeviation;
  torque.y *= bumpDeviation;
  torque.z *= bumpDeviation;
  this->addTorque(torque);
}

void KartDynamics::applyTorqueWorld(const EGG::Vector3f& r,
                                    const EGG::Vector3f& F) {
  EGG::Vector3f localR = r;
  localR.lenSq(); // unused result; it matches, but the original call is a guess
  EGG::Vector3f fBodyFrame;
  this->fullRot.rotateVectorInv(F, fBodyFrame);

  EGG::Vector3f dr = r - this->pos;
  EGG::Vector3f drBodyFrame;
  this->fullRot.rotateVectorInv(dr, drBodyFrame);

  EGG::Vector3f torque = EGG::Vector3f::cross(drBodyFrame, fBodyFrame);
  torque.y = 0.0f;
  this->totalTorque += torque;
}

void KartDynamics::addTorque(const EGG::Vector3f& t) {
  totalTorque += t;
}

extern "C" void fn_1_A5BC4(KartDynamics* self, const EGG::Vector3f& r,
                           const EGG::Vector3f& F) {
  self->movingRoadVel += F;
  EGG::Matrix34f worldInvI;
  EGG::Matrix34f rotMat;
  rotMat.fromQuat(self->fullRot);
  EGG::Matrix34f rotMatT;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      rotMatT.mtx[i][j] = rotMat.mtx[j][i];
    }
  }
  EGG::Matrix34f tmp;
  rotMat.multiplyTo(self->invInertiaTensor, tmp);
  tmp.multiplyTo(rotMatT, worldInvI);
  EGG::Vector3f torque = crossZYX(r, F);
  EGG::Vector3f worldAngVel;
  multMtx33(worldAngVel, worldInvI, torque);
  EGG::Vector3f bodyAngVel;
  self->fullRot.rotateVectorInv(worldAngVel, bodyAngVel);
  self->angVel1 += bodyAngVel;
}

void KartDynamics::applySuspensionWrench(const EGG::Vector3f& p,
                                         const EGG::Vector3f& Flinear,
                                         const EGG::Vector3f& Frot,
                                         bool ignoreX) {
  EGG::Vector3f localP = p;
  localP.lenSq(); // unused result; it matches, but the original call is a guess
  this->totalForce.y += Flinear.y;
  EGG::Vector3f fBody;
  this->fullRot.rotateVectorInv(Frot, fBody);
  EGG::Vector3f r = p - this->pos;
  EGG::Vector3f rBody;
  this->fullRot.rotateVectorInv(r, rBody);
  EGG::Vector3f torque = EGG::Vector3f::cross(rBody, fBody);
  if (ignoreX) {
    torque.x = 0.0f;
  }
  torque.y = 0.0f;
  this->addTorque(torque);
}

void KartDynamics::applyWrench(const EGG::Vector3f& r,
                               const EGG::Vector3f& F) {
  EGG::Vector3f fWorldFrame;
  this->fullRot.rotateVector(F, fWorldFrame);
  this->addForce(fWorldFrame);
  this->addTorque(EGG::Vector3f::cross(r, F));
}

void KartDynamics::addForce(const EGG::Vector3f& f) {
  totalForce += f;
}

void KartDynamics::getAngAcc(EGG::Vector3f& out, const EGG::Vector3f& v) {
  multMtx33(out, this->invInertiaTensor, v);
}

// wants 0.0f rodata defined
// most likely inline
void KartDynamicsBike::forceUpright() {
  this->angVel0.z = 0.0;
}

void KartDynamicsBike::stabilize() {
  if (this->inBullet) {
    KartDynamics::stabilize();
    return;
  }
  EGG::Vector3f forward = lbl_802A4148;
  this->mainRot.rotateVector(forward, forward);
  f32 cx, cz, cy;
  cz = this->up.x * forward.y - this->up.y * forward.x;
  cy = this->up.z * forward.x - this->up.x * forward.z;
  cx = this->up.y * forward.z - this->up.z * forward.y;
  EGG::Vector3f projForward(
      cy * this->up.z - cz * this->up.y,
      cz * this->up.x - cx * this->up.z,
      cx * this->up.y - cy * this->up.x);
  projForward.normalise();
  EGG::Vector3f side = crossZYX(this->upInterpolated, projForward);
  EGG::Vector3f targetUp = crossZYX(projForward, side);
  targetUp.normalise();
  EGG::Vector3f top;
  this->mainRot.rotateVector(RKSystem_ey, top);
  f32 dot = top.dot(targetUp);
  EGG::Quatf curRot;
  *(QuatCopy*)&curRot = *(const QuatCopy*)&this->mainRot;
  if (fabsf(dot) < 0.9999f) {
    EGG::Quatf rot;
    rot.makeVectorRotation(top, targetUp);
    EGG::Quatf target;
    EGG::Quatf::quatMul(target, rot, curRot);
    curRot.slerpTo(target, this->stabilizationFactor, this->mainRot);
  }
}

KartDynamicsBike::~KartDynamicsBike() {}

} // namespace Kart
