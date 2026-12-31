// Class names, RaceCamera, OpeningPan and the file formats from Pulsar (MIT, Copyright (c) 2023
// MelgMKW), MarioKartWii/3D/Camera/RaceCamera.hpp and CameraBinaries.hpp
#pragma once

#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggQuat.hpp>
#include <egg/math/eggVector.hpp>

#include "camera/CameraLink.hpp"

class AutoCameraMover;
class OpeningPan;

namespace Kart {
class KartObjectProxy;
}

namespace Field {
class RailInterpolator;
}

//! One entry of kartCameraParam.bin
struct CameraParams {
  f32 fovY;
  f32 distance;
  f32 height;
  f32 targetHeight;
};

//! Content of a .bcp file
struct BCP {
  u32 _00;
  u16 pointCount;
  f32 speed;
  EGG::Vector3f scale;
  EGG::Vector3f rotation;
  EGG::Vector3f translation;
  EGG::Vector3f points[16];
  f32 speeds[16];
};

struct BCPInfo {
  void load(BCP* bcp) NEVER_INLINE;

  u32 _00;
  u16 pointCount;            // 0x04
  f32 speed;                 // 0x08
  EGG::Vector3f scale;       // 0x0c
  EGG::Vector3f rotation;    // 0x18
  EGG::Vector3f translation; // 0x24
  EGG::Vector3f* points;     // 0x30
  f32* speeds;               // 0x34
};
static_assert(sizeof(BCPInfo) == 0x38);

struct CameraShakeParams {
  f32 strength;
  f32 speed;
  f32 decay;
};

//! How far away a shake can be felt
struct CameraShakeRange {
  f32 near;
  f32 far;
  f32 maxClipDistance;
};

//! A swinging motion along one axis that fades out
class CameraShake {
public:
  CameraShake() : mDirection(1.0f) {}

  void start(const CameraShakeParams* params, f32 strength);
  void reset();
  void calc();

  bool mIsActive;                   // 0x00
  f32 mPhase;                       // 0x04
  f32 mStrength;                    // 0x08
  f32 mDirection;                   // 0x0c
  f32 mOffset;                      // 0x10
  const CameraShakeParams* mParams; // 0x14
  u8 _18[0x1c - 0x18];
};
static_assert(sizeof(CameraShake) == 0x1c);

class CameraShaker {
public:
  f32 start(const CameraShakeParams* params, const CameraShakeRange* range, f32 distanceSquared,
            f32 clipDistance);
  f32 start(const CameraShakeParams* params, f32 strength);
  f32 start(s32 type, s32 range, f32 distanceSquared, f32 clipDistance);
  f32 start(s32 type, f32 strength);
  void startWeak(f32 strength);
  void reset();
  void calc();

  CameraShake mHorizontal; // 0x00
  CameraShake mVertical;   // 0x1c
};
static_assert(sizeof(CameraShaker) == 0x38);

//! The camera that follows a player
class RaceCamera : public EGG::LookAtCamera, public CameraLink {
public:
  enum Flag {
    FLAG_EXPLOSION = 0x1,
    FLAG_2 = 0x2,
    FLAG_AUTO_CAMERA = 0x4,
    FLAG_FIXED = 0x8,
    FLAG_FIXED_TARGET = 0x10,
    FLAG_LOOKING_BACK = 0x20,
    FLAG_FOLLOW_TARGET = 0x40,
    FLAG_100 = 0x100,
    FLAG_200 = 0x200,
    FLAG_400 = 0x400,
    FLAG_800 = 0x800,
  };

  //! The camera position on one side of the player
  struct View {
    void init();

