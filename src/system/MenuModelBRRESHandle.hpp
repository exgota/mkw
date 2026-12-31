// Names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), 3D/Model/Menu/MenuModelMgr.hpp and
// 3D/Model/Menu/MenuDriverModel.hpp
#pragma once

#include "model/ModelDirector.hpp"

#include <rk_types.h>
#include <string.h>

/// Finds the resource file of a model that the menus show, and loads the model with its animations.
class MenuModelBRRESHandle {
public:
  enum BackModel { BACK_MODEL_STOPWATCH, BACK_MODEL_TROPHY, BACK_MODEL_FLAG, BACK_MODEL_BALLOON, BACK_MODEL_COUNT };

  MenuModelBRRESHandle();
  virtual ~MenuModelBRRESHandle();

  void bind(void*& data, const char* name);
  bool bindDriver(s32 character);
  bool bindKart(u8 playerIdx, s32 vehicle, s32 team);
  /// The model behind the menu
  bool bindBack(u8 backModel);

  bool loadDriver(ModelDirector* model, s32 character);
  /// Gives a driver the animations for sitting on the vehicles.
  void linkDriverAnimations(s32 playerIdx, ModelDirector* model, s32 character);
  bool loadKart(ModelDirector* model, s32 team);
  bool loadBack(ModelDirector* model);
  bool hasModel(const char* name);

  nw4r::g3d::ResFile getResFile() const { return mResFile; }

private:
  nw4r::g3d::ResFile mResFile; // 0x04
};
static_assert(sizeof(MenuModelBRRESHandle) == 0x8);

/// The name of an animation that a driver plays in the menus
class DriverModelAnmCalculator {
public:
  enum Kind {
    KIND_LOOP,
    KIND_WINK, ///< Changes textures, all others move the skeleton
    KIND_CHOSEN,
  };

  DriverModelAnmCalculator() : mType(ANM_TYPE_NONE) { memset(mName, 0, sizeof(mName)); }
  virtual ~DriverModelAnmCalculator() {}

  /// `vehicle` is -1 for the animations of the character selection.
  void determine(s32 character, s32 vehicle, s32 kind);
  /// How the names of the animations for a vehicle start
  static const char* getVehicleClassName(s32 vehicle);

  AnmType mType;    // 0x04
  char mName[0x10]; // 0x08
};
static_assert(sizeof(DriverModelAnmCalculator) == 0x18);
