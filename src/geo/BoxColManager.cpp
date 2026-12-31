// Adapted from Kinoko (MIT License): game/field/BoxColManager.cc
#define VEC3_DTOR_INLINE
#include "BoxColManager.hpp"
#include <enemy/AIManager.hpp>
#include <math.h>

extern "C" bool fn_1_228F6C(Enemy::AIManager*, u32);

BoxColManager* BoxColManager::spInstance;

template <>
EGG::TDisposer<BoxColManager>::~TDisposer() {
  BoxColManager::destroyInstance();
}

BoxColManager* BoxColManager::createInstance() {
  0.0f;
  if (spInstance == nullptr) {
    spInstance = new BoxColManager();
  }
  return spInstance;
}

void BoxColManager::destroyInstance() {
  if (spInstance != nullptr) {
    BoxColManager* instance = spInstance;
    spInstance = nullptr;
    delete instance;
  }
}

BoxColManager::BoxColManager() {
  mRightPoints = new BoxColRightPoint[256];
  mLeftPoints = new BoxColLeftPoint[256];
  mpUnitPool = new BoxColUnit[256];
  mppUnits = new BoxColUnit*[256];

  for (s32 i = 0; i < 256; i++) {
    mUnitIDs[i] = i + 1;
  }

  mNumUnits = 0;
  mNextUnitID = 0;
  clear();

  const EGG::Vector3f* upperBound = new EGG::Vector3f(999999.9f, 999999.9f, 999999.9f);
  insert(upperBound, 0, nullptr, 1.0f, 0.0f)->flags |= BOXCOL_FLAG_DISABLED;

  const EGG::Vector3f* lowerBound = new EGG::Vector3f(-999999.9f, -999999.9f, -999999.9f);
  insert(lowerBound, 0, nullptr, 1.0f, 0.0f)->flags |= BOXCOL_FLAG_DISABLED;
}

BoxColManager::~BoxColManager() {}

void BoxColManager::clear() {
  mNextPlayerID = 0x100;
  mNextItemID = 0x100;
  mNextObjectID = 0x100;
  mNextDrivableID = 0x100;
  mMaxID = 0;
  mCacheUnit = nullptr;
  mCacheRadius = -1.0f;
  mCacheFlag = 0;
}

void BoxColManager::calc() {
  clear();

  s32 activeUnitIdx = 0;
  for (s32 i = 0; activeUnitIdx < mNumUnits; ++i) {
    BoxColUnit& unit = mpUnitPool[i];
    if ((unit.flags & BOXCOL_FLAG_STATIC) == 0) {
      continue;
    }
    if ((unit.flags & (BOXCOL_FLAG_100 | BOXCOL_FLAG_CHANGE_SIZE)) == 0) {
      ++activeUnitIdx;
      continue;
    }
    const EGG::Vector3f* pos = unit.position;
    ++activeUnitIdx;
    f32 range = unit.range;
    unit.xMax = pos->x + range;
    unit.xMin = pos->x - range;
    mRightPoints[unit.rightPointID].xPos = pos->z + range;
    mLeftPoints[unit.leftPointID].xPos = pos->z - range;
    unit.flags &= ~BOXCOL_FLAG_CHANGE_SIZE;
  }

  for (s32 i = 1; i < mNumUnits; ++i) {
    s32 j = i;
    BoxColRightPoint* upper;
    BoxColRightPoint* lower;
    for (;
         (lower = &mRightPoints[j - 1])->xPos > (upper = &mRightPoints[j])->xPos && j >= 1;
         --j) {
      BoxColRightPoint tmp;
      tmp = *upper;
      *upper = *lower;
      *lower = tmp;

      BoxColLeftPoint& upperLow = mLeftPoints[upper->leftPoint];
      BoxColLeftPoint& lowerLow = mLeftPoints[lower->leftPoint];
      upperLow.rightPoint++;
      lowerLow.rightPoint--;

      mpUnitPool[upperLow.unitID].rightPointID++;
      mpUnitPool[lowerLow.unitID].rightPointID--;

      s32 minLeft = upper->minLeftPoint;
      if (minLeft == lower->leftPoint) {
        while (mLeftPoints[++minLeft].rightPoint < j) {}
        upper->minLeftPoint = minLeft;
      }

      if (lower->minLeftPoint > upper->leftPoint) {
        lower->minLeftPoint = upper->leftPoint;
      }
    }
  }

  for (s32 i = 1; i < mNumUnits; ++i) {
    s32 j = i;
    BoxColLeftPoint* upper;
    BoxColLeftPoint* lower;
    for (;
         (lower = &mLeftPoints[j - 1])->xPos > (upper = &mLeftPoints[j])->xPos && j >= 1;
         --j) {
      BoxColLeftPoint tmp;
      tmp = *upper;
      *upper = *lower;
      *lower = tmp;

      mRightPoints[upper->rightPoint].leftPoint++;
      mRightPoints[lower->rightPoint].leftPoint--;

      mpUnitPool[upper->unitID].leftPointID++;
      mpUnitPool[lower->unitID].leftPointID--;

      if (upper->rightPoint > lower->rightPoint) {
        s32 k = upper->rightPoint;
        while (k > lower->rightPoint && mRightPoints[k].minLeftPoint == j - 1) {
          mRightPoints[k--].minLeftPoint++;
        }
      } else {
        s32 k = lower->rightPoint;
        while (k > upper->rightPoint && mRightPoints[k].minLeftPoint == j) {
          mRightPoints[k--].minLeftPoint--;
        }
      }
    }
  }
}

