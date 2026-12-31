#pragma once

// Class layout adapted from Kinoko (MIT, Copyright (c) 2022-2026 vabold).

#include <rk_types.h>

#include <decomp.h>

#include <kart/KartObjectProxy.hpp>

namespace Field {
struct ColInfo;
}

namespace Kart {

// TODO: implement
class KartHalfPipe;
class KartJump;
class KartScale;

enum PadType {
  PAD_TYPE_NONE        = 0x0,
  PAD_TYPE_BOOST_PANEL = 0x1,
  PAD_TYPE_BOOST_RAMP  = 0x2,
  PAD_TYPE_JUMP_PAD    = 0x4,
};

class KartBurnoutBase : public KartObjectProxy {
public:
  virtual ~KartBurnoutBase();
  virtual void activate() = 0;
  virtual bool isActive() const = 0;
  virtual void deactivate() = 0;
  virtual void onStart() = 0;
  virtual void onStartEffect() = 0;
  virtual void onCalc() = 0;
  virtual void onEnd() = 0;
  virtual bool calcEnd(u32 duration);

  void start();
  void startNoEffect();
  void calc(u32 duration);
  void end();
  bool stepTimer(u32 duration);

protected:
  u32 mTimer;
};
static_assert(sizeof(KartBurnoutBase) == 0x14);

class KartBurnout : public KartBurnoutBase {
public:
  virtual ~KartBurnout();
  virtual void activate();
  virtual bool isActive() const;
  virtual void deactivate();
  virtual void onStart();
  virtual void onStartEffect();
  virtual void onCalc();
  virtual void onEnd();

private:
  u16 mPhase;
  f32 mAmplitude;
  f32 mYaw;
};
static_assert(sizeof(KartBurnout) == 0x20);

class KartBoost {
public:
  KartBoost();
  virtual ~KartBoost();

  void init();
  bool activate(s32 type, s16 frames);
  void resetActive();
  bool calc(bool* ended);

  f32 _1c_val() const { return _1c; }

private:
  s16 mTimers[6];
  u16 mActiveFlags;
  f32 mMultiplier;
  f32 mAcceleration;
  f32 _1c;
  f32 mSpeedLimit;
};
static_assert(sizeof(KartBoost) == 0x24);

class KartReject : public KartObjectProxy {
public:
  virtual ~KartReject();

  void reset();
  void calc();

private:
  f32 mRejectSign;
  u32 _14;
};
static_assert(sizeof(KartReject) == 0x18);

struct JumpPadProperties {
  f32 minSpeed;
  f32 maxSpeed;
  f32 velY;
};

struct DriftingParameters {
  f32 hopVelY;
  f32 boostRotFactor;
  f32 _08;
  f32 _0c;
};

class KartMove : public KartObjectProxy {
public:
  enum DrivingDirection {
    DRIVING_DIRECTION_IDLE = 2,
  };

  virtual ~KartMove();
  // signatures not final
  virtual void createComponents(const KartSettings* settings);
  virtual void setTurnParams();
  virtual void init(bool preserveScale, bool preserveFloorCount);
  virtual void activateStar();
  virtual void activateMega();
  virtual void activateGesso(bool isUser);
  virtual void clear();
  virtual void initOob();
  virtual void vf2c();
  virtual void onWallCollision();
  virtual void onPreDrift();
  virtual f32 getLeanRot();
  virtual bool canWheelie();
  virtual void calcTurn();
  virtual void calcVehicleSpeed();
  virtual void calcAirtimeTop(const EGG::Vector3f& top);
  virtual void calcVehicleRotation(f32 turn);
  virtual f32 getWheelieSoftSpeedLimitBonus();
  virtual void calcWheelie();
  virtual void vf58();
  virtual bool canHop();
  virtual void startHop();
  virtual void calcMtCharge();
  virtual void vf68();

