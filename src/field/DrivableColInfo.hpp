
#pragma once

#include <rk_types.h>

#include "geo/ObjDrivable.hpp"

// TODO: Split its own TU. Not well understood what this does
namespace Field {
struct DrivableColInfo {
  enum Flag {
    FLAG_CARRY = 0x20,          // moves the entity along with the object
    FLAG_CARRY_AND_TURN = 0x40, // also turns it
    FLAG_HAS_DRIVABLE = 0x100,
  };

  u32 flags;
  GeoObj::ObjDrivable* drivable;
  EGG::Vector3f distance; // to the entity it carries. The x slot holds the hit distance during checks

  GeoObj::ObjDrivable* getDrivable() const {
    if ((flags & 0x100) != 0) return drivable;
    else return nullptr;
  }

  u32 hasDrivable() const { return flags & 0x100; }
  bool isDrivable(const GeoObj::ObjDrivable* obj) const {
    u32 isSet = hasDrivable();
    bool ret = false;
    if (isSet && drivable == obj) {
      ret = true;
    }
    return ret;
  }

  // Time the entity hits an object that moves, in the upper half of the flags. 15 bits, and one that marks it as valid
  enum { HIT_TIME_VALID = 0x8000 };
  u16 getHitTime() const { return flags >> 16; }
  bool hasHitTime() const { return getHitTime() & HIT_TIME_VALID; }

  void init();
  void reset();
  void set(GeoObj::ObjDrivable* obj, f32 dist);
  void set(GeoObj::ObjDrivable* obj, u16 hitTime, f32 dist);
  bool areItemsAllowed();
  // The entity lands on the object
  void setDistanceCalcBit();
  void calcDistance(const EGG::Vector3f& pos);
  // The object moves the entity
  void updatePosition(EGG::Vector3f& pos);
  void updatePositionAndDirection(EGG::Vector3f& pos, EGG::Vector3f& dir);

  u32 unk_807bd954();
};
}
