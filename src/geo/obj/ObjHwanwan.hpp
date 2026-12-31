// The giant Chain Chomp on DS Peach Gardens and Rainbow Road (tournament): the ball, its chain and the item boxes
// that follow it.
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectHwanwan.cc
// Class layout from Pulsar (MIT): GameSource/MarioKartWii/Objects/Collidable/Hwanwan.hpp
#pragma once

#include "field/RailSpline.hpp"
#include "geo/course/ObjItembox.hpp"
#include "geo/obj/ObjectUtil.hpp"
#include "geo/obj/StatePtmfTrigger.hpp"

/// Simulated rope that the chain links follow.
struct HwanwanRope {
  u8 _00[0x14];
  EGG::Vector3f mObstacle; // 0x14, the points stay out of this sphere
  f32 mObstacleRadius;     // 0x20
  u8 _24[0x50 - 0x24];

  void setObstacle(const EGG::Vector3f& position, f32 radius) {
    mObstacle.x = position.x;
    mObstacle.y = position.y;
    mObstacle.z = position.z;
    mObstacleRadius = radius;
  }
};
static_assert(sizeof(HwanwanRope) == 0x50);

/// The Chain Chomp itself.
class HwanwanBall : public ObjectCollidable, public StatePtmfTrigger<HwanwanBall> {
public:
  enum State {
    STATE_WALK = 0,
    STATE_ROLL = 1,
    STATE_BREAK_FREE = 2,
  };

  explicit HwanwanBall(const System::MapdataGeoObj& gobj);

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override;
  const char* getSubFileName() const override;
  void loadRoute() override;
  virtual u32 getAnimationCount();
  void loadAnimations() override;
  void updateModelMatrix() override;
  void updateShadow() override;
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction,
                           EGG::Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                               EGG::Vector3f& itemSpeed) override;
  ~HwanwanBall() override;

  void enterWalk();
  void calcWalk();
  void enterRoll();
  void calcRoll();
  void enterBreakFree();
  void calcBreakFree();

  u8 getState() const { return mCurrentState; }
  bool hasJustBrokenFree() const { return getState() == STATE_BREAK_FREE && mStateFrames == 0; }

  bool isInFrame(u32 frame) const { return frame == mStateFrames; }
  void setForward(const EGG::Vector3f& forward) {
    mForward.x = forward.x;
    mForward.y = forward.y;
    mForward.z = forward.z;
  }

  static Entry sStates[3];

  EGG::Matrix34f mPoses[15];     // 0x0d0
  EGG::Vector3f mStart;          // 0x3a0
  EGG::Vector3f mPathPosition;   // 0x3ac
  EGG::Vector3f mSpeed;          // 0x3b8
  EGG::Vector3f mBounceSpeed;    // 0x3c4
  EGG::Vector3f mForward;        // 0x3d0
  EGG::Vector3f mUp;             // 0x3dc
  EGG::Vector3f mTargetUp;       // 0x3e8
  f32 mPitch;                    // 0x3f4
  f32 mYaw;                      // 0x3f8
  s32 mPoseFrame;                // 0x3fc
  bool mHasGroundHit;            // 0x400
  s32 mLandTime;                 // 0x404
  f32 mGroundY;                  // 0x408
  bool mIsOnGround;              // 0x40c
  f32 mBreakFreeY;               // 0x410
  f32 mBreakFreePitch;           // 0x414
  f32 mBreakFreePitchDecel;      // 0x418
  f32 mBreakFreeYaw;             // 0x41c
  EGG::Vector3f mFreeChainStart; // 0x420, where the chain begins after the ball has broken free
  EGG::Vector3f mChainStart;     // 0x42c
  EGG::Matrix34f mChainMatrix;   // 0x438
  EGG::Matrix34f mPrevChainMtx;  // 0x468
  f32 mPathY;                    // 0x498
  s32 mLight;                    // 0x49c
};
static_assert(sizeof(HwanwanBall) == 0x4a0);

