#pragma once

#include "item/ItemObjRoute.hpp"

namespace Item {

class ItemPlayer;

// Shells that home in on a player they see
class ItemObjTracking : public ItemObjRoute {
public:
  virtual void onSpawn();

  void resetTracking();
  // Flies to the target. Returns true if the shell loses it.
  bool track(bool breaksAtWall, f32 speed, f32 accel);
  // Takes the player as the target if they are in view and closer than bestDistSq. Returns 1 if so
  // and 0 if not.
  f32 checkTarget(u8 playerIdx, f32* bestDistSq, bool needsPosition);
  // Looks for a target. Returns true if there is one.
  bool findTarget(bool needsPosition, bool isSlow);
  void startTracking(u8 playerIdx);
  // The same for a shell that already moves with its target.
  void changeTarget(u8 playerIdx);
  void stopTracking();

  void setTarget(ItemPlayer* player);

  ItemPlayer* mTarget;        // 0x280
  f32 mTargetDist;            // 0x284
  EGG::Vector3f mTargetPos;   // 0x288, where the target is going to be
  EGG::Vector3f mTargetBack;  // 0x294, points away from the front of the target, smoothed
  EGG::Vector3f mTrackSpeed;  // 0x2a0, part of the speed that leads to the target
  s32 mWaitFrames;            // 0x2ac, near a target that belongs to another console
};
static_assert(sizeof(ItemObjTracking) == 0x2b0);

} // namespace Item
