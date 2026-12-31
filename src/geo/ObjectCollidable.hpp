// Course object with a simple collision shape (sphere, cylinder or box) instead of a KCL.
// Layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Objects/Collidable/ObjectCollidable.hpp
#pragma once

#include "field/ObjectCollisionBase.hpp"
#include "geo/Object.hpp"

namespace Item {
class ItemObj;
}

namespace Kart {
class KartObjectProxy;
}

/// What touching an object does to a kart
enum KartReaction {
  KART_REACTION_NONE = 0,
  KART_REACTION_7 = 7,
  KART_REACTION_WALL_ALL_SPEED = 0x8,
  KART_REACTION_SPIN_SOME_SPEED = 0xa,
  KART_REACTION_OFFROAD = 0x12,
  KART_REACTION_SPIN_HIT_SOME_SPEED = 0x16,
  KART_REACTION_17 = 0x17,
  KART_REACTION_18 = 0x18,
};

/// What touching a kart or an item does to an object
enum ObjectReaction {
  OBJECT_REACTION_NONE = 0,
  OBJECT_REACTION_3 = 3,
  OBJECT_REACTION_4 = 4,
  OBJECT_REACTION_5 = 5,
  OBJECT_REACTION_6 = 6,
};

/// What touching an object does to an item
enum ItemReaction {
  ITEM_REACTION_NONE,
  ITEM_REACTION_BOUNCE,
  ITEM_REACTION_BREAK,
  ITEM_REACTION_7 = 7,
};

class ObjectCollidable : public Object {
public:
  explicit ObjectCollidable(const System::MapdataGeoObj& gobj, const char* debugName = nullptr);
  ObjectCollidable(u16 objId, const EGG::Vector3f& position, const EGG::Vector3f& rotation,
                   const EGG::Vector3f& scale);
  ObjectCollidable(const char* name, const EGG::Vector3f& position, const EGG::Vector3f& rotation,
                   const EGG::Vector3f& scale, u32 unused);

  virtual ~ObjectCollidable() {}
  virtual void init();
  virtual void loadCollision();
  virtual void updateCollision();
  virtual f32 getCollisionDiameter() const {
    f32 z = getScaleZ() * getParameter()->data.P7;
    f32 x = getScaleX() * getParameter()->data.P5;
    return x > z ? x : z;
  }
  virtual u32 getDrawPriority() const { return 12; }

  virtual Field::ObjectCollisionBase* getCollision() const { return mCollision; } // 0xb4
  virtual void beforeKartCollision(Kart::KartObjectProxy* kart, KartReaction& kartReaction,
                                   ObjectReaction& objectReaction); // 0xb8
  virtual void beforeItemCollision(Item::ItemObj* item, ItemReaction& itemReaction,
                                   ObjectReaction& objectReaction); // 0xbc
  virtual KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                   ObjectReaction objectReaction, EGG::Vector3f& push) { // 0xc0
    return kartReaction;
  }
  virtual ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                                       EGG::Vector3f& itemSpeed) { // 0xc4
    return itemReaction;
  }
  virtual void onNormalCollision(Kart::KartObjectProxy* kart); // 0xc8
  virtual void onWallCollision(Kart::KartObjectProxy* kart, const EGG::Vector3f& pos);   // 0xcc
  virtual bool checkCollision(Field::ObjectCollisionBase* other, EGG::Vector3f& distance) { // 0xd0
    return other->check(*getCollision(), distance);
  }
  virtual const EGG::Vector3f& getCollisionTranslation() const { return EGG::Vector3f::zero; } // 0xd4
  virtual bool isSolid() const { return false; }                     // 0xd8
  virtual void registerManagedObject();                              // 0xdc
  virtual void initEntity(f32 thickness) {                           // 0xe0
    registerEntity(getCollisionDiameter(), thickness);
  }
  virtual void registerEntity(f32 radius, f32 thickness);            // 0xe4
  virtual EGG::Vector3f getSolidityCenter() const { return EGG::Vector3f::zero; } // 0xe8

  Field::ObjectCollisionBase* mCollision; // 0xac
};
static_assert(sizeof(ObjectCollidable) == 0xb0);
