#define NW4R_MATH_BROADWAY
#include "item/ItemObjThrow.hpp"

#include "field/CourseModel.hpp"
#include "item/ItemMath.hpp"
#include "item/ItemQuat.hpp"

namespace Item {

inline bool isUprightType(ItemObjId id) { return ItemObjParamTable::sParams[id].mIsUpright; }

void ItemObjDrop::startDrop(s32 speed, const EGG::Vector3f& pos, const EGG::Vector3f& kartSpeed,
                            const EGG::Vector3f& dir) {
  const bool isUpright = isUprightType(mObjId);
  mFlags78 |= FLAG78_WAS_DROPPED | FLAG78_4;
  removeParallel(mSpeed, dir, mSpeed);
  f32 rise = clamp(VEC3Dot(&kartSpeed, &dir), 0.0f, 1.2f);
  rise += isUpright ? 25.0f : 35.0f;
  addScaled(mSpeed, dir, rise);
  if (speed) {
    EGG::Vector3f away;
    VEC3Sub(&away, &mPos, &pos);
    normalize(away);
    addScaled(mSpeed, away, 13.0f * (f32)speed);
  }
  setUpdate(&ItemObj::updateDrop);
  mOnHitWall = &ItemObj::onHitWallDrop;
  mFlags78 &= ~(FLAG78_800 | FLAG78_SLIDES | FLAG78_2000);
  if (!isUpright) {
    setQuat(mQuat, mAxes);
    mFlags78 |= FLAG78_USES_QUAT;
  }
  mClipInfo->mFlags |= 0x10;
}

void ItemObjDrop::startDrop() {
  mFlags78 |= FLAG78_WAS_DROPPED;
  setUpdate(&ItemObj::updateDrop);
  mOnHitWall = &ItemObj::onHitWallDrop;
  if (!getParam().mIsUpright) {
    setQuat(mQuat, mAxes);
    mFlags78 |= FLAG78_USES_QUAT;
  }
  mClipInfo->mFlags |= 0x10;
}

void ItemObjDrop::startFall() {
  mFlags78 &= ~FLAG78_ON_GROUND;
  mFlags78 |= FLAG78_4;
  if (!getParam()._16) {
    setUpdate(&ItemObj::updateDrop);
  }
  mOnHitWall = &ItemObj::onHitWallDrop;
  mFlags78 &= ~(FLAG78_800 | FLAG78_SLIDES | FLAG78_2000);
  mClipInfo->mFlags |= 0x10;
}

void ItemObjDrop::updateDrop() {
  const bool isUpright = getParam().mIsUpright;
  f32 height = mHeight;
  bool isSteep = false;
  VEC3Add(&mPos, &mPos, &mSpeed);
  mSpeed.x *= 0.995f;
  mSpeed.z *= 0.995f;

  if (Field::CourseModel::spInstance->checkSphereFullPush(mPos, mLastPos, COL_ITEM, &mCol.mInfo,
                                                          &mCol.mKclFlags, height, mDelay)) {
    const EGG::Vector3f& offset = mCol.mInfo.tangentOff;
    VEC3Add(&mPos, &mPos, &offset);
    if (!isUpright && (mCol.mKclFlags & 0xf0f8ffff)) {
      disappear(false);
      return;
    }

    if (Field::lookupCollisionEntry(&mCol.mKclFlags, COL_ANY)) {
      if (mCol.mInfo.floorNrm.y < 0.02f) {
        isSteep = true;
        f32 dist = PSVECMag((const Vec*)&offset);
        Field::KColType type = Field::COL_TYPE_WALL;
        u32 typeBit = KCL_TYPE_BIT(type);
        ItemObjCol::update(mCol.mInfo, dist, offset, mCol.mInfo.floorNrm, typeBit);
        mCol.mInfo.calcTangentOff();
      } else {
        if (mGround.mRide && !mGround.mRide->isLeftBy()) {
          land(mCol.mInfo.floorNrm, 2.2f);
        } else if (isNonNegative(mCol.mInfo._50)) {
          mSpeed.x = mCol.mInfo._3c.x;
          mSpeed.z = mCol.mInfo._3c.z;
        }
        setBrightness(Field::closestCollisionEntry->attribute >> 8 & 7);
      }
    }

    if ((mCol.mKclFlags & COL_WALL) || isSteep) {
      const EGG::Vector3f& nrm = mCol.mInfo.wallNrm;
      if (nrm.y >= 0.98f) {
        disappear(true);
        return;
      }
      mFlags74 |= FLAG74_20;
      slowDownAtWall(nrm);
      if (breakIfFacing(nrm)) {
        return;
      }
    }
    if (mCol.mKclFlags & 0x20000) {
      disappear(true);
      return;
    }
  }

  mFlags78 &= ~FLAG78_2000;
  if (!(mCol.mKclFlags & COL_ANY)) {
    mSpeed.y -= 2.2f;
    if (mSpeed.y < -100.0f) {
      mSpeed.y = -100.0f;
    }
  }
  if ((mFlags74 & FLAG74_HIT_WALL) && !(mFlags74 & 3)) {
    ((ItemObjSpread*)this)->startSpread();
  }

  if (isUpright) {
    f32 t = (mFlags78 & FLAG78_ON_GROUND) ? 1.0f : 0.05f;
    VEC3Lerp(&mAxes.mUp, &mAxes.mUp, &mUp, t);
    mAxes.fixUpFront();
  } else {
    const EGG::Vector3f& front = mAxes.mFront;
    rotateQuat(mQuat, front, isPositive(mSpeed.z * front.x - mSpeed.x * front.z) ? 0.1f : -0.1f);
  }
}

void ItemObjDrop::onHitWallDrop(const EGG::Vector3f& pos, const EGG::Vector3f& dir) {
  slowDownAtWall(dir);
  startSlowing();
}

} // namespace Item
