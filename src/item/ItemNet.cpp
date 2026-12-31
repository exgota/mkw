#define NW4R_MATH_BROADWAY
#include "item/ItemNet.hpp"

#include "item/ItemManager.hpp"
#include "item/ItemObj.hpp"
#include "item/ItemPath.hpp"
#include "net/MiscPacketHandler.hpp"
#include "system/CourseMap.hpp"
#include "system/RaceGlobals.hpp"

#include <string.h>

namespace Item {

// The address of a member, or null
#define MEMBER(object, member) ((object) ? &(object)->member : nullptr)

ItemNet* ItemNet::spInstance;
ItemEvent* ItemNet::sBuffer;

extern const s32 HEAD_NODE = 0;
extern const s32 MAX_EVENTS = 24;
extern const s32 EVENT_SIZE = 21;
extern const s32 QUEUE_LENGTH = 72;

ItemNet::StaticDisposer::~StaticDisposer() { ItemNet::destroyInstance(); }

ItemNet* ItemNet::createInstance() {
  if (!spInstance) {
    spInstance = new ItemNet;
  }
  return spInstance;
}

void ItemNet::destroyInstance() {
  if (spInstance) {
    ItemNet* instance = spInstance;
    spInstance = nullptr;
    delete instance;
  }
}

static inline u8* packS16(u8* data, f32* value, bool send) {
  if (value) {
    if (send) {
      *(s16*)data = (s32)*value >> 2;
    } else {
      *value = *(s16*)data << 2;
    }
  }
  return data + sizeof(s16);
}

static inline u8* packS8(u8* data, f32* value, bool send) {
  if (value) {
    if (send) {
      *(s8*)data = (s32)*value;
    } else {
      *value = *(s8*)data;
    }
  }
  return data + sizeof(s8);
}

static inline u8* packHalfS8(u8* data, f32* value, bool send) {
  if (value) {
    if (send) {
      *(s8*)data = (s32)*value >> 1;
    } else {
      *value = *(s8*)data << 1;
    }
  }
  return data + sizeof(s8);
}

static inline u8* packU16(u8* data, u16* value, bool send) {
  if (send) {
    *(u16*)data = *value;
  } else {
    *value = *(u16*)data;
  }
  return data + sizeof(u16);
}

static inline u8* packU8(u8* data, u8* value, bool send) {
  if (send) {
    *data = *value;
  } else {
    *value = *data;
  }
  return data + sizeof(u8);
}

static inline bool raise(f32& x, f32 limit) {
  if (x < limit) {
    x = limit;
    return true;
  }
  return false;
}

static inline void clamp(f32& x, f32 min, f32 max) {
  if (!raise(x, min) && x > max) {
    x = max;
  }
}

void ItemNet::packFlag(bool flag, f32* speed) {
  u8 value;
  packHalfS8(&value, speed, true);
  s8 flagged = flag ? (s8)(value | 1) : (s8)(value & ~1);
  packHalfS8((u8*)&flagged, speed, false);
}

bool ItemNet::readFlag(f32 speed) { return ((s32)speed >> 1) & 1; }

u16 ItemNet::makeEventIdx(ItemObj* obj, bool wasDragged) {
  u16 playerIdx = obj->mPlayerIdx;
  u16 idx;
  if (wasDragged) {
    idx = 0x80;
  } else if (obj->mObjId == OBJ_KUMO) {
    idx = 0;
  } else {
    idx = ItemManager::spInstance->mObjHolders[obj->mObjId].getNextEventIdx();
  }
  return playerIdx << 8 | idx;
}

u8 ItemNet::getOwner(u16 objIdx) { return objIdx >> 8 & 0xf; }

u8* ItemNet::packPos(u8* data, EGG::Vector3f* pos, bool send) {
  data = packS16(data, MEMBER(pos, x), send);
  data = packS16(data, MEMBER(pos, y), send);
  data = packS16(data, MEMBER(pos, z), send);
  return data;
}

u8* ItemNet::packPosNear(u8* data, EGG::Vector3f* pos, EGG::Vector3f* posNear, bool send) {
  if (posNear) {
    EGG::Vector3f offset;
    if (send) {
      VEC3Sub(&offset, posNear, pos);
    }
    data = packHalfS8(data, &offset.x, send);
    data = packS8(data, &offset.y, send);
    data = packHalfS8(data, &offset.z, send);
    if (!send) {
      VEC3Add(posNear, &offset, pos);
    }
  } else {
    data += 3;
  }
  return data;
}

u8* ItemNet::packSpeed(u8* data, EGG::Vector3f* speed, bool send) {
  if (speed && send) {
    clamp(speed->x, -255.0f, 255.0f);
    clamp(speed->y, -127.0f, 127.0f);
    clamp(speed->z, -255.0f, 255.0f);
  }
  data = packHalfS8(data, MEMBER(speed, x), send);
  data = packS8(data, MEMBER(speed, y), send);
  data = packHalfS8(data, MEMBER(speed, z), send);
  return data;
}

u8* ItemNet::packFlags(u8* data, u32* flags, bool send) {
  if (flags) {
    if (send) {
      *(u32*)data = *flags;
    } else {
      *flags = *(u32*)data;
    }
  }
  return data + sizeof(u32);
}

u8* ItemNet::packEventIdx(u8* data, u16* eventIdx, u8* playerIdx, bool send) {
  if (eventIdx) {
    u16 value;
    if (send) {
      value = *eventIdx | *playerIdx << 12;
    }
    data = packU16(data, &value, send);
    if (!send) {
      *eventIdx = value & 0xfff;
      *playerIdx = value >> 12;
    }
    return data;
  }
  return data + sizeof(u16);
}

u8* ItemNet::packPoint(u8* data, ItemPoint* point, bool send) {
  if (point) {
    u8 idx;
    if (send) {
      idx = point->mIdx;
    }
    data = packU8(data, &idx, send);
    if (!send) {
      if (idx != ItemPoint::NO_POINT && idx >= System::CourseMap::instance()->countItemPoints()) {
        idx = ItemPoint::NO_POINT;
      }
      point->init(idx, true);
    }
  } else {
    data += sizeof(u8);
  }
  return data;
}

u8* ItemNet::packBounce(u8* data, f32* bounce, bool send) {
  if (bounce) {
    if (send) {
      *(s8*)data = (s32)*bounce << 6;
    } else {
      *bounce = *(s8*)data >> 6;
    }
  }
  return data + sizeof(s8);
}

u8* ItemNet::packObj(u8* data, ItemObj* obj, bool send) {
  if (obj) {
    if (send) {
      data = (u8*)sBuffer;
    }
    data += sizeof(sBuffer->mTime);
  }
  u32* flags = MEMBER(obj, mFlags78);
  data = packEventIdx(data, (u16*)MEMBER(obj, mEventIdx), MEMBER(obj, mHitPlayerIdx), send);
  data = packFlags(data, flags, send);
  data = packPos(data, MEMBER(obj, mPos), send);
  data = packPosNear(data, MEMBER(obj, mPos), MEMBER(obj, mLastPos), send);
  data = packSpeed(data, MEMBER(obj, mSpeed), send);
  if (data && !send) {
    obj->mPlayerIdx = getOwner(obj->getEventIdx());
  }
  return data;
}

void ItemNet::calcSendQueue() {
  u8 idx = mSendHead;
  u8 next;
  Net::MiscPacketHandler* handler = Net::MiscPacketHandler::spInstance;
  while (idx != NO_NODE) {
    next = mSendNodes[idx].mNext;
    if (handler->getEventSpace() < mSendNodes[idx].mSize || !handler->canAddItemEvent()) {
      countQueued();
      break;
    }
    mSendNodes[idx].mNext = mSendFree;
    mSendFree = idx;
    mSendHead = next;
    const Entry& entry = mSendEntries[idx];
    handler->addItemEvent(entry.mObjId, entry.mAction, &entry.mEvent, mSendNodes[idx].mSize);
    idx = next;
  }
}

s32 ItemNet::countQueued() {
  s32 count = 0;
  for (u8 idx = mSendHead; idx != NO_NODE; idx = mSendNodes[idx].mNext) {
    count++;
  }
  if (mMaxQueued < count) {
    mMaxQueued = count;
  }
  return count;
}

s32 ItemNet::getMaxQueued() const { return mMaxQueued; }

void ItemNet::calcReceiveQueue() {
  u32 frame = RaceGlobals::frame;
  u8 idx = mReceiveHead;
  u8 last = NO_NODE;
  while (idx != NO_NODE) {
    u8 next = mReceiveNodes[idx].mNext;
    mReceiveNodes[idx].mNext = mReceiveFree;
    mReceiveFree = idx;
    if (last == NO_NODE) {
      mReceiveHead = next;
    } else {
      mReceiveNodes[last].mNext = next;
    }
    Entry& entry = mReceiveEntries[idx];
    if (entry.mTime == 0 || entry.mTime + 512 >= frame) {
      if (ItemManager::spInstance->mObjHolders[entry.mObjId].processEvent(
              entry.mAction, -mReceiveNodes[idx].mDelay, entry.mEvent, entry.mTime, true)) {
        // The object still does not exist, keeps the event.
        mReceiveFree = mReceiveNodes[idx].mNext;
        mReceiveNodes[idx].mNext = next;
        if (last == NO_NODE) {
          mReceiveHead = idx;
        } else {
          mReceiveNodes[last].mNext = idx;
        }
        last = idx;
      }
    }
    idx = next;
  }
}

void ItemNet::queueSend(ItemObjId objId, s32 action, const void* event, u8 size) {
  u8 idx = mSendFree;
  if (idx != NO_NODE) {
    Entry& entry = mSendEntries[idx];
    entry.mObjId = objId;
    entry.mAction = action;
    memcpy(&entry.mEvent, event, size);
    mSendFree = mSendNodes[idx].mNext;
    if (mSendHead == NO_NODE) {
      mSendHead = idx;
    } else {
      u8 last = mSendHead;
      while (mSendNodes[last].mNext != NO_NODE) {
        last = mSendNodes[last].mNext;
      }
      mSendNodes[last].mNext = idx;
    }
    mSendNodes[idx].mNext = NO_NODE;
    mSendNodes[idx].mSize = size;
  }
}

void ItemNet::queueReceived(ItemObjId objId, s32 action, s32 delay, ItemEvent& event,
                            u32 time) {
  u8 idx = mReceiveFree;
  if (idx != NO_NODE) {
    Entry& entry = mReceiveEntries[idx];
    entry.mObjId = objId;
    entry.mAction = action;
    entry.mTime = time ? time : RaceGlobals::frame;
    memcpy(&entry.mEvent, &event, ItemEvent::SIZE);
    mReceiveFree = mReceiveNodes[idx].mNext;
    mReceiveNodes[idx].mNext = mReceiveHead;
    if (time) {
      mReceiveNodes[idx].mDelay = 4;
    } else {
      mReceiveNodes[idx].mDelay = 0;
    }
    mReceiveHead = idx;
  }
}

void ItemNet::send(ItemObjId objId, s32 action, u8 size) {
  size += sizeof(sBuffer->mTime);
  sBuffer->mTime = RaceGlobals::frame;
  Net::MiscPacketHandler* handler = Net::MiscPacketHandler::spInstance;
  if (handler->getEventSpace() >= size && handler->canAddItemEvent()) {
    handler->addItemEvent(objId, action, sBuffer, size);
  } else {
    spInstance->queueSend(objId, action, sBuffer, size);
  }
}

ItemEvent* ItemNet::sendUse(ItemObjId objId, u8 playerIdx) {
  sBuffer->mPlayerIdx = playerIdx;
  send(objId, ACTION_USE, 1);
  return sBuffer;
}

ItemEvent* ItemNet::sendThrow(ItemObjId objId) {
  send(objId, ACTION_THROW, ItemObjParamTable::sParams[objId].mPacketSize);
  return sBuffer;
}

ItemEvent* ItemNet::sendHit(ItemObjId objId, s32 type, u8 playerIdx, u16 objIdx) {
  sBuffer->mObjIdx = objIdx;
  sBuffer->mData[0] = type | playerIdx << 4;
  send(objId, ACTION_HIT, 3);
  return sBuffer;
}

ItemEvent* ItemNet::sendHitDragged(ItemObjId objId) {
  send(objId, ACTION_HIT_DRAGGED, 18);
  return sBuffer;
}

ItemEvent* ItemNet::sendTarget(ItemObjId objId, u8 playerIdx, u16 objIdx) {
  sBuffer->mObjIdx = objIdx;
  sBuffer->mData[0] = playerIdx;
  send(objId, ACTION_TARGET, 3);
  return sBuffer;
}

ItemEvent* ItemNet::sendLoseTarget(ItemObjId objId, u16 objIdx) {
  sBuffer->mObjIdx = objIdx;
  send(objId, ACTION_LOCK_ON, 2);
  return sBuffer;
}

ItemEvent* ItemNet::sendKumo(ItemObjId objId, u8 from, u8 to, u16 objIdx, s32 count, s32 state) {
  count |= objIdx;
  sBuffer->mObjIdx = count | from << 12;
  sBuffer->mData[0] = state | to << 4;
  send(objId, ACTION_TARGET, 3);
  return sBuffer;
}

ItemEvent* ItemNet::sendDrop(ItemObjId objId) {
  send(objId, ACTION_DROP, 18);
  return sBuffer;
}

void ItemNet::readHit(ItemEvent& event, u8& playerIdx, s32& type) {
  u8 data = event.mData[0];
  playerIdx = data >> 4 & 0xf;
  type = data & 0xf;
}

u8 ItemNet::readTarget(ItemEvent& event) { return event.mData[0]; }

void ItemNet::readKumo(ItemEvent& event, u8& from, u8& to, u8& count, s32& state) {
  u16 objIdx = event.mObjIdx;
  count = objIdx;
  from = objIdx >> 12 & 0xf;
  readHit(event, to, state);
}

u16 ItemNet::readObjIdx(ItemEvent& event, ItemObjId objId) {
  u16 eventIdx = event.mObjIdx;
  return objId == OBJ_KUMO ? eventIdx & 0xf00 : eventIdx & 0xfff;
}

u8 ItemNet::readPlayerIdx(ItemEvent& event) { return event.mPlayerIdx; }

void ItemNet::receive(ItemObjId objId, s32 action, ItemEvent& event, u8 playerIdx) {
  s16 delay = (u16)RaceGlobals::frame - event.mTime;
  if (delay > 512) {
    delay = 512;
  }
  spInstance->queueReceived(objId, action, delay, event, 0);
}

void ItemNet::queue(ItemObjId objId, s32 action, s32 delay, ItemEvent& event, u32 time) {
  spInstance->queueReceived(objId, action, delay, event, time);
}

u32 ItemNet::packHitDragged(void* packet, ItemObj* obj, bool send) {
  u8* data = packObj((u8*)packet, obj, send);
  if (obj && send) {
    return (u32)sendHitDragged(obj->getObjId());
  }
  return (u32)data;
}

void ItemNet::startDragged(ItemObj* obj) { obj->ItemObj::vf_30(); }

void ItemNet::initQueue(u8& head, u8& free, Node* nodes) {
  head = NO_NODE;
  free = 0;
  for (int i = 0; i < QUEUE_SIZE; i++) {
    nodes[i].mNext = i + 1;
  }
  nodes[QUEUE_SIZE - 1].mNext = NO_NODE;
}

ItemNet::ItemNet() {
  sBuffer = (ItemEvent*)new u8[ItemEvent::SIZE];
  mSendNodes = new Node[QUEUE_SIZE];
  mReceiveNodes = new Node[QUEUE_SIZE];
  mSendEntries = new Entry[QUEUE_SIZE];
  mReceiveEntries = new Entry[QUEUE_SIZE];
  initQueue(mSendHead, mSendFree, mSendNodes);
  initQueue(mReceiveHead, mReceiveFree, mReceiveNodes);
  packObj(nullptr, nullptr, true);
  mMaxQueued = 0;
}

ItemNet::~ItemNet() {}

u8 ItemNet::getUseEventSize() { return 3; }

u8 ItemNet::getThrowEventSize(ItemObjId objId) {
  return (u8)ItemObjParamTable::sParams[objId].mPacketSize + sizeof(sBuffer->mTime);
}

u8 ItemNet::getHitDraggedEventSize() { return 20; }

u8 ItemNet::getHitEventSize() { return 5; }

u8 ItemNet::getTargetEventSize() { return 5; }

u8 ItemNet::getLoseTargetEventSize() { return 4; }

u8 ItemNet::getDropEventSize() { return 20; }

u8 ItemNet::getEventSize(ItemObjId objId, s32 action) {
  switch (action) {
  case ACTION_USE:
    return getUseEventSize();
  case ACTION_THROW:
    return getThrowEventSize(objId);
  case ACTION_HIT_DRAGGED:
    return getHitDraggedEventSize();
  case ACTION_HIT:
    return getHitEventSize();
  case ACTION_TARGET:
    return getTargetEventSize();
  case ACTION_LOCK_ON:
    return getLoseTargetEventSize();
  case ACTION_DROP:
    return getDropEventSize();
  default:
    return 0;
  }
}

} // namespace Item
