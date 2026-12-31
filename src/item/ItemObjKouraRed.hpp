// Function names partly from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Item/Obj/KouraRed.hpp
#pragma once

#include "item/ItemObjTracking.hpp"
#include "item/ItemState.hpp"

namespace Item {

class ItemObjKouraRed : public ItemObjTracking, public ItemStateMachine<ItemObjKouraRed> {
public:
  enum State {
    STATE_HELD,
    STATE_SLIDE, // goes straight on
    STATE_SEARCH,
    STATE_ROUTE,
    STATE_TRACK,
    STATE_NEAR, // reaches the player it is going to hit
    STATE_LOST,
    STATE_COUNT,
  };

  static ItemObj** create(s32 count);
  static u32 pack(void* packet, ItemObj* obj, bool send);

  ItemObjKouraRed();

  virtual void loadModel();
  virtual void calcModel();
  virtual void calcModelClipped();
  virtual void onSpawn();
  virtual bool initThrow(ItemPlayerObj* holder);
  virtual s32 onBreak();
  virtual void onRemove();
  virtual void vf_30();

  void onHitWallKouraRed(const EGG::Vector3f& pos, const EGG::Vector3f& dir);
  // The player in front of the one that threw the shell, or 12
  u8 getPlayerAhead() const;
  void update();

  void updateSlideState();
  void onFindTarget();
  void search(bool needsPosition);
  // Called for events of other consoles
  void setTarget(u8 playerIdx);
  void loseTarget();
  void updateSearch();
  void enterRoute();
  void updateRouteState();
  void enterTrack();
  void updateTrack();
  bool isNear(Kart::KartObjectProxy* kart) const;
  void updateNear();
  void updateLost();
  // Does nothing, whatever hits the shell.
  void updateHeld(s32 reaction, ItemObj* other);

  // A shell that is still far from the player catches up first.
  bool canHit(u8 playerIdx);
  u8 getTargetPlayerIdx() const;

  static const ItemObjParam sParam;

  bool mIsReversed;     // 0x2d0, moves against mDir
  EGG::Vector3f mDelta; // 0x2d4, way since the last frame

private:
  static ItemState<ItemObjKouraRed> sStates[STATE_COUNT];
};
static_assert(sizeof(ItemObjKouraRed) == 0x2e0);

} // namespace Item
