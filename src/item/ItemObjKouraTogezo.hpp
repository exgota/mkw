#pragma once

#include "item/ItemObjTarget.hpp"
#include "item/ItemState.hpp"

// The flight of the shell was first described by Pulsar (MIT license, Copyright (c) 2023 MelgMKW,
// KouraTogezo.hpp).

namespace Item {

// The spiny shell. It follows the item route until it is near the leading player, circles them,
// waits above their head and dives.
class ItemObjKouraTogezo : public ItemObjTarget, public ItemStateMachine<ItemObjKouraTogezo> {
public:
  enum State {
    STATE_HELD,
    STATE_ROUTE,
    STATE_CHASE,
    STATE_CIRCLE,
    STATE_HOVER,
    STATE_DIVE,
    STATE_EXPLODING,
    STATE_COUNT,
  };

  static ItemObj** create(s32 count);
  static u32 pack(void* packet, ItemObj* obj, bool send);

  ItemObjKouraTogezo();

  virtual void hide();
  virtual void loadModel();
  virtual void calcModel();
  virtual void calcModelClipped();
  virtual void onSpawn();
  virtual bool initThrow(ItemPlayerObj* holder);
  virtual s32 onBreak();
  virtual void onRemove();
  virtual void vf_30();

  void update();
  bool isExploding() const { return mState == STATE_EXPLODING; }
  bool isHarmless() const { return mIsHarmless; }
  void startChase(u8 playerIdx);
  // Called for events of other consoles
  void setTarget(u8 playerIdx);
  // The player the shell is after, or 12
  u8 getTargetPlayerIdx() const;

  static const ItemObjParam sParam;

private:
  void onFindTarget();
  static void initConstants();
  u8 findLeader();
  void reset();
  // The effect behind the shell. isNear: it has reached its target.
  void updateTrail(const EGG::Matrix34f& mtx, bool isNear, s32 targetIdx) const;
  // Raises the shell above the ground. It rises to its full height while it follows the route or a
  // player.
  void calcHeight(bool isFollowing);
  // Turns the shell to dir. It leans into curves.
  void calcAxes(const EGG::Vector3f& dir, bool leans);
  void grow();
  // The leader if they are close to the shell, or 12
  u8 getCloseLeader() const;

  // State functions
  void updateHeld();
  void updateRouteState();
  void enterChase();
  void updateChase();
  void enterCircle();
  void updateCircle();
  void enterHover();
  static f32 getMinHoverRate();
  void subHoverDir(EGG::Vector3f& v, f32 scale);
  void updateHover();
  void enterDive();
  void updateDive();
  void enterExplode();
  void updateExplode();

  static ItemState<ItemObjKouraTogezo> sStates[STATE_COUNT];

  f32 mFlightHeight;              // 0x2dc
  f32 mSwing;                     // 0x2e0, up and down. While it hovers, how fast it follows.
  u16 mSwingAngle;                // 0x2e4
  unk32 _2e8;
  u8 mLeader;                     // 0x2ec, the player it is going for
  bool mHasPassedThrower;         // 0x2ed
  f32 mFlightSpeed;               // 0x2f0
  u16 mPassedPlayers;             // 0x2f4, bit for each player it has been after
  bool mIsEscaping;               // 0x2f6, the target has used a mushroom
  f32 mCircleRadius;              // 0x2f8
  u16 mCircleSpeed;               // 0x2fc
  EGG::Vector3f mMove;            // 0x300, way since the last frame
  EGG::Vector3f mLastDir;         // 0x30c
  EGG::Vector3f mLean;            // 0x318
  EGG::Vector3f mHoverDir;        // 0x324
  ModelDirector* mExplosionModel; // 0x330
  bool mIsHarmless;               // 0x334, the end of the explosion
  bool mIsReversed;               // 0x335, moves against mDir
};
static_assert(sizeof(ItemObjKouraTogezo) == 0x338);

} // namespace Item
