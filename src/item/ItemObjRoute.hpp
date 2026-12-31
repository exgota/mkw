#pragma once

#include "item/ItemObjSlide.hpp"
#include "item/ItemObjTurn.hpp"
#include "item/ItemPath.hpp"

namespace Item {

// Shells that follow the item route of the course
class ItemObjRoute : public ItemObjSlide {
public:
  // The shell slides on its own for some frames before it joins the route. playerIdx picks the way
  // where the route splits.
  void startRoute(ItemPlayerObj* holder, s32 frames, bool isForward, bool arg, bool breaks,
                  u32 playerIdx, bool pointArg, f32 speed);
  // Joins the route. Returns false if the shell does not face the next point yet.
  bool startTurn();
  // Slides on its own and turns to the next point.
  void updateFree(u32 playerIdx, bool pointArg, f32 speed);
  void updateTurn(u32 playerIdx, bool pointArg, f32 speed, f32 speedRate);
  void updateRoute(f32 speed, f32 speedRate, u32 playerIdx, bool pointArg);
  void initRoute(s32 frames, bool arg, bool breaks, bool isReversed, u32 playerIdx, bool pointArg);

  ItemPoint mNextPoint; // 0x1dc
  ItemObjTurn mTurn;    // 0x1ec
  s32 mFreeFrames;      // 0x260, negative on the route
  f32 mInvFreeFrames;   // 0x264
  ItemPoint mPoint;     // 0x268
  bool mWasBehind;      // 0x278, had to turn around for the next point
  f32 mFollowRate;      // 0x27c, part of the way to the route in one frame
};
static_assert(sizeof(ItemObjRoute) == 0x280);

} // namespace Item
