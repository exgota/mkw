#pragma once

#include "item/ItemObjBreak.hpp"

// The virtual functions of this class were first described by Pulsar (MIT license, Copyright (c)
// 2023 MelgMKW, Kumo.hpp).

namespace Item {

class ItemPlayer;

// The cloud over the head of a player. It hits them after ten seconds, unless they pass it on by
// touching somebody.
class ItemObjKumo : public ItemObjBreak {
public:
  static ItemObj** create(s32 count);

  static const ItemObjParam sParam;

  enum NetState {
    NET_STATE_PASS,
    NET_STATE_ATTACH,
    NET_STATE_LOSE,
    NET_STATE_STRIKE,
  };

  virtual void loadModel();
  virtual void calcModel();
  virtual void onSpawn();
  virtual s32 onBreak();
  virtual void onRemove();

  void update();
  // The owner touched another player.
  void attach(u8 playerIdx);
  u8 getOwnerIdx() const;
  u8 getLastOwnerIdx() const;

  void onPassEvent(u8 count, u8 from, u8 to);
  void onAttachEvent(u8 count, u8 from, u8 to);
  // With arg the cloud counts the change of owner itself.
  void onLoseEvent(u8 count, u8 from, u8 to, bool arg);
  void onStrikeEvent(u8 count, u8 to);

private:
  enum {
    TIME_STRIKE = 600,
    TIME_LAST_PASS = 598, // too late to get rid of the cloud
    TIME_REMOVE = 690,
  };

  void reset();
  void strike(bool isHarmless, bool isSilent);
  // Knocks a player back who touched somebody else.
  void bump(const EGG::Vector3f& pos, const EGG::Vector3f& playerPos, ItemPlayer* player);
  void bumpOwner(const EGG::Vector3f& pos, const EGG::Vector3f& ownerPos, ItemPlayer* owner);
  void attachFrom(u8 ownerIdx, u8 playerIdx);
  // Another console did not confirm that the cloud changed hands.
  void takeBack();
  void endRoulette();
  // Turns the cloud to the camera.
  void calcAxes(f32 t) NEVER_INLINE;
  void pass(u8 playerIdx);
  void setOwner(u8 playerIdx) NEVER_INLINE;
  void startLook(s32 frames);
  void resetFollow();
  void addFlash(f32 frames);
  void subFlash(f32 frames);
  bool canPass() const;

  // The player the cloud hangs over
  ItemPlayer* getPlayer() const { return mNextOwner ? mNextOwner : mOwner; }

  ItemPlayer* mOwner;       // 0x1a0
  u8 mLastOwnerIdx;         // 0x1a4
  s32 mPassCount;           // 0x1a8
  s32 mLookFrames;          // 0x1ac
  f32 mLookSide;            // 0x1b0
  bool mHasLooked;          // 0x1b4
  EGG::Vector3f mLookPos;   // 0x1b8, where the driver looks for the cloud
  ItemPlayer* mNextOwner;   // 0x1c4, has the cloud until their console says so
  s32 mNextOwnerTimer;      // 0x1c8
  f32 mFlash;               // 0x1cc, frame of the color animation
  bool mIsFlashing;         // 0x1d0
  s32 mPassDelay;           // 0x1d4, frames until the owner can pass the cloud on
  s32 mAge;                 // 0x1d8
  s32 mRemoteTimer;         // 0x1dc, frames the console of the owner has not answered
  EGG::Vector3f mFollowPos; // 0x1e0
  f32 mHeightAbove;         // 0x1ec, of the player
  f32 mBounce;              // 0x1f0
  f32 mBounceSpeed;         // 0x1f4
  // Both say how much of the way to the player the cloud covers in a frame.
  f32 mFollowRate;          // 0x1f8
  f32 mMinFollowRate;       // 0x1fc
};
static_assert(sizeof(ItemObjKumo) == 0x200);

} // namespace Item
