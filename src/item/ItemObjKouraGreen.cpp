#define NW4R_MATH_BROADWAY
#include "item/ItemObjKouraGreen.hpp"

#include "effect/Items.hpp"
#include "item/ItemNet.hpp"
#include "item/ItemNormalize.hpp"
#include "item/ItemPlayer.hpp"
#include "system/RaceGlobals.hpp"

// TODO: rename these once item/ItemNet.cpp is decompiled.
namespace Item {

ItemObj** ItemObjKouraGreen::create(s32 count) {
  ItemObj** objs = new ItemObj*[count];
  for (int i = 0; i < count; i++) {
    objs[i] = new ItemObjKouraGreen;
  }
  return objs;
}

extern const ItemBehavior kouraGreenBehavior = {
    true, true, OBJ_KOURA_GREEN, 1, 0, false, USE_TYPE_THROW, nullptr,
};

extern const ItemBehavior tripleKouraGreenBehavior = {
    true, true, OBJ_KOURA_GREEN, 3, 1, false, USE_TYPE_CIRCLE, nullptr,
};

const ItemObjParam ItemObjKouraGreen::sParam = {
    ItemObjKouraGreen::create,
    12, 32, -1, -1,
    false, false, false,
    &ItemObj::updateKouraGreen,
    ItemObjKouraGreen::pack, 0, false,
    17000.0f, 2.0f, 31.0f, 70.0f, 34.0f, 1.0f, 2.1f, 0.03f, 0.03f, 0.002f,
    true, true, true, false,
    1, 250, 251, 252,
    1.0f, true,
};

f32 ItemObjKouraGreen::getBounceScaleFactor() { return 1.0f; }

f32 ItemObjKouraGreen::getScaleFactor() { return 2.0f; }

f32 ItemObjKouraGreen::getThrowGrowthFactor() { return 2.0f; }

f32 ItemObjKouraGreen::getGrowthFactor() { return 2.0f; }

// Returns true if the shell goes forward.
bool ItemObjKouraGreen::initThrow(ItemPlayerObj* holder) {
  if (holder->mPlayer->mFlags & ItemPlayer::FLAG_STICK_DOWN) {
    startSlide(holder, RaceGlobals::isBattle ? 3 : 4, false, false, 50.0f);
    mDelta = mSpeed;
    return false;
  }
  startSlide(holder, RaceGlobals::isBattle ? 7 : 9, true, false, 85.0f);
  mDelta = mSpeed;
  return true;
}

void ItemObjKouraGreen::update() {
  EGG::Vector3f lastPos = *mCurPos;
  if (mTimer > 900) {
    mBouncesLeft = 0;
  }
  if (mTimer > 1500) {
    breakByObject(true);
    return;
  }
  updateSlide(105.0f);
  calcSlideAngle();
  holdSound(248, 0.0f);
  VEC3Sub(&mDelta, mCurPos, &lastPos);
}

void ItemObjKouraGreen::calcModel() {
  ItemObj::calcModel();
  if (isTrailVisible(false)) {
    s32 age = mTimer;
    bool isHidden = (mFlags74 & 0x100) != 0;
    Effects::Mgr::sInstance->mItems->updateKouraGreen(mEffectIdx, getModelPos(), mScaleFactor,
                                                       mDelta, age, !isHidden);
  } else {
    Effects::Mgr::sInstance->mItems->fadeKouraGreen(mEffectIdx);
  }
}

void ItemObjKouraGreen::calcModelClipped() {
  ItemObj::calcModelClipped();
  if (isTrailVisible(false)) {
    Effects::Mgr::sInstance->mItems->updateKouraGreen(mEffectIdx, mPos, mScaleFactor, mDelta, mTimer,
                                             !(mFlags74 & 0x100));
  } else {
    Effects::Mgr::sInstance->mItems->fadeKouraGreen(mEffectIdx);
  }
}

u32 ItemObjKouraGreen::pack(void* packet, ItemObj* obj, bool send) {
  ItemObjKouraGreen* shell = (ItemObjKouraGreen*)obj;
  if (shell && send) {
    shell->mIsReversed = VEC3Dot(&shell->mSpeed, &shell->mDir) < 0.0f;
    ItemNet::packFlag(shell->mIsReversed, &shell->mSpeed.y);
  }
  u8* end = ItemNet::packObj((u8*)packet, shell, send);
  if (shell && !send) {
    shell->mIsReversed = ItemNet::readFlag(shell->mSpeed.y);
  }
  if (shell && send) {
    return (u32)ItemNet::sendThrow(OBJ_KOURA_GREEN);
  }
  return (u32)end;
}

void ItemObjKouraGreen::vf_30() {
  ItemObj::vf_30();
  s32 bounces;
  if (mFlags78 & FLAG78_THROWN) {
    bounces = RaceGlobals::isBattle ? 7 : 9;
  } else {
    bounces = RaceGlobals::isBattle ? 3 : 4;
  }
  initSlide(bounces, mIsReversed, false);
}

void ItemObjKouraGreen::loadModel() {
  if (RaceGlobals::isTeamMode) {
    ItemObj::loadModel("koura_green", "koura_s", nullptr, 0, 0);
    loadTeamModel();
  } else {
    ItemObj::loadModel("koura_green", "koura_s", nullptr, 0, 0);
  }
}

s32 ItemObjKouraGreen::onBreak() {
  if (!mClipInfo->isClipped()) {
    Effects::Mgr::sInstance->mItems->createKouraGreenBreak(getModelPos(), mScaleFactor);
    Effects::Mgr::sInstance->mItems->fadeKouraGreen(mEffectIdx);
  }
  return ItemObj::onBreak();
}

void ItemObjKouraGreen::onRemove() {
  Effects::Mgr::sInstance->mItems->fadeKouraGreen(mEffectIdx);
  ItemObj::onRemove();
}

void ItemObjKouraGreen::onSpawn() {
  ItemObj::onSpawn();
  Effects::Mgr::sInstance->mItems->killKouraGreen(mEffectIdx);
}

} // namespace Item
