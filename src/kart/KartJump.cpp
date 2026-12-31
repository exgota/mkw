// Portions adapted from Kinoko (https://github.com/vabold/Kinoko), MIT License.

#include "KartJump.hpp"

#include <egg/math/eggMath.hpp>
#include <egg/math/eggMatrix.hpp>
#include <kart/KartCollide.hpp>
#include <kart/KartInput.hpp>
#include <kart/KartModel.hpp>
#include <kart/KartMove.hpp>
#include <kart/KartParam.hpp>
#include <kart/KartPhysics.hpp>
#include <kart/KartSettings.hpp>
#include <kart/KartState.hpp>
#include <nw4r/math/mathTriangular.hpp>
#include <rvl/mtx/mtx.h>

extern EGG::Vector3f RKSystem_ey;

namespace Kart {

struct KartNetEventState {
  u8 _00[0x18];
  u32 currEvents; // 0x18
  u32 prevEvents; // 0x1c
};

class KartNetSender {
public:
  inline void setTrickVariant(s8 v) { trickVariant = v; }
  inline void setTrickType(s8 v) { trickType = v; }

  u8 _00[0x54];
  s8 trickVariant; // 0x54
  s8 trickType;    // 0x55
};

class KartNetReceiver {
public:
  u8 _00[0x9e];
  u8 trickType;    // 0x9e
  u8 trickVariant; // 0x9f
};

class KartMoveDirAccess : public KartMove {
public:
  using KartMove::mDir;
};

} // namespace Kart

extern "C" {
void VEC3_fromCross(EGG::Vector3f* out, const EGG::Vector3f* a, const EGG::Vector3f* b);
void* KartObjectProxy_getCharacterActor(Kart::KartObjectProxy*);
void KartObjectProxy_playCharacterSound(Kart::KartObjectProxy*, s32);
void fn_1_80C90(Kart::KartObjectProxy*, s32, s32, s32);
void fn_1_80C9C(Kart::KartObjectProxy*, s32, s32, s32);
Kart::KartNetEventState* fn_1_810B4(Kart::KartObjectProxy*);
void fn_1_81440(Kart::KartObjectProxy*, s32);
void CharacterActor_playTrickVoice(void*, s32);
}

namespace {

static inline bool clampMinF(f32& val, f32 minVal) {
  if (minVal > val) {
    val = minVal;
    return true;
  }
  return false;
}

static inline bool clampMaxF(f32& val, f32 maxVal) {
  if (maxVal < val) {
    val = maxVal;
    return true;
  }
  return false;
}

static inline f32 sinDeg(f32 deg) {
  return nw4r::math::SinFIdx((256.0f / 360.0f) * deg);
}

static inline void clampTrick(u8& val, u8 lo, u8 hi) {
  if (val < lo) {
    val = lo;
  } else if (val > hi) {
    val = hi;
  }
}

} // namespace

