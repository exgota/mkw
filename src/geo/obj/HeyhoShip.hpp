// The Shy Guy ship on GBA Shy Guy Beach, used by the ship itself and by the manager of its cannonballs.
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectHeyhoShip.cc
// Class layout from Pulsar (MIT): GameSource/MarioKartWii/Objects/Collidable/HeyHoGBA.hpp
#pragma once

#include "geo/obj/MapObjProjectile.hpp"

class ObjHeyhoShipGBA : public Objects::MapObjShooter {
public:
  explicit ObjHeyhoShipGBA(const System::MapdataGeoObj& gobj);
  ~ObjHeyhoShipGBA() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  s32 getShotPoint() override;

  /// Moves the ship to a point of its route and returns the direction of the route there.
  const EGG::Vector3f& goToPoint(u16 pointIdx);
  void calcPosition();
  void calcRotation();
  void calcRoll();

  f32 mBobHeight;               // 0xb0
  f32* mAngles;                 // 0xb4, how far to lean for the shot of each route point, 0 for no shot
  EGG::Vector3f* mTargets;      // 0xb8, landing place of the shot of each route point
  EGG::Vector3f mStartForward;  // 0xbc
  EGG::Vector3f mForward;       // 0xc8
  EGG::Vector3f mUp;            // 0xd4
  f32 mBobPeriod;               // 0xe0, frames
  s32 mFrame;                   // 0xe4
  s32 mFramesSinceShot;         // 0xe8
  f32 mRoll;                    // 0xec, degrees
  f32 mRollAtShot;              // 0xf0
};
static_assert(sizeof(ObjHeyhoShipGBA) == 0xf4);
