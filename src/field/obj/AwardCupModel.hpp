#pragma once

// Class layout adapted from Pulsar (GameSource/MarioKartWii/3D/Model/Awards.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <egg/core/eggDisposer.hpp>
#include <egg/math/eggVector.hpp>

#include <rk_types.h>

namespace EGG {
class Effect;
class EffectResource;
} // namespace EGG

class ModelDirector;

//! @brief The trophy of the award ceremony.
class AwardCupModel {
private:
  EGG::TDisposer<AwardCupModel> mDisposer; // 0x00

  // The vtable pointer is at 0x10.
public:
  enum Metal { METAL_GOLD = 1, METAL_SILVER = 2, METAL_BRONZE = 3 };
  enum State { STATE_IDLE, STATE_ENTERING };

  static AwardCupModel* sInstance;

  static AwardCupModel* createInstance();
  static void destroyInstance();

  AwardCupModel();
  ~AwardCupModel();

  //! @param cupId The cup, or 8 for the trophy of VS races and battles.
  //! @param position The best position of the local players.
  virtual void load(u32 cupId, u8 position); // 0x08
  virtual void prepare();                    // 0x0c
  virtual void update();                     // 0x10
  virtual void activate();                   // 0x14

  void updatePosition();
  void updateRotation();
  void updateEffect();
  void reset();

private:
  ModelDirector* mModel;                // 0x14
  u8 mMetal;                            // 0x18, one of Metal
  s32 mState;                           // 0x1c, one of State
  EGG::Vector3f mPosition;              // 0x20
  EGG::Vector3f mScale;                 // 0x2c
  EGG::Vector3f mRotation;              // 0x38
  f32 mRotationSpeed;                   // 0x44, degrees per frame
  f32 mPhase;                           // 0x48, of the entrance in degrees
  EGG::Effect* mEffect;                 // 0x4c, in the metal of the trophy
  EGG::Effect* mGoldEffect;             // 0x50
  EGG::Effect* mSilverEffect;           // 0x54
  EGG::Effect* mBronzeEffect;           // 0x58
  EGG::EffectResource* mEffectResource; // 0x5c
  u8 _60[0x64 - 0x60];
  bool mIsActive;                       // 0x64
};