void* BoxColManager::nextPlayer() {
  if (mNextPlayerID == 0x100) {
    return nullptr;
  }
  BoxColUnit* unit = mppUnits[mNextPlayerID];
  iterate(mNextPlayerID, BOXCOL_FLAG_DRIVER);
  return unit->userData;
}

void* BoxColManager::nextItem() {
  if (mNextItemID == 0x100) {
    return nullptr;
  }
  BoxColUnit* unit = mppUnits[mNextItemID];
  iterate(mNextItemID, BOXCOL_FLAG_ITEM);
  return unit->userData;
}

void* BoxColManager::nextObject() {
  if (mNextObjectID == 0x100) {
    return nullptr;
  }
  BoxColUnit* unit = mppUnits[mNextObjectID];
  iterate(mNextObjectID, BOXCOL_FLAG_OBJECT_TYPE_1 | BOXCOL_FLAG_OBJECT_TYPE_2);
  return unit->userData;
}

GeoObj::ObjDrivable* BoxColManager::nextDrivable() {
  if (mNextDrivableID == 0x100) {
    return nullptr;
  }
  BoxColUnit* unit = mppUnits[mNextDrivableID];
  iterate(mNextDrivableID, BOXCOL_FLAG_DRIVABLE);
  return static_cast<GeoObj::ObjDrivable*>(unit->userData);
}

void BoxColManager::resetIterators() {
  mNextPlayerID = -1;
  iterate(mNextPlayerID, BOXCOL_FLAG_DRIVER);

  mNextItemID = -1;
  iterate(mNextItemID, BOXCOL_FLAG_ITEM);

  mNextObjectID = -1;
  iterate(mNextObjectID, BOXCOL_FLAG_OBJECT_TYPE_1 | BOXCOL_FLAG_OBJECT_TYPE_2);

  mNextDrivableID = -1;
  iterate(mNextDrivableID, BOXCOL_FLAG_DRIVABLE);
}

BoxColUnit* BoxColManager::insertPlayer(const EGG::Vector3f* pos, bool alwaysRecalc, void* userData, f32 radius, f32 thickness) {
  u32 flags = BOXCOL_FLAG_DRIVER;
  if (alwaysRecalc) {
    flags |= BOXCOL_FLAG_100;
  }
  return insert(pos, flags, userData, radius, thickness);
}

BoxColUnit* BoxColManager::insertItemObj(const EGG::Vector3f* pos, bool alwaysRecalc, void* userData, f32 radius, f32 thickness) {
  u32 flags = BOXCOL_FLAG_ITEM;
  if (alwaysRecalc) {
    flags |= BOXCOL_FLAG_100;
  }
  return insert(pos, flags, userData, radius, thickness);
}

