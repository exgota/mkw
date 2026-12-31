#define NW4R_MATH_BROADWAY
#include "item/ItemObjBreak.hpp"

#include "effect/Items.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemNet.hpp"

namespace Item {

bool ItemObjDisappear::startDisappear(bool force) {
  if (!force && canSendSpawn()) {
    if (isHitEarly()) {
      return false;
    }
    mFlags78 |= FLAG78_DISAPPEAR_DRAGGED;
    mUpdate = nullptr;
    return true;
  }
  if (isDying()) {
    return false;
  }

  if (!getParam()._14) {
    setUpdate(&ItemObj::updateDisappear);
  }
  mFlags74 |= 2;
  mFlags78 |= 0x80;
  if (mEntity) {
    removeBoxCol();
    mFlags7c |= 0x200000;
  }
  // Objects that fell out of the course get smaller, the others burst.
  mIsShrinking = mPos.y < 0.0f;
  if (mIsShrinking) {
    mFlags78 |= FLAG78_FIXED_SCALE;
  }
  mDisappearTimer = mIsShrinking ? 30 : 6;
  if (!mClipInfo->isClipped() && !mIsShrinking) {
    Effects::Mgr::sInstance->mItems->createDisappear(getModelPos());
  }
  if (!mIsShrinking) {
    setVisible(false, true);
  }
  return true;
}

void ItemObjDisappear::disappear(bool sendEvent) {
  if (!(mFlags7c & FLAG7C_ONLINE)) {
    startDisappear(false);
  } else if (startDisappear(false) && sendEvent) {
    ItemNet::sendHit(mObjId, ItemNet::HIT_DISAPPEAR, 12, getEventIdx());
  }
}

void ItemObjDisappear::updateDisappear() {
  if (mIsShrinking) {
    VEC3Add(&mPos, &mPos, &mSpeed);
    mScaleFactor *= ((f32)mDisappearTimer - 1.0f) / (f32)mDisappearTimer;
    mScaleFactor = mScaleFactor < 0.001f ? 0.001f : mScaleFactor;
    fixScale();
  }
  if (--mDisappearTimer <= 0) {
    ItemManager::spInstance->mObjHolders[mObjId].despawn(this);
  }
}

bool ItemObjDisappear::startExplode(bool force) {
  setVisible(false, true);
  if (!force && canSendSpawn()) {
    if (isHitEarly()) {
      return false;
    }
    mFlags78 |= FLAG78_EXPLODE_DRAGGED;
    mUpdate = nullptr;
    return true;
  }
  if (isDying()) {
    return false;
  }
  setUpdate(&ItemObj::updateExplode);
  mFlags74 |= 2;
  mFlags78 |= 0x80;
  return true;
}

void ItemObjDisappear::explode(bool sendEvent) {
  if (!(mFlags7c & FLAG7C_ONLINE)) {
    startExplode(false);
  } else if (startExplode(false) && sendEvent) {
    ItemNet::sendHit(mObjId, ItemNet::HIT_EXPLODE, 12, getEventIdx());
  }
}

void ItemObjDisappear::updateExplode() {
  ItemManager::spInstance->mObjHolders[mObjId].despawn(this);
}

void ItemObjDisappear::disappearDragged() { startDisappear(true); }

void ItemObjDisappear::explodeDragged() { startExplode(true); }

} // namespace Item
