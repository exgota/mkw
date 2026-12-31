// Course objects without collision that place effects.
#pragma once

#include "geo/ObjectCollidable.hpp"
#include "geo/obj/EffectUtil.hpp"

class ObjectEffect : public ObjectCollidable {
public:
  ObjectEffect(const System::MapdataGeoObj& gobj, const char* debugName) : ObjectCollidable(gobj, debugName) {}
  ~ObjectEffect() override {}

  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void loadCollision() override {}
};
