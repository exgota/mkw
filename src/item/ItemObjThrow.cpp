#define NW4R_MATH_BROADWAY
#include "item/ItemObjThrow.hpp"

#include "field/CourseModel.hpp"
#include "geo/obj/SphereTest.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemMath.hpp"
#include "item/ItemPlayerObj.hpp"
#include "item/ItemRandom.hpp"


namespace Item {

void ItemObjThrow::startThrow(ItemPlayerObj* holder, s32 bounces, bool isForward, f32 angle,
                              f32 speed, f32 backSpeed) {
  EGG::Vector3f dir;
  f32 hop, engineSpeed, power;
  if (isForward) {
    power = holder->calcThrowDir(true, dir, angle, 1.7f, 70.0f);
  } else {
    power = holder->calcBackThrowDir(
        true, dir, max(14.0f, 0.15f * VEC3Dot(&holder->mPosDelta, &holder->mKartAxes.mFront)), 1.0f,
        70.0f);
  }
  ItemPlayer& player = ItemManager::spInstance->mPlayers[mPlayerIdx];
  power += lerp(0.0f, 3.0f, 1.0f - player.getSpeedRatioCapped());

  hop = holder->mHopHeight;
  if (isForward && hop > 0.0f) {
    power += 1.3f * hop;
  }
  engineSpeed = holder->mEngineSpeed;
  if (engineSpeed < 30.0f) {
    dir.z += getRandom()->nextF32(0.06f) - 0.03f;
    dir.x += getRandom()->nextF32(0.06f) - 0.03f;
  }
  VEC3Scale(&dir, &dir, power);

  f32 rise;
  if (isForward) {
    rise = speed + 0.125f * engineSpeed;
    f32 scale = holder->mPosDelta.y > 0.0f ? 2.0f : 0.5f;
    rise += clamp(holder->mPosDelta.y * scale, -20.0f, 20.0f);
  } else {
    f32 scale = holder->mPosDelta.y > 0.0f ? 0.4f : 1.2f;
    rise = backSpeed + holder->mPosDelta.y * scale;
  }
  mSpeed.x = dir.x + holder->mKartAxes.mUp.x * rise;
  mSpeed.y = dir.y + holder->mKartAxes.mUp.y * rise;
  mSpeed.z = dir.z + holder->mKartAxes.mUp.z * rise;

  if (isForward) {
    mPos = holder->getPos();
  } else if (hop > 0.0f && engineSpeed < 20.0f && mScaleFactor < 0.8f) {
    VEC3Sub(&dir, &holder->mKartAxes.mUp, &holder->mKartAxes.mFront);
    addScaled(mPos, dir, 20.0f);
  }
  if (mScaleFactor < 0.8f) {
    setScale(0.8f);
  }
  mBounces = (f32)bounces;
  mOnHitWall = &ItemObj::onHitWallThrow;
  mFlags78 &= ~(FLAG78_800 | FLAG78_SLIDES | FLAG78_2000);
  mClipInfo->mFlags |= 0x10;
}

void ItemObjThrow::startThrow(s32 bounces, const EGG::Vector3f* speed) {
  if (speed) {
    mSpeed = *speed;
  }
  if (mScaleFactor < 0.8f) {
    setScale(0.8f);
  }
  mBounces = (f32)bounces;
  mOnHitWall = &ItemObj::onHitWallThrow;
  mFlags78 &= ~(FLAG78_800 | FLAG78_SLIDES | FLAG78_2000);
}

void ItemObjThrow::updateThrow(f32 gravity, f32 drag, f32 bounce) {
  f32 height = mHeight;
  bool isSteep = false;
  VEC3Add(&mPos, &mPos, &mSpeed);
  VEC3Scale(&mSpeed, &mSpeed, drag);
  if (Field::CourseModel::spInstance->checkSphereFullPush(mPos, mLastPos, COL_ITEM, &mCol.mInfo,
                                                          &mCol.mKclFlags, height, mDelay)) {
    const EGG::Vector3f& offset = mCol.mInfo.tangentOff;
    VEC3Add(&mPos, &mPos, &offset);
    if (Field::lookupCollisionEntry(&mCol.mKclFlags, COL_ANY)) {
      const EGG::Vector3f& nrm = mCol.mInfo.floorNrm;
      if (mCol.mInfo.floorNrm.y < 0.02f) {
        isSteep = true;
        f32 dist = PSVECMag((const Vec*)&offset);
        Field::KColType type = Field::COL_TYPE_WALL;
        u32 typeBit = KCL_TYPE_BIT(type);
        ItemObjCol::update(mCol.mInfo, dist, offset, mCol.mInfo.floorNrm, typeBit);
        mCol.mInfo.calcTangentOff();
      } else {
        f32 bounces = mBounces;
        mBounces = bounces - 1.0f;
        if (bounces <= 0.0f) {
          land(nrm, gravity);
        } else {
          mFlags74 |= FLAG74_BOUNCED;
          EGG::Vector3f fall;
          split(mSpeed, nrm, fall, mSpeed);
          VEC3Scale(&mSpeed, &mSpeed, 0.55f);
          addScaled(mSpeed, fall, -bounce);
          mUp = nrm;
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
      mFlags78 &= ~FLAG78_20000;
    }
    if (mCol.mKclFlags & 0x20000) {
      disappear(true);
      return;
    }
  }

  mFlags78 &= ~FLAG78_2000;
  if (!(mCol.mKclFlags & COL_ANY)) {
    mSpeed.y -= gravity;
    f32 limit = 100.0f;
    limit = -clamp(remap((f32)mTimer, 150.0f, 30.0f, 100.0f, 250.0f), 100.0f, 250.0f);
    if (mSpeed.y < limit) {
      mSpeed.y = limit;
    }
  }
}

void ItemObjThrow::onHitWallThrow(const EGG::Vector3f& speed, const EGG::Vector3f& dir) {
  slowDownAtWall(dir);
  startSlowing();
}

void ItemObjThrow::initThrow(s32 bounces) {
  mBounces = (f32)bounces;
  mOnHitWall = &ItemObj::onHitWallThrow;
  mClipInfo->mFlags |= 0x10;
}

// Range and middle of the random direction in startThrow. Nothing reads them.
extern const f32 throwSpread[] = {0.06f, 0.03f, 0.0f};

} // namespace Item
