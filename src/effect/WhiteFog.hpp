#pragma once

#include <geo/course/EggEffect.hpp>
#include <rk_types.h>

namespace Effects {

class WhiteFog {
public:
  WhiteFog();
  virtual ~WhiteFog();
  void update();
  void updateEffect();
  void kill();

  EGG::Effect* mEffect; // 0x04
};

} // namespace Effects
