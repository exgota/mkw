// Class names, layout and vtable order from Pulsar (MIT, Copyright (c) 2023 MelgMKW),
// MarioKartWii/3D/Camera/RaceCamera.hpp
#pragma once

#include <egg/math/eggVector.hpp>

#include "camera/CameraManager.hpp"
#include "enemy/AIControl.hpp"
#include "field/Rail.hpp"
#include "kart/KartObjectProxy.hpp"
#include "system/CourseMap.hpp"
#include "util/State.hpp"

// Moves a race camera along the cameras of the course file (KMP section CAME).
class AutoCameraMover {
public:
  enum Mode {
    MODE_AREA = 0,     // the camera belongs to the area the player is in
    MODE_SEQUENCE = 1, // each camera names the next one
  };

  AutoCameraMover(RaceCamera* camera);
  virtual ~AutoCameraMover() {}
  virtual void init() = 0;
  virtual void calc() = 0;
  virtual System::MapdataCamera* getCamera() { return mCourseCamera; }
  virtual bool isFree();

  bool isDone() const { return mIsFree; }
  f32 getRoll() const { return _14; }
  void setPlayer(Kart::KartObjectProxy* player) { mPlayer = player; }

  System::MapdataCamera* getGoalCamera();
  System::MapdataCamera* getOpeningCamera();
  void startCourseCamera();
  void calcFov();
  void lookAtPlayer();
  void initDirection(bool force);
  void followPlayer(const EGG::Vector3f& offset);
  void calcFollow(const EGG::Vector3f& positionAngles, const EGG::Vector3f& targetAngles,
                  const EGG::Vector3f& offset);
  void initRail();
  void calcRail();
  void initFov();
  void setFixedPosition();
  void initTarget();
  void calcTarget();
  bool calcTime();
  void changeCourseCamera(s16 areaIdx);
  void calcCollision();

protected:
  typedef Util::StateSequencer<Enemy::AIControlBase> Sequencer;

  // The state machine code is shared by all classes that have one.
  template <typename T> void setState(Util::State<T>& state) {
    mSequencer->setNextState(reinterpret_cast<Util::State<Enemy::AIControlBase>*>(&state));
  }

  RaceCamera* mCamera;                    // 0x04
  System::MapdataCamera* mCourseCamera;   // 0x08
  f32 mTime;                              // 0x0c
  s32 mFrame;                             // 0x10
  f32 _14;                                // 0x14
  f32 mDistance;                          // 0x18
  f32 mCurrentDistance;                   // 0x1c
  bool mIsFree;                           // 0x20
  s32 mCameraType;                        // 0x24
  Sequencer* mSequencer;                  // 0x28
  Kart::KartObjectProxy* mPlayer;         // 0x2c
  s16 mAreaIdx;                           // 0x30
  f32 mFov;                               // 0x34
  EGG::Vector3f mTargetOffset;            // 0x38
  f32 mTargetDistance;                    // 0x44
  Field::RailInterpolator* mRail;         // 0x48
  s32 mMode;                              // 0x4c
  bool mIsLastCamera;                     // 0x50
  bool mIsFovMoving;                      // 0x51
  EGG::Vector3f mDirection;               // 0x54
  EGG::Vector3f mLastPosition;            // 0x60
  f32 mPitch;                             // 0x6c
};
static_assert(sizeof(AutoCameraMover) == 0x70);

// The cameras of replays and of the end of a race
class AutoCameraMoverRace : public AutoCameraMover {
public:
  AutoCameraMoverRace(RaceCamera* camera);
  ~AutoCameraMoverRace() override {}
  void init() override;
  void calc() override;
  bool isFree() override { return mIsGoalActive; }

protected:
  void startState();

private:
  enum { MAX_PLAYERS = 12 };

  void calcArea();
  void calcSequence();
  // Preserves r29 allocation for inlined calcTime() under variant_compiler
  inline void calcMode() {
    if (mMode == MODE_AREA) {
      calcArea();
    } else if (mMode == MODE_SEQUENCE) {
      calcSequence();
    }
  }
  void enterFollow();
  void calcFollowState();
  void enterFixed();
  void calcFixed();
  void enterRail();
  void calcRailState();
  void enterGoal();
  void calcGoal();
  void enterTarget();
  void calcTargetState();
  void enterRailFollow();
  void calcRailFollow();
  void enterRailTarget();
  void calcRailTarget();
  void calcDefault();
  void calcGoalCamera();
  void resetShakes();
  void calcShakes();
  void calcPlayerShake(Kart::KartObjectProxy* player);
  void setShake(u8 playerIdx, f32 strength);
  void applyShakes();

  Util::State<AutoCameraMoverRace> mStateFollow;     // 0x070
  Util::State<AutoCameraMoverRace> mStateFixed;      // 0x09c
  Util::State<AutoCameraMoverRace> mStateRail;       // 0x0c8
  Util::State<AutoCameraMoverRace> mStateGoal;       // 0x0f4
  Util::State<AutoCameraMoverRace> mStateTarget;     // 0x120
  Util::State<AutoCameraMoverRace> mStateRailFollow; // 0x14c
  Util::State<AutoCameraMoverRace> mStateRailTarget; // 0x178
  bool mIsGoalDone;                                  // 0x1a4
  bool mIsGoalActive;                                // 0x1a5
  bool mHasGoalCamera;                               // 0x1a6
  bool mIsRespawnActive;                             // 0x1a7
  bool mIsDefaultActive;                             // 0x1a8
  s16 mGoalFrame;                                    // 0x1aa
  EGG::Vector3f mFixedTarget;                        // 0x1ac
  s16 mShakeTimers[MAX_PLAYERS];                     // 0x1b8
  f32 mShakeStrengths[MAX_PLAYERS];                  // 0x1d0
};
static_assert(sizeof(AutoCameraMoverRace) == 0x200);

// The cameras that show the course before a race
class AutoCameraMoverDemo : public AutoCameraMover {
public:
  AutoCameraMoverDemo(RaceCamera* camera);
  ~AutoCameraMoverDemo() override {}
  void init() override;
  void calc() override;
  virtual void initCourseCamera();

private:
  void checkEnd();
  void nextCourseCamera();
  void startState();
  void enterTarget();
  void calcTargetState();
  void enterRail();
  void calcRailState();

  Util::State<AutoCameraMoverDemo> mStateTarget; // 0x70
  Util::State<AutoCameraMoverDemo> mStateRail;   // 0x9c
  bool mIsFinished;                              // 0xc8
};
static_assert(sizeof(AutoCameraMoverDemo) == 0xcc);
