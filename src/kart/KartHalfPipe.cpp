// Portions adapted from Kinoko (https://github.com/vabold/Kinoko), MIT License.

#define COLINFO_DTOR_OUTLINE

#include "KartHalfPipe.hpp"
#include "KartJump.hpp"

#include <field/CourseColManager.hpp>
#include <field/CollisionInfo.hpp>
#include <egg/math/eggMatrix.hpp>
#include <kart/KartCollide.hpp>
#include <kart/KartDynamics.hpp>
#include <kart/KartInput.hpp>
#include <kart/KartModel.hpp>
#include <kart/KartMove.hpp>
#include <kart/KartObjectManager.hpp>
#include <kart/KartParam.hpp>
#include <kart/KartPhysics.hpp>
#include <kart/KartSettings.hpp>
#include <kart/KartState.hpp>
#include <kart/RKGeom.hpp>
#include <sound/ObjectActor.hpp>
#include <system/RaceConfig.hpp>

#include <math.h>

extern EGG::Vector3f RKSystem_ey;
extern EGG::Vector3f lbl_802A4148;
extern EGG::Vector3f VEC_INFINITY;
extern f32 lbl_1_data_39BC;

extern void VEC3_fromQuaternionRotated(EGG::Vector3f& out, const EGG::Quatf& q,
                                       const EGG::Vector3f& v);

extern "C" {
void VWarning(const char* file, int line, const char* msg, ...);
void Panic(const char* file, int line, const char* msg, ...);
void VEC3_fromCross(EGG::Vector3f* out, const EGG::Vector3f* a, const EGG::Vector3f* b);
void* KartObjectProxy_getCharacterActor(Kart::KartObjectProxy*);
void KartObjectProxy_playCharacterSound(Kart::KartObjectProxy*, s32);
void KartObjectProxy_getBodyMatCol1_80590C6C(Kart::KartObjectProxy*, EGG::Vector3f*);
void fn_1_80C90(Kart::KartObjectProxy*, s32, s32, s32);
void fn_1_80C9C(Kart::KartObjectProxy*, s32, s32, s32);
void* fn_1_810B4(Kart::KartObjectProxy*);
void fn_1_81440(Kart::KartObjectProxy*, s32);
void CharacterActor_playTrickVoice(void*, s32);
f32 fn_1_775F0(Kart::KartMove*, f32, const EGG::Quatf&, const EGG::Quatf&);
void PlayerSub10_activateZipperBoost(Kart::KartMove*);
const EGG::Vector3f& PlayerPointers_getPlayerPhysicsHolderPosition(const Kart::KartObjectProxy*);
}

namespace Kart {

class KartNetSender {
public:
  u8 _00[0x56];
  u8 unk_56; // 0x56
};

class KartNetReceiver {
public:
  u8 _00[0xa1];
  u8 unk_a1; // 0xa1
};

} // namespace Kart

namespace {

struct KartNetEventState {
  u8 _00[0x18];
  u32 currFlags; // 0x18
  u32 prevFlags; // 0x1c
};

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

static inline u8 clampTrickU8(u8 v, u32 lo, u32 hi) {
  u32 t = v;
  if (t < lo) {
    t = lo;
  } else if (t > hi) {
    t = hi;
  }
  return (u8)t;
}

static inline void rotVecCopy(EGG::Vector3f& dst, const EGG::Quatf& q, const EGG::Vector3f& v) {
  EGG::Vector3f tmp;
  VEC3_fromQuaternionRotated(tmp, q, v);
  dst = tmp;
}

} // namespace

extern "C" {
extern char lbl_1_data_2BD4[];
extern char lbl_1_data_2C00[];
extern char lbl_1_data_2C10[];
extern char lbl_1_data_2C38[];
extern char lbl_1_data_2C48[];
extern char lbl_1_data_2C74[];
extern char lbl_1_data_2C84[];
extern char lbl_1_data_2CAC[];
void vec3_rotate_with_quaternion(EGG::Vector3f& out, const EGG::Quatf& q,
                                 const EGG::Vector3f& v);
}

