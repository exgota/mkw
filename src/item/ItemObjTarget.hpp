#pragma once

#include "item/ItemObjRoute.hpp"

namespace Item {

class ItemPlayer;

// Shells that leave the route to chase a player
class ItemObjTarget : public ItemObjRoute {
public:
  enum {
    NO_PLAYER = 12,
  };

  virtual void onSpawn();

  void resetTarget();
  // Follows the target until it is out of reach.
  const EGG::Vector3f& updateTargetPos(ItemPlayer* target);
  // Moves by the part speedRate of the way to a point that is offset from the target, but no
  // faster than maxSpeed. angle and radius give the point on a circle around the target.
  void chase(f32 maxSpeed, f32 radius, f32 speedRate, f32 turnRate, u16 angle, bool isTurn);
  void chase(f32 speedRate, f32 maxSpeed, f32 radius);
  void circle(f32 speedRate, f32 maxSpeed, f32 radius, s32 angleSpeed);
  // Moves by the part rate of the way to a point above the target.
  void hover(f32 rate, f32 height);
  // Chases the player if they are close and not straight ahead on the route.
  bool tryLock(u8 playerIdx, bool arg);
  void lock(u32 playerIdx);

  ItemPlayer* mTarget;       // 0x280
  EGG::Vector3f mTargetDir;  // 0x284, way the target is moving
  EGG::Vector3f mDelta;      // 0x290, to the point it is going to
  EGG::Vector3f mTargetPos;  // 0x29c
  bool mFollowsTarget;       // 0x2a8, false once the target is gone or safe
  bool _2a9;                 // turns at full rate from the start
  u8 mClosePlayerIdx;        // 0x2aa, player that is at the same point of the route
  EGG::Vector3f mOffset;     // 0x2ac, from the target
  s32 mCircleAngle;          // 0x2b8
};
static_assert(sizeof(ItemObjTarget) == 0x2bc);

} // namespace Item
