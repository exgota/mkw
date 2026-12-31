#pragma once

// Class name and size from mkw-sp (payload/game/sound/DriverSoundManager.hh).
// MIT License, Copyright 2021-2023 Pablo Stebler

#include <rk_types.h>

namespace System {
class Mii;
} // namespace System

namespace Sound {

//! Plays the voices of the drivers in the menus.
class DriverSoundManager {
public:
  //! Plays the voice that goes with the picture of the title screen.
  void playTitleSound(u32 picture);                         // 80868794
  void playSelectSound(u32 localPlayerId, s32 characterId); // 80868974
  void playVehicleSound(s32 localPlayerId);                 // 808689dc
  void playTeamSound(u32 localPlayerId, s32 team);          // 80868a3c

  void playMiiSound(u32 localPlayerId);                     // 80868d3c
  //! Loads the voices that fit the Mii.
  void setMii(const System::Mii* mii, u32 localPlayerId);   // 80869118
  void reset();                                             // 80869340

  static DriverSoundManager* sInstance; // 809c4740
};

} // namespace Sound