  void calcRejectRoad();
  void calcHop();
  void triggerRespawn();
  f32 calcWallCollisionSpeedFactor(f32& wallColSeverity);
  f32 calcVehicleAcceleration();
  void setBulletHardSpeedLimit();
  void setRegularHardSpeedLimit();
  void clearDrift();
  void activateManualDrift();
  bool calcPreDrift();
  void resetDriftManual();
  bool canStartDrift();
  void resetDriftAndDecayAngle();
  void calcMtChargeBonus(f32 threshold, s16& charge, s16 inward, s16 outward);
  s16 getMaxMtCharge();
  s16 getMaxSmtCharge();
  s32 getAppliedHopStickX();
  bool isMidHop();
  void tryStartBoostRamp();
  void tryStartRespawnBoost();
  bool activateShrink();
  bool applyShrink(s16 timer, bool playSnd, bool arg);
  void clearShock(bool resetSpeed);
  void activateCrush(u16 timer);
  void calcCrushed();
  void endCrush();
  void endMega(bool resetScale);
  void calcScale();
  void setScale(const EGG::Vector3f scale);
  void empty(s32 arg);
  void setOffroadInvincibility(s16 timer);
  void calcOffroadInvincibility();
  void tryEndJumpPad();
  void calcBoost();
  bool calcRampBoost();
  void clearBoostState();
  void clearJumpPad();
  void clearRampBoost();
  void calcZipperBoost();
  void clearZipperBoost();
  void clearSsmt();
  void clearOffroadInvincibility();
  void clearBoost();
  bool calcZipperCollision(f32 radius, f32 scale, EGG::Vector3f& pos, EGG::Vector3f& upLocal,
                           const EGG::Vector3f& prevPos, Field::ColInfo* colInfo, u32* maskOut,
                           u32 flags);
  void enterCannon();
  void exitCannon();
  void calcRotCannon(const EGG::Vector3f& forward, f32 rate);
  void applyForce(f32 force, const EGG::Vector3f& hitDir, bool stop);
  bool activateBoostType0(s16 frames);
  void applyStartBoostImpl(s16 frames);
  void setColInvisibility(bool force);
  void clearColInvisibility();
  void setFlag66(s32 arg);
  void tailUpdateOffroad();
  void calcWallImpact(const EGG::Vector3f& wallNrm);
  void calcTurnSpeedDecay();
  void cancelDrift(bool keepMt);
  void clearMtCharge();
  void calcInkTimer();
  void applyShock1();
  void applyShock2();
  void setStoppedFlags(bool stopped);
  void startBlinkInvincibility(s16 timer);
  void endBlinkInvincibility();
  void activateTc();
  void deactivateTc();
  void clearFlag92();
  void clearFlag64And65();
  void calcFlag52Timer();
  void clearFlag52();
  void clearFlag92WithEffect();
  void empty737D0();
  void tail74388A();
  void tail74388B();
  void resetInitialPhysics(const EGG::Vector3f& pos, const EGG::Vector3f& rot);
  void callAccessor60_8B890();
  void tryCancelBullet();
  void clearRejectRoadFlags();

