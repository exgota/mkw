// The Wiggler of the tournament boss fight. It speeds up in phases, becomes angry late in the race and jumps at marked
// route points while its body turns in the air.
// Class layouts from Pulsar (MIT, Copyright (c) 2023 MelgMKW): GameSource/MarioKartWii/Objects/Collidable/Hanachan.hpp
#pragma once

#include "geo/obj/ObjHanachan.hpp"

class ObjBossHanachan : public ObjHanachan {
public:
  /// Axis that the segments turn around during a jump.
  enum JumpType { JUMP_AROUND_UP, JUMP_AROUND_SIDE, JUMP_AROUND_FORWARD, JUMP_NONE };

  /// What a route point does, second setting.
  enum PointType { POINT_NEXT_PHASE = 1, POINT_JUMP = 2, POINT_WAIT = 3, POINT_BECOME_CALM = 4 };

  enum { FRAME_NONE = -1 };

  struct JumpParameters {
    f32 speed;      // 0x00
    f32 fallSpeed;  // 0x04, of the simulated chain
    f32 turnSpeed;  // 0x08, degrees per frame
    s32 startFrame; // 0x0c, of the turn
    f32 delay;      // 0x10, between the segments
    f32 maxAngle;   // 0x14
  };

  explicit ObjBossHanachan(const System::MapdataGeoObj& gobj);

  void onStart() override;
  void update() override;
  void onRailPoint() override;
  bool shouldStartMoving() override;
  void startMoving() override;
  void updateChainHead() override;
  void calcWalkAnimation() override;
  void setPartTransform(HanachanPart* part, const EGG::Vector3f& position, const EGG::Vector3f& up,
                        const EGG::Vector3f& forward, int idx) override;

  void updateIntro();
  void calcLanding();
  void calcTail();
  void startSpin();
  void calcJump();
  void calcAnimations();
  void startJumpEffect();
  void calcJumpEffect();
  void drawDebugA();
  void drawDebugB();
  void calcAnger();
  void calcPhase();
  bool isAngerOver();

  bool hitsItems() override { return true; }
  bool followsRoute() override { return mFollowsRoute; }
  u16 getWaitAnimationFrame() override { return 5; }
  ~ObjBossHanachan() override {}

  EGG::Effect* mJumpEffect;     // 0x13c
  EGG::Effect* mTailEffectA;    // 0x140
  EGG::Effect* mTailEffectB;    // 0x144
  f32 mFirstSpeed;              // 0x148
  f32 mSecondSpeed;             // 0x14c
  f32 mThirdSpeed;              // 0x150
  f32 mSecondPhaseCompletion;   // 0x154, laps of the first racer
  f32 mAngryCompletion;         // 0x158
  u16 mAngerDuration;           // 0x15c
  u16 mWaitingAngerDuration;    // 0x15e
  s16* mJumpPoints;             // 0x160
  u8 mJumpPointCount;           // 0x164
  u8 mPhase;                    // 0x165
  bool mIsAngry;                // 0x166
  bool mWasAngry;               // 0x167
  s16 mAngerFrame;              // 0x168
  f32 mJumpStartY;              // 0x16c
  f32 mJumpOffset;              // 0x170
  f32 mHeadY;                   // 0x174
  s32 mBossJumpFrame;           // 0x178
  bool* mIsOnGround;            // 0x17c, one per segment
  bool* mWasOnGround;           // 0x180
  bool mIsLanding;              // 0x184
  f32* mAngles;                 // 0x188, turn of each segment
  bool mFollowsRoute;           // 0x18c
  EGG::Vector3f mJumpAxis;      // 0x190
  u8 mNextJumpPoint;            // 0x19c
  s32 mIntroFrame;              // 0x1a0
  bool mWaitsForCompletion;     // 0x1a4
  f32 mWaitCompletion;          // 0x1a8
  bool mIsBecomingCalm;         // 0x1ac
  f32 mGravity;                 // 0x1b0
  f32 mJumpAnimationRate;       // 0x1b4
  f32 mLandingPush;             // 0x1b8
  u8 mJumpType;                 // 0x1bc
  JumpParameters mJump;         // 0x1c0
  f32 mFirstTurnDuration;       // 0x1d8
  f32 mSecondTurnDuration;      // 0x1dc
  JumpParameters mUnusedJumpA;  // 0x1e0
  JumpParameters mUnusedJumpB;  // 0x1f8
  JumpParameters mUnusedJumpC;  // 0x210
  EGG::Vector3f mTailPosition;  // 0x228
  f32 mTailRadius;              // 0x234
  f32 mTailOffset;              // 0x238
  f32 mTouchedSwayAmplitude;    // 0x23c
};
static_assert(sizeof(ObjBossHanachan) == 0x240);
