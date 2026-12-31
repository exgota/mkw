#pragma once

// Names from Pulsar (GameSource/MarioKartWii/Audio/SinglePlayer.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <rk_types.h>

namespace Audio {

//! @brief Plays the music and jingles of which only one can be heard at a time.
class SinglePlayer {
public:
  static SinglePlayer* sInstance;

  //! @return The handle of the sound, or null if it was already playing.
  void* playSound(u32 soundId, s16 delay);
  void* prepareSound(u32 soundId, bool cannotBeOverwritten);
  void stopSound(s32 fadeOutFrames);
  //! Finds the next point where the title music may stop.
  void updateNextMark(); // 806fa678

  u8 _00[0x38];
  bool mIsTitleOver; // 0x38, the title screen has been shown long enough
  bool mIsDemoOver;  // 0x39
};

} // namespace Audio
