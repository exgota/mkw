#pragma once

#include "geo/ObjectCollidable.hpp"
#include "geo/obj/StatePtmfTrigger.hpp"

namespace Objects {

/// Base of objects fired by a launcher (fire snakes, Shy Guy ship cannonballs).
class MapObjProjectile : public ObjectCollidable {
public:
  MapObjProjectile(const System::MapdataGeoObj& gobj, const char* debugName)
      : ObjectCollidable(gobj, debugName), mPointIdx(gobj.getSetting(0)) {}
  ~MapObjProjectile() override {}

  virtual void setStart(const EGG::Vector3f& position) = 0; // 0xec
  virtual void shoot() = 0;                                 // 0xf0

  u16 mPointIdx; // 0xb0, rail point it is shot at
};

/// Base of objects that fire MapObjProjectiles.
class MapObjShooter : public ObjectCollidable {
public:
  MapObjShooter(const System::MapdataGeoObj& gobj, const char* debugName) : ObjectCollidable(gobj, debugName) {
    registerManagedObject();
  }
  ~MapObjShooter() override {}

  /// Index of the rail point to shoot at, -1 for none this frame.
  virtual s32 getShotPoint() = 0; // 0xec
};

} // namespace Objects
