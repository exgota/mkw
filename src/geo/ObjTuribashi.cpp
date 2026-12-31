// The wooden suspension bridge of DK's Jungle Parkway. It swings from side to side around its long axis.
// Class layout and some names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Objects/KCL/DKturibashiGCc.hpp
// Collision formula cross-checked with Kinoko (MIT, Copyright (c) 2022-2026 vabold), field/obj/ObjectTuribashi.cc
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

static const s32 JOINT_COUNT = 37;

static inline f32 sinRad(f32 angle) { return nw4r::math::SinFIdx(40.743664f * angle); }
static inline f32 cosRad(f32 angle) { return nw4r::math::CosFIdx(40.743664f * angle); }
static inline void sinCosRad(f32* sin, f32* cos, f32 angle) { nw4r::math::SinCosFIdx(sin, cos, 40.743664f * angle); }
static inline f32 radToDeg(f32 angle) { return 180.0f * angle / 3.1415927f; }

static f32 sPhaseShift = 0.7f;       // how far the two ends are apart in the swing
static f32 sSwingAngle = 0.12f;      // radians
static f32 sAxisHeight = -0.5f;      // height of the axis the bridge turns around, in bridge heights
static s16 sSwingPeriod = 160;       // frames
static f32 sWidthScale = 0.8f;
static f32 sSlope = 0.156f;
static f32 sPlankOffset = 25.0f;
static f32 sPlankHeight = 30.0f;

/// Whether the kart already stands on this very object
static inline bool isSameDrivable(u32 hasDrivable, const Field::DrivableColInfo* info, const GeoObj::ObjDrivable* object) {
  return hasDrivable && info->drivable == object;
}

struct Distance {
  f32 value;
};

static inline void clear(nw4r::math::VEC3* vector) { vector->x = vector->y = vector->z = 0.0f; }

static inline f32 absolute(f32 value) { return __fabsf(value); }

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

class ObjTuribashi : public GeoObj::ObjDrivable {
public:
  explicit ObjTuribashi(const System::MapdataGeoObj& gobj);
  virtual ~ObjTuribashi() {}

  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void loadCollision() {}
  virtual void updateCollision() {}
  virtual void updateCurrentCollisionScale() {}
  virtual void loadAnimations() {}
  virtual f32 getCollisionDiameter() const { return 100.0f + mSize.z; }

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
    time = time % sSwingPeriod * 2;
    f32 turn = 3.1415927f * time / sSwingPeriod;
    f32 start = phase - 1.0f;
    f32 end = 1.0f + phase;
    f32 swing = sinRad(turn + sPhaseShift * phase);
    return sSwingAngle * (end * (end * (start * (start * swing))));
  }
  bool calcCollision(const EGG::Vector3f& pos, f32 radius, f32 angle, EGG::Vector3f& offset, EGG::Vector3f& normal,
                     f32& dist) const;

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

  f32 mSwingRange;             // 0xac, radians. Not used
  EGG::Vector3f mSize;         // 0xb0, half the length along z
  u32 mJointIds[JOINT_COUNT];  // 0xbc
};
static_assert(sizeof(ObjTuribashi) == 0x150);

ObjTuribashi::ObjTuribashi(const System::MapdataGeoObj& gobj) : ObjDrivable(gobj) {
  0.0f;
  mSwingRange = 0.05235988f;
  mSize = EGG::Vector3f(517.3400000000004 * sWidthScale, 2000.0f, 7243.32f);
}

void ObjTuribashi::onStart() {
  nw4r::g3d::ResNode node = getResMdl().GetResNode(getResMdl().GetResNode("DKturibashiGC").GetID());
  node.SetScale(sWidthScale, 1.0f, 1.0f);
  for (s32 i = 0; i < JOINT_COUNT; i++) {
    char name[10];
    snprintf(name, sizeof(name), "joint0%d", i + 1);
    mJointIds[i] = getResMdl().GetResNode(name).GetID();
  }
}

void ObjTuribashi::update() {
  bool isRacing = System::RaceManager::spInstance->isAtLeastStage(System::RACE);
  f32 time = isRacing ? System::RaceManager::spInstance->timer : 0;
  for (s32 i = 1; i < JOINT_COUNT; i++) {
    f32 phase = -1.0f + 2.0f * (i + 1) / 38.0f;
    f32 angle = calcAngle(time, phase);
    nw4r::g3d::ResNode node = getResMdl().GetResNode(mJointIds[i]);
    node.SetRotate(0.0f, 0.0f, radToDeg(-angle));
  }
}

