#define NW4R_MATH_BROADWAY
#include "geo/obj/SphereTest.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemMath.hpp"
#include "item/ItemNet.hpp"
#include "item/ItemPlayer.hpp"
#include "item/ItemRandom.hpp"
#include "kart/KartMove.hpp"
#include "system/RaceGlobals.hpp"

#include <nw4r/math/mathTriangular.hpp>

namespace Item {

ItemInventory::ItemInventory() {}

// Directions in which one, two or three dropped items fly off.
struct DropDir {
  f32 x;
  f32 y;
};
static const DropDir sDropDirs[3][3] = {
    {{1.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}},
    {{-0.5f, 0.8660254f}, {-0.5f, -0.8660254f}, {0.0f, 0.0f}},
    {{1.0f, 0.0f}, {-0.5f, 0.8660254f}, {-0.5f, -0.8660254f}},
};

void ItemInventory::reset() { clearItem(); }

void ItemInventory::init(ItemPlayer* player) {
  mPlayer = player;
  clearItem();
  mIsRemote = player->mIsRemote;
}

void ItemInventory::releaseDropped() {
  mCount--;
  ItemObj* obj = mDropped[mCount];
  ItemManager::spInstance->getObjHolder(obj->mObjId)->release(obj);
  mPlayer->onDrop(obj);

  const EGG::Vector3f& pos = mPlayer->getPos();
  const EGG::Vector3f& speed = *playerPointers_getSpeed(mPlayer);
  f32 scale = 0.7f;
  obj->mSpeed.x += speed.x * scale;
  obj->mSpeed.y += speed.y * scale;
  obj->mSpeed.z += speed.z * scale;
  obj->mPos = pos;

  EGG::Vector3f front;
  mPlayer->getBodyFront(front);
  obj->setAxes(front);
  obj->drop(0, pos, speed, mPlayer->kartMove()->smoothedUp());
  obj->onRelease();
}

void ItemInventory::calcDrop() {
  if (mDropTimer > 0) {
    mDropTimer--;
    if (mDropTimer == 7 || mDropTimer == 5 || mDropTimer == 3) {
      releaseDropped();
      if (mCount == 0) {
        clearItem();
      }
    }
  }
}

void ItemInventory::eject() {
  Util::Random* random = RaceGlobals::isTimeTrial ? nullptr : getRandom();

  u16 angle = random ? (u16)random->nextU32(0x10000) : 5000;
  f32 sin;
  f32 cos;
  nw4r::math::SinCosIdx(&sin, &cos, angle);
  ItemObjId objId = ItemBehavior::sBehaviors[mItem].mObjId;
  f32 spread = ItemObjParamTable::sParams[objId].mIsUpright ? 20.0f : 15.0f;
  sin *= spread;
  cos *= spread;

  const EGG::Vector3f& pos = mPlayer->getPos();
  ItemManager::spInstance->getObjHolder(ItemBehavior::sBehaviors[mItem].mObjId)
      ->spawn(mCount, mDropped, mPlayer->mPlayerIdx, pos, false);

  ItemObj* obj;
  for (int i = 0; i < mCount; i++) {
    f32 y;
    f32 x = sDropDirs[mCount - 1][i].x;
    y = sDropDirs[mCount - 1][i].y;
    x *= 1.0f + (random ? random->nextF32(0.2f) : 0.1f);
    y *= 1.0f + (random ? random->nextF32(0.2f) : 0.1f);
    f32 side;
    f32 front;
    front = x * cos - y * sin;
    side = y * cos + x * sin;

    obj = mDropped[i];
    EGG::Vector3f dir;
    mPlayer->getBodyFront(dir);
    VEC3Scale(&obj->mSpeed, &dir, front);
    mPlayer->getBodyForward(dir);
    addScaled(obj->mSpeed, dir, side);
    obj->mScale.x = obj->mScale.y = obj->mScale.z = obj->mScaleFactor = 0.05f;
  }
}

void ItemInventory::lose() {
  if (mForcedByCapacity) {
    discard(true);
  } else {
    mDropTimer = 10;
    eject();
  }
}

void ItemInventory::calc() {
  calcDrop();
  calcGolden();
}

void ItemInventory::calcGolden() {
  if (mGolden && mGoldenTimer != 0 && mDropTimer == 0) {
    mGoldenTimer--;
    if (mGoldenTimer == 0) {
      if (RaceGlobals::isOnline && mPlayer->mIsHuman) {
        ItemNet::sendUse(ItemBehavior::sBehaviors[mItem].mObjId, 12);
      }
      useItem(1);
    }
  }
}

void ItemInventory::setItem(ItemId itemId, s32 count, bool forcedByCapacity) {
  mItem = itemId;
  mCount = count;
  mDropTimer = 0;
  mForcedByCapacity = forcedByCapacity;
  mGolden = ItemBehavior::sBehaviors[itemId]._10;
  mGoldenTimer = 0;
  mGoldenCooldown = 0;
}

void ItemInventory::setItem(ItemId itemId, bool forcedByCapacity) {
  mItem = itemId;
  mCount = ItemBehavior::sBehaviors[itemId].mCount;
  mDropTimer = 0;
  mForcedByCapacity = forcedByCapacity;
  mGolden = ItemBehavior::sBehaviors[itemId]._10;
  mGoldenTimer = 0;
  mGoldenCooldown = 0;
}

void ItemInventory::useItem(s32 count) {
  mCount -= count;
  if (mCount == 0) {
    clearItem();
  }
}

void ItemInventory::clear() { clearItem(); }

void ItemInventory::discard(bool) {
  if (mDropTimer != 0) {
    for (int i = 0; i < mCount; i++) {
      ItemManager::spInstance->getObjHolder(mDropped[i]->mObjId)->despawn(mDropped[i]);
    }
  }
  clearItem();
}

bool ItemInventory::startGolden(s32 time) {
  if (mGoldenTimer != 0) {
    return false;
  }
  mGoldenTimer = time;
  return true;
}

void ItemInventory::setGoldenCooldown(s32 time) { mGoldenCooldown = mGoldenTimer - time; }

} // namespace Item
