// Layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Item/Obj/ItemObjHolder.hpp
#pragma once

#include "item/ItemObj.hpp"

namespace Item {

// All objects of one kind.
class ItemObjHolder {
public:
  ItemObjHolder();
  ~ItemObjHolder() {}

  // Numbers its objects from nextIdx on.
  void init(ItemObjId objId, s32* nextIdx);
  void loadModels();
  // Fills objs with the new objects. Removes the oldest ones if there are too many.
  void spawn(s32 count, ItemObj** objs, u8 playerIdx, const EGG::Vector3f& pos, bool arg);
  void despawn(ItemObj* obj);
  // Hands a held object over to the course.
  void release(ItemObj* obj);
  void calc();
  void expireOldest();
  bool despawnOldest();
  void despawnAll();
  void calcModels();
  void onThrown(ItemObj* obj);
  void breakAll();
  // Returns true if the event has to wait for its object.
  bool processEvent(s32 action, s32 delay, ItemEvent& event, u32 time, bool isLastTry);
  // Held by players, on the course and announced by other consoles
  s32 getTotalCount() const;
  s32 getFreeCount() const { return mCapacity2 - getTotalCount(); }
  bool hasRoom(s32 count) const { return getFreeCount() >= count; }
  u16 getNextEventIdx();
  s32 getSpawnedCount() const { return mSpawnedCount; }

  ItemObjId mObjId;      // 0x00
  ItemObj** mObjs;       // 0x04, the spawned ones come first
  s32 mCapacity;         // 0x08
  s32 mCapacity2;        // 0x0c
  s32 mBodyCount;        // 0x10, on the course, held ones included
  s32 mSpawnedCount;     // 0x14
  s32 mThrownCount;      // 0x18
  s32 mLimit;            // 0x1c
  u16 mNextEventIdx;     // 0x20

private:
  s32 find(const ItemObj* obj, s32 first, s32 last) const;
  bool sortByAge();
  ItemObj* spawnFromEvent(s32 delay, ItemEvent& event, bool isDragged, bool isDropped,
                          bool arg);
  bool processHit(ItemEvent& event);
  bool processTarget(ItemEvent& event);
  bool processLockOn(ItemEvent& event);
};
static_assert(sizeof(ItemObjHolder) == 0x24);

// What an object does when it hits another one.
enum HitReaction {
  HIT_REACTION_NONE,
  HIT_REACTION_BOUNCE,
  HIT_REACTION_BREAK,
};

// The reaction of the first kind of object to the second
extern const s32 sHitReactions[OBJ_COUNT][OBJ_COUNT];

} // namespace Item
