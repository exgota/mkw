// Layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Mii/MiiHeadsModel.hpp
#pragma once

#include "model/ModelDirector.hpp"

namespace System {
class Mii;
}

/// The head of a Mii on another model.
class MiiHeadsModel : public ModelDirector {
public:
  MiiHeadsModel(u32 type, ModelDirector* bodyModel, u32 id, System::Mii* mii, s32 headType);
  virtual ~MiiHeadsModel();

  void setPositionAndScale(f32 x, f32 y, f32 scale);

  System::Mii* mMii; // 0x4c
  ModelDirector* mBodyModel; // 0x50
  u32 mId; // 0x54
  u8 _58[0x70 - 0x58];
};
static_assert(sizeof(MiiHeadsModel) == 0x70);
