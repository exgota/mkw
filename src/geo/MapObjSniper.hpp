#pragma once

#include "geo/obj/MapObjProjectile.hpp"

namespace Objects {

/// Connects a shooter to its projectiles: one for every point of the shooter's rail that has any.
class MapObjSniper : public ObjectCollidable {
public:
  MapObjSniper();
  ~MapObjSniper() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void loadModels() override {}
  void loadRoute() override {}
  void loadCollision() override {}
  void loadClipInfo() override {}

  MapObjProjectile** mProjectiles; // 0xb0
  MapObjShooter* mShooter;         // 0xb4
  s32 mProjectileCount;            // 0xb8
  s16* mPointToProjectile;         // 0xbc, -1 for none
};

} // namespace Objects
