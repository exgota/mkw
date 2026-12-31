// Adapted from Kinoko (MIT): source/game/field/ObjectCollisionBase.cc
#include "ObjectCollisionBase.hpp"

#include <float.h>
#include <math.h>
#include <string.h>

#ifndef FLT_MAX
#define FLT_MAX 3.4028234663852886e+38f
#endif

extern "C" EGG::Vector3f lbl_802A4100;

namespace Field {

static const f32 sInitialMax = sqrt(FLT_MAX);

bool ObjectCollisionBase::check(ObjectCollisionBase& rhs, EGG::Vector3f& distance) {
  f32 radiusSum = getBoundingRadius() + rhs.getBoundingRadius();
  EGG::Vector3f dir = lbl_802A4100;
  f32 radiusSumSq = radiusSum * radiusSum;
  f32 dirLen = sInitialMax;

  GJKState state;
  memset(&state, 0, sizeof(GJKState));

  f32 maxLowerBound = 0.0f;
  EGG::Vector3f minDiffPt;
  EGG::Vector3f v0, v1;

  do {
    state.mIdx = 0;
    state.mMask = 1;
    while (state.mFlags & state.mMask) {
      state.mIdx++;
      state.mMask <<= 1;
    }

    state.mSupport1[state.mIdx] = getSupport(VEC3_fromNeg(dir));
    state.mSupport2[state.mIdx] = rhs.getSupport(dir);

    minDiffPt = VEC3_sub(state.mSupport1[state.mIdx], state.mSupport2[state.mIdx]);

    f32 dot = dir.dot(minDiffPt);
    if (dot > 0.0f && dot * dot > radiusSumSq * (dirLen * dirLen)) {
      return false;
    }

    f32 lowerBound = dot / dirLen;
    if (maxLowerBound < lowerBound) {
      maxLowerBound = lowerBound;
    }

    if (inSimplex(state, minDiffPt) ||
        (dirLen * dirLen - dot) < 0.000001 * (dirLen * dirLen)) {
      getNearestPoint(state, state.mFlags, v0, v1);
      v0 -= Vec3_scale(dir, getBoundingRadius() / dirLen);
      v1 += Vec3_scale(dir, rhs.getBoundingRadius() / dirLen);
      distance = VEC3_sub(v1, v0);
      mClosestPoint = v0;
      rhs.mClosestPoint = v1;
      return true;
    }

    state.mMinDiffPts[state.mIdx] = minDiffPt;
    state.mCandidateMask = state.mFlags | state.mMask;

    if (!getNearestSimplex(state, dir)) {
      getNearestPoint(state, state.mFlags, v0, v1);
      v0 -= Vec3_scale(dir, getBoundingRadius() / dirLen);
      v1 += Vec3_scale(dir, rhs.getBoundingRadius() / dirLen);
      distance = VEC3_sub(v1, v0);
      mClosestPoint = v0;
      rhs.mClosestPoint = v1;
      return true;
    }

    f32 prevDirLenSq = dirLen * dirLen;
    dirLen = EGG::Math<f32>::sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);

    if (prevDirLenSq - dirLen * dirLen <= FLT_EPSILON * prevDirLenSq) {
      findNearestEnclosingSimplex(state, dir);
      getNearestPoint(state, state.mFlags, v0, v1);
      f32 len = EGG::Math<f32>::sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
      v0 -= Vec3_scale(dir, getBoundingRadius() / len);
      v1 += Vec3_scale(dir, rhs.getBoundingRadius() / len);
      distance = VEC3_sub(v1, v0);
      mClosestPoint = v1;
      rhs.mClosestPoint = v1;
      return true;
    }
  } while (state.mFlags < 15 && dirLen > FLT_EPSILON);

  return false;
}

GJKState::~GJKState() {}

bool ObjectCollisionBase::enclosesOrigin(const GJKState& state, s32 idx) {
  for (s32 i = 0, mask = 1; i < 4; i++, mask <<= 1) {
    if ((idx & mask) && state.mScales[idx][i] <= 0.0f) {
      return false;
    }
  }
  return true;
}

