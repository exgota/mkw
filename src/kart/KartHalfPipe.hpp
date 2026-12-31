// Portions adapted from Kinoko (https://github.com/vabold/Kinoko), MIT License.

#pragma once

#include <rk_types.h>
#include <decomp.h>

#include <egg/math/eggQuat.hpp>
#include <egg/math/eggVector.hpp>
#include <kart/KartObjectProxy.hpp>

namespace Kart {

class KartHalfPipe : public KartObjectProxy {
public:
  enum StuntType {
    STUNT_NONE = -1,
    STUNT_BACKFLIP = 0,
    STUNT_FRONTFLIP = 1,
    STUNT_SIDE360 = 2,
    STUNT_BACKSIDE = 3,
    STUNT_FRONTSIDE = 4,
    STUNT_SIDE720 = 5,
  };

  struct StuntProperties {
    f32 initRotSpeed;
    f32 minRotSpeed;
    f32 minDecayRate;
    f32 decayRateDelta;
    f32 angleDecayThreshold;
    f32 targetRot;
  };

  struct StuntManager {
    f32 angle;
    f32 rotSpeed;
    f32 decayRate;
    f32 decayRateDelta;
    f32 targetRot;
    const StuntProperties* properties;

    void init(const StuntProperties* prop);
    bool calcAngle();
  };
  static_assert(sizeof(StuntManager) == 0x18);

  static f32 getTerminalVelocity();

  KartHalfPipe();
  virtual ~KartHalfPipe();

  void reset();
  void sendNetTrick();
  void calcRemoteTrick();
  void playTrickFailSfx();
  void calc();
  void calcTrick();
  void activateTrick(s32 duration, s8 trick);
  void calcTrickRot();
  void calcCollision(bool notAirborne);
  void end(bool boost);

  f32 launchPitch() const { return mLaunchPitch; }
  f32 launchAngle() const { return mLaunchAngle; }
  f32 launchSpeedY() const { return mLaunchSpeedY; }
  const EGG::Vector3f& launchDir() const { return mLaunchDir; }
  const EGG::Vector3f& launchBodyUp() const { return mLaunchBodyUp; }
  const EGG::Vector3f& launchBodyUp2() const { return mLaunchBodyUp2; }
  f32 nextSign() const { return mNextSign; }
  f32 curAngleFromDown() const { return mCurAngleFromDown; }

private:
  bool mTouchingZipper;         // 0x10
  s16 mLandingBoostDelayTimer;  // 0x12
  f32 mLaunchPitch;             // 0x14
  f32 mLaunchAngle;             // 0x18
  f32 mLaunchSpeedY;            // 0x1C
  EGG::Vector3f mLaunchDir;     // 0x20
  EGG::Vector3f mLaunchBodyUp;  // 0x2C
  EGG::Vector3f mLaunchBodyUp2; // 0x38
  f32 mNextSign;                // 0x44
  f32 mCurAngleFromDown;        // 0x48
  s32 mAttemptedTrickTimer;     // 0x4C
  s32 mInitialTrickTimer;       // 0x50
  EGG::Quatf mLaunchRot;        // 0x54
  EGG::Vector3f mPrevPos;       // 0x64
  s32 mStunt;                   // 0x70
  f32 mRotSign;                 // 0x74
  s16 mLeniencyTimer;           // 0x78
  u8 mTrick;                    // 0x7A
  EGG::Quatf mStuntRot;         // 0x7C
  StuntManager* mStuntManager;  // 0x8C
};
static_assert(sizeof(KartHalfPipe) == 0x90);

} // namespace Kart