namespace Kart {

struct ZeroConst {
  f32 val;
};
static const ZeroConst sZero = {0.0f};

static const KartJump::TrickProperties sTrickProperties[3] __attribute__((aligned(8))) = {
    {11.0f, 1.5f, 0.9f, 0.0018f},
    {14.0f, 1.5f, 0.9f, 0.0006f},
    {7.5f, 2.5f, 0.93f, 0.05f},
};

static const KartJump::AngleProperties sAngleProperties[3][3] = {
    {
        {40.0f, 15.0f},
        {45.0f, 20.0f},
        {45.0f, 20.0f},
    },
    {
        {36.0f, 13.0f},
        {42.0f, 18.0f},
        {42.0f, 18.0f},
    },
    {
        {32.0f, 11.0f},
        {39.0f, 16.0f},
        {39.0f, 16.0f},
    },
};

KartJump::KartJump() {
  mRot.set(1.0f, sZero.val, sZero.val, sZero.val);
  mTrickDelay = 0;
}

KartJump::~KartJump() {}

void KartJump::reset() {
  mRot.set(1.0f, sZero.val, sZero.val, sZero.val);
  mTrickDelay = 0;
}

void KartJump::calcInput() {
  u8 trick = static_cast<const KartObjectProxy*>(this)->getInput().currentInputState.mTrick;
  if (!(kartState()->field(1) & 0x461) && isValidTrick(trick)) {
    mNextTrick = trick;
    mLeniencyTimer = 14;
  }

  KartState* state = kartState();
  u32 airtime = state->airtime();
  if (airtime != 0 && mLeniencyTimer > 0 && airtime <= 10) {
    u32 flags1 = kartStateReload()->field(1);
    if (((flags1 & 0x40000000) || state->boostRampType() >= 0) && !(flags1 & 0x461)) {
      if (airtime >= 3) {
        state->set(KART_FLAG_TRICK_START);
      }
      if (kartState()->on(KART_FLAG_RAMP_BOOST)) {
        mBoostRampTrick = true;
      }
      goto done_input;
    }
  }
  mLeniencyTimer--;
  if (mLeniencyTimer < 0) {
    mLeniencyTimer = 0;
  }
done_input:

  if (kartState()->on(KART_FLAG_TOUCHING_GROUND) &&
      !(kartCollide()->surfaceFlags & SURF_FLAG_BOOST_RAMP)) {
    mBoostRampTrick = false;
  }
}

void KartJump::calcTrickFailSfx() {
  if (kartState()->airtime() != 11) {
    return;
  }
  if (kartState()->boostRampType() < 0 && !kartStateReload()->on(KART_FLAG_TRICKABLE)) {
    return;
  }
  if (getSpeedRatioCapped() > 0.5f && !kartState()->on(KART_FLAG_IN_A_TRICK)) {
    s32 type = 0;
    s32 boostRampType = kartStateReload()->boostRampType();
    if (kartState()->on(KART_FLAG_JUMPPAD)) {
      if (kartState()->on(KART_FLAG_JUMPPAD_MUSHROOM_TRIGGER)) {
        type = 4;
      }
    } else if (boostRampType == 0) {
      type = 2;
    } else if (boostRampType == 1) {
      type = 1;
    }
    CharacterActor_playTrickVoice(KartObjectProxy_getCharacterActor(this), type);
  }
}

bool KartJump::isValidTrick(s32 trick) {
  bool ret = false;
  if (trick > 0) {
    ret = true;
  }
  return ret;
}

void KartJump::setTrickStart() {
  kartState()->set(KART_FLAG_TRICK_START);
}

void KartJump::tryStart(const EGG::Vector3f& left) {
  if (kartState()->on(KART_FLAG_ONLINE_REMOTE)) {
    tryStartRemote(left);
    kartState()->reset(KART_FLAG_TRICK_START);
    return;
  }

  if (!kartState()->on(KART_FLAG_TRICK_START)) {
    return;
  }

  if (getSpeedRatioCapped() > 0.5f) {
    mVariant = getTrickVariant();
    start(left);
  }

  kartState()->reset(KART_FLAG_TRICK_START);
}

void KartJump::start(const EGG::Vector3f& left) {
  init(mVariant);
  setAngle(left, mVariant);

  kartModel()->startTrick(mVariant, mNextTrick);
  KartObjectProxy_playCharacterSound(this, 0xb);

  kartState()->set(KART_FLAG_IN_A_TRICK);
  mTrickDelay = 5;
  kartState()->set_a6(0);

  if (mAccessor->kartSettings->raceStats != nullptr) {
    mAccessor->kartSettings->raceStats->trickCount++;
  }
  fn_1_80C90(this, 3, 0, 1);

  if (kartState()->on(KART_FLAG_ONLINE_LOCAL)) {
    sendNetTrick();
  }
}

void KartJump::sendNetTrick() {
  kartNetSender()->setTrickVariant((s8)mVariant);
  kartNetSender()->setTrickType((s8)mNextTrick);
  fn_1_81440(this, 9);
}

void KartJump::tryStartRemote(const EGG::Vector3f& left) {
  KartNetEventState* net = fn_1_810B4(this);
  u32 currBit = (net->currEvents >> 9) & 1;
  u32 prevBit = (net->prevEvents >> 9) & 1;
  if (currBit != prevBit && !kartState()->on(KART_FLAG_TRICK_ROT)) {
    (void)kartNetReceiver();
    mVariant = kartNetReceiver()->trickVariant;
    u8 trick = kartNetReceiver()->trickType;
    mNextTrick = trick;
    clampTrick(trick, 1, 4);
    mNextTrick = trick;
    start(left);
  }
}

s32 KartJump::getTrickVariant() {
  s32 variant = TRICK_VARIANT_STUNT;
  s32 boostRampType = kartState()->boostRampType();
  if (boostRampType == 0) {
    variant = TRICK_VARIANT_DOUBLE_FLIP;
  } else if (boostRampType == 1) {
    variant = TRICK_VARIANT_SINGLE_FLIP;
  }
  return variant;
}

void KartJump::init(s32 variant) {
  if (variant >= TRICK_VARIANT_SINGLE_FLIP) {
    u8 next = mNextTrick;
    if ((u8)(next - 1) <= 1) {
      mType = TRICK_TYPE_KART_FLIP_Z;
      mRotSign = ((s8)next == 1) ? -1.0f : 1.0f;
    } else {
      mType = (s8)next;
      mRotSign = (mType == TRICK_TYPE_FLIP_Y_RIGHT) ? -1.0f : 1.0f;
    }

    setupProperties();
    kartState()->set(KART_FLAG_TRICK_ROT);
  } else {
    mType = TRICK_TYPE_STUNT_BASIC;
  }
}

void KartJump::setAngle(const EGG::Vector3f& left, s32 variant) {
  EGG::Vector3f* d1;
  const AngleProperties* props = &sAngleProperties[kartStats()->weightClass][variant];

  EGG::Vector3f& intVelDir = kartMove()->intVelDir();
  f32 dot = intVelDir.dot(RKSystem_ey);
  EGG::Vector3f cross;
  VEC3_fromCross(&cross, &intVelDir, &RKSystem_ey);

  f32 angle = EGG::Mathf::atan2(
      EGG::Mathf::sqrt(cross.x * cross.x + cross.y * cross.y + cross.z * cross.z), dot);
  angle = (angle > sZero.val) ? angle : -angle;
  angle = 90.0f - (57.29578f * angle);

  if (kartState()->on(KART_FLAG_JUMPPAD)) {
    return;
  }

  if (angle <= props->maxAngle) {
    f32 rotAngle = props->rotAngle;
    f32 sum = angle + rotAngle;
    if (sum > props->maxAngle) {
      rotAngle = props->maxAngle - angle;
    }

    EGG::Matrix34f_aligned8 mtx;
    mtx.setAxisRotation(left, -(0.017453292f * rotAngle));
    d1 = &static_cast<KartMoveDirAccess*>(kartMove())->mDir;
    EGG::Vector3f* d2 = &static_cast<KartMoveDirAccess*>(kartMove())->mDir;
    PSMTXMultVec(mtx.mtx, *d2, *d1);
    kartMove()->intVelDir() = kartMove()->dirMut();
  }
}

void KartJump::calc() {
  mTrickDelay--;
  if (mTrickDelay < 0) {
    mTrickDelay = 0;
  }

  if (kartState()->on(KART_FLAG_TRICK_ROT)) {
    calcRot();
  }

  calcInput();
  calcTrickFailSfx();
}

void KartJump::setupProperties() {
  if (mVariant == TRICK_VARIANT_SINGLE_FLIP) {
    mProperties = &sTrickProperties[0];
    mTargetAngle = 360.0f;
  } else if (mVariant == TRICK_VARIANT_DOUBLE_FLIP) {
    mProperties = &sTrickProperties[1];
    mTargetAngle = 720.0f;
  } else if (mType == TRICK_TYPE_BIKE_SIDE_STUNT) {
    mProperties = &sTrickProperties[2];
    mTargetAngle = 180.0f;
  }

  mRotSpeed = mProperties->initRotSpeed;
  mDecayRateDelta = mProperties->initDecayRateDelta;
  mAngle = sZero.val;
  mDecayRate = 1.0f;
  mRot.set(1.0f, sZero.val, sZero.val, sZero.val);
}

void KartJump::calcRot() {
  calcAngle();

  s32 type = mType;
  if (type == TRICK_TYPE_KART_FLIP_Z) {
    mRot.setRPY(sZero.val, sZero.val, -(0.017453292f * mAngle) * mRotSign);
  } else {
    if (type == TRICK_TYPE_FLIP_Y_LEFT) {
      goto flip_y;
    }
    if (type != TRICK_TYPE_FLIP_Y_RIGHT) {
      goto done_rot;
    }
  flip_y:
    mRot.setRPY(sZero.val, (0.017453292f * mAngle) * mRotSign, sZero.val);
  }
done_rot:

  applyRot();
}

void KartJump::calcAngle() {
  mRotSpeed *= mDecayRate;
  clampMinF(mRotSpeed, mProperties->minRotSpeed);
  mDecayRate -= mDecayRateDelta;
  clampMinF(mDecayRate, mProperties->minDecayRate);
  mAngle += mRotSpeed;
  clampMaxF(mAngle, mTargetAngle);
}

void KartJump::applyRot() {
  kartPhysics()->addInstantaneousSpecialRot(mRot);
}

void KartJump::end() {
  if (kartState()->on(KART_FLAG_TRICK_ROT)) {
    kartPhysics()->addDecayingSpecialRot(mRot);
  }

  kartState()->reset(KART_FLAG_IN_A_TRICK);
  kartState()->reset(KART_FLAG_TRICK_ROT);
  mBoostRampTrick = false;
  fn_1_80C9C(this, 5, 0, 1);
}

bool KartJumpBike::isValidTrick(s32 trick) {
  bool ret = false;
  if (trick > 0) {
    ret = true;
  }
  return ret;
}

void KartJumpBike::start(const EGG::Vector3f& left) {
  KartJump::start(left);
  mMove->cancelWheelie();
}

void KartJumpBike::init(s32 variant) {
  if (variant >= TRICK_VARIANT_SINGLE_FLIP) {
    mType = (s8)mNextTrick;
    bool neg = (mType == TRICK_TYPE_FLIP_Y_RIGHT || mType == TRICK_TYPE_BIKE_FLIP_TAIL);
    mRotSign = neg ? -1.0f : 1.0f;
    setupProperties();
    kartState()->set(KART_FLAG_TRICK_ROT);
  } else {
    u8 next = mNextTrick;
    if ((u8)(next - 3) <= 1) {
      mType = TRICK_TYPE_BIKE_SIDE_STUNT;
      mRotSign = ((s8)next == 4) ? -1.0f : 1.0f;
      setupProperties();
      mTargetAngle = 180.0f;
      kartState()->set(KART_FLAG_TRICK_ROT);
    }
  }
}

void KartJumpBike::calcRot() {
  calcAngle();

  s32 type = mType;
  if (type == TRICK_TYPE_BIKE_FLIP_NOSE) {
    goto flip_x;
  }
  if (type != TRICK_TYPE_BIKE_FLIP_TAIL) {
    goto check_y;
  }
flip_x:
  mRot.setRPY(-(0.017453292f * mAngle) * mRotSign, sZero.val, sZero.val);
  goto done_rot;
check_y:
  if (type == TRICK_TYPE_FLIP_Y_LEFT) {
    goto flip_y;
  }
  if (type != TRICK_TYPE_FLIP_Y_RIGHT) {
    goto check_side;
  }
flip_y:
  mRot.setRPY(sZero.val, (0.017453292f * mAngle) * mRotSign, sZero.val);
  goto done_rot;
check_side:
  if (type == TRICK_TYPE_BIKE_SIDE_STUNT) {
    f32 s = sinDeg(mAngle);
    mRot.setRPY(-0.34906584f * s, -1.0471976f * (s * mRotSign), 0.34906584f * (s * mRotSign));
  }
done_rot:

  applyRot();
}

KartJumpBike::~KartJumpBike() {}

} // namespace Kart