BoxColUnit* BoxColManager::insertObject(const EGG::Vector3f* pos, bool alwaysRecalc, GeoObj::ObjBase* obj, f32 radius, f32 thickness) {
  Enemy::AIManager* ai = Enemy::AIManager::getInstance();
  u32 flags;
  if (fn_1_228F6C(ai, obj->getId())) {
    flags = BOXCOL_FLAG_OBJECT_TYPE_1;
  } else {
    flags = BOXCOL_FLAG_OBJECT_TYPE_2;
  }
  if (alwaysRecalc) {
    flags |= BOXCOL_FLAG_100;
  }
  return insert(pos, flags, obj, radius, thickness);
}

BoxColUnit* BoxColManager::insertDrivable(const EGG::Vector3f* pos, bool alwaysRecalc, void* userData, f32 radius, f32 thickness) {
  u32 flags = BOXCOL_FLAG_DRIVABLE;
  if (alwaysRecalc) {
    flags |= BOXCOL_FLAG_100;
  }
  return insert(pos, flags, userData, radius, thickness);
}

BoxColUnit* BoxColManager::insert(const EGG::Vector3f* pos, u32 flags, void* userData, f32 radius, f32 thickness) {
  if (mNumUnits >= 0x100) {
    return nullptr;
  }

  s32 unitID = mNextUnitID;
  BoxColUnit& unit = mpUnitPool[unitID];
  unit.set(pos, flags, userData, radius, thickness);
  mNextUnitID = mUnitIDs[unitID];

  f32 range = radius + thickness;
  f32 zHigh = pos->z + range;
  f32 zLow = pos->z - range;

  if (mNumUnits == 0) {
    mRightPoints[0].leftPoint = 0;
    mRightPoints[0].minLeftPoint = 0;
    mLeftPoints[0].unitID = unitID;
    mRightPoints[0].xPos = zHigh;
    mLeftPoints[0].rightPoint = 0;
    mLeftPoints[0].unitID = unitID;
    mLeftPoints[0].xPos = zLow;
    mpUnitPool[0].rightPointID = 0;
    mpUnitPool[0].leftPointID = 0;
    mNumUnits = 1;
    return &unit;
  }

  s32 rightPointIdx = 0;
  s32 leftPointIdx = 0;
  s32 step = mNumUnits;
  while (true) {
    s32 rightSearch = rightPointIdx + step;
    s32 leftSearch = leftPointIdx + step;
    if (rightSearch <= mNumUnits && zHigh > mRightPoints[rightSearch - 1].xPos) {
      rightPointIdx = rightSearch;
    }
    if (leftSearch <= mNumUnits && zLow > mLeftPoints[leftSearch - 1].xPos) {
      leftPointIdx = leftSearch;
    }
    if (step == 1) {
      break;
    }
    step = (step + 1) >> 1;
  }

  unit.rightPointID = rightPointIdx;
  unit.leftPointID = leftPointIdx;

  for (s32 i = mNumUnits; i > rightPointIdx; --i) {
    BoxColRightPoint& right = mRightPoints[i];
    right = mRightPoints[i - 1];
    BoxColLeftPoint& left = mLeftPoints[right.leftPoint];
    left.rightPoint++;
    mpUnitPool[left.unitID].rightPointID++;
    if (right.minLeftPoint >= leftPointIdx) {
      right.minLeftPoint++;
    }
  }

  mRightPoints[rightPointIdx].leftPoint = leftPointIdx;
  mRightPoints[rightPointIdx].xPos = zHigh;

  if (rightPointIdx == mNumUnits || mRightPoints[(s32)(rightPointIdx + 1)].minLeftPoint > leftPointIdx) {
    mRightPoints[rightPointIdx].minLeftPoint = leftPointIdx;
    for (s32 i = rightPointIdx - 1; i >= 0 && mRightPoints[i].minLeftPoint > leftPointIdx; --i) {
      mRightPoints[i].minLeftPoint = leftPointIdx;
    }
  } else {
    mRightPoints[rightPointIdx].minLeftPoint = mRightPoints[(s32)(rightPointIdx + 1)].minLeftPoint;
  }

  for (s32 i = mNumUnits; i > leftPointIdx; --i) {
    BoxColLeftPoint& left = mLeftPoints[i];
    left = mLeftPoints[i - 1];
    mRightPoints[left.rightPoint].leftPoint++;
    mpUnitPool[left.unitID].leftPointID++;
  }

  mLeftPoints[leftPointIdx].rightPoint = rightPointIdx;
  mLeftPoints[leftPointIdx].unitID = unitID;
  mLeftPoints[leftPointIdx].xPos = zLow;
  mNumUnits++;

  return &unit;
}

