// Layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Item/ItemPlayer.hpp
#pragma once

#include "item/ItemBehavior.hpp"
#include "item/ItemPath.hpp"
#include "item/ItemPlayerObj.hpp"
#include "kart/KartObjectProxy.hpp"

class Driver;

namespace Item {

class ItemPlayer;

// The spinning item box in the corner of the screen. Only runs for local players.
class ItemRoulette {
public:
  enum State {
    STATE_IDLE,
    STATE_SPINNING,
    STATE_STOPPING,
  };

  ItemRoulette();
  ~ItemRoulette() {}
  void reset();
  void init(ItemPlayer* player);
  void start(u16 itemBoxType, u8 position, bool isHuman, bool isShort);
  void restart();
  void finish();
  void stop();
  // Returns true on the frame the roulette shows its result.
  bool calc();
  void nextRandomItem();
  void nextDecidedItem();
  void forceItem(ItemId itemId);
  void cancel();

  // The use button stops the roulette after one second.
  bool canStopEarly(s32 timer) const;

  bool isActive() const { return mState != STATE_IDLE; }
  ItemId getDecidedItem() const { return mDecidedItem; }
  bool isForcedByCapacity() const { return mForcedByCapacity; }
  ItemId end(bool* forcedByCapacity) {
    ItemId itemId = getDecidedItem();
    *forcedByCapacity = mForcedByCapacity;
    finish();
    return itemId;
  }
  // Lets the player collect items again.
  void endItem(ItemId itemId) {
    if (mActiveItem == itemId) {
      mActiveItem = ITEM_NONE;
    }
  }

  void clear() {
    mState = STATE_IDLE;
    mTimer = 0;
    mCurrentItem = ITEM_NONE;
    mNextItem = ITEM_NONE;
    mDecidedItem = ITEM_NONE;
    mActiveItem = ITEM_NONE;
    mNotifyNet = false;
    mForcedByCapacity = false;
  }

  ItemPlayer* mPlayer;    // 0x00
  s32 mState;             // 0x04
  s32 mTimer;             // 0x08
  s32 mDuration;          // 0x0c
  f32 mSpeed;             // 0x10
  f32 mProgress;          // 0x14
  ItemId mCurrentItem;    // 0x18
  ItemId mNextItem;       // 0x1c
  ItemId mDecidedItem;    // 0x20
  ItemId mActiveItem;     // 0x24, blocks the roulette while an item such as Bullet Bill runs
  u16 mSetting;           // 0x28
  u8 mPosition;           // 0x2a
  bool mAnyPosition;      // 0x2b
  bool mShort;            // 0x2c
  bool mNotifyNet;        // 0x2d
  bool mForcedByCapacity; // 0x2e
  s32 mPullCount;         // 0x30
};
static_assert(sizeof(ItemRoulette) == 0x34);

class ItemInventory {
public:
  ItemInventory();
  ~ItemInventory() {}
  void reset();
  void init(ItemPlayer* player);
  void releaseDropped();
  void calcDrop();
  void eject();
  void lose();
  void calc();
  void calcGolden();
  void setItem(ItemId itemId, s32 count, bool forcedByCapacity);
  void setItem(ItemId itemId, bool forcedByCapacity);
  void useItem(s32 count);
  void clear();
  void discard(bool arg);
  bool startGolden(s32 time);
  void setGoldenCooldown(s32 time);

  bool hasItem() const { return mItem != ITEM_NONE; }
  // False while the items fly away after a hit.
  bool canUse() const {
    return mItem != ITEM_NONE && mDropTimer == 0;
  }
  bool hasTriple() const {
    return mItem != ITEM_NONE && isTriple(mItem);
  }
  bool hasMultiple() const {
    return mItem != ITEM_NONE && isMultiple(mItem);
  }

  void clearItem() {
    mItem = ITEM_NONE;
    mCount = 0;
    mForcedByCapacity = false;
    mDropTimer = 0;
    mDropped[0] = nullptr;
    mDropped[1] = nullptr;
    mDropped[2] = nullptr;
    mGolden = false;
    mGoldenTimer = 0;
    mGoldenCooldown = 0;
  }

  ItemPlayer* mPlayer;    // 0x00
  ItemId mItem;           // 0x04
  s32 mCount;             // 0x08
  ItemObj* mDropped[3];   // 0x0c
  s32 mDropTimer;         // 0x18
  bool mGolden;           // 0x1c
  s32 mGoldenTimer;       // 0x20
  s32 mGoldenCooldown;    // 0x24
  bool mIsRemote;         // 0x28
  bool mForcedByCapacity; // 0x29
};
static_assert(sizeof(ItemInventory) == 0x2c);

class ItemPlayer : public Kart::KartObjectProxy {
public:
  ItemPlayer();
  ~ItemPlayer() {}
  void init(u8 playerIdx);
  void clear(bool arg);
  s32 getItemCount(ItemObjId objId) const;
  void calc();

