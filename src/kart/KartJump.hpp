// Portions adapted from Kinoko (https://github.com/vabold/Kinoko), MIT License.

#pragma once

#include <rk_types.h>
#include <decomp.h>

#include <egg/math/eggQuat.hpp>
#include <egg/math/eggVector.hpp>
#include <kart/KartObjectProxy.hpp>

namespace Kart {

class KartMoveBike;

enum TrickVariant {
  TRICK_VARIANT_STUNT = 0,
  TRICK_VARIANT_SINGLE_FLIP = 1,
  TRICK_VARIANT_DOUBLE_FLIP = 2,
};

enum TrickType {
  TRICK_TYPE_STUNT_BASIC = 0,
  TRICK_TYPE_BIKE_FLIP_NOSE = 1,
  TRICK_TYPE_BIKE_FLIP_TAIL = 2,
  TRICK_TYPE_FLIP_Y_LEFT = 3,
  TRICK_TYPE_FLIP_Y_RIGHT = 4,
  TRICK_TYPE_KART_FLIP_Z = 5,
  TRICK_TYPE_BIKE_SIDE_STUNT = 6,
};

class KartJump : public KartObjectProxy {
public:
  struct TrickProperties {
    f32 initRotSpeed;
    f32 minRotSpeed;
    f32 minDecayRate;
    f32 initDecayRateDelta;
  };

  struct AngleProperties {
    f32 maxAngle;
    f32 rotAngle;
  };

  KartJump();
  virtual ~KartJump();
  virtual void start(const EGG::Vector3f& left);
  virtual void init(s32 variant);
  virtual void calcRot();

  void reset();
  void calcInput();
  void calcTrickFailSfx();
  bool isValidTrick(s32 trick);
  void setTrickStart();
  void tryStart(const EGG::Vector3f& left);
  void sendNetTrick();
  void tryStartRemote(const EGG::Vector3f& left);
  s32 getTrickVariant();
  void setAngle(const EGG::Vector3f& left, s32 variant);
  void calc();
  void setupProperties();
  void calcAngle();
  void applyRot();
  void end();

protected:
  s32 mType;                          // 0x10
  s32 mVariant;                       // 0x14
  s8 mNextTrick;                      // 0x18
  s16 mLeniencyTimer;                 // 0x1A
  f32 mRotSign;                       // 0x1C
  const TrickProperties* mProperties; // 0x20
  f32 mAngle;                         // 0x24
  f32 mRotSpeed;                      // 0x28
  f32 mDecayRate;                     // 0x2C
  f32 mDecayRateDelta;                // 0x30
  f32 mTargetAngle;                   // 0x34
  s16 mTrickDelay;                    // 0x38
  bool mBoostRampTrick;               // 0x3A
  EGG::Quatf mRot;                    // 0x3C
};
static_assert(sizeof(KartJump) == 0x4C);

class KartJumpBike : public KartJump {
public:
  inline KartJumpBike(KartMoveBike* move) : mMove(move) {}
  virtual ~KartJumpBike();
  virtual void start(const EGG::Vector3f& left);
  virtual void init(s32 variant);
  virtual void calcRot();
  virtual bool isValidTrick(s32 trick);

private:
  KartMoveBike* mMove; // 0x4C
};
static_assert(sizeof(KartJumpBike) == 0x50);

} // namespace Kart