void BoxColManager::remove(BoxColUnit*& unit) {
  if (unit == nullptr || (unit->flags & BOXCOL_FLAG_STATIC) == 0) {
    return;
  }

  s32 rightPointIdx = unit->rightPointID;
  s32 leftPointIdx = unit->leftPointID;

  for (s32 i = rightPointIdx; i < mNumUnits - 1; ++i) {
    BoxColRightPoint& right = mRightPoints[i];
    right = mRightPoints[i + 1];
    BoxColLeftPoint& left = mLeftPoints[right.leftPoint];
    left.rightPoint--;
    mpUnitPool[left.unitID].rightPointID--;
    if (right.minLeftPoint > leftPointIdx) {
      right.minLeftPoint--;
    }
  }

  for (s32 i = leftPointIdx; i < mNumUnits - 1; ++i) {
    BoxColLeftPoint& left = mLeftPoints[i];
    left = mLeftPoints[i + 1];
    BoxColRightPoint& right = mRightPoints[left.rightPoint];
    right.leftPoint--;
    mpUnitPool[left.unitID].leftPointID--;

    if (left.rightPoint < rightPointIdx) {
      s32 minLeft = mRightPoints[left.rightPoint].minLeftPoint;
      if (minLeft == leftPointIdx) {
        while (mLeftPoints[minLeft].rightPoint < left.rightPoint) {
          minLeft++;
        }
        mRightPoints[left.rightPoint].minLeftPoint = minLeft;
      }
    }
  }

  unit->makeDynamic();
  s32 unitID = unit - mpUnitPool;
  mUnitIDs[unitID] = mNextUnitID;
  mNextUnitID = unitID;
  mNumUnits--;
  unit = nullptr;
}

void BoxColManager::initIterators(BoxColUnit* unit, u32 boxColFlag) {
  search(unit, boxColFlag);
  resetIterators();
}

void BoxColManager::search(BoxColUnit* unit, u32 boxColFlag) {
  if ((unit->flags & BOXCOL_FLAG_STATIC) == 0) {
    return;
  }

  s32 rightPointIdx = unit->rightPointID;
  s32 leftPointIdx = unit->leftPointID;
  s32 origLeftPointIdx = unit->leftPointID;

  f32 highZPos = mRightPoints[rightPointIdx].xPos;
  f32 lowZPos = mLeftPoints[origLeftPointIdx].xPos;

  f32 xMax = unit->xMax;
  f32 xMin = unit->xMin;

  const EGG::Vector3f* pos = unit->position;
  f32 radius = unit->radius;

  f32 zHigh = pos->z + radius;
  f32 zLow = pos->z - radius;
  f32 xHigh = pos->x + radius;
  f32 xLow = pos->x - radius;

  s32 maxIdx = mNumUnits - 1;

  mMaxID = 0;
  mCacheUnit = unit;
  mCacheRadius = -1.0f;
  mCacheFlag = boxColFlag;

  while (rightPointIdx > 7 && mRightPoints[rightPointIdx - 8].xPos >= lowZPos) {
    rightPointIdx -= 8;
  }
  while (rightPointIdx > 0 && mRightPoints[rightPointIdx - 1].xPos >= lowZPos) {
    rightPointIdx--;
  }

  while (leftPointIdx < maxIdx - 7 && mLeftPoints[leftPointIdx + 8].xPos <= highZPos) {
    leftPointIdx += 8;
  }
  while (leftPointIdx < maxIdx && mLeftPoints[leftPointIdx + 1].xPos <= highZPos) {
    leftPointIdx++;
  }

  u8 minLeft = mRightPoints[rightPointIdx].minLeftPoint;
  for (; leftPointIdx >= minLeft; --leftPointIdx) {
    BoxColLeftPoint& left = mLeftPoints[leftPointIdx];
    if (left.rightPoint >= rightPointIdx && leftPointIdx != origLeftPointIdx) {
      BoxColUnit& candidate = mpUnitPool[left.unitID];
      if (candidate.xMax < xMin || candidate.xMin > xMax) {
        continue;
      }
      if ((candidate.flags & boxColFlag) == 0 || (candidate.flags & BOXCOL_FLAG_DISABLED) != 0) {
        continue;
      }
      f32 candRadius = candidate.radius;
      const EGG::Vector3f* candPos = candidate.position;
      if (candPos->z + candRadius < zLow || candPos->z - candRadius > zHigh) {
        continue;
      }
      if (candPos->x + candRadius < xLow || candPos->x - candRadius > xHigh) {
        continue;
      }
      mppUnits[mMaxID++] = &candidate;
      if (mMaxID == 0x100) {
        break;
      }
    }
    if (leftPointIdx == 0) {
      break;
    }
  }
}