f32 ObjTuribashi::calcAngle(s32 time, f32 phase) const {
  f32 turn = 3.1415927f * (time % sSwingPeriod * 2) / sSwingPeriod;
  f32 start = phase - 1.0f;
  f32 end = 1.0f + phase;
  f32 swing = sinRad(turn + sPhaseShift * phase);
  return sSwingAngle * (end * (end * (start * (start * swing))));
}

bool ObjTuribashi::calcCollision(const EGG::Vector3f& pos, f32 radius, f32 angle, EGG::Vector3f& offset,
                                 EGG::Vector3f& normal, f32& dist) const {
  f32 sin, cos;
  sinCosRad(&sin, &cos, angle);
  f32 planks = cosRad(0.5f * (3.1415927f * (37.0f * (pos.z / mSize.z))));
  f32 height = absolute(sPlankHeight * planks);
  f32 depth = mSize.y * sAxisHeight + (cos * (-pos.y - mSize.y * sAxisHeight) + (-pos.x * sin + (radius + (height + sPlankOffset) + sSlope * pos.z)));
  if (0.0f < depth && depth < 600.0f) {
    if (300.0f < depth) {
      depth = 0.2 * depth;
    }
    offset = Vec3_fromScale(RKSystem_ey, depth);
    normal.set(sin, cos, 0.0f);
    dist = depth;
    return true;
  }
  return false;
}

void ObjTuribashi::calcOtherEntityDistance(Field::DrivableColInfo* colInfo, const EGG::Vector3f& otherPos) {
  EGG::Vector3f distance = VEC3_sub(otherPos, mPosition);
  f32 angle = calcAngle(System::RaceManager::spInstance->timer, -distance.z / mSize.z);
  f32 sin, cos;
  sinCosRad(&sin, &cos, angle);
  f32 side = distance.x / cos + sin * (0.5f * mSize.y - distance.y);
  distance.x = angle;
  distance.y = side;
  colInfo->distance = distance;
  colInfo->flags |= 0x40;
}

void ObjTuribashi::updateOtherEntityPosWithRot(Field::DrivableColInfo* colInfo, EGG::Vector3f& otherPos,
                                               EGG::Vector3f& otherDir) {
  EGG::Vector3f distance = colInfo->distance;
  f32 angle = calcAngleInline(System::RaceManager::spInstance->timer, -distance.z / mSize.z);
  f32 sin, cos;
  sinCosRad(&sin, &cos, angle);
  otherPos.set(distance.y * cos + (getPositionX() - (0.5f * mSize.y) * sin),
    0.5f * mSize.y + (getPositionY() + (sPlankOffset + sSlope * distance.z)) - (0.5f * mSize.y) * cos - distance.y * sin,
    distance.z + getPositionZ());
  otherDir.set(sin, cos, 0.0f);
}

template <class Info>
bool ObjTuribashi::checkFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                                 u32* typeMaskOut, u32 start) {
  EGG::Vector3f relPos = VEC3_sub(pos, mPosition);
  if (__fabsf(relPos.z) > mSize.z || __fabsf(relPos.x) > 2.0f * mSize.x) {
    return false;
  }
  bool isHit = false;
  f32 time = start + System::RaceManager::spInstance->timer;
  f32 angle = 0.0f;
  if (System::RaceManager::spInstance->isAtLeastStage(System::RACE)) {
    angle = calcAngle(time, -relPos.z / mSize.z);
  }
  KColType surface = COL_TYPE_ROAD;
  if (typeMask & KCL_TYPE_BIT(surface)) {
    if (colInfo) {
      // Only one drivable object at a time can carry a kart
      Field::DrivableColInfo* drivableColInfo = getDrivableColInfo(colInfo);
      if (drivableColInfo && (isSameDrivable(drivableColInfo->hasDrivable(), drivableColInfo, this) || drivableColInfo->hasDrivable())) {
        return false;
      }
    }
    EGG::Vector3f offset;
    EGG::Vector3f normal;
    Distance dist;
    dist.value = 0.0f;
    clear(&offset);
    clear(&normal);
    if (calcCollision(relPos, radius, angle, offset, normal, dist.value)) {
      if (colInfo) {
        updateInfo(colInfo, dist.value, offset, normal, surface);
        if (getDrivableColInfo(colInfo)) {
          getDrivableColInfo(colInfo)->set(this, dist.value);
        }
      }
      if (typeMaskOut) {
        Field::pushCollisionEntry(dist.value, typeMaskOut, KCL_TYPE_BIT(surface), surface);
        Field::setCurrentColVariant(typeMaskOut, 4);
        Field::setCurrentColTrickable(typeMaskOut, 0);
      }
      isHit = true;
    }
  }
  return isHit;
}

