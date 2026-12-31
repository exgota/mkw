#pragma once

#include <egg/math/eggVector.hpp>
#include <rk_types.h>
#include <stddef.h>

class ModelDirector;

namespace Kart {

// The drawn kart and its driver (DriverController in Pulsar).
class KartModel {
public:
  // True while the driver turns to something worth looking at.
  bool isLookingAt() const { return mLookTarget ? mIsLooking : false; }

  template <typename T>
  inline void applyStarColors(T* starAnm) {
    for (s32 i = 0; i < mModelCount; ++i) {
      starAnm->setModelColors(mModels[i]);
    }
  }

  u8 _000[0x0c];
  void* mCharacterActor;         // 0x00c
  u8 _010[0x20 - 0x10];

  virtual ~KartModel();          // vtable at 0x020
  virtual void init();
  virtual void vf10();
  virtual void vf14();
  virtual void vf18();
  virtual void startTrick(s32 variant, s32 trick);

  u8 _024[0xcc - 0x24];
  const EGG::Vector3f* mHeadPos; // 0x0cc, null for drivers without a place to look from
  u8 _0d0[0xd8 - 0xd0];
  ModelDirector* mModels[6];     // 0x0d8
  s32 mModelCount;               // 0x0f0
  u8 _0f4[0x2b4 - 0xf4];
  bool mIsLooking;               // 0x2b4
  u8 _2b5[0x2bc - 0x2b5];
  void* mLookTarget;             // 0x2bc
};
static_assert(sizeof(KartModel) == 0x2c0);

} // namespace Kart
