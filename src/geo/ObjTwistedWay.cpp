// The twisting piece of road on Rainbow Road. Waves run along it and turn it around its long axis.
// Class layout and some names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Objects/KCL/TwistedWay.hpp
// Collision formula cross-checked with Kinoko (MIT, Copyright (c) 2022-2026 vabold), field/obj/ObjectTwistedWay.cc
#pragma legacy_struct_alignment off
#include <egg/math/eggMath.hpp>
#include <nw4r/math/mathTriangular.hpp>

#include "field/KCollision.hpp"
#include "field/CollisionEntries.hpp"
#include "field/CollisionInfo.hpp"
#include "field/DrivableColInfo.hpp"
#include "geo/ObjDrivable.hpp"

extern "C" const EGG::Vector3f RKSystem_ey;
extern "C" int snprintf(char* buffer, size_t size, const char* format, ...);

using namespace Field;

static const s32 JOINT_COUNT = 19;

static inline f32 sinRad(f32 angle) { return nw4r::math::SinFIdx(40.743664f * angle); }
static inline f32 cosRad(f32 angle) { return nw4r::math::CosFIdx(40.743664f * angle); }
static inline void sinCosRad(f32* sin, f32* cos, f32 angle) { nw4r::math::SinCosFIdx(sin, cos, 40.743664f * angle); }
static inline f32 atanRad(f32 value) { return 0.024543693f * nw4r::math::AtanFIdx(value); }
static inline f32 radToDeg(f32 angle) { return 180.0f * angle / 3.1415927f; }

static f32 sWaviness = 4.0f;         // how far the two ends are apart in the wave
static f32 sTwistAngle = 0.2f;       // radians
static f32 sAxisHeight = -0.5f;      // height of the axis the road turns around, in road heights
static s16 sTwistPeriod = 120;       // frames

/// Whether the kart already stands on this very object
static inline bool isSameDrivable(u32 hasDrivable, const Field::DrivableColInfo* info, const GeoObj::ObjDrivable* object) {
  return hasDrivable && info->drivable == object;
}

struct Distance {
  f32 value;
};

static inline void clear(nw4r::math::VEC3* vector) { vector->x = vector->y = vector->z = 0.0f; }

static inline void setScaled(EGG::Vector3f& result, const EGG::Vector3f& vector, f32 factor) {
  EGG::Vector3f scaled = Vec3_scale(vector, factor);
  result = scaled;
}

// What differs between the partial and the full collision info

static inline Field::DrivableColInfo* getDrivableColInfo(Field::ColInfoPartial* colInfo) { return nullptr; }
static inline Field::DrivableColInfo* getDrivableColInfo(Field::ColInfo* colInfo) { return colInfo->drivableColInfo; }

static inline void updateInfo(Field::ColInfoPartial* colInfo, f32 dist, const EGG::Vector3f& offset,
                              const EGG::Vector3f& normal, KColType type) {
  nw4r::math::VEC3Minimize(&colInfo->bboxLow, &colInfo->bboxLow, &offset);
  nw4r::math::VEC3Maximize(&colInfo->bboxHigh, &colInfo->bboxHigh, &offset);
}
static inline void updateInfo(Field::ColInfo* colInfo, f32 dist, const EGG::Vector3f& offset,
                              const EGG::Vector3f& normal, KColType type) {
  colInfo->update(dist, offset, normal, KCL_TYPE_BIT(type));
}

// The same, but it reads the normal through a pointer. Only the choice of registers differs.
static inline void updateInfoByPointer(Field::ColInfoPartial* colInfo, f32 dist, const EGG::Vector3f& offset,
                                       const EGG::Vector3f& normal, KColType type) {
  nw4r::math::VEC3Minimize(&colInfo->bboxLow, &colInfo->bboxLow, &offset);
  nw4r::math::VEC3Maximize(&colInfo->bboxHigh, &colInfo->bboxHigh, &offset);
}
static inline void updateInfoByPointer(Field::ColInfo* colInfo, f32 dist, const EGG::Vector3f& offset,
                                       const EGG::Vector3f& normal, KColType type) {
  const EGG::Vector3f* normalPointer = &normal;
  colInfo->update(dist, offset, *normalPointer, KCL_TYPE_BIT(type));
}

