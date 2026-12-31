#pragma once

// A breakable object that drops an item and may come back (crates, dead trees).

#include "EggEffect.hpp"
#include "geo/ObjectCollidable.hpp"

class ObjItemDropper : public ObjectCollidable {
public:
  enum State {
    STATE_ALIVE = 1,
    STATE_BROKEN = 2,
    STATE_RESPAWNING = 3,
  };

  ObjItemDropper(const System::MapdataGeoObj& gobj);
  virtual ~ObjItemDropper();
  virtual void onStart();
  virtual void update();
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction, EGG::Vector3f& push);
  virtual ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction, EGG::Vector3f& itemSpeed);

  virtual void loadEffects();                  // 0xec
  virtual void respawnImpl();                  // 0xf0
  virtual void respawn();                      // 0xf4
  virtual void dropItem(u8 playerIdx, const EGG::Vector3f& speed); // 0xf8
  virtual void updateRespawn() {}                    // 0xfc
  virtual void createBreakEffect();                  // 0x100
  virtual void onNormalHit(Kart::KartObjectProxy* kart);              // 0x104
  virtual void onImperviousHit(Kart::KartObjectProxy* kart);          // 0x108
  virtual void onNormalItemHit(Item::ItemObj* item, const EGG::Vector3f& speed);     // 0x10c
  virtual void onImperviousItemHit(Item::ItemObj* item, const EGG::Vector3f& speed); // 0x110

  s32 mState;              // _b0
  s32 mRespawnTimer;       // _b4
  EGG::Effect* mEffect;    // _b8
  bool mCanStartHitSound;  // _bc
};
