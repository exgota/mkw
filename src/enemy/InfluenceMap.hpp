// Keeps track of where a group of objects is on the path network, and how much they attract or repel the CPU
// players around them.
#pragma once

#include "enemy/PathNetwork.hpp"

namespace Enemy {

/// `T` is the type of object indices and counts.
template <typename T>
class InfluenceMap {
public:
  InfluenceMap(const char* name, T objectCount, f32 range, T maxObjectsPerLink, f32 radiusScale);
  ~InfluenceMap();

  void reset();
  /// Moves an object. Returns false if it is not near any path.
  bool setObject(T index, const EGG::Vector3f& position, s32 influence);
  void removeObject(T index);
  /// Returns false if the object is not on the map. Both pointers can be null.
  bool getObject(T index, EGG::Vector3f* position, s32* influence) const;

  void addInfluence(u8 fromId, u8 toId, s32 influence);
  /// Adds to the influence of a link, and less to those near it.
  void spreadInfluence(u16 link, s32 influence);
  s32 getInfluence(u8 fromId, u8 toId) const;

  /// Copies the indices of the objects on a link and returns their number.
  T getObjectsOnLink(u8 fromId, u8 toId, T* objects, T maxCount);

private:
  struct Object {
    Object() {}
    ~Object() {}

    bool isOnMap;           // 0x00
    EGG::Vector3f position; // 0x04
    s32 influence;          // 0x10
    u16 link;               // 0x14, the closest one
  };

  /// Adds the object to the list of the link if there is room.
  void addObject(u16 link, T index) {
    if (mLinkObjectCounts[link] < mMaxObjectsPerLink) {
      mLinkObjects[link][mLinkObjectCounts[link]] = index;
      mLinkObjectCounts[link]++;
    }
  }

  static u8 sCount;
  static f32 sMinDistance; ///< Smaller movements are ignored.

  u8 mId;                          // 0x00
  const char* mName;               // 0x04
  u16 mNodeCount;                  // 0x08
  const PathNetwork::Node* mNodes; // 0x0c
  u16 mLinkCount;                  // 0x10
  const PathNetwork::Link* mLinks; // 0x14
  T mObjectCount;                  // 0x18
  Object* mObjects;                // 0x1c
  f32 mRange;                      // 0x20
  f32 mInverseRange;               // 0x24
  s32* mInfluences;                // 0x28, for every link
  f32* mRemainingRanges;           // 0x2c, for every link, used by spreadInfluence
  u16* mSteps;                     // 0x30, for every link, used by spreadInfluence
  T* mLinkObjectCounts;            // 0x34, for every link
  T mMaxObjectsPerLink;            // 0x38
  T** mLinkObjects;                // 0x3c, for every link
  f32 mRadiusScale;                // 0x40
};

} // namespace Enemy