static inline f32 AcosRadChecked(f32 x) {
  bool ok = (x <= 1.0f && x >= -1.0f);
  if (!ok) {
    VWarning(lbl_1_data_2CAC, 0xf2, lbl_1_data_2C84);
  }
  bool ok2 = (x <= 1.0f && x >= -1.0f);
  if (!ok2) {
    Panic(lbl_1_data_2C74, 0xf3, lbl_1_data_2C48);
  }
  return (f32)acos(x);
}

static inline f32 AcosDegChecked(f32 x) {
  bool ok = (x <= 1.0f && x >= -1.0f);
  if (!ok) {
    VWarning(lbl_1_data_2C38, 0x11e, lbl_1_data_2C10);
  }
  bool ok2 = (x <= 1.0f && x >= -1.0f);
  if (!ok2) {
    Panic(lbl_1_data_2C00, 0x11f, lbl_1_data_2BD4);
  }
  return (f32)acos(x) * 57.29578f;
}

namespace Kart {

static KartHalfPipe::StuntProperties sStuntProperties[6] = {
    {6.0f, 2.5f, 0.955f, 0.01f, 0.7f, 360.0f},
    {7.0f, 3.0f, 0.955f, 0.01f, 0.7f, 360.0f},
    {7.0f, 3.0f, 0.95f, 0.01f, 0.7f, 360.0f},
    {12.0f, 2.5f, 0.955f, 0.01f, 0.0f, 360.0f},
    {4.0f, 4.0f, 0.98f, 0.01f, 0.0f, 360.0f},
    {9.0f, 3.0f, 0.92f, 0.01f, 0.8f, 720.0f},
};

void KartHalfPipe::StuntManager::init(const StuntProperties* prop) {
  properties = prop;
  targetRot = prop->targetRot;
  rotSpeed = prop->initRotSpeed;
  decayRateDelta = prop->decayRateDelta;
  angle = 0.0f;
  decayRate = 1.0f;
}

bool KartHalfPipe::StuntManager::calcAngle() {
  bool ret = false;
  if (properties != nullptr) {
    if (angle > targetRot * properties->angleDecayThreshold) {
      rotSpeed *= decayRate;
      clampMinF(rotSpeed, properties->minRotSpeed);
      decayRate -= decayRateDelta;
      clampMinF(decayRate, properties->minDecayRate);
    }
    angle += rotSpeed;
    ret = clampMaxF(angle, targetRot);
  }
  return ret;
}

f32 KartHalfPipe::getTerminalVelocity() {
  return 65.0f;
}

KartHalfPipe::KartHalfPipe() {
  mStuntManager = new StuntManager();
  mStunt = STUNT_NONE;
  mTouchingZipper = false;
  mLandingBoostDelayTimer = 0;
}

KartHalfPipe::~KartHalfPipe() {}

// Keep the destructor vtable ahead of the diagnostic strings in .data.
struct KartHalfPipeVTable {
  const void* typeInfo;
  s32 offsetToTop;
  KartHalfPipe* (*destructor)(KartHalfPipe*, s32);
};

extern "C" {
KartHalfPipe* __dt__Q24Kart12KartHalfPipeFv(KartHalfPipe*, s32);
KartHalfPipeVTable __vt__Q24Kart12KartHalfPipe = {
    0, 0, __dt__Q24Kart12KartHalfPipeFv,
};

char lbl_1_data_2BD4[] = "NW4R:Failed assertion x <= 1.f && x >= -1.f";
char lbl_1_data_2C00[] = "triangular.h";
char lbl_1_data_2C10[] = "AcosDeg: Input is out of the domain.";
char lbl_1_data_2C38[] = "triangular.h";
char lbl_1_data_2C48[] = "NW4R:Failed assertion x <= 1.f && x >= -1.f";
char lbl_1_data_2C74[] = "triangular.h";
char lbl_1_data_2C84[] = "AcosRad: Input is out of the domain.";
char lbl_1_data_2CAC[] = "triangular.h";
}

void KartHalfPipe::reset() {
  mStunt = STUNT_NONE;
  mTouchingZipper = false;
  mLandingBoostDelayTimer = 0;
}

void KartHalfPipe::sendNetTrick() {
  u8 trick = mTrick;
  kartNetSender()->unk_56 = trick;
  fn_1_81440(this, 10);
}

void KartHalfPipe::calcRemoteTrick() {
  if (!kartState()->on(KART_FLAG_OVER_ZIPPER)) {
    return;
  }
  KartNetEventState* net = static_cast<KartNetEventState*>(fn_1_810B4(this));
  u32 currBit = (net->currFlags >> 10) & 1;
  u32 prevBit = (net->prevFlags >> 10) & 1;
  if (currBit != prevBit && !kartState()->on(KART_FLAG_ZIPPER_TRICK)) {
    u8 trick = kartNetReceiver()->unk_a1;
    mTrick = trick;
    trick = clampTrickU8(trick, 1, 4);
    mTrick = trick;
    activateTrick(mAttemptedTrickTimer, (s8)trick);
  }
  playTrickFailSfx();
}

void KartHalfPipe::playTrickFailSfx() {
  if (kartState()->airtime() == 11 && !static_cast<const KartAccessor*>(accessor())->mKartState->on(KART_FLAG_ZIPPER_TRICK)) {
    CharacterActor_playTrickVoice(KartObjectProxy_getCharacterActor(this), 3);
  }
}

void KartHalfPipe::calc() {
  bool isOnZipper = false;

  if (kartState()->airtime() > 15 && static_cast<const KartAccessor*>(accessor())->mKartState->on(KART_FLAG_OVER_ZIPPER)) {
    mLandingBoostDelayTimer = 3;
  }

  if (kartState()->on(KART_FLAG_HALFPIPE_RAMP) && mLandingBoostDelayTimer <= 0) {
    isOnZipper = true;
  }

  calcTrick();

  if (!kartState()->on(KART_FLAG_HIT_ITEM_OR_OBJ) &&
      !kartState()->on(KART_FLAG_IN_A_BULLET) &&
      !(kartCollide()->surfaceFlags & SURF_FLAG_HALFPIPE_END)) {
    if (mTouchingZipper && kartState()->on(KART_FLAG_AIR_START) &&
        (!(KartObjectManager::spInstance->getFlags() & 0x10) ||
         playerPointers_getSpeed(this)->y > 0.0f)) {
      EGG::Vector3f extVel = kartDynamics()->externalVel;
      extVel.z = 0.0f;
      extVel.x = 0.0f;
      extVel.y = 0.0f;
      kartDynamics()->externalVel = extVel;
      kartState()->set(KART_FLAG_OVER_ZIPPER);

      EGG::Vector3f dir = kartMove()->dir();
      EGG::Vector3f upXZ = kartMove()->up();
      upXZ.y = 0.0f;
      upXZ.normalise();
      VEC3_perpInPlane(dir, dir, upXZ, true);

      f32 dot = dir.dot(RKSystem_ey);
      if (-1.0f > dot) {
        dot = -1.0f;
      } else if (1.0f < dot) {
        dot = 1.0f;
      }
      mLaunchAngle = AcosRadChecked(dot) * 57.29578f;
      mLaunchPitch = 90.0f - mLaunchAngle;

      f32 speed = kartMove()->speed();
      f32 dirY1 = kartMove()->intVelDir().y;
      mLaunchSpeedY = dirY1 * speed;
      if (0.0f > mLaunchPitch) {
        mLaunchPitch = 0.0f;
      } else if (180.0f < mLaunchPitch) {
        mLaunchPitch = 180.0f;
      }

      mLaunchDir = dir;
      KartObjectProxy_getBodyMatCol1_80590C6C(this, &mLaunchBodyUp);
      VEC3_perpInPlane(mLaunchBodyUp, mLaunchBodyUp, mLaunchDir, true);
      mLaunchBodyUp2 = mLaunchBodyUp;

      EGG::Vector3f cross;
      VEC3_fromCross(&cross, &mLaunchDir, &mLaunchBodyUp);
      if (cross.dot(RKSystem_ey) > 0.0f) {
        mNextSign = 1.0f;
      } else {
        mNextSign = -1.0f;
      }

      EGG::Vector3f velNorm = *playerPointers_getSpeed(this);
      velNorm.normalise();
      EGG::Vector3f localVel;
      vec3_rotate_with_quaternion(localVel, kartDynamics()->mainRot, velNorm);
      EGG::Vector3f ez = lbl_802A4148;
      mLaunchRot.makeVectorRotation(localVel, ez);
      mPrevPos = PlayerPointers_getPlayerPhysicsHolderPosition(this);

      calcCollision(false);

      f32 curSpeed = kartMove()->speed();
      f32 dirY2 = kartMove()->dir().y;
      f32 vy = dirY2 * curSpeed;
      if (65.0f < vy) {
        vy = 65.0f;
      }
      mInitialTrickTimer = (s32)((2.0f * vy) / -lbl_1_data_39BC - 1.0f);
      if (mInitialTrickTimer < 0) {
        mInitialTrickTimer = 0;
      }
      mAttemptedTrickTimer = mInitialTrickTimer;
    } else if (kartState()->on(KART_FLAG_OVER_ZIPPER)) {
      kartDynamics()->gravity = lbl_1_data_39BC;

      struct RotHelper {
        static inline EGG::Vector3f call(KartDynamics* d) {
          EGG::Vector3f t;
          VEC3_fromQuaternionRotated(t, d->mainRot, lbl_802A4148);
          return t;
        }
      };
      EGG::Vector3f sideCopy;
      sideCopy = RotHelper::call(kartDynamics());

      EGG::Vector3f velNorm = *playerPointers_getSpeed(this);
      velNorm.normalise();

      struct QuatV3W {
        EGG::Vector3f v;
        f32 w;
      };
      EGG::Quatf sideRot;
      EGG::Quatf mainRot;
      *(QuatV3W*)&mainRot = *(const QuatV3W*)&kartDynamics()->mainRot;
      sideRot.makeVectorRotation(sideCopy, velNorm);
      EGG::Quatf::quatMul(sideRot, sideRot, mainRot);
      EGG::Quatf::quatMul(sideRot, sideRot, mLaunchRot);

      f32 t = fn_1_775F0(kartMove(), 0.034906585f, mainRot, sideRot);
      EGG::Quatf slerp;
      mainRot.slerpTo(sideRot, t, slerp);
      KartDynamics* dyn = kartDynamics();
      dyn->mainRot = dyn->fullRot = slerp;

      mAttemptedTrickTimer--;
      calcTrickRot();

      f32 downDot = velNorm.dot(VEC3_fromNeg(RKSystem_ey));
      if (-1.0f > downDot) {
        downDot = -1.0f;
      } else if (1.0f < downDot) {
        downDot = 1.0f;
      }
      mCurAngleFromDown = AcosDegChecked(downDot);

      calcCollision(false);

      VEC3_perpInPlane(mLaunchDir, mLaunchDir, kartMove()->up(), true);
      VEC3_perpInPlane(mLaunchBodyUp, mLaunchBodyUp, mLaunchDir, true);
      fn_1_80C90(this, 5, 0, 1);
    } else if (kartState()->on(KART_FLAG_HALFPIPE_RAMP)) {
      calcCollision(true);
    } else {
      static_cast<const KartAccessor*>(accessor())->mKartState->reset(KART_FLAG_HALFPIPE_MIDAIR);
    }
  }

  mLandingBoostDelayTimer--;
  if (mLandingBoostDelayTimer < 0) {
    mLandingBoostDelayTimer = 0;
  }
  mTouchingZipper = isOnZipper;
}

#pragma push
#pragma dont_inline on
extern "C" void vec3_rotate_with_quaternion(EGG::Vector3f& out, const EGG::Quatf& q,
                                            const EGG::Vector3f& v) {
  q.rotateVectorInv(v, out);
}
#pragma pop

void KartHalfPipe::calcTrick() {
  if (kartState()->on(KART_FLAG_ONLINE_REMOTE)) {
    calcRemoteTrick();
    return;
  }

  u8 trick = static_cast<const KartObjectProxy*>(this)->getInput().currentInputState.mTrick;
  if (kartMove()->jumpMut()->isValidTrick(trick)) {
    mLeniencyTimer = 10;
    mTrick = trick;
  }

  if (kartState()->on(KART_FLAG_OVER_ZIPPER)) {
    if (!kartState()->on(KART_FLAG_ZIPPER_TRICK) && mLeniencyTimer > 0) {
      u32 airtime = static_cast<const KartAccessor*>(accessor())->mKartState->airtime();
      if (3u < airtime) {
        if (10u > airtime) {
          activateTrick(mAttemptedTrickTimer, (s8)mTrick);
        }
      }
    }
    playTrickFailSfx();
  }

  mLeniencyTimer--;
  if (mLeniencyTimer < 0) {
    mLeniencyTimer = 0;
  }
}

void KartHalfPipe::activateTrick(s32 duration, s8 trick) {
  if ((duration > 50 || kartState()->on(KART_FLAG_ONLINE_REMOTE)) && trick > 0) {
    mRotSign = mNextSign;
    bool isLong = duration > 70;
    if (trick == 1) {
      mStunt = isLong ? STUNT_BACKSIDE : STUNT_BACKFLIP;
    } else if (trick == 2) {
      mStunt = isLong ? STUNT_FRONTSIDE : STUNT_FRONTFLIP;
    } else if (trick == 3) {
      mStunt = isLong ? STUNT_SIDE720 : STUNT_SIDE360;
      mRotSign = 1.0f;
    } else if (trick == 4) {
      mStunt = isLong ? STUNT_SIDE720 : STUNT_SIDE360;
      mRotSign = -1.0f;
    }

    mStuntManager->init(&sStuntProperties[mStunt]);

    kartModel()->startTrick(2, (s8)trick);
    KartObjectProxy_playCharacterSound(this, 0xb);

    switch (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId) {
    case 6:
      reinterpret_cast<Audio::RaceActor*>(kartSnd())->startSoundLimited(0x2ba, 0.0f);
      break;
    case 0x23:
      reinterpret_cast<Audio::RaceActor*>(kartSnd())->startSoundLimited(0x30e, 0.0f);
      break;
    }

    kartState()->set(KART_FLAG_ZIPPER_TRICK);
    if (mAccessor->kartSettings->raceStats != nullptr) {
      mAccessor->kartSettings->raceStats->trickCount++;
    }
    if (kartState()->on(KART_FLAG_ONLINE_LOCAL)) {
      sendNetTrick();
    }
  } else {
    mStunt = STUNT_NONE;
  }

  mStuntRot.set(1.0f, 0.0f, 0.0f, 0.0f);
}

void KartHalfPipe::calcTrickRot() {
  if (mStunt == STUNT_NONE) {
    return;
  }

  mStuntManager->calcAngle();

  f32 deg = mStuntManager->angle;
  f32 angle = mRotSign * (0.017453292f * deg);
  struct Rotation : EGG::Quatf {
  } __attribute__((aligned(8)));
  switch (mStunt) {
  case STUNT_SIDE360:
  case STUNT_SIDE720:
    mStuntRot.setRPY(0.0f, angle, 0.0f);
    break;
  case STUNT_BACKSIDE: {
    Rotation rpy;
    rpy.setRPY(0.0f, 0.017453292f * ((0.25f * -mRotSign) * deg), 0.0f);
    EGG::Vector3f axis;
    rpy.rotateVector(lbl_802A4148, axis);
    mStuntRot.setAxisRotation(axis, angle);
    break;
  }
  case STUNT_FRONTSIDE: {
    Rotation rpy;
    rpy.setRPY(0.0f, 0.0f, 0.017453292f * ((0.2f * -mRotSign) * deg));
    EGG::Vector3f axis;
    rpy.rotateVector(RKSystem_ey, axis);
    mStuntRot.setAxisRotation(axis, angle);
    break;
  }
  case STUNT_FRONTFLIP:
    mStuntRot.setRPY(mRotSign * angle, 0.0f, 0.0f);
    break;
  case STUNT_BACKFLIP:
    mStuntRot.setRPY(-mRotSign * angle, 0.0f, 0.0f);
    break;
  }

  kartPhysics()->addInstantaneousSpecialRot(mStuntRot);
}

static inline void wallContactPosition(EGG::Vector3f& result, const EGG::Vector3f& position,
                                       const EGG::Vector3f& tangent, const EGG::Vector3f& normal,
                                       f32 signedRadius) {
  const f32 x = position.x + tangent.x;
  const f32 y = position.y + tangent.y;
  const f32 z = position.z + tangent.z;
  f32 contactX = x + signedRadius * normal.x;
  f32 contactY = y + signedRadius * normal.y;
  f32 contactZ = z + signedRadius * normal.z;
  result.set(contactX, contactY, contactZ);
}

static inline void blendUp(EGG::Vector3f& up, const EGG::Vector3f& normal, f32 factor) {
  EGG::Vector3f step;
  const f32 targetX = normal.x;
  const f32 currentX = up.x;
  f32 x = targetX - currentX;
  f32 y = normal.y - up.y;
  f32 z = normal.z - up.z;
  // Preserve the original stores of the unscaled x and y deltas.
  static_cast<volatile f32&>(step.x) = x;
  static_cast<volatile f32&>(step.y) = y;
  step.x = x * factor;
  step.y = y * factor;
  step.z = z * factor;
  up.x = currentX + step.x;
  up.y += step.y;
  up.z += step.z;
}

void KartHalfPipe::calcCollision(bool notAirborne) {
  f32 wallRadius = 100.0f;
  Field::ColInfo colInfoWall;
  Field::ColInfo colInfoFloor;
  EGG::Vector3f pos;
  EGG::Vector3f upLocal;
  u32 maskOut = 0;

  bool ignoreWall = false;
  if (notAirborne && playerPointers_getSpeed(this)->y < 0.0f) {
    ignoreWall = true;
  }

  u32 groundMask = ignoreWall ? 0u : 0x10000000u;
  u32 mask = kartState()->on(KART_FLAG_OVER_ZIPPER) ? 0x90002000u : groundMask;

  EGG::Vector3f bodyUp;
  VEC3_fromQuaternionRotated(bodyUp, kartDynamics()->mainRot, RKSystem_ey);

  kartState()->reset(KART_FLAG_HALFPIPE_MIDAIR);

  EGG::Vector3f prevPos;
  prevPos.x = mPrevPos.x + 200.0f * RKSystem_ey.x;
  prevPos.y = mPrevPos.y + 200.0f * RKSystem_ey.y;
  prevPos.z = mPrevPos.z + 200.0f * RKSystem_ey.z;

  bool hasFloor = kartMove()->calcZipperCollision(
      150.0f, bsp()->initialYpos, pos, upLocal, prevPos, &colInfoFloor, &maskOut, 0x20E80DFFu);

  if (kartState()->on(KART_FLAG_OVER_ZIPPER)) {
    const EGG::Vector3f& prev = hasFloor ? VEC_INFINITY : prevPos;
    if (!kartMove()->calcZipperCollision(
            50.0f, bsp()->initialYpos, pos, upLocal, prev, &colInfoWall, &maskOut, mask)) {
      mask |= 0xC010B000u;
    }
  }

  const EGG::Vector3f& prev = hasFloor ? VEC_INFINITY : prevPos;
  if (kartMove()->calcZipperCollision(
          wallRadius, bsp()->initialYpos, pos, upLocal, prev, &colInfoWall, &maskOut, mask)) {
    if ((maskOut & ~0x10000000u) == 0) {
      kartState()->set(KART_FLAG_HALFPIPE_MIDAIR);
    }

    blendUp(kartMove()->up(), colInfoWall.wallNrm, 0.2f);
    kartMove()->smoothedUp() = kartMove()->up();

    EGG::Vector3f tangentOff = colInfoWall.tangentOff;
    EGG::Vector3f tmpPos;
    wallContactPosition(tmpPos, pos, tangentOff, colInfoWall.wallNrm, -wallRadius);
    EGG::Vector3f newPos = tmpPos;
    f32 yScale = bsp()->initialYpos * getScale().y;
    newPos.x += yScale * upLocal.x;
    newPos.y += yScale * upLocal.y;
    newPos.z += yScale * upLocal.z;
    newPos.y += kartMove()->hopPosY();

    kartDynamics()->pos = newPos;

    EGG::Vector3f newDir;
    VEC3_perpInPlane(newDir, kartMove()->dir(), kartMove()->up(), true);
    KartMove* move = kartMove();
    move->dirMut() = newDir;
    kartMove()->intVelDir() = move->dir();

    if (kartState()->on(KART_FLAG_OVER_ZIPPER)) {
      static_cast<const KartAccessor*>(accessor())->mKartState->set(KART_FLAG_ZIPPER_STICK);
    }
    mPrevPos = newPos;
  } else {
    if (kartState()->on(KART_FLAG_OVER_ZIPPER)) {
      static_cast<const KartAccessor*>(accessor())->mKartState->reset(KART_FLAG_ZIPPER_STICK);
    }
  }

  bool shouldUnstick = false;
  bool canUnstick = false;
  if (hasFloor && !kartState()->on(KART_FLAG_HALFPIPE_MIDAIR) &&
      static_cast<const KartObjectProxy*>(this)->kartState()->airtime() > 5) {
    canUnstick = true;
  }
  if (canUnstick && colInfoFloor.floorNrm.dot(RKSystem_ey) > 0.707f) {
    shouldUnstick = true;
  }
  if (shouldUnstick && kartState()->on(KART_FLAG_OVER_ZIPPER)) {
    static_cast<const KartAccessor*>(accessor())->mKartState->reset(KART_FLAG_ZIPPER_STICK);
  }
}

} // namespace Kart

namespace Field {
ColInfo::~ColInfo() {}
} // namespace Field

namespace Kart {

void KartHalfPipe::end(bool boost) {
  if (kartState()->on(KART_FLAG_OVER_ZIPPER) && static_cast<const KartAccessor*>(accessor())->mKartState->airtime() > 5 && boost) {
    PlayerSub10_activateZipperBoost(kartMove());
  }

  if (kartState()->on(KART_FLAG_ZIPPER_TRICK)) {
    kartPhysics()->addDecayingSpecialRot(mStuntRot);
  }

  if (kartState()->on(KART_FLAG_OVER_ZIPPER)) {
    KartDynamics* dyn = kartDynamics();
    dyn->mainRot.rotateVector(lbl_802A4148, kartMove()->dirMut());
    kartMove()->intVelDir() = kartMove()->dir();
    fn_1_80C9C(this, 5, 0, 1);
  }

  kartState()->reset(KART_FLAG_OVER_ZIPPER);
  kartState()->reset(KART_FLAG_ZIPPER_TRICK);
  kartState()->reset(KART_FLAG_ZIPPER_STICK);
  kartState()->reset(KART_FLAG_HALFPIPE_MIDAIR);
  mStunt = STUNT_NONE;
}

} // namespace Kart