    EGG::Vector3f position;           // 0x00
    EGG::Vector3f lastPosition;       // 0x0c
    f32 halfPipeDistance;             // 0x18
    f32 slopeRate;                    // 0x1c
    f32 smoothedY;                    // 0x20
    u8 _24[0x28 - 0x24];
    bool isTouchingWall;              // 0x28
    EGG::Vector3f offset;             // 0x2c
    EGG::Vector3f collisionPosition;  // 0x38
    f32 halfPipeOffset;               // 0x44
    f32 halfPipeOffsetTarget;         // 0x48
    f32 distance;                     // 0x4c
    EGG::Vector3f direction;          // 0x50
    f32 yaw;                          // 0x5c
    f32 pitch;                        // 0x60
    s16 collisionTimer;               // 0x64
    u8 _66[0x6c - 0x66];
    s32 isBehindWall;                 // 0x6c
    f32 rightAngle;                   // 0x70
    f32 leftAngle;                    // 0x74
    f32 wallYaw;                      // 0x78
    f32 floorPitch;                   // 0x7c
    f32 wallYawTarget;                // 0x80
    f32 floorPitchTarget;             // 0x84
    EGG::Vector3f wallNormal;         // 0x88
    s16 rightTimer;                   // 0x94
    s16 leftTimer;                    // 0x96
    s16 floorTimer;                   // 0x98
    EGG::Vector3f lookOffset;         // 0x9c
    bool isSqueezed;                  // 0xa8
    EGG::Vector3f lastPlayerPosition; // 0xac
    EGG::Vector3f lastWallNormal;     // 0xb8
    f32 collisionRate;                // 0xc4
    bool isTurning;                   // 0xc8
    bool isOnSteepWall;               // 0xc9
  };
  static_assert(sizeof(View) == 0xcc);

  RaceCamera(s8 playerId, GameScreen* screen, BCP* openingPan, bool isCopy);
  virtual ~RaceCamera() {}
  void init() override;
  void calc(bool isPaused) override;
  virtual void calcCollision(View& view, Kart::KartObjectProxy* player,
                             const EGG::Vector3f& direction, bool isBack);
  virtual void savePositions();

  const CameraParams* getParams() const;
  void calcDirection(Kart::KartObjectProxy* player, f32 rate);
  void calcTarget(View& view, Kart::KartObjectProxy* player, const EGG::Vector3f& playerPosition,
                  f32 rate, f32 slopeHeight, f32 heightRate);
  void calcRoll(Kart::KartObjectProxy* player);
  void calcExplosion();
  void calcView(View& view, bool isBack, Kart::KartObjectProxy* player,
                const EGG::Vector3f& playerPosition, f32 rate, f32 heightRate,
                f32 fastHeightRate);
  void calcUp(Kart::KartObjectProxy* player, bool isUpright, f32 rate);
  void calcPitch(View& view, Kart::KartObjectProxy* player, bool isBack);
  void calcHalfPipe(EGG::Vector3f& direction, Kart::KartObjectProxy* player,
                    const EGG::Vector3f& axis);
  bool isLandingInHalfPipe(Kart::KartObjectProxy* player);
  void reset();
  void setParams(const CameraParams* params);
  void initPlayer();
  void calcFov();
  void startBoost(f32 strength);
  void endBoost();
  void startExplosion();
  void endExplosion();
  void calcSideWalls(View& view, Kart::KartObjectProxy* player, bool isBack);
  bool getSidePosition(f32& angle, EGG::Vector3f& position, f32& viewAngle,
                       Kart::KartObjectProxy* player, u8 idx, s16 timer,
                       const EGG::Vector3f& center, const EGG::Vector3f& side,
                       const EGG::Vector3f& inside, bool isLeft);
  bool checkSide(View& view, Kart::KartObjectProxy* player, bool* hasFloor, bool* hasSoftWall,
                 const EGG::Vector3f& position, const EGG::Vector3f& side,
                 const EGG::Vector3f& center, bool isBack, bool isLeft);
  void limitHeight(View& view);
  void limitHeight();
  void calcAutoCameraInput();
  void calcLookBack(Kart::KartObjectProxy* player);
  void applyOffset();
  void rumble(s32 id, f32 strength);
  void startShake(s32 type, s32 range, s32 rumbleId, f32 distanceSquared, f32 clipDistance);
  void startShake(s32 type, s32 rumbleId, f32 strength);
  void startWeakShake(f32 strength);
  void resetShake();
  bool hasOpeningPanEnded() const;
  void getViewMatrixAt(EGG::Matrix34f& mtx, EGG::Vector3f* position, f32 t);
  void startRespawn();
  void calcRespawn();
  void resetDistance();

  bool isAnySet(u32 flags) const { return (mFlags & flags) != 0; }
  bool isLookingBack() const { return (mFlags & FLAG_LOOKING_BACK) != 0; }
  bool isAutoCamera() const { return (mFlags & FLAG_AUTO_CAMERA) != 0; }
  s8 getPlayerId() const { return mPlayerId; }
  void show() { mScreen->mCamera = mCamera; }

