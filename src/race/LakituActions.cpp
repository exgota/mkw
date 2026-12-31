// Class layouts and names adapted from Pulsar (MIT, MarioKartWii/Lakitu/LakituActions.hpp)
// and Kinoko (MIT, game/field/jugem/JugemSwitch.hh, JugemSwitch.cc).

#include <kart/KartObjectManager.hpp>
#include <kart/KartState.hpp>
#include <race/LakituActions.hpp>
#include <race/LakituPlayer.hpp>
#include <system/RaceManager.hpp>

using namespace Lakitu;

#pragma explicit_zero_data on
extern "C" {
extern const u32 lbl_1_rodata_12A70[1] __attribute__((aligned(8))) = {3};
// Pooled Lakitu resource and bone strings in this TU's .rodata split.
extern const char lbl_1_rodata_12A74[524] =
    "jugemu.brres\0"
    "jugemu\0"
    "rod.brres\0"
    "rod\0"
    "jugemu.brres\0"
    "jugemu\0"
    "wait\0"
    "jg_ww\0"
    "jg_cd\0"
    "jg_no\0"
    "jg_st\0"
    "jg_wy\0"
    "jg_shadow\0"
    "jugemu_hair\0"
    "ef_head\0"
    "jugem_lamp.brres\0"
    "lamp_model\0"
    "lamp_model\0"
    "lamp_model\0"
    "ef_head\0"
    "rod.brres\0"
    "rod\0"
    "wait\0"
    "jg_ww\0"
    "jg_cd\0"
    "jg_no\0"
    "jg_st\0"
    "pickup\0"
    "CON_ROD\0"
    "jugemu_signal.brres\0"
    "jugemu_signal\0"
    "hg_signal_light1\0"
    "hg_signal_light2\0"
    "hg_signal_light3\0"
    "hg_signal_start\0"
    "ef_hook\0"
    "jugemu_lap.brres\0"
    "jugemu_lap\0"
    "jugemu_lap\0"
    "ef_hook\0"
    "jugemu_lapf.brres\0"
    "jugemu_lapf\0"
    "ef_hook\0"
    "jugem_reverse.brres\0"
    "board_reverse\0"
    "board_reverse\0"
    "ef_hook\0"
    "jugem_flag.brres\0"
    "jg_flag\0"
    "jg_wy\0"
    "CON_ROD";
}
#pragma explicit_zero_data reset

extern "C" {
Player* Jugem_destroy(Player* self, int freeMemory);

// Backwards-action ramp durations (in frames).
s16 lbl_1_data_16C68 = 60;
s16 lbl_1_data_16C6A = 60;

// 0x807259e4 (0x8B) | Lakitu::Player::~Player (secondary base thunk)
Player* Jugem_destroy_thunk(Util::StateSequencer<Player>* self, int freeMemory) {
  return Jugem_destroy(&static_cast<Player&>(*self), freeMemory);
}
} // extern "C"

