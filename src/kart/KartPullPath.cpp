// Adapted from Kinoko (MIT License, Copyright (c) 2023-2025 vabold and contributors)
// https://github.com/vabold/Kinoko

#include <kart/KartCollide.hpp>
#include <kart/KartObjectManager.hpp>
#include <kart/RKGeom.hpp>
#include <system/CourseMap.hpp>

#include <egg/math/eggMath.hpp>
#include <egg/math/eggVector.hpp>

extern "C" {
extern const EGG::Vector3f lbl_802A4100;
extern const char lbl_1_data_2B00[];
extern const char lbl_1_data_2B24[];

void VWarning(const char* file, int line, const char* msg, ...);
f32 FrSqrt(f32 x);

System::MapdataPointInfo* MapdataAreaBase_getRoute(const System::MapdataAreaBase* area);
void fn_1_9E724(EGG::Vector3f* dst, const EGG::Vector3f* v0, const EGG::Vector3f* v1);
}

namespace Kart {

static inline f32 checkedFSqrt(f32 x) {
  if (!(x >= 0.0f)) {
    VWarning(lbl_1_data_2B24, 0x273, lbl_1_data_2B00);
  }
  return x <= 0.0f ? 0.0f : x * FrSqrt(x);
}

inline bool KartPullPathTracker::isValidPointIdx(s32 idx) const {
  return idx >= 0 && idx < mPointInfo->getData()->pointCount;
}

static inline const System::MapdataPointInfo* pointInfo(
    const System::MapdataPointInfo* info) {
  return info;
}

inline void KartPullPathTracker::getPointPos(u16 idx, EGG::Vector3f& outPos) const {
  if (idx < pointInfo(mPointInfo)->getData()->pointCount) {
    const System::MapdataPointInfo::SData::Point& pt =
        pointInfo(mPointInfo)->getData()->points[idx];
    f32 z = pt.pos.z;
    f32 y = pt.pos.y;
    f32 x = pt.pos.x;
    outPos.x = x;
    outPos.y = y;
    outPos.z = z;
  }
}

inline void KartCollideAreaBase::getPoint(u16 idx, EGG::Vector3f& outPos, u16& outSetting0,
                                          u16& outSetting1) const {
  mPointInfo->getPoint(idx, outPos, outSetting0, outSetting1);
}

inline bool KartPullPathTracker::advancePointIdx() {
  bool ok = true;
  mCurrentIdx++;
  const System::MapdataPointInfo::SData* data = mPointInfo->getData();
  if (mCurrentIdx >= data->pointCount - 1) {
    if (data->settings[1] == 1) {
      mCurrentIdx = data->pointCount - 2;
      ok = false;
    } else {
      mCurrentIdx = 0;
    }
  }
  return ok;
}

KartPullPathTracker::KartPullPathTracker(KartCollideAreaBase* handle) {
  mCurrentIdx = 0;
  mPointInfo = nullptr;
  mHandle = handle;
}

KartPullPathTracker::~KartPullPathTracker() {}

void KartPullPathTracker::init() {}

void KartPullPathTracker::update() { calc(); }

void KartPullPathTracker::calc() {
  EGG::Vector3f point;
  EGG::Vector3f dir;
  s16 idx;

  if (search(0, idx, point, dir)) {
    mHandle->changePoint(idx, getDistance(point, dir));
  }

  if (!advancePointIdx()) {
    mCurrentIdx = 0;
  }
}

f32 KartPullPathTracker::getDistance(const EGG::Vector3f& point, const EGG::Vector3f& dir) const {
  EGG::Vector3f diff = getPos() - point;
  f32 dist = EGG::Mathf::sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
  f32 proj = __fabsf(diff.dot(dir));
  return checkedFSqrt(dist * dist - proj * proj);
}

bool KartPullPathTracker::search(s32 searchDir, s16& outIdx, EGG::Vector3f& outPoint,
                                 EGG::Vector3f& outDir) const {
  bool found = false;
  s32 p = -1;
  s32 c = 0;
  s32 n = 1;
  s16 curIdx = mCurrentIdx;
  outIdx = curIdx;

  if (searchDir == 1) {
    outIdx = curIdx + 1;
    p = 0;
    c = 1;
    n = 2;
  } else if (searchDir == 2) {
    outIdx = curIdx - 1;
    p = -2;
    c = -1;
    n = 0;
  }

  if (isValidPointIdx(mCurrentIdx + c) && isValidPointIdx(mCurrentIdx + n)) {
    EGG::Vector3f currentPos;
    EGG::Vector3f nextPos;
    EGG::Vector3f back;
    EGG::Vector3f front;
    EGG::Vector3f prevPos;

    getPointPos(mCurrentIdx + c, currentPos);
    getPointPos(mCurrentIdx + n, nextPos);

    nw4r::math::VEC3Sub(&back, &currentPos, &nextPos);
    back.normalise();
    front.x = -back.x;
    front.y = -back.y;
    front.z = -back.z;

    if (isValidPointIdx(mCurrentIdx + p)) {
      getPointPos(mCurrentIdx + p, prevPos);
      nw4r::math::VEC3Sub(&back, &prevPos, &currentPos);
      back.normalise();
    }

    RKPlane backPlane(currentPos, back);
    RKPlane frontPlane(nextPos, front);

    if (backPlane.isBehind(getPos()) && frontPlane.isBehind(getPos())) {
      found = true;
      EGG::Vector3f diff = getPos() - currentPos;
      outPoint = currentPos;
      outDir = front;
    }
  }

  return found;
}

KartPullPathTrackerRegional::KartPullPathTrackerRegional(KartCollideAreaBase* handle)
    : KartPullPathTracker(handle) {}

KartPullPathTrackerRegional::~KartPullPathTrackerRegional() {}

void KartPullPathTrackerRegional::calc() {
  if (mHandle->getIncomingIdx() < 0) {
    return;
  }

  EGG::Vector3f point;
  EGG::Vector3f dir;
  s16 idx;

  if (search(0, idx, point, dir)) {
    mHandle->changePoint(idx, getDistance(point, dir));
  } else {
    mHandle->resetDistance();
    if (search(1, idx, point, dir)) {
      mHandle->changePoint(idx, getDistance(point, dir));
    } else if (search(2, idx, point, dir)) {
      mHandle->changePoint(idx, getDistance(point, dir));
    }
  }
}

KartCollideAreaBase::KartCollideAreaBase(u8 trackerCount) {
  mTrackerCount = trackerCount;
  mTrackers = new KartPullPathTracker*[trackerCount];
}

KartCollideAreaBase::~KartCollideAreaBase() {}

void KartCollideAreaBase::init() {
  mDistance = -1.0f;
  mCurrentIdx = -1;
  mIncomingIdx = -1;
  mPointInfo = nullptr;
  mPullDir = lbl_802A4100;
  mPullSpeed = 0.0f;
  mMaxPullSpeed = 0.0f;
}

void KartCollideAreaBase::setTracker(u8 idx, KartPullPathTracker* tracker) {
  mTrackers[idx] = tracker;
}

void KartCollideAreaBase::setTrackerPointInfo(const System::MapdataPointInfo* info) {
  for (u8 i = 0; i < mTrackerCount; i++) {
    mTrackers[i]->setPointInfo(info);
  }
}

void KartCollideAreaBase::calcTrackers() {
  for (u8 i = 0; i < mTrackerCount; i++) {
    mTrackers[i]->update();
  }
}

void KartCollideAreaBase::changePoint(s16 idx, f32 distance) {
  if (!((mDistance < 0.0f && distance < 3000.0f) || distance < mDistance)) {
    return;
  }
  mIncomingIdx = idx;
  mDistance = distance;
  mTrackers[1]->setCurrentIdx(idx);
  calcPointChange();
}

void KartCollideAreaBase::resetDistance() { mDistance = -1.0f; }

void KartCollideAreaBase::calcPointChange() {
  if (mCurrentIdx == mIncomingIdx) {
    return;
  }

  EGG::Vector3f currentPos;
  u16 setting0;
  u16 pullInfluence;
  getPoint(mIncomingIdx, currentPos, setting0, pullInfluence);
  mPullSpeed = (f32)setting0;

  EGG::Vector3f nextPos;
  getPoint(mIncomingIdx + 1, nextPos, setting0, pullInfluence);

  nw4r::math::VEC3Sub(&mPullDir, &nextPos, &currentPos);
  mPullDir.normalise();

  if (pullInfluence == 1) {
    fn_1_9E724(&mPullDir, &mPullDir, &EGG::Vector3f::ey);
    mPullDir *= -1.0f;
  } else if (pullInfluence == 2) {
    fn_1_9E724(&mPullDir, &mPullDir, &EGG::Vector3f::ey);
  }

  mCurrentIdx = mIncomingIdx;
}

KartCollideArea::KartCollideArea() : KartCollideAreaBase(2) {
  setTracker(0, new KartPullPathTracker(this));
  setTracker(1, new KartPullPathTrackerRegional(this));
  init();
}

KartCollideArea::~KartCollideArea() {}

void KartCollideArea::init() {
  KartCollideAreaBase::init();
  mAreaId = -1;
  mRoadSpeedDecay = 1.0f;
}

void KartCollideArea::calc() {
  if (calcArea()) {
    if (mPointInfo->getData()->pointCount > 2) {
      calcTrackers();
    }
  }
}

bool KartCollideArea::calcArea() {
  s16 prevAreaId = mAreaId;
  const EGG::Vector3f& pos = getPos();
  mAreaId = System::CourseMap::instance()->findArea(pos, prevAreaId, 3);

  bool inArea = false;
  if (mAreaId >= 0) {
    if (prevAreaId < 0 || prevAreaId != mAreaId) {
      KartCollideAreaBase::init();
      mPointInfo = MapdataAreaBase_getRoute(System::CourseMap::instance()->getArea(mAreaId));
      if (mPointInfo->getData()->pointCount > 2) {
        setTrackerPointInfo(mPointInfo);
      } else {
        mIncomingIdx = 0;
        calcPointChange();
      }
      const System::MapdataAreaBase::SData* areaData =
          System::CourseMap::instance()->getArea(mAreaId)->getData();
      f32 decay = 0.9f + 0.001f * (f32)(s16)areaData->parameters[0];
      s16 p1 = areaData->parameters[1];
      mRoadSpeedDecay = decay;
      mMaxPullSpeed = (f32)p1;
      if ((KartObjectManager::spInstance->getFlags() & 4) != 0) {
        mMaxPullSpeed *= kartMove()->speedMult();
      }
    }
    inArea = true;
  } else {
    mAreaId = -1;
    mCurrentIdx = -1;
    mIncomingIdx = -1;
    mPullDir = lbl_802A4100;
  }

  return inArea;
}

} // namespace Kart
