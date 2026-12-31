// Function names partly from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Item/ItemPlayer.hpp and
// KMP/KMPManager.hpp
#define NW4R_MATH_BROADWAY

#include "item/ItemPath.hpp"

#include "geo/obj/SphereTest.hpp"
#include "item/ItemManager.hpp"
#include "kart/KartObjectManager.hpp"
#include "system/CourseMap.hpp"

using System::CourseMap;

namespace Item {

enum {
  AREA_TYPE_ITEM_POINT = 4,
};

// The item point for each area of the course
static u8* sAreaPoints;
// How many points a lap has if you always take the first way
static s32 sLapPointCount;

inline f32 getDistSq(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  return PSVECSquareDistance((const Vec*)&a, (const Vec*)&b);
}

inline s32 countAreas() {
  CourseMap* courseMap = CourseMap::instance();
  return courseMap->countAreas();
}

inline s32 countItemPoints() {
  CourseMap* courseMap = CourseMap::instance();
  return courseMap->countItemPoints();
}

void ItemPoint::initCourse() {
  s32 areaCount = countAreas();
  s32 pointCount = countItemPoints();
  sAreaPoints = new u8[areaCount];
  for (s32 i = 0; i < areaCount; i++) {
    sAreaPoints[i] = NO_POINT;
  }

  for (s32 i = 0; i < pointCount; i++) {
    EGG::Vector3f pos = CourseMap::instance()->getItemPoint(i)->getPosition();
    s16 areaIdx = CourseMap::instance()->findArea(pos, -1, AREA_TYPE_ITEM_POINT);
    if (areaIdx >= 0) {
      u8 other = sAreaPoints[areaIdx];
      if (other == NO_POINT) {
        sAreaPoints[areaIdx] = i;
      } else {
        // Keep the point that is closer to the enemy point of the area.
        EGG::Vector3f otherPos = CourseMap::instance()->getItemPoint(other)->getPosition();
        u8 enemyPointId = CourseMap::instance()->getArea(areaIdx)->getEnemyPointId();
        EGG::Vector3f enemyPos;
        CourseMap::instance()->getEnemyPoint(enemyPointId)->getPosition(enemyPos);
        f32 otherDistSq = getDistSq(otherPos, enemyPos);
        if (getDistSq(pos, enemyPos) < otherDistSq) {
          sAreaPoints[areaIdx] = i;
        }
      }
    }
  }

  bool isVisited[256];
  for (s32 i = 0; i < 256; i++) {
    isVisited[i] = false;
  }
  u8 idx = 0;
  sLapPointCount = 0;
  while (true) {
    isVisited[idx] = true;
    idx = CourseMap::instance()->getNextItemPoint(idx, 0);
    if (isVisited[idx]) {
      break;
    }
    sLapPointCount++;
  }
}

bool ItemPoint::findNearest(const EGG::Vector3f& pos, u8* idx) const {
  s16 areaIdx = CourseMap::instance()->findArea(pos, -1, AREA_TYPE_ITEM_POINT);
  if (areaIdx >= 0) {
    u8 point = sAreaPoints[areaIdx];
    if (point != NO_POINT) {
      *idx = point;
      return true;
    }
  }
  return false;
}

inline bool isCloser(const EGG::Vector3f& a, const EGG::Vector3f& b, f32* minDistSq) {
  f32 distSq = getDistSq(a, b);
  if (distSq < *minDistSq) {
    *minDistSq = distSq;
    return true;
  }
  return false;
}

void ItemPoint::testPoint(const EGG::Vector3f& pos, u8 idx, u8* nearest, f32* minDistSq) const {
  if (idx != *nearest) {
    EGG::Vector3f pointPos;
    CourseMap::instance()->getItemPoint(idx)->getPosition(pointPos);
    if (isCloser(pointPos, pos, minDistSq)) {
      *nearest = idx;
    }
  }
}

inline s32 toInt(s32 x) { return x; }

bool ItemPoint::calc(const EGG::Vector3f& pos) {
  u8 nearest = mIdx;
  f32 minDistSq = getDistSq(mPos, pos);
  u8 i;

  u8 count1;
  for (i = 0, count1 = toInt(CourseMap::instance()->getNextItemPointCount(mIdx)); i < (s32)count1; i++) {
    u8 next;
    testPoint(pos, next = CourseMap::instance()->getNextItemPoint(mIdx, i), &nearest, &minDistSq);
    for (u8 j = 0, subCount = toInt(CourseMap::instance()->getNextItemPointCount(next)); j < (s32)subCount; j++) {
      testPoint(pos, CourseMap::instance()->getNextItemPoint(next, j), &nearest, &minDistSq);
    }
    for (u8 j = 0, subCount = toInt(CourseMap::instance()->getPrevItemPointCount(next)); j < (s32)subCount; j++) {
      u8 idx = CourseMap::instance()->getPrevItemPoint(next, j);
      if (idx != mIdx) {
        testPoint(pos, idx, &nearest, &minDistSq);
      }
    }
  }

  u8 count4;
  for (i = 0, count4 = toInt(CourseMap::instance()->getPrevItemPointCount(mIdx)); i < (s32)count4; i++) {
    u8 prev;
    testPoint(pos, prev = CourseMap::instance()->getPrevItemPoint(mIdx, i), &nearest, &minDistSq);
    for (u8 j = 0, subCount = toInt(CourseMap::instance()->getPrevItemPointCount(prev)); j < (s32)subCount; j++) {
      testPoint(pos, CourseMap::instance()->getPrevItemPoint(prev, j), &nearest, &minDistSq);
    }
    for (u8 j = 0, subCount = toInt(CourseMap::instance()->getNextItemPointCount(prev)); j < (s32)subCount; j++) {
      u8 idx = CourseMap::instance()->getNextItemPoint(prev, j);
      if (idx != mIdx) {
        testPoint(pos, idx, &nearest, &minDistSq);
      }
    }
  }

  if (nearest != mIdx) {
    init(nearest, true);
    return true;
  }
  return false;
}

bool ItemPoint::search(const EGG::Vector3f& pos) {
  u8 idx = mIdx;
  f32 distSq = getDistSq(mPos, pos);
  u16 stepsLeft = CourseMap::instance()->countItemPoints();
  do {
    f32 minDistSq = 3.4028235e38f;
    u8 nearest = NO_POINT;
    s32 count = toInt(CourseMap::instance()->getNextItemPointCount(idx));
    for (u8 i = 0; i < count; i++) {
      testPoint(pos, CourseMap::instance()->getNextItemPoint(idx, i), &nearest, &minDistSq);
    }
    if (minDistSq < distSq) {
      if (nearest != mIdx) {
        init(nearest, true);
        return true;
      }
      return false;
    }
    stepsLeft--;
    idx = nearest;
  } while (stepsLeft > 1 && idx != mIdx);
  return false;
}

// The distance without the height
inline f32 getFlatDistSq(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  EGG::Vector3f delta(b.x - a.x, 0.0f, b.z - a.z);
  return VEC3LenSq(&delta);
}

bool ItemPoint::advance(const ItemPoint& next, const EGG::Vector3f& pos) {
  f32 distSq = getFlatDistSq(pos, mPos);
  if (getFlatDistSq(pos, next.mPos) < distSq) {
    init(next);
    return true;
  }
  return false;
}

inline f32 getDelta(f32 from, f32 to) { return to - from; }

inline f32 getFlatDeltaSq(const EGG::Vector3f& from, const EGG::Vector3f& to) {
  EGG::Vector3f delta(getDelta(from.x, to.x), 0.0f, getDelta(from.z, to.z));
  return VEC3LenSq(&delta);
}

inline bool isWithin(const EGG::Vector3f& a, const EGG::Vector3f& b, f32 dist) {
  dist *= dist;
  return getFlatDeltaSq(b, a) < dist;
}

inline bool isOpen(const System::MapdataItemPoint* point) {
  return point->getSetting(1) % 100 / 10 == 0;
}

// True if the item point is on the same side of the origin as a.
inline bool isSameSide(const EGG::Vector3f& origin, const EGG::Vector3f& a,
                       const System::MapdataItemPoint* point) {
  EGG::Vector3f b = point->getPosition();
  return (a.x - origin.x) * (b.x - origin.x) + (a.z - origin.z) * (b.z - origin.z) > 0.0f;
}

void ItemPoint::calcNext(ItemPoint& next, u32 playerIdx, bool arg) {
  const EGG::Vector3f* kartPos;
  u8 pointIdx;
  const EGG::Vector3f* pos;
  u8 idx;
  u8 nextIdx;
  s32 nextCount;
  // The ways that lead back from the next point
  s32 backCount;
  if (mIsForward) {
    nextIdx = CourseMap::instance()->getNextItemPoint(mIdx, 0);
    nextCount = CourseMap::instance()->getNextItemPointCount(mIdx);
    backCount = CourseMap::instance()->getPrevItemPointCount(nextIdx);
  } else {
    nextIdx = CourseMap::instance()->getPrevItemPoint(mIdx, 0);
    nextCount = CourseMap::instance()->getPrevItemPointCount(mIdx);
    backCount = CourseMap::instance()->getNextItemPointCount(nextIdx);
  }

  if (arg && (nextCount > 1 || backCount > 1) && playerIdx < 12) {
    // See which of the ways the player gets to first.
    u8 points[16];
    s32 count = 0;
    for (s32 k = 0; k < nextCount; k++) {
      points[count++] = mIsForward ? CourseMap::instance()->getNextItemPoint(mIdx, k)
                                   : CourseMap::instance()->getPrevItemPoint(mIdx, k);
    }
    for (s32 k = 0; k < backCount; k++) {
      points[count++] = mIsForward ? CourseMap::instance()->getPrevItemPoint(nextIdx, k)
                                   : CourseMap::instance()->getNextItemPoint(nextIdx, k);
    }
    u8 idx = ItemManager::spInstance->mPlayers[playerIdx].mPoint.mIdx;
    s32 maxSteps = 0.333f * sLapPointCount;
    for (s32 k = 0; k < maxSteps; k++) {
      for (s32 j = 0; j < count; j++) {
        if (idx == points[j]) {
          if (points[j] == mIdx) {
            if (backCount <= 1) {
              continue;
            }
            s32 other = nextCount + (j + 1 - nextCount) % backCount;
            idx = points[other];
            j = 0;
          }
          next.init(idx, j < nextCount ? mIsForward : !mIsForward);
          return;
        }
      }
      idx = CourseMap::instance()->getNextItemPoint(idx, 0);
    }
  }

  if (nextCount <= 1 && backCount <= 1) {
    next.init(nextIdx, mIsForward);
    return;
  }

  f32 minDistSq = 3.4028235e38f;
  if (playerIdx < 12) {
    kartPos =
        &Kart::KartObjectManager::spInstance->getObject(playerIdx)->getPos();
    if (isWithin(*kartPos, mPos, 15000.0f)) {
      u8 nearest = NO_POINT;
      for (u8 i = 0; i < nextCount; i++) {
        if (mIsForward) {
          pointIdx = CourseMap::instance()->getNextItemPoint(mIdx, i);
        } else {
          pointIdx = CourseMap::instance()->getPrevItemPoint(mIdx, i);
        }
        System::MapdataItemPoint* point = CourseMap::instance()->getItemPoint(pointIdx);
        if (isOpen(point)) {
          if (isSameSide(mPos, *kartPos, point)) {
            testPoint(*kartPos, pointIdx, &nearest, &minDistSq);
          }
        }
      }
      if (nearest != NO_POINT) {
        nextIdx = nearest;
      }
    }
  }

  if (backCount <= 1 || (mIsForward && !arg) || !(!mIsForward && playerIdx < 12)) {
    next.init(nextIdx, mIsForward);
    return;
  }

  u8 nearest = NO_POINT;
  u8 i;
  pos =
      &Kart::KartObjectManager::spInstance->getObject(playerIdx)->getPos();
  for (i = 0; i < backCount; i++) {
    if (mIsForward) {
      idx = CourseMap::instance()->getPrevItemPoint(nextIdx, i);
    } else {
      idx = CourseMap::instance()->getNextItemPoint(nextIdx, i);
    }
    if (idx != mIdx) {
      if ((!mIsForward && !arg) || !mIsForward) {
        nearest = idx;
        break;
      }
      System::MapdataItemPoint* point = CourseMap::instance()->getItemPoint(idx);
      if (isOpen(point)) {
        if (isSameSide(mPos, *pos, point)) {
          testPoint(*pos, idx, &nearest, &minDistSq);
        }
      }
    }
  }
  if (nearest != NO_POINT) {
    next.init(nearest, !mIsForward);
  } else {
    next.init(nextIdx, mIsForward);
  }
}

void ItemPoint::init(u8 idx, bool isForward) {
  mIdx = idx;
  mIsForward = isForward;
  if (mIdx != NO_POINT) {
    CourseMap::instance()->getItemPoint(idx)->getPosition(mPos);
  }
}

} // namespace Item