  s8 mPlayerId;                         // 0x9c
  EGG::Vector3f mViewPosition;          // 0xa0
  EGG::Vector3f mViewTarget;            // 0xac
  EGG::Vector3f mBackPositionOffset;    // 0xb8
  EGG::Vector3f mBackTargetOffset;      // 0xc4
  u8 _d0[0xdc - 0xd0];
  EGG::Vector3f mPlayerPosition;        // 0xdc
  u8 _e8[0xf4 - 0xe8];
  f32 mRoll;                            // 0xf4
  f32 _f8;                              // 0xf8
  f32 mHopPosY;                         // 0xfc
  u8 _100[0x104 - 0x100];
  f32 mSlopeHeight;                     // 0x104
  f32 mTargetHeight;                    // 0x108
  f32 mZipperHeight;                    // 0x10c
  f32 mZipperRoll;                      // 0x110
  u8 _114[0x118 - 0x114];
  f32 mHalfPipeRate;                    // 0x118
  f32 mFovY;                            // 0x11c
  f32 mAddedFovY;                       // 0x120
  f32 mFixedHeight;                     // 0x124
  f32 mFixedTargetHeight;               // 0x128
  EGG::Vector3f mForward;               // 0x12c
  EGG::Vector3f mPlayerUp;              // 0x138
  EGG::Vector3f mBackForward;           // 0x144
  EGG::Vector3f mSmoothedUp;            // 0x150
  EGG::Vector3f mLastUp;                // 0x15c
  EGG::Vector3f mUprightUp;             // 0x168
  f32 mUpRate;                          // 0x174
  EGG::Quatf mUpRotation;               // 0x178
  const CameraParams* mParams;          // 0x188
  AutoCameraMover* mAutoCameraMover;    // 0x18c
  f32 mExplosionRate;                   // 0x190
  s32 mExplosionFrame;                  // 0x194
  OpeningPan* mOpeningPan;              // 0x198
  View mFrontView;                      // 0x19c
  View mBackView;                       // 0x268
  u16 mFlags;                           // 0x334
  CameraShaker* mShaker;                // 0x338
  s16 mRespawnTimer;                    // 0x33c
  bool mIsFocused;                      // 0x33e
  u16 mIsAutoCameraDisabled;            // 0x340
  bool mIsCopy;                         // 0x342, shown on the screen for spectators
  f32 mSmoothedTargetHeight;            // 0x344
};
static_assert(sizeof(RaceCamera) == 0x348);

//! Moves the camera to its place behind the player before a race.
class OpeningPan {
public:
  enum Flag {
    FLAG_READY = 0x1,
    FLAG_RUNNING = 0x2,
    FLAG_ENDING = 0x4,
    FLAG_ENDED = 0x8,
  };

  OpeningPan(RaceCamera* camera, BCP* bcp);
  virtual ~OpeningPan() {}

  void load(BCP* bcp);
  void init();
  void restart();
  void calc(bool isAutoCamera);
  void setPoint(s32 idx, const EGG::Vector3f& point);
  void setSpeed(s32 idx, f32 speed);
  EGG::Vector3f& getPoint(s32 idx);
  EGG::Vector3f& getWorldPoint(s32 idx);
  f32 getSpeed(s32 idx);
  void calcWorldPoints();
  void calcMatrix();
  void transformPoints();
  void calcLastPoint();

  bool isRunning() const { return (mFlags & FLAG_RUNNING) != 0; }
  bool hasEnded() const { return (mFlags & FLAG_ENDED) != 0; }

  RaceCamera* mCamera;             // 0x04
  EGG::Vector3f* mWorldPoints;     // 0x08
  EGG::Matrix34f mMatrix;          // 0x0c
  EGG::Matrix34f mPlayerMatrix;    // 0x3c
  u16 mFlags;                      // 0x6c
  Field::RailInterpolator* mRail;  // 0x70
  s16 mRailIdx;                    // 0x74
  u32 mFrame;                      // 0x78
  BCPInfo mInfo;                   // 0x7c
  f32 mFovY;                       // 0xb4
};
static_assert(sizeof(OpeningPan) == 0xb8);
