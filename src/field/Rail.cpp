// Adapted from Kinoko (MIT): source/game/field/Rail.cc & source/game/field/RailInterpolator.cc
#include "Rail.hpp"
#include "RailManager.hpp"

#include <field/CollisionEntries.hpp>
#include <field/CourseModel.hpp>
#include <geo/obj/SphereTest.hpp>

extern "C" {
extern EGG::Vector3f RKSystem_ey;
extern EGG::Vector3f VEC_INFINITY;
extern EGG::Vector3f lbl_802A4100;
extern Field::ColInfo* const gColInfo;
extern u32* const lbl_1_rodata_16FAC;
}

namespace Field {

Rail::Rail(s16 idx, const System::MapdataPointInfo* info) {
  mIdx = idx;
  mMaxPointCount = info->getPointCount();
  mPointCount = info->getPointCount();
  mIsOscillating = info->getSetting(1) == 1;
  mType = info->getSetting(0);
  mPoints = new RailPoint[mPointCount];

  for (u16 i = 0; i < mPointCount; i++) {
    info->getPoint(i, &mPoints[i].pos, &mPoints[i].settings[0], &mPoints[i].settings[1]);
  }

  mHasFloorNrms = false;
  mTension = 0.1f;
}

Rail::Rail(s16 idx, const EGG::Vector3f* points, s32 count, s32 type,
           bool isOscillating, f32 tension) {
  mIdx = idx;
  mMaxPointCount = count;
  mPointCount = count;
  mIsOscillating = isOscillating;
  mTension = tension;
  mType = type;
  mPoints = new RailPoint[(u16)count];

  for (u16 i = 0; i < mPointCount; i++) {
    mPoints[i].pos = points[i];
    mPoints[i].settings[0] = 0;
    mPoints[i].settings[1] = 0;
  }

  mHasFloorNrms = false;
}

Rail::~Rail() {
  delete[] mPoints;
  if (mFloorNrms != nullptr) {
    delete mFloorNrms;
  }
}

void Rail::checkSphereFull() {
  if (mHasFloorNrms) {
    return;
  }

  mFloorNrms = new EGG::Vector3f[mPointCount];

  u16 i = 0;
  if (mPointCount != 0) {
    for (; i < mPointCount; i++) {
      ColInfo info;
      info.bboxLow.x = 0.0f;
      info.bboxLow.y = 0.0f;
      info.bboxLow.z = 0.0f;
      info.bboxHigh.x = 0.0f;
      info.bboxHigh.y = 0.0f;
      info.bboxHigh.z = 0.0f;
      info.drivableColInfo = nullptr;

      if (CourseModel::spInstance->checkSphereFull(mPoints[i].pos, VEC_INFINITY,
                                                   KCL_TYPE_FLOOR, &info,
                                                   lbl_1_rodata_16FAC, 100.0f, 0)) {
        if (isNonNegative(info.floorDist)) {
          mFloorNrms[i] = info.floorNrm;
        }
      } else {
        mFloorNrms[i] = RKSystem_ey;
      }
    }
  }

  mHasFloorNrms = true;
}

void Rail::checkSpherePartialPush() {
  if (mHasFloorVariants) {
    return;
  }

  mFloorVariants = new s32[mPointCount];

  for (u16 i = 0; i < mPointCount; i++) {
    u32 typeMask = 0;
    if (CourseModel::spInstance->checkSpherePartialPush(mPoints[i].pos, VEC_INFINITY,
                                                        KCL_TYPE_FLOOR, gColInfo,
                                                        &typeMask, 100.0f, 0)) {
      if (lookupCollisionEntry(&typeMask, KCL_TYPE_FLOOR)) {
        mFloorVariants[i] = (closestCollisionEntry->attribute >> 8) & 7;
      } else {
        mFloorVariants[i] = -1;
      }
    } else {
      mFloorVariants[i] = -1;
    }
  }

  mHasFloorVariants = true;
}

void Rail::setPoints(const EGG::Vector3f* points, u16 count, f32 tension) {
  for (u16 i = 0; i < count; i++) {
    mPoints[i].pos = points[i];
    mPoints[i].settings[0] = 0;
    mPoints[i].settings[1] = 0;
  }

  for (u16 i = count; i < mMaxPointCount; i++) {
    mPoints[i].pos = lbl_802A4100;
    mPoints[i].settings[0] = 0;
    mPoints[i].settings[1] = 0;
  }

  mPointCount = count;
  mTension = tension;
  updateTransitions();
}

void Rail::setLastPoint(const EGG::Vector3f& pos, f32 tension) {
  mPoints[mPointCount - 1].pos = pos;
  mTension = tension;
  updateLastTransition();
}

const EGG::Vector3f& Rail::getPointPos(u16 idx) const {
  return mPoints[idx].pos;
}

RailInterpolator::RailInterpolator(f32 speed, s16 railIdx) {
  mRailIdx = railIdx;
  mPointCount = RailManager::sInstance->getRail(railIdx)->getPointCount();
  mPoints = RailManager::sInstance->getRail(railIdx)->getPoints();
  mIsOscillating = RailManager::sInstance->getRail(railIdx)->isOscillating();
  mBaseSpeed = speed;
  mStopAtEnd = false;
}

void RailInterpolator::reverseDirection() {
  if (mForward) {
    mForward = false;
  } else {
    mForward = true;
  }

  s16 tmp = mCurrPointIdx;
  mCurrPointIdx = mNextPointIdx;
  mNextPointIdx = tmp;
  mSegmentT = 1.0f - mSegmentT;
}

void RailInterpolator::getFloorNrm(s32 idx, EGG::Vector3f& out) const {
  out = RailManager::sInstance->getRail(mRailIdx)->getFloorNrm(idx);
}

void RailInterpolator::getFloorVariant(s32 idx, s32& out) const {
  out = RailManager::sInstance->getRail(mRailIdx)->getFloorVariant(idx);
}

f32 RailInterpolator::getRailLength() const {
  return RailManager::sInstance->getRail(mRailIdx)->getPathLength();
}

void RailInterpolator::calcVelocities() {
  mCurrPointVel = mPoints[mCurrPointIdx].settings[0];
  mNextPointVel = mPoints[mNextPointIdx].settings[0];

  if (mCurrPointVel == 0.0f) {
    mCurrPointVel = mBaseSpeed;
  }

  if (mNextPointVel == 0.0f) {
    mNextPointVel = mBaseSpeed;
  }
}

void RailInterpolator::updateVel() {
  mCurrSpeed = (1.0f - mSegmentT) * mCurrPointVel + mSegmentT * mNextPointVel;
  setSpeed(mCurrSpeed);
}

void RailInterpolator::clearStopAtEnd() {
  mStopAtEnd = false;
}

bool RailInterpolator::isInRange(u32 startIdx, f32 startT, u32 endIdx, f32 endT) const {
  bool result = false;

  if (startIdx < endIdx) {
    if (mCurrPointIdx > (s32)startIdx && mCurrPointIdx < (s32)endIdx) {
      result = true;
    } else if (mCurrPointIdx == (s32)startIdx) {
      if (mSegmentT >= startT) {
        result = true;
      }
    } else if (mCurrPointIdx == (s32)endIdx) {
      if (mSegmentT <= endT) {
        result = true;
      }
    }
  } else if (startIdx > endIdx) {
    if ((mCurrPointIdx > (s32)startIdx && mCurrPointIdx < mPointCount) ||
        (mCurrPointIdx >= 0 && mCurrPointIdx < (s32)endIdx)) {
      result = true;
    } else if (mCurrPointIdx == (s32)startIdx) {
      if (mSegmentT >= startT) {
        result = true;
      }
    } else if (mCurrPointIdx == (s32)endIdx) {
      if (mSegmentT <= endT) {
        result = true;
      }
    }
  } else if (startIdx == endIdx) {
    if (mCurrPointIdx == (s32)startIdx && mSegmentT >= startT && mSegmentT <= endT) {
      result = true;
    }
  }

  return result;
}

} // namespace Field
