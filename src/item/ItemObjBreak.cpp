#define NW4R_MATH_BROADWAY
#include "item/ItemObjBreak.hpp"

#include "item/ItemManager.hpp"
#include "item/ItemMath.hpp"
#include "item/ItemNet.hpp"
#include "item/ItemRandom.hpp"

namespace Item {

inline void mirror(EGG::Vector3f& out, const EGG::Vector3f& v) { VEC3Scale(&out, &v, -1.0f); }

s32 ItemObjBreak::startBreak(bool force) {
  if (isDying()) {
    return BREAK_NOT;
  }
  if (!force && canSendSpawn()) {
    if (isHitEarly()) {
      return BREAK_NOT;
    }
    mFlags78 |= FLAG78_BREAK_DRAGGED;
    mUpdate = nullptr;
    if (mEntity) {
      removeBoxCol();
      mFlags7c |= 0x2000000;
    }
    return BREAK_LATER;
  }

  mBreakTimer = 20;
  s32 ret = onBreak();
  if (ret == 0) {
    return BREAK_NOT;
  }
  if (ret == 1) {
    return BREAK_NOW;
  }
  if (!getParam()._15) {
    mUpdate = &ItemObj::updateBreak;
  }
  mOnHitWall = &ItemObj::onHitWallBreak;
  mFlags74 |= 1;
  mFlags78 |= 0x40;
  if (mEntity) {
    removeBoxCol();
    mFlags7c |= 0x100000;
  }
  return BREAK_NOW;
}

void ItemObjBreak::breakSelf(bool sendEvent) {
  if (startBreak(false) == BREAK_NOW && (mFlags7c & FLAG7C_ONLINE) && sendEvent) {
    ItemNet::sendHit(mObjId, ItemNet::HIT_BREAK, 12, getEventIdx());
  }
}

void ItemObjBreak::breakByObject(bool sendEvent) {
  s32 result = startBreak(false);
  if (result <= BREAK_LATER) {
    startSound(getParam()._60, 0.0f);
  }
  if (result == BREAK_NOW && (mFlags7c & FLAG7C_ONLINE) && sendEvent &&
      mObjId != OBJ_KOURA_TOGEZO) {
    ItemNet::sendHit(mObjId, ItemNet::HIT_BREAK_BY_OBJECT, 12, getEventIdx());
  }
}

void ItemObjBreak::breakByPlayer(bool sendEvent, u8 playerIdx) {
  s32 result = startBreak(false);
  if (result <= BREAK_LATER) {
    startSound(getParam()._64, 0.0f);
  }
  mHitPlayerIdx = playerIdx;
  if (result == BREAK_NOW && isOnline() && sendEvent &&
      !(mObjId == OBJ_KOURA_TOGEZO && isSpinning())) {
    ItemNet::sendHit(mObjId, ItemNet::HIT_BREAK_BY_PLAYER, mHitPlayerIdx, getEventIdx());
  }
}

void ItemObjBreak::updateBreak() {
  if (--mBreakTimer <= 0) {
    ItemManager::spInstance->mObjHolders[mObjId].despawn(this);
  }
}

void ItemObjBreak::onHitWallBreak() {}

void ItemObjBreak::flyAway(const EGG::Vector3f& pos, const EGG::Vector3f& speed,
                           const EGG::Vector3f& dir, bool isReversed) {
  EGG::Vector3f out;
  VEC3Sub(&out, &mPos, &pos);
  EGG::Vector3f side(dir.z, 0.0f, -dir.x);
  if (VEC3Dot(&side, &out) > 0.0f) {
    out = side;
  } else {
    mirror(out, side);
  }

  if (mFlags78 & FLAG78_ON_GROUND) {
    VEC3Sub(&side, &speed, &mSpeed);
    addScaled(mSpeed, side, 0.4f);
    VEC3Scale(&mBreakSpeed, &out, 7.0f + getRandom()->nextF32(2.0f));
    VEC3Add(&mSpeed, &mSpeed, &mBreakSpeed);
  } else {
    VEC3Scale(&mSpeed, &speed, 0.55f);
    VEC3Scale(&mBreakSpeed, &out, 15.0f);
    VEC3Add(&mSpeed, &mSpeed, &mBreakSpeed);
  }
  mIsBreakReversed = isReversed;
}

ItemObjBreak::ItemObjBreak() : mBreakSpeed(0.0f, 0.0f, 0.0f) {}

void ItemObjBreak::breakDragged() {
  startBreak(true);
  startSound(mHitPlayerIdx < 12 ? getParam()._64 : getParam()._60, 0.0f);
}

} // namespace Item