class ObjTwistedWay : public GeoObj::ObjDrivable {
public:
  explicit ObjTwistedWay(const System::MapdataGeoObj& gobj);
  virtual ~ObjTwistedWay() {}

  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void loadCollision() {}
  virtual void updateCollision() {}
  virtual void updateCurrentCollisionScale() {}
  virtual void loadAnimations() {}
  virtual f32 getCollisionDiameter() const { return mSize.z; }

  virtual bool checkPointFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    return checkFullPush(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }
  virtual bool checkPointFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    return checkFull(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }
  virtual bool checkPointPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    return checkPartialPush(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }
  virtual bool checkPointPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    return checkPartial(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }

  virtual bool checkSphereFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return checkFullPush(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSphereFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return checkFull(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSpherePartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return checkPartialPush(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSpherePartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return checkPartial(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }

  virtual bool checkPointCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    return checkFullPush(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }
  virtual bool checkPointCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    return checkFull(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }
  virtual bool checkPointCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    return checkPartialPush(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }
  virtual bool checkPointCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    return checkPartial(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }

  virtual bool checkSphereCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return checkFullPush(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSphereCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return checkFull(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSphereCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return checkPartialPush(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSphereCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return checkPartial(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }

  virtual bool areItemsAllowed() { return true; }
  virtual f32 vf108() { return 100.0f; }
  virtual s32 vf11c(Field::DrivableColInfo* colInfo) { return -1; }

  virtual void onStart();
  virtual void update();
  virtual void calcOtherEntityDistance(Field::DrivableColInfo* colInfo, const EGG::Vector3f& otherPos);
  virtual void updateOtherEntityPosWithRot(Field::DrivableColInfo* colInfo, EGG::Vector3f& otherPos,
                                           EGG::Vector3f& otherDir);

private:
  f32 calcAngle(s32 time, f32 phase) const;
  // The same as calcAngle, as an inline function
  f32 calcAngleInline(s32 time, f32 phase) const {
    time = time % sTwistPeriod * 2;
    f32 turn = 3.1415927f * time / sTwistPeriod;
    f32 start = phase - 1.0f;
    f32 end = 1.0f + phase;
    f32 wave = sinRad(turn + sWaviness * phase);
    return sTwistAngle * (end * (end * (start * (start * wave))));
  }
  s32 getTime() const {
    return System::RaceManager::spInstance->isAtLeastStage(System::RACE) ? System::RaceManager::spInstance->timer : mFrame;
  }
  bool calcFloor(const EGG::Vector3f& pos, f32 radius, f32 angle, EGG::Vector3f& offset, EGG::Vector3f& normal,
                 f32& dist) const;
  bool calcSides(const EGG::Vector3f& pos, f32 radius, f32 angle, EGG::Vector3f& offset, EGG::Vector3f& normal,
                 f32& dist) const;
  bool calcPole(const EGG::Vector3f& pos, f32 radius, f32 angle, EGG::Vector3f& offset, EGG::Vector3f& normal,
                f32& dist);
  // Both for the line that goes up through the middle of the road and turns with it
  f32 calcHeightOnAxis(const EGG::Vector3f& pos, const EGG::Vector3f& axis) const {
    return VEC3_sub(pos, EGG::Vector3f(0.0f, 0.5f * mSize.y, 0.0f)).dot(axis);
  }
  EGG::Vector3f getAxisPoint(const EGG::Vector3f& axis, f32 height) const {
    EGG::Vector3f center;
    EGG::Vector3f along = Vec3_scale(axis, height);
    center.set(0.0f, 0.5f * mSize.y, 0.0f);
    return Vec3_add(along, center);
  }
  f32 calcStretch(const EGG::Vector3f& pos, f32 angle) const;

  f32 getPositionX() const { return mPosition.x; }
  f32 getPositionY() const { return mPosition.y; }
  f32 getPositionZ() const { return mPosition.z; }
  nw4r::g3d::ResMdl getResMdl() const { return *(nw4r::g3d::ResMdl*)&mModel->mResMdl; }

  // The same check four times: with full or partial collision info, and with or without a collision entry
  template <class Info>
  bool checkFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                     u32* typeMaskOut, u32 start);
  template <class Info>
  bool checkFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                 u32* typeMaskOut, u32 start);
  template <class Info>
  bool checkPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                        u32* typeMaskOut, u32 start);
  template <class Info>
  bool checkPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                    u32* typeMaskOut, u32 start);

  u32 mFrame;                  // 0xac, counts while the race has not started
  f32 _b0;                     // radians. Not used
  EGG::Vector3f mSize;         // 0xb4, half the length along z
  u32 mJointIds[JOINT_COUNT];  // 0xc0
};
static_assert(sizeof(ObjTwistedWay) == 0x10c);

ObjTwistedWay::ObjTwistedWay(const System::MapdataGeoObj& gobj) : ObjDrivable(gobj) {
  0.0f;
  _b0 = 0.05235988f;
  mSize.set(2000.0f, 2000.0f, 7500.0f);
}

void ObjTwistedWay::onStart() {
  for (s32 i = 0; i < JOINT_COUNT; i++) {
    char name[10];
    snprintf(name, sizeof(name), "joint%d", i + 2);
    mJointIds[i] = getResMdl().GetResNode(name).GetID();
  }
  mFrame = 1000;
}

void ObjTwistedWay::update() {
  bool isRacing = System::RaceManager::spInstance->isAtLeastStage(System::RACE);
  f32 time = isRacing ? System::RaceManager::spInstance->timer : mFrame++;
  for (s32 i = 1; i < JOINT_COUNT; i++) {
    f32 phase = -1.0f + 2.0f * (i + 1) / 20.0f;
    f32 angle = calcAngle(time, phase);
    nw4r::g3d::ResNode node = getResMdl().GetResNode(mJointIds[i]);
    node.SetRotate(radToDeg(angle), 0.0f, 0.0f);
  }
}

f32 ObjTwistedWay::calcAngle(s32 time, f32 phase) const {
  f32 turn = 3.1415927f * (time % sTwistPeriod * 2) / sTwistPeriod;
  f32 start = phase - 1.0f;
  f32 end = 1.0f + phase;
  f32 wave = sinRad(turn + sWaviness * phase);
  return sTwistAngle * (end * (end * (start * (start * wave))));
}

bool ObjTwistedWay::calcFloor(const EGG::Vector3f& pos, f32 radius, f32 angle, EGG::Vector3f& offset,
                              EGG::Vector3f& normal, f32& dist) const {
  f32 sin, cos;
  sinCosRad(&sin, &cos, angle);
  f32 depth = mSize.y * sAxisHeight + (radius + -pos.x * sin + cos * (-pos.y - mSize.y * sAxisHeight));
  if (depth > 0.0f) {
    offset = Vec3_fromScale(RKSystem_ey, depth);
    normal.set(sin, cos, 0.0f);
    dist = depth;
    return true;
  }
  return false;
}

bool ObjTwistedWay::calcSides(const EGG::Vector3f& pos, f32 radius, f32 angle, EGG::Vector3f& offset,
                              EGG::Vector3f& normal, f32& dist) const {
  f32 sin, cos;
  sinCosRad(&sin, &cos, angle);
  f32 height = pos.y - 0.5f * mSize.y;
  f32 depth = radius + (sin * height - cos * (pos.x + mSize.x));
  if (depth > 0.0f) {
    offset.set(depth * cos, depth * sin, 0.0f);
    normal.set(cos, sin, 0.0f);
    dist = depth;
    return true;
  }
  depth = radius - (sin * height - cos * (pos.x - mSize.x));
  if (depth > 0.0f) {
    offset.set(-depth * cos, depth * sin, 0.0f);
    normal.set(-cos, sin, 0.0f);
    dist = depth;
    return true;
  }
  return false;
}

// The round pole in the middle of the road
__declspec(noinline) bool ObjTwistedWay::calcPole(const EGG::Vector3f& pos, f32 radius, f32 angle, EGG::Vector3f& offset,
                                                  EGG::Vector3f& normal, f32& dist) {
  f32 sin, cos;
  sinCosRad(&sin, &cos, angle);
  EGG::Vector3f axis(sin, cos, 0.0f);
  f32 height = calcHeightOnAxis(pos, axis);
  EGG::Vector3f nearest = getAxisPoint(axis, height);
  EGG::Vector3f distance = VEC3_sub(pos, nearest);
  f32 depth = 227.0f + radius - EGG::Mathf::sqrt(distance.squaredLength());
  if (depth > 0.0f) {
    normal = distance;
    normal.normalise2();
    setScaled(offset, normal, depth);
    dist = depth;
    return true;
  }
  return false;
}

void ObjTwistedWay::calcOtherEntityDistance(Field::DrivableColInfo* colInfo, const EGG::Vector3f& otherPos) {
  EGG::Vector3f distance = VEC3_sub(otherPos, mPosition);
  f32 angle = calcAngleInline(getTime(), -distance.z / mSize.z);
  f32 sin, cos;
  sinCosRad(&sin, &cos, angle);
  f32 side = distance.x / cos + sin * (0.5f * mSize.y - distance.y);
  distance.x = angle;
  distance.y = side;
  colInfo->distance = distance;
  colInfo->flags |= 0x40;
}

void ObjTwistedWay::updateOtherEntityPosWithRot(Field::DrivableColInfo* colInfo, EGG::Vector3f& otherPos,
                                               EGG::Vector3f& otherDir) {
  s32 time = System::RaceManager::spInstance->isAtLeastStage(System::RACE) ? System::RaceManager::spInstance->timer : mFrame;
  EGG::Vector3f distance = colInfo->distance;
  f32 angle = calcAngleInline(time, -distance.z / mSize.z);
  f32 sin, cos;
  sinCosRad(&sin, &cos, angle);
  otherPos.set(distance.y * cos + (getPositionX() - (0.5f * mSize.y) * sin),
    0.5f * mSize.y + getPositionY() - (0.5f * mSize.y) * cos - distance.y * sin,
    distance.z + getPositionZ());
  otherDir.set(sin, cos, 0.0f);
}

// Not used, so the name is only a guess from the formula
f32 ObjTwistedWay::calcStretch(const EGG::Vector3f& pos, f32 angle) const {
  f32 cos = cosRad(angle);
  return 1.0f + (pos.z * atanRad(angle) - 1.0f / cos);
}

template <class Info>
bool ObjTwistedWay::checkFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask,
                                  Info* colInfo, u32* typeMaskOut, u32 start) {
  EGG::Vector3f relPos = VEC3_sub(pos, mPosition);
  if (__fabsf(relPos.z) > mSize.z || __fabsf(relPos.x) > 2.0f * mSize.x) {
    return false;
  }
  f32 time = start + (System::RaceManager::spInstance->isAtLeastStage(System::RACE) ? System::RaceManager::spInstance->timer : mFrame);
  bool isHit = false;
  f32 angle = 0.0f;
  if (System::RaceManager::spInstance->isAtLeastStage(System::RACE)) {
    angle = calcAngleInline(time, -relPos.z / mSize.z);
  }
  EGG::Vector3f offset;
  EGG::Vector3f normal;
  Distance dist;
  KColType surface = COL_TYPE_WALL;
  if (typeMask & KCL_TYPE_BIT(surface)) {
    clear(&offset);
    clear(&normal);
    dist.value = 0.0f;
    if (calcSides(relPos, radius, angle, offset, normal, dist.value)) {
      if (colInfo) {
        updateInfo(colInfo, dist.value, offset, normal, surface);
      }
      if (typeMaskOut) {
        Field::pushCollisionEntry(dist.value, typeMaskOut, KCL_TYPE_BIT(surface), surface);
      }
      isHit = true;
    } else if (calcPole(relPos, radius, calcAngleInline(time, 0.0f), offset, normal, dist.value)) {
      if (colInfo) {
        updateInfoByPointer(colInfo, dist.value, offset, normal, surface);
      }
      if (typeMaskOut) {
        Field::pushCollisionEntry(dist.value, typeMaskOut, KCL_TYPE_BIT(surface), surface);
      }
      isHit = true;
    }
  }
  surface = COL_TYPE_ROAD;
  if (typeMask & KCL_TYPE_BIT(surface)) {
    if (colInfo) {
      // Only one drivable object at a time can carry a kart
      Field::DrivableColInfo* drivableColInfo = getDrivableColInfo(colInfo);
      if (drivableColInfo && (isSameDrivable(drivableColInfo->hasDrivable(), drivableColInfo, this) || drivableColInfo->hasDrivable())) {
        return false;
      }
    }
    clear(&offset);
    clear(&normal);
    dist.value = 0.0f;
    if (calcFloor(relPos, radius, angle, offset, normal, dist.value)) {
      if (colInfo) {
        updateInfoByPointer(colInfo, dist.value, offset, normal, surface);
        if (getDrivableColInfo(colInfo)) {
          getDrivableColInfo(colInfo)->set(this, dist.value);
        }
      }
      if (typeMaskOut) {
        Field::pushCollisionEntry(dist.value, typeMaskOut, KCL_TYPE_BIT(surface), surface);
        Field::setCurrentColVariant(typeMaskOut, 2);
        if (__fabsf(relPos.z) < 0.6 * mSize.z) {
          Field::setCurrentColTrickable(typeMaskOut, 1);
        }
      }
      isHit = true;
    }
  }
  return isHit;
}

template <class Info>
bool ObjTwistedWay::checkFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask,
                              Info* colInfo, u32* typeMaskOut, u32 start) {
  EGG::Vector3f relPos = VEC3_sub(pos, mPosition);
  if (__fabsf(relPos.z) > mSize.z || __fabsf(relPos.x) > 2.0f * mSize.x) {
    return false;
  }
  f32 time = start + (System::RaceManager::spInstance->isAtLeastStage(System::RACE) ? System::RaceManager::spInstance->timer : mFrame);
  bool isHit = false;
  f32 angle = 0.0f;
  if (System::RaceManager::spInstance->isAtLeastStage(System::RACE)) {
    angle = calcAngleInline(time, -relPos.z / mSize.z);
  }
  EGG::Vector3f offset;
  EGG::Vector3f normal;
  Distance dist;
  KColType surface = COL_TYPE_WALL;
  if (typeMask & KCL_TYPE_BIT(surface)) {
    clear(&offset);
    clear(&normal);
    dist.value = 0.0f;
    if (calcSides(relPos, radius, angle, offset, normal, dist.value)) {
      if (colInfo) {
        updateInfo(colInfo, dist.value, offset, normal, surface);
      }
      if (typeMaskOut) {
        *typeMaskOut |= KCL_TYPE_BIT(surface);
      }
      isHit = true;
    } else if (calcPole(relPos, radius, calcAngleInline(time, 0.0f), offset, normal, dist.value)) {
      if (colInfo) {
        updateInfoByPointer(colInfo, dist.value, offset, normal, surface);
      }
      if (typeMaskOut) {
        *typeMaskOut |= KCL_TYPE_BIT(surface);
      }
      isHit = true;
    }
  }
  surface = COL_TYPE_ROAD;
  if (typeMask & KCL_TYPE_BIT(surface)) {
    if (colInfo) {
      // Only one drivable object at a time can carry a kart
      Field::DrivableColInfo* drivableColInfo = getDrivableColInfo(colInfo);
      if (drivableColInfo && (isSameDrivable(drivableColInfo->hasDrivable(), drivableColInfo, this) || drivableColInfo->hasDrivable())) {
        return false;
      }
    }
    clear(&offset);
    clear(&normal);
    dist.value = 0.0f;
    if (calcFloor(relPos, radius, angle, offset, normal, dist.value)) {
      if (colInfo) {
        updateInfoByPointer(colInfo, dist.value, offset, normal, surface);
        if (getDrivableColInfo(colInfo)) {
          getDrivableColInfo(colInfo)->set(this, dist.value);
        }
      }
      if (typeMaskOut) {
        *typeMaskOut |= KCL_TYPE_BIT(surface);
      }
      isHit = true;
    }
  }
  return isHit;
}

