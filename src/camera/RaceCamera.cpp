// The cameras of a race. Class names from Pulsar (MIT, Copyright (c) 2023 MelgMKW),
// MarioKartWii/3D/Camera/

#define NW4R_MATH_BROADWAY
#define EGG_VECTOR3F_DESTRUCTOR
#define QUAT_DTOR_INLINE

#include "camera/CameraManager.hpp"

#include <math.h>

#include <nw4r/math/mathArithmetic.hpp>
#include <nw4r/math/mathCast.hpp>

#include "camera/AutoCameraMover.hpp"
#include "camera/BattleCamera.hpp"
#include "camera/RKAwardDemoCamera.hpp"
#include "field/KCollision.hpp"
#include "field/CollisionInfo.hpp"
#include "field/CourseModel.hpp"
#include "field/RailManager.hpp"
#include "geo/ClipInfo.hpp"
#include "geo/obj/SphereTest.hpp"
#include "kart/BSP.hpp"
#include "kart/KartDynamics.hpp"
#include "kart/KartHalfPipe.hpp"
#include "kart/KartInput.hpp"
#include "kart/KartMove.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartParam.hpp"
#include "kart/KartState.hpp"
#include "kart/RKGeom.hpp"
#include "system/GameScene.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"
#include "system/ResourceManager.hpp"
#include "ui/section/SectionMgr.hpp"

using Kart::KartObjectProxy;
using System::RaceConfig;
using System::RaceManager;

#include <kart/RKGeom.hpp>

extern "C" {
void VWarning(const char* file, int line, const char* msg, ...);
void Panic(const char* file, int line, const char* msg, ...);
f32 FrSqrt(f32 x);
EGG::Vector3f VEC3_fromCross(const EGG::Vector3f& a, const EGG::Vector3f& b);

extern const EGG::Vector3f lbl_802A4100; // zero vector
extern const EGG::Vector3f RKSystem_ey;
extern char lbl_1_data_2B00[];
extern char lbl_1_data_2B24[];
extern char lbl_1_data_2BD4[];
extern char lbl_1_data_2C00[];
extern char lbl_1_data_2C10[];
extern char lbl_1_data_2C38[];
extern s32 lbl_1_data_2020; // number of screens
extern void* lbl_1_bss_51D8;
extern s32 sTVMode__Q23EGG6Screen;    // 0 if the TV picture is 4:3

const CameraParams* getCameraEntries(s32 weightClass, s32 isMultiplayer);
f32 KartObjectProxy_getCameraVerticalDistance(const KartObjectProxy* player);
const EGG::Vector3f& KartObjectProxy_getBodyMatCol0(KartObjectProxy* player);
const EGG::Vector3f& PlayerPointers_getMalCol2(KartObjectProxy* player);
u32 PlayerPointers_getVehicleType(KartObjectProxy* player);
s32 PlayerPointers_isBike(KartObjectProxy* player);
void fn_1_80068(KartObjectProxy* player, s32 rumbleId, bool replace, f32 strength);
void JugemManager_setVisible(void* self, u8 playerIdx, bool isVisible);
void Raceinfo_getInitialPosAndRotForPlayer(RaceManager* self, EGG::Vector3f* position,
                                           EGG::Vector3f* rotation, u8 playerIdx);
f32 fn_1_277950(const ClipInfo* clipInfo, u32 screenIdx);
void RaceHUD_updateRaceBalloons();
void ScreenEffects_update(ScreenEffects* self);
}

#define WALL_MASK 0xd010f000
#define FLOOR_MASK 0x20e80fff
#define COLLISION_MASK 0x62f8bdff

//! How the battle camera looks at a player who is close to it
struct CloseOffset {
  f32 up;
  f32 target;
  f32 megaTarget;
};

static CloseOffset sCloseOffsets[] = {
    {2.4f, -4.0f, 50.0f}, {3.0f, -2.2f, 65.0f}, {1.3f, -0.4f, 60.0f}, // karts
    {2.8f, 2.2f, 70.0f},  {3.3f, 4.0f, 80.0f},  {4.5f, 8.5f, 73.0f},  // bikes
};

CameraManager* CameraManager::spInstance;

inline void approach(f32& x, f32 target, f32 rate) { x += rate * (target - x); }

inline void setSub(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b) {
  out.x = a.x - b.x;
  out.y = a.y - b.y;
  out.z = a.z - b.z;
}

inline void setAdd(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b) {
  out.x = a.x + b.x;
  out.y = a.y + b.y;
  out.z = a.z + b.z;
}

inline void approach(EGG::Vector3f& v, const EGG::Vector3f& target, f32 rate) {
  EGG::Vector3f step;
  setSub(step, target, v);
  step.x *= rate;
  step.y *= rate;
  step.z *= rate;
  setAdd(v, v, step);
}

inline void negate(EGG::Vector3f& v) {
  v.x = -v.x;
  v.y = -v.y;
  v.z = -v.z;
}

inline void addScaled(EGG::Vector3f& v, const EGG::Vector3f& direction, f32 distance) {
  v.x += distance * direction.x;
  v.y += distance * direction.y;
  v.z += distance * direction.z;
}

