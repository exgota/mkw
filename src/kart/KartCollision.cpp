// Portions adapted from Kinoko (MIT License):
// https://github.com/vabold/Kinoko

#define NW4R_MATH_BROADWAY

#include "KartCollide.hpp"
#include "RKGeom.hpp"

#include <float.h>
#include <math.h>

using namespace Field;

extern "C" {
extern EGG::Vector3f lbl_802A4100;
extern void* sInstance__Q27Effects3Mgr;

void EffectMgr_updatePlayerFromWheelCollision(void* effectsMgr, u8 playerIdx, u32 wheelIdx, u32 kclType,
                 s32 variant);
void EffectMgr_updatePlayerFromKartCollision(void* effectsMgr, u8 playerIdx, u32 hitboxIdx, u32 kclType,
                 s32 variant);
EGG::Vector3f VEC3_fromNeg(const EGG::Vector3f& v);
EGG::Vector3f VEC3_fromCross(const EGG::Vector3f& a, const EGG::Vector3f& b);
}

namespace {

struct MinMaxBox {
  EGG::Vector3f min;
  EGG::Vector3f max;

  inline void setZero() {
    min.x = 0.0f;
    min.y = 0.0f;
    min.z = 0.0f;
    max.x = 0.0f;
    max.y = 0.0f;
    max.z = 0.0f;
  }