template <class Info>
bool ObjTuribashi::checkFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                             u32* typeMaskOut, u32 start) {
  EGG::Vector3f relPos = VEC3_sub(pos, mPosition);
  if (__fabsf(relPos.z) > mSize.z || __fabsf(relPos.x) > 2.0f * mSize.x) {
    return false;
  }
  bool isHit = false;
  f32 time = start + System::RaceManager::spInstance->timer;
  f32 angle = 0.0f;
  if (System::RaceManager::spInstance->isAtLeastStage(System::RACE)) {
    angle = calcAngle(time, -relPos.z / mSize.z);
  }
  KColType surface = COL_TYPE_ROAD;
  if (typeMask & KCL_TYPE_BIT(surface)) {
    if (colInfo) {
      // Only one drivable object at a time can carry a kart
      Field::DrivableColInfo* drivableColInfo = getDrivableColInfo(colInfo);
      if (drivableColInfo && (isSameDrivable(drivableColInfo->hasDrivable(), drivableColInfo, this) || drivableColInfo->hasDrivable())) {
        return false;
      }
    }
    EGG::Vector3f offset;
    EGG::Vector3f normal;
    Distance dist;
    dist.value = 0.0f;
    clear(&offset);
    clear(&normal);
    if (calcCollision(relPos, radius, angle, offset, normal, dist.value)) {
      if (colInfo) {
        updateInfo(colInfo, dist.value, offset, normal, surface);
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
bool ObjTuribashi::checkPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                                    u32* typeMaskOut, u32 start) {
  EGG::Vector3f relPos = VEC3_sub(pos, mPosition);
  if (__fabsf(relPos.z) > mSize.z || __fabsf(relPos.x) > 2.0f * mSize.x) {
    return false;
  }
  bool isHit = false;
  f32 time = start + System::RaceManager::spInstance->timer;
  f32 angle = 0.0f;
  if (System::RaceManager::spInstance->isAtLeastStage(System::RACE)) {
    angle = calcAngle(time, -relPos.z / mSize.z);
  }
  KColType surface = COL_TYPE_ROAD;
  if (typeMask & KCL_TYPE_BIT(surface)) {
    if (colInfo) {
      // Only one drivable object at a time can carry a kart
      Field::DrivableColInfo* drivableColInfo = getDrivableColInfo(colInfo);
      if (drivableColInfo && (isSameDrivable(drivableColInfo->hasDrivable(), drivableColInfo, this) || drivableColInfo->hasDrivable())) {
        return false;
      }
    }
    EGG::Vector3f offset;
    EGG::Vector3f normal;
    Distance dist;
    dist.value = 0.0f;
    clear(&offset);
    clear(&normal);
    if (calcCollision(relPos, radius, angle, offset, normal, dist.value)) {
      if (colInfo) {
        updateInfo(colInfo, dist.value, offset, normal, surface);
        if (getDrivableColInfo(colInfo)) {
          getDrivableColInfo(colInfo)->set(this, dist.value);
        }
      }
      if (typeMaskOut) {
        Field::pushCollisionEntry(dist.value, typeMaskOut, KCL_TYPE_BIT(surface), surface);
        Field::setCurrentColVariant(typeMaskOut, 4);
        Field::setCurrentColTrickable(typeMaskOut, 0);
      }
      isHit = true;
    }
  }
  return isHit;
}

template <class Info>
bool ObjTuribashi::checkPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                                u32* typeMaskOut, u32 start) {
  EGG::Vector3f relPos = VEC3_sub(pos, mPosition);
  if (__fabsf(relPos.z) > mSize.z || __fabsf(relPos.x) > 2.0f * mSize.x) {
    return false;
  }
  bool isHit = false;
  f32 time = start + System::RaceManager::spInstance->timer;
  f32 angle = 0.0f;
  if (System::RaceManager::spInstance->isAtLeastStage(System::RACE)) {
    angle = calcAngle(time, -relPos.z / mSize.z);
  }
  KColType surface = COL_TYPE_ROAD;
  if (typeMask & KCL_TYPE_BIT(surface)) {
    if (colInfo) {
      // Only one drivable object at a time can carry a kart
      Field::DrivableColInfo* drivableColInfo = getDrivableColInfo(colInfo);
      if (drivableColInfo && (isSameDrivable(drivableColInfo->hasDrivable(), drivableColInfo, this) || drivableColInfo->hasDrivable())) {
        return false;
      }
    }
    EGG::Vector3f offset;
    EGG::Vector3f normal;
    Distance dist;
    dist.value = 0.0f;
    clear(&offset);
    clear(&normal);
    if (calcCollision(relPos, radius, angle, offset, normal, dist.value)) {
      if (colInfo) {
        updateInfo(colInfo, dist.value, offset, normal, surface);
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
