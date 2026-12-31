#include "field/KCollision.hpp"

#include "field/MatrixUtil.hpp"
#include "geo/ObjCasinoRoulette.hpp"

#include <nw4r/math/mathCast.hpp>

#include "field/CollisionEntries.hpp"
#include "field/CollisionInfo.hpp"

#include "field/VectorUtil.hpp"

using namespace Field;

extern u32* const lbl_1_rodata_16FAC; // null
extern EGG::Vector3f RKSystem_ey;
extern const EGG::Vector3f lbl_802A4100; // zero

extern "C" {
void VWarning(const char* file, int line, const char* message, ...);
f32 FrSqrt(f32 x);
extern const char lbl_1_data_2B00[]; // "NW4R:Failed assertion ..."
extern const char lbl_1_data_2B24[]; // "math_arithmetic_ac.h"
}

/// Fast square root of the library, with its check
static inline f32 fastSqrt(f32 x) {
  if (!(x >= 0.0f)) {
    VWarning(lbl_1_data_2B24, 0x273, lbl_1_data_2B00);
  }
  return x <= 0.0f ? 0.0f : x * FrSqrt(x);
}

const f32 ObjCasinoRoulette::MOVE_RANGE = 12000.0f;
static const f32 ANGULAR_SPEED = 0.002f;

static EGG::Vector3f castSphere(EGG::Vector3f pos, const EGG::Vector3f& direction, u32 typeMask, ColInfo* colInfo, u32* typeMaskOut,
                                u32 start, f32 radius) NEVER_INLINE;

ObjCasinoRoulette::ObjCasinoRoulette(const System::MapdataGeoObj& gobj) : ObjExternKcl(gobj), mStartRotation(getRotation()) {
  mAngularSpeed = ANGULAR_SPEED;
  mFrameRotation.makeR(EGG::Vector3f(0.0f, ANGULAR_SPEED, 0.0f));
}

static inline f32 maximum(f32 a, f32 b) { return a < b ? b : a; }

void ObjCasinoRoulette::onStart() {
  EGG::Vector3f low;
  EGG::Vector3f high;
  ObjColManager::kclLowWorld(low, *mColMgr);
  ObjColManager::kclHighWorld(high, *mColMgr);
  mOuterRadius = maximum(maximum(nw4r::math::FAbs(low.x), nw4r::math::FAbs(high.x)), maximum(nw4r::math::FAbs(low.z), nw4r::math::FAbs(high.z)));
  mLowY = low.y;
  mHighY = high.y;
  mRingWidth = (12000.0f + mOuterRadius) / RING_COUNT;
  mRingsPerUnit = 1.0f / mRingWidth;

  for (u32 i = 0; i < RING_COUNT; i++) {
    EGG::Vector3f pos(0.0f, high.y + mRingWidth, i * mRingWidth);
    ColInfo colInfo;
    castSphere(pos, VEC3_fromNeg(RKSystem_ey), KCL_TYPE_FLOOR, &colInfo, lbl_1_rodata_16FAC, 0, mRingWidth);
    if (isNonNegative(colInfo.floorDist)) {
      mNormalY[i] = colInfo.floorNrm.y;
      mNormalSlope[i] = mRingsPerUnit * colInfo.floorNrm.z / i;
    } else {
      mNormalY[i] = i != 0 ? mNormalY[i - 1] : 1.0f;
      mNormalSlope[i] = i != 0 ? mNormalSlope[i - 1] : 0.0f;
    }
  }
}

// The same as in field/VectorUtil.hpp, but for the full collision info
static EGG::Vector3f castSphere(EGG::Vector3f pos, const EGG::Vector3f& direction, u32 typeMask, ColInfo* colInfo, u32* typeMaskOut,
                                u32 start, f32 radius) {
  EGG::Vector3f& dir = const_cast<EGG::Vector3f&>(direction);
  dir.normalise2();
  f32 distance = minimum(1.9f * radius, 299.0f);
  EGG::Vector3f step = Vec3_scale(VEC3_fromNeg(dir), distance);
  u32 i = 0;
  for (; i < 1000 && 0.0f <= pos.y; i++) {
    if (!CourseModel::spInstance->checkSphereFull(pos, VEC_INFINITY, typeMask, colInfo, typeMaskOut, radius, start)) {
      bool isNear = false;
      step = Vec3_scale(dir, distance);
      for (; i < 1000 && 0.0f <= pos.y; i++) {
        if (CourseModel::spInstance->checkSphereFull(Vec3_add(pos, step), pos, typeMask, colInfo, typeMaskOut, radius,
                                                     start)) {
          isNear = true;
          if (EGG::Math<f32>::sqrt(step.squaredLength()) < 10.0f)
            return Vec3_add(Vec3_add(pos, step), colInfo->tangentOff);
        } else {
          pos += step;
        }
        if (isNear)
          step *= 0.5f;
      }
      break;
    }
    pos += step;
  }
  return pos;
}