  inline void sum(EGG::Vector3f& out) const {
    nw4r::math::VEC3Add(&out, &min, &max);
  }
};

static inline void zeroVec(EGG::Vector3f& v) {
  v.x = 0.0f;
  v.y = 0.0f;
  v.z = 0.0f;
}

static inline void initSoftWallColInfo(Field::SoftWallColInfo& info) {
  info.bboxLow.x = 0.0f;
  info.bboxLow.y = 0.0f;
  info.bboxLow.z = 0.0f;
  info.bboxHigh.x = 0.0f;
  info.bboxHigh.y = 0.0f;
  info.bboxHigh.z = 0.0f;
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

static inline void crossIntoZYX(EGG::Vector3f& out, const EGG::Vector3f& a,
                                const EGG::Vector3f& b) {
  f32 z = a.x * b.y - a.y * b.x;
  f32 y = a.z * b.x - a.x * b.z;
  f32 x = a.y * b.z - a.z * b.y;
  out.x = x;
  out.y = y;
  out.z = z;
}

static inline void crossSet(EGG::Vector3f& out, const EGG::Vector3f& a,
                            const EGG::Vector3f& b) {
  out.set(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z,
          a.x * b.y - a.y * b.x);
}

static inline void calcTanDir(EGG::Vector3f& out, const EGG::Vector3f& colDir) {
  out.x = -out.x;
  out.y = -out.y;
  out.z = -out.z;
  crossIntoZYX(out, colDir, out);
  crossIntoZYX(out, out, colDir);
}

static inline bool isSmallScalar(f32 x) {
  return x <= FLT_EPSILON;
}

static inline void addScaled(EGG::Vector3f& dst, f32 s,
                             const EGG::Vector3f& v) {
  dst.x += s * v.x;
  dst.y += s * v.y;
  dst.z += s * v.z;
}

static inline f32 clampByAbsScale(f32 val, f32 scale, f32 scalar) {
  f32 absVal = fabsf(val);
  f32 absScalar = fabsf(scalar);
  if (absVal > scale * absScalar) {
    if (val < 0.0f) {
      val = -scale * absScalar;
    } else {
      val = scale * absScalar;
    }
  }
  return val;
}

static const u32 KCL_MASK_BODY_COLLIDABLE = 0xEAFABDFF;
static const u32 KCL_MASK_VEHICLE_COLLIDABLE = 0xEAF8BDFF;
static const u32 KCL_MASK_WALLS_ONLY = 0x4A109000;
static const u32 KCL_MASK_ANY_INVISIBLE_WALL = 0x90002000;
static const u32 KCL_MASK_VISIBLE_WALL = 0x4010D000;

} // namespace

extern "C" {

bool fn_1_A66E8(Kart::KartCollide* self, Kart::KartCollisionInfo* colData,
                Kart::Hitbox* hitbox, MinMaxBox* minMax, EGG::Vector3f* relPos,
                u32* count, u32* mask, Field::ColInfo* colInfo, bool hwg,
                const EGG::Vector3f* softWallNrm);

void PlayerSub18_applyBodyCollision(Kart::KartCollide* self,
                                    Kart::KartDynamics* dynamics,
                                    Kart::KartCollisionInfo* colData,
                                    const EGG::Vector3f* movement,
                                    const EGG::Vector3f* posRel, u32 count);

bool PlayerSub18_findCollisionInner(
    Kart::KartCollide* self, u8 playerIdx, Kart::KartDynamics* dynamics,
    Kart::HitboxGroup* hitboxGroup, const EGG::Quatf& rot,
    const EGG::Vector3f& scale, bool hwg, const EGG::Vector3f& softWallNrm,
    f32 totalScale, f32 sinkDepth) {
  0.0f;
  1.0f;
  bool collided = false;
  Kart::KartCollisionInfo& colData = hitboxGroup->getKartCollisionInfo();
  Kart::Hitbox* hitbox;
  colData.reset();

  bool hasCollision = false;
  EGG::Vector3f posRel;
  zeroVec(posRel);
  u32 count = 0;

  Field::ColInfo colInfo;
  u32 maskOut = 0;
  Field::SoftWallColInfo softWallInfo;
  initSoftWallColInfo(softWallInfo);

  EGG::Vector3f unused0;
  zeroVec(unused0);
  (void)static_cast<const volatile EGG::Vector3f&>(unused0);
  EGG::Vector3f unused1 = lbl_802A4100;
  (void)static_cast<const volatile EGG::Vector3f&>(unused1);
  u16 hitboxCount = hitboxGroup->getHitboxCount();
  MinMaxBox minMax;
  minMax.setZero();
  MinMaxBox unusedBox;
  unusedBox.setZero();
  (void)static_cast<const volatile MinMaxBox&>(unusedBox);

  for (u16 i = 0; i < hitboxCount; ++i) {
    u32 kclMask = KCL_MASK_BODY_COLLIDABLE;
    hitbox = &hitboxGroup->getHitboxes()[i];

    if (hitbox->bsp->wallOnly & 1) {
      kclMask &= KCL_MASK_WALLS_ONLY;
      Field::CourseModel::spInstance->setSoftWallColInfo(&softWallInfo);
    }

    hitbox->_8 = 0;
    hitbox->update(scale, rot, dynamics->pos, totalScale, sinkDepth);

    f32 radius = hitbox->radius;
    if (Field::CourseModel::spInstance->checkSphereCachedFullPush(
            hitbox->pos, hitbox->lastPos, kclMask, &colInfo, &maskOut, radius,
            0)) {
      if (Field::lookupCollisionEntry(&maskOut, KCL_MASK_VEHICLE_COLLIDABLE)) {
        EffectMgr_updatePlayerFromKartCollision(sInstance__Q27Effects3Mgr, playerIdx, i,
                    Field::closestCollisionEntry->typeMask,
                    KCL_ATTRIBUTE_VARIANT(
                        Field::closestCollisionEntry->attribute));
      }

      if (!fn_1_A66E8(self, &colData, hitbox, &minMax, &posRel, &count,
                      &maskOut, &colInfo, hwg, &softWallNrm)) {
        hasCollision = true;

        if (isNonNegative(colInfo._50)) {
          colData.flags |= COL_FLAG_UNK10;
          colData._58 = colInfo._3c;
        }

        self->processBody(colData, *hitbox, colInfo, &maskOut);
      }
    }

    EffectMgr_updatePlayerFromKartCollision(sInstance__Q27Effects3Mgr, playerIdx, i, 0, -1);
  }

  if (hasCollision) {
    EGG::Vector3f movement;
    zeroVec(movement);
    minMax.sum(movement);
    PlayerSub18_applyBodyCollision(self, dynamics, &colData, &movement, &posRel,
                                   count);
    collided = true;
  } else {
    colData.speedFactor = 1.0f;
    colData.handlingFactor = 1.0f;
  }

  return collided;
}

bool fn_1_A66E8(Kart::KartCollide* self, Kart::KartCollisionInfo* colData,
                Kart::Hitbox* hitbox, MinMaxBox* minMax, EGG::Vector3f* relPos,
                u32* count, u32* mask, Field::ColInfo* colInfo, bool hwg,
                const EGG::Vector3f* softWallNrm) {
  u32 m = *mask;
  bool hasFloor = (m & KCL_TYPE_FLOOR) != 0;
  bool skip = false;

  if ((m & KCL_TYPE_WALL) != 0) {
    if (!hasFloor && hwg && softWallNrm->dot(colInfo->wallNrm) < 0.3f) {
      skip = true;
    } else {
      colData->wallNrm.x += colInfo->wallNrm.x;
      colData->wallNrm.y += colInfo->wallNrm.y;
      colData->wallNrm.z += colInfo->wallNrm.z;
      bool skipWalls = false;

      if ((*mask & KCL_MASK_ANY_INVISIBLE_WALL) != 0) {
        colData->flags |= COL_FLAG_INVISIBLE_WALL;
        hitbox->_8 |= COL_FLAG_INVISIBLE_WALL;

        if ((*mask & KCL_MASK_VISIBLE_WALL) == 0) {
          colData->flags |= COL_FLAG_INVISIBLE_WALL_ONLY;

          if ((*mask & KCL_TYPE_BIT(Field::COL_TYPE_HALFPIPE_INVISIBLE_WALL)) !=
              0) {
            skipWalls = true;
          }
        }
      }

      if (!skipWalls) {
        if ((*mask & KCL_TYPE_BIT(Field::COL_TYPE_WALL_2)) != 0) {
          colData->flags |= COL_FLAG_WALL_3;
          hitbox->_8 |= COL_FLAG_WALL_3;
        } else {
          colData->flags |= COL_FLAG_WALL;
          hitbox->_8 |= COL_FLAG_WALL;
        }
      }
    }
  }

  if (!skip) {
    if (hasFloor) {
      colData->floorNrm.x += colInfo->floorNrm.x;
      colData->floorNrm.y += colInfo->floorNrm.y;
      colData->floorNrm.z += colInfo->floorNrm.z;
      colData->flags |= COL_FLAG_FLOOR;
      hitbox->_8 |= COL_FLAG_FLOOR;
    }

    EGG::Vector3f tangentOff = colInfo->tangentOff;
    nw4r::math::VEC3Minimize(&minMax->min, &minMax->min, &tangentOff);
    nw4r::math::VEC3Maximize(&minMax->max, &minMax->max, &tangentOff);
    tangentOff.normalise();

    *relPos += hitbox->relPos;
    f32 radius = hitbox->radius;
    f32 scale = -radius;
    addScaled(*relPos, scale, tangentOff);
    (*count)++;
  }

  return skip;
}

void PlayerSub18_applyBodyCollision(Kart::KartCollide* self,
                                    Kart::KartDynamics* dynamics,
                                    Kart::KartCollisionInfo* colData,
                                    const EGG::Vector3f* movement,
                                    const EGG::Vector3f* posRel, u32 count) {
  dynamics->pos.x += movement->x;
  dynamics->pos.y += movement->y;
  dynamics->pos.z += movement->z;

  if ((colData->flags & COL_FLAG_FLOOR) == 0 &&
      (colData->flags & (COL_FLAG_WALL | COL_FLAG_WALL_3)) != 0) {
    colData->movement = *movement;
  }

  f32 invCount = 1.0f / static_cast<f32>(count);
  EGG::Vector3f avgRelPos;
  avgRelPos.x = invCount * posRel->x;
  avgRelPos.y = invCount * posRel->y;
  avgRelPos.z = invCount * posRel->z;
  colData->handlingFactor = invCount * colData->handlingFactor;

  EGG::Vector3f rotVel;
  EGG::Vector3f scaledAngVel0;
  scaledAngVel0.x = dynamics->angVel0Factor * dynamics->angVel0.x;
  scaledAngVel0.y = dynamics->angVel0Factor * dynamics->angVel0.y;
  scaledAngVel0.z = dynamics->angVel0Factor * dynamics->angVel0.z;

  EGG::Vector3f localRelPos;
  dynamics->mainRot.rotateVectorInv(avgRelPos, localRelPos);

  f32 cz = scaledAngVel0.x * localRelPos.y - scaledAngVel0.y * localRelPos.x;
  f32 cy = scaledAngVel0.z * localRelPos.x - scaledAngVel0.x * localRelPos.z;
  f32 cx = scaledAngVel0.y * localRelPos.z - scaledAngVel0.z * localRelPos.y;
  rotVel.z = cz;
  rotVel.x = cx;
  rotVel.y = cy;
  dynamics->mainRot.rotateVector(rotVel, rotVel);

  rotVel.x += dynamics->externalVel.x;
  rotVel.y += dynamics->externalVel.y;
  rotVel.z += dynamics->externalVel.z;

  colData->vel = rotVel;
  colData->relPos = avgRelPos;

  if (colData->flags & COL_FLAG_FLOOR) {
    if (dynamics->internalVel.y > 0.0f) {
      colData->vel.y += dynamics->internalVel.y;
    }
  }
  if (colData->flags & COL_FLAG_FLOOR) {
    colData->floorNrm.normalise();
  }
}

} // extern "C"

namespace Kart {

bool KartCollide::calcWheelCollision(u8 playerIdx, u32 wheelIdx,
                                     KartDynamics* kartDynamics,
                                     HitboxGroup* hitboxGroup,
                                     EGG::Vector3f& colForce,
                                     EGG::Vector3f& wheelPos,
                                     f32 radius) {
  KartCollisionInfo& colData = hitboxGroup->getKartCollisionInfo();
  Hitbox& hitbox = hitboxGroup->getHitbox(0);
  hitbox.bsp->radius = radius;
  colData.reset();
  hitbox._8 = 0;
  hitbox.pos = wheelPos;

  Field::ColInfo colInfo;
  u32 maskOut = 0;
  Field::SoftWallColInfo softWallInfo;
  Field::CourseModel::spInstance->setSoftWallColInfo(&softWallInfo);

  f32 radius2 = hitbox.radius;
  if (Field::CourseModel::spInstance->checkSphereCachedFullPush(
          hitbox.pos, hitbox.lastPos, KCL_MASK_VEHICLE_COLLIDABLE, &colInfo,
          &maskOut, radius2, 0)) {
    colData.tangentOff = colInfo.tangentOff;

    bool hasSoftWall = softWallInfo.dist > -FLT_MIN;
    if (hasSoftWall) {
      colData.tangentOff += softWallInfo.tangentOff;
      colData.softWallNrm = softWallInfo.fnrm;
      colData.flags |= COL_FLAG_SOFT_WALL;
    }

    if ((maskOut & KCL_TYPE_FLOOR) != 0) {
      colData.flags |= COL_FLAG_FLOOR;
      colData.floorNrm = colInfo.floorNrm;
    }

    EGG::Vector3f relPos = hitbox.pos;
    relPos.x -= kartDynamics->pos.x;
    relPos.y -= kartDynamics->pos.y;
    relPos.z -= kartDynamics->pos.z;
    colData.relPos = relPos;
    colData.vel = colForce;

    if (isNonNegative(colInfo._50)) {
      colData.flags |= COL_FLAG_UNK10;
      colData._58 = colInfo._3c;
    }

    this->processWheels(colData, hitbox, colInfo, &maskOut);

    if (Field::lookupCollisionEntry(&maskOut, KCL_MASK_VEHICLE_COLLIDABLE)) {
      EffectMgr_updatePlayerFromWheelCollision(sInstance__Q27Effects3Mgr, playerIdx, wheelIdx,
                  Field::closestCollisionEntry->typeMask,
                  KCL_ATTRIBUTE_VARIANT(
                      Field::closestCollisionEntry->attribute));
    }
  } else {
    colData.speedFactor = 1.0f;
    colData.handlingFactor = 1.0f;
    EffectMgr_updatePlayerFromWheelCollision(sInstance__Q27Effects3Mgr, playerIdx, wheelIdx, 0, -1);
  }

  return (colData.flags & (COL_FLAG_FLOOR | COL_FLAG_WALL | COL_FLAG_WALL_3)) !=
         0;
}

} // namespace Kart

extern "C" {

f32 fn_1_A6EA8(Kart::KartCollide* self, const EGG::Vector3f& a,
               const EGG::Vector3f& b, const EGG::Vector3f& c) {
  EGG::Vector3f diff;
  diff.x = a.x - b.x;
  diff.y = a.y - b.y;
  diff.z = a.z - b.z;
  return diff.dot(c);
}

void fn_1_A6F04(Kart::KartCollide* self, Kart::KartDynamics* dynamics,
                Kart::HitboxGroup* hitboxGroup, bool lockXZ, bool addExtVelY,
                f32 reboundScalar, f32 reboundVelAmt) {
  Kart::KartCollisionInfo& colData = hitboxGroup->getKartCollisionInfo();
  if ((colData.flags & (COL_FLAG_FLOOR | COL_FLAG_WALL | COL_FLAG_WALL_3)) ==
      0) {
    return;
  }

  EGG::Matrix34f worldInvI;
  EGG::Matrix34f rotMat;
  EGG::Matrix34f rotMatT;
  EGG::Matrix34f tmp;

  EGG::Vector3f colDir;
  colDir.x = colData.floorNrm.x + colData.wallNrm.x;
  colDir.y = colData.floorNrm.y + colData.wallNrm.y;
  colDir.z = colData.floorNrm.z + colData.wallNrm.z;
  colDir.normalise();

  f32 normalVel = colData.vel.dot(colDir);
  if (normalVel >= 0.0f) {
    return;
  }

  f32 one = 1.0f;
  rotMat.fromQuat(dynamics->mainRot);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      rotMatT.mtx[i][j] = rotMat.mtx[j][i];
    }
  }
  rotMat.multiplyTo(dynamics->invInertiaTensor, tmp);
  tmp.multiplyTo(rotMatT, worldInvI);

