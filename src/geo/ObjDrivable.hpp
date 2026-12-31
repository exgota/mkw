
#pragma once

#include "ObjBase.hpp"

#include "field/CourseColManager.hpp"

namespace Field {
struct DrivableColInfo;
}

namespace GeoObj {
class ObjDrivable : public ObjBase {
public:
  explicit ObjDrivable(const System::MapdataGeoObj& gobj, const char* debugName = nullptr);
  ObjDrivable(u16 objId, const EGG::Vector3f& position, const EGG::Vector3f& rotation, const EGG::Vector3f& scale);
  ObjDrivable(const char* name, const EGG::Vector3f& position, const EGG::Vector3f& rotation,
              const EGG::Vector3f& scale, u32 unused);
  virtual ~ObjDrivable() {}

  virtual void updateModel();                                    // 0x1c
  virtual void init();                                           // 0x20
  virtual u32 getDrawPriority() const { return 7; }              // 0xb0

  /// Refreshes the vertical scale of the collision model for the current frame
  virtual void updateCurrentCollisionScale() = 0; // 0xb4
  virtual void initCollision() {}                 // 0xb8
  virtual f32 getCollisionDiameter() const { return 5000.0f; }   // 0xa0
  /// Adds the object to the box collision manager
  virtual void registerBoxColUnit(f32 radius);    // 0xbc

  virtual bool checkPointPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) = 0;
  virtual bool checkPointPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) = 0;
  virtual bool checkPointFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) = 0;
  virtual bool checkPointFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) = 0;

  virtual bool checkSpherePartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) = 0;
  virtual bool checkSpherePartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) = 0;
  virtual bool checkSphereFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) = 0;
  virtual bool checkSphereFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) = 0;

  virtual void narrowScopeLocal(const EGG::Vector3f& pos, f32 radius, u32 typeMask, u32 unused) {} // 0xe0

  virtual bool checkPointCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) = 0;
  virtual bool checkPointCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) = 0;
  virtual bool checkPointCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) = 0;
  virtual bool checkPointCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) = 0;

  virtual bool checkSphereCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) = 0;
  virtual bool checkSphereCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) = 0;
  virtual bool checkSphereCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) = 0;
  virtual bool checkSphereCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) = 0;

  virtual bool areItemsAllowed() { return false; }                             // 0x104
  virtual f32 vf108() { return 0.0f; }                                         // 0x108
  virtual void calcOtherEntityDistance(Field::DrivableColInfo* colInfo) const {} // 0x10c
  /// Stores where the other entity stands, relative to this object
  virtual void calcOtherEntityDistance(Field::DrivableColInfo* colInfo, const EGG::Vector3f& otherPos) {} // 0x110
  /// Carries the other entity along with this object
  virtual void updateOtherEntityPos(Field::DrivableColInfo* colInfo, EGG::Vector3f& otherPos) {}          // 0x114
  virtual void updateOtherEntityPosWithRot(Field::DrivableColInfo* colInfo, EGG::Vector3f& otherPos,
                                           EGG::Vector3f& otherDir) {}                                    // 0x118
  virtual s32 vf11c(Field::DrivableColInfo* colInfo) { return 0; }                                        // 0x11c
};
}
