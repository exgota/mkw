#pragma once

#include "field/DrivableColInfo.hpp"
#include "field/ObjColManager.hpp"
#include "field/Rail.hpp"
#include "geo/ObjDrivable.hpp"

namespace GeoObj {

/// Drivable object whose collision model is a .kcl file in the course archive.
/// Called ObjectExternKCL in Pulsar. Size 0x104.
class ObjExternKcl : public ObjDrivable {
public:
  explicit ObjExternKcl(const System::MapdataGeoObj& gobj, const char* debugName = nullptr);
  ObjExternKcl(u16 objId, const EGG::Vector3f& position, const EGG::Vector3f& rotation, const EGG::Vector3f& scale);
  ObjExternKcl(const char* name, const EGG::Vector3f& position, const EGG::Vector3f& rotation,
               const EGG::Vector3f& scale, u32 unused);
  virtual ~ObjExternKcl() {}

  virtual void loadCollision();                                             // 0x60
  virtual void updateCollision() { updateCollisionMatrix(0); }              // 0x74
  virtual EGG::Vector3f& getPosition() { return const_cast<EGG::Vector3f&>((const EGG::Vector3f&)mCenter); } // 0x9c
  virtual void updateCurrentCollisionScale() { updateCollisionScale(0); }   // 0xb4
  /// Moves the collision model to where the object is `timeOffset` frames ago. Runs once per frame.
  virtual void updateCollisionMatrix(u32 timeOffset); // 0x120
  virtual void updateCollisionScale(u32 timeOffset);  // 0x124
  virtual void setVelocity(const EGG::Vector3f& velocity) { // 0x128
    mVelocity = velocity;
    mColMgr->setVelocity(velocity);
  }
  virtual const EGG::Matrix34f& getTransformAt(u32 timeOffset) { return getTransform(); } // 0x12c
  virtual f32 getScaleYAt(u32 timeOffset) { return mScale.y; }                            // 0x130
  /// How far the object can move away from its start position
  virtual f32 getMoveRange() { return 0.0f; } // 0x134
  virtual f32 getCollisionDiameter() const { return mRadius + const_cast<ObjExternKcl*>(this)->getMoveRange(); } // 0xa0
  virtual void initCollision();                                             // 0xb8

  virtual bool checkPointPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) { // 0xc0
    if (isEnabled(typeMask, typeMaskOut)) {
      return mColMgr->checkPointPartial(pos, prevPos, typeMask, colInfo, typeMaskOut) &&
             onHit(typeMask, typeMaskOut);
    }
    return false;
  }

