// The climbing net of DK Summit. It bounces up and down while karts drive up on it.
// Collision formula cross-checked with Kinoko (MIT, Copyright (c) 2022-2026 vabold), field/obj/ObjectAmi.cc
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

static const s32 JOINT_COUNT = 24;
#define JOINT_DISTANCE 600.0f

static inline f32 sinRad(f32 angle) { return nw4r::math::SinFIdx(40.743664f * angle); }
static inline f32 cosRad(f32 angle) { return nw4r::math::CosFIdx(40.743664f * angle); }

static f32 sBoostJoints;             // number of joints at the end that act as a boost ramp
static u16 sIsSticky;                // whether the net pulls karts down
static f32 sPhaseShift;              // how much later the far end moves
static f32 sHalfPeriod = 35.0f;      // frames
static f32 sBounceHeight = 550.0f;
static f32 sSlope = 910.0f;

static inline void setTranslate(nw4r::g3d::ResNode& node, const EGG::Vector3f& translate) {
  node.SetTranslate(translate.x, translate.y, translate.z);
}

static inline void clear(nw4r::math::VEC3* vector) { vector->x = vector->y = vector->z = 0.0f; }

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

static inline void updateMovement(Field::ColInfoPartial* colInfo, f32 dist, const EGG::Vector3f& movement) {}
static inline void updateMovement(Field::ColInfo* colInfo, f32 dist, const EGG::Vector3f& movement) {
  bool isCloser;
  if (dist > colInfo->_50) {
    colInfo->_50 = dist;
    isCloser = true;
  } else {
    isCloser = false;
  }
  if (isCloser) {
    colInfo->_3c = movement;
  }
}

class ObjAmi : public GeoObj::ObjDrivable {
public:
  explicit ObjAmi(const System::MapdataGeoObj& gobj);
  virtual ~ObjAmi() {}

  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void loadCollision() {}
  virtual void updateCollision() {}
  virtual void updateCurrentCollisionScale() {}
  virtual f32 getCollisionDiameter() const { return 15000.0f; }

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
  f32 calcHeight(s32 time, f32 z);
  bool calcCollision(const EGG::Vector3f& pos, f32 radius, s32 time, EGG::Vector3f& offset, EGG::Vector3f& normal,
                     f32& dist);
  f32 calcBounce(f32 phase);

  f32 getPositionX() const { return mPosition.x; }
  f32 getPositionY() const { return mPosition.y; }
  f32 getPositionZ() const { return mPosition.z; }
  f32 calcHeightAtPhase(f32 phase, s32 time) const {
    f32 shift = sPhaseShift;
    return sBounceHeight * sinRad(phase / 2.0f) * sinRad(phase * shift + 3.1415927f * time / sHalfPeriod) - sSlope * phase;
  }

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

  f32 _ac;                     // radians. Not used
  EGG::Vector3f mSize;         // 0xb0
  u32 mJointIds[JOINT_COUNT];  // 0xbc
};
static_assert(sizeof(ObjAmi) == 0x11c);

ObjAmi::ObjAmi(const System::MapdataGeoObj& gobj) : ObjDrivable(gobj) {
  0.0f;
  _ac = 0.05235988f;
  mSize.set(2600.0f, 2000.0f, 13800.0f);
}

void ObjAmi::onStart() {
  for (s32 i = 0; i < JOINT_COUNT; i++) {
    char name[10];
    snprintf(name, sizeof(name), "joint%d", i + 1);
    mJointIds[i] = getResMdl().GetResNode(name).GetID();
  }
}

void ObjAmi::update() {
  bool isRacing = System::RaceManager::spInstance->isAtLeastStage(System::RACE);
  f32 time = isRacing ? System::RaceManager::spInstance->timer : 0;
  for (s32 i = 0; i < JOINT_COUNT; i++) {
    nw4r::g3d::ResNode node = getResMdl().GetResNode(mJointIds[i]);
    f32 z = JOINT_DISTANCE * i;
    f32 height = calcHeight(time, z);
    setTranslate(node, EGG::Vector3f(JOINT_DISTANCE * i, height, 0.0f));
  }
}

f32 ObjAmi::calcHeight(s32 time, f32 z) {
  f32 phase = 3.1415927f * (2.0f * z) / mSize.z;
  return calcHeightAtPhase(phase, time);
}

__declspec(noinline) bool ObjAmi::calcCollision(const EGG::Vector3f& pos, f32 radius, s32 time, EGG::Vector3f& offset,
                           EGG::Vector3f& normal, f32& dist) {
  f32 depth = radius - (pos.y - calcHeight(time, pos.z));
  if (0.0f < depth && depth < 600.0f) {
    if (300.0f < depth) {
      depth *= 0.2;
    }
    // The slope at this place is calculated, but the net always reports the same one
    f32 phase = 3.1415927f * (2.0f * pos.z) / mSize.z;
    f32 shift = sPhaseShift;
    f32 slope = sBounceHeight * sinRad(phase / 2.0f) * sinRad(phase * shift + 3.1415927f * time / sHalfPeriod);
    slope += sBounceHeight * sinRad(phase / 2.0f) * cosRad(phase * shift + 3.1415927f * time / sHalfPeriod);
    normal.set(0.0f, 1.5f, -0.5f);
    normal.normalise2();
    offset = Vec3_scale(normal, depth);
    dist = depth;
    return true;
  }
  return false;
}

