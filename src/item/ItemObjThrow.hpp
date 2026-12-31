#pragma once

#include "item/ItemObjBreak.hpp"

namespace Item {

class ItemPlayerObj;

// Objects that fall off a kart
class ItemObjDrop : public ItemObjBreak {
public:
  // Falls out of the hands of a kart that something hit. dir is where the kart's ground faces.
  void startDrop(s32 speed, const EGG::Vector3f& pos, const EGG::Vector3f& kartSpeed,
                 const EGG::Vector3f& dir);
  void startDrop();
  // Goes on falling when what it lay on is gone.
  void startFall();
  void updateDrop();
  void onHitWallDrop(const EGG::Vector3f& pos, const EGG::Vector3f& dir);
};

// Objects that lie on the ground
class ItemObjSpread : public ItemObjDrop {
public:
  void startSpread();
  void resetBoxCol();
  void updateSpread();
  void onHitWallSpread(const EGG::Vector3f& pos, const EGG::Vector3f& dir);
};

// Objects that fly in an arc
class ItemObjThrow : public ItemObjSpread {
public:
  void startThrow(ItemPlayerObj* holder, s32 bounces, bool isForward, f32 angle, f32 speed,
                  f32 backSpeed);
  void startThrow(s32 bounces, const EGG::Vector3f* speed);
  void updateThrow(f32 gravity, f32 drag, f32 bounce);
  void onHitWallThrow(const EGG::Vector3f& pos, const EGG::Vector3f& dir);
  void initThrow(s32 bounces);

  f32 mBounces; // 0x1a0
};
static_assert(sizeof(ItemObjThrow) == 0x1a4);

} // namespace Item
