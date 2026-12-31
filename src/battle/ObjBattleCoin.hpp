// One coin of a coin battle.
#pragma once

#include "field/KCollision.hpp"

#include "field/CollisionInfo.hpp"
#include "geo/ObjectCollidable.hpp"
#include "geo/obj/EffectList.hpp"
#include "geo/obj/QueuedStateMachine.hpp"

class ObjBattleCoin : public ObjectCollidable {
public:
  /// Named like in the game's own table
  enum State {
    STATE_INVALID = 0,
    STATE_APPEAR = 1,
    STATE_FREE = 2,
    STATE_STAY = 3,
    STATE_RETIRE = 4,
    STATE_DEAD = 5,
    STATE_APPROACH = 6,
    STATE_HOLD = 7,
    STATE_RELEASE = 8,
    STATE_UNKNOWN = 9,
    STATE_COUNT,
  };

  explicit ObjBattleCoin(u8 idx);
  virtual ~ObjBattleCoin();
  virtual void onStart();
  virtual void drawDebug();
  virtual void update();
  virtual u32 getPropertiesBitfield();
  virtual const char* getShadowModelName() const { return "coin-shadow"; }
  virtual void loadModels();
  virtual void loadClipInfo();
  virtual void setVisible(bool visible);
  virtual void updateShadow();
  virtual void updateShadowScale();
  virtual KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                   ObjectReaction objectReaction, EGG::Vector3f& push);
  virtual ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                                       EGG::Vector3f& itemSpeed);
  virtual void onNormalCollision(Kart::KartObjectProxy* kart);
  virtual void startSound(u32 soundId, f32 volume); // 0xec
  virtual void vfF0(bool visible);                  // 0xf0

  void hide();
  void idle();
  void appear(u32 frame, EGG::Vector3f position, bool isBig, bool isRaised, bool isTimed);
  void fall(u32 frame, EGG::Vector3f position, bool isBig, bool isRaised);
  void scatter(u32 frame, EGG::Vector3f position, EGG::Vector3f direction);
  void collect(u8 playerId, u32 delay);
  void steal(u32 frame, u8 playerId, u32 delay);
  void collectNow(u8 playerId);
  void vanish(bool isFast);
  void moveTo(const EGG::Vector3f& position);
  void doNothing(); // nothing calls it

  /// The coin does not sparkle any more.
  void endGame() {
    mIsGameOver = true;
    for (u32 i = 0; i < EFFECT_COUNT; i++) {
      mEffects.stop(i);
    }
  }

  bool isLastState(u32 state) const { return mStates.getLastState() == state; }
  bool isOnGround() const { return isLastState(STATE_FREE) || isLastState(STATE_STAY); }
  bool isGone() const { return isLastState(STATE_UNKNOWN) || isLastState(STATE_INVALID); }
  u32 getLastState() const { return mStates.getLastState(); }
  bool isReady() const { return mStates.isIdle(); }
  /// Coins outside of the picture are not drawn.
  bool isVisibleOn(s32 screenIdx) {
    bool isVisible = mIsVisible;
    if (getClipInfo()) {
      isVisible = isVisible && !getClipInfo()->isClipped(screenIdx);
    }
    return isVisible;
  }
  bool isBeingCollectedBy(u8 playerId) const {
    if (mStates.getState() == STATE_APPROACH) {
      u8 collector = *(const u8*)mStates.getArgument();
      return collector == playerId;
    }
    return false;
  }

