#pragma once

#include "item/ItemObj.hpp"
#include "model/ModelDirector.hpp"

namespace Kart {
class KartObjectProxy;
}

/// The Luma that flies above Rosalina.
class TicoModel {
public:
  explicit TicoModel(Kart::KartObjectProxy* kart); // 807d9b98

  void update();                      // 807d9d64
  void setBrightness(f32 brightness); // 807da40c
  void resetPosition();               // 807da578

private:
  inline bool isAttached() const;

  ModelDirector* mModel;        // 0x00
  EGG::Vector3f mOffsetDir;     // 0x04, from the kart to the Luma
  EGG::Vector3f mPosition;      // 0x10
  Item::ItemAxes mAxes;         // 0x1c
  Kart::KartObjectProxy* mKart; // 0x40
  f32 mBrightness;              // 0x44, 0 to 1
  EGG::Vector3f mSpeed;         // 0x48
  f32 mTurn;                    // 0x54, 0 to 1
};
static_assert(sizeof(TicoModel) == 0x58);
