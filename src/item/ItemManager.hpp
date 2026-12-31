// Layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Item/ItemManager.hpp
#pragma once

#include <egg/core/eggDisposer.hpp>

#include "item/ItemObjHolder.hpp"
#include "item/ItemPlayer.hpp"

namespace Item {

class ItemManager {
public:
  class StaticDisposer : public EGG::Disposer {
  public:
    virtual ~StaticDisposer();
  };

  ItemManager();
  ~ItemManager();

  static ItemManager* createInstance();
  static void destroyInstance();

  void init();
  void calc();
  // Removes everything and empties the players' hands.
  static void clear();

  // Removes old objects until the item fits. False if that is not possible.
  static bool makeRoom(ItemId itemId);
  static bool hasCapacity(ItemId itemId);
  // Collects the objects that touch a kart in mCurrentObjs and returns their number.
  s32 checkKartCollision(Kart::KartObjectProxy* kart);

  // Item objects that the course file places on the track
  void spawnCourseObjs();
  // Drops an object in front of pos, facing the way it moves. Not for remote players.
  void spawnThrown(ItemObjId objId, const EGG::Vector3f& pos, const EGG::Vector3f& speed,
                   s32 playerIdx);
  void spawnDirect(ItemObjId objId, const EGG::Matrix34f& mtx, const EGG::Vector3f& speed,
                   s32 playerIdx);
  // Puts a Thunder Cloud over a player who just got it out of a box.
  void useKumo(u8 playerIdx);
  // Gives a player a Thunder Cloud that was used on another console.
  void spawnKumo(u8 playerIdx);
  void spawnKumoSilent(u8 playerIdx);
  // Passes the clouds of a player on to another one.
  void passKumo(u8 fromIdx, u8 toIdx);
  void calcFibColors(s32 screenIdx);
  // Lets something that is no item, such as a course object, hit the items around pos as if it
  // was one.
  void hitObjs(const EGG::Vector3f& pos, ItemObjId objId, f32 radius);

  ItemPlayer* getPlayer(u8 playerIdx) { return &mPlayers[playerIdx]; }
  // The other player on the same console
  ItemPlayer* getOtherPlayer(u8 playerIdx) { return mOtherPlayers[playerIdx]; }
  ItemObjHolder* getObjHolder(ItemObjId objId) { return &mObjHolders[objId]; }

  static ItemManager* spInstance;

private:
  void calcObjHolders();
  void calcModels();
  void calcSpareObjCount();
  void calcPlayers();
  bool canCollide(const ItemObj* obj, const Kart::KartObjectProxy* kart) const;
  static ItemObj* attachKumo(u8 playerIdx);

  StaticDisposer mDisposer;            // 0x00

public:
  u8 mPlayerCount;                     // 0x10
  ItemPlayer* mPlayers;                // 0x14
  ItemPlayer* mOtherPlayers[12];       // 0x18
  ItemObjHolder mObjHolders[OBJ_COUNT]; // 0x48
  ItemObj* mCurrentObjs[16];           // 0x264
  ItemObj mDummyObj;                   // 0x2a4
  s32 mSpareObjCount;                  // 0x42c, count above 30
};
static_assert(sizeof(ItemManager) == 0x430);

} // namespace Item