void BoxColManager::initIterators(const EGG::Vector3f& pos, f32 radius, u32 boxColFlag) {
  search(pos, radius, boxColFlag);
  resetIterators();
}

void BoxColManager::search(const EGG::Vector3f& pos, f32 radius, u32 boxColFlag) {
  s32 rightPointIdx = 0;
  s32 leftPointIdx = 0;
  f32 zHigh = pos.z + radius;
  f32 zLow = pos.z - radius;
  f32 xHigh = pos.x + radius;
  f32 xLow = pos.x - radius;

  mMaxID = 0;
  mCacheUnit = nullptr;
  mCachePos = pos;
  mCacheRadius = radius;
  mCacheFlag = boxColFlag;

  s32 step = mNumUnits - 1;
  while (true) {
    s32 rightSearch = rightPointIdx + step;
    s32 leftSearch = leftPointIdx + step;
    if (rightSearch <= mNumUnits && zLow > mRightPoints[rightSearch - 1].xPos) {
      rightPointIdx = rightSearch;
    }
    if (leftSearch <= mNumUnits && zHigh >= mLeftPoints[leftSearch].xPos) {
      leftPointIdx = leftSearch;
    }
    if (step == 1) {
      break;
    }
    step = (step + 1) >> 1;
  }

  u8 minLeft = mRightPoints[rightPointIdx].minLeftPoint;
  for (; leftPointIdx >= minLeft; --leftPointIdx) {
    BoxColLeftPoint& left = mLeftPoints[leftPointIdx];
    if (left.rightPoint >= rightPointIdx) {
      BoxColUnit& candidate = mpUnitPool[left.unitID];
      if (candidate.xMax < xLow || candidate.xMin > xHigh) {
        continue;
      }
      if ((candidate.flags & boxColFlag) == 0 || (candidate.flags & BOXCOL_FLAG_DISABLED) != 0) {
        continue;
      }
      mppUnits[mMaxID++] = &candidate;
      if (mMaxID == 0x100) {
        break;
      }
    }
    if (leftPointIdx == 0) {
      break;
    }
  }
}

void BoxColManager::reinsertUnit(BoxColUnit* unit) {
  f32 radius = unit->radius;
  f32 thickness = unit->range - radius;
  const EGG::Vector3f* pos = unit->position;
  u32 flags = unit->flags;
  void* userData = unit->userData;

  remove(unit);
  insert(pos, 0, userData, radius, thickness)->flags = flags;
}

bool BoxColManager::isSphereInSpatialCache(const EGG::Vector3f& pos, f32 radius, u32 flag) const {
  if (-1.0f != mCacheRadius && mCacheFlag == (mCacheFlag | flag)) {
    float v4 = mCacheRadius - radius;
    if (fabs((pos.x - mCachePos.x)) <= v4 && fabs((pos.z - mCachePos.z)) <= v4)
      return true;
  }

  #pragma force_active on
  static const f32 sSpatialBoundUnused = 999999.9f;
  #pragma force_active reset
  return false;
}