inline f32 dot(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline bool isSmall(const EGG::Vector3f& v) { return v.squaredLength() <= FLT_EPSILON; }

inline bool isAnyOn0(const KartObjectProxy* player, u32 mask) {
  u32 flags = const_cast<KartObjectProxy*>(player)->kartState()->field(0);
  return (flags & mask) != 0;
}

inline bool isAnyOn1(const KartObjectProxy* player, u32 mask) {
  u32 flags = const_cast<KartObjectProxy*>(player)->kartState()->field(1);
  return (flags & mask) != 0;
}

inline bool isFlying(KartObjectProxy* player) {
  bool ret = true;
  if (!player->kartState()->on(Kart::KART_FLAG_OVER_ZIPPER) &&
      !player->kartState()->on(Kart::KART_FLAG_IN_CANNON)) {
    ret = false;
  }
  return ret;
}

inline bool isInAir(KartObjectProxy* player) {
  bool ret = true;
  if (!isFlying(player) && !player->kartState()->on(Kart::KART_FLAG_HOPPING)) {
    ret = false;
  }
  return ret;
}

inline bool isAutomatic(const KartObjectProxy* player) {
  return player->kartState()->on(Kart::KART_FLAG_AUTOMATIC_DRIFT);
}

inline bool clamp(f32& x, f32 min, f32 max) {
  bool isClamped = false;
  if (min > x) {
    x = min;
    isClamped = true;
  } else if (max < x) {
    x = max;
    isClamped = true;
  }
  return isClamped;
}

inline bool clampMin(f32& x, f32 min) {
  if (min > x) {
    x = min;
    return true;
  }
  return false;
}

inline bool clampMax(f32& x, f32 max) {
  if (max < x) {
    x = max;
    return true;
  }
  return false;
}

inline bool countDown(s16& timer) {
  if (--timer < 0) {
    timer = 0;
    return true;
  }
  return false;
}

inline void assertCosine(f32 x) {
  bool isValid = (x <= 1.0f && x >= -1.0f);
  if (!isValid) {
    VWarning(lbl_1_data_2C38, 0x11e, lbl_1_data_2C10);
  }
  bool isValid2 = (x <= 1.0f && x >= -1.0f);
  if (!isValid2) {
    Panic(lbl_1_data_2C00, 0x11f, lbl_1_data_2BD4);
  }
}

inline void setCross(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 z = a.x * b.y - a.y * b.x;
  f32 y = a.z * b.x - a.x * b.z;
  f32 x = a.y * b.z - a.z * b.y;
  out.z = z;
  out.x = x;
  out.y = y;
}

inline void setCrossProduct(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b) {
  out.set(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

inline void setCrossFast(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 z = a.x * b.y - a.y * b.x;
  f32 y = a.z * b.x - a.x * b.z;
  f32 x = a.y * b.z - a.z * b.y;
  out.y = y;
  out.x = x;
  out.z = z;
}

inline f32 getHeightAbove(const EGG::Vector3f& a, const EGG::Vector3f& b) { return a.y - b.y; }

inline void setAddScaled(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b, f32 factor) {
  out.x = a.x + factor * b.x;
  out.y = a.y + factor * b.y;
  out.z = a.z + factor * b.z;
}

inline u32 getOutsideTypes(const u32& mask) {
  return (mask & KCL_TYPE_BIT(Field::COL_TYPE_FALL_BOUNDARY)) |
         (mask & KCL_TYPE_BIT(Field::COL_TYPE_SOLID_OOB));
}

inline f32 normalise(EGG::Vector3f& v) { return v.normalise(); }

inline void multVec(const EGG::Matrix34f& mtx, const EGG::Vector3f& in, EGG::Vector3f& out) {
  nw4r::math::VEC3Transform(&out, &mtx, &in);
}

inline void scale(EGG::Vector3f& v, f32 factor) {
  v.x *= factor;
  v.y *= factor;
  v.z *= factor;
}

inline f32 length(const EGG::Vector3f& v) {
  return EGG::Mathf::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

inline f32 getAngle(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 cosine = dot(a, b);
  EGG::Vector3f normal = VEC3_fromCross(a, b);
  f32 sine = length(normal);
  f32 angle = EGG::Mathf::atan2(sine, cosine);
  return angle > 0.0f ? angle : -angle;
}

inline void setLerp(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b, f32 t) {
  EGG::Vector3f step;
  setSub(step, b, a);
  scale(step, t);
  setAdd(out, a, step);
}

inline void add(EGG::Vector3f& v, const EGG::Vector3f& other) {
  v.x += other.x;
  v.y += other.y;
  v.z += other.z;
}

inline void setScaled(EGG::Vector3f& out, const EGG::Vector3f& v, f32 factor) {
  out.x = factor * v.x;
  out.y = factor * v.y;
  out.z = factor * v.z;
}

inline void setScaledAdd(EGG::Vector3f& out, const EGG::Vector3f& v, const EGG::Vector3f& base,
                         f32 factor) {
  out.x = factor * v.x + base.x;
  out.y = factor * v.y + base.y;
  out.z = factor * v.z + base.z;
}

inline bool isBattle(s32 mode) {
  return mode == RaceConfig::Settings::GAMEMODE_BATTLE ||
         mode == RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE ||
         mode == RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE;
}

inline bool isBattle(const RaceConfig& config) {
  return config.mRaceScenario.mSettings.mGameMode == RaceConfig::Settings::GAMEMODE_BATTLE ||
         config.mRaceScenario.mSettings.mGameMode ==
             RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE ||
         config.mRaceScenario.mSettings.mGameMode ==
             RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE;
}

static const CameraShakeParams sShakes[][2] = {
    {{3.0f, 0.3f, 0.85f}, {40.0f, 0.6f, 0.85f}},  {{50.0f, 0.7f, 0.9f}, {45.0f, 0.65f, 0.9f}},
    {{20.0f, 0.5f, 0.92f}, {40.0f, 0.7f, 0.92f}}, {{3.5f, 0.7f, 0.85f}, {25.0f, 0.8f, 0.88f}},
    {{4.0f, 0.7f, 0.9f}, {30.0f, 0.8f, 0.9f}},    {{10.0f, 0.7f, 0.9f}, {35.0f, 0.85f, 0.96f}},
    {{1.0f, 0.55f, 0.55f}, {9.0f, 0.65f, 0.85f}},
};

static const CameraShakeRange sShakeRanges[] = {
    {2000.0f, 10000.0f, 1000.0f},
    {2000.0f, 25000.0f, 1000.0f},
    {3000.0f, 3000.0f, 1000.0f},
};

static const CameraShakeParams sWeakShake[2] = {{10.0f, 0.5f, 0.9f}, {5.0f, 0.7f, 0.85f}};

void RaceCamera::View::init() {
  distance = 0.0f;
  direction = RKSystem_ey;
  yaw = 0.0f;
  pitch = 0.0f;
  collisionTimer = 0;
  isBehindWall = 0;
  rightAngle = leftAngle = 0.0f;
  wallYaw = 0.0f;
  floorPitch = 0.0f;
  wallYawTarget = 0.0f;
  floorPitchTarget = 0.0f;
  rightTimer = leftTimer = floorTimer = 0;
  wallNormal = lbl_802A4100;
  lookOffset.set(0.0f);
  isSqueezed = false;
  lastWallNormal.set(0.0f);
  collisionRate = 0.1f;
  isTurning = false;
  isOnSteepWall = false;
}

RaceCamera::RaceCamera(s8 playerId, GameScreen* screen, BCP* openingPan, bool isCopy)
    : CameraLink(this, screen, true), mPlayerId(playerId), mRoll(0.0f), _f8(0.0f),
      mParams(nullptr), mAutoCameraMover(nullptr), mOpeningPan(nullptr), mFlags(0),
      mIsFocused(true), mIsCopy(isCopy) {
  if (mPlayerId < 0) {
    mPlayerId = 0;
  }
  mViewPosition.set(0.0f, 1400.0f, 1000.0f);
  mViewTarget.set(0.0f, 0.0f, 0.0f);
  mUp.set(0.0f, 1.0f, 0.0f);
  mPosition = mViewPosition;
  mTarget = mViewTarget;
  doUpdateMatrix();
  mScreen->mNearZ = 1.3f;
  mScreen->mFarZ = 500000.0f;
  mIsAutoCameraDisabled = 0;
  if (RaceConfig::spInstance->isTimeAttackReplay()) {
    mIsAutoCameraDisabled = ~mIsAutoCameraDisabled;
  }
  if (RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
      RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO) {
    mAutoCameraMover = new AutoCameraMoverDemo(this);
  } else {
    mAutoCameraMover = new AutoCameraMoverRace(this);
  }
  RaceConfig::Settings::GameMode mode =
      RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
  if (mode == RaceConfig::Settings::GAMEMODE_AWARDS &&
      RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode !=
          RaceConfig::Settings::CAMERA_MODE_LOSS) {
    mAutoCameraMover = new AutoCameraMoverAwardWin(this);
  } else if (mode == RaceConfig::Settings::GAMEMODE_CREDITS) {
    mAutoCameraMover = new AutoCameraMoverAwardLoss(this);
  }
  if (openingPan != nullptr) {
    mOpeningPan = new OpeningPan(this, openingPan);
  }
  mShaker = new CameraShaker();
}

void RaceCamera::init() {
  initPlayer();
  if (mAutoCameraMover != nullptr) {
    mAutoCameraMover->init();
  }
  if (mOpeningPan != nullptr) {
    mOpeningPan->init();
  }
  if (mIsFocused) {
    mScreen->setFovY(mParams->fovY);
  }
  reset();
  mAddedFovY = 0.0f;
  mFovY = mParams->fovY;
  mRespawnTimer = 0;
  mSmoothedTargetHeight = 100.0f;
  mFlags = 0;
}

const CameraParams* RaceCamera::getParams() const { return mParams; }

void RaceCamera::calc(bool isPaused) {
  if (mIsCopy) {
    mFlags = CameraManager::spInstance->mSortedCameras[mPlayerId]->mFlags;
  }
  if (isPaused) {
    return;
  }
  KartObjectProxy* player = Kart::KartObjectManager::spInstance->getObject(mPlayerId);
  calcLookBack(player);
  if (CameraManager::spInstance->mIsAwardWin ||
      RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
          RaceConfig::Settings::GAMEMODE_CREDITS) {
    player = Kart::KartObjectManager::spInstance->getObject(0);
  }
  mScreen->mNearZ = 1.3f;
  mScreen->mFarZ = 500000.0f;
  approach(mHopPosY, player->kartMove()->hopPosY(), 0.8f);
  EGG::Vector3f playerPosition = player->getPos();
  playerPosition.y -= mHopPosY;
  calcDirection(player, 0.35f);
  calcTarget(isLookingBack() ? mBackView : mFrontView, player, playerPosition, 0.03f, 130.0f,
             0.2f);
  calcRoll(player);
  calcExplosion();
  calcRespawn();
  calcView(mFrontView, false, player, playerPosition, 0.05f, 0.03f, 0.1f);
  calcView(mBackView, true, player, playerPosition, 0.05f, 0.03f, 0.1f);

  if (isAnySet(FLAG_FIXED)) {
    if (isAnySet(FLAG_FIXED_TARGET | FLAG_100)) {
      f32 lastHeight = mFixedHeight;
      approach(mFixedHeight, 800.0f, 0.04f);
      f32 lastTargetHeight = mFixedTargetHeight;
      approach(mFixedTargetHeight, mParams->targetHeight, 0.04f);
      mViewPosition.y += mFixedHeight - lastHeight;
      mViewTarget.y -= mFixedTargetHeight - lastTargetHeight;
    }
    if (mFrontView.floorPitchTarget > 0.5f || mFrontView.isTouchingWall) {
      mViewPosition.x = mFrontView.position.x;
      mViewPosition.z = mFrontView.position.z;
    }
  } else {
    mViewPosition = mFrontView.position;
    if (mIsCopy) {
      mFixedHeight = 0.0f;
      mFixedTargetHeight = 0.0f;
    }
  }

  EGG::Vector3f direction = player->kartMove()->smoothedForward();
  calcCollision(mFrontView, player, direction, false);
  calcSideWalls(mFrontView, player, false);
  if (!mIsCopy) {
    negate(direction);
    calcCollision(mBackView, player, direction, true);
    calcSideWalls(mBackView, player, true);
  } else {
    limitHeight(mBackView);
  }
  savePositions();
  mPosition = mViewPosition;
  mTarget = mViewTarget;
  applyOffset();
  mFlags &= ~FLAG_AUTO_CAMERA;

  if (mAutoCameraMover != nullptr && !(mFlags & FLAG_400) && !mAutoCameraMover->isDone()) {
    if (RaceConfig::spInstance->isLiveView(mScreen->mIdx) ||
        CameraManager::spInstance->isLiveView() || mIsCopy ||
        (RaceManager::spInstance->getPlayer(player->getPlayerIdx())->hasFinished() &&
         !RaceManager::spInstance->getPlayer(player->getPlayerIdx())->isComingLast()) ||
        (player->kartState()->field(4) & 0x4400) || CameraManager::spInstance->mIsAwardWin ||
        RaceConfig::spInstance->isTimeAttackReplay() ||
        RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
            RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO ||
        RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
            RaceConfig::Settings::GAMEMODE_CREDITS) {
      calcAutoCameraInput();
      if (mIsAutoCameraDisabled == 0) {
        mFlags |= FLAG_AUTO_CAMERA;
      }
    }
  }
  if (mFlags & FLAG_AUTO_CAMERA) {
    mAutoCameraMover->setPlayer(player);
    mAutoCameraMover->calc();
  } else if (mIsFocused) {
    calcFov();
  }
  limitHeight();
  if (mOpeningPan != nullptr) {
    mOpeningPan->calc((mFlags & FLAG_AUTO_CAMERA) != 0);
  }
  calcUp(player,
         (mOpeningPan != nullptr && mOpeningPan->isRunning()) || (mFlags & FLAG_AUTO_CAMERA),
         0.1f);
  doUpdateMatrix();
  mPlayerPosition = playerPosition;
}

void RaceCamera::calcDirection(KartObjectProxy* player, f32 rate) {
  approach(mForward, player->kartMove()->smoothedForward(), rate);
  VEC3_perpInPlane(mPlayerUp, RKSystem_ey, mForward, true);
}

void RaceCamera::calcTarget(View& view, KartObjectProxy* player,
                            const EGG::Vector3f& playerPosition, f32 rate, f32 slopeHeight,
                            f32 heightRate) {
  EGG::Vector3f target = playerPosition;
  addScaled(target, mPlayerUp, view.lookOffset.z);
  if (mFlags & FLAG_FIXED_TARGET) {
    return;
  }
  f32 height = mParams->targetHeight;
  if (!RaceManager::spInstance->isAtLeastStage(System::COUNTDOWN)) {
    approach(mSmoothedTargetHeight, height,
             RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
                     RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT
                 ? 0.03f
                 : 0.05f);
    height = mSmoothedTargetHeight;
  }
  f32 playerHeight = height - KartObjectProxy_getCameraVerticalDistance(player);
  slopeHeight *= nw4r::math::FAbs(dot(player->kartMove()->smoothedForward(), RKSystem_ey));
  f32 zipperHeight = 0.0f;
  f32 zipperRoll = 0.0f;
  if (isAnyOn1(player, 0x400)) {
    zipperHeight = -100.0f;
    if (playerPointers_getSpeed(player)->y < 0.0f) {
      zipperRoll = 100.0f * mHalfPipeRate;
    }
  }
  approach(mZipperHeight, zipperHeight, rate);
  approach(mZipperRoll, zipperRoll, rate);
  f32 slopeStep = slopeHeight - mSlopeHeight;
  if (mFlags & FLAG_EXPLOSION) {
    mTargetHeight -= 10.0f;
    clampMin(mTargetHeight, -50.0f);
    if (!(mFlags & FLAG_2) && player->getPos().y > view.smoothedY) {
      mFlags |= FLAG_2;
    }
  } else {
    mSlopeHeight += slopeStep * rate;
    approach(mTargetHeight, playerHeight + mSlopeHeight + mZipperHeight, heightRate);
  }
  mViewTarget.x = target.x;
  mViewTarget.y = target.y;
  mViewTarget.z = target.z;
  mViewTarget.y += mTargetHeight;
}

void RaceCamera::calcRoll(KartObjectProxy* player) {
  if (isAnyOn0(player, 0x8) || isAnyOn0(player, 0x80000)) {
    f32 speed = -0.5f * player->getHopStickX();
    if (PlayerPointers_getVehicleType(player) == 2) {
      speed *= -1.0f;
    }
    mRoll += speed;
    f32 max = isAutomatic(player) ? 10.0f : 15.0f;
    f32 cosine = dot(mForward, RKSystem_ey);
    clamp(cosine, -1.0f, 1.0f);
    assertCosine(cosine);
    f32 angle = 57.29578f * (f32)acos(cosine);
    f32 slope = 90.0f - angle;
    if (slope < 0.0f) {
      max += 0.1f * nw4r::math::FAbs(slope);
    }
    if (mRoll > max) {
      mRoll = max;
    } else if (mRoll < -max) {
      mRoll = -max;
    }
  } else if (0.0f != mRoll) {
    f32 speed = player->kartState()->on(Kart::KART_FLAG_AUTOMATIC_DRIFT) ? 0.5f : 1.0f;
    if (mRoll > 0.0f) {
      mRoll -= speed;
      if (mRoll < 0.0f) {
        mRoll = 0.0f;
      }
    } else {
      mRoll += speed;
      if (mRoll > 0.0f) {
        mRoll = 0.0f;
      }
    }
  }
}

f32 acosDeg(f32 x) {
  assertCosine(x);
  return 57.29578f * (f32)acos((f32)(f64)x);
}

void RaceCamera::calcExplosion() {
  if (mFlags & FLAG_EXPLOSION) {
    if (++mExplosionFrame > 0) {
      mExplosionRate -= 0.05f;
      clampMin(mExplosionRate, 0.07f);
    }
  }
}

#pragma dont_inline on
void RaceCamera::calcView(View& view, bool isBack, KartObjectProxy* player,
                          const EGG::Vector3f& playerPosition, f32 rate, f32 heightRate,
                          f32 fastHeightRate) {
  EGG::Vector3f movement;
  EGG::Vector3f base = playerPosition;
  addScaled(base, mPlayerUp, view.lookOffset.z);
  const EGG::Vector3f& lastPlayerPosition = view.lastPlayerPosition;
  EGG::Vector3f right;
  EGG::Vector3f up;
  EGG::Vector3f direction;
  up = mPlayerUp;
  direction = mForward;
  if (isBack) {
    negate(direction);
  }
  setCross(right, up, direction);
  normalise(right);
  EGG::Matrix34f pitchMtx;
  EGG::Matrix34f yawMtx;
  f32 roll = DEG2RAD(mRoll);
  if (isAutomatic(player)) {
    roll *= -1.0f;
  }
  f32 pitch = view.pitch + view.floorPitch;
  clampMax(pitch, 1.5533431f);
  yawMtx.setAxisRotation(up, view.wallYaw + (roll + view.yaw));
  pitchMtx.setAxisRotation(right, pitch);
  multVec(pitchMtx, direction, direction);
  multVec(yawMtx, direction, direction);
  f32 cosine = dot(direction, RKSystem_ey);
  clamp(cosine, -1.0f, 1.0f);
  f32 slope = 90.0f - acosDeg(cosine);
  if (slope > 0.0f) {
    EGG::Matrix34f slopeMtx;
    approach(view.slopeRate, !isAnyOn0(player, 0x40000) ? 0.6f : 0.1f, 0.2f);
    slopeMtx.setAxisRotation(right, DEG2RAD(slope) * view.slopeRate);
    multVec(slopeMtx, direction, direction);
  }
  scale(direction, -1.0f);

  bool isFollowing = false;
  if (!isBack || !isAnyOn1(player, 0x400)) {
    isFollowing = true;
    if (isAnyOn1(player, 0x400)) {
      direction = player->kartHalfPipe()->launchDir();
      negate(direction);
      calcHalfPipe(direction, player, player->kartHalfPipe()->launchBodyUp());
    } else {
      mHalfPipeRate = 0.0f;
    }
    bool isOffset = false;
    if (isAnyOn1(player, 0x400)) {
      const EGG::Vector3f& bodyUp = player->kartHalfPipe()->launchBodyUp2();
      f32 angle = 57.29578f * getAngle(player->kartHalfPipe()->launchBodyUp(), bodyUp);
      if (angle > 0.0f && dot(bodyUp, player->kartHalfPipe()->launchDir()) > 0.0f) {
        view.halfPipeOffsetTarget = 0.7f * angle;
        clampMax(view.halfPipeOffsetTarget, 100.0f);
        approach(view.halfPipeOffset, view.halfPipeOffsetTarget, 0.1f);
        view.position +=
            Vec3_scale(player->kartHalfPipe()->launchBodyUp(), -view.halfPipeOffset);
        isOffset = true;
      }
    }
    if (!isOffset) {
      view.halfPipeOffset = 0.0f;
    }
    calcPitch(view, player, isBack);
    f32 height = isAnyOn1(player, 0x10) ? 200.0f : getParams()->height;
    height -= KartObjectProxy_getCameraVerticalDistance(player);
    height += view.halfPipeDistance;
    height *= isAnyOn1(player, 0x2000) ? 0.6f : 1.0f;
    if (isAnySet(FLAG_200)) {
      height = -player->bsp()->initialYpos;
      heightRate = 0.25f;
    }
    nw4r::math::VEC3Sub(&movement, &base, &lastPlayerPosition);
    add(view.position, movement);
    f32 distance = view.distance;
    EGG::Vector3f offset;
    setScaled(offset, direction, distance);
    add(offset, view.offset);
    offset.y += height;
    if (isBack) {
      if (slope < -25.0f) {
        EGG::Vector3f bodyUp;
        player->kartDynamics()->getMainRot().rotateVector(RKSystem_ey, bodyUp);
        f32 angle = 25.0f + slope;
        EGG::Vector3f positionOffset;
        setScaled(positionOffset, bodyUp, 3.0f * angle);
        EGG::Vector3f targetOffset;
        setScaled(targetOffset, bodyUp, -3.0f * angle);
        approach(mBackPositionOffset, positionOffset, 0.3f);
        approach(mBackTargetOffset, targetOffset, 0.3f);
      } else {
        approach(mBackPositionOffset, lbl_802A4100, 0.3f);
        approach(mBackTargetOffset, lbl_802A4100, 0.3f);
      }
      add(offset, mBackPositionOffset);
    }
    EGG::Vector3f target;
    setAdd(target, base, offset);
    if (isAnySet(FLAG_FOLLOW_TARGET)) {
      f32 targetDistance = isBack ? distance : -distance;
      setScaledAdd(target, player->kartMove()->smoothedForward(), mViewTarget, targetDistance);
      approach(view.position, target, 0.2f);
    } else {
      EGG::Vector3f diff;
      setSub(diff, target, view.position);
      f32 diffY = diff.y;
      diff.y = 0.0f;
      addScaled(view.position, diff, rate * (isAnyOn1(player, 0x2000000) ? 2.0f : 1.0f));
      if ((isAnyOn0(player, 0x40000) && player->getVehicleSpeed() > 30.0f && slope > 15.0f) ||
          isAnyOn1(player, 0x2000) || isAnyOn1(player, 0x400) || isAnySet(FLAG_800)) {
        heightRate = fastHeightRate;
      }
      view.position.y += diffY * heightRate;
      if (isAnySet(FLAG_EXPLOSION)) {
        approach(view.smoothedY, view.position.y, mExplosionRate);
        view.position.y = view.smoothedY;
      }
      if (isBack) {
        approach(mBackForward, player->kartMove()->smoothedForward(), 0.2f);
      }
    }
  } else {
    view.halfPipeDistance = 0.0f;
    nw4r::math::VEC3Sub(&movement, &base, &lastPlayerPosition);
    add(view.position, movement);
    f32 distance = view.distance;
    EGG::Vector3f axis;
    EGG::Vector3f forward;
    EGG::Matrix34f mtx;
    setCross(axis, player->kartMove()->smoothedUp(), player->kartMove()->smoothedForward());
    mtx.setAxisRotation(axis, -0.5f);
    multVec(mtx, player->kartMove()->smoothedForward(), forward);
    EGG::Vector3f offset;
    setScaledAdd(offset, forward, view.offset, distance);
    approach(view.direction, offset, 0.05f);
    add(view.position, view.direction);
  }

  EGG::Vector3f diff;
  setSub(diff, view.position, base);
  EGG::Vector3f diffDirection = diff;
  f32 length = nw4r::math::VEC3Len(&diff);
  if (length) {
    nw4r::math::VEC3Normalize(&diffDirection, &diff);
    EGG::Vector3f offset;
    setScaled(offset, diffDirection, view.distance);
    setAdd(view.position, base, offset);
    setScaledAdd(view.position, mPlayerUp, view.position, view.lookOffset.x);
    if (isFollowing) {
      setSub(view.direction, view.position, base);
    }
  }
  view.lastPlayerPosition = base;
}
#pragma dont_inline reset

inline EGG::Vector3f::~Vector3f() {}

static inline void approachUp(EGG::Vector3f& current, const EGG::Vector3f& target, f32 rate) {
  EGG::Vector3f step;
  step.x = target.x - current.x;
  step.y = target.y - current.y;
  step.z = target.z - current.z;
  step.x = step.x * rate;
  step.y = step.y * rate;
  step.z = step.z * rate;
  current.x += step.x;
  current.y += step.y;
  current.z += step.z;
}

void RaceCamera::calcUp(KartObjectProxy* player, bool isUpright, f32 rate) {
  EGG::Vector3f view = VEC3_sub(mTarget, mPosition);
  view.normalise();
  EGG::Vector3f right;
  if (!isUpright) {
    EGG::Vector3f up = RKSystem_ey;
    if (isLookingBack()) {
      u32 state = player->kartState()->field(1);
      if (state & 0x400) {
        up = player->kartHalfPipe()->launchBodyUp();
        rate *= 0.02f;
      } else if (state & 0x200) {
        up = player->kartMove()->smoothedUp();
        rate *= 0.02f;
      }
    } else if (player->kartState()->on(Kart::KART_FLAG_OVER_ZIPPER)) {
      if (player->kartHalfPipe()->launchPitch() > 20.0f &&
          player->kartHalfPipe()->launchSpeedY() > 30.0f) {
        if (playerPointers_getSpeed(player)->y > 0.0f) {
          up = player->kartHalfPipe()->launchDir();
        } else {
          rate = 0.01f;
          up = player->kartHalfPipe()->launchBodyUp();
        }
      }
    }
    approachUp(mSmoothedUp, up, rate);
    setCross(right, mSmoothedUp, view);
  } else {
    setCross(right, RKSystem_ey, view);
  }
  if (mFlags & FLAG_AUTO_CAMERA) {
    f32 roll = mAutoCameraMover->getRoll();
    if (nw4r::math::FAbs(roll) > 0.0f) {
      EGG::Matrix34f mtx;
      mtx.setAxisRotation(view, DEG2RAD(roll));
      PSMTXMultVec(mtx, right, right);
    }
  }
  right.normalise();
  setCross(mUp, view, right);
  EGG::Quatf identity;
  identity.setIdentity();
  EGG::Quatf rotation;
  rotation.makeVectorRotation(mLastUp, mUp);
  if (dot(mUp, RKSystem_ey) < 0.15f) {
    identity.slerpTo(rotation, rate, mUpRotation);
    mUpRotation.rotateVector(mLastUp, mUprightUp);
    mUpRate = rate;
  } else {
    mUpRotation.slerpTo(identity, mUpRate, mUpRotation);
    approach(mUprightUp, mUp, mUpRate);
    mUpRate += 0.02f;
    clampMax(mUpRate, 1.0f);
  }
  if (!isUpright) {
    mUp = mUprightUp;
  }
  mUp.normalise();
  mLastUp = mUp;
  if (!isUpright) {
    addScaled(mTarget, mUp, mZipperRoll);
  }
  mShaker->calc();
  addScaled(mTarget, right, mShaker->mHorizontal.mOffset);
  addScaled(mTarget, mUp, mShaker->mVertical.mOffset);
}

void RaceCamera::calcPitch(View& view, KartObjectProxy* player, bool isBack) {
  bool isInHalfPipe = false;
  f32 pitch = 0.0f;
  f32 rate = 0.2f;
  if (!player->kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ) &&
      !player->kartState()->on(Kart::KART_FLAG_IN_CANNON)) {
    if (player->kartState()->on(Kart::KART_FLAG_ALL_WHEELS_COLLISION) ||
        (player->kartState()->on(Kart::KART_FLAG_OVER_ZIPPER) && player->kartState()->on(34) &&
         playerPointers_getSpeed(player)->y < 30.0f)) {
      if (!player->kartState()->on(Kart::KART_FLAG_IN_A_BULLET)) {
        view.halfPipeDistance += 10.0f;
        clampMax(view.halfPipeDistance, 300.0f);
        isInHalfPipe = true;
      }
      if (playerPointers_getSpeed(player)->y < 0.0f) {
        pitch = 0.005f * -playerPointers_getSpeed(player)->y;
        clampMax(pitch, 0.3f);
        rate = 0.03f;
      }
    }
  }
  approach(view.pitch, pitch, rate);
  if (!isInHalfPipe) {
    view.halfPipeDistance = 0.0f;
  }
}

void RaceCamera::calcHalfPipe(EGG::Vector3f& direction, KartObjectProxy* player,
                              const EGG::Vector3f& axis) {
  f32 factor = 1.0f;
  f32 target = 0.0f;
  f32 pitchRatio = (player->kartHalfPipe()->launchPitch() - 20.0f) / 60.0f;
  clamp(pitchRatio, 0.0f, 1.0f);
  f32 speedRatio = (player->kartHalfPipe()->launchSpeedY() - 30.0f) / 35.0f;
  clamp(speedRatio, 0.0f, 1.0f);
  if (playerPointers_getSpeed(player->kartMove())->y < 0.0f) {
    target = pitchRatio * speedRatio;
  }
  approach(mHalfPipeRate, target, 0.02f);
  factor += mHalfPipeRate;
  f32 pitch = player->kartHalfPipe()->launchPitch();
  EGG::Matrix34f mtx;
  f32 sign = player->kartHalfPipe()->nextSign();
  mtx.setAxisRotation(axis, sign * (DEG2RAD((factor * pitch))));
  PSMTXMultVec(mtx, direction, direction);
}

bool RaceCamera::isLandingInHalfPipe(KartObjectProxy* player) {
  bool isLanding = false;
  if (player->kartState()->on(Kart::KART_FLAG_OVER_ZIPPER)) {
    f32 angle = player->kartHalfPipe()->launchAngle();
    if (player->kartHalfPipe()->curAngleFromDown() > 1.0f + angle) {
      isLanding = true;
    }
  }
  return isLanding;
}

void RaceCamera::reset() {
  mZipperHeight = 0.0f;
  mSlopeHeight = 0.0f;
  mRoll = 0.0f;
  mFlags = 0;
  mFrontView.init();
  mBackView.init();
  mFrontView.distance = mBackView.distance = mParams->distance;
  KartObjectProxy* player = Kart::KartObjectManager::spInstance->getObject(mPlayerId);
  approach(mForward, player->kartMove()->smoothedForward(), 1.0f);
  VEC3_perpInPlane(mPlayerUp, RKSystem_ey, mForward, true);
  calcTarget(mFrontView, player, player->getPos(), 1.0f, 0.0f, 1.0f);
  mPlayerPosition = player->getPos();
  mPosition = mPlayerPosition;
  calcView(mFrontView, false, player, player->getPos(), 1.0f, 1.0f, 1.0f);
  mSmoothedUp = RKSystem_ey;
  mLastUp = mUprightUp = RKSystem_ey;
  mUpRotation.setIdentity();
  mUpRate = 1.0f;
  calcUp(player, false, 1.0f);
  mPosition = mFrontView.position;
  mTarget = mViewTarget;
  mFixedHeight = 0.0f;
  mFixedTargetHeight = 0.0f;
}

void RaceCamera::setParams(const CameraParams* params) {
  if (sTVMode__Q23EGG6Screen == 0) {
    mParams = params;
  } else {
    mParams = params + 1;
  }
}

void RaceCamera::initPlayer() {
  KartObjectProxy* player = Kart::KartObjectManager::spInstance->getObject(mPlayerId);
  s8 screenIdx = RaceConfig::spInstance->getLocalPlayerCount(mPlayerId);
  if (screenIdx == (s32)mScreen->mIdx ||
      RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
          RaceConfig::Settings::CAMERA_MODE_LIVE_VIEW) {
    player->setCamera(reinterpret_cast<Kart::KartCamera*>(this));
  }
  setParams(getCameraEntries(player->kartStats()->weightClass, lbl_1_data_2020 == 2));
}

void RaceCamera::savePositions() {
  mFrontView.lastPosition = mFrontView.position;
  mBackView.lastPosition = mBackView.position;
}

void RaceCamera::calcFov() {
  f32 rate = mAddedFovY > 0.0f ? 0.1f : 0.03f;
  approach(mFovY, mAddedFovY + mParams->fovY, rate);
  mScreen->setFovY(mFovY);
}

void RaceCamera::startBoost(f32 strength) {
  f32 fovY = 12.0f * strength;
  if (fovY > mAddedFovY) {
    mAddedFovY = fovY;
  }
}

void RaceCamera::endBoost() { mAddedFovY = 0.0f; }

void RaceCamera::startExplosion() {
  mFlags |= FLAG_EXPLOSION;
  mFrontView.smoothedY = mBackView.smoothedY = mPosition.y;
  mFlags &= ~FLAG_2;
  mExplosionRate = 1.0f;
  mExplosionFrame = 0;
}

void RaceCamera::endExplosion() { mFlags &= ~(FLAG_EXPLOSION | FLAG_800); }

void RaceCamera::calcSideWalls(View& view, KartObjectProxy* player, bool isBack) {
  if (RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0x27) {
    return;
  }
  bool isOnGround = !isInAir(player);
  EGG::Vector3f side;
  EGG::Vector3f direction = mForward;
  if (isBack) {
    negate(direction);
  }
  EGG::Vector3f diff;
  setSub(diff, view.position, player->getPos());
  EGG::Vector3f horizontal, vertical;
  RKGeom::projAndRej(vertical, horizontal, diff, mPlayerUp);
  f32 distance = length(horizontal);
  EGG::Vector3f center;
  setScaled(center, direction, -distance);
  add(center, player->getPos());
  add(center, vertical);
  countDown(view.rightTimer);
  countDown(view.leftTimer);
  countDown(view.floorTimer);
  if (view.rightTimer > 0 && (view.leftTimer > 0 || view.isSqueezed)) {
    approach(view.wallYaw, view.wallYawTarget, 0.1f);
  } else {
    approach(view.wallYaw, 0.0f, 0.05f);
  }
  if (view.floorTimer > 0) {
    approach(view.floorPitch, view.floorPitchTarget, 0.1f);
  } else {
    approach(view.floorPitch, 0.0f, 0.1f);
  }

  setSub(side, center, player->getPos());
  EGG::Vector3f inside;
  inside.x = -side.x;
  inside.y = -side.y;
  inside.z = -side.z;
  side.normalise();
  u8 rightCount = view.rightTimer > 0 ? 3 : 1;
  f32 angle = 0.0f;
  EGG::Vector3f position = lbl_802A4100;
  bool hasFloor = false;
  bool hasSoftWall = false;
  EGG::Vector3f right = lbl_802A4100;
  EGG::Vector3f left = lbl_802A4100;
  bool hasRight = false;
  if (isOnGround) {
    for (u8 i = 0; i < rightCount; i++) {
      if (getSidePosition(angle, position, view.rightAngle, player, i, view.rightTimer, center,
                          side, inside, false)) {
        right = position;
        if (checkSide(view, player, nullptr, &hasSoftWall, position, side, center, isBack,
                      false)) {
          view.rightAngle = angle;
          view.rightTimer = 3;
          hasRight = true;
          break;
        }
      }
    }
    negate(side);
    negate(inside);
    u8 leftCount = view.leftTimer > 0 ? 3 : 1;
    for (u8 i = 0; i < leftCount; i++) {
      if (getSidePosition(angle, position, view.leftAngle, player, i, view.leftTimer, center,
                          side, inside, true)) {
        left = position;
        if (checkSide(view, player, &hasFloor, nullptr, position, side, center, isBack, true)) {
          view.leftAngle = angle;
          view.leftTimer = 3;
          break;
        }
      }
    }
  }

  if (view.isSqueezed && !player->kartState()->on(57)) {
    view.isSqueezed = false;
  }
  if (player->kartState()->on(57) && view.isBehindWall == 1 && view.rightTimer > 0) {
    view.isSqueezed = true;
  } else if (!view.isSqueezed && (view.rightTimer <= 0 || view.leftTimer <= 0)) {
    view.wallYawTarget = 0.0f;
  }
  bool isFloorBlocked = false;
  if (!player->kartState()->on(Kart::KART_FLAG_OVER_ZIPPER) && player->kartStateReload()->airtime() > 3 &&
      hasFloor && hasRight && nw4r::math::FAbs(player->getVehicleSpeed()) < 20.0f) {
    EGG::Vector3f rightDiff;
    setSub(rightDiff, right, view.position);
    EGG::Vector3f leftDiff;
    setSub(leftDiff, left, view.position);
    if (nw4r::math::FAbs(dot(side, rightDiff)) > nw4r::math::FAbs(dot(side, leftDiff))) {
      isFloorBlocked = true;
    }
  }
  if (isFloorBlocked) {
    view.floorTimer = 15;
  } else if (view.floorTimer <= 0) {
    view.floorPitchTarget = 0.0f;
  }
}

bool RaceCamera::getSidePosition(f32& angle, EGG::Vector3f& position, f32& viewAngle,
                                 KartObjectProxy* player, u8 idx, s16 timer,
                                 const EGG::Vector3f& center, const EGG::Vector3f& side,
                                 const EGG::Vector3f& inside, bool isLeft) {
  if (timer > 0) {
    angle = viewAngle;
    if (idx != 0) {
      angle = idx == 1 ? 78.0f : -78.0f;
    }
    if (angle < 0.0f) {
      return false;
    }
  } else {
    viewAngle += 78.0f;
    angle = viewAngle;
  }
  EGG::Vector3f offset;
  offset.x = angle * side.x;
  offset.y = angle * side.y;
  offset.z = angle * side.z;
  EGG::Vector3f point;
  EGG::Vector3f diff;
  if (isLeft) {
    setAdd(point, center, offset);
    setSub(diff, point, player->getPos());
  } else {
    setAdd(point, player->getPos(), offset);
    setSub(diff, point, center);
  }
  if (dot(diff, inside) < 0.0f) {
    if (timer > 0) {
      return false;
    }
    viewAngle = 0.0f;
    angle = 0.0f;
  }
  offset.x = angle * side.x;
  offset.y = angle * side.y;
  offset.z = angle * side.z;
  if (isLeft) {
    setAdd(position, center, offset);
  } else {
    const EGG::Vector3f& playerPosition = player->getPos();
    position.x = playerPosition.x + offset.x;
    position.y = playerPosition.y + offset.y;
    position.z = playerPosition.z + offset.z;
  }
  return true;
}

bool RaceCamera::checkSide(View& view, KartObjectProxy* player, bool* hasFloor,
                           bool* hasSoftWall, const EGG::Vector3f& position,
                           const EGG::Vector3f& side, const EGG::Vector3f& center, bool isBack,
                           bool isLeft) {
  Field::ColInfo colInfo;
  u32 mask = 0;
  f32 radius = 80.0f;
  u32 typeMask = COLLISION_MASK;
  if (!isLeft) {
    typeMask &= 0xdf17f000;
  }
  bool isWall = false;
  if (Field::CourseModel::spInstance->checkSphereFullPush(
          position, isLeft ? center : player->getPos(), typeMask, &colInfo, &mask, radius, 0)) {
    if (mask & WALL_MASK) {
      const EGG::Vector3f& wallNormal = colInfo.wallNrm;
      if (dot(wallNormal, side) < 0.0f && dot(wallNormal, RKSystem_ey) > -0.1) {
        if (!isLeft) {
          f32 angle = getAngle(wallNormal, side) - 1.5707964f;
          view.wallYawTarget = angle;
          EGG::Vector3f normal;
          setCrossFast(normal, side, wallNormal);
          if (dot(normal, mPlayerUp) < 0.0f) {
            view.wallYawTarget = -angle;
          }
        }
        isWall = true;
      }
      view.wallNormal = colInfo.wallNrm;
    }
    if (isLeft && (mask & FLOOR_MASK)) {
      EGG::Vector3f diff;
      setSub(diff, player->getPos(), position);
      if (length(diff) > 100.0f) {
        EGG::Vector3f direction = mForward;
        if (!isBack) {
          negate(direction);
        }
        view.floorPitchTarget = getAngle(direction, RKSystem_ey);
        *hasFloor = true;
      }
    }
  }
  if (!isWall && !isLeft) {
    Field::SoftWallColInfo softWall;
    Field::CourseModel::spInstance->setSoftWallColInfo(&softWall);
    if (Field::CourseModel::spInstance->checkSphereFullPush(
            position, center, KCL_TYPE_BIT(Field::COL_TYPE_WEAK_WALL), &colInfo, &mask, radius,
            0) &&
        isNonNegative(softWall.dist)) {
      f32 angle = getAngle(softWall.fnrm, side) - 1.5707964f;
      view.wallYawTarget = angle;
      EGG::Vector3f normal;
      setCrossFast(normal, side, softWall.fnrm);
      if (dot(normal, mPlayerUp) < 0.0f) {
        view.wallYawTarget = -angle;
      }
      isWall = true;
      *hasSoftWall = isWall;
    }
  }
  return isWall;
}

void RaceCamera::calcCollision(View& view, KartObjectProxy* player,
                               const EGG::Vector3f& direction, bool isBack) {
  EGG::Vector3f push = lbl_802A4100;
  view.isTouchingWall = false;
  Field::ColInfo colInfo;
  u32 mask = 0;
  f32 radius = isBack ? 140.0f : 80.0f;
  EGG::Vector3f normal;
  EGG::Vector3f unused = lbl_802A4100;
  dot(unused, direction);
  bool isWall = false;
  bool isFloor = false;
  bool isSteep = false;
  countDown(view.collisionTimer);
  view.isBehindWall = 0;
  if (!player->kartState()->on(Kart::KART_FLAG_IN_CANNON) &&
      !player->kartState()->on(Kart::KART_FLAG_AFTER_CANNON) &&
      Field::CourseModel::spInstance->checkSphereFullPush(
          view.position, view.collisionPosition, COLLISION_MASK, &colInfo, &mask, radius, 0)) {
    push = colInfo.tangentOff;
    setAdd(view.collisionPosition, view.position, push);
    u32 isOutside = getOutsideTypes(mask);
    u32 types = mask;
    if (!isOutside) {
      if (player->kartState()->on(Kart::KART_FLAG_OVER_ZIPPER)) {
        if (types & WALL_MASK) {
          if (!isSmall(view.lastWallNormal)) {
            EGG::Vector3f edge;
            setCrossFast(edge, colInfo.wallNrm, view.lastWallNormal);
            EGG::Vector3f edgeDirection;
            setCrossProduct(edgeDirection, player->kartHalfPipe()->launchBodyUp(), edge);
            if (dot(edgeDirection, player->kartHalfPipe()->launchDir()) > 0.0f) {
              f32 change = 1.0f - dot(colInfo.wallNrm, view.lastWallNormal);
              clamp(change, 0.0f, 1.0f);
              if (change > 0.01f) {
                view.isTurning = true;
              }
              if (view.isTurning) {
                view.collisionRate += 0.03f;
                clampMax(view.collisionRate, 0.8f);
              }
            }
          }
          view.lastWallNormal = colInfo.wallNrm;
        }
        approach(view.position, view.collisionPosition, view.collisionRate);
      } else {
        bool isIgnored = false;
        if (RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0x22 &&
            RaceManager::spInstance->timer < 345) {
          isIgnored = true;
        }
        if ((types & WALL_MASK) && !isIgnored) {
          normal = colInfo.wallNrm;
          view.isTouchingWall = true;
          EGG::Vector3f pushDirection = push;
          if (pushDirection.normalise() > 0.0f) {
            bool isSteepWall = dot(normal, RKSystem_ey) < -0.3f;
            if (isSteepWall) {
              isSteep = true;
            }
            if (!isSteepWall) {
              isWall = true;
            }
            if (dot(pushDirection, direction) < 0.3f) {
              if (player->getVehicleSpeed() > 50.0f ||
                  player->kartState()->on(Kart::KART_FLAG_HOPPING)) {
                view.collisionTimer = 5;
              } else if (player->kartState()->on(57) &&
                         nw4r::math::FAbs(player->kartStateReload()->stickX()) > 0.0f) {
                EGG::Vector3f point = view.collisionPosition;
                addScaled(point, normal, -radius);
                RKPlane plane(point, normal);
                if (plane.isBehind(player->getPos())) {
                  view.isBehindWall = 1;
                }
              }
            }
          }
        }
        if (mask & FLOOR_MASK) {
          isFloor = true;
        }
      }
    }
  } else {
    view.collisionPosition = view.position;
  }

  if (!player->kartState()->on(Kart::KART_FLAG_OVER_ZIPPER)) {
    view.lastWallNormal = lbl_802A4100;
    view.collisionRate = 0.1f;
    view.isTurning = false;
  }
  limitHeight(view);
  bool isOnlyFloor = false;
  if ((isFloor || isSteep) && !isWall) {
    isOnlyFloor = true;
  }
  if (isFloor || isSteep ||
      (view.floorTimer <= 0 &&
       (isOnlyFloor || (!view.isSqueezed && isWall && view.collisionTimer == 0)))) {
    add(view.position, push);
  }
  if (view.floorTimer > 0) {
    const EGG::Vector3f& playerPosition = player->getPos();
    view.collisionPosition.x = playerPosition.x;
    view.collisionPosition.y = playerPosition.y;
    view.collisionPosition.z = playerPosition.z;
  }
  if (isWall && view.collisionTimer <= 0) {
    EGG::Vector3f right;
    setCrossProduct(right, mPlayerUp, normal);
    f32 sign = 1.0f;
    if (dot(right, mForward) < 0.0f) {
      sign = -1.0f;
    }
    f32 cosine = nw4r::math::FAbs(dot(normal, player->kartMove()->lastDir()));
    if (isBack) {
      sign *= -1.0f;
    }
    view.yaw += cosine * (0.06f * sign);
    view.yaw *= 0.6f + 0.3f * cosine;
  } else {
    view.yaw *= 0.97f;
  }
}

void RaceCamera::limitHeight(View& view) {
  if (RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0x1f) {
    if (view.position.y < 3050.0f) {
      view.position.y = view.collisionPosition.y = 3050.0f;
    }
  }
}

void RaceCamera::limitHeight() {
  if (RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0x1f) {
    if (mPosition.y < 3050.0f) {
      mPosition.y = 3050.0f;
    }
  }
}

void RaceCamera::calcAutoCameraInput() {
  if (UI::SectionMgr::sInstance->mCurSection->mIsPaused) {
    return;
  }
  System::KPadDirector* padDirector = System::KPadDirector::spInstance;
  if (padDirector->mPlayers[0].mUIInputState.mButtons & 0x100 &
      ~padDirector->mPlayers[0].mPrevUIPInputState.mButtons) {
    if (((RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
              RaceConfig::Settings::GAMEMODE_TIME_TRIAL ||
          RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
              RaceConfig::Settings::GAMEMODE_GRAND_PRIX) &&
         RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
             RaceConfig::Settings::CAMERA_MODE_REPLAY) ||
        CameraManager::spInstance->isLiveView() ||
        RaceConfig::spInstance->isTimeAttackReplay()) {
      mIsAutoCameraDisabled = ~mIsAutoCameraDisabled;
    }
  }
}

void RaceCamera::calcLookBack(KartObjectProxy* player) {
  if ((player->getInput().currentInputState.mButtons & 0x20) &&
      RaceManager::spInstance->isAtLeastStage(System::RACE) &&
      !player->kartState()->on(Kart::KART_FLAG_BEFORE_RESPAWN) &&
      !(player->kartState()->field(2) & 0x6000)) {
    mFlags |= FLAG_LOOKING_BACK;
    void* jugemManager = lbl_1_bss_51D8;
    JugemManager_setVisible(jugemManager, player->getPlayerIdx(), false);
  } else {
    mFlags &= ~FLAG_LOOKING_BACK;
    void* jugemManager = lbl_1_bss_51D8;
    JugemManager_setVisible(jugemManager, player->getPlayerIdx(), true);
  }
}

void RaceCamera::applyOffset() {
  if (mFlags & FLAG_LOOKING_BACK) {
    mPosition = mBackView.position;
    add(mTarget, mBackTargetOffset);
    addScaled(mTarget, mPlayerUp, mBackView.lookOffset.y);
  } else {
    addScaled(mTarget, mPlayerUp, mFrontView.lookOffset.y);
  }
}

void RaceCamera::rumble(s32 id, f32 strength) {
  if (id != System::KPad::NO_RUMBLE && strength > 0.0f) {
    fn_1_80068(Kart::KartObjectManager::spInstance->getObject(mPlayerId), id, true, strength);
  }
}

void RaceCamera::startShake(s32 type, s32 range, s32 rumbleId, f32 distanceSquared,
                            f32 clipDistance) {
  f32 strength = mShaker->start(type, range, distanceSquared, clipDistance);
  rumble(rumbleId, strength);
}

void RaceCamera::startShake(s32 type, s32 rumbleId, f32 strength) {
  mShaker->start(type, strength);
  rumble(rumbleId, strength);
}

void RaceCamera::startWeakShake(f32 strength) { mShaker->startWeak(strength); }

void RaceCamera::resetShake() { mShaker->reset(); }

bool RaceCamera::hasOpeningPanEnded() const { return mOpeningPan->hasEnded(); }

void RaceCamera::getViewMatrixAt(EGG::Matrix34f& mtx, EGG::Vector3f* position, f32 t) {
  EGG::LookAtCamera camera;
  setLerp(camera.mPosition, mPosition, mTarget, t);
  if (position != nullptr) {
    position->x = camera.mPosition.x;
    position->y = camera.mPosition.y;
    position->z = camera.mPosition.z;
  }
  camera.mTarget.x = mTarget.x;
  camera.mTarget.y = mTarget.y;
  camera.mTarget.z = mTarget.z;
  camera.mUp.x = mUp.x;
  camera.mUp.y = mUp.y;
  camera.mUp.z = mUp.z;
  camera.doUpdateMatrix();
  mtx.copyFrom(camera.mViewMatrix);
}

void RaceCamera::startRespawn() {
  mFlags |= FLAG_200;
  mRespawnTimer = 60;
}

void RaceCamera::calcRespawn() {
  if (mFlags & FLAG_200) {
    if (countDown(mRespawnTimer)) {
      mFlags &= ~FLAG_200;
    }
  }
}

void RaceCamera::resetDistance() { mSmoothedTargetHeight = 100.0f; }

void BCPInfo::load(BCP* bcp) {
  _00 = bcp->_00;
  pointCount = bcp->pointCount;
  speed = bcp->speed;
  scale.x = bcp->scale.x;
  scale.y = bcp->scale.y;
  scale.z = bcp->scale.z;
  rotation.x = bcp->rotation.x;
  rotation.y = bcp->rotation.y;
  rotation.z = bcp->rotation.z;
  translation.x = bcp->translation.x;
  translation.y = bcp->translation.y;
  translation.z = bcp->translation.z;
  points = bcp->points;
  speeds = bcp->speeds;
}

OpeningPan::OpeningPan(RaceCamera* camera, BCP* bcp) : mCamera(camera), mRail(nullptr) {
  load(bcp);
}

void OpeningPan::load(BCP* bcp) {
  if (bcp != nullptr) {
    mInfo.load(bcp);
  } else {
    mInfo.pointCount = 16;
    mInfo.speed = 0.2f;
    mInfo.points = new EGG::Vector3f[mInfo.pointCount];
    mInfo.speeds = new f32[mInfo.pointCount];
    mInfo.scale.set(1.0f);
    mInfo.rotation.set(0.0f);
    mInfo.translation.set(0.0f);
    EGG::Vector3f point(0.0f, 200.0f, 2000.0f);
    for (u32 i = 0; i < mInfo.pointCount; i++) {
      point.z -= 200.0f;
      mInfo.points[i] = point;
      mInfo.speeds[i] = 20.0f;
    }
  }
  mWorldPoints = new EGG::Vector3f[16];
}

void OpeningPan::init() {
  mFlags = 0;
  EGG::Vector3f position, rotation;
  Raceinfo_getInitialPosAndRotForPlayer(RaceManager::spInstance, &position, &rotation,
                                        mCamera->getPlayerId());
  EGG::Vector3f angles = rotation;
  angles.x = DEG2RAD(rotation.x);
  angles.y = DEG2RAD(rotation.y);
  angles.z = DEG2RAD(rotation.z);
  mPlayerMatrix.makeRT(angles, position);
  mRailIdx = Field::RailManager::sInstance->addRail(mWorldPoints, mInfo.pointCount, 1, true,
                                                    mInfo.speed);
  mRail = Field::RailManager::sInstance->getRailInterpolator(mRailIdx, 0);
  restart();
  calcWorldPoints();
  Field::RailManager::sInstance->setRailPoints(mRailIdx, mWorldPoints, mInfo.pointCount,
                                               mInfo.speed);
  mFlags |= FLAG_READY;
  if (RaceConfig::spInstance->mRaceScenario.mSettings.getCameraMode() ==
      RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_NO_INTRO) {
    mFlags |= FLAG_RUNNING;
  }
}

void OpeningPan::restart() {
  mRail->init(0, 0.0f);
  mRail->mStopAtEnd = true;
  mFrame = 0;
  mFovY = 55.0f;
  mCamera->resetDistance();
}

void OpeningPan::calc(bool isAutoCamera) {
  if (mFlags & FLAG_READY) {
    s32 status = Field::RailInterpolator::STATUS_IN_PROGRESS;
    if (!(mFlags & FLAG_ENDING)) {
      s32 idx = mRail->getCurPointIdx();
      s32 nextIdx = mRail->getNextPointIdx();
      mRail->setSpeed(mInfo.speeds[idx] +
                      (mInfo.speeds[nextIdx] - mInfo.speeds[idx]) * mRail->getSegmentT());
      status = mRail->calc();
    }
    if (status == Field::RailInterpolator::STATUS_RAIL_END) {
      mFlags |= FLAG_ENDING;
    }
    if (mFrame >= 170) {
      mFlags |= FLAG_ENDED;
      mFlags &= ~(FLAG_READY | FLAG_RUNNING);
    } else {
      mFrame++;
    }
  }
  if (!RaceManager::spInstance->isAtLeastStage(System::RACE)) {
    calcLastPoint();
    Field::RailManager::sInstance->setRailPoints(mRailIdx, mWorldPoints, mInfo.pointCount,
                                                 mInfo.speed);
  }
  if (!isAutoCamera && (mFlags & FLAG_RUNNING)) {
    mCamera->mCamera->mPosition = mRail->getCurPos();
    mCamera->mCamera->mTarget = mCamera->mViewTarget;
    approach(mFovY, mCamera->mParams->fovY, 0.07f);
    mCamera->mScreen->setFovY(mFovY);
  }
}

void OpeningPan::setPoint(s32 idx, const EGG::Vector3f& point) { mInfo.points[idx] = point; }

void OpeningPan::setSpeed(s32 idx, f32 speed) { mInfo.speeds[idx] = speed; }

EGG::Vector3f& OpeningPan::getPoint(s32 idx) { return mInfo.points[idx]; }

EGG::Vector3f& OpeningPan::getWorldPoint(s32 idx) { return mWorldPoints[idx]; }

f32 OpeningPan::getSpeed(s32 idx) { return mInfo.speeds[idx]; }

void OpeningPan::calcWorldPoints() {
  calcMatrix();
  transformPoints();
}

void OpeningPan::calcMatrix() {
  EGG::Vector3f angles(DEG2RAD(mInfo.rotation.x), DEG2RAD(mInfo.rotation.y),
                       DEG2RAD(mInfo.rotation.z));
  mMatrix.makeSRT(mInfo.scale, angles, mInfo.translation);
}

// Keep one base address for all three component stores in the point loop.
#pragma push
#pragma opt_common_subs off
void OpeningPan::transformPoints() {
  EGG::Matrix34f mtx;
  mPlayerMatrix.multiplyTo(mMatrix, mtx);
  for (u32 i = 0; i < mInfo.pointCount; i++) {
    mWorldPoints[i] = mtx.multVector(mInfo.points[i]);
  }
  calcLastPoint();
}
#pragma pop

void OpeningPan::calcLastPoint() {
  mWorldPoints[mInfo.pointCount - 1] = mCamera->mViewPosition;
}

void BattleCamera::calcCollision(View& view, KartObjectProxy* player,
                                 const EGG::Vector3f& direction, bool isBack) {
  EGG::Vector3f push = lbl_802A4100;
  bool isWall = false;
  bool isSteep = false;
  bool isFloor = false;
  bool isSteepFloor = false;
  view.isTouchingWall = false;
  Field::ColInfo colInfo;
  u32 mask = 0;
  f32 radius = 60.0f;
  EGG::Vector3f normal;
  EGG::Vector3f unused = lbl_802A4100;
  dot(unused, direction);
  countDown(view.collisionTimer);
  view.isBehindWall = 0;
  if (!player->kartState()->on(Kart::KART_FLAG_IN_CANNON) &&
      !player->kartState()->on(Kart::KART_FLAG_AFTER_CANNON) &&
      Field::CourseModel::spInstance->checkSphereFullPush(
          view.position, view.collisionPosition, COLLISION_MASK, &colInfo, &mask, radius, 0)) {
    push = colInfo.tangentOff;
    setAdd(view.collisionPosition, view.position, push);
    u32 isOutside = getOutsideTypes(mask);
    u32 types = mask;
    if (!isOutside) {
      if (player->kartState()->on(Kart::KART_FLAG_OVER_ZIPPER)) {
        approach(view.position, view.collisionPosition, 0.1f);
      } else {
        bool isIgnored = false;
        if (RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0x22 &&
            RaceManager::spInstance->timer < 345) {
          isIgnored = true;
        }
        if ((types & WALL_MASK) && !isIgnored) {
          normal = colInfo.wallNrm;
          view.isTouchingWall = true;
          EGG::Vector3f pushDirection = push;
          if (pushDirection.normalise() > 0.0f) {
            bool isSteepWall = dot(normal, RKSystem_ey) < -0.1f;
            if (isSteepWall) {
              isSteep = true;
            }
            if (!isSteepWall) {
              isWall = true;
            }
            if (dot(pushDirection, direction) < 0.3f) {
              if (player->getVehicleSpeed() > 50.0f ||
                  player->kartState()->on(Kart::KART_FLAG_HOPPING)) {
                view.collisionTimer = 5;
              } else if (player->kartState()->on(57) &&
                         nw4r::math::FAbs(player->kartStateReload()->stickX()) > 0.0f) {
                EGG::Vector3f point = view.collisionPosition;
                addScaled(point, normal, -radius);
                RKPlane plane(point, normal);
                if (plane.isBehind(player->getPos())) {
                  view.isBehindWall = 1;
                }
              }
            }
          }
        }
        if (mask & FLOOR_MASK) {
          bool isSideFloor = false;
          if (RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0x21 &&
              getHeightAbove(view.position, player->getPos()) > 370.0f) {
            bool isCeiling = dot(view.wallNormal, RKSystem_ey) < -0.95f;
            if (isCeiling) {
              isSideFloor = true;
            }
            if (!isCeiling) {
              isSteepFloor = true;
            }
          }
          if (!isSideFloor) {
            add(view.position, push);
          }
          isFloor = true;
        }
      }
    }
  } else {
    view.collisionPosition = view.position;
  }

  bool isOnSteepWall = false;
  if (nw4r::math::FAbs(player->getVehicleSpeed()) < 30.0f &&
      nw4r::math::FAbs(dot(PlayerPointers_getMalCol2(player), RKSystem_ey)) < 0.45f &&
      nw4r::math::FAbs(dot(KartObjectProxy_getBodyMatCol0(player), RKSystem_ey)) < 0.45f) {
    isOnSteepWall = true;
  }
  if (!player->kartState()->on(57)) {
    view.isOnSteepWall = isOnSteepWall;
  } else {
    isOnSteepWall = view.isOnSteepWall;
  }

  if (isWall && isOnSteepWall) {
    EGG::Vector3f viewDirection;
    viewDirection.x = mViewTarget.x - view.position.x;
    viewDirection.y = mViewTarget.y - view.position.y;
    viewDirection.z = mViewTarget.z - view.position.z;
    viewDirection.normalise();
    EGG::Vector3f offset = push;
    EGG::Vector3f point;
    setAdd(point, view.position, offset);
    EGG::Vector3f pushDirection = push;
    f32 change = 0.0f;
    if (!isSmall(pushDirection)) {
      pushDirection.normalise();
      RKPlane plane(point, pushDirection);
      EGG::Vector3f hit;
      if (plane.intersectSegment(hit, mViewTarget, view.position)) {
        EGG::Vector3f diff;
        setSub(diff, view.position, hit);
        change = length(diff);
      }
    }
    approach(view.distance, view.distance - change, 0.8f);
    clamp(view.distance, 100.0f, mParams->distance);
    setAddScaled(view.position, mViewTarget, viewDirection, -view.distance);
    approach(view.distance, mParams->distance, 0.05f);
    view.yaw *= 0.97f;
  } else {
    if (isSteepFloor) {
      view.distance -= 15.0f;
      clampMin(view.distance, 100.0f);
    } else {
      approach(view.distance, mParams->distance, 0.05f);
    }
    bool isOnlySteep = false;
    if (isSteep && !isWall) {
      isOnlySteep = true;
    }
    if (!isFloor && view.floorTimer <= 0 &&
        (isOnlySteep ||
         (!view.isSqueezed && (isSteep || isWall) && view.collisionTimer == 0))) {
      add(view.position, push);
    }
    if (isWall && view.collisionTimer <= 0) {
      EGG::Vector3f right;
      setCrossProduct(right, mPlayerUp, normal);
      f32 sign = 1.0f;
      if (dot(right, mForward) < 0.0f) {
        sign = -1.0f;
      }
      f32 cosine = nw4r::math::FAbs(dot(normal, player->kartMove()->lastDir()));
      if (isBack) {
        sign *= -1.0f;
      }
      view.yaw += cosine * (0.06f * sign);
      view.yaw *= 0.6f + 0.3f * cosine;
    } else {
      view.yaw *= 0.97f;
    }
  }

  if (view.distance > 10.0f) {
    f32 ratio = mParams->distance / view.distance;
    u8 idx = PlayerPointers_isBike(player) * 3 + player->kartStats()->weightClass;
    const CloseOffset& closeOffset = sCloseOffsets[idx];
    if (ratio > 1.2f) {
      if (player->kartState()->on(Kart::KART_FLAG_MEGA)) {
        approach(view.lookOffset.z, ratio * closeOffset.megaTarget, 0.3f);
      } else {
        approach(view.lookOffset.z, 0.0f, 0.2f);
      }
    } else {
      approach(view.lookOffset.z, 0.0f, 0.2f);
    }
    if (ratio > 3.0f) {
      view.lookOffset.x = ratio * closeOffset.up;
      view.lookOffset.y = ratio * closeOffset.target;
    } else {
      approach(view.lookOffset.x, 0.0f, 0.2f);
      approach(view.lookOffset.y, 0.0f, 0.2f);
    }
  } else {
    approach(view.lookOffset.x, 0.0f, 0.2f);
    approach(view.lookOffset.y, 0.0f, 0.2f);
    approach(view.lookOffset.z, 0.0f, 0.2f);
  }
}

template <>
EGG::TDisposer<CameraManager>::~TDisposer() {
  CameraManager::destroyInstance();
}

CameraManager* CameraManager::createInstance() {
  if (spInstance == nullptr) {
    spInstance = new CameraManager();
  }
  return spInstance;
}

void CameraManager::destroyInstance() {
  if (spInstance != nullptr) {
    CameraManager* instance = spInstance;
    spInstance = nullptr;
    delete instance;
  }
}

inline bool hasFourScreens() {
  return RaceConfig::spInstance->mRaceScenario.mHudCount2 == 4 && lbl_1_data_2020 == 4;
}

inline bool hasThreePlayers() {
  return hasFourScreens() && RaceConfig::spInstance->mRaceScenario.mLocalPlayerCount == 3;
}

CameraManager::CameraManager()
    : mHasDemoEnded(false), mFocusedIdx(0), mExtraScreenFrame(0), mExtraScreenIdx(0) {
  mIsLiveView = RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
                RaceConfig::Settings::CAMERA_MODE_LIVE_VIEW;
  mHasExtraScreen = hasThreePlayers();
  CameraLink::setCallback(this);
  mScreenCount = mCameraCount = lbl_1_data_2020;
  if (mIsLiveView) {
    mCameraCount = RaceConfig::spInstance->mRaceScenario.mPlayerCount;
  } else if (mHasExtraScreen) {
    mScreenCount = 3;
    mCameraCount = 6;
  }
  mCameras = new RaceCamera*[mCameraCount];
  mSortedCameras = new RaceCamera*[mCameraCount];

  const char* filename = "race_camera.bcp";
  if (isBattle(RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode)) {
    filename = "battle_camera.bcp";
  } else if (RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
                 RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
             (s32)RaceConfig::spInstance->mRaceScenario.mCompetitionSettings.cameraAngle == 7) {
    filename = "mission_camera.bcp";
  }
  mOpeningPan = static_cast<BCP*>(
      System::ResourceManager::spInstance.nonvol->getFile(0, filename, nullptr));
  if (mOpeningPan == nullptr) {
    mOpeningPan = static_cast<BCP*>(
        System::ResourceManager::spInstance.nonvol->getFile(0, "start_camera.bcp", nullptr));
  }

  if (mIsLiveView) {
    for (u8 i = 0; i < mCameraCount; i++) {
      createCamera(i, i, 0, i == 0, false);
    }
  } else if (mHasExtraScreen) {
    for (u8 i = 0; i < 3; i++) {
      createCamera(i, RaceConfig::spInstance->getHudPlayerId(i), i, true, false);
    }
    for (u8 i = 0; i < 3; i++) {
      createCamera(i + 3, RaceConfig::spInstance->getHudPlayerId(i), 3, i == 0, true);
    }
  } else {
    for (u8 i = 0; i < mCameraCount; i++) {
      createCamera(i, RaceConfig::spInstance->getHudPlayerId(i), i, true, false);
    }
  }

  mIsAwardWin = false;
  if (RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
      RaceConfig::Settings::GAMEMODE_AWARDS) {
    mIsAwardWin = RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode !=
                  RaceConfig::Settings::CAMERA_MODE_LOSS;
    RKAwardDemoCamera::createInstance();
    RKAwardDemoCamera::spInstance->load(mIsAwardWin);
  }
  mScreenEffects = new ScreenEffects(lbl_1_data_2020);
}

CameraManager::~CameraManager() { RKAwardDemoCamera::destroyInstance(); }

void CameraManager::createCamera(u8 idx, u8 playerId, s32 screenIdx, bool isMain, bool isCopy) {
  RaceCamera* camera;
  if (isBattle(*RaceConfig::spInstance)) {
    camera = new BattleCamera(playerId, lbl_1_bss_4188.getCameraScreen(screenIdx),
                              isMain ? mOpeningPan : nullptr, isCopy);
  } else {
    camera = new RaceCamera(playerId, lbl_1_bss_4188.getCameraScreen(screenIdx),
                            isMain ? mOpeningPan : nullptr, isCopy);
  }
  if (isMain) {
    camera->show();
  }
  if (!isMain) {
    camera->mIsFocused = false;
  }
  mCameras[idx] = camera;
  mSortedCameras[idx] = camera;
}

bool CameraManager::haveOpeningPansEnded() const {
  s32 count = 0;
  for (s32 i = 0; i < mScreenCount; i++) {
    if (mSortedCameras[i]->hasOpeningPanEnded()) {
      count++;
    }
  }
  return count == mScreenCount;
}

void CameraManager::onCalc() {
  if (RKAwardDemoCamera::spInstance != nullptr) {
    RKAwardDemoCamera::spInstance->calc(CameraLink::sPaused);
  }
  if (!(System::GameScene::sStateFlags & 1)) {
    ScreenEffects_update(mScreenEffects);
  }
  RaceHUD_updateRaceBalloons();
}

inline f32 getClipDistance(ClipInfo* clipInfo, s32 screenIdx) {
  return nw4r::math::FAbs(fn_1_277950(clipInfo, screenIdx));
}

inline f32 getDistanceSquared(ClipInfo* clipInfo, s32 screenIdx) {
  return clipInfo->mCameraDistanceSquared[screenIdx];
}

void CameraManager::startShake(ClipInfo* clipInfo, s32 type, s32 range, s32 rumbleId) {
  if (spInstance->mIsLiveView) {
    return;
  }
  if (clipInfo->isHidden()) {
    return;
  }
  for (s32 i = 0; i < mScreenCount; i++) {
    RaceCamera* camera = getCameraOnScreen(i);
    f32 clipDistance = getClipDistance(clipInfo, camera->mScreen->mIdx);
    camera->startShake(type, range, rumbleId,
                       getDistanceSquared(clipInfo, camera->mScreen->mIdx), clipDistance);
  }
}

void CameraManager::startShake(s32 type, s32 rumbleId, f32 strength) {
  if (spInstance->mIsLiveView) {
    return;
  }
  for (s32 i = 0; i < mScreenCount; i++) {
    RaceCamera* camera = mSortedCameras[i];
    camera->startShake(type, rumbleId, strength);
  }
}

void CameraManager::calcExtraScreen() {
  if (!mHasExtraScreen) {
    return;
  }
  if (++mExtraScreenFrame > 600) {
    mCameras[mExtraScreenIdx + 3]->mIsFocused = false;
    mExtraScreenFrame = 0;
    if (++mExtraScreenIdx >= 3) {
      mExtraScreenIdx = 0;
    }
    s16 idx = mExtraScreenIdx + 3;
    mCameras[idx]->show();
    mCameras[idx]->mIsFocused = true;
    mSortedCameras[3] = mCameras[idx];
  }
}

void CameraManager::setFocusedCamera(u8 idx) {
  mCameras[mFocusedIdx]->mIsFocused = false;
  mCameras[idx]->mIsFocused = true;
  mCameras[idx]->show();
  mSortedCameras[0] = mCameras[idx];
  mFocusedIdx = idx;
}

inline f32 squareRoot(f32 x) {
  if (!(x >= 0.0f)) {
    VWarning(lbl_1_data_2B24, 0x273, lbl_1_data_2B00);
  }
  return x <= 0.0f ? 0.0f : x * FrSqrt(x);
}

f32 CameraShaker::start(const CameraShakeParams* params, const CameraShakeRange* range,
                        f32 distanceSquared, f32 clipDistance) {
  f32 strength = 0.0f;
  f32 distance = squareRoot(distanceSquared);
  if (distance > range->far || clipDistance > range->maxClipDistance) {
    return strength;
  }
  strength = distance <= range->near
                     ? 1.0f
                     : 1.0f - (distance - range->near) / (range->far - range->near);
  start(params, strength);
  return strength;
}

f32 CameraShaker::start(const CameraShakeParams* params, f32 strength) {
  mHorizontal.start(&params[0], strength);
  mVertical.start(&params[1], strength);
  return strength;
}

f32 CameraShaker::start(s32 type, s32 range, f32 distanceSquared, f32 clipDistance) {
  return start(sShakes[type], &sShakeRanges[range], distanceSquared, clipDistance);
}

f32 CameraShaker::start(s32 type, f32 strength) { return start(sShakes[type], strength); }

void CameraShaker::startWeak(f32 strength) { start(sWeakShake, strength); }

void CameraShaker::reset() {
  mHorizontal.reset();
  mVertical.reset();
}

void CameraShaker::calc() {
  mHorizontal.calc();
  mVertical.calc();
}

void CameraShake::start(const CameraShakeParams* params, f32 strength) {
  mParams = params;
  mStrength += mParams->strength * strength;
  clampMax(mStrength, mParams->strength);
  mIsActive = true;
}

void CameraShake::reset() {
  mIsActive = false;
  mStrength = 0.0f;
  mPhase = 0.0f;
  mDirection = 1.0f;
  mOffset = 0.0f;
}

void CameraShake::calc() {
  if (!mIsActive) {
    return;
  }
  mPhase += mParams->speed * mDirection;
  if (mPhase > 1.0f) {
    f32 rest = 1.0f - mPhase;
    mDirection *= -1.0f;
    mPhase = 1.0f + rest;
  } else if (mPhase < -1.0f) {
    mDirection *= -1.0f;
    mPhase = -1.0f + -(1.0f + mPhase);
  }
  mStrength = mStrength * mParams->decay - 0.001f;
  mOffset = mPhase * mStrength;
  if (mStrength <= 0.0f) {
    mOffset = 0.0f;
    mIsActive = false;
  }
}

void CameraManager::changeFocusedCamera(u8 idx) { spInstance->setFocusedCamera(idx); }