void ObjectCollisionBase::findNearestEnclosingSimplex(GJKState& state, EGG::Vector3f& v) {
  f32 minSqLen = FLT_MAX;

  for (s32 mask = state.mCandidateMask; mask != 0; mask--) {
    if (mask != (mask & state.mCandidateMask) || !enclosesOrigin(state, mask)) {
      continue;
    }

    EGG::Vector3f tmp;
    getNearestPoint(state, mask, tmp);

    f32 sqLen = tmp.x * tmp.x + tmp.y * tmp.y + tmp.z * tmp.z;
    if (sqLen < minSqLen) {
      state.mFlags = mask;
      v = tmp;
      minSqLen = sqLen;
    }
  }
}

bool ObjectCollisionBase::getNearestSimplex(GJKState& state, EGG::Vector3f& v) {
  calcSimplex(state);

  for (s32 i = state.mFlags; i != 0; i--) {
    if (i == (i & state.mFlags) && isValidSimplex(state, i | state.mMask)) {
      state.mFlags = i | state.mMask;
      getNearestPoint(state, state.mFlags, v);
      return true;
    }
  }

  if (isValidSimplex2(state, state.mMask)) {
    state.mFlags = state.mMask;
    v = state.mMinDiffPts[state.mIdx];
    return true;
  }

  return false;
}

void ObjectCollisionBase::getNearestPoint(const GJKState& state, s32 idx, EGG::Vector3f& v0,
                                          EGG::Vector3f& v1) {
  v0 = EGG::Vector3f(0.0f, 0.0f, 0.0f);
  v1 = EGG::Vector3f(0.0f, 0.0f, 0.0f);
  f32 sum = 0.0f;

  for (s32 i = 0, mask = 1; i < 4; i++, mask <<= 1) {
    if ((idx & mask) == 0) {
      continue;
    }

    sum += state.mScales[idx][i];
    v0 += Vec3_scale(state.mSupport1[i], state.mScales[idx][i]);
    v1 += Vec3_scale(state.mSupport2[i], state.mScales[idx][i]);
  }

  f32 invSum = 1.0f / sum;
  v0 *= invSum;
  v1 *= invSum;
}

bool ObjectCollisionBase::isValidSimplex(const GJKState& state, s32 idx) {
  for (s32 i = 0, mask = 1; i < 4; i++, mask <<= 1) {
    if ((state.mCandidateMask & mask) == 0) {
      continue;
    }

    if (idx & mask) {
      if (state.mScales[idx][i] <= 0.0f) {
        return false;
      }
    } else if (state.mScales[idx | mask][i] > 0.0f) {
      return false;
    }
  }
  return true;
}

bool ObjectCollisionBase::inSimplex(const GJKState& state, const EGG::Vector3f& v) {
  for (s32 i = 0, mask = 1; i < 4; i++, mask <<= 1) {
    if ((state.mCandidateMask & mask) && state.mMinDiffPts[i] == v) {
      return true;
    }
  }
  return false;
}

bool ObjectCollisionBase::isValidSimplex2(const GJKState& state, s32 idx) {
  for (s32 i = 0, mask = 1; i < 4; i++, mask <<= 1) {
    if ((state.mCandidateMask & mask) == 0) {
      continue;
    }

    if (idx & mask) {
      if (state.mScales[idx][i] <= 0.0f) {
        return false;
      }
    } else if (state.mScales[idx | mask][i] > 0.0f) {
      return false;
    }
  }
  return true;
}