  EGG::Vector3f relPos = colData.relPos;
  if (lockXZ) {
    relPos.z = 0.0f;
    relPos.x = 0.0f;
  }

  EGG::Vector3f torque = relPos.cross(colDir);
  multMtx33(torque, worldInvI, torque);
  EGG::Vector3f torqueCrossR = torque.cross(relPos);

  f32 denomDot = colDir.dot(torqueCrossR);
  reboundVelAmt = (-normalVel) * (1.0f + reboundVelAmt);
  reboundVelAmt /= (one += denomDot);
  f32 normalImpulse = reboundVelAmt;

  EGG::Vector3f tanDir = colData.vel;
  calcTanDir(tanDir, colDir);
  tanDir.normalise();

  f32 tanImpulse = (normalImpulse * colData.vel.dot(tanDir)) / normalVel;
  tanImpulse = clampByAbsScale(tanImpulse, reboundScalar, normalImpulse);

  EGG::Vector3f impulse;
  impulse.x = normalImpulse * colDir.x;
  impulse.y = normalImpulse * colDir.y;
  impulse.z = normalImpulse * colDir.z;
  addScaled(impulse, tanImpulse, tanDir);

  EGG::Vector3f extVelAdd = impulse;
  if (addExtVelY) {
    if ((colData.flags & COL_FLAG_FLOOR) != 0 &&
        dynamics->internalVel.y > 0.0f) {
      f32 vy = dynamics->externalVel.y + dynamics->internalVel.y;
      if (vy < 0.0f) {
        dynamics->externalVel.y = vy;
      }
    }
  } else {
    extVelAdd.y = 0.0f;
  }