  // Item effects. Each lives in the source file of its object.
  static void useGesso(ItemPlayer* player);
  static void usePow(ItemPlayer* player);
  static void useKiller(ItemPlayer* player);
  static void useKinoko(ItemPlayer* player);
  static void useKinokoBig(ItemPlayer* player);
  static void useKinokoPowerful(ItemPlayer* player);
  static void useKumo(ItemPlayer* player);
  static void useStar(ItemPlayer* player);
  static void useThunder(ItemPlayer* player);
  static void useKouraTogezo(ItemPlayer* player);

  // Also counts a roulette that is about to stop on a triple item.
  bool hasTripleItem(bool inventoryOnly);
  void onDrop(ItemObj* obj);
  // The object left the player's hands on another console.
  void onRemoteThrow(ItemObj* obj);
  static s32 getHeldCount(ItemObjId objId);

  void playSound(u32 soundId);
  void stopSound(u32 soundId);
  // The item in the inventory goes behind the kart when the button is held.
  bool canTrail() const;
  void onKillerEnd();
  void vf_8079870c();
  void applyShock();
  void cancelRoulette();
  // Loses the inventory and lets go of the held objects.
  void loseItems(s32 arg);
  void releaseObjs(bool onlyTrail, s32 arg);
  // Uses up one item, wherever the player has it. Returns true if none is left.
  bool useRemoteItem(ItemId itemId);
  void startRoulette(s32 humanBoxType, s32 cpuBoxType, bool isShort);
  void restartRoulette();
  void resetPoint(const EGG::Vector3f& pos);
  bool findNearestPoint(const EGG::Vector3f& pos, u8* idx) const;
  // Like hasTripleItem, but Triple Mushrooms count too.
  bool hasMultipleItem(bool inventoryOnly);
  void calcStick();
  void startUseTimer();
  void stopUseTimer();

  enum Flags {
    FLAG_USE_ROULETTE = 0x1,
    FLAG_USE_INVENTORY = 0x2,
    FLAG_USE_OBJ = 0x4,
    FLAG_STICK_UP = 0x10,
    FLAG_STICK_DOWN = 0x20,
    FLAG_USE = 0x40,
    FLAG_RELEASE = 0x80,
    FLAG_WAIT_RELEASE = 0x100,
    FLAG_CAN_USE = 0x200,
    FLAG_LOCKED = 0x400, // cannon, respawn and so on
    FLAG_HELD = 0x1000,
    FLAG_PRESSED = 0x2000,
    FLAG_RELEASED = 0x4000,
  };
  // Returns true if the player was hit.
  bool applyThunder();
  void activateKinoko();
  void activateStar();
  void activateKinokoBig();
  void activateKiller();

  u16 getFlags() const { return mFlags; }

  u16 mFlags;                 // 0x0c
  unk32 _10;
  unk32 _14;
  u8 mPlayerIdx;              // 0x18
  bool mIsHuman;              // 0x19
  bool mIsRemote;             // 0x1a
  bool mIsBike;               // 0x1b
  Kart::KartObjectProxy* mKart; // 0x1c
  Driver* mDriver;            // 0x20
  EGG::Vector3f mLastPos;     // 0x24
  unk32 _30;
  EGG::Vector3f mPosDelta;    // 0x34
  f32 mSlope;                 // 0x40, smoothed
  ItemPoint mPoint;           // 0x44
  ItemRoulette mRoulette;     // 0x54
  ItemInventory mInventory;   // 0x88
  ItemPlayerObj mObj;         // 0xb4
  s32 mHudSlot;               // 0x234
  bool mUsedKinoko;           // 0x238
  bool _239;
  f32 mStickX;                // 0x23c, smoothed
  s32 mUseTimer;              // 0x240
  bool mIsCleared;            // 0x244

private:
  void onRouletteEnd(ItemId itemId, bool forcedByCapacity);
  void calcInput();
  void calcButtons();
  bool checkUse();
  void calcPoint();
};
static_assert(sizeof(ItemPlayer) == 0x248);

inline bool ItemRoulette::canStopEarly(s32 timer) const {
  return (mPlayer->mFlags & 0x241u) == 0x241 && timer >= 60 && !mShort;
}

} // namespace Item
