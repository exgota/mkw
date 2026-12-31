// Names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), 3D/Model/Menu/MenuDriverModel.hpp
#include "system/MenuModelBRRESHandle.hpp"

#include "system/ResourceManager.hpp"
#include "system/WeightClass.hpp"

#include <stdio.h>

void DriverModelAnmCalculator::determine(s32 character, s32 vehicle, s32 kind) {
  if (kind == KIND_WINK) {
    snprintf(mName, sizeof(mName), "wink");
  } else {
    const char* kindName;
    switch (kind) {
    case KIND_CHOSEN:
      kindName = "gut";
      break;
    case KIND_LOOP:
      kindName = "wait";
      break;
    default:
      kindName = nullptr;
      break;
    }
    const char* separator = vehicle == -1 ? "_" : "-";
    snprintf(mName, sizeof(mName), "%s%s%s", getVehicleClassName(vehicle), separator, kindName);
  }
  if (kind == KIND_WINK) {
    mType = ANM_TYPE_TEX_PAT;
  } else {
    mType = ANM_TYPE_CHR;
  }
}

const char* DriverModelAnmCalculator::getVehicleClassName(s32 vehicle) {
  if (vehicle == -1) {
    return "sel";
  }
  if (vehicle < System::STANDARD_BIKE_S) {
    return "kart";
  }
  switch (getVehicleWeightClass(vehicle)) {
  case WEIGHT_CLASS_LIGHT:
    return "sdf_bike";
  case WEIGHT_CLASS_MEDIUM:
    if (vehicle == System::MACH_BIKE || vehicle == System::NITROCYCLE || vehicle == System::DOLPHIN_DASHER) {
      return "ma_bike";
    }
    return "mdf_bike";
  case WEIGHT_CLASS_HEAVY:
    if (vehicle == System::WARIO_BIKE || vehicle == System::SHOOTING_STAR || vehicle == System::PHANTOM) {
      return "lb_bike";
    }
    return "ldf_bike";
  }
  return nullptr;
}

/// The end of the name of an animation
extern "C" const char* fn_1_321A68(s32 kind) {
  switch (kind) {
  case DriverModelAnmCalculator::KIND_CHOSEN:
    return "gut";
  case DriverModelAnmCalculator::KIND_LOOP:
    return "wait";
  }
  return nullptr;
}

// The first vehicle of a character's weight class, which has the animations of all of the same kind

extern "C" s32 fn_1_321AA4(s32 character) {
  switch (getCharacterWeightClass(character)) {
  case WEIGHT_CLASS_LIGHT:
    return System::STANDARD_KART_S;
  case WEIGHT_CLASS_MEDIUM:
    return System::STANDARD_KART_M;
  case WEIGHT_CLASS_HEAVY:
    return System::STANDARD_KART_L;
  }
  return -1;
}

extern "C" s32 fn_1_321AFC(s32 character) {
  switch (getCharacterWeightClass(character)) {
  case WEIGHT_CLASS_LIGHT:
    return System::STANDARD_BIKE_S;
  case WEIGHT_CLASS_MEDIUM:
    return System::STANDARD_BIKE_M;
  case WEIGHT_CLASS_HEAVY:
    return System::STANDARD_BIKE_L;
  }
  return -1;
}

extern "C" s32 fn_1_321B54(s32 character) {
  switch (getCharacterWeightClass(character)) {
  case WEIGHT_CLASS_LIGHT:
    return System::STANDARD_BIKE_S;
  case WEIGHT_CLASS_MEDIUM:
    return System::MACH_BIKE;
  case WEIGHT_CLASS_HEAVY:
    return System::WARIO_BIKE;
  }
  return -1;
}
