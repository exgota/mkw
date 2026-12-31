#pragma once

#include "egg/core/eggDisposer.hpp"
#include "item/ItemId.hpp"
#include <egg/math/eggVector.hpp>

namespace Item {

class ItemObj;
struct ItemPoint;

// What happened to an item, as other consoles hear about it.
struct ItemEvent {
  u16 mTime;   // in frames
  union {
    u16 mObjIdx;   // player and running number of the object
    u8 mPlayerIdx; // for ACTION_USE events
  };
  u8 mData[0x15 - 4];

  static const u32 SIZE = 0x15;
};

// Tells the other consoles what happens to items, and keeps events that cannot be sent or used yet.
class ItemNet {
public:
  enum Action {
    ACTION_USE = 1,
    ACTION_THROW,
    ACTION_HIT_DRAGGED,
    ACTION_HIT,
    ACTION_TARGET,
    ACTION_LOCK_ON,
    ACTION_DROP,
  };

  enum HitType {
    HIT_BREAK,
    HIT_BREAK_BY_OBJECT,
    HIT_BREAK_BY_PLAYER,
    HIT_DISAPPEAR,
    HIT_EXPLODE,
  };

  static ItemNet* createInstance();
  static void destroyInstance();

  // Each pack function writes a value to data, or reads it if send is false. They return the
  // place of the next value. The value can be null to only skip its place.

  // Hides a flag in the lowest bit that packSpeed keeps.
  static void packFlag(bool flag, f32* speed);
  static bool readFlag(f32 speed);
  static u16 makeEventIdx(ItemObj* obj, bool wasDragged);
  static u8 getOwner(u16 objIdx);
  static u8* packPos(u8* data, EGG::Vector3f* pos, bool send);
  // For a position close to pos
  static u8* packPosNear(u8* data, EGG::Vector3f* pos, EGG::Vector3f* posNear, bool send)
      NEVER_INLINE;
  static u8* packSpeed(u8* data, EGG::Vector3f* speed, bool send);
  static u8* packFlags(u8* data, u32* flags, bool send);
  static u8* packEventIdx(u8* data, u16* eventIdx, u8* playerIdx, bool send) NEVER_INLINE;
  static u8* packPoint(u8* data, ItemPoint* point, bool send);
  static u8* packBounce(u8* data, f32* bounce, bool send);
  // What the events for all kinds of objects start with
  static u8* packObj(u8* data, ItemObj* obj, bool send);

  void calcSendQueue();
  s32 countQueued();
  s32 getMaxQueued() const;
  void calcReceiveQueue();
  void queueSend(ItemObjId objId, s32 action, const void* event, u8 size);
  void queueReceived(ItemObjId objId, s32 action, s32 delay, ItemEvent& event, u32 time)
      NEVER_INLINE;

  // These return the event.
  static void send(ItemObjId objId, s32 action, u8 size);
  static ItemEvent* sendUse(ItemObjId objId, u8 playerIdx);
  static ItemEvent* sendThrow(ItemObjId objId);
  static ItemEvent* sendHit(ItemObjId objId, s32 type, u8 playerIdx, u16 objIdx);
  static ItemEvent* sendHitDragged(ItemObjId objId);
  static ItemEvent* sendTarget(ItemObjId objId, u8 playerIdx, u16 objIdx);
  static ItemEvent* sendLoseTarget(ItemObjId objId, u16 objIdx);
  // state is one of ItemObjKumo::NetState, count the number of players who had the cloud before.
  static ItemEvent* sendKumo(ItemObjId objId, u8 from, u8 to, u16 objIdx, s32 count, s32 state);
  static ItemEvent* sendDrop(ItemObjId objId);

  static void readHit(ItemEvent& event, u8& playerIdx, s32& type);
  static u8 readTarget(ItemEvent& event);
  static void readKumo(ItemEvent& event, u8& from, u8& to, u8& count, s32& state);
  static u16 readObjIdx(ItemEvent& event, ItemObjId objId);
  static u8 readPlayerIdx(ItemEvent& event);

  // Called for each event of another console
  static void receive(ItemObjId objId, s32 action, ItemEvent& event, u8 playerIdx);
  // Keeps an event for later.
  static void queue(ItemObjId objId, s32 action, s32 delay, ItemEvent& event, u32 time);
  // For objects that were hit while a player still dragged them
  static u32 packHitDragged(void* packet, ItemObj* obj, bool send);
  static void startDragged(ItemObj* obj);

  // Sizes of the events, header included
  static u8 getUseEventSize();
  static u8 getThrowEventSize(ItemObjId objId);
  static u8 getHitDraggedEventSize();
  static u8 getHitEventSize();
  static u8 getTargetEventSize();
  static u8 getLoseTargetEventSize();
  static u8 getDropEventSize();
  static u8 getEventSize(ItemObjId objId, s32 action);

  static ItemNet* spInstance;

private:
  enum {
    QUEUE_SIZE = 72,
    NO_NODE = 0xff,
  };

  class StaticDisposer : public EGG::Disposer {
  public:
    virtual ~StaticDisposer();
  };

  struct Node {
    u8 mNext;
    union {
      u8 mSize;   // of an event to send
      s16 mDelay; // of a received event
    };
  };

  struct Entry {
    ItemEvent mEvent;
    ItemObjId mObjId; // 0x18
    s32 mAction;      // 0x1c
    u32 mTime;        // 0x20
  };

  ItemNet();
  ~ItemNet();

  // Puts all nodes into the list of free ones.
  static void initQueue(u8& head, u8& free, Node* nodes);

  StaticDisposer mDisposer; // 0x00
  // Events that did not fit into the last packet
  u8 mSendHead;             // 0x10
  u8 mSendFree;             // 0x11
  Node* mSendNodes;         // 0x14
  Entry* mSendEntries;      // 0x18
  s32 mMaxQueued;           // 0x1c
  // Events for objects that do not exist yet
  u8 mReceiveHead;          // 0x20
  u8 mReceiveFree;          // 0x21
  Node* mReceiveNodes;      // 0x24
  Entry* mReceiveEntries;   // 0x28

  static ItemEvent* sBuffer;
};
static_assert(sizeof(ItemNet) == 0x2c);

} // namespace Item
