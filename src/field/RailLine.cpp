// Adapted from Kinoko (MIT): source/game/field/Rail.cc & source/game/field/RailInterpolator.cc
#include "RailLine.hpp"
#include "RailManager.hpp"

namespace Field {

RailLine::RailLine(s16 idx, const System::MapdataPointInfo* info) : Rail(idx, info) {
  if (mIsOscillating) {
    mTransitionCount = mPointCount - 1;
  } else {
    mTransitionCount = mPointCount;
  }

  mTransitions = new RailLineTransition[mTransitionCount];
  mPathLength = 0.0f;

  for (s32 i = 0; i < mPointCount - 1; i++) {
    mTransitions[i].mDir = VEC3_sub(mPoints[i + 1].pos, mPoints[i].pos);
    mTransitions[i].mLength = mTransitions[i].mDir.normalise();
    mTransitions[i].mLengthInv = 1.0f / mTransitions[i].mLength;
    mPathLength += mTransitions[i].mLength;
  }

  if (!mIsOscillating) {
    mTransitions[mPointCount - 1].mDir = VEC3_sub(mPoints[0].pos, mPoints[mPointCount - 1].pos);
    mTransitions[mPointCount - 1].mLength = mTransitions[mPointCount - 1].mDir.normalise();
    mTransitions[mPointCount - 1].mLengthInv = 1.0f / mTransitions[mPointCount - 1].mLength;
    mPathLength += mTransitions[mPointCount - 1].mLength;
  }
}

static inline f32 vecDist(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 x = a.x - b.x;
  f32 y = a.y - b.y;
  f32 z = a.z - b.z;
  return EGG::Math<f32>::sqrt(z * z + (x * x + y * y));
}

RailLine::RailLine(s16 idx, const EGG::Vector3f* points, s32 count, s32 type,
                   bool isOscillating, f32 tension)
    : Rail(idx, points, count, type, isOscillating, tension) {
  mPathLength = 0.0f;

  for (s32 i = 0; i < mPointCount - 1; i++) {
    mPathLength += vecDist(mPoints[i].pos, mPoints[i + 1].pos);
  }

  if (!mIsOscillating) {
    mPathLength += vecDist(mPoints[0].pos, mPoints[mPointCount - 1].pos);
  }
}

RailLine::~RailLine() {}

RailLinearInterpolator::RailLinearInterpolator(f32 speed, s16 railIdx)
    : RailInterpolator(speed, railIdx) {
  mTransitions = RailManager::sInstance->getRail(railIdx)->getLinearTransitions();
  init(0.0f, 0);
}

void RailLinearInterpolator::refreshRail() {
  mPointCount = RailManager::sInstance->getRail(mRailIdx)->getPointCount();
  mPoints = RailManager::sInstance->getRail(mRailIdx)->getPoints();
}

void RailLinearInterpolator::init(s32 idx, f32 t) {
  mSegmentT = t;
  if (idx == mPointCount - 1) {
    mCurrPointIdx = idx;
    mNextPointIdx = mCurrPointIdx - 1;
    if (mIsOscillating) {
      mForward = false;
    } else {
      mForward = true;
    }
  } else {
    mCurrPointIdx = idx;
    mNextPointIdx = mCurrPointIdx + 1;
    mForward = true;
  }

  mCurPos = mPoints[mCurrPointIdx].pos;
  mCurrVel = VEC3_sub(mPoints[mNextPointIdx].pos, mPoints[mCurrPointIdx].pos);
  mCurTangentDir = mCurrVel;
  mCurTangentDir.normalise2();

  mCurrSpeed = mBaseSpeed;
  mCurrPointVel = mBaseSpeed;
  mNextPointVel = mBaseSpeed;

  f32 len = EGG::Math<f32>::sqrt(mCurrVel.z * mCurrVel.z +
                                 (mCurrVel.x * mCurrVel.x + mCurrVel.y * mCurrVel.y));
  mCurrSegmentVel = mBaseSpeed / len;
  mInitialized = true;
  mStopAtEnd = false;
  mIsStopped = false;
  mUsePerPointVelocities = false;
}

void RailLinearInterpolator::setSpeed(f32 speed) {
  mCurrSpeed = speed;
  f32 len = EGG::Math<f32>::sqrt(mCurrVel.z * mCurrVel.z +
                                 (mCurrVel.x * mCurrVel.x + mCurrVel.y * mCurrVel.y));
  mCurrSegmentVel = mCurrSpeed / len;
}

RailInterpolator::Status RailLinearInterpolator::calc() {
  Status status = STATUS_IN_PROGRESS;

  if (!mIsStopped) {
    if (mUsePerPointVelocities) {
      updateVel();
    }

    mSegmentT += mCurrSegmentVel;
    mCurPos = Vec3_add(Vec3_scale(mPoints[mCurrPointIdx].pos, 1.0f - mSegmentT),
                       Vec3_scale(mPoints[mNextPointIdx].pos, mSegmentT));

    if (isSegmentFinished()) {
      status = STATUS_SEGMENT_END;
      calcNextSegment();

      if (hasReachedEndOfRail()) {
        status = STATUS_RAIL_END;
        calcDirectionChange();
      }

      mCurrVel = VEC3_sub(mPoints[mNextPointIdx].pos, mPoints[mCurrPointIdx].pos);
      f32 len = EGG::Math<f32>::sqrt(mCurrVel.z * mCurrVel.z +
                                     (mCurrVel.x * mCurrVel.x + mCurrVel.y * mCurrVel.y));
      mCurrSegmentVel = mCurrSpeed / len;
      mCurTangentDir = mCurrVel;
      mCurTangentDir.normalise2();
    }
  } else {
    status = STATUS_RAIL_END;
    mCurPos = mPoints[mPointCount - 1].pos;
  }

  return status;
}

void RailLinearInterpolator::evalPositionAndTangentBehind(
    f32 dist, EGG::Vector3f& currPos, EGG::Vector3f& curTangentDir) const {
  u16 currIdx = 0;
  f32 t = 0.0f;

  getPathLocation(dist, currIdx, t);

  s32 nextIdx = currIdx + 1;
  if (nextIdx == mPointCount) {
    nextIdx = 0;
  }

  lerp(t, (s16)currIdx, (s16)nextIdx, currPos);
  curTangentDir = mTransitions[currIdx].mDir;
}

void RailLinearInterpolator::getPathLocation(f32 dist, u16& idx, f32& t) const {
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

f32 RailLinearInterpolator::getCurrSegmentLength() const {
  if (mForward) {
    return mTransitions[mCurrPointIdx].mLength;
  }
  return mTransitions[mNextPointIdx].mLength;
}

void RailLinearInterpolator::lerp(f32 t, s32 currIdx, s32 nextIdx,
                                  EGG::Vector3f& out) const {
  out = Vec3_add(Vec3_scale(mPoints[currIdx].pos, 1.0f - t),
                 Vec3_scale(mPoints[nextIdx].pos, t));
}

bool RailLinearInterpolator::isSegmentFinished() const {
  return mSegmentT > 1.0f;
}

void RailLinearInterpolator::calcNextSegment() {
  f32 excessT = mSegmentT - 1.0f;
  f32 prevDist = excessT *
                 EGG::Math<f32>::sqrt(mCurrVel.z * mCurrVel.z +
                                      (mCurrVel.x * mCurrVel.x + mCurrVel.y * mCurrVel.y));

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

  mCurrVel = VEC3_sub(mPoints[mNextPointIdx].pos, mPoints[mCurrPointIdx].pos);
  f32 nextLen = EGG::Math<f32>::sqrt(mCurrVel.z * mCurrVel.z +
                                     (mCurrVel.x * mCurrVel.x + mCurrVel.y * mCurrVel.y));
  mSegmentT = prevDist / nextLen;

  if (hasReachedEndOfRail()) {
    mSegmentT = 0.0f;
  }

  if (mSegmentT > 1.0f) {
    mSegmentT = 0.99f;
  }

  if (mUsePerPointVelocities) {
    calcVelocities();
  }
}

bool RailLinearInterpolator::hasReachedEndOfRail() const {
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

void RailLinearInterpolator::calcDirectionChange() {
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

f32 RailLinearInterpolator::getCurrDist() const {
  if (mForward) {
    return mSegmentT * mTransitions[mCurrPointIdx].mLength;
  }
  return mSegmentT * mTransitions[mNextPointIdx].mLength;
}

} // namespace Field
