#pragma once

#include <rk_types.h>

class RaceAmbience {
public:
  bool playSound(u32 soundId);

  static RaceAmbience* spInstance;
};