void ObjectCollisionBase::calcSimplex(GJKState& state) {
  static union {
    f64 align;
    f32 m[4][4];
  } sDotProductCache;
#define sDotProductCache (sDotProductCache.m)

  for (s32 i = 0, mask = 1; i < 4; i++, mask <<= 1) {
    if ((state.mFlags & mask) == 0) {
      continue;
    }

    f32 result = state.mMinDiffPts[i].dot(state.mMinDiffPts[state.mIdx]);
    sDotProductCache[state.mIdx][i] = result;
    sDotProductCache[i][state.mIdx] = result;
  }

  sDotProductCache[state.mIdx][state.mIdx] = state.mMinDiffPts[state.mIdx].squaredLength();
  state.mScales[state.mMask][state.mIdx] = 1.0f;

  for (s32 i = 0, iMask = 1; i < 4; i++, iMask <<= 1) {
    if ((state.mFlags & iMask) == 0) {
      continue;
    }

    s32 iStateMask = iMask | state.mMask;

    state.mScales[iStateMask][i] =
        sDotProductCache[state.mIdx][state.mIdx] - sDotProductCache[state.mIdx][i];
    state.mScales[iStateMask][state.mIdx] =
        sDotProductCache[i][i] - sDotProductCache[i][state.mIdx];

    for (s32 j = 0, jMask = 1; j < i; j++, jMask <<= 1) {
      if ((state.mFlags & jMask) == 0) {
        continue;
      }

      state.mScales[jMask | iStateMask][j] =
          state.mScales[iStateMask][i] * (sDotProductCache[i][i] - sDotProductCache[i][j]) +
          state.mScales[iStateMask][state.mIdx] *
              (sDotProductCache[state.mIdx][i] - sDotProductCache[state.mIdx][j]);
      state.mScales[jMask | iStateMask][i] =
          state.mScales[jMask | state.mMask][j] *
              (sDotProductCache[j][j] - sDotProductCache[j][i]) +
          state.mScales[jMask | state.mMask][state.mIdx] *
              (sDotProductCache[state.mIdx][j] - sDotProductCache[state.mIdx][i]);
      state.mScales[jMask | iStateMask][state.mIdx] =
          state.mScales[jMask | iMask][j] *
              (sDotProductCache[j][j] - sDotProductCache[j][state.mIdx]) +
          state.mScales[jMask | iMask][i] *
              (sDotProductCache[i][j] - sDotProductCache[i][state.mIdx]);
    }
  }

  if (state.mCandidateMask != 15) {
    return;
  }

  state.mScales[15][0] =
      state.mScales[14][1] * (sDotProductCache[1][1] - sDotProductCache[1][0]) +
      state.mScales[14][2] * (sDotProductCache[2][1] - sDotProductCache[2][0]) +
      state.mScales[14][3] * (sDotProductCache[3][1] - sDotProductCache[3][0]);
  state.mScales[15][1] =
      state.mScales[13][0] * (sDotProductCache[0][0] - sDotProductCache[0][1]) +
      state.mScales[13][2] * (sDotProductCache[2][0] - sDotProductCache[2][1]) +
      state.mScales[13][3] * (sDotProductCache[3][0] - sDotProductCache[3][1]);
  state.mScales[15][2] =
      state.mScales[11][0] * (sDotProductCache[0][0] - sDotProductCache[0][2]) +
      state.mScales[11][1] * (sDotProductCache[1][0] - sDotProductCache[1][2]) +
      state.mScales[11][3] * (sDotProductCache[3][0] - sDotProductCache[3][2]);
  state.mScales[15][3] =
      state.mScales[7][0] * (sDotProductCache[0][0] - sDotProductCache[0][3]) +
      state.mScales[7][1] * (sDotProductCache[1][0] - sDotProductCache[1][3]) +
      state.mScales[7][2] * (sDotProductCache[2][0] - sDotProductCache[2][3]);
#undef sDotProductCache
}

void ObjectCollisionBase::getNearestPoint(const GJKState& state, s32 idx, EGG::Vector3f& v) {
  f32 sum = 0.0f;
  v.setZero();

  for (s32 i = 0, mask = 1; i < 4; i++, mask <<= 1) {
    if (idx & mask) {
      sum += state.mScales[idx][i];
      v += Vec3_scale(state.mMinDiffPts[i], state.mScales[idx][i]);
    }
  }

  v *= 1.0f / sum;
}

} // namespace Field
