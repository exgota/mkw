#pragma once

#include <rk_types.h>
#include <decomp.h>

#include "KartPart.hpp"

namespace Kart {

class KartSusPhysics;

class KartSus : public KartPart {
public:
  virtual void reset(); // 0x44

  inline const KartSusPhysics* getPhysics() const { return susPhysics; }
  inline KartSusPhysics* getPhysics() { return susPhysics; }

  KartSusPhysics* susPhysics; // 0x90
};
static_assert(sizeof(KartSus) == 0x94);

} // namespace Kart
