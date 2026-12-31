// The Chain Chomp of Mario Circuit and GCN Mario Circuit, its chain and the stake that holds it.
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectWanwan.cc
// Class layouts from Pulsar (MIT, Copyright (c) 2023 MelgMKW): GameSource/MarioKartWii/Objects/Collidable/Wanwan.hpp
#pragma once

#include "geo/obj/EffectUtil.hpp"
#include "geo/obj/ObjectUtil.hpp"
#include "geo/obj/StatePtmfTrigger.hpp"

/// Simulated rope that the links follow.
struct WanwanRope {
  u8 _00[0x14];
  EGG::Vector3f mObstacle; // 0x14, the points stay out of this sphere
  f32 mObstacleRadius;     // 0x20
  u8 _24[0x50 - 0x24];
};
static_assert(sizeof(WanwanRope) == 0x50);

/// Looks for a player to attack.
struct TargetTracker {
  TargetTracker();
  virtual ~TargetTracker();
  virtual void reset();
  virtual void update(const EGG::Vector3f& position, f32 range, f32 angle);
  virtual bool tooFar(f32 range);

  EGG::Vector3f mTarget; // 0x04
  s32 mMode;             // 0x10
  s32 mCount;            // 0x14
  s32 mCurrent;          // 0x18
  s32 mCandidate;        // 0x1c
  s32 mSelected;         // 0x20
  f32 mDistance;         // 0x24
};

/// The stake. It flies away when the Chain Chomp is hit.
class WanwanPile : public ObjectCollidable {
public:
  enum { FRAME_NONE = -1 };

  WanwanPile(const EGG::Vector3f& position, const EGG::Vector3f& rotation, const EGG::Vector3f& scale)
      : ObjectCollidable("pile", position, rotation, scale, 0) {}
  ~WanwanPile() override {}

  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  const char* getBrresName() const override { return "wanwan"; }
  const char* getSubFileName() const override { return "pile"; }
  const char* getName() const override { return "pile"; }
  void onStart() override;
  void update() override;

  void startFlying(const EGG::Vector3f& axis);
  void calcFlying();

  s32 mFrame;              // 0xb0
  EGG::Matrix34f mHomeMtx; // 0xb4
  EGG::Vector3f mAxis;     // 0xe4
  f32 mAngle;              // 0xf0, degrees
  f32 mJumpSpeed;          // 0xf4
  f32 mSpinSpeed;          // 0xf8
};
static_assert(sizeof(WanwanPile) == 0xfc);

/// One link of the chain.
class WanwanChain : public ObjectCollidable {
public:
  explicit WanwanChain(const System::MapdataGeoObj& gobj)
      : ObjectCollidable(gobj, "\x83\x8f\x83\x93\x83\x8f\x83\x93\x95\x74\x91\xae\x82\xcc\x8d\xbd") { // "wanwan's chain"
    onStart();
  }
  ~WanwanChain() override {}

  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  const char* getSubFileName() const override { return "wanwan_chn"; }
  const char* getName() const override { return "wanwan_chn"; }
  f32 getCollisionDiameter() const override { return 1.414f * sLength; }
  void onStart() override {
    mTwist = 0.0f;
    mDirection.set(0.0f, 0.0f, 1.0f);
  }
  void update() override;
  void loadCollision() override;
  void updateCollision() override;
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction,
                           EGG::Vector3f& push) override;

  static f32 sLength;

  f32 mTwist;               // 0xb0, radians
  EGG::Vector3f mDirection; // 0xb4
};
static_assert(sizeof(WanwanChain) == 0xc0);

/// The Chain Chomp.
class ObjWanwan : public ObjectCollidable, public StatePtmfTrigger<ObjWanwan> {
public:
  enum State {
    STATE_CHOOSE_TARGET,
    STATE_WANDER,
    STATE_LOOK_UP,
    STATE_DIG_DOWN,
    STATE_LOOK_STRAIGHT,
    STATE_ATTACK,
    STATE_RETREAT,
  };

  enum { HIT_FRAME_NONE = -1, POSE_COUNT = 15 };

  explicit ObjWanwan(const System::MapdataGeoObj& gobj);
  ~ObjWanwan() override;

