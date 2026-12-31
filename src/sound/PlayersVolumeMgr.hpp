#pragma once

// Names from Pulsar (GameSource/MarioKartWii/Audio/Other/AudioValues.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <rk_types.h>

namespace Audio {

//! @brief Sets the volume of each sound player.
class PlayersVolumeMgr {
public:
  static PlayersVolumeMgr* sInstance;

  //! @brief Lower every player except the music and the user interface to 35%.
  //! @param isFast Whether it takes half a second instead of three.
  void fade(bool isFast);
};

} // namespace Audio
