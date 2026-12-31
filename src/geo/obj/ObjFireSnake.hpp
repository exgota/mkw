// The bouncing fire snakes of DS Desert Hills and Grumble Volcano.
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectFireSnake.cc
// Class layout from Pulsar (MIT): GameSource/MarioKartWii/Objects/Collidable/FireSnake.hpp
#pragma once

#include "field/CourseModel.hpp"
#include "geo/obj/EffectUtil.hpp"
#include "geo/obj/MapObjProjectile.hpp"
#include "geo/obj/ObjectUtil.hpp"

extern "C" {
extern const EGG::Vector3f VEC_INFINITY;
extern u32* const lbl_1_rodata_16FAC; // null
}

/// One of the two smaller fireballs behind the head.
class FireSnakeBall : public ObjectCollidable {
public:
  explicit FireSnakeBall(const System::MapdataGeoObj& gobj);

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void loadAnimations() override {
    const char* names[1] = {"FireSnake"};
    AnmType types[1] = {ANM_TYPE_TEX_SRT};
    linkAnimations(names, types, 1, nullptr);
  }
  void setVisible(bool isVisible) override;
  void removeEntity() override;
  BoxColUnit* getEntity() const override;
  void initEntity(f32 thickness) override;
  virtual void startAnimation();
  virtual u32 getAnimationCount() { return 1; }
  ~FireSnakeBall() override {}
  virtual void setSize(f32 scale);
  virtual void setMatrix(EGG::Matrix34f mtx);

  void updateEffect(const EGG::Vector3f& position);
  void startEffect();
  void stopEffect();

  EGG::Effect* mEffect; // 0xb0
  bool mIsActive;       // 0xb4
};
static_assert(sizeof(FireSnakeBall) == 0xb8);

/// The eyes of the snake, a separate model.
class FireSnakeEye : public ObjectCollidable {
public:
  explicit FireSnakeEye(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj, nullptr) {}
  ~FireSnakeEye() override {}

  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  const char* getSubFileName() const override { return "FireSnake_eye"; }
  const char* getName() const override { return "FireSnake_eye"; }
  void loadRoute() override {}
  void loadCollision() override {}
};

/// Head of a snake that the sun shoots. The two smaller balls follow its path.
class ObjFireSnake : public Objects::MapObjProjectile, public StatePtmfTrigger<ObjFireSnake> {
public:
  enum State { STATE_HIDDEN, STATE_FALL, STATE_HIGH_BOUNCE, STATE_REST, STATE_BOUNCE, STATE_BROKEN };
  enum { BALL_COUNT = 2, BALL_DELAY = 10, TRAIL_LENGTH = BALL_COUNT * BALL_DELAY + 1 };

  explicit ObjFireSnake(const System::MapdataGeoObj& gobj, const char* debugName = nullptr);
  ~ObjFireSnake() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void loadAnimations() override {
    const char* names[1] = {"FireSnake"};
    AnmType types[1] = {ANM_TYPE_TEX_SRT};
    linkAnimations(names, types, 1, nullptr);
  }
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction,
                           EGG::Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                               EGG::Vector3f& itemSpeed) override;

  virtual void enterHidden();
  virtual void calcHidden();
  virtual void enterFall();
  virtual void calcFall();
  virtual void enterHighBounce();
  virtual void calcHighBounce();
  virtual void enterRest();
  virtual void calcRest();
  virtual void enterBounce();
  virtual void calcBounce();
  virtual void enterBroken();
  virtual void calcBroken();
  virtual u32 getAnimationCount() { return 1; }

  void setStart(const EGG::Vector3f& position) override;
  void shoot() override { mNextState = STATE_FALL; }

  void calcBalls();

  /// True until the ball that is `delay` frames behind leaves the sun.
  bool followsHead(u32 delay) const {
    return mCurrentState == STATE_HIDDEN || isFalling(delay);
  }
  bool isFalling(u32 frames) const { return mCurrentState == STATE_FALL && mStateFrames < frames; }

  EGG::Effect* mEffect;                 // 0xd4
  FireSnakeBall* mBalls[BALL_COUNT];    // 0xd8
  FireSnakeEye* mEye;                   // 0xe0
  u16 mShotPoint;                       // 0xe4, point of the sun's route
  u16 mMaxAge;                          // 0xe6
  EGG::Vector3f mStart;                 // 0xe8, position of the sun
  EGG::Vector3f mTarget;                // 0xf4, where it lands first
  EGG::Vector3f mFallDirection;         // 0x100, without the height
  EGG::Vector3f mFallAxis;              // 0x10c
  EGG::Vector3f mStartForward;          // 0x118
  EGG::Vector3f mStartRight;            // 0x124
  f32 mDistance;                        // 0x130
  f32 mHeight;                          // 0x134
  f32 mFallSpeedXZ;                     // 0x138
  u16 mFallDuration;                    // 0x13c
  EGG::Matrix34f mTrail[TRAIL_LENGTH];  // 0x140, of the last frames
  EGG::Vector3f mPathPosition;          // 0x530, without the spiral
  EGG::Vector3f mBounceDirection;       // 0x53c
  u16 mAge;                             // 0x548

  static f32 sGravity;
  static f32 sSpiralRadius;
  static f32 sSpiralSpeed;
  static f32 sBounceSpeedXZ;
  static f32 sBounceSpeedY;
  static f32 sMaxDistance;
  static u32 sRestDuration;
  static f32 sAnimationRate;
  static f32 sRadius;
  static StatePtmfTrigger<ObjFireSnake>::Entry sStates[6];
};
static_assert(sizeof(ObjFireSnake) == 0x54c);
