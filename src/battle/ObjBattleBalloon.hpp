// One balloon of a balloon battle. It hangs on a string above its player.
#pragma once

#include "geo/ObjectCollidable.hpp"
#include "geo/obj/EffectList.hpp"
#include "geo/obj/QueuedStateMachine.hpp"
#include "kart/KartObjectProxy.hpp"

class ObjBattleBalloon : public ObjectCollidable {
public:
  /// Named like in the game's own table
  enum State {
    STATE_INVALID = 0,
    STATE_APPEAR = 1,
    STATE_HOLD = 2,
    STATE_CHANGE = 3,
    STATE_DISAPPEAR = 4,
    STATE_COUNT,
  };

  ObjBattleBalloon(u8 idx, u8 team);
  virtual ~ObjBattleBalloon();
  virtual void onStart();
  virtual void vf18();
  virtual void updateModel() {
    mPreviousSize = mSize;
    copyVector(mVelocity, mPreviousVelocity);
    copyVector(mCenter, mPreviousCenter);
    setScale(mSize);
    setPosition(mCenter);
    setTransform(mMatrix);
    Object::updateModel();
  }
  virtual u32 getPropertiesBitfield() { return 0; }
  virtual void loadClipInfo() {}
  virtual s32 vfEC() { return 0; }
  virtual void loadRoute() {}
  virtual void loadCollision() {}
  virtual void loadAnimations() {}
  virtual const char* getSubFileName() const { return mModelName; }
  virtual u32 getDrawPriority() const { return 17; }
  virtual const char* getBrresName() const { return "balloon"; }
  virtual void loadModels();
  virtual void setVisible(bool visible);
  virtual void startSound(u32 soundId, f32 volume); // 0xf0

  void appear(u32 frame, u8 playerId, u8 index, bool isAnimated);
  void change(u32 frame, u8 playerId, u8 index);
  void hold(u8 playerId, u8 index);
  void disappear(u32 frame, bool isReleased, bool isPopped);
  void hide();
  void doNothing(); // nothing calls it

private:
  enum { ARGUMENT_COUNT = 0x10 };

  enum Effect {
    EFFECT_POP,
    EFFECT_COUNT,
  };

  /// For STATE_APPEAR, STATE_HOLD and STATE_CHANGE
  struct HoldArgument {
    u8 playerId;
    u8 index;        // of the balloons of this player
    bool isAnimated; // only STATE_APPEAR
  };
  struct DisappearArgument {
    bool isReleased; // flies away for a while before it is gone
    bool isPopped;
  };
  union Argument {
    u8 bytes[3];
  };

  template <typename A>
  A& getNextArgument() {
    return *(A*)&mArguments[mArgumentIdx];
  }
  void pushArgument() { mArgumentIdx = (mArgumentIdx + 1) % ARGUMENT_COUNT; }
  static void copyVector(const EGG::Vector3f& from, EGG::Vector3f& to) {
    to.x = from.x;
    to.y = from.y;
    to.z = from.z;
  }

  EGG::Vector3f getRootPosition(Kart::KartObjectProxy* kart);
  EGG::Vector3f getUp(Kart::KartObjectProxy* kart, u8 index) const;
  void snapTo(u8 playerId, u8 index);
  void calcPhysics(u8 playerId, u8 index, bool isLimited);
  void pop();

  void enterInvalid();
  void calcInvalid();
  void enterAppear();
  void calcAppear();
  void enterHold();
  void calcHold();
  void enterChange();
  void calcChange();
  void enterDisappear();
  void calcDisappear();

  u8 mIdx;                                      // 0xb0
  u8 mTeam;                                     // 0xb1
  u8 mPlayerCount;                              // 0xb2
  f32 mSize;                                    // 0xb4
  f32 mPreviousSize;                            // 0xb8
  EGG::Vector3f mRoot;                          // 0xbc, where the string is tied to the player
  EGG::Vector3f mForward;                       // 0xc8
  EGG::Vector3f mUp;                            // 0xd4, where the string points
  EGG::Vector3f mStringVelocity;                // 0xe0
  EGG::Vector3f mStringEnd;                     // 0xec
  EGG::Vector3f mVelocity;                      // 0xf8
  EGG::Vector3f mPreviousVelocity;              // 0x104
  EGG::Vector3f mCenter;                        // 0x110
  EGG::Vector3f mPreviousCenter;                // 0x11c
  EGG::Matrix34f mMatrix;                       // 0x128
  EGG::Vector3f mImpulse;                       // 0x158, from other balloons, left over for the next step
  bool mIsSnapped;                              // 0x164
  QueuedStateMachine<ObjBattleBalloon> mStates; // 0x168
  Argument mArguments[ARGUMENT_COUNT];          // 0x19c
  u32 mArgumentIdx;                             // 0x1cc
  u32 mFrames;                                  // 0x1d0
  EffectList mEffects;                          // 0x1d4
  const char* mModelName;                       // 0x1dc
  bool mIsGameOver;                             // 0x1e0
};
static_assert(sizeof(ObjBattleBalloon) == 0x1e4);