  void onStart() override;
  void update() override;
  void drawDebug() override;
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction,
                           EGG::Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                               EGG::Vector3f& itemSpeed) override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE | PROPERTY_DEBUG_DRAW; }
  virtual u32 getAnimationCount() { return 1; }
  void loadAnimations() override {
    const char* names[1] = {"wanwan"};
    AnmType types[1] = {ANM_TYPE_SHP};
    u8 blends[2] = {false, true}; // unused
    linkAnimations(names, types, 1, nullptr);
  }
  void updateModelMatrix() override {}

  void enterChooseTarget();
  void calcChooseTarget();
  void enterWander();
  void calcWander();
  void enterLookUp();
  void calcLookUp();
  void enterDigDown();
  void calcDigDown();
  void enterLookStraight();
  void calcLookStraight();
  void enterAttack();
  void calcAttack();
  void enterRetreat();
  void calcRetreat();

  void calcChain();
  void calcPosition();
  void calcFloor();
  void calcMatrix();
  void calcModel();
  void startHit();
  void calcHit();
  void calcSpeed();
  void calcGravity();
  void calcAttackTimer();
  void calcFixedAttackTimer();
  void calcChainStart();
  void calcForward(f32 rate);
  void calcUp(f32 rate);
  void drawDebugChain();
  void calcLinks();
  void setLinkTransform(WanwanChain* link, const EGG::Vector3f& position, const EGG::Vector3f& direction, f32 twist);
  void setRopeParameters(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 gravity, f32 i, f32 j);
  void calcAttackTarget();
  void calcFixedAttackTarget();
  void startSmoke() NEVER_INLINE;
  void initPoses();
  void interpolatePose(f32* values, s32 start, s32 end, f32 a, f32 b, f32 slopeA, f32 slopeB);
  void calcAttackMatrix();

  const EGG::Vector3f& positionRef() const { return mPosition; }
  const EGG::Vector3f& scaleRef() const { return mScale; }

  static Entry sStates[7];

  WanwanChain* mFirstLink;           // 0xd0
  WanwanChain** mLinks;              // 0xd4
  WanwanPile* mPile;                 // 0xd8
  WanwanRope* mRope;                 // 0xdc
  TargetTracker* mTargetTracker;     // 0xe0
  bool mTracksPlayers;               // 0xe4
  bool mHasFixedTiming;              // 0xe5, online and in time trials
  EGG::Vector3f mUnusedPosition;     // 0xe8
  EGG::Vector3f mVelocity;           // 0xf4
  EGG::Vector3f mAccel;              // 0x100
  f32 mSpeed;                        // 0x10c
  f32 mPitch;                        // 0x110, degrees
  EGG::Vector3f mForward;            // 0x114
  EGG::Vector3f mUp;                 // 0x120
  EGG::Vector3f mFloorNormal;        // 0x12c
  EGG::Matrix34f mPoses[POSE_COUNT]; // 0x138
  EGG::Matrix34f mPose;              // 0x408
  f32 mChainLength;                  // 0x438
  f32 mAttackDistance;               // 0x43c
  s32 mAttackDelay;                  // 0x440
  f32 mAttackCenterX;                // 0x444
  f32 mAttackCenterZ;                // 0x448
  s32 mLinkCount;                    // 0x44c
  EGG::Vector3f mChainPosition;      // 0x450, where the chain is fixed to the Chain Chomp
  EGG::Vector3f mLastChainPosition;  // 0x45c
  EGG::Vector3f mStart;              // 0x468
  EGG::Vector3f mAnchor;             // 0x474, top of the stake
  EGG::Vector3f mWanderCenter;       // 0x480
  bool mIsOnGround;                  // 0x48c
  f32 mGravity;                      // 0x490
  bool mIsChainTight;                // 0x494
  u32 mFrame;                        // 0x498
  f32 mLinkLength;                   // 0x49c
  EGG::Vector3f mTarget;             // 0x4a0
  EGG::Vector3f mTargetDirection;    // 0x4ac
  bool mHasNewTarget;                // 0x4b8
  EGG::Vector3f mWanderOffset;       // 0x4bc
  f32 mMaxTurn;                      // 0x4c8, degrees
  f32 mTurn;                         // 0x4cc
  s32 mTargetPlayer;                 // 0x4d0
  s32 mAttackTimer;                  // 0x4d4
  bool mIsHeld;                      // 0x4d8, the attack ended at the full length of the chain
  bool mCanMakeSmoke;                // 0x4d9
  f32 mHitTime;                      // 0x4dc, frames until it reaches the player
  s32 mAttackPeriod;                 // 0x4e0
  f32 mAttackAngle;                  // 0x4e4, degrees
  f32 mChainDistance;                // 0x4e8
  EGG::Vector3f mRetreatDirection;   // 0x4ec
  s32 mHitFrame;                     // 0x4f8
  f32 mHitHeight;                    // 0x4fc
  f32 mHitAngle;                     // 0x500
  f32 mHitSpin;                      // 0x504
  f32 mHitDuration;                  // 0x508
  EGG::Vector3f mHitUp;              // 0x50c
  bool mHasBounced;                  // 0x518
  f32 mPileRange;                    // 0x51c
  EGG::Matrix34f mUnusedMtx;         // 0x520
};
static_assert(sizeof(ObjWanwan) == 0x550);
