#pragma once

#include "camera/RaceCamera.hpp"

//! Stays closer to the walls than the camera of a race.
class BattleCamera : public RaceCamera {
public:
  BattleCamera(s8 playerId, GameScreen* screen, BCP* openingPan, bool isCopy)
      : RaceCamera(playerId, screen, openingPan, isCopy) {}
  ~BattleCamera() override {}
  void calcCollision(View& view, Kart::KartObjectProxy* player, const EGG::Vector3f& direction,
                     bool isBack) override;

  u8 _348[0x360 - 0x348];
};
static_assert(sizeof(BattleCamera) == 0x360);
