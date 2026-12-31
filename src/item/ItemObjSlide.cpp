#define NW4R_MATH_BROADWAY
#include "item/ItemObjSlide.hpp"

#include "driver/DriverManager.hpp"
#include "field/CourseModel.hpp"
#include "item/ItemMath.hpp"
#include "item/ItemNormalize.hpp"
#include "item/ItemPlayerObj.hpp"
#include "item/ItemQuat.hpp"
#include "kart/KartState.hpp"

namespace Item {

void ItemObjSlide::startSlide(ItemPlayerObj* holder, s32 bounces, bool isForward, bool arg,
                              f32 speed) {
  if (isForward) {
    mSlideSpeed = holder->calcThrowDir(false, mDir, speed, 1.0f, 35.0f);
  } else {
    mSlideSpeed = holder->calcBackThrowDir(false, mDir, 30.0f, 1.0f, 40.0f);
  }
  f32 y = mDir.y;
  f32 x = mDir.x;
  f32 side = -mDir.z;
  f32 z = mDir.z;
  mGroundDir.set(x, y, z);
  mSideDir.set(side, 0.0f, x);
  mSpeed.x = x * mSlideSpeed;
  mSpeed.z = z * mSlideSpeed;
  if (mScaleFactor < 0.8f) {
    setScale(0.8f);
    if (isForward) {
      mPos = holder->getPos();
    }
  }
  setBounces(bounces);
  mOnHitWall = &ItemObj::onHitWallSlide;
  mReflects = true;
  _1cc = arg;
  mSteepTimer = (holder->kartState()->field(1) & 0x600) ? 30 : 0;
  mSpin = 0.08f;
  splitYaw(holder->mKartAxes, mQuat, mAngle);
  mFlags78 |= FLAG78_USES_QUAT;
  _1cf = false;
}

void ItemObjSlide::startSlide() {
  mSlideSpeed = normalizeLen(mDir, mSpeed);
  removeParallel(mDir, mUp, mGroundDir);
  normalize(mGroundDir);
  mDir = mGroundDir;
  PSVECCrossProduct((const Vec*)&mGroundDir, (const Vec*)&mUp, (Vec*)&mSideDir);
  mOnHitWall = &ItemObj::onHitWallSlide;
}

void ItemObjSlide::slideAlongSpeed(const EGG::Vector3f& nrm) {
  removeParallel(mSpeed, nrm, mGroundDir);
  normalize(mGroundDir);
  if (mGroundDir.x * mGroundDir.x + mGroundDir.z * mGroundDir.z >= 0.0001f) {
    mDir.set(mGroundDir.x, mGroundDir.y, mGroundDir.z);
  }
}

void ItemObjSlide::slideAlong(const EGG::Vector3f& nrm) {
  removeParallel(mDir, nrm, mGroundDir);
  normalize(mGroundDir);
  mDir = mGroundDir;
}

void ItemObjSlide::updateSlide(f32 speed) {
  const EGG::Vector3f* vec;
  VEC3Add(&mPos, &mPos, &mSpeed);
  u32 mask = COL_ITEM;
  if (_1cc) {
    mask = COL_ITEM & ~0x400;
  }
  f32 height = mHeight;
  bool isHit = Field::CourseModel::spInstance->checkSphereFullPush(
      mPos, mLastPos, mask, &mCol.mInfo, &mCol.mKclFlags, height, mDelay);
  bool isSteep = false;
  bool isAtWall = false;
  if (isHit && Field::lookupCollisionEntry(&mCol.mKclFlags, COL_ANY)) {
    if (mCol.mInfo.floorNrm.y < 0.003000021f || (mCol.mKclFlags & 0x80000)) {
      if (mTimer > 300 && mCountsBounces && mSteepTimer <= 0) {
        mBouncesLeft--;
      }
      mSteepTimer = 30;
      isSteep = true;
    }
    setBrightness(Field::closestCollisionEntry->attribute >> 8 & 7);
  }
  if (isHit && (mCol.mKclFlags & 0x10000)) {
    _1cf = true;
  }

  if (mSteepTimer > 0) {
    Field::ColInfo info;
    u32 flags = 0;
    if (Field::CourseModel::spInstance->checkSphereFullPush(mPos, mLastPos, COL_WALL, &info, &flags,
                                                            mHeight, mDelay)) {
      isAtWall = true;
    }
    if (isAtWall) {
      isHit = true;
      EGG::Vector3f nrm;
      vec = &info.tangentOff;
      f32 dist = fn_1_283B50(&nrm, *vec);
      if (info.wallNrm.y < -0.98f) {
        isAtWall = false;
        if (mGroundDir.y > 0.0f) {
          mGroundDir.y = -mGroundDir.y;
        }
        countBounce();
        ItemObjCol::update(mCol.mInfo, dist, *vec, nrm, Field::COL_TYPE_WALL);
        mCol.mInfo.calcTangentOff();
      } else {
        ItemObjCol::update(mCol.mInfo, dist, *vec, nrm, Field::COL_TYPE_ROAD);
        mCol.mInfo.calcTangentOff();
      }
    }
  }

  if (isHit) {
    if (_1cc) {
      f32 rise = mCol.mInfo.tangentOff.y;
      if (rise > 0.0f) {
        mPos.y += rise;
      }
    } else {
      VEC3Add(&mPos, &mPos, &mCol.mInfo.tangentOff);
    }

    if ((mCol.mKclFlags & COL_ANY) || isAtWall) {
      const EGG::Vector3f& nrm = mCol.mInfo.floorNrm;
      if (mSteepTimer > 0) {
        if (mCountsBounces && mBouncesLeft < 0) {
          bounce(EGG::Vector3f(nrm.x, 0.0f, nrm.z));
          mFlags74 |= FLAG74_20;
        } else {
          slideAlongSpeed(nrm);
        }
      } else {
        slideAlong(nrm);
      }
      PSVECCrossProduct((const Vec*)&mGroundDir, (const Vec*)&nrm, (Vec*)&mSideDir);
      if (nrm.y >= -0.98f) {
        mUp = nrm;
      }
    }

    if (mSteepTimer <= 0 && (mCol.mKclFlags & COL_WALL)) {
      EGG::Vector3f nrm = mCol.mInfo.wallNrm;
      if (nrm.y >= 0.98f) {
        disappear(true);
        return;
      }
      nrm.y = 0.0f;
      if (_1cc) {
        mPos.x += mCol.mInfo.tangentOff.x;
        mPos.z += mCol.mInfo.tangentOff.z;
      }
      if (VEC3Dot(&mDir, &nrm) < 0.0f) {
        bounce(nrm);
        countBounce();
        if (mWaterTimer) {
          mBouncesLeft = -1;
        }
      }
    }

    if ((mCol.mKclFlags & COL_ANY) || (mCol.mKclFlags & COL_WALL)) {
      VEC3Scale(&mSpeed, &mGroundDir, mSlideSpeed);
    }
    if (mTimer > 2 && (mCol.mKclFlags & COL_ANY) && !(mCol.mKclFlags & COL_WALL)) {
      f32 rise = mPos.y - mLastPos.y;
      if (mSteepTimer <= 0 && rise > 50.0f) {
        rise = 50.0f;
      }
      if (mSpeed.y < rise) {
        mSpeed.y = rise;
      }
    }
    if (mBouncesLeft < 0) {
      breakByObject(true);
      return;
    }
    if ((mCol.mKclFlags & 0x20000) && mObjId != OBJ_KOURA_TOGEZO) {
      disappear(true);
      return;
    }
  }

  if (mSteepTimer <= 0) {
    mSlideSpeed += 0.01f * (speed - mSlideSpeed);
  }
  if (isHit && !isSteep && !isAtWall && mSteepTimer > 0) {
    mSteepTimer--;
  }
  calcGravity();
}

void ItemObjSlide::calcSlideAngle() {
  f32 limit = 0.14f;
  f32 next;
  f32 spin = mSpin;
  next = spin;
  next += 0.003f;
  mSpin = next > limit ? limit : next;
  mAngle += mSpin;
  if (mUp.y > -0.98f) {
    EGG::Quatf quat;
    setQuatFromYawUp(quat, mUp, mAngle);
    C_QUATLerp((const Quaternion*)&mQuat, (const Quaternion*)&quat, (Quaternion*)&mQuat, 0.1f);
    PSQUATNormalize((const Quaternion*)&mQuat, (Quaternion*)&mQuat);
  }
}

void ItemObjSlide::fall() {
  if (mSpeed.y > 0.0f) {
    mSpeed.y -= 4.2f;
    if (mFlags78 & FLAG78_TOUCHES_GROUND) {
      mSpeed.y *= mSpeed.y > 100.0f ? 0.125f : 0.9f;
    }
  } else {
    mSpeed.y -= 2.0f;
    if ((mFlags78 & FLAG78_TOUCHES_GROUND) && mSpeed.y < -100.0f) {
      mSpeed.y = -100.0f;
    }
  }
}

void ItemObjSlide::calcGravity() {
  if ((mCol.mKclFlags & COL_ANY) && mSteepTimer <= 0) {
    EGG::Vector3f down;
    VEC3Scale(&down, &mUp, 2.5f);
    VEC3Sub(&mSpeed, &mSpeed, &down);
  } else {
    fall();
  }
}

void ItemObjSlide::onHitWallSlide(const EGG::Vector3f& pos, const EGG::Vector3f& dir) {
  if (dir.y > 0.0f) {
    bounce(dir);
  } else {
    EGG::Vector3f side(dir.x, 0.0f, dir.z);
    bounce(side);
  }
  VEC3Scale(&mSpeed, &mGroundDir, mSlideSpeed);
}

void ItemObjSlide::bounce(const EGG::Vector3f& nrm) {
  EGG::Vector3f along;
  f32 y = mDir.y;
  split(mDir, nrm, along, mDir);
  if (mReflects) {
    VEC3Sub(&mDir, &mDir, &along);
    startSound(249, 0.0f);
  }
  if (mDir.y > 0.0f && mDir.y > -y) {
    mDir.y += 0.7f * (-y - mDir.y);
  }
  normalize(mDir);
  PSVECCrossProduct((const Vec*)&mDir, (const Vec*)&mUp, (Vec*)&mSideDir);
  mGroundDir = mDir;
}

void ItemObjSlide::setSlideDir(const EGG::Vector3f& dir) {
  EGG::Vector3f rest;
  mDir.x = dir.x;
  mDir.z = dir.z;
  removeParallel(dir, mUp, rest);
  VEC3Scale(&mGroundDir, &mUp, 0.25f);
  VEC3Sub(&mGroundDir, &rest, &mGroundDir);
  normalize(mGroundDir);
  f32 speed = mSlideSpeed;
  mSpeed.x = mGroundDir.x * speed;
  mSpeed.z = mGroundDir.z * speed;
  PSVECCrossProduct((const Vec*)&dir, (const Vec*)&mUp, (Vec*)&mSideDir);
}

void ItemObjSlide::initSlide(s32 bounces, bool isReversed, bool arg) {
  mSlideSpeed = normalizeLen(mDir, mSpeed);
  if (isReversed) {
    VEC3Scale(&mDir, &mDir, -1.0f);
    mSlideSpeed = -mSlideSpeed;
  }
  initSlideDir();
  setBounces(bounces);
  mOnHitWall = &ItemObj::onHitWallSlide;
  mReflects = true;
  _1cc = arg;
  _1cf = false;
}

bool ItemObjSlide::isTrailVisible(bool arg) {
  u32 flags = mFlags7c;
  bool ret = false;
  if (!(flags & FLAG7C_DUMMY) && (mFlags78 & FLAG78_ACTIVE)) {
    ret = true;
  }
  if (!ret || (mFlags78 & FLAG78_DYING) || (mFlags78 & FLAG78_4) ||
      (mFlags78 & FLAG78_ON_GROUND)) {
    return false;
  }
  if (!(flags & FLAG7C_HELD)) {
    ret = getSpawnTimer() > arg;
  } else {
    ret = false;
    if (!DriverManager::isThrowing(mPlayerIdx, this, 1) && !(flags & 0x4)) {
      ret = true;
    }
  }
  return ret;
}

} // namespace Item