namespace Lakitu {

// 0x807259ec (0x20B) | Lakitu::EnableLakituAction::EnableLakituAction
EnableLakituAction::EnableLakituAction(u32 playerId)
    : playerId(playerId), isEnabled(false), hasHappened(false) {}

// 0x80725a0c (0x40B) | Lakitu::EnableLakituAction::~EnableLakituAction
EnableLakituAction::~EnableLakituAction() {}

// 0x80725a4c (0x10B) | Lakitu::EnableLakituAction::resetState
void EnableLakituAction::resetState() {
  isEnabled = false;
  hasHappened = false;
}

// 0x80725a5c (0x1CB) | Lakitu::EnableLakituAction::hasActionHappened
bool EnableLakituAction::hasActionHappened() {
  if (hasHappened) {
    return false;
  }
  return isEnabled;
}

// 0x80725a78 (0x20B) | Lakitu::EnableCountdownAction::EnableCountdownAction
EnableCountdownAction::EnableCountdownAction(u32 playerId) : EnableLakituAction(playerId) {}

// 0x80725a98 (0x40B) | Lakitu::EnableCountdownAction::~EnableCountdownAction
EnableCountdownAction::~EnableCountdownAction() {}

// 0x80725ad8 (0x10B) | Lakitu::EnableCountdownAction::resetState
void EnableCountdownAction::resetState() {
  isEnabled = false;
  hasHappened = false;
}

// 0x80725ae8 (0x60B) | Lakitu::EnableCountdownAction::enableAction
void EnableCountdownAction::enableAction() {
  if (hasHappened) return;
  if (System::RaceManager::spInstance->isAtLeastStage(System::INTRO_CAMERA)) {
    isEnabled = true;
  } else {
    isEnabled = false;
  }
}

// 0x80725b48 (0x20B) | Lakitu::EnableDisplayLapAction::EnableDisplayLapAction
EnableDisplayLapAction::EnableDisplayLapAction(u32 playerId) : EnableLakituAction(playerId) {}

// 0x80725b68 (0x40B) | Lakitu::EnableDisplayLapAction::~EnableDisplayLapAction
EnableDisplayLapAction::~EnableDisplayLapAction() {}

// 0x80725ba8 (0x30B) | Lakitu::EnableDisplayLapAction::resetState
void EnableDisplayLapAction::resetState() {
  isEnabled = false;
  hasHappened = false;
  System::RaceManagerPlayer* player = System::RaceManager::spInstance->getPlayer(playerId);
  maxLap = player->maxLap;
}

// 0x80725bd8 (0x44B) | Lakitu::EnableDisplayLapAction::enableAction
void EnableDisplayLapAction::enableAction() {
  System::RaceManagerPlayer* player = System::RaceManager::spInstance->getPlayer(playerId);
  u8 lap = player->maxLap;
  if (lap > maxLap) {
    isEnabled = true;
  } else {
    isEnabled = false;
  }
  maxLap = lap;
}

// 0x80725c1c (0x20B) | Lakitu::EnableBackwardsAction::EnableBackwardsAction
EnableBackwardsAction::EnableBackwardsAction(u32 playerId) : EnableLakituAction(playerId) {}

// 0x80725c3c (0x40B) | Lakitu::EnableBackwardsAction::~EnableBackwardsAction
EnableBackwardsAction::~EnableBackwardsAction() {}

// 0x80725c7c (0x1CB) | Lakitu::EnableBackwardsAction::resetState
void EnableBackwardsAction::resetState() {
  isEnabled = false;
  hasHappened = false;
  activationPercent = 0.0f;
}

// 0x80725c98 (0x140B) | Lakitu::EnableBackwardsAction::enableAction
void EnableBackwardsAction::enableAction() {
  u8 id = playerId;
  System::RaceManagerPlayer* racePlayer = System::RaceManager::spInstance->getPlayer(id);
  if ((racePlayer->flags & System::DRIVING_WRONG_WAY) != 0) {
    Kart::KartObject* kart = Kart::KartObjectManager::spInstance->getObject(id);
    if (!kart->kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ)) {
      activationPercent += 1.0f / (f32)lbl_1_data_16C68;
    }
    if (activationPercent > 1.0f && !kart->kartState()->on(Kart::KART_FLAG_BEFORE_RESPAWN)) {
      activationPercent = 1.0f;
      isEnabled = true;
    }
  } else {
    activationPercent -= 1.0f / (f32)lbl_1_data_16C6A;
    if (activationPercent < 0.0f) {
      activationPercent = 0.0f;
      isEnabled = false;
    }
  }
}

// 0x80725dd8 (0x20B) | Lakitu::EnableRespawnAction::EnableRespawnAction
EnableRespawnAction::EnableRespawnAction(u32 playerId) : EnableLakituAction(playerId) {}

// 0x80725df8 (0x40B) | Lakitu::EnableRespawnAction::~EnableRespawnAction
EnableRespawnAction::~EnableRespawnAction() {}

// 0x80725e38 (0x10B) | Lakitu::EnableRespawnAction::resetState
void EnableRespawnAction::resetState() {
  isEnabled = false;
  hasHappened = false;
}

// 0x80725e48 (0x4B) | Lakitu::EnableRespawnAction::enableAction
void EnableRespawnAction::enableAction() {}

// 0x80725e4c (0x20B) | Lakitu::EnableEndingAction::EnableEndingAction
EnableEndingAction::EnableEndingAction(u32 playerId) : EnableLakituAction(playerId) {}

// 0x80725e6c (0x40B) | Lakitu::EnableEndingAction::~EnableEndingAction
EnableEndingAction::~EnableEndingAction() {}

// 0x80725eac (0x10B) | Lakitu::EnableEndingAction::resetState
void EnableEndingAction::resetState() {
  isEnabled = false;
  hasHappened = false;
}

// 0x80725ebc (0x50B) | Lakitu::EnableEndingAction::enableAction
void EnableEndingAction::enableAction() {
  System::RaceManagerPlayer* racePlayer = System::RaceManager::spInstance->getPlayer(playerId);
  if (racePlayer->hasFinished()) {
    if (racePlayer->isComingLast()) {
      isEnabled = false;
      return;
    }
    isEnabled = true;
    return;
  }
  isEnabled = false;
}

// 0x80725f0c (0x20B)
EnableActionUnk::EnableActionUnk(u32 playerId) : EnableLakituAction(playerId) {}

// 0x80725f2c (0x40B)
EnableActionUnk::~EnableActionUnk() {}

// 0x80725f6c (0x10B)
void EnableActionUnk::resetState() {
  isEnabled = false;
  hasHappened = false;
}

// 0x80725f7c (0x60B)
void EnableActionUnk::enableAction() {
  Kart::KartObject* kart = Kart::KartObjectManager::spInstance->getObject(playerId);
  if (kart->kartState()->on(0x48)) {
    isEnabled = true;
  } else {
    isEnabled = false;
  }
}

} // namespace Lakitu
