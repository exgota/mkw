#pragma once

#include "KartPart.hpp"

namespace Kart {

class KartWheelPhysics;

class KartWheel : public KartPart {
public:
  virtual void createPhysics(u32 wheelIdx); // 0x44

  inline const KartWheelPhysics* getPhysics() const { return wheelPhysics; }
  inline KartWheelPhysics* getPhysics() { return wheelPhysics; }

  // for kart the x coordinate is mirrored for the left wheels
  u32 xMirrored;                  // 0x90
  u32 bspWheelIdx;                // 0x94
  KartWheelPhysics* wheelPhysics; // 0x98
  f32 mRotX;                      // 0x9c
};
static_assert(sizeof(KartWheel) == 0xa0);

} // namespace Kart
