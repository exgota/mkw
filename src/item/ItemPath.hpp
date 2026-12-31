// Layout from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Item/ItemPlayer.hpp
#pragma once

#include <egg/math/eggVector.hpp>

namespace Item {

// A point of the item route of the course, and the way along the route
struct ItemPoint {
  ItemPoint& operator=(const ItemPoint& other) {
    mIdx = other.mIdx;
    mIsForward = other.mIsForward;
    mPos = other.mPos;
    return *this;
  }

  enum {
    NO_POINT = 255, // the course has no item route
  };

  void clear() {
    mIdx = NO_POINT;
    mIsForward = true;
    mPos.set(0.0f, 0.0f, 0.0f);
  }

  // Prepares what the functions below need to know about the routes of the course.
  static void initCourse();

  void init(u8 idx, bool isForward);
  void init(const ItemPoint& other) { init(other.mIdx, other.mIsForward); }
  // Looks up the point that belongs to the area around pos.
  bool findNearest(const EGG::Vector3f& pos, u8* idx) const;
  // Makes idx the nearest point if it is closer to pos than minDistSq.
  void testPoint(const EGG::Vector3f& pos, u8 idx, u8* nearest, f32* minDistSq) const;
  // Moves to the closest point that is up to two steps away. Returns false if that is this one.
  bool calc(const EGG::Vector3f& pos);
  // Follows the route to a point that is closer to pos than this one.
  bool search(const EGG::Vector3f& pos);
  // Moves on to the next point and returns true if that one is closer to pos.
  bool advance(const ItemPoint& next, const EGG::Vector3f& pos);
  // Finds the next point. Where the route splits, it takes the way of the player.
  void calcNext(ItemPoint& next, u32 playerIdx, bool arg);

  u8 mIdx;
  bool mIsForward;
  EGG::Vector3f mPos;
};
static_assert(sizeof(ItemPoint) == 0x10);

} // namespace Item
