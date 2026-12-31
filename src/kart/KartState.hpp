#pragma once

#include <rk_types.h>

#include <decomp.h>

#include <kart/KartObjectProxy.hpp>
#include <system/RKBitField.hpp>
#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>

namespace Kart {

enum KartFlags {
  KART_FLAG_ACCELERATE = 0,
  KART_FLAG_BRAKE = 1,
  KART_FLAG_DRIFT_INPUT = 2,
  KART_FLAG_HOPPING = 3, // DriftManual
  KART_FLAG_BEFORE_RESPAWN = 4,
  KART_FLAG_WALL3_COLLISION = 5,
  KART_FLAG_WALL_COLLISION = 6,
  KART_FLAG_HOP_START = 7,
  KART_FLAG_GROUND_START = 9,
  KART_FLAG_AIRTIME_OVER_20 = 12,
  KART_FLAG_STICK_LEFT = 13,
  KART_FLAG_ALL_WHEELS_COLLISION = 15,
  KART_FLAG_STICKY_ROAD = 16,
  KART_FLAG_TOUCHING_GROUND = 18,
  KART_FLAG_AUTO_DRIFT = 19, // Hop
  KART_FLAG_BOOST = 20,
  KART_FLAG_DISABLE_ACCEL = 22,
  KART_FLAG_AIR_START = 23,
  KART_FLAG_STICK_RIGHT = 24,
  KART_FLAG_LARGE_FLIP_HIT = 25,
  KART_FLAG_MUSHROOM_BOOST = 26,
  KART_FLAG_SLIPDRIFT_BUFFERED = 27,
  KART_FLAG_IN_BULLET = 28, // DriftAuto
  KART_FLAG_WHEELIE = 29,
  KART_FLAG_JUMPPAD = 30,
  KART_FLAG_RAMP_BOOST = 31,
  KART_FLAG_HIT_ITEM_OR_OBJ = 32,
  KART_FLAG_TRIGGER_RESPAWN = 33,
  KART_FLAG_CANNON_START = 35,
  KART_FLAG_IN_CANNON = 36,
  KART_FLAG_TRICK_START = 37,
  KART_FLAG_IN_A_TRICK = 38,
  KART_FLAG_BOOST_OFFROAD_INVINCIBILITY = 39,
  KART_FLAG_HALFPIPE_RAMP = 41,
  KART_FLAG_OVER_ZIPPER = 42,
  KART_FLAG_ZIPPER_INVISIBLE_WALL = 44,
  KART_FLAG_ZIPPER_BOOST = 45,
  KART_FLAG_ZIPPER_STICK = 46,
  KART_FLAG_ZIPPER_TRICK = 47,
  KART_FLAG_BURNOUT = 50,
  KART_FLAG_AT_SUSP_LIMIT = 51,
  KART_FLAG_STH_52 = 52,
  KART_FLAG_TRICK_ROT = 54,
  /// Used for bouncy mushrooms
  KART_FLAG_JUMPPAD_VELY_INCREASE = 55,
  KART_FLAG_RESPAWN_START = 58,
  KART_FLAG_REJECT_ROAD = 59,
  KART_FLAG_REJECT_ROAD_TRIGGER = 60,
  KART_FLAG_DRIFTING_ON_GROUND = 61,
  KART_FLAG_TRICKABLE = 62,
  KART_FLAG_THUNDER_CLOUD = 63,
  KART_FLAG_STH_64 = 64,
  KART_FLAG_STH_65 = 65,
  KART_FLAG_STH_66 = 66,
  KART_FLAG_HALFPIPE_RAMP_LOCAL = 0x43,
  KART_FLAG_WHEELIE_ROT = 0x44,
  KART_FLAG_SKIP_WHEEL_CALC = 0x45,
  KART_FLAG_JUMPPAD_MUSHROOM_TRIGGER = 0x46,
  KART_FLAG_SHOCKED = 0x47,
  KART_FLAG_MOVING_WATER_STICKY_ROAD = 0x49,
  KART_FLAG_MOVING_WATER_MOMENTUM = 0x4a,
  KART_FLAG_NO_SPARK_INVISIBLE_WALL = 0x4b,
  KART_FLAG_COLLIDING_OFFROAD = 0x4c,
  KART_FLAG_MEGA = 0x4f,
  KART_FLAG_CRUSHED = 0x50,
  KART_FLAG_CRUSHED_2 = 0x51,
  KART_FLAG_VANISH_WAIT = 0x52,
  KART_FLAG_VANISH = 0x53,
  KART_FLAG_JUMPPAD_FIXED_SPEED = 0x54,
  KART_FLAG_MOVING_WATER_DECAY_SPEED = 0x55,
  KART_FLAG_DISABLE_Y_SUS_FORCE = 0x56,
  KART_FLAG_HALFPIPE_MIDAIR = 0x57,
  KART_FLAG_COL_INVISIBILITY = 0x59,
  KART_FLAG_STH_90 = 0x5a,
  KART_FLAG_IN_A_BULLET = 0x5b,
  KART_FLAG_STH_92 = 0x5c,
  KART_FLAG_STH_93 = 0x5d,
  KART_FLAG_STH_61 = 0x61,
  KART_FLAG_STH_WALL_COL = 0x63,
  KART_FLAG_SOFT_WALL_UNLOCK_ROT = 0x64,
  KART_FLAG_HWG = 0x65,
  KART_FLAG_AFTER_CANNON = 0x66,
  KART_FLAG_ACTION_MID_ZIPPER = 0x67,
  KART_FLAG_MOVING_WATER_VERTICAL = 0x69,
  KART_FLAG_STH_KILLER = 0x6a,
  KART_FLAG_CPU = 0x80,
  KART_FLAG_LOCAL = 0x81,
  KART_FLAG_ONLINE_LOCAL = 0x82,
  KART_FLAG_ONLINE_REMOTE = 0x83,
  KART_FLAG_AUTOMATIC_DRIFT = 0x84,
  KART_FLAG_AUTO_DRIFT_MODE = 0x85,
  KART_FLAG_GHOST = 0x86,
  KART_FLAG_SET_SPEED_ZERO = 0x89,
  KART_FLAG_VANISH_RESET = 0x8a,
  KART_FLAG_DEMO_LOSS = 0x8b,
  KART_FLAG_HAS_STOPPED = 0x8c,
  KART_FLAG_VANISH_TRIGGERED = 0x8e,
  KART_FLAG_REQUEST_VANISH = 0x93,
  KART_FLAG_REQUEST_RESET = 0x94
};

class KartState {
public:
  KartState(KartSettings* settings);
  virtual ~KartState();
  void init();
  void reset();
  void resetOob();
  void updateWipe();
  void startWipe(int wipeState);
  void resetCollisionFlags();
  void calc();
  void calcInput();
  void updateCollisions();
  void empty();
  void resetGroundFlags();
  void calcStartBoost();
  void calcHandleStartBoost();
  void handleStartBoost(s32 idx);
  void applyStartBoost(s32 idx);
  void setCollisionFlag();
  void clearCollisionFlag();

