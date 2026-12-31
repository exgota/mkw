#include "enemy/InfluenceMap.hpp"

#include <egg/math/eggMath.hpp>

#include "field/VectorUtil.hpp"

namespace Enemy {

static inline f32 lerp(f32 from, f32 to, f32 t) { return from + t * (to - from); }
template <typename T>
static inline T minimum(T a, T b) { return a > b ? b : a; }

static inline f32 getDistance(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 x = a.x - b.x;
  f32 y = a.y - b.y;
  f32 z = a.z - b.z;
  return EGG::Math<f32>::sqrt(x * x + y * y + z * z);
}

template <typename T>
u8 InfluenceMap<T>::sCount = 0;

template <typename T>
f32 InfluenceMap<T>::sMinDistance = 10.0f;

template <typename T>
InfluenceMap<T>::InfluenceMap(const char* name, T objectCount, f32 range, T maxObjectsPerLink, f32 radiusScale)
    : mId(sCount), mName(name), mObjectCount(objectCount), mRange(range),
      mMaxObjectsPerLink(maxObjectsPerLink), mRadiusScale(radiusScale) {
  mInverseRange = 1.0f / mRange;
  const PathNetwork* network = PathNetwork::spInstance;
  mNodeCount = network->mNodeCount;
  mNodes = network->mNodes;
  mLinkCount = network->mLinkCount;
  mLinks = network->mLinks;

  mObjects = new Object[objectCount];
  mInfluences = new s32[mLinkCount];
  mRemainingRanges = new f32[mLinkCount];
  mSteps = new u16[mLinkCount];
  mLinkObjectCounts = new T[mLinkCount];
  mLinkObjects = new T*[mLinkCount];
  for (u16 i = 0; i < mLinkCount; i++) {
    mLinkObjects[i] = new T[mMaxObjectsPerLink];
  }
  sCount++;
}

template <typename T>
InfluenceMap<T>::~InfluenceMap() {
  sCount--;
  delete[] mObjects;
  delete[] mInfluences;
  delete[] mRemainingRanges;
  delete[] mSteps;
  for (u16 i = 0; i < mLinkCount; i++) {
    delete[] mLinkObjects[i];
  }
  delete[] mLinkObjects;
  delete[] mLinkObjectCounts;
}

template <typename T>
void InfluenceMap<T>::reset() {
  for (T i = 0; i < mObjectCount; i++) {
    mObjects[i].isOnMap = false;
  }
  for (u16 i = 0; i < mLinkCount; i++) {
    mInfluences[i] = 0;
  }
  for (u16 i = 0; i < mLinkCount; i++) {
    mLinkObjectCounts[i] = 0;
  }
}

template <typename T>
bool InfluenceMap<T>::setObject(T index, const EGG::Vector3f& position, s32 influence) {
  if (influence == mObjects[index].influence) {
    if (getDistance(mObjects[index].position, position) <= sMinDistance) {
      return true;
    }
  }
  removeObject(index);

  u16 closestLink = mLinkCount;
  f32 closestDistance;
  for (u16 i = 0; i < mLinkCount; i++) {
    if (mLinks[i].isPoint) {
      continue;
    }
    u16 from = mLinks[i].from;
    u16 to = mLinks[i].to;
    EGG::Vector3f fromOffset = VEC3_sub(position, mNodes[from].position);
    EGG::Vector3f toOffset = VEC3_sub(position, mNodes[to].position);
    f32 distanceAlong = mLinks[i].direction.dot(fromOffset);
    EGG::Vector3f oppositeDirection = VEC3_fromNeg(mLinks[i].direction);
    f32 distanceLeft = oppositeDirection.dot(toOffset);
    if (distanceAlong < 0.0f || distanceLeft < 0.0f) {
      continue;
    }

    f32 ratio = distanceAlong * mLinks[i].inverseLength;
    if (ratio > 1.0f) {
      ratio = 1.0f;
    } else if (ratio < 0.0f) {
      ratio = 0.0f;
    }
    f32 radius = lerp(mRadiusScale * mNodes[from].radius, mRadiusScale * mNodes[to].radius, ratio);
    EGG::Vector3f onLink = Vec3_scale(mLinks[i].direction, distanceAlong);
    f32 distance = getDistance(fromOffset, onLink);
    if (radius < distance) {
      continue;
    }
    if (mLinkCount <= closestLink || (closestLink < mLinkCount && distance < closestDistance)) {
      closestLink = i;
      closestDistance = distance;
    }
    addObject(i, index);
  }

  for (u16 i = 0; i < mNodeCount; i++) {
    f32 distance = getDistance(position, mNodes[i].position);
    if (mRadiusScale * mNodes[i].radius < distance) {
      continue;
    }
    if (mNodes[i].linkCount > 1 &&
        (mLinkCount <= closestLink || (closestLink < mLinkCount && distance < closestDistance))) {
      closestDistance = distance;
      closestLink = mNodes[i].links[0];
    }
    for (u16 j = 0; j < mNodes[i].linkCount; j++) {
      u16 link = mNodes[i].links[j];
      bool isOnLink = false;
      for (T k = 0; k < mLinkObjectCounts[link]; k++) {
        if (index == mLinkObjects[link][k]) {
          isOnLink = true;
          break;
        }
      }
      if (!isOnLink) {
        addObject(link, index);
      }
    }
  }

  if (closestLink < mLinkCount) {
    mObjects[index].position = position;
    mObjects[index].influence = influence;
    mObjects[index].link = closestLink;
    mObjects[index].isOnMap = true;
    spreadInfluence(closestLink, influence);
    return true;
  }
  return false;
}

template <typename T>
void InfluenceMap<T>::removeObject(T index) {
  if (!mObjects[index].isOnMap) {
    return;
  }
  spreadInfluence(mObjects[index].link, -mObjects[index].influence);
  for (u16 i = 0; i < mLinkCount; i++) {
    T count = mLinkObjectCounts[i];
    for (u16 j = 0; j < count; j++) {
      if (index == mLinkObjects[i][j]) {
        for (; j < mLinkObjectCounts[i] - 1; j++) {
          mLinkObjects[i][j] = mLinkObjects[i][j + 1];
        }
        mLinkObjectCounts[i]--;
        break;
      }
    }
  }
  mObjects[index].isOnMap = false;
}

template <typename T>
bool InfluenceMap<T>::getObject(T index, EGG::Vector3f* position, s32* influence) const {
  if (mObjects[index].isOnMap) {
    if (position) {
      *position = mObjects[index].position;
    }
    if (influence) {
      *influence = mObjects[index].influence;
    }
    return true;
  }
  return false;
}

template <typename T>
void InfluenceMap<T>::addInfluence(u8 fromId, u8 toId, s32 influence) {
  spreadInfluence(PathNetwork::spInstance->getLinkIndex(fromId, toId), influence);
}

template <typename T>
void InfluenceMap<T>::spreadInfluence(u16 link, s32 influence) {
  for (u16 i = 0; i < mLinkCount; i++) {
    mRemainingRanges[i] = 0.0f;
    mSteps[i] = 0xffff;
  }
  mRemainingRanges[link] = mRange;
  mSteps[link] = 0;

  for (u16 step = 0; step < 0xffff; step++) {
    bool isChanged = false;
    for (u16 i = 0; i < mLinkCount; i++) {
      if (step == mSteps[i]) {
        for (u16 j = 0; j < mLinks[i].neighbourCount; j++) {
          u16 neighbour = mLinks[i].neighbours[j];
          f32 remaining = mRemainingRanges[i] - 0.5f * (mLinks[i].length + mLinks[neighbour].length);
          if (mRemainingRanges[neighbour] < remaining) {
            mRemainingRanges[neighbour] = remaining;
            mSteps[neighbour] = step + 1;
            isChanged = true;
          }
        }
      }
    }
    if (!isChanged) {
      break;
    }
  }

  for (u16 i = 0; i < mLinkCount; i++) {
    f32 rate = mInverseRange * mRemainingRanges[i];
    mInfluences[i] += (s32)(influence * (rate * rate));
  }
}

template <typename T>
s32 InfluenceMap<T>::getInfluence(u8 fromId, u8 toId) const {
  return mInfluences[PathNetwork::spInstance->getLinkIndex(fromId, toId)];
}

template <typename T>
T InfluenceMap<T>::getObjectsOnLink(u8 fromId, u8 toId, T* objects, T maxCount) {
  u16 link = PathNetwork::spInstance->getLinkIndex(fromId, toId);
  T count = minimum(mLinkObjectCounts[link], maxCount);
  for (T i = 0; i < count; i++) {
    objects[i] = mLinkObjects[link][i];
  }
  return count;
}

template InfluenceMap<u8>::InfluenceMap(const char* name, u8 objectCount, f32 range, u8 maxObjectsPerLink, f32 radiusScale);
template InfluenceMap<u16>::InfluenceMap(const char* name, u16 objectCount, f32 range, u16 maxObjectsPerLink, f32 radiusScale);
template InfluenceMap<u32>::InfluenceMap(const char* name, u32 objectCount, f32 range, u32 maxObjectsPerLink, f32 radiusScale);
template InfluenceMap<u8>::~InfluenceMap();
template InfluenceMap<u16>::~InfluenceMap();
template InfluenceMap<u32>::~InfluenceMap();
template void InfluenceMap<u8>::reset();
template void InfluenceMap<u16>::reset();
template void InfluenceMap<u32>::reset();
template bool InfluenceMap<u8>::setObject(u8 index, const EGG::Vector3f& position, s32 influence);
template bool InfluenceMap<u16>::setObject(u16 index, const EGG::Vector3f& position, s32 influence);
template bool InfluenceMap<u32>::setObject(u32 index, const EGG::Vector3f& position, s32 influence);
template void InfluenceMap<u8>::removeObject(u8 index);
template void InfluenceMap<u16>::removeObject(u16 index);
template void InfluenceMap<u32>::removeObject(u32 index);
template bool InfluenceMap<u8>::getObject(u8 index, EGG::Vector3f* position, s32* influence) const;
template bool InfluenceMap<u16>::getObject(u16 index, EGG::Vector3f* position, s32* influence) const;
template bool InfluenceMap<u32>::getObject(u32 index, EGG::Vector3f* position, s32* influence) const;
template void InfluenceMap<u8>::addInfluence(u8 fromId, u8 toId, s32 influence);
template void InfluenceMap<u16>::addInfluence(u8 fromId, u8 toId, s32 influence);
template void InfluenceMap<u32>::addInfluence(u8 fromId, u8 toId, s32 influence);
template void InfluenceMap<u8>::spreadInfluence(u16 link, s32 influence);
template void InfluenceMap<u16>::spreadInfluence(u16 link, s32 influence);
template void InfluenceMap<u32>::spreadInfluence(u16 link, s32 influence);
template s32 InfluenceMap<u8>::getInfluence(u8 fromId, u8 toId) const;
template s32 InfluenceMap<u16>::getInfluence(u8 fromId, u8 toId) const;
template s32 InfluenceMap<u32>::getInfluence(u8 fromId, u8 toId) const;
template u8 InfluenceMap<u8>::getObjectsOnLink(u8 fromId, u8 toId, u8* objects, u8 maxCount);
template u16 InfluenceMap<u16>::getObjectsOnLink(u8 fromId, u8 toId, u16* objects, u16 maxCount);
template u32 InfluenceMap<u32>::getObjectsOnLink(u8 fromId, u8 toId, u32* objects, u32 maxCount);

} // namespace Enemy