f32 ObjAmi::calcBounce(f32 phase) { return sBounceHeight * sinRad(phase / 2.0f); }

void ObjAmi::calcOtherEntityDistance(Field::DrivableColInfo* colInfo, const EGG::Vector3f& otherPos) {
  colInfo->distance = VEC3_sub(otherPos, mPosition);
  colInfo->flags |= Field::DrivableColInfo::FLAG_CARRY_AND_TURN;
}

void ObjAmi::updateOtherEntityPosWithRot(Field::DrivableColInfo* colInfo, EGG::Vector3f& otherPos,
                                         EGG::Vector3f& otherDir) {
  EGG::Vector3f distance = colInfo->distance;
  f32 z = distance.z;
  f32 phase = 3.1415927f * (2.0f * z) / mSize.z;
  f32 height = calcHeightAtPhase(phase, System::RaceManager::spInstance->timer);
  otherPos.set(distance.x + getPositionX(), getPositionY() - height, distance.z + getPositionZ());
  otherDir = RKSystem_ey;
}

template <class Info>
bool ObjAmi::checkFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                                 u32* typeMaskOut, u32 start) {
  EGG::Vector3f relPos = VEC3_sub(pos, mPosition);
  relPos.z *= -1.0f;
  if (0.0f > relPos.z || relPos.z > mSize.z || __fabsf(relPos.x) > mSize.x) {
    return false;
  }
  bool isHit = false;
  f32 time = start + System::RaceManager::spInstance->timer;
  if (typeMask & KCL_TYPE_FLOOR) {
    KColType surface = COL_TYPE_ROTATING_ROAD;
    if (colInfo) {
      // Only one drivable object at a time can carry a kart
      Field::DrivableColInfo* drivableColInfo = getDrivableColInfo(colInfo);
      if (drivableColInfo && (drivableColInfo->isDrivable(this) || drivableColInfo->hasDrivable())) {
        return false;
      }
    }
    EGG::Vector3f offset;
    EGG::Vector3f normal;
    f32 dist;
    clear(&offset);
    clear(&normal);
    dist = 0.0f;
    if (calcCollision(relPos, radius, time, offset, normal, dist)) {
      if (colInfo) {
        updateInfo(colInfo, dist, offset, normal, surface);
        if (getDrivableColInfo(colInfo)) {
          getDrivableColInfo(colInfo)->set(this, dist);
        }
      }
      if (typeMaskOut) {
        Field::pushCollisionEntry(dist, typeMaskOut, KCL_TYPE_BIT(surface), surface);
        Field::setCurrentColVariant(typeMaskOut, 0);
        Field::setCurrentColTrickable(typeMaskOut, 1);
        if (relPos.z > mSize.z - JOINT_DISTANCE * sBoostJoints) {
          Field::pushCollisionEntry(dist, typeMaskOut, KCL_TYPE_BIT(COL_TYPE_BOOST_RAMP), COL_TYPE_BOOST_RAMP);
        } else if (sIsSticky) {
          if (colInfo) {
            updateMovement(colInfo, dist, Vec3_scale(RKSystem_ey, -200.0f));
          }
          Field::pushCollisionEntry(dist, typeMaskOut, KCL_TYPE_BIT(COL_TYPE_STICKY_ROAD), COL_TYPE_STICKY_ROAD);
        }
      }
      isHit = true;
    }
  }
  return isHit;
}

template <class Info>
bool ObjAmi::checkFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                             u32* typeMaskOut, u32 start) {
  EGG::Vector3f relPos = VEC3_sub(pos, mPosition);
  relPos.z *= -1.0f;
  if (0.0f > relPos.z || relPos.z > mSize.z || __fabsf(relPos.x) > mSize.x) {
    return false;
  }
  bool isHit = false;
  f32 time = start + System::RaceManager::spInstance->timer;
  if (typeMask & KCL_TYPE_FLOOR) {
    KColType surface = COL_TYPE_ROTATING_ROAD;
    if (colInfo) {
      // Only one drivable object at a time can carry a kart
      Field::DrivableColInfo* drivableColInfo = getDrivableColInfo(colInfo);
      if (drivableColInfo && (drivableColInfo->isDrivable(this) || drivableColInfo->hasDrivable())) {
        return false;
      }
    }
    EGG::Vector3f offset;
    EGG::Vector3f normal;
    f32 dist;
    clear(&offset);
    clear(&normal);
    dist = 0.0f;
    if (calcCollision(relPos, radius, time, offset, normal, dist)) {
      if (colInfo) {
        updateInfo(colInfo, dist, offset, normal, surface);
        if (getDrivableColInfo(colInfo)) {
          getDrivableColInfo(colInfo)->set(this, dist);
        }
      }
      if (typeMaskOut) {
        *typeMaskOut |= KCL_TYPE_BIT(surface);
        if (relPos.z > mSize.z - JOINT_DISTANCE * sBoostJoints) {
          *typeMaskOut |= KCL_TYPE_BIT(COL_TYPE_BOOST_RAMP);
        } else if (sIsSticky) {
          if (colInfo) {
            updateMovement(colInfo, dist, Vec3_scale(RKSystem_ey, -200.0f));
          }
          *typeMaskOut |= KCL_TYPE_BIT(COL_TYPE_STICKY_ROAD);
        }
      }
      isHit = true;
    }
  }
  return isHit;
}