template <class Info>
bool ObjTwistedWay::checkPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask,
                                     Info* colInfo, u32* typeMaskOut, u32 start) {
  EGG::Vector3f relPos = VEC3_sub(pos, mPosition);
  if (__fabsf(relPos.z) > mSize.z || __fabsf(relPos.x) > 2.0f * mSize.x) {
    return false;
  }
  f32 time = start + (System::RaceManager::spInstance->isAtLeastStage(System::RACE) ? System::RaceManager::spInstance->timer : mFrame);
  bool isHit = false;
  f32 angle = 0.0f;
  if (System::RaceManager::spInstance->isAtLeastStage(System::RACE)) {
    angle = calcAngleInline(time, -relPos.z / mSize.z);
  }
  EGG::Vector3f offset;
  EGG::Vector3f normal;
  Distance dist;
  KColType surface = COL_TYPE_WALL;
  if (typeMask & KCL_TYPE_BIT(surface)) {
    clear(&offset);
    clear(&normal);
    dist.value = 0.0f;
    if (calcSides(relPos, radius, angle, offset, normal, dist.value)) {
      if (colInfo) {
        updateInfo(colInfo, dist.value, offset, normal, surface);
      }
      if (typeMaskOut) {
        Field::pushCollisionEntry(dist.value, typeMaskOut, KCL_TYPE_BIT(surface), surface);
      }
      isHit = true;
    } else if (calcPole(relPos, radius, calcAngleInline(time, 0.0f), offset, normal, dist.value)) {
      if (colInfo) {
        updateInfoByPointer(colInfo, dist.value, offset, normal, surface);
      }
      if (typeMaskOut) {
        Field::pushCollisionEntry(dist.value, typeMaskOut, KCL_TYPE_BIT(surface), surface);
      }
      isHit = true;
    }
  }
  surface = COL_TYPE_ROAD;
  if (typeMask & KCL_TYPE_BIT(surface)) {
    if (colInfo) {
      // Only one drivable object at a time can carry a kart
      Field::DrivableColInfo* drivableColInfo = getDrivableColInfo(colInfo);
      if (drivableColInfo && (isSameDrivable(drivableColInfo->hasDrivable(), drivableColInfo, this) || drivableColInfo->hasDrivable())) {
        return false;
      }
    }
    clear(&offset);
    clear(&normal);
    dist.value = 0.0f;
    if (calcFloor(relPos, radius, angle, offset, normal, dist.value)) {
      if (colInfo) {
        updateInfoByPointer(colInfo, dist.value, offset, normal, surface);
        if (getDrivableColInfo(colInfo)) {
          getDrivableColInfo(colInfo)->set(this, dist.value);
        }
      }
      if (typeMaskOut) {
        Field::pushCollisionEntry(dist.value, typeMaskOut, KCL_TYPE_BIT(surface), surface);
        Field::setCurrentColVariant(typeMaskOut, 2);
        if (__fabsf(relPos.z) < 0.6 * mSize.z) {
          Field::setCurrentColTrickable(typeMaskOut, 1);
        }
      }
      isHit = true;
    }
  }
  return isHit;
}

