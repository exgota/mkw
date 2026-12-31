// Class layouts and names adapted from Pulsar (MIT, MarioKartWii/Lakitu/LakituPlayer.hpp)
// and Kinoko (MIT, game/field/jugem/JugemUnit.hh).
#pragma once

#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>
#include <model/Light.hpp>
#include <model/ModelDirector.hpp>
#include <model/ShadowModelDirector.hpp>
#include <race/LakituActions.hpp>
#include <race/LakituMovement.hpp>
#include <rk_types.h>
#include <sound/ObjectActor.hpp>
#include <util/State.hpp>

namespace Enemy {
class AIControlBase;
}

namespace Kart {
class KartObjectProxy;
}

namespace Lakitu {

class PlayerBase {
public:
  enum ModelIdx {
    MODEL_LAKITU = 0,
    MODEL_ROD = 1,
    MODEL_SIGNAL = 2,
    MODEL_LAP = 3,
    MODEL_FINAL_LAP = 4,
    MODEL_REVERSE = 5,
    MODEL_FLAG = 6,
    MODEL_HAIR = 7,
    MODEL_LAMP = 8,
    MODEL_SHADOW = 9,
    MODEL_COUNT = 10,
  };

  virtual ~PlayerBase();
  virtual void init();
  virtual void update();

  ModelDirector* models[MODEL_COUNT]; // 0x04
  EGG::Matrix34f transformationMtx;   // 0x2c
  bool unk_5C;                        // 0x5c
  u8 screenId;                        // 0x5d
  u8 pad_5E[2];                       // 0x5e
};
static_assert(sizeof(PlayerBase) == 0x60);

class Player : public PlayerBase, public Util::StateSequencer<Player> {
public:
  enum ActionIdx {
    ACTION_IDLE = 0,
    ACTION_COUNTDOWN = 1,
    ACTION_LAP = 2,
    ACTION_RESPAWN = 3,
    ACTION_BACKWARDS = 4,
    ACTION_ENDING = 5,
    ACTION_UNKNOWN = 6,
    ACTION_COUNT = 7,
  };

  enum EnableActionIdx {
    ENABLE_COUNTDOWN = 0,
    ENABLE_DISPLAY_LAP = 1,
    ENABLE_RESPAWN = 2,
    ENABLE_BACKWARDS = 3,
    ENABLE_ENDING = 4,
    ENABLE_COUNT = 5,
  };

  virtual ~Player();
  virtual void init();
  virtual void update();
  virtual void onStartIdle();      // 0x2c
  virtual void updateIdle();       // 0x30
  virtual void onStartCountdown(); // 0x34
  virtual void updateCountdown();  // 0x38
  virtual void onEndCountdown();   // 0x3c
  virtual void onStartLap();       // 0x40
  virtual void updateLap();        // 0x44
  virtual void onStartRespawn();   // 0x48
  virtual void updateRespawn();    // 0x4c
  virtual void onStartBackwards(); // 0x50
  virtual void updateBackwards();  // 0x54
  virtual void onEndBackwards();   // 0x58
  virtual void onStartEnding();    // 0x5c
  virtual void updateEnding();     // 0x60
  virtual void onEndEnding();      // 0x64
  virtual void onStartUnknown();   // 0x68
  virtual void updateUnknown();    // 0x6c

  struct Action {
    typedef void (Player::*Callback)();

    void* vtable;     // 0x00
    Player* owner;    // 0x04
    Callback onStart; // 0x08
    PTMF_PADDING(onStart)
    Callback update;  // 0x14
    PTMF_PADDING(update)
    Callback onEnd;   // 0x20
    PTMF_PADDING(onEnd)

    void init(void* vt) {
      vtable = vt;
      owner = nullptr;
      onStart = nullptr;
      update = nullptr;
      onEnd = nullptr;
    }

    void bind(Player* player, Callback start, Callback calc, Callback end) {
      owner = player;
      onStart = start;
      update = calc;
      onEnd = end;
    }
  };

  Action actions[ACTION_COUNT];              // 0x98
  Kart::KartObjectProxy* kartPlayer;         // 0x1cc
  s32 mode;                                  // 0x1d0
  EGG::Vector3f position;                    // 0x1d4
  bool hasNonPlayerScreen;                   // 0x1e0
  u8 pad_1E1[3];                             // 0x1e1
  s32 curActionState;                        // 0x1e4
  s32 frames;                                // 0x1e8
  s32 curActionAnimationIdx;                 // 0x1ec
  s32 curActionAnimationLength;              // 0x1f0
  EnableLakituAction* enableActions[ENABLE_COUNT]; // 0x1f4
  Movement* movement;                        // 0x208
  Light* light;                              // 0x20c
  JugemInterp* interp;                       // 0x210
  Audio::ObjectActor* sound;                 // 0x214
};
static_assert(sizeof(Player) == 0x218);

} // namespace Lakitu