/// One link of the chain.
class HwanwanChain : public ObjectCollidable {
public:
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  const char* getSubFileName() const override { return "wanwan_chn"; }
  const char* getName() const override { return "wanwan_chn"; }
  void loadRoute() override {}
  void loadCollision() override {}
  ~HwanwanChain() override {}
  void setVisible(bool isVisible) override { Object::setVisible(isVisible); }
  void onStart() override {
    mAngle = 0.0f;
    mForward.set(0.0f, 0.0f, 1.0f);
    setScale(2.0f);
    sLength = 130.0f;
  }
  explicit HwanwanChain(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj, "\x8d\xbd") {}

  EGG::Vector3f getForward() NEVER_INLINE;

  void setForward(const EGG::Vector3f& forward) {
    mForward.x = forward.x;
    mForward.y = forward.y;
    mForward.z = forward.z;
  }

  static f32 sLength;

  f32 mAngle;             // 0xb0, around its long axis
  EGG::Vector3f mForward; // 0xb4
};
static_assert(sizeof(HwanwanChain) == 0xc0);

/// Item box without an entry of its own in the course file.
class CarriedItembox : public ObjItembox {
public:
  CarriedItembox() : ObjItembox(lbl_802A4100) {}
  ~CarriedItembox() override {}
  void loadRoute() override {}
  u16 getId() const override { return MapObjManager::spInstance->mObjFlow->getObjectIdByName("itembox"); }
  const char* getName() const override { return "itembox"; }
  const char* getSubFileName() const override { return "itembox"; }
  const char* getBrresName() const override { return "itembox"; }
};

/// Item box that follows the ball along the same rail.
class HwanwanItembox : public CarriedItembox {
public:
  HwanwanItembox(s16 railIdx, f32 speed);

  void onStart() override;
  void update() override;
  void updateShadow() override;
  void loadRoute() override { Object::loadRoute(); }
  ~HwanwanItembox() override {}

  void initRail(u16 idx) { mRail->init(idx, 0.0f); }
  void setPositionX(f32 x) {
    mDirtyFlags |= DIRTY_POSITION;
    mPosition.x = x;
  }
  void setPositionZ(f32 z) {
    mDirtyFlags |= DIRTY_POSITION;
    mPosition.z = z;
  }
  void startBounce() {
    mIsBouncing = true;
    mBounceFrame = 0;
  }
  void onBallLanding() {
    _d8 = 0;
    mIsBouncing = false;
  }

  bool mIsBouncing; // 0xc8
  u32 mFrame;       // 0xcc
  u32 mBounceFrame; // 0xd0
  bool mIsFree;     // 0xd4, the ball has broken free
  s32 _d8;
  f32 _dc;
};
static_assert(sizeof(HwanwanItembox) == 0xe0);

class ObjHwanwan : public ObjectCollidable {
public:
  explicit ObjHwanwan(const System::MapdataGeoObj& gobj, u32 linkCount = 0, const char* debugName = nullptr);
  ~ObjHwanwan() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void loadModels() override {}
  void loadCollision() override {}
  void loadClipInfo() override {}
  void updateModel() override {}
  virtual void updateChain();

protected:
  void calcState();
  void moveBall();
  void moveItemboxes();
  void placeItemboxes();
  void updateLinks();
  void setLinkTransform(HwanwanChain* link, const EGG::Vector3f& position, const EGG::Vector3f& forward, f32 angle);
  void setRopeParameters(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h, f32 i);

  HwanwanBall* mBall;           // 0xb0
  HwanwanChain* mFirstLink;     // 0xb4
  HwanwanChain** mLinks;        // 0xb8
  HwanwanItembox** mItemboxes;  // 0xbc
  HwanwanRope* mRope;           // 0xc0
  u8 mItemboxCount;             // 0xc4
  u16* _c8;                     // 0xc8, one per item box
  u8 mLinkCount;                // 0xcc
  bool mHasItemboxes;           // 0xcd
  f32 mObstacleRadius;          // 0xd0
};
static_assert(sizeof(ObjHwanwan) == 0xd4);