  virtual bool checkPointPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) { // 0xc4
    if (isEnabledPush(typeMask, typeMaskOut)) {
      return mColMgr->checkPointPartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut) &&
             onHitPush(typeMask, typeMaskOut);
    }
    return false;
  }

  virtual bool checkPointFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) { // 0xc8
    if (isEnabled(typeMask, typeMaskOut)) {
      return mColMgr->checkPointFull(pos, prevPos, typeMask, colInfo, typeMaskOut) &&
             onHit(typeMask, typeMaskOut);
    }
    return false;
  }

  virtual bool checkPointFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) { // 0xcc
    if (isEnabledPush(typeMask, typeMaskOut)) {
      return mColMgr->checkPointFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut) &&
             onHitPush(typeMask, typeMaskOut);
    }
    return false;
  }

  virtual bool checkSpherePartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) { // 0xd0
    if (!isEnabled(typeMask, typeMaskOut)) {
      return false;
    }
    updateCollisionScale(start);
    updateCollisionMatrix(start);
    return mColMgr->checkSpherePartial(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) &&
           onHit(typeMask, typeMaskOut);
  }

  virtual bool checkSpherePartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) { // 0xd4
    if (!isEnabledPush(typeMask, typeMaskOut)) {
      return false;
    }
    updateCollisionScale(start);
    updateCollisionMatrix(start);
    return mColMgr->checkSpherePartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) &&
           onHitPush(typeMask, typeMaskOut);
  }

  virtual bool checkSphereFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) { // 0xd8
    if (!isEnabled(typeMask, typeMaskOut)) {
      return false;
    }
    updateCollisionScale(start);
    updateCollisionMatrix(start);
    return mColMgr->checkSphereFull(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) &&
           onHit(typeMask, typeMaskOut);
  }

  virtual bool checkSphereFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) { // 0xdc
    return checkSphereFullPushImpl(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }

  virtual void narrowScopeLocal(const EGG::Vector3f& pos, f32 radius, u32 typeMask, u32 unused) { // 0xe0
    mColMgr->narrowScopeLocal(pos, typeMask, radius, unused);
  }

  virtual bool checkPointCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) { // 0xe4
    if (isEnabled(typeMask, typeMaskOut)) {
      return mColMgr->checkPointCachedPartial(pos, prevPos, typeMask, colInfo, typeMaskOut) &&
             onHit(typeMask, typeMaskOut);
    }
    return false;
  }

  virtual bool checkPointCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) { // 0xe8
    if (isEnabledPush(typeMask, typeMaskOut)) {
      return mColMgr->checkPointCachedPartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut) &&
             onHitPush(typeMask, typeMaskOut);
    }
    return false;
  }

  virtual bool checkPointCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) { // 0xec
    if (isEnabled(typeMask, typeMaskOut)) {
      return mColMgr->checkPointCachedFull(pos, prevPos, typeMask, colInfo, typeMaskOut) &&
             onHit(typeMask, typeMaskOut);
    }
    return false;
  }

  virtual bool checkPointCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) { // 0xf0
    if (isEnabledPush(typeMask, typeMaskOut)) {
      return mColMgr->checkPointCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut) &&
             onHitPush(typeMask, typeMaskOut);
    }
    return false;
  }

  virtual bool checkSphereCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) { // 0xf4
    if (!isEnabled(typeMask, typeMaskOut)) {
      return false;
    }
    updateCollisionMatrix(start);
    updateCollisionScale(start);
    return mColMgr->checkSphereCachedPartial(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) &&
           onHit(typeMask, typeMaskOut);
  }

  virtual bool checkSphereCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) { // 0xf8
    if (!isEnabledPush(typeMask, typeMaskOut)) {
      return false;
    }
    updateCollisionMatrix(start);
    updateCollisionScale(start);
    return mColMgr->checkSphereCachedPartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) &&
           onHitPush(typeMask, typeMaskOut);
  }

  virtual bool checkSphereCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) { // 0xfc
    if (!isEnabled(typeMask, typeMaskOut)) {
      return false;
    }
    updateCollisionMatrix(start);
    updateCollisionScale(start);
    return mColMgr->checkSphereCachedFull(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) &&
           onHit(typeMask, typeMaskOut);
  }

  virtual bool checkSphereCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) { // 0x100
    return checkSphereCachedFullPushImpl(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }

  virtual bool areItemsAllowed() { return true; }  // 0x104
  virtual f32 vf108() { return 100.0f; }           // 0x108
  virtual void calcOtherEntityDistance(Field::DrivableColInfo* colInfo) const { colInfo->flags |= 0x20; } // 0x10c
  virtual void calcOtherEntityDistance(Field::DrivableColInfo* colInfo, const EGG::Vector3f& otherPos) { // 0x110
    colInfo->distance = VEC3_sub(otherPos, mPosition);
    colInfo->flags |= 0x20;
  }
  virtual void updateOtherEntityPos(Field::DrivableColInfo* colInfo, EGG::Vector3f& otherPos) { // 0x114
    otherPos = Vec3_add(colInfo->distance, mPosition);
  }
  virtual void updateOtherEntityPosWithRot(Field::DrivableColInfo* colInfo, EGG::Vector3f& otherPos,
                                           EGG::Vector3f& otherDir) {} // 0x118
  virtual s32 vf11c(Field::DrivableColInfo* colInfo) { return 0; }     // 0x11c

  // Filters around every check: `isEnabled` runs before it, `onHit` when something was hit
  virtual bool isEnabled(u32 typeMask, u32* typeMaskOut) { return true; }     // 0x138
  virtual bool onHit(u32 typeMask, u32* typeMaskOut) { return true; }         // 0x13c
  virtual bool isEnabledPush(u32 typeMask, u32* typeMaskOut) { return true; } // 0x140
  virtual bool onHitPush(u32 typeMask, u32* typeMaskOut) { return true; }     // 0x144

  virtual bool checkSphereFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start); // 0x148
  virtual bool checkSphereCachedFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start); // 0x14c

  Field::ObjColManager* mColMgr; // 0xac
  EGG::Vector3f mVelocity;       // 0xb0
  u8 _bc[0xec - 0xbc];
  EGG::Vector3f mCenter;         // 0xec
  f32 mRadius;                   // 0xf8
  u32 mMatrixFrame;              // 0xfc
  u32 mScaleFrame;               // 0x100
};

} // namespace GeoObj
