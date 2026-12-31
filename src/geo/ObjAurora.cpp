// The wavy piece of road after the first turn of Rainbow Road. The waves get shorter as the race goes on.
// Collision formula cross-checked with Kinoko (MIT, Copyright (c) 2022-2026 vabold), field/obj/ObjectAurora.cc
#pragma legacy_struct_alignment off
#include <egg/math/eggMath.hpp>
#include <nw4r/math/mathTriangular.hpp>

#include "field/KCollision.hpp"
#include "field/CollisionEntries.hpp"
#include "field/CollisionInfo.hpp"
#include "field/DrivableColInfo.hpp"
#include "geo/ObjDrivable.hpp"
#include "model/AnmDirector.hpp"

extern "C" const EGG::Vector3f RKSystem_ey;
extern "C" int snprintf(char* buffer, size_t size, const char* format, ...);

namespace Field {

// Defined in a header of the original, so its constant comes first in this file
__declspec(weak) EGG::Vector3f getColumn(const EGG::Matrix34f& mtx, int column) __attribute__((never_inline));
__declspec(weak) EGG::Vector3f getColumn(const EGG::Matrix34f& mtx, int column) {
  0.0f;
  return EGG::Vector3f(mtx.mtx[0][column], mtx.mtx[1][column], mtx.mtx[2][column]);
}

} // namespace Field

using namespace Field;

static const s32 JOINT_COUNT = 37;
#define JOINT_DISTANCE 416.66f
#define BOOST_JOINT_DISTANCE 600.0f

static inline f32 sinRad(f32 angle) { return nw4r::math::SinFIdx(40.743664f * angle); }
static inline f32 cosRad(f32 angle) { return nw4r::math::CosFIdx(40.743664f * angle); }

static u16 sIsSticky;               // whether the road pulls karts down
static f32 sWaveHeight = 80.0f;
static f32 sHalfWavePeriod = 50.0f;     // frames
static f32 sBoostJoints = 4.0f;     // length of the boost ramp at the end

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

class ObjAurora : public GeoObj::ObjDrivable {
public:
  explicit ObjAurora(const System::MapdataGeoObj& gobj);
  virtual ~ObjAurora() {}

  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void loadCollision() {}
  virtual void updateCollision() {}
  virtual void updateCurrentCollisionScale() {}
  virtual void loadAnimations() {
    const char* names[1] = {getSubFileName()};
    AnmType types[1] = {ANM_TYPE_TEX_SRT};
    u8 blends[1] = {false};
    linkAnimations(names, types, 1, blends);
    mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  }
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
  f32 calcHeight(s32 time, f32 z);
  f32 calcGrowth(s32 time);
  bool calcCollision(const EGG::Vector3f& pos, f32 radius, s32 time, EGG::Vector3f& offset, EGG::Vector3f& normal,
                     f32& dist);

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
  EGG::Vector3f mSize;         // 0xb4
  u32 mJointIds[JOINT_COUNT];  // 0xc0
};
static_assert(sizeof(ObjAurora) == 0x154);

ObjAurora::ObjAurora(const System::MapdataGeoObj& gobj) : ObjDrivable(gobj) {
  _b0 = 0.05235988f;
  mSize.set(2000.0f, 2000.0f, 15000.0f);
}

void ObjAurora::onStart() {
  for (s32 i = 0; i < JOINT_COUNT; i++) {
    char name[10];
    snprintf(name, sizeof(name), "joint%d", i + 2);
    mJointIds[i] = getResMdl().GetResNode(name).GetID();
  }
  linkSound(0);
}

void ObjAurora::update() {
  bool isRacing = System::RaceManager::spInstance->isAtLeastStage(System::RACE);
  f32 time = isRacing ? System::RaceManager::spInstance->timer : mFrame++;
  for (s32 i = 1; i < JOINT_COUNT; i++) {
    nw4r::g3d::ResNode node = getResMdl().GetResNode(mJointIds[i]);
    f32 z = JOINT_DISTANCE * i;
    f32 height = calcHeight(time, z);
    setTranslate(node, EGG::Vector3f(JOINT_DISTANCE * (i + 2), height, 0.0f));
  }
  holdSoundLimited(0x2fb, 0.0f);
}

f32 ObjAurora::calcHeight(s32 time, f32 z) {
  f32 growth = calcGrowth(time);
  f32 phase = 3.1415927f * (2.0f * z) / mSize.z;
  return phase * sWaveHeight * sinRad(phase * growth + 3.1415927f * time / sHalfWavePeriod);
}

// The number of waves is smallest 30 seconds into the race
f32 ObjAurora::calcGrowth(s32 time) {
  f32 seconds = time / 60.0f;
  f32 minutes = (seconds - 30.0f) / 60.0f;
  f32 growth = 1.0f + minutes * minutes;
  return growth < 4.0f ? growth : 4.0f;
}

