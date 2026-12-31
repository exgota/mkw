// Thwomps (dossun).
// Behaviour and member names adapted from Kinoko (MIT), source/game/field/obj/ObjectDossun.hh
#pragma once

#include "geo/ObjectCollidable.hpp"
#include "geo/course/EggEffect.hpp"
#include "model/AnmDirector.hpp"

/// What all Thwomps share: they jump up a little, fall, stay on the ground and rise again.
class ObjDossunBase : public ObjectCollidable {
public:
  ObjDossunBase(const System::MapdataGeoObj& gobj, const char* debugName);
  virtual ~ObjDossunBase();

  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual s32 getShadowListIdx() { return 1; }
  virtual s32 vfec() { return 2; } // 0xec
  virtual void loadAnimations() {
    const char* names[] = {"dossun", "wake_up"};
    AnmType types[] = {ANM_TYPE_TEX_PAT, ANM_TYPE_CHR};
    u8 blends[2] = {false, false};
    linkAnimations(names, types, 2, blends);
  }

  /// Looks angry while it falls, and friendly again when it rises.
  void playAnger() { mModel->getAnmDirector()->play(0, 0.0f, 1.0f); }

  void moveToRail() {
    setPosition(mRail->getCurPos());
    setPositionY(getPositionY());
  }

  virtual void onStart();
  virtual void updateCollision();
  virtual KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                   ObjectReaction objectReaction, EGG::Vector3f& push);
  virtual ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                                       EGG::Vector3f& itemSpeed);
  virtual void vff0(); // 0xf0, sets the timers to their start values
  virtual void vff4() __attribute__((never_inline)); // 0xf4, updates the stomp
  virtual void vff8();  // 0xf8, updates PHASE_HIT
  virtual void vffc();  // 0xfc, updates the spin
  virtual void vf100(); // 0x100, ends the stomp
  virtual void vf104(); // 0x104, starts PHASE_GROUND
  virtual void vf108(); // 0x108, starts to spin because a star or a similar item hit it

  void updateJump();
  void updateFall();
  void updateGround();
  void updateRise();
  void checkGround();
  void startEffect();
  void startStomp();
  void startJump();
  void startFall();
  void startRise();

  enum Phase { PHASE_STILL, PHASE_JUMP, PHASE_FALL, PHASE_GROUND, PHASE_RISE, PHASE_HIT };

  s32 mState;              // 0xb0
  s32 mPhase;              // 0xb4
  s32 mGroundDuration;     // 0xb8
  s32 mJumpTime;           // 0xbc
  s32 mWaitTime;           // 0xc0
  s32 mGroundTime;         // 0xc4
  s32 mShakePhase;         // 0xc8, degrees
  EGG::Vector3f mVelocity; // 0xcc
  f32 mInitialHeight;      // 0xd8
  s32 _dc;                 // 0xdc
  f32 mGroundHeight;       // 0xe0
  s32 mFallDuration;       // 0xe4
  s32 mRiseDuration;       // 0xe8
  s32 mStompDuration;      // 0xec
  s32 mStompTime;          // 0xf0, until the stomp ends
  f32 mInitialYaw;         // 0xf4
  f32 mSpinSpeed;          // 0xf8, degrees per frame
  f32 mYaw;                // 0xfc, when it does not spin
  bool mIsSpinning;        // 0x100
  bool mCanStopSpinning;   // 0x101
  EGG::Effect* mEffect;    // 0x104
  s32 mHitTableId;         // 0x108
  s32 mShakeDuration;      // 0x10c, how long it trembles before it falls
  bool mCanRumble;         // 0x110, once per hit
  EGG::Vector3f mForward;  // 0x114
  bool _120;               // 0x120
  bool mIsOnGround;        // 0x121, only in the frame when it lands
};
static_assert(sizeof(ObjDossunBase) == 0x124);

/// A Thwomp that falls straight down
class ObjDossunNormal : public ObjDossunBase {
public:
  explicit ObjDossunNormal(const System::MapdataGeoObj& gobj);
  ObjDossunNormal(const System::MapdataGeoObj& gobj, const char* debugName) : ObjDossunBase(gobj, debugName) {}

  virtual void onStart();
  virtual void update();
  virtual ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                                       EGG::Vector3f& itemSpeed);
  virtual void vff8();
  virtual void vffc();
  virtual void vf100();
  virtual void vf108();
  virtual void vf10c(); // 0x10c, starts the stomp

  void updateWait();

  enum State { STATE_WAIT, STATE_STOMP };

  s32 mSpinTime; // 0x124, until it may stop to spin
};
static_assert(sizeof(ObjDossunNormal) == 0x128);