  f32 prevExtVelY = dynamics->externalVel.y;
  dynamics->externalVel += extVelAdd;

  if (prevExtVelY < 0.0f && dynamics->externalVel.y > 0.0f &&
      dynamics->externalVel.y < 10.0f) {
    dynamics->externalVel.y = 0.0f;
  }

  crossSet(impulse, relPos, impulse);
  EGG::Vector3f worldAngVelDelta;
  multMtx33(worldAngVelDelta, worldInvI, impulse);
  EGG::Vector3f localAngVelDelta;
  dynamics->mainRot.rotateVectorInv(worldAngVelDelta, localAngVelDelta);

  EGG::Vector3f angVelDelta = localAngVelDelta;
  angVelDelta.y = 0.0f;
  dynamics->angVel0 += angVelDelta;
}

void fn_1_A751C(Kart::KartCollide* self, Kart::KartCollisionInfo* colData,
                const EGG::Vector3f* relPos, const EGG::Vector3f* vel,
                const EGG::Vector3f* floorNrm) {
  colData->relPos = *relPos;
  colData->vel = *vel;
  colData->floorNrm = *floorNrm;
  colData->flags |= COL_FLAG_FLOOR;
}

} // extern "C"

namespace Kart {

void KartCollide::applySomeFloorMoment(
    KartDynamics* kartDynamics, HitboxGroup* hitboxGroup,
    const EGG::Vector3f& forward, const EGG::Vector3f& dir,
    const EGG::Vector3f& speed, f32 rateForward, f32 rateLateral, bool zeroUp,
    bool zeroPlane, bool affectAngVel) {
  KartCollisionInfo& colData = hitboxGroup->getKartCollisionInfo();
  if ((colData.flags & COL_FLAG_FLOOR) == 0) {
    return;
  }

  const EGG::Vector3f& floorNrm = colData.floorNrm;
  f32 velDot = colData.vel.z * floorNrm.z +
               (colData.vel.x * floorNrm.x + colData.vel.y * floorNrm.y);
  f32 scalar = 0.0f;
  if (velDot >= scalar) {
    return;
  }

  f32 denominator = 1.0f;
  EGG::Matrix34f worldInvI;
  EGG::Matrix34f rotMat;
  EGG::Matrix34f rotMatT;
  EGG::Matrix34f tmp;

  rotMat.fromQuat(kartDynamics->mainRot);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      rotMatT.mtx[i][j] = rotMat.mtx[j][i];
    }
  }
  rotMat.multiplyTo(kartDynamics->invInertiaTensor, tmp);
  tmp.multiplyTo(rotMatT, worldInvI);

  EGG::Vector3f relPos = colData.relPos;
  EGG::Vector3f crossVec = VEC3_fromCross(relPos, floorNrm);
  multMtx33(crossVec, worldInvI, crossVec);
  EGG::Vector3f crossVec2 = VEC3_fromCross(crossVec, relPos);

  f32 dot = floorNrm.dot(crossVec2);
  scalar = -velDot * (1.0f + scalar);
  denominator += dot;
  scalar /= denominator;

  EGG::Vector3f tanDir = VEC3_fromNeg(speed);
  tanDir = VEC3_fromCross(floorNrm, tanDir);
  tanDir = VEC3_fromCross(tanDir, floorNrm);
  if (isSmallScalar(tanDir.squaredLength())) {
    return;
  }

  tanDir.normalise();
  f32 speedDot = speed.dot(tanDir);
  if (speedDot > 0.0f) {
    speedDot = 0.0f;
  }

  f32 scale = (scalar * speedDot) / velDot;
  EGG::Vector3f scaledTan;
  scaledTan.x = scale * tanDir.x;
  scaledTan.y = scale * tanDir.y;
  scaledTan.z = scale * tanDir.z;

  EGG::Vector3f proj;
  EGG::Vector3f rej;
  RKGeom::projAndRej(proj, rej, scaledTan, forward);

  f32 projNorm = EGG::Math<f32>::sqrt(proj.squaredLength());
  f32 rejNorm = EGG::Math<f32>::sqrt(rej.squaredLength());

  projNorm = clampByAbsScale(projNorm, rateForward, scalar);
  proj.normalise();
  proj *= projNorm;

  rejNorm = clampByAbsScale(rejNorm, rateLateral, scalar);
  rej.normalise();
  rej *= rejNorm;

  EGG::Vector3f impulse;
  impulse.x = proj.x + rej.x;
  impulse.y = proj.y + rej.y;
  impulse.z = proj.z + rej.z;

  EGG::Vector3f extVelAdd = impulse;
  if (!zeroUp) {
    extVelAdd.x = 0.0f;
    extVelAdd.z = 0.0f;
  }
  if (!zeroPlane) {
    extVelAdd.y = 0.0f;
  }

  RKGeom::rejUnit(extVelAdd, extVelAdd, dir);
  kartDynamics->externalVel += extVelAdd;

  if (affectAngVel) {
    impulse = VEC3_fromCross(relPos, impulse);
    EGG::Vector3f worldAngVel;
    multMtx33(worldAngVel, worldInvI, impulse);
    EGG::Vector3f localAngVel;
    kartDynamics->mainRot.rotateVectorInv(worldAngVel, localAngVel);

    EGG::Vector3f angVel = localAngVel;
    if (!zeroUp) {
      angVel.x = 0.0f;
    }
    angVel.y = 0.0f;
    kartDynamics->angVel0 += angVel;
  }
}

} // namespace Kart
