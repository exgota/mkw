#pragma once

#include "item/ItemObjThrow.hpp"
#include "item/ItemState.hpp"

namespace Item {

class ItemObjBomb : public ItemObjThrow, public ItemStateMachine<ItemObjBomb> {
public:
  enum State {
    STATE_FLY,
    STATE_GROUND,
    STATE_EXPLODE,
    STATE_COUNT,
  };

  // Same numbers as the animations of the explosion model minus two
  enum Color {
    COLOR_NORMAL,
    COLOR_BLUE,
    COLOR_RED,
  };

  static ItemObj** create(s32 count);
  static void initConstants();
  // Makes the drivers around pos react to the explosion.
  static void alertDrivers(const EGG::Vector3f& pos);

  ItemObjBomb();

  virtual void hide();
  virtual void loadModel();
  virtual void calcModel();
  virtual void calcModelClipped();
  virtual void onSpawn();
  virtual void initLight();
  virtual bool initThrow(ItemPlayerObj* holder);
  virtual s32 onBreak();
  virtual void onRelease();
  virtual void onRemove();
  virtual void vf_30();
  virtual void vf_34();

  void update();
  bool isExploding() const { return mState == STATE_EXPLODE; }
  bool isHarmless() const { return mIsHarmless; }

  static const ItemObjParam sParam;

private:
  // State functions
  void updateFly();
  void updateGround();
  void enterExplode();
  void updateExplode();

  void calcLanding();
  void reset();
  void startFalling();
  void checkPlayer(u32 playerIdx);
  void shortenFuse();
  void limitFuse(s32 fuse) {
    if (mFuse > fuse) {
      mFuse = fuse;
    }
  }
  void fadeFlashIn();
  void fadeFlashOut();
  f32 getMaxScaleFactor() const;
  f32 getScaleFactorStep() const;
  static u32 pack(void* packet, ItemObj* obj, bool send);

  static ItemState<ItemObjBomb> sStates[STATE_COUNT];

  s32 mColor;                     // 0x1c4
  f32 mFlash;                     // 0x1c8, frame of the color animation
  u32 mFuseNode;                  // 0x1cc
  f32 mBounce;                    // 0x1d0, part of the speed that is left after a bounce
  ModelDirector* mExplosionModel; // 0x1d4
  bool mIsHarmless;               // 0x1d8, the end of the explosion
  s32 mFuse;                      // 0x1dc, frames until the explosion
  s32 mFlashTimer;                // 0x1e0
  u8 mClosestPlayer;              // 0x1e4
  f32 mClosestDistance;           // 0x1e8, squared
  s32 mWaitTimer;                 // 0x1ec, while this runs nobody sets off a dropped bomb
};
static_assert(sizeof(ItemObjBomb) == 0x1f0);

} // namespace Item
