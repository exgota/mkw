#define NW4R_MATH_BROADWAY
#define VEC3_DTOR_INLINE
#include "item/ItemObjBanana.hpp"

#include "effect/Items.hpp"
#include "item/ItemMath.hpp"
#include "item/ItemNormalize.hpp"
#include "item/ItemPlayer.hpp"
#include "system/RaceGlobals.hpp"

namespace Item {

ItemObj** ItemObjBanana::create(s32 count) {
  ItemObj** objs = new ItemObj*[count];
  for (int i = 0; i < count; i++) {
    objs[i] = new ItemObjBanana;
  }
  return objs;
}

extern const ItemBehavior bananaBehavior = {
    true, true, OBJ_BANANA, 1, 0, false, USE_TYPE_THROW, nullptr,
};

extern const ItemBehavior tripleBananaBehavior = {
    true, true, OBJ_BANANA, 3, 2, false, USE_TYPE_TRAIL, nullptr,
};

const ItemObjParam ItemObjBanana::sParam = {
    ItemObjBanana::create,
    16, 48, -1, -1,
    false, true, false,
    &ItemObj::updateBanana,
    ItemObj::packThrow, 0, false,
    17000.0f, 2.0f, 31.0f, 60.0f, 29.0f, 1.15f, 2.0f, 0.1f, 0.1f, 0.1f,
    true, true, true, false,
    1, 0, 0, 0x101,
    1.0f, true,
};

// Returns true if the banana goes forward.
bool ItemObjBanana::initThrow(ItemPlayerObj* holder) {
  mFlags78 |= FLAG78_4000000 | FLAG78_40000;
  if (holder->mPlayer->mFlags & ItemPlayer::FLAG_STICK_UP) {
    startThrow(holder, 0, true, 85.0f, 40.0f, 10.0f);
    startSound(0x100, 0.0f);
    return true;
  }
  startThrow(holder, 0, false, 85.0f, 40.0f, 10.0f);
  return false;
}

// Tumbles and shrinks after something hit it.
void ItemObjBanana::updateBroken() {
  mSpeed.y -= 2.5f;
  VEC3Add(&mPos, &mPos, &mSpeed);
  f32 side = mAxes.mSide.x * mBreakSpeed.x + mAxes.mSide.z * mBreakSpeed.z;
  f32 front = mAxes.mFront.x * mBreakSpeed.x + mAxes.mFront.z * mBreakSpeed.z;
  EGG::Vector3f turn;
  turn.x = mBreakSpeed.x;
  turn.z = mBreakSpeed.z;
  turn.x *= 0.012f;
  turn.z *= 0.012f;
  if (mIsBreakReversed) {
    VEC3Scale(&turn, &turn, -1.0f);
  }
  mAxes.mUp.x += turn.x;
  mAxes.mUp.z += turn.z;
  if (side * side > front * front) {
    mAxes.mSide.x -= turn.x;
    mAxes.mSide.z -= turn.z;
    mAxes.fixUpSide();
  } else {
    mAxes.mFront.x -= turn.x;
    mAxes.mFront.z -= turn.z;
    mAxes.fixUpFront();
  }

  f32 t = 1.0f / (f32)mBreakTimer;
  mScaleFactor *= 1.0f - t * checkedSqrt(t);
  fixScale();
  updateBreak();
}

void ItemObjBanana::update() {
  if (mFlags78 & 0x40) {
    updateBroken();
    return;
  }

  if (mFlags78 & FLAG78_THROWN) {
    updateThrow(2.2f, 0.999f, 0.0f);
  } else {
    updateThrow(1.8f, 0.97f, 0.0f);
  }
  if ((mFlags74 & FLAG74_HIT_WALL) && !(mFlags74 & 3)) {
    if (mFlags78 & FLAG78_THROWN) {
      mSpeed.y *= 2.0f;
    }
    startSpread();
  }

  f32 t = (mFlags78 & FLAG78_ON_GROUND) ? 1.0f : 0.02f;
  VEC3Lerp(&mAxes.mUp, &mAxes.mUp, &mUp, t);
  mAxes.fixUpFront();

  if ((mFlags78 & FLAG78_ON_GROUND) && !mClipInfo->isClipped()) {
    EGG::Matrix34f mtx;
    mAxes.toMtx(mtx, mPos);
    Effects::Mgr::sInstance->mItems->createBanana(mtx, mScale.y);
  }
}

void ItemObjBanana::vf_30() {
  ItemObj::vf_30();
  ItemObjThrow::initThrow((s32)0);
  if ((mFlags7c & FLAG7C_HELD) && (mFlags78 & FLAG78_THROWN)) {
    startSound(0x100, 0.0f);
  }
}

void ItemObjBanana::loadModel() {
  if (RaceGlobals::isTeamMode) {
    ItemObj::loadModel("banana", "banana_s", nullptr, 0, 0);
    loadTeamModel();
  } else {
    ItemObj::loadModel("banana", "banana_s", nullptr, 0, 0);
  }
}

void ItemObjBanana::onSpawn() { ItemObj::onSpawn(); }

s32 ItemObjBanana::onBreak() {
  if (mUp.y > 0.0f) {
    f32 speed = VEC3Dot(&mSpeed, &mUp);
    if (speed < 30.0f) {
      addScaled(mSpeed, mUp, 30.0f - speed);
    }
  }
  setUpdate(&ItemObj::updateBanana);
  mFlags78 |= FLAG78_FIXED_SCALE;
  return 2;
}

} // namespace Item
