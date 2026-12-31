#define NW4R_MATH_BROADWAY
#include "item/ItemObjThrow.hpp"

#include "field/CourseModel.hpp"
#include "field/DrivableColInfo.hpp"
#include "geo/BoxColUnit.hpp"
#include "geo/obj/SphereTest.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemMath.hpp"

// TODO: rename this once the file it lives in names it.
extern "C" {
f32 fn_1_2AD520(Field::DrivableColInfo* ride);
}

namespace Item {

void ItemObjSpread::startSpread() {
  mGround.mKclFlags = mCol.mKclFlags;
  mGroundPos.x = mPos.x + mUp.x * -mHeight;
  mGroundPos.y = mPos.y + mUp.y * -mHeight;
  mGroundPos.z = mPos.z + mUp.z * -mHeight;
  if (mGround.mRide && (mGround.mRide->mFlags & ItemObjRide::FLAG_1)) {
    switch (mGround.drivable()->areItemsAllowed()) {
    case 0:
      startRiding();
      break;
    case 1:
      startRiding(mGroundPos);
      break;
    }
  }
  mFlags78 &= ~FLAG78_4;
  mFlags78 |= FLAG78_ON_GROUND;
  if (!getParam()._16) {
    setUpdate(&ItemObj::updateSpread);
  }
  mOnHitWall = &ItemObj::onHitWallSpread;
  f32 fall = -__fabsf(mSpeed.y);
  f32 squash = getParam()._54;
  mSquashSpeed = fall * squash;
  if (mSquashSpeed < -0.36f) {
    mSquashSpeed = -0.36f;
  }
  mSpeed.set(0.0f, 0.0f, 0.0f);
  ItemManager::spInstance->mObjHolders[mObjId].onThrown(this);
  startSound(getParam()._68, 0.0f);
  if (hasEntity()) {
    if (mFlags78 & FLAG78_10) {
      f32 speed = fn_1_2AD520(mGround.drivable());
      setBoxColRadius(getRadius(false), speed);
    } else {
      mEntity->flags &= ~BOXCOL_FLAG_100;
      setBoxColRadius(getRadius(false), 0.0f);
    }
  }
  mClipInfo->mFlags &= ~0x10;
}

void ItemObjSpread::resetBoxCol() {
  mEntity->flags &= ~BOXCOL_FLAG_100;
  setBoxColRadius(getRadius(false), 0.0f);
}

void ItemObjSpread::updateSpread() {
  if (mFlags78 & FLAG78_10) {
    if (mGround.mRide->mFlags & ItemObjRide::FLAG_MOVES) {
      mGround.drivable()->updatePosition(mGroundPos);
    }
    if (mGround.mRide->mFlags & ItemObjRide::FLAG_TURNS) {
      mGround.drivable()->updatePositionAndDirection(mGroundPos, mUp);
      mFlags74 |= FLAG74_HAS_UP;
    }
    calcPosFromGround();

    bool isMoved = false;
    if (Field::CourseModel::spInstance->checkSphereFullPush(
            mPos, mLastPos, COL_ITEM, &mCol.mInfo, &mCol.mKclFlags, mHeight, mDelay)) {
      VEC3Add(&mPos, &mPos, &mCol.mInfo.tangentOff);
      VEC3Add(&mGroundPos, &mGroundPos, &mCol.mInfo.tangentOff);
      if ((mGround.mRide->mFlags & ItemObjRide::FLAG_10) && isNonNegative(mCol.mInfo._50)) {
        isMoved = true;
        mSpeed = mCol.mInfo._3c;
        mGroundPos += mCol.mInfo._3c;
      }
      if (isNonNegative(mCol.mInfo.floorDist)) {
        mUp = mCol.mInfo.floorNrm;
        mFlags74 |= FLAG74_HAS_UP;
      }
    }
    if (!isMoved) {
      VEC3Sub(&mSpeed, &mPos, &mLastPos);
    }
    if (mFlags74 & FLAG74_HAS_UP) {
      mAxes.mUp = mUp;
      mAxes.fixUpFront();
    }

    if (mGround.mRide->mFlags & ItemObjRide::FLAG_BREAK) {
      stopRiding();
      mSpeed.set(0.0f, 0.0f, 0.0f);
      if (mObjId == OBJ_BOMB) {
        breakByObject(true);
      } else {
        disappear(true);
      }
    } else if (mGround.mRide->mFlags & ItemObjRide::FLAG_FALL) {
      stopRiding();
      startFall();
    } else if (mGround.mRide->mFlags & ItemObjRide::FLAG_STOP) {
      stopRiding();
      mSpeed.set(0.0f, 0.0f, 0.0f);
      mEntity->flags &= ~BOXCOL_FLAG_100;
      setBoxColRadius(getRadius(false), 0.0f);
      mFlags78 &= ~FLAG78_10;
    }
  } else if (mFlags74 & FLAG74_SCALED) {
    calcPosFromGround();
  }
}

void ItemObjSpread::onHitWallSpread(const EGG::Vector3f& speed, const EGG::Vector3f& dir) {
  if (mTimer >= 120 && 0.0f == mSquashSpeed) {
    f32 diff = mScaleFactor - mScale.y;
    if (diff * diff < 0.0256f) {
      mSquashSpeed = 0.5f * (__fabsf(VEC3Dot(&speed, &dir)) * getSquash(mObjId));
      if (mSquashSpeed > 0.36f) {
        mSquashSpeed = 0.36f;
      }
    }
  }
}

} // namespace Item