  bool on(size_t n) const {
    return mFlags.on(n);
  }
  void set(size_t n) { mFlags.set(n); }
  void reset(size_t n) { mFlags.reset(n); }
  u32& field(size_t n) { return mFlags.field(n); }
  u32 field(size_t n) const { return mFlags.field(n); }

  void setCannonPointId(s32 id) { mCannonPointId = id; }
  void setBoostRampType(s32 type) { mBoostRampType = type; }
  void setJumpPadType(s32 type) { mJumpPadType = type; }
  void setHalfpipeInvisibilityTimer(s32 timer) { mHalfpipeInvisibilityTimer = timer; }
  void setStartBoostIdx(s32 idx) { mStartBoostIdx = idx; }
  void set_a6(s16 val) { _a6 = val; }
  f32 stickX() const { return mStick.x; }
  s32 cannonPointId() const { return mCannonPointId; }
  u32 airtime() const { return mAirtime; }
  s32 boostRampType() const { return mBoostRampType; }
  const EGG::Vector3f& softWallNrm() const { return _34; }

private:
  RKBitField<160> mFlags;
  KartObjectProxy* mProxy;
  u32 mAirtime;
  u8 _20[0x24 - 0x20];
  f32 _24;
  EGG::Vector3f mTop;
  EGG::Vector3f _34;
  EGG::Vector3f _40;
  EGG::Vector3f _4c;
  u32 _58;
  u32 _5c;
  u8 _60[0x6c - 0x60];
  u32 mHwgTimer;
  u32 _70;
  s32 mBoostRampType;
  s32 mJumpPadType;
  f32 _7c;
  u32 mCannonPointId;
  u16 _84;
  s16 mHalfpipeInvisibilityTimer;
  EGG::Vector2f mStick;
  int mWipeState;
  s16 mWipeFrame;
  u8 _96[2];
  f32 _98;
  f32 mStartBoostCharge;
  s32 mStartBoostIdx;
  s16 _a4;
  s16 _a6;
  EGG::Vector3f _a8;
  u8 _b4[0xc0 - 0xb4];
};
static_assert(sizeof(KartState) == 0xc0);

} // namespace Kart