  f32 speedMult() const { return mSpeedMult; }
  f32 baseSpeed() const { return mBaseSpeed; }
  f32 speed() const { return mSpeed; }
  void setSpeed(f32 speed) { mSpeed = speed; }
  void setAutoAcceleration(f32 acceleration) {
    mAutoAcceleration = acceleration;
    if (-1.0f > mAutoAcceleration) {
      mAutoAcceleration = -1.0f;
    } else if (1.0f < mAutoAcceleration) {
      mAutoAcceleration = 1.0f;
    }
  }
  f32 hardSpeedLimit() const { return mHardSpeedLimit; }
  const EGG::Vector3f& dir() const { return mDir; }
  EGG::Vector3f& dirMut() { return mDir; }
  const EGG::Vector3f& intVelDir() const { return mIntVelDir; }
  const EGG::Vector3f& lastDir() const { return mLastDir; }
  EGG::Vector3f& up() { return mUp; }
  EGG::Vector3f& smoothedUp() { return mSmoothedUp; }
  EGG::Vector3f& intVelDir() { return mIntVelDir; }
  void setKclWheelSpeedFactor(f32 f) { mKclWheelSpeedFactor = f; }
  void setKclWheelRotFactor(f32 f) { mKclWheelRotFactor = f; }
  void setFloorCollisionCount(u16 c) { mFloorCollisionCount = c; }
  f32 hopPosY() const { return mHopPosY; }
  KartJump* jumpMut() { return mJump; }
  KartHalfPipe* halfPipeMut() { return mHalfPipe; }
  const EGG::Vector3f& smoothedForward() const { return mSmoothedForward; }
  f32 speedRatioCapped() const { return mSpeedRatioCapped; }
  f32 speedRatio() const { return mSpeedRatio; }
  s32 hopStickX() const { return mHopStickX; }
  s16 driftState() const { return mDriftState; }
  s16 mtCharge() const { return mMtCharge; }
  s16 smtCharge() const { return mSmtCharge; }
  const EGG::Vector3f& scale() const { return mScale; }
  s16 someTimer() const { return _someTimer; }
  f32 totalScale() const { return mTotalScale; }
  f32 hitboxScale() const { return mHitboxScale; }
  s16 respawnTimer() const { return mRespawnTimer; }
  DrivingDirection drivingDirection() const { return mDrivingDirection; }
  s16 backwardsAllowCounter() const { return mBackwardsAllowCounter; }
  void setPadType(u32 padType) { mPadType |= padType; }
  u16 flags() const { return mFlags; }
  const KartJump* kartJump() { return mJump; }
  const KartHalfPipe* kartHalfPipe() { return mHalfPipe; }

protected:
  f32 mSpeedMult;                 // 0x010
  f32 mBaseSpeed;                 // 0x014
  f32 mSoftSpeedLimit;            // 0x018
  f32 _01c;                       // 0x01c
  f32 mSpeed;                     // 0x020
  f32 mLastSpeed;                 // 0x024
  f32 _028;                       // 0x028
  f32 mHardSpeedLimit;            // 0x02c
  f32 mAcceleration;              // 0x030
  f32 mSpeedDragMultiplier;       // 0x034
  EGG::Vector3f mSmoothedUp;      // 0x038
  EGG::Vector3f mUp;              // 0x044
  EGG::Vector3f mLandingDir;      // 0x050
  EGG::Vector3f mDir;             // 0x05c
  EGG::Vector3f mLastDir;         // 0x068
  EGG::Vector3f mIntVelDir;       // 0x074
  EGG::Vector3f mSmoothedForward; // 0x080
  EGG::Vector3f mDirDiff;         // 0x08c
  bool mHasLandingDir;            // 0x098
  f32 mOutsideDriftAngle;         // 0x09c
  f32 mLandingAngle;              // 0x0a0
  EGG::Vector3f mOutsideDriftLastDir; // 0x0a4
  f32 mSpeedRatioCapped;          // 0x0b0
  f32 mSpeedRatio;                // 0x0b4
  f32 mKclSpeedFactor;            // 0x0b8
  f32 mKclRotFactor;              // 0x0bc
  f32 mKclWheelSpeedFactor;       // 0x0c0
  f32 mKclWheelRotFactor;         // 0x0c4
  u16 mFloorCollisionCount;       // 0x0c8
  s32 mHopStickX;                 // 0x0cc
  s32 mHopFrame;                  // 0x0d0
  EGG::Vector3f mHopUp;           // 0x0d4
  EGG::Vector3f mHopDir;          // 0x0e0
  u32 _0ec;                       // 0x0ec
  f32 _0f0;                       // 0x0f0
  u8 _0f4[0x0fc - 0x0f4];         // 0x0f4
  s16 mDriftState;                // 0x0fc
  s16 mMtCharge;                  // 0x0fe
  s16 mSmtCharge;                 // 0x100
  s16 _102;                       // 0x102
  f32 mOutsideDriftBonus;         // 0x104
  KartBoost mBoost;               // 0x108
  s16 mZipperBoostTimer;          // 0x12c
  s16 mZipperBoostDuration;       // 0x12e
  KartReject mReject;             // 0x130
  s16 mOffroadInvincibilityTimer; // 0x148
  s16 _14a;                       // 0x14a
  s16 mSsmtCharge;                // 0x14c
  s16 mSsmtLeewayTimer;           // 0x14e
  s16 mSsmtDisableAccelTimer;     // 0x150
  f32 mRealTurn;                  // 0x154
  f32 mWeightedTurn;              // 0x158
  f32 _15c;                       // 0x15c
  f32 _160;                       // 0x160
  EGG::Vector3f mScale;           // 0x164
  f32 mTotalScale;                // 0x170
  f32 mHitboxScale;               // 0x174
  f32 mShockSpeedMultiplier;      // 0x178
  f32 _17c;                       // 0x17c
  f32 _180;                       // 0x180
  f32 mInvScale;                  // 0x184
  s16 _188;                       // 0x188
  s16 mInkTimer;                  // 0x18a
  s16 mShockTimer;                // 0x18c
  s16 _18e;                       // 0x18e
  s16 _190;                       // 0x190
  s16 mCrushTimer;                // 0x192
  s16 mMegaTimer;                 // 0x194
  bool mMegaEndScale;             // 0x196
  u8 _197[0x1a8 - 0x197];         // 0x197
  s16 mInvincibilityTimer;        // 0x1a8
  u8 _1aa[0x1b0 - 0x1aa];         // 0x1aa
  f32 mJumpPadBoostMultiplier;    // 0x1b0
  u8 _1b4[0x1c0 - 0x1b4];         // 0x1b4
  const JumpPadProperties* mJumpPadProperties; // 0x1c0
  s16 mRampBoostTimer;            // 0x1c4
  f32 mAutoDriftAngle;            // 0x1c8
  s16 mAutoDriftStartFrameCounter; // 0x1cc
  u8 _1ce[0x1e0 - 0x1ce];         // 0x1ce
  f32 mCannonLength;              // 0x1e0
  f32 _1e4;                       // 0x1e4
  EGG::Vector3f mCannonEntryPos;  // 0x1e8
  EGG::Vector3f mCannonDir;       // 0x1f4
  EGG::Vector3f mCannonOrthog;    // 0x200
  EGG::Vector3f mCannonProgress;  // 0x20c
  u8 _218[0x228 - 0x218];         // 0x218
  f32 mHopVelY;                   // 0x228
  f32 mHopPosY;                   // 0x22c
  f32 mHopGravity;                // 0x230
  s16 mTimeInRespawn;             // 0x234
  s16 _236;                       // 0x236
  s16 _someTimer;                 // 0x238
  s16 mRespawnTimer;              // 0x23a
  s16 _23c;                       // 0x23c
  u16 _23e;                       // 0x23e
  f32 _240;                       // 0x240
  s16 mBumpTimer;                 // 0x244
  s16 _246;                       // 0x246
  DrivingDirection mDrivingDirection; // 0x248
  s16 mBackwardsAllowCounter;     // 0x24c
  u8 _24e[0x250 - 0x24e];         // 0x24e
  u32 mPadType;                   // 0x250
  u16 mFlags;                     // 0x254
  u8 _256[0x258 - 0x256];         // 0x256
  KartJump* mJump;                // 0x258
  KartHalfPipe* mHalfPipe;        // 0x25c
  KartScale* mKartScale;          // 0x260
  KartBurnout mBurnout;           // 0x264
  const DriftingParameters* mDriftingParams; // 0x284
  f32 _288;                       // 0x288
  f32 mAutoAcceleration;          // 0x28c, from -1 to 1
  s16 _290;                       // 0x290
};
static_assert(sizeof(KartMove) == 0x294);

class KartMoveBike : public KartMove {
public:
  virtual ~KartMoveBike();
  virtual void createComponents(const KartSettings* settings);
  virtual void setTurnParams();
  virtual void init(bool preserveScale, bool preserveFloorCount);
  virtual void clear();
  virtual void initOob();
  virtual void vf2c();
  virtual void onWallCollision();
  virtual void onPreDrift();
  virtual f32 getLeanRot();
  virtual bool canWheelie();
  virtual void calcVehicleRotation(f32 turn);
  virtual f32 getWheelieSoftSpeedLimitBonus();
  virtual void calcWheelie();
  virtual void calcMtCharge();
  virtual void vf68();
  virtual void startWheelie();
  virtual void cancelWheelie();
  virtual void calcWheelieInput();

