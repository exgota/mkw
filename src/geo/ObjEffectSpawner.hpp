#pragma once

#include "geo/ObjectCollidable.hpp"
#include "geo/obj/EffectUtil.hpp"

/// Invisible object that plays an effect on a kart that drives through it.
class ObjEffectSpawner : public ObjectCollidable {
public:
  ObjEffectSpawner(const System::MapdataGeoObj& gobj, const char* debugName);

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction,
                           EGG::Vector3f& push) override;
  void onNormalCollision(Kart::KartObjectProxy* kart) override {}
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                               EGG::Vector3f& itemSpeed) override {
    if (!item) {
      return itemReaction;
    }
    itemSpeed.setZero();
    return itemReaction;
  }
  ~ObjEffectSpawner() override {}

  /// True on the first frame that a kart touches the object.
  bool wasJustHit() const { return mIsHit && !mWasHit; }
  void endFrame() {
    mWasHit = mIsHit;
    mIsHit = false;
  }

  bool mIsHit;            // 0xb0
  bool mWasHit;           // 0xb1
  EGG::Effect** mEffects; // 0xb4, one per player
};