template <class Info>
bool ObjTwistedWay::checkPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask,
                                 Info* colInfo, u32* typeMaskOut, u32 start) {
  EGG::Vector3f relPos = VEC3_sub(pos, mPosition);
  if (__fabsf(relPos.z) > mSize.z || __fabsf(relPos.x) > 2.0f * mSize.x) {
    return false;
  }
  f32 time = start + (System::RaceManager::spInstance->isAtLeastStage(System::RACE) ? System::RaceManager::spInstance->timer : mFrame);
  bool isHit = false;
  f32 angle = 0.0f;
  if (System::RaceManager::spInstance->isAtLeastStage(System::RACE)) {
    angle = calcAngleInline(time, -relPos.z / mSize.z);
  }
  EGG::Vector3f offset;
  EGG::Vector3f normal;
  Distance dist;
  KColType surface = COL_TYPE_WALL;
  if (typeMask & KCL_TYPE_BIT(surface)) {
    clear(&offset);
    clear(&normal);
    dist.value = 0.0f;
    if (calcSides(relPos, radius, angle, offset, normal, dist.value)) {
      if (colInfo) {
        updateInfo(colInfo, dist.value, offset, normal, surface);
      }
      if (typeMaskOut) {
        *typeMaskOut |= KCL_TYPE_BIT(surface);
      }
      isHit = true;
    } else if (calcPole(relPos, radius, calcAngleInline(time, 0.0f), offset, normal, dist.value)) {
      if (colInfo) {
        updateInfoByPointer(colInfo, dist.value, offset, normal, surface);
      }
      if (typeMaskOut) {
        *typeMaskOut |= KCL_TYPE_BIT(surface);
      }
      isHit = true;
    }
  }
  surface = COL_TYPE_ROAD;
  if (typeMask & KCL_TYPE_BIT(surface)) {
    if (colInfo) {
      // Only one drivable object at a time can carry a kart
      Field::DrivableColInfo* drivableColInfo = getDrivableColInfo(colInfo);
      if (drivableColInfo && (isSameDrivable(drivableColInfo->hasDrivable(), drivableColInfo, this) || drivableColInfo->hasDrivable())) {
        return false;
      }
    }
    clear(&offset);
    clear(&normal);
    dist.value = 0.0f;
    if (calcFloor(relPos, radius, angle, offset, normal, dist.value)) {
      if (colInfo) {
        updateInfoByPointer(colInfo, dist.value, offset, normal, surface);
        if (getDrivableColInfo(colInfo)) {
          getDrivableColInfo(colInfo)->set(this, dist.value);
        }
      }
      if (typeMaskOut) {
        *typeMaskOut |= KCL_TYPE_BIT(surface);
      }
      isHit = true;
    }
  }
  return isHit;
}