  f32 wheelieRotFactor();

protected:
  f32 mLeanRot;               // 0x294
  f32 mLeanRotCap;            // 0x298
  f32 mLeanRotInc;            // 0x29c
  f32 mWheelieRot;            // 0x2a0
  f32 mMaxWheelieRot;         // 0x2a4
  u32 mWheelieFrames;         // 0x2a8
  bool mWheelieActive;        // 0x2ac
  u32 _2b0;                   // 0x2b0
  s16 _2b4;                   // 0x2b4
  s16 mWheelieCooldown;       // 0x2b6
  f32 mWheelieRotDec;         // 0x2b8
  s16 mAutoHardStickXFrames;  // 0x2bc
  const void* mTurningParams; // 0x2c0
};
static_assert(sizeof(KartMoveBike) == 0x2c4);

class KartMoveRealLocal : public KartMove {
public:
  virtual ~KartMoveRealLocal();
  virtual void startHop();
};

class KartMoveBikeRealLocal : public KartMoveBike {
public:
  virtual ~KartMoveBikeRealLocal();
  virtual void startHop();
  virtual void startWheelie();
  virtual void cancelWheelie();
};

class KartMoveRemote : public KartMove {
public:
  virtual ~KartMoveRemote();
  virtual bool canHop();
};

class KartMoveBikeRemote : public KartMoveBike {
public:
  virtual ~KartMoveBikeRemote();
  virtual bool canHop();
  virtual void calcWheelieInput();
};

} // namespace Kart
