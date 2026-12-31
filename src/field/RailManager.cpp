// Adapted from Kinoko (MIT): source/game/field/RailManager.cc
#include "RailManager.hpp"
#include "RailLine.hpp"
#include "RailSpline.hpp"

#include <egg/core/eggExpHeap.hpp>
#include <system/CourseMap.hpp>
#include <system/RaceConfig.hpp>

struct GameSceneStub {
  u8 _00[0xc94];
  EGG::ExpHeap* mpHeap;
};

extern "C" GameSceneStub* getGameScene();

namespace Field {

RailManager* RailManager::sInstance = nullptr;

void RailManager::createInstance() {
  if (sInstance == nullptr) {
    sInstance = new RailManager();
  }
  getGameScene()->mpHeap->getTotalFreeSize();
  sInstance->createPaths();
  getGameScene()->mpHeap->getTotalFreeSize();
}

RailManager::RailManager() {}

void RailManager::destroyInstance() {
  delete sInstance;
  sInstance = nullptr;
}

RailManager::~RailManager() {}

void RailManager::createPaths() {
  mRailCount = System::CourseMap::instance()->getPointInfoCount();
  mExtraCapacity = 8;
  mMaxRailCount = mRailCount + 8;
  mRails = new Rail*[mMaxRailCount];
  mMaxInterpolatorCount = mRailCount;

  mIsLiveView = (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
                 System::RaceConfig::Settings::CAMERA_MODE_LIVE_VIEW);
  if (mIsLiveView) {
    mInterpolatorCount = mRailCount * System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
    mMaxInterpolatorCount = mInterpolatorCount + mExtraCapacity;
    mPlayerCount = System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
  } else {
    mInterpolatorCount = mRailCount * System::RaceConfig::spInstance->mRaceScenario.mHudCount;
    mMaxInterpolatorCount = mInterpolatorCount + mExtraCapacity;
    mPlayerCount = System::RaceConfig::spInstance->mRaceScenario.mHudCount;
  }

  mInterpolators = new RailInterpolator*[mMaxInterpolatorCount];

  for (s16 i = 0; i < mRailCount; i++) {
    bool isGeoObjRail = false;
    u16 geoCount = System::CourseMap::instance()->getGeoObjCount();
    for (u16 j = 0; j < geoCount; j++) {
      s16 pathId = System::CourseMap::instance()->getGeoObj(j)->getPathId();
      if (pathId == i) {
        if (System::CourseMap::instance()->getPointInfo(i)->getSetting(0) == 1) {
          mRails[i] = new RailSpline(i, System::CourseMap::instance()->getPointInfo(i));
        } else {
          mRails[i] = new RailLine(i, System::CourseMap::instance()->getPointInfo(i));
        }
        isGeoObjRail = true;
        break;
      }
    }

    if (isGeoObjRail) {
      continue;
    }

    if (System::CourseMap::instance()->getPointInfo(i)->getSetting(0) == 1) {
      mRails[i] = new RailSpline(i, System::CourseMap::instance()->getPointInfo(i));
      for (u16 j = 0; j < mPlayerCount; j++) {
        mInterpolators[i * mPlayerCount + j] = new RailSmoothInterpolator(0.0f, i);
      }
    } else {
      mRails[i] = new RailLine(i, System::CourseMap::instance()->getPointInfo(i));
      for (u16 j = 0; j < mPlayerCount; j++) {
        mInterpolators[i * mPlayerCount + j] = new RailLinearInterpolator(0.0f, i);
      }
    }
  }
}

s16 RailManager::addRail(const EGG::Vector3f* points, s32 count, s32 type,
                         bool isOscillating, f32 tension) {
  if (type == 1) {
    mRails[mRailCount] = new RailSpline(mRailCount, points, count, type, isOscillating, tension);
    mInterpolators[mInterpolatorCount] = new RailSmoothInterpolator(0.0f, mRailCount);
  } else {
    mRails[mRailCount] = new RailLine(mRailCount, points, count, type, isOscillating, 0.1f);
    mInterpolators[mInterpolatorCount] = new RailLinearInterpolator(0.0f, mRailCount);
  }

  mRailCount++;
  mInterpolatorCount++;
  return mRailCount - 1;
}

void RailManager::setRailPoints(s32 railIdx, const EGG::Vector3f* points, u16 count,
                                f32 tension) {
  mRails[railIdx]->setPoints(points, count, tension);
  mInterpolators[getInterpolatorIdx(railIdx, 0)]->refreshRail();
}

void RailManager::setRailLastPoint(s32 railIdx, const EGG::Vector3f& pos, f32 tension) {
  mRails[railIdx]->setLastPoint(pos, tension);
  mInterpolators[getInterpolatorIdx(railIdx, 0)]->refreshRail();
}

Rail* RailManager::getRail(s32 idx) const {
  return mRails[idx];
}

RailInterpolator* RailManager::getRailInterpolator(s32 railIdx, s32 playerIdx) const {
  return mInterpolators[getInterpolatorIdx(railIdx, playerIdx)];
}

void RailManager::calc() {}

s16 RailManager::getInterpolatorIdx(s32 railIdx, s32 playerIdx) const {
  if (railIdx >= mMaxRailCount - mExtraCapacity) {
    return mMaxInterpolatorCount - (mMaxRailCount - railIdx);
  }
  return railIdx * mPlayerCount + playerIdx;
}

} // namespace Field
