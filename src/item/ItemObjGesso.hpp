#pragma once

#include "item/ItemObjBreak.hpp"
#include "sound/GessoActor.hpp"

namespace Item {

class ItemObjGesso : public ItemObjBreak {
public:
  static ItemObj** create(s32 count);
  virtual void loadModel();

  static ItemObjParam sParam;
};
static_assert(sizeof(ItemObjGesso) == 0x1a0);

// The Blooper in front of the camera of a player. It first appears for the player who used it, then
// it can fly on to the owner of the screen and ink them.
class GessoScreen {
public:
  enum { SCREEN_COUNT = 4 };

  enum State {
    STATE_START,      // floats in front of the user
    STATE_ATTACK,     // inks the target
    STATE_ATTACK_END, // leaves early, because the target cannot be hit
    STATE_NONE,
  };

  struct Offset {
    EGG::Vector3f pos;
  };

  explicit GessoScreen(s32 screenIdx);

  void remove();
  void init();
  // Returns the time until the attack.
  s32 start(u16 userIdx);
  void hide();
  void startAttack();
  void startAttackEnd();
  void calc() NEVER_INLINE;

  s32 mState;             // 0x00
  ModelDirector* mModel;  // 0x04
  s32 mScreenIdx;         // 0x08
  u16 mUserIdx;           // 0x0c
  u16 mTargetIdx;         // 0x0e
  Offset mOffset;         // 0x10, from the place of the model to its body
  bool mUsesKartLight;    // 0x1c
  Audio::GessoActor mSound; // 0x20
  f32 mDistance;          // 0xc8
  f32 mScale;             // 0xcc

private:
  void updateMtx();
};
static_assert(sizeof(GessoScreen) == 0xd0);

// Runs the Bloopers that ink the other players.
class GessoManager {
public:
  GessoManager();

  static void createInstance();
  static void destroyInstance();
  static void init();

  void reset();
  void calc();
  void start(u8 playerIdx);
  void removeAll();

  static GessoManager* spInstance;

private:
  void selectTargets();
  void showTarget(int i);
  void hideOthers();
  void clearTargets() {
    for (int i = 0; i < 12; i++) {
      mTargets[i] = 0;
    }
  }

  s32 mScreenCount;                                // 0x00
  u16 mUserIdx;                                    // 0x04
  s32 mTimer;                                      // 0x08
  s32 mAttackTime;                                 // 0x0c
  s32 mTargets[12];                                // 0x10, how much ink each player gets, 0 to 3
  bool mIsHitCounted;                              // 0x40
  GessoScreen* mScreens[GessoScreen::SCREEN_COUNT]; // 0x44
};
static_assert(sizeof(GessoManager) == 0x54);

} // namespace Item