const EGG::Matrix34f& ObjCasinoRoulette::getTransformAt(u32 timeOffset) {
  f32 time = System::RaceManager::spInstance->timer - timeOffset;
  mTransformAt.makeR(EGG::Vector3f(0.0f, time * mAngularSpeed, 0.0f));
  return mTransformAt;
}

void ObjCasinoRoulette::update() { setTransformAndPosition(getTransformAt(0)); }

inline bool ObjCasinoRoulette::isAnimatedGround(u32* typeMaskOut) {
  bool isAnimated = false;
  if (typeMaskOut) {
    if (*typeMaskOut & (KCL_TYPE_BIT(COL_TYPE_BOOST_RAMP) | KCL_TYPE_BIT(COL_TYPE_JUMP_PAD) |
                        KCL_TYPE_BIT(COL_TYPE_WALL_2) | KCL_TYPE_BIT(COL_TYPE_ROTATING_ROAD))) {
      isAnimated = true;
    } else if (lookupCollisionEntry(typeMaskOut, KCL_TYPE_BIT(COL_TYPE_BOOST_PAD)) &&
               KCL_ATTRIBUTE_VARIANT(closestCollisionEntry->attribute) == 1) {
      isAnimated = true;
    }
  }
  return isAnimated;
}

bool ObjCasinoRoulette::checkSphereFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius,
                                                u32 typeMask, ColInfo* colInfo, u32* typeMaskOut, u32 start) {
  DrivableColInfo* drivableColInfo = colInfo ? colInfo->drivableColInfo : nullptr;
  if (drivableColInfo && drivableColInfo->hasDrivable()) {
    bool isThis = drivableColInfo->isDrivable(this);
    if (isThis) {
      // The kart is on the wheel already: no need for the collision model
      f32 distance = drivableColInfo->getHitTime();
      u32 ring = distance * mRingsPerUnit;
      f32 depth = 10.0f;
      EGG::Vector3f normal(pos.x * mNormalSlope[ring], mNormalY[ring], pos.z * mNormalSlope[ring]);
      colInfo->update(depth, lbl_802A4100, normal, KCL_TYPE_FLOOR);
      colInfo->updateFloorVelocity(100.0f, getVelocityAt(pos, distance));
    }
    return isThis;
  }

  bool isHit = isAnimatedGround(typeMaskOut);
  f32 maxDistance = mOuterRadius + radius;
  f32 minY = mLowY - radius;
  f32 maxY = mHighY + radius;
  if (-maxDistance < pos.x && pos.x < maxDistance && minY < pos.y && pos.y < maxY && -maxDistance < pos.z &&
      pos.z < maxDistance) {
    updateCollisionMatrix(start);
    isHit = mColMgr->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius);
  }
  if (isHit) {
    f32 distance = fastSqrt(pos.x * pos.x + pos.z * pos.z);
    if (colInfo) {
      colInfo->updateFloorVelocity(100.0f, getVelocityAt(pos, distance));
    }
    if (typeMaskOut) {
      if (*typeMaskOut) {
        findClosestCollisionEntry(typeMaskOut, 0xffffffff);
      }
      if (drivableColInfo) {
        f32 dist = closestCollisionEntry->dist;
        drivableColInfo->set(this, (u16)distance, dist);
      }
    }
  }
  return isHit;
}

EGG::Vector3f ObjCasinoRoulette::getVelocityAt(const EGG::Vector3f& pos, f32 distance) {
  EGG::Vector3f next(mFrameRotation.mtx[0][0] * pos.x + mFrameRotation.mtx[0][2] * pos.z, 0.0f,
                     mFrameRotation.mtx[2][0] * pos.x + mFrameRotation.mtx[2][2] * pos.z);
  f32 length = fastSqrt(next.x * next.x + next.z * next.z);
  if (0.0f < length) {
    next *= distance / length;
  }
  return EGG::Vector3f(next.x - pos.x, 0.0f, next.z - pos.z);
}

bool ObjCasinoRoulette::checkSphereCachedFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos,
                                                      f32 radius, u32 typeMask, ColInfo* colInfo, u32* typeMaskOut,
                                                      u32 start) {
  bool isHit = isAnimatedGround(typeMaskOut);
  f32 maxDistance = mOuterRadius + radius;
  f32 minY = mLowY - radius;
  f32 maxY = mHighY + radius;
  if (-maxDistance < pos.x && pos.x < maxDistance && minY < pos.y && pos.y < maxY && -maxDistance < pos.z &&
      pos.z < maxDistance) {
    updateCollisionMatrix(start);
    isHit |= mColMgr->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius);
  }
  if (isHit && colInfo) {
    colInfo->updateFloorVelocity(100.0f, getVelocityAt(pos, fastSqrt(pos.x * pos.x + pos.z * pos.z)));
  }
  return isHit;
}