private:
  enum { ARGUMENT_COUNT = 0x10 };

  enum Effect {
    EFFECT_APPEAR,
    EFFECT_ADD,
    EFFECT_SHINE,
    EFFECT_GET_PRE,
    EFFECT_GET_TAIL,
    EFFECT_GET,
    EFFECT_COUNT,
  };

  /// What the coin touches
  enum Ground {
    GROUND_NONE,
    GROUND_OUT,  // below the course or under water
    GROUND_BAD,  // no player could get it there
    GROUND_FLOOR,
    GROUND_WALL,
  };

  struct AppearArgument {
    EGG::Vector3f getPosition() const {
      EGG::Vector3f v;
      v.x = x;
      v.y = y;
      v.z = z;
      return v;
    }
    void setPosition(const EGG::Vector3f& position) {
      x = position.x;
      y = position.y;
      z = position.z;
    }

    f32 x, y, z;
    bool isOnGround; // 0x0c
    u32 frames;      // 0x10, how long it grows
  };
  struct FreeArgument {
    bool isStraight;
    bool isNew;
  };
  struct ReleaseArgument {
    EGG::Vector3f getPosition() const {
      EGG::Vector3f v;
      v.x = x;
      v.y = y;
      v.z = z;
      return v;
    }
    EGG::Vector3f getVelocity() const {
      EGG::Vector3f v;
      v.x = velocityX;
      v.y = velocityY;
      v.z = velocityZ;
      return v;
    }
    void setPosition(const EGG::Vector3f& position) {
      x = position.x;
      y = position.y;
      z = position.z;
    }
    void setVelocity(const EGG::Vector3f& velocity) {
      velocityX = velocity.x;
      velocityY = velocity.y;
      velocityZ = velocity.z;
    }

    f32 x, y, z;
    f32 velocityX, velocityY, velocityZ;
  };
  struct ApproachArgument {
    u8 playerId;
    u32 delay;
  };
  union Argument {
    u8 bytes[0x18];
    u32 words[6];
  };

  template <typename A>
  A& getNextArgument() {
    return *(A*)&mArguments[mArgumentIdx];
  }
  void applyVelocity(const ReleaseArgument* argument) {
    EGG::Vector3f velocity;
    velocity = argument->getVelocity();
    setVelocity(velocity);
  }
  template <typename A>
  void applyPosition(const A* argument) {
    EGG::Vector3f position;
    position = argument->getPosition();
    setNextPosition(position);
  }
  void pushArgument() { mArgumentIdx = (mArgumentIdx + 1) % ARGUMENT_COUNT; }

  void leaveDrivable();
  void landOnDrivable();
  Ground calcPhysics();
  Ground calcOnDrivable();

  void enterInvalid();
  void calcInvalid();
  void enterAppear();
  void calcAppear();
  void enterFree();
  void calcFree();
  void enterStay();
  void calcStay();
  void enterRetire();
  void calcRetire();
  void enterDead();
  void calcDead();
  void startOwnSound(const Kart::KartObjectProxy* kart);
  void enterApproach();
  void calcApproach();
  void enterHold();
  void calcHold();
  void enterRelease();
  void calcRelease();
  void enterUnknown();
  void calcUnknown();

  void setVelocity(const EGG::Vector3f& velocity);
  void setNextPosition(const EGG::Vector3f& position);
  void syncSpin();
  void advanceSpin();
  static bool isBlinkVisible();

  struct TypeMask {
    TypeMask() : mValue(0) {}

    u32 mValue;
  };

  u8 mIdx;                                   // 0xb0
  EGG::Vector3f mBaseScale;                  // 0xb4
  EGG::Vector3f mVelocity;                   // 0xc0
  EGG::Vector3f mGroundPosition;             // 0xcc
  EGG::Vector3f mCollectOffset;              // 0xd8, from the player at the start of STATE_APPROACH
  f32 mHeightOffset;                         // 0xe4, from mGroundPosition to mPosition
  Field::ColInfo mColInfo;                   // 0xe8
  TypeMask mTypeMask;                        // 0x144
  Field::DrivableColInfo* mDrivable;         // 0x148
  u32 mSpin;                                 // 0x14c, index into the shared matrices. mRotation is used if it is too large
  QueuedStateMachine<ObjBattleCoin> mStates; // 0x150
  Argument mArguments[ARGUMENT_COUNT];       // 0x184
  u32 mArgumentIdx;                          // 0x304
  u32 mFrames;                               // 0x308
  u32 mStillFrames;                          // 0x30c
  EffectList mEffects;                       // 0x310
  ClipInfo* mShadowClipInfo;                 // 0x318
  bool mIsGameOver;                          // 0x31c
};
static_assert(sizeof(ObjBattleCoin) == 0x320);