template <class Info>
bool ObjAmi::checkPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                                    u32* typeMaskOut, u32 start) {
  EGG::Vector3f relPos = VEC3_sub(pos, mPosition);
  relPos.z *= -1.0f;
  if (0.0f > relPos.z || relPos.z > mSize.z || __fabsf(relPos.x) > mSize.x) {
    return false;
  }
  bool isHit = false;
  f32 time = start + System::RaceManager::spInstance->timer;
  if (typeMask & KCL_TYPE_FLOOR) {
    KColType surface = COL_TYPE_ROTATING_ROAD;
    if (colInfo) {
      // Only one drivable object at a time can carry a kart
      Field::DrivableColInfo* drivableColInfo = getDrivableColInfo(colInfo);
      if (drivableColInfo && (drivableColInfo->isDrivable(this) || drivableColInfo->hasDrivable())) {
        return false;
      }
    }
    EGG::Vector3f offset;
    EGG::Vector3f normal;
    f32 dist;
    clear(&offset);
    clear(&normal);
    dist = 0.0f;
    if (calcCollision(relPos, radius, time, offset, normal, dist)) {
      if (colInfo) {
        updateInfo(colInfo, dist, offset, normal, surface);
        if (getDrivableColInfo(colInfo)) {
          getDrivableColInfo(colInfo)->set(this, dist);
        }
      }
      if (typeMaskOut) {
        Field::pushCollisionEntry(dist, typeMaskOut, KCL_TYPE_BIT(surface), surface);
        Field::setCurrentColVariant(typeMaskOut, 0);
        Field::setCurrentColTrickable(typeMaskOut, 1);
        if (relPos.z > mSize.z - JOINT_DISTANCE * sBoostJoints) {
          Field::pushCollisionEntry(dist, typeMaskOut, KCL_TYPE_BIT(COL_TYPE_BOOST_RAMP), COL_TYPE_BOOST_RAMP);
        } else if (sIsSticky) {
          if (colInfo) {
            updateMovement(colInfo, dist, Vec3_scale(RKSystem_ey, -200.0f));
          }
          Field::pushCollisionEntry(dist, typeMaskOut, KCL_TYPE_BIT(COL_TYPE_STICKY_ROAD), COL_TYPE_STICKY_ROAD);
        }
      }
      isHit = true;
    }
  }
  return isHit;
}

template <class Info>
bool ObjAmi::checkPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                                u32* typeMaskOut, u32 start) {
  EGG::Vector3f relPos = VEC3_sub(pos, mPosition);
  relPos.z *= -1.0f;
  if (0.0f > relPos.z || relPos.z > mSize.z || __fabsf(relPos.x) > mSize.x) {
    return false;
  }
  bool isHit = false;
  f32 time = start + System::RaceManager::spInstance->timer;
  if (typeMask & KCL_TYPE_FLOOR) {
    KColType surface = COL_TYPE_ROTATING_ROAD;
    if (colInfo) {
      // Only one drivable object at a time can carry a kart
      Field::DrivableColInfo* drivableColInfo = getDrivableColInfo(colInfo);
      if (drivableColInfo && (drivableColInfo->isDrivable(this) || drivableColInfo->hasDrivable())) {
        return false;
      }
    }
    EGG::Vector3f offset;
    EGG::Vector3f normal;
    f32 dist;
    clear(&offset);
    clear(&normal);
    dist = 0.0f;
    if (calcCollision(relPos, radius, time, offset, normal, dist)) {
      if (colInfo) {
        updateInfo(colInfo, dist, offset, normal, surface);
        if (getDrivableColInfo(colInfo)) {
          getDrivableColInfo(colInfo)->set(this, dist);
        }
      }
      if (typeMaskOut) {
        *typeMaskOut |= KCL_TYPE_BIT(surface);
        if (relPos.z > mSize.z - JOINT_DISTANCE * sBoostJoints) {
          *typeMaskOut |= KCL_TYPE_BIT(COL_TYPE_BOOST_RAMP);
        } else if (sIsSticky) {
          if (colInfo) {
            updateMovement(colInfo, dist, Vec3_scale(RKSystem_ey, -200.0f));
          }
          *typeMaskOut |= KCL_TYPE_BIT(COL_TYPE_STICKY_ROAD);
        }
      }
      isHit = true;
    }
  }
  return isHit;
}
