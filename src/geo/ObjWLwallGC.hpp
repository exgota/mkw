// Class layout from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Objects/KCL/ExternalKCL/WLwallGC.hpp
#pragma once

#include "geo/ObjExternKcl.hpp"

/// A stone wall in GCN Waluigi Stadium that slides out into the road, stays there and slides back.
class ObjWLwallGC : public GeoObj::ObjExternKcl {
public:
  explicit ObjWLwallGC(const System::MapdataGeoObj& gobj);
  virtual ~ObjWLwallGC();

  virtual void onStart();
  virtual void update();

  virtual void calcOtherEntityDistance(Field::DrivableColInfo* colInfo, const EGG::Vector3f& otherPos);
  virtual void updateOtherEntityPos(Field::DrivableColInfo* colInfo, EGG::Vector3f& otherPos);
  virtual const EGG::Matrix34f& getTransformAt(u32 timeOffset);
  virtual bool checkSphereFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask,
                                       Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSphereCachedFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius,
                                             u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);

  virtual s32 vf11c(Field::DrivableColInfo* colInfo) { return -1; }
  virtual f32 getMoveRange() {
    f32 z, y, x;
    x = mInPosition.x - mOutPosition.x;
    y = mInPosition.y - mOutPosition.y;
    z = mInPosition.z - mOutPosition.z;
    return EGG::Mathf::sqrt(x * x + y * y + z * z);
  }
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }

private:
  /// Frames since the wall last started to rest inside
  u32 getPhase(u32 time) const;

  static u32 sCount;

  u32 mIndex;                   // 0x104
  u32 mInTime;                  // 0x108, frames that the wall rests inside
  u32 mOutTime;                 // 0x10c, frames that it stays outside
  u32 mMoveTime;                // 0x110, frames for one way
  u32 mStartDelay;              // 0x114
  u32 mInEnd;                   // 0x118, last frame of each part of the cycle
  u32 mMoveOutEnd;              // 0x11c
  u32 mOutEnd;                  // 0x120
  u32 mPeriod;                  // 0x124
  EGG::Vector3f mInPosition;    // 0x128
  EGG::Vector3f mOutPosition;   // 0x134
  EGG::Matrix34f mTransformAt;  // 0x140
};
static_assert(sizeof(ObjWLwallGC) == 0x170);
