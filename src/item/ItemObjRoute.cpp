#define NW4R_MATH_BROADWAY
#include "item/ItemObjRoute.hpp"

#include "field/CourseModel.hpp"
#include "item/ItemMath.hpp"
#include "item/ItemNormalize.hpp"
#include "item/ItemPlayer.hpp"
#include "item/ItemPlayerObj.hpp"
#include "kart/KartObjectManager.hpp"

namespace Item {

void ItemObjRoute::startRoute(ItemPlayerObj* holder, s32 frames, bool isForward, bool arg,
                              bool breaks, u32 playerIdx, bool pointArg, f32 speed) {
  startSlide(holder, breaks ? 0 : -1, isForward, arg, speed);
  mFreeFrames = frames;
  mInvFreeFrames = 1.0f / frames;
  mPoint = holder->mPlayer->mPoint;
  mPoint.calcNext(mNextPoint, playerIdx, pointArg);
  mWasBehind = false;
}

bool ItemObjRoute::startTurn() {
  EGG::Vector3f delta;
  VEC3Sub(&delta, &mNextPoint.mPos, &mPos);
  EGG::Vector3f dir;
  normalize(dir, delta);
  if (VEC3Dot(&mDir, &dir) > 0.8660254f || _1cc) {
    VEC3Scale(&delta, &delta, 0.25f);
    fn_1_2CE46C(&delta, &mDir, &dir);
    VEC3Add(&delta, &delta, &dir);
    EGG::Vector3f points[ItemObjTurn::POINT_COUNT];
    VEC3Sub(&points[0], &mPos, &dir);
    points[1] = mPos;
    VEC3Add(&points[2], &mPos, &delta);
    points[3] = mNextPoint.mPos;
    mTurn.init(points, mSlideSpeed);
    mFollowRate = 1.0f;
    return true;
  }
  return false;
}

inline void negate(EGG::Vector3f& out, const EGG::Vector3f& v) {
  f32 scale = -1.0f;
  VEC3Scale(&out, &v, scale);
}

void ItemObjRoute::updateFree(u32 playerIdx, bool pointArg, f32 speed) {
  updateSlide(speed);
  if (_1cc && (mFlags78 & FLAG78_TOUCHES_GROUND)) {
    f32 minY;
    f32 y;
    f32 kartY = Kart::KartObjectManager::spInstance->getObject(mPlayerIdx)->getPos().y;
    y = mPos.y;
    minY = kartY + 300.0f;
    if (y < minY) {
      mPos.y = minY;
    }
  }
  if (mFlags74 & 0x1) {
    return;
  }
  if (!_1cc) {
    if (mFlags78 & FLAG78_TOUCHES_GROUND) {
      return;
    }
    if (mSteepTimer > 0) {
      return;
    }
  }
  if (mPoint.advance(mNextPoint, mPos)) {
    mPoint.calcNext(mNextPoint, playerIdx, pointArg);
  }

  EGG::Vector3f delta;
  VEC3Sub(&delta, &mNextPoint.mPos, &mPos);
  if (VEC3Dot(&mGroundDir, &delta) < 0.0f) {
    PSVECCrossProduct((const Vec*)&mGroundDir, (const Vec*)&mUp, (Vec*)&mSideDir);
    if (VEC3Dot(&mSideDir, &delta) > 0.0f) {
      delta = mSideDir;
    } else {
      negate(delta, mSideDir);
    }
    mWasBehind = true;
  }
  normalize(delta, delta);
  f32 rate = mWasBehind ? 0.15f : 0.08f;
  EGG::Vector3f dir;
  fn_1_2CE334(&dir, &mDir, &delta, rate * (1.0f - mFreeFrames * mInvFreeFrames));
  setSlideDir(dir);
}

// Goes the part t of the way, but keeps y.
inline void moveTo(EGG::Vector3f& p, const EGG::Vector3f& to, f32 t) {
  p.x = lerp(p.x, to.x, t);
  p.z = lerp(p.z, to.z, t);
}

// Fast shells follow the route more closely.
inline f32 calcRate(f32 speed) { return speed / (1000.0f + speed); }

// Moves value towards target, but no further than step.
inline f32 approach(f32 value, f32 target, f32 step) {
  if (target > value) {
    return value + step > target ? target : value + step;
  }
  return value - step < target ? target : value - step;
}

void ItemObjRoute::updateTurn(u32 playerIdx, bool pointArg, f32 speed, f32 speedRate) {
  mSlideSpeed += speedRate * (speed - mSlideSpeed);
  mTurn.setSpeed(mSlideSpeed);
  if (mTurn.advance()) {
    const EGG::Vector3f& nextPos = mNextPoint.mPos;
    do {
      mPoint.init(mNextPoint.mIdx, mNextPoint.mIsForward);
      mPoint.calcNext(mNextPoint, playerIdx, pointArg);
    } while (mTurn.addPoint(nextPos));
  }

  EGG::Vector3f pos;
  if (_1cc && (mFlags78 & FLAG78_TOUCHES_GROUND)) {
    f32 y = mPos.y;
    mTurn.calcPosEvenY(pos);
    mPos.y = max(y, pos.y);
  } else {
    mTurn.calcPosFlat(pos);
  }
  mPos.y += mSpeed.y;
  f32 rate = calcRate(mSlideSpeed);
  moveTo(mPos, pos, mFollowRate);
  mFollowRate = approach(mFollowRate, rate, 0.01f);

  u32 mask = COL_ITEM;
  if (_1cc) {
    mask = COL_ITEM & ~0x400;
  }
  if (Field::CourseModel::spInstance->checkSphereFullPush(mPos, mLastPos, mask, &mCol.mInfo,
                                                          &mCol.mKclFlags, mHeight, mDelay)) {
    if (_1cc) {
      f32 rise = mCol.mInfo.tangentOff.y;
      if (rise > 0.0f) {
        mPos.y += rise;
      }
    } else {
      VEC3Add(&mPos, &mPos, &mCol.mInfo.tangentOff);
    }
    if (Field::lookupCollisionEntry(&mCol.mKclFlags, COL_ANY)) {
      mUp = mCol.mInfo.floorNrm;
      fn_1_2CE4A4(&mSpeed, &mUp, &mSpeed);
      setBrightness(Field::closestCollisionEntry->attribute >> 8 & 7);
    }
    if ((mCol.mKclFlags & COL_WALL) && mCountsBounces) {
      breakByObject(true);
      return;
    }
    if ((mCol.mKclFlags & 0x20000) && mObjId != OBJ_KOURA_TOGEZO) {
      disappear(true);
      return;
    }
    if (mCol.mKclFlags & 0x10000) {
      _1cf = true;
    }
  }
  fall();
  mSpeed.x = mPos.x - mLastPos.x;
  mSpeed.z = mPos.z - mLastPos.z;
}

void ItemObjRoute::updateRoute(f32 speed, f32 speedRate, u32 playerIdx, bool pointArg) {
  if (mFreeFrames >= 0) {
    updateFree(playerIdx, pointArg, speed);
    if (mFreeFrames == 0) {
      if (startTurn()) {
        mFreeFrames = -1;
      }
    } else if (!(mFlags78 & FLAG78_TOUCHES_GROUND) || _1cc) {
      mFreeFrames--;
    }
  } else {
    updateTurn(playerIdx, pointArg, speed, speedRate);
  }
}

void ItemObjRoute::initRoute(s32 frames, bool arg, bool breaks, bool isReversed, u32 playerIdx,
                             bool pointArg) {
  initSlide(breaks ? 0 : -1, isReversed, arg);
  mFreeFrames = frames;
  mPoint.calcNext(mNextPoint, playerIdx, pointArg);
  mWasBehind = false;
}

} // namespace Item
