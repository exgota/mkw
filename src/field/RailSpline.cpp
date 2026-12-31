// Adapted from Kinoko (MIT): source/game/field/Rail.cc & source/game/field/RailInterpolator.cc
#include "RailSpline.hpp"
#include "RailManager.hpp"

#include <egg/core/eggExpHeap.hpp>

struct GameSceneStub {
  u8 _00[0xc94];
  EGG::ExpHeap* mpHeap;
};

extern "C" GameSceneStub* getGameScene();

namespace Field {

static inline f32 vecDist(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 x = a.x - b.x;
  f32 y = a.y - b.y;
  f32 z = a.z - b.z;
  return EGG::Math<f32>::sqrt(z * z + (x * x + y * y));
}

RailSpline::RailSpline(s16 idx, const System::MapdataPointInfo* info) : Rail(idx, info) {
  getGameScene()->mpHeap->getTotalFreeSize();

  if (mIsOscillating) {
    mTransitionCount = mPointCount - 1;
  } else {
    mTransitionCount = mPointCount;
  }

  mTransitions = new RailSplineTransition[mTransitionCount];
  mEstimatorSampleCount = 10;
  mEstimatorStep = 1.0f / (f32)mEstimatorSampleCount;
  invalidateTransitions(false);

  mPathLength = 0.0f;
  for (s32 i = 0; i < mTransitionCount; i++) {
    mPathLength += mTransitions[i].mLength;
  }

  mHasAllocatedPercentages = false;
  getGameScene()->mpHeap->getTotalFreeSize();
}

RailSpline::RailSpline(s16 idx, const EGG::Vector3f* points, s32 count, s32 type,
                       bool isOscillating, f32 tension)
    : Rail(idx, points, count, type, isOscillating, tension) {
  if (mIsOscillating) {
    mTransitionCount = mPointCount - 1;
  } else {
    mTransitionCount = mPointCount;
  }

  mTransitions = new RailSplineTransition[mTransitionCount];
  mEstimatorSampleCount = 10;
  mEstimatorStep = 1.0f / (f32)mEstimatorSampleCount;
  invalidateTransitions(false);

  mPathLength = 0.0f;
  for (s32 i = 0; i < mTransitionCount; i++) {
    mPathLength += mTransitions[i].mLength;
  }
}

RailSpline::~RailSpline() {
  delete[] mTransitions;
  mTransitions = nullptr;
  delete[] mPathPercentages;
  mPathPercentages = nullptr;
}

void RailSpline::updateTransitions() {
  mHasAllocatedPercentages = true;
  if (mIsOscillating) {
    mTransitionCount = mPointCount - 1;
  } else {
    mTransitionCount = mPointCount;
  }

  invalidateTransitions(false);

  mPathLength = 0.0f;
  for (s32 i = 0; i < mTransitionCount; i++) {
    mPathLength += mTransitions[i].mLength;
  }
}

void RailSpline::updateLastTransition() {
  mHasAllocatedPercentages = true;
  if (mIsOscillating) {
    mTransitionCount = mPointCount - 1;
  } else {
    mTransitionCount = mPointCount;
  }

  invalidateTransitions(true);

  mPathLength = 0.0f;
  for (s32 i = 0; i < mTransitionCount; i++) {
    mPathLength += mTransitions[i].mLength;
  }
}

void RailSpline::invalidateTransitions(bool lastOnly) {
  if (!mHasAllocatedPercentages) {
    mPathPercentages = new f32[mEstimatorSampleCount * mTransitionCount + 1];
  }
  mPathPercentageCount = 0;

  if (mIsOscillating) {
    if (!lastOnly) {
      mTransitions[0].mP0 = mPoints[0].pos;
      mTransitions[0].mP1 =
          Vec3_add(Vec3_div(VEC3_sub(mPoints[1].pos, mPoints[0].pos), 4.0f), mPoints[0].pos);
      mTransitions[0].mP2 = calcCubicBezierP2(mPoints[0].pos, mPoints[1].pos, mPoints[2].pos);
      mTransitions[0].mP3 = mPoints[1].pos;
      mTransitions[0].mLength = estimateLength(mTransitions[0], mEstimatorSampleCount);
      mTransitions[0].mLengthInv = 1.0f / mTransitions[0].mLength;

      for (s32 i = 1; i < mTransitionCount - 1; i++) {
        calcCubicBezierControlPoints(mPoints[i - 1].pos, mPoints[i].pos, mPoints[i + 1].pos,
                                     mPoints[i + 2].pos, mEstimatorSampleCount, mTransitions[i]);
      }
    }

    mTransitions[mTransitionCount - 1].mP0 = mPoints[mTransitionCount - 1].pos;
    mTransitions[mTransitionCount - 1].mP1 =
        calcCubicBezierP1(mPoints[mTransitionCount - 2].pos, mPoints[mTransitionCount - 1].pos,
                          mPoints[mTransitionCount].pos);
    mTransitions[mTransitionCount - 1].mP2 =
        Vec3_add(Vec3_div(VEC3_sub(mPoints[mTransitionCount - 1].pos,
                                      mPoints[mTransitionCount].pos),
                             4.0f),
                 mPoints[mTransitionCount].pos);
    mTransitions[mTransitionCount - 1].mP3 = mPoints[mTransitionCount].pos;
    mTransitions[mTransitionCount - 1].mLength =
        estimateLength(mTransitions[mTransitionCount - 1], mEstimatorSampleCount);
    mTransitions[mTransitionCount - 1].mLengthInv =
        1.0f / mTransitions[mTransitionCount - 1].mLength;
  } else {
    if (!lastOnly) {
      mTransitions[0].mP0 = mPoints[0].pos;
      mTransitions[0].mP1 =
          calcCubicBezierP1(mPoints[mTransitionCount - 1].pos, mPoints[0].pos, mPoints[1].pos);
      mTransitions[0].mP2 = calcCubicBezierP2(mPoints[0].pos, mPoints[1].pos, mPoints[2].pos);
      mTransitions[0].mP3 = mPoints[1].pos;
      mTransitions[0].mLength = estimateLength(mTransitions[0], mEstimatorSampleCount);
      mTransitions[0].mLengthInv = 1.0f / mTransitions[0].mLength;

      for (s32 i = 1; i < mTransitionCount - 1; i++) {
        if (i + 2 != mTransitionCount) {
          calcCubicBezierControlPoints(mPoints[i - 1].pos, mPoints[i].pos, mPoints[i + 1].pos,
                                       mPoints[i + 2].pos, mEstimatorSampleCount, mTransitions[i]);
        } else {
          calcCubicBezierControlPoints(mPoints[i - 1].pos, mPoints[i].pos, mPoints[i + 1].pos,
                                       mPoints[0].pos, mEstimatorSampleCount, mTransitions[i]);
        }
      }
    }

    mTransitions[mTransitionCount - 1].mP0 = mPoints[mTransitionCount - 1].pos;
    mTransitions[mTransitionCount - 1].mP1 =
        calcCubicBezierP1(mPoints[mTransitionCount - 2].pos, mPoints[mTransitionCount - 1].pos,
                          mPoints[0].pos);
    mTransitions[mTransitionCount - 1].mP2 =
        calcCubicBezierP2(mPoints[mTransitionCount - 1].pos, mPoints[0].pos, mPoints[1].pos);
    mTransitions[mTransitionCount - 1].mP3 = mPoints[0].pos;
    mTransitions[mTransitionCount - 1].mLength =
        estimateLength(mTransitions[mTransitionCount - 1], mEstimatorSampleCount);
    mTransitions[mTransitionCount - 1].mLengthInv =
        1.0f / mTransitions[mTransitionCount - 1].mLength;
  }
}

void RailSpline::calcCubicBezierControlPoints(const EGG::Vector3f& p0, const EGG::Vector3f& p1,
                                              const EGG::Vector3f& p2, const EGG::Vector3f& p3,
                                              s32 count, RailSplineTransition& transition) {
  transition.mP0 = p1;
  transition.mP1 = calcCubicBezierP1(p0, p1, p2);
  transition.mP2 = calcCubicBezierP2(p1, p2, p3);
  transition.mP3 = p2;
  transition.mLength = estimateLength(transition, count);
  transition.mLengthInv = 1.0f / transition.mLength;
}

EGG::Vector3f RailSpline::calcCubicBezierP1(EGG::Vector3f p0, EGG::Vector3f p1,
                                            EGG::Vector3f p2) const {
  EGG::Vector3f diff = VEC3_sub(p2, p0);
  f32 len = EGG::Math<f32>::sqrt(diff.z * diff.z + (diff.x * diff.x + diff.y * diff.y));
  diff.normalise2();
  return Vec3_add(p1, Vec3_scale(diff, len * mTension));
}

EGG::Vector3f RailSpline::calcCubicBezierP2(EGG::Vector3f p0, EGG::Vector3f p1,
                                            EGG::Vector3f p2) const {
  EGG::Vector3f diff = VEC3_sub(p0, p2);
  f32 len = EGG::Math<f32>::sqrt(diff.z * diff.z + (diff.x * diff.x + diff.y * diff.y));
  diff.normalise2();
  return Vec3_add(p1, Vec3_scale(diff, len * mTension));
}

f32 RailSpline::estimateLength(const RailSplineTransition& transition, s32 count) {
  EGG::Vector3f waypoints[11];

  f32 step = mEstimatorStep;
  for (s32 i = 0; i < count + 1; i++) {
    waypoints[i] = cubicBezier(step * (f32)i, transition);
  }

  f32 length = 0.0f;
  for (s32 i = 0; i < count; i++) {
    mPathPercentages[mPathPercentageCount] = length;
    mPathPercentageCount++;
    length += vecDist(waypoints[i], waypoints[i + 1]);
  }

  for (s32 i = mPathPercentageCount - 1; i > mPathPercentageCount - count - 1; i--) {
    mPathPercentages[i] /= length;
  }

  return length;
}

EGG::Vector3f RailSpline::cubicBezier(f32 t, const RailSplineTransition& transition) const {
  f32 t2 = t * t;
  f32 dt = 1.0f - t;
  f32 c3 = t2 * t;
  f32 dt2 = dt * dt;
  f32 c1 = 3.0f * t * dt2;
  f32 c2 = 3.0f * t2 * dt;
  f32 c0 = dt2 * dt;
  return Vec3_add(Vec3_add(Vec3_add(Vec3_fromScale(transition.mP0, c0),
                                    Vec3_fromScale(transition.mP1, c1)),
                           Vec3_fromScale(transition.mP2, c2)),
                  Vec3_fromScale(transition.mP3, c3));
}

RailSmoothInterpolator::RailSmoothInterpolator(f32 speed, s16 railIdx)
    : RailInterpolator(speed, railIdx) {
  mTransitions = RailManager::sInstance->getRail(railIdx)->getSplineTransitions();
  mEstimatorSampleCount = RailManager::sInstance->getRail(railIdx)->getEstimatorSampleCount();
  mEstimatorStep = RailManager::sInstance->getRail(railIdx)->getEstimatorStep();
  mPathPercentages = RailManager::sInstance->getRail(railIdx)->getPathPercentages();
  init(0.0f, 0);
}

void RailSmoothInterpolator::init(s32 idx, f32 t) {
  mSegmentT = t;
  if (idx == mPointCount - 1 && mIsOscillating) {
    mCurrPointIdx = idx;
    mNextPointIdx = mCurrPointIdx - 1;
    mForward = false;
    mCurTangentDir = calcCubicBezierTangentDir(mSegmentT, mTransitions[mNextPointIdx]);
    mCurrSegmentVel = mCurrSpeed * mTransitions[mNextPointIdx].mLengthInv;
  } else {
    mCurrPointIdx = idx;
    if (mCurrPointIdx + 1 != mPointCount) {
      mNextPointIdx = mCurrPointIdx + 1;
    } else {
      mNextPointIdx = 0;
    }
    mForward = true;
    mCurTangentDir = calcCubicBezierTangentDir(mSegmentT, mTransitions[mCurrPointIdx]);
    mCurrSegmentVel = mCurrSpeed * mTransitions[mCurrPointIdx].mLengthInv;
  }

  mCurPos = mPoints[mCurrPointIdx].pos;
  mPrevPos = mPoints[mCurrPointIdx].pos;
  mCurrSpeed = mBaseSpeed;
  mCurrPointVel = mBaseSpeed;
  mNextPointVel = mBaseSpeed;
  mVelocity = 0.0f;
  mInitialized = true;
  mStopAtEnd = false;
  mIsStopped = false;
  mUsePerPointVelocities = false;
}

void RailSmoothInterpolator::refreshRail() {
  mPointCount = RailManager::sInstance->getRail(mRailIdx)->getPointCount();
  mPoints = RailManager::sInstance->getRail(mRailIdx)->getPoints();
  mTransitions = RailManager::sInstance->getRail(mRailIdx)->getSplineTransitions();
  mEstimatorSampleCount = RailManager::sInstance->getRail(mRailIdx)->getEstimatorSampleCount();
  mPathPercentages = RailManager::sInstance->getRail(mRailIdx)->getPathPercentages();
}

void RailSmoothInterpolator::setSpeed(f32 speed) {
  mCurrSpeed = speed;
  if (!mForward) {
    mCurrSegmentVel = mCurrSpeed * mTransitions[mNextPointIdx].mLengthInv;
  } else {
    mCurrSegmentVel = mCurrSpeed * mTransitions[mCurrPointIdx].mLengthInv;
  }
}

RailInterpolator::Status RailSmoothInterpolator::calc() {
  Status status = STATUS_IN_PROGRESS;

  if (!mIsStopped) {
    if (mUsePerPointVelocities) {
      updateVel();
    }

    mPrevPos = mCurPos;
    f32 t = mSegmentT;
    if (mInitialized) {
      if (mForward) {
        t = calcT(t);
      } else {
        t = calcT(1.0f - t);
      }
    }

    EGG::Vector3f pos;
    EGG::Vector3f dir;
    calcCubicBezier(t, mCurrPointIdx, mNextPointIdx, pos, dir);
    mCurPos = pos;
    mCurTangentDir = dir;

    EGG::Vector3f d = VEC3_sub(mCurPos, mPrevPos);
    mVelocity = EGG::Math<f32>::sqrt(d.z * d.z + (d.x * d.x + d.y * d.y));
    mSegmentT += mCurrSegmentVel;

    if (isSegmentFinished()) {
      status = STATUS_SEGMENT_END;
      calcNextSegment();

      if (hasReachedEndOfRail()) {
        status = STATUS_RAIL_END;
        calcDirectionChange();
      }

      if (!mForward) {
        mCurrSegmentVel = mCurrSpeed * mTransitions[mNextPointIdx].mLengthInv;
      } else {
        mCurrSegmentVel = mCurrSpeed * mTransitions[mCurrPointIdx].mLengthInv;
      }
    }
  } else {
    status = STATUS_RAIL_END;
    mCurPos = mTransitions[mPointCount - 2].mP3;
  }

  return status;
}

void RailSmoothInterpolator::evalPositionAndTangentBehind(
    f32 dist, EGG::Vector3f& currPos, EGG::Vector3f& curTangentDir) const {
  u16 currIdx = 0;
  f32 t = 0.0f;

  getPathLocation(dist, currIdx, t);

  s32 nextIdx = currIdx + 1;
  if (nextIdx == mPointCount) {
    nextIdx = 0;
  }

  f32 curT = t;
  if (mForward) {
    t = calcT(curT);
  } else {
    t = calcT(1.0f - curT);
  }

  calcCubicBezier(t, (s16)currIdx, (s16)nextIdx, currPos, curTangentDir);
}

void RailSmoothInterpolator::getPathLocation(f32 dist, u16& idx, f32& t) const {
  f32 currDist = getCurrDist();
  if (mForward) {
    if (dist <= currDist) {
      s16 cur = mCurrPointIdx;
      dist = currDist - dist;
      f32 inv = mTransitions[cur].mLengthInv;
      idx = cur;
      t = dist * inv;
      return;
    }

    for (s32 i = 0; i < mPointCount; i++) {
      s32 prevIdx = mCurrPointIdx - 1;
      if (prevIdx == -1) {
        prevIdx = mPointCount - 1;
      }

      s32 currIdx = prevIdx - i;
      if (currIdx < 0) {
        currIdx += mPointCount;
      }

      currDist += mTransitions[currIdx].mLength;
      if (dist <= currDist) {
        f32 inv = mTransitions[currIdx].mLengthInv;
        f32 d = currDist - dist;
        idx = currIdx;
        t = d * inv;
        return;
      }
    }
  }
}

f32 RailSmoothInterpolator::getCurrSegmentLength() const {
  if (mForward) {
    return mTransitions[mCurrPointIdx].mLength;
  }
  return mTransitions[mNextPointIdx].mLength;
}

f32 RailSmoothInterpolator::unused_1DED24(f32 t) const {
  if (mForward) {
    return calcT(t);
  }
  return calcT(1.0f - t);
}

f32 RailSmoothInterpolator::calcT(f32 t) const {
  u16 sampleIdx;
  if (mForward) {
    sampleIdx = mCurrPointIdx * mEstimatorSampleCount;
  } else {
    sampleIdx = mNextPointIdx * mEstimatorSampleCount;
  }

  f32 delta = 0.0f;
  u16 foundIdx = 0;
  for (u16 i = 0; i < mEstimatorSampleCount - 1; i++) {
    if (mPathPercentages[sampleIdx + i] <= t && mPathPercentages[sampleIdx + i + 1] > t) {
      foundIdx = i;
      delta = (t - mPathPercentages[sampleIdx + i]) /
              (mPathPercentages[sampleIdx + i + 1] - mPathPercentages[sampleIdx + i]);
    }
  }

  if (mPathPercentages[(s32)(sampleIdx + mEstimatorSampleCount - 1)] <= t && 1.0f >= t) {
    foundIdx = mEstimatorSampleCount - 1;
    delta = (t - mPathPercentages[(s32)(sampleIdx + mEstimatorSampleCount - 1)]) /
            (1.0f - mPathPercentages[(s32)(sampleIdx + mEstimatorSampleCount - 1)]);
  }

  f32 fidx = (f32)foundIdx;
  f32 step = mEstimatorStep;
  return step * fidx + step * delta;
}

void RailSmoothInterpolator::calcCubicBezier(f32 t, s32 currIdx, s32 nextIdx, EGG::Vector3f& pos,
                                             EGG::Vector3f& dir) const {
  if (mForward) {
    pos = calcCubicBezierPos(t, mTransitions[currIdx]);
    dir = calcCubicBezierTangentDir(t, mTransitions[currIdx]);
  } else {
    pos = calcCubicBezierPos(t, mTransitions[nextIdx]);
    dir = calcCubicBezierTangentDir(t, mTransitions[nextIdx]);
  }
}

EGG::Vector3f RailSmoothInterpolator::calcCubicBezierPos(f32 t,
                                                         const RailSplineTransition& trans) const {
  f32 t2 = t * t;
  f32 dt = 1.0f - t;
  f32 c3 = t2 * t;
  f32 dt2 = dt * dt;
  f32 c1 = 3.0f * t * dt2;
  f32 c2 = 3.0f * t2 * dt;
  f32 c0 = dt2 * dt;
  return Vec3_add(Vec3_add(Vec3_add(Vec3_fromScale(trans.mP0, c0),
                                    Vec3_fromScale(trans.mP1, c1)),
                           Vec3_fromScale(trans.mP2, c2)),
                  Vec3_fromScale(trans.mP3, c3));
}

EGG::Vector3f RailSmoothInterpolator::calcCubicBezierTangentDir(
    f32 t, const RailSplineTransition& trans) const {
  f32 t2 = t * t;
  EGG::Vector3f c1 = Vec3_add(
      VEC3_sub(Vec3_add(Vec3_fromScale(trans.mP0, -1.0f), Vec3_fromScale(trans.mP1, 3.0f)),
               Vec3_fromScale(trans.mP2, 3.0f)),
      trans.mP3);
  EGG::Vector3f c2 =
      Vec3_add(VEC3_sub(Vec3_fromScale(trans.mP0, 3.0f), Vec3_fromScale(trans.mP1, 6.0f)),
               Vec3_fromScale(trans.mP2, 3.0f));
  EGG::Vector3f c3 = Vec3_add(Vec3_fromScale(trans.mP0, -3.0f), Vec3_fromScale(trans.mP1, 3.0f));

  EGG::Vector3f ret = Vec3_add(
      Vec3_add(Vec3_scale(Vec3_fromScale(c1, 3.0f), t2), Vec3_scale(Vec3_fromScale(c2, 2.0f), t)),
      c3);
  ret.normalise2();

  if (!mForward) {
    ret *= -1.0f;
  }

  return ret;
}

bool RailSmoothInterpolator::isSegmentFinished() const {
  return mSegmentT > 1.0f;
}

void RailSmoothInterpolator::calcNextSegment() {
  f32 excessT = mSegmentT - 1.0f;

  if (mIsOscillating == true) {
    if (mNextPointIdx != 0 && mNextPointIdx != mPointCount - 1) {
      if (mForward) {
        mSegmentT = excessT * mTransitions[mCurrPointIdx].mLength *
                    mTransitions[mNextPointIdx].mLengthInv;
      } else {
        mSegmentT = excessT * mTransitions[mCurrPointIdx - 1].mLength *
                    mTransitions[mNextPointIdx - 1].mLengthInv;
      }
    } else {
      mSegmentT = 0.0f;
    }
  } else {
    mSegmentT = excessT * mTransitions[mCurrPointIdx].mLength *
                mTransitions[mNextPointIdx].mLengthInv;
  }

  if (mSegmentT > 1.0f) {
    mSegmentT = 0.99f;
  }

  if (mForward == true) {
    mCurrPointIdx++;
    mNextPointIdx++;
  } else {
    mCurrPointIdx--;
    mNextPointIdx--;
  }

  if (!mIsOscillating && !mStopAtEnd) {
    if (mNextPointIdx == mPointCount) {
      mNextPointIdx = 0;
    }
    if (mCurrPointIdx == mPointCount) {
      mCurrPointIdx = 0;
    }
  }

  if (!mUsePerPointVelocities) {
    return;
  }
  calcVelocities();
}

bool RailSmoothInterpolator::hasReachedEndOfRail() const {
  if (mIsOscillating == true) {
    if (mForward == true && mNextPointIdx == mPointCount) {
      return true;
    }
    if (mForward == false && mNextPointIdx == -1) {
      return true;
    }
  } else {
    return mNextPointIdx == mPointCount;
  }
  return false;
}

void RailSmoothInterpolator::calcDirectionChange() {
  if (mIsOscillating == true && !mStopAtEnd) {
    if (mForward == true) {
      mForward = false;
      mNextPointIdx -= 2;
    } else {
      mForward = true;
      mNextPointIdx += 2;
    }
  }

  if (mStopAtEnd) {
    mIsStopped = true;
    mNextPointIdx = mPointCount - 1;
    mCurrPointIdx = mNextPointIdx - 1;
  }
}

f32 RailSmoothInterpolator::getCurrDist() const {
  if (mForward) {
    return mSegmentT * mTransitions[mCurrPointIdx].mLength;
  }
  return mSegmentT * mTransitions[mNextPointIdx].mLength;
}

} // namespace Field