__declspec(noinline) bool ObjAurora::calcCollision(const EGG::Vector3f& pos, f32 radius, s32 time, EGG::Vector3f& offset,
                           EGG::Vector3f& normal, f32& dist) {
  f32 depth = radius - (pos.y - calcHeight(time, pos.z));
  if (0.0f < depth && depth < 600.0f) {
    if (300.0f < depth) {
      depth *= 0.2f;
    }
    // The slope at this place is calculated, but the road always reports the same one
    f32 growth = calcGrowth(time);
    f32 phase = 3.1415927f * (2.0f * pos.z) / mSize.z;
    f32 sine = sinRad(phase * growth + 3.1415927f * time / sHalfWavePeriod);
    f32 cosine = cosRad(phase * growth + 3.1415927f * time / sHalfWavePeriod);
    f32 steepness = sWaveHeight * (growth * phase);
    normal.set(0.0f, 1.0f, steepness * cosine + sWaveHeight * sine);
    normal.normalise2();
    normal.set(0.0f, 1.0f, 0.0f);
    offset = Vec3_scale(normal, depth);
    dist = depth;
    return true;
  }
  return false;
}

void ObjAurora::calcOtherEntityDistance(Field::DrivableColInfo* colInfo, const EGG::Vector3f& otherPos) {
  colInfo->distance = VEC3_sub(otherPos, mPosition);
  colInfo->flags |= Field::DrivableColInfo::FLAG_CARRY_AND_TURN;
}

void ObjAurora::updateOtherEntityPosWithRot(Field::DrivableColInfo* colInfo, EGG::Vector3f& otherPos,
                                         EGG::Vector3f& otherDir) {
  s32 time = System::RaceManager::spInstance->timer;
  EGG::Vector3f distance = colInfo->distance;
  f32 height = calcHeight(time, distance.z);
  otherPos.set(distance.x + getPositionX(), height + getPositionY(), distance.z + getPositionZ());
  otherDir = RKSystem_ey;
}

template <class Info>
bool ObjAurora::checkFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                                 u32* typeMaskOut, u32 start) {
  EGG::Vector3f relPos = VEC3_sub(pos, mPosition);
  if (0.0f > relPos.z || relPos.z > mSize.z || __fabsf(relPos.x) > mSize.x) {
    return false;
  }
  bool isHit = false;
  f32 time = start + System::RaceManager::spInstance->timer;
  if (typeMask & KCL_TYPE_FLOOR) {
    KColType surface = COL_TYPE_ROAD2;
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
        Field::setCurrentColVariant(typeMaskOut, 7);
        Field::setCurrentColTrickable(typeMaskOut, 1);
        if (relPos.z > mSize.z - BOOST_JOINT_DISTANCE * sBoostJoints) {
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
bool ObjAurora::checkFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                             u32* typeMaskOut, u32 start) {
  EGG::Vector3f relPos = VEC3_sub(pos, mPosition);
  if (0.0f > relPos.z || relPos.z > mSize.z || __fabsf(relPos.x) > mSize.x) {
    return false;
  }
  bool isHit = false;
  f32 time = start + System::RaceManager::spInstance->timer;
  if (typeMask & KCL_TYPE_FLOOR) {
    KColType surface = COL_TYPE_ROAD2;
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
        if (relPos.z > mSize.z - BOOST_JOINT_DISTANCE * sBoostJoints) {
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
bool ObjAurora::checkPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                                    u32* typeMaskOut, u32 start) {
  EGG::Vector3f relPos = VEC3_sub(pos, mPosition);
  if (0.0f > relPos.z || relPos.z > mSize.z || __fabsf(relPos.x) > mSize.x) {
    return false;
  }
  bool isHit = false;
  f32 time = start + System::RaceManager::spInstance->timer;
  if (typeMask & KCL_TYPE_FLOOR) {
    KColType surface = COL_TYPE_ROAD2;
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
        Field::setCurrentColVariant(typeMaskOut, 7);
        Field::setCurrentColTrickable(typeMaskOut, 1);
        if (relPos.z > mSize.z - BOOST_JOINT_DISTANCE * sBoostJoints) {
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
bool ObjAurora::checkPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                                u32* typeMaskOut, u32 start) {
  EGG::Vector3f relPos = VEC3_sub(pos, mPosition);
  if (0.0f > relPos.z || relPos.z > mSize.z || __fabsf(relPos.x) > mSize.x) {
    return false;
  }
  bool isHit = false;
  f32 time = start + System::RaceManager::spInstance->timer;
  if (typeMask & KCL_TYPE_FLOOR) {
    KColType surface = COL_TYPE_ROAD2;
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
        if (relPos.z > mSize.z - BOOST_JOINT_DISTANCE * sBoostJoints) {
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
