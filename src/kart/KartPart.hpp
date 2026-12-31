#pragma once

#define KART_PART_HPP_INCLUDED

// Layout and virtual table order informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW)
// MarioKartWii/Kart/KartPart.hpp

#include "KartObjectProxy.hpp"
#include "KartSettings.hpp"
#include "egg/math/eggMatrix.hpp"
#include "egg/math/eggVector.hpp"

class ModelDirector;
class ModelDirectorPair;

namespace Kart {

class KartPart : public KartObjectProxy {
public:
  KartPart(const KartSettings& kartSettings, u32 thing);

  virtual ~KartPart() {}                                       // 0x08
  virtual void setVisible(bool visible);                       // 0x0c
  virtual void load(void* brresHandle);                        // 0x10
  virtual void createModelDirectors(void* brresHandle);        // 0x14
  virtual bool loadModel(void* brresHandle);                   // 0x18
  virtual void updateMatrix();                                 // 0x1c
  virtual void updateClipDistance();                           // 0x20
  virtual void vf_24() {                                       // 0x24
    if (mIsModelLoaded) {
      mPartType = 5;
      updateClipDistance();
    }
  }
  virtual void applyStarColors();                              // 0x28
  virtual void updateVisibility();                             // 0x2c
  virtual void setTEVSwapMode();                               // 0x30
  virtual void updateModelDrawPriority(u32 prio);              // 0x34
  virtual void setModelScale(const EGG::Vector3f& scale);      // 0x38
  virtual void setModelMtx(const EGG::Matrix34f& mtx);         // 0x3c
  virtual void toggleModelVisible(bool visible);               // 0x40

  const EGG::Matrix34f& getTransfoMtx() const { return mTransfoMtx; }
  EGG::Matrix34f& transfoMtx() { return mTransfoMtx; }

  EGG::Vector3f mScale;          // 0x10
  EGG::Matrix34f mTransfoMtx;    // 0x1c
  EGG::Matrix34f mTranslationMtx;// 0x4c
  ModelDirector* mModel;         // 0x7c
  u32 mPartType;                 // 0x80
  ModelDirectorPair* mLodModel;  // 0x84
  ModelDirector* mSecondModel;   // 0x88
  bool mIsModelLoaded;           // 0x8c
  u8 _8d[3];                     // 0x8d
};
static_assert(sizeof(KartPart) == 0x90);

} // namespace Kart
