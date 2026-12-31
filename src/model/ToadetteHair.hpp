// Layout and names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Driver/Toadette.hpp
#pragma once

#include "model/ModelDirector.hpp"

namespace Kart {
class KartObjectProxy;
}

/// The braids of Toadette, which swing behind the head.
class ToadetteHair : public ModelDirector {
public:
  ToadetteHair(const nw4r::g3d::ResFile& file, ModelDirector* toadette, bool isLoose); // 807da5c0
  ToadetteHair(Kart::KartObjectProxy* kart, bool param);                               // 807da8f4
  virtual ~ToadetteHair();                                                             // 807dbc24

  void setLocked(bool isLocked); // 807db028
  inline EGG::Vector3f getForward() const;
  inline void setChainParameter(f32 value);

private:
  class CalcWorldCB;

  void init(nw4r::g3d::ResFile file, ModelDirector* toadette, bool isLoose, bool param); // 807dad04

  Kart::KartObjectProxy* mKart; // 0x4c
  ModelDirector* mToadette;     // 0x50, only set without a kart
  CalcWorldCB* mCallback;       // 0x54
};
static_assert(sizeof(ToadetteHair) == 0x58);
