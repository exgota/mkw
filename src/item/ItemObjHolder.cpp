#define NW4R_MATH_BROADWAY
#include "item/ItemObjHolder.hpp"

#include <nw4r/math/mathTypes.hpp>

#include "driver/DriverManager.hpp"
#include "geo/BoxColManager.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemNet.hpp"
#include "item/ItemNormalize.hpp"
#include "item/ItemObjGesso.hpp"
#include "item/ItemObjKouraRed.hpp"
#include "item/ItemObjKouraTogezo.hpp"
#include "item/ItemObjKumo.hpp"
#include "item/ItemObjPow.hpp"
#include "item/ItemObjThunder.hpp"
#include "item/ItemSlot.hpp"
#include "kart/KartObjectManager.hpp"
#include "net/packets/ITEM.hpp"
#include "system/RaceGlobals.hpp"

namespace Item {

enum {
  // ItemObj::mFlags74
  FLAG74_SKIPPED = 0x100,
  // ItemObj::mFlags7c
  FLAG7C_NEW_REMOTE = 0x4,
  FLAG7C_ACTIVE = 0x12,
  FLAG7C_HAS_BOX_COL = 0x800,
};

void calcGesso() {
  GessoManager::spInstance->calc();
}

void startGesso(u8 playerIdx) { GessoManager::spInstance->start(playerIdx); }

void removeAllGesso() { GessoManager::spInstance->removeAll(); }

ItemObjHolder::ItemObjHolder() {}

inline s32 getCapacity(ItemObjId objId) { return ItemObjParamTable::sParams[objId].mCapacity; }

void ItemObjHolder::init(ItemObjId objId, s32* nextIdx) {
  s32 capacity = getCapacity(objId);
  int i;
  s32 idx = *nextIdx;
  mObjId = objId;
  mObjs = ItemObjParamTable::sParams[objId].mCreate(capacity);
  mCapacity = capacity;
  mCapacity2 = ItemObjParamTable::sParams[objId].mCapacity2;
  mBodyCount = 0;
  mSpawnedCount = 0;
  mThrownCount = 0;
  mNextEventIdx = 0;
  mLimit = ItemObjParamTable::sParams[objId].mLimit;
  for (i = 0; i < capacity; i++) {
    mObjs[i]->init(idx++, i, objId);
  }
  *nextIdx = idx;
}

void ItemObjHolder::loadModels() {
  for (int i = 0; i < mCapacity; i++) {
    mObjs[i]->hide();
  }
}

void ItemObjHolder::spawn(s32 count, ItemObj** objs, u8 playerIdx, const EGG::Vector3f& pos,
                          bool arg) {
  if (mBodyCount + count > mCapacity) {
    while (mBodyCount + count > mCapacity) {
      despawnOldest();
    }
  }
  for (int i = 0; i < count; i++) {
    *objs = mObjs[mBodyCount++];
    (*objs)->spawn(mObjId, playerIdx, pos, arg);
    objs++;
  }
}

s32 ItemObjHolder::find(const ItemObj* obj, s32 first, s32 last) const {
  for (; first < last; first++) {
    if (mObjs[first] == obj) {
      return first;
    }
  }
  return last;
}

void ItemObjHolder::despawn(ItemObj* obj) {
  s32 i = find(obj, 0, mBodyCount);
  if (i < mThrownCount) {
    s32 last = --mThrownCount;
    for (; i < last; i++) {
      mObjs[i] = mObjs[i + 1];
    }
  }
  if (i < mSpawnedCount) {
    mSpawnedCount--;
    mObjs[i] = mObjs[mSpawnedCount];
    i = mSpawnedCount;
  }
  if (i < mBodyCount) {
    mBodyCount--;
    mObjs[i] = mObjs[mBodyCount];
    i = mBodyCount;
  }
  mObjs[i] = obj;
  obj->finishRemove();
  obj->mFlags78 &= ~FLAG78_ACTIVE;
}

void ItemObjHolder::release(ItemObj* obj) {
  s32 i = find(obj, mSpawnedCount, mBodyCount);
  if (mSpawnedCount < i) {
    mObjs[i] = mObjs[mSpawnedCount];
    mObjs[mSpawnedCount] = obj;
  }
  mSpawnedCount++;
  if (!(obj->mFlags7c & FLAG7C_HELD) && (obj->mFlags78 & FLAG78_1)) {
    obj->mEventIdx = ItemNet::makeEventIdx(obj, (obj->mFlags78 & FLAG78_WAS_DRAGGED) != 0);
  }
  obj->mFlags78 |= FLAG78_ACTIVE;
  if (ItemObjParamTable::sParams[mObjId].mBigRadius > 0.0f && !obj->mEntity) {
    obj->initBoxCol(false);
    obj->mFlags7c |= FLAG7C_HAS_BOX_COL;
  }
  obj->mTimer = 0;
  obj->initLight();
}

// Moves the objects that nobody has to see again to the front, one step at a time.
bool ItemObjHolder::sortByAge() {
  static const u32 sFlags[15] = {
      0x40,     0x80, 0x100, 0x80000, 0x200000, 0x800, 0x400000, 0x1,
      0x800000, 0x2,  0x20,  0x4,     0x8,      0x10,  0x200,
  };

  s32 i = RaceGlobals::frameMod8;
  bool isFirst = i == 0;
  s32 count = mObjId == OBJ_BANANA ? mThrownCount - 3 : mThrownCount;
  for (; i < count; i += 8) {
    if (i == 0) {
      continue;
    }
    ItemObj* previous;
    ItemObj* obj = mObjs[i];
    previous = mObjs[i - 1];
    if (previous->mFlags78 & FLAG78_DYING) {
      continue;
    }
    if (previous->canExpire()) {
      if (obj->canExpire()) {
        for (int j = 0; j < 15; j++) {
          if (obj->mGround.mKclFlags & sFlags[j]) {
            break;
          }
          if (previous->mGround.mKclFlags & sFlags[j]) {
            mObjs[i - 1] = obj;
            mObjs[i] = previous;
            break;
          }
        }
      }
    } else if (obj->canExpire()) {
      mObjs[i - 1] = obj;
      mObjs[i] = previous;
    }
  }
  return isFirst;
}

static inline bool updateMin(f32& min, f32 value) {
  if (value < min) {
    min = value;
    return true;
  }
  return false;
}

void ItemObjHolder::calc() {
  s32 count = getSpawnedCount();
  if (mLimit > 1 &&
      (mLimit - getTotalCount() < 2 || ItemManager::spInstance->mSpareObjCount > -5)) {
    if (sortByAge() &&
        (mLimit - getTotalCount() < 1 || ItemManager::spInstance->mSpareObjCount > 0)) {
      expireOldest();
    }
  }

  if (!RaceGlobals::isOnline) {
    for (int i = 0; i < count; i++) {
      if (mObjs[i]->calc(false)) {
        count = mSpawnedCount;
        i--;
      }
    }
    return;
  }

  ItemObj* obj;
  for (int i = 0; i < count; i++) {
    obj = mObjs[i];
    bool isNew = obj->mFlags7c >> 2 & 1;
    if ((obj->mFlags7c & FLAG7C_HELD) &&
        DriverManager::isThrowing(obj->mPlayerIdx, obj)) {
      obj->mDelay++;
      obj->mLateFrames++;
      obj->calcHeldPos(nullptr);
      continue;
    }

    s32 lateFrames = obj->mLateFrames;
    if (!isNew && lateFrames <= 0) {
      if (lateFrames < 0 && obj->mTimer > 60 && obj->mClipInfo->isClipped()) {
        if (RaceGlobals::isUpdateFrame(obj->mIdx)) {
          obj->mDelay++;
          obj->mLateFrames++;
          if (obj->mFlags7c & FLAG7C_FOLLOWS_HAND) {
            obj->calcHeldPos(nullptr);
          }
          obj->mFlags74 |= FLAG74_SKIPPED;
          continue;
        }
      }
      if (obj->calc(false)) {
        count = mSpawnedCount;
        i--;
      }
      if ((obj->mFlags7c & FLAG7C_HELD) && (obj->mFlags7c & FLAG7C_FOLLOWS_HAND)) {
        obj->calcHeldPos(nullptr);
      }
    } else {
      // Run several frames at once to catch up with the console that threw the object.
      s32 steps = 1;
      f32 minDistance = 999998000000.0f;
      if (obj->mEntity || mObjId == OBJ_KOURA_TOGEZO) {
        if (isNew) {
          steps = (lateFrames < 60 ? 60 : lateFrames) + 1;
          obj->mFlags7c &= ~FLAG7C_NEW_REMOTE;
        } else if (mObjId != OBJ_KOURA_TOGEZO && mObjId != OBJ_KOURA_RED) {
          steps = 2;
          while (lateFrames >>= 3) {
            steps++;
          }
        }
      }
      BoxColManager::spInstance->initIterators(obj->mPos, 100.0f * steps + obj->getRadius(false),
                                               0xe);
      obj->mDelay++;
      obj->mLateFrames++;
      EGG::Vector3f lastPos = obj->mLastPos;
      do {
        obj->mDelay--;
        obj->mLateFrames--;
        if (obj->calc(true)) {
          count = mSpawnedCount;
          i--;
          break;
        }
        // The object starts where it was closest to its owner.
        if (isNew) {
          f32 distance = PSVECSquareDistance((const Vec*)
              &Kart::KartObjectManager::spInstance->getObject(obj->mPlayerIdx)->getPos(),
              (const Vec*)&obj->mPos);
          if (!updateMin(minDistance, distance)) {
            break;
          }
        }
        steps--;
      } while (steps > 0);
      if (isNew && obj->mLateFrames > 20) {
        obj->mLateFrames = 20;
      }
      if ((obj->mFlags7c & FLAG7C_HELD) && (obj->mFlags7c & FLAG7C_FOLLOWS_HAND)) {
        obj->calcHeldPos(&lastPos);
      }
    }
  }
}

void ItemObjHolder::expireOldest() {
  if (mSpawnedCount > 0) {
    mObjs[0]->expireIfOld();
  }
}

bool ItemObjHolder::despawnOldest() {
  if (mSpawnedCount > 0) {
    despawn(mObjs[0]);
    if (mSpawnedCount > 1) {
      ItemObj* first = mObjs[0];
      int i;
      for (i = 0; i < mSpawnedCount - 1; i++) {
        mObjs[i] = mObjs[i + 1];
      }
      mObjs[i] = first;
    }
    return true;
  }
  return false;
}

void ItemObjHolder::despawnAll() {
  switch (mObjId) {
  default:
    while (despawnOldest()) {
    }
    break;
  case OBJ_GESSO:
    GessoManager::spInstance->removeAll();
    break;
  case OBJ_POW:
    PowManager::spInstance->removeAll();
    break;
  case OBJ_KUMO:
    break;
  }
}

void ItemObjHolder::calcModels() {
  s32 count = mBodyCount;
  for (int i = 0; i < count; i++) {
    ItemObj* obj = mObjs[i];
    if (obj->mClipInfo->isClipped()) {
      obj->calcModelClipped();
    } else {
      obj->calcModel();
    }
  }
}

void ItemObjHolder::onThrown(ItemObj* obj) {
  s32 i = find(obj, 0, mSpawnedCount);
  if (i >= mThrownCount) {
    mObjs[i] = mObjs[mThrownCount];
    mObjs[mThrownCount] = obj;
    mThrownCount++;
  }
}

void ItemObjHolder::breakAll() {
  for (int i = 0; i < mSpawnedCount; i++) {
    mObjs[i]->breakByObject(true);
  }
}

template <typename T>
inline T* toPointer(T* p) {
  return p;
}

bool ItemObjHolder::processEvent(s32 action, s32 delay, ItemEvent& event, u32 time,
                                 bool isLastTry) {
  ItemSlotTable* slotTable;
  switch (action) {
  case ItemNet::ACTION_USE: {
    slotTable = toPointer(ItemSlotTable::spInstance);
    switch (mObjId) {
    case OBJ_GESSO:
    case OBJ_POW:
    case OBJ_THUNDER:
      if (slotTable->isTooEarly(mObjId, true)) {
        return false;
      }
    }
    if (mObjId == OBJ_THUNDER) {
      ItemObjThunder::activate((u8)ItemNet::readPlayerIdx(event));
      slotTable->resetThunderTimer();
    }
    if (mObjId == OBJ_GESSO) {
      GessoManager::spInstance->start(ItemNet::readPlayerIdx(event));
      slotTable->resetGessoTimer();
    }
    if (mObjId == OBJ_POW) {
      PowManager::spInstance->start(ItemNet::readPlayerIdx(event));
      slotTable->resetPowTimer();
    }
    if (mObjId == OBJ_KUMO) {
      ItemManager* manager = toPointer(ItemManager::spInstance);
      manager->spawnKumo(ItemNet::readPlayerIdx(event));
    }
    return false;
  }
  case ItemNet::ACTION_THROW: {
    ItemObj* obj = spawnFromEvent(delay, event, false, false, false);
    if (!obj) {
      return false;
    }
    ItemManager::spInstance->getPlayer(obj->mPlayerIdx)->onRemoteThrow(obj);
    return false;
  }
  case ItemNet::ACTION_HIT_DRAGGED:
    spawnFromEvent(delay, event, true, false, false);
    return false;
  case ItemNet::ACTION_HIT:
    if (processHit(event)) {
      return false;
    }
    break;
  case ItemNet::ACTION_TARGET:
    if (processTarget(event)) {
      return false;
    }
    break;
  case ItemNet::ACTION_LOCK_ON:
    if (processLockOn(event)) {
      return false;
    }
    break;
  case ItemNet::ACTION_DROP:
    spawnFromEvent(delay, event, false, true, false);
    return false;
  default:
    return false;
  }
  if (isLastTry) {
    return true;
  }
  ItemNet::queue(mObjId, action, delay, event, time);
  return false;
}

ItemObj* ItemObjHolder::spawnFromEvent(s32 delay, ItemEvent& event, bool isDragged,
                                       bool isDropped, bool arg) {
  u16 objIdx = ItemNet::readObjIdx(event, mObjId);
  u8 playerIdx = ItemNet::getOwner(objIdx);
  for (int i = 0; i < mSpawnedCount; i++) {
    if (mObjs[i]->mEventIdx == objIdx) {
      despawn(mObjs[i]);
    }
  }
  if (mBodyCount >= mCapacity) {
    if (!isDragged) {
      ItemNet::sendHit(mObjId, ItemNet::HIT_DISAPPEAR, 12, objIdx);
    }
    return nullptr;
  }

  ItemObj* obj = mObjs[mBodyCount++];
  obj->spawnFromEvent(mObjId, event, isDragged, isDropped, playerIdx);
  release(obj);
  obj->mDelay = delay;
  obj->mLateFrames = delay;
  if (isDragged && (objIdx & 0xff) == 0x80) {
    obj->releaseFromTrail();
  }
  if (isDragged) {
    ItemNet::startDragged(obj);
  } else if (isDropped) {
    obj->vf_34();
  } else {
    obj->vf_30();
  }
  obj->mFlags7c |= FLAG7C_REMOTE;
  if (isDragged) {
    if (obj->mFlags78 & FLAG78_BREAK_DRAGGED) {
      obj->breakDragged();
    }
    if (obj->mFlags78 & FLAG78_DISAPPEAR_DRAGGED) {
      obj->disappearDragged();
    }
    if (obj->mFlags78 & FLAG78_EXPLODE_DRAGGED) {
      obj->explodeDragged();
    }
  }
  obj->mFlags7c |= FLAG7C_NEW_REMOTE;
  return obj;
}

bool ItemObjHolder::processHit(ItemEvent& event) {
  u16 objIdx = ItemNet::readObjIdx(event, mObjId);
  u8 playerIdx;
  s32 type;
  ItemNet::readHit(event, playerIdx, type);
  bool found = false;
  for (int i = 0; i < mSpawnedCount; i++) {
    ItemObj* obj = mObjs[i];
    if (objIdx == obj->mEventIdx && (obj->mFlags7c & FLAG7C_ACTIVE)) {
      found = true;
      if (type < ItemNet::HIT_DISAPPEAR) {
        nw4r::math::VEC3Scale(&obj->mSpeed, &obj->mSpeed, 0.3f);
      }
      switch (type) {
      case ItemNet::HIT_BREAK:
        obj->breakSelf(false);
        break;
      case ItemNet::HIT_BREAK_BY_OBJECT:
        obj->breakByObject(false);
        break;
      case ItemNet::HIT_BREAK_BY_PLAYER:
        if (mObjId != OBJ_KOURA_RED || ((ItemObjKouraRed*)obj)->canHit(playerIdx)) {
          obj->onHitByPlayer(playerIdx);
        }
        break;
      case ItemNet::HIT_DISAPPEAR:
        obj->disappear(false);
        break;
      case ItemNet::HIT_EXPLODE:
        obj->explode(false);
        break;
      }
    }
  }
  return found;
}

bool ItemObjHolder::processTarget(ItemEvent& event) {
  u32 objIdx = ItemNet::readObjIdx(event, mObjId);
  bool found = false;
  for (int i = 0; i < mSpawnedCount; i++) {
    ItemObj* obj = mObjs[i];
    if (objIdx == obj->mEventIdx) {
      found = true;
      if (mObjId == OBJ_KOURA_RED) {
        ((ItemObjKouraRed*)obj)->setTarget(ItemNet::readTarget(event));
      }
      if (mObjId == OBJ_KOURA_TOGEZO) {
        ((ItemObjKouraTogezo*)obj)->setTarget(ItemNet::readTarget(event));
      }
      if (mObjId == OBJ_KUMO) {
        u8 count;
        u8 from;
        u8 to;
        s32 state;
        ItemNet::readKumo(event, from, to, count, state);
        switch (state) {
        case ItemObjKumo::NET_STATE_PASS:
          ((ItemObjKumo*)obj)->onPassEvent(count, from, to);
          break;
        case ItemObjKumo::NET_STATE_ATTACH:
          ((ItemObjKumo*)obj)->onAttachEvent(count, from, to);
          break;
        case ItemObjKumo::NET_STATE_LOSE:
          ((ItemObjKumo*)obj)->onLoseEvent(count, from, to, false);
          break;
        case ItemObjKumo::NET_STATE_STRIKE:
          ((ItemObjKumo*)obj)->onStrikeEvent(count, to);
          break;
        }
      }
    }
  }
  return found;
}

bool ItemObjHolder::processLockOn(ItemEvent& event) {
  u32 objIdx = ItemNet::readObjIdx(event, mObjId);
  bool found = false;
  for (int i = 0; i < mSpawnedCount; i++) {
    ItemObj* obj = mObjs[i];
    if (objIdx == obj->mEventIdx) {
      found = true;
      if (mObjId == OBJ_KOURA_RED) {
        ((ItemObjKouraRed*)obj)->loseTarget();
      }
    }
  }
  return found;
}

s32 ItemObjHolder::getTotalCount() const {
  if (RaceGlobals::isOnline) {
    return mSpawnedCount + Net::ITEMHandler::getInstance()->getObjCount(mObjId);
  }
  s32 bodyCount = mBodyCount;
  s32 heldCount = ItemPlayer::getHeldCount(mObjId);
  return heldCount + bodyCount;
}

u16 ItemObjHolder::getNextEventIdx() {
  u16 idx = mNextEventIdx++;
  if (mNextEventIdx >= 0x80) {
    mNextEventIdx = 0;
  }
  return idx;
}

// Nothing reads these two.
extern const s32 sHitObjCount = OBJ_COUNT;
extern const s32 sNoHitReaction = HIT_REACTION_NONE;

const s32 sHitReactions[OBJ_COUNT][OBJ_COUNT] = {
    {2, 2, 2, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0}, // OBJ_KOURA_GREEN
    {2, 2, 2, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0}, // OBJ_KOURA_RED
    {2, 2, 1, 1, 1, 2, 0, 1, 0, 2, 0, 0, 0, 0, 0}, // OBJ_BANANA
    {1, 1, 1, 1, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0}, // OBJ_KINOKO
    {1, 1, 1, 1, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0}, // OBJ_STAR
    {2, 2, 2, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0}, // OBJ_KOURA_TOGEZO
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // OBJ_THUNDER
    {0, 0, 1, 1, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0}, // OBJ_FIB
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // OBJ_KINOKO_BIG
    {2, 2, 2, 1, 1, 2, 0, 1, 0, 2, 0, 0, 0, 0, 0}, // OBJ_BOMB
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // OBJ_GESSO
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // OBJ_POW
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // OBJ_KINOKO_POWERFUL
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // OBJ_KILLER
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // OBJ_KUMO
};

} // namespace Item
