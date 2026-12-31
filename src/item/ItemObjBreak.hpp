#pragma once

#include "item/ItemObj.hpp"

namespace Item {

// The original stacks one class for each way an object can go or move. Only the destructors and
// tables they leave behind show this, so the names are ours.

// Objects that vanish or explode
class ItemObjDisappear : public ItemObj {
public:
  // Returns false if the object is already on its way out. Held objects of this console wait for
  // sendSpawn unless force is set.
  bool startDisappear(bool force);
  void disappear(bool sendEvent);
  void updateDisappear();
  bool startExplode(bool force) NEVER_INLINE;
  void explode(bool sendEvent);
  void updateExplode();
  void disappearDragged();
  void explodeDragged();

  s32 mDisappearTimer; // 0x188
};

// Objects that break, or fly off when something hits them
class ItemObjBreak : public ItemObjDisappear {
public:
  enum Result {
    BREAK_NOW,
    BREAK_LATER, // once the other consoles know the object
    BREAK_NOT,
  };

  ItemObjBreak();

  s32 startBreak(bool force);
  void breakSelf(bool sendEvent);
  void breakByObject(bool sendEvent);
  void breakByPlayer(bool sendEvent, u8 playerIdx);
  void updateBreak();
  void onHitWallBreak();
  // Throws the broken object to the side it was hit on. dir is where the other one points.
  void flyAway(const EGG::Vector3f& pos, const EGG::Vector3f& speed, const EGG::Vector3f& dir,
               bool isReversed);
  void breakDragged();

  EGG::Vector3f mBreakSpeed; // 0x18c
  bool mIsBreakReversed;     // 0x198, tumbles the other way
  s32 mBreakTimer;           // 0x19c
};
static_assert(sizeof(ItemObjBreak) == 0x1a0);

} // namespace Item
