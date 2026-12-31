#pragma once

#include <rk_types.h>

/// Karts and characters are split into three weight classes. A character can only drive the vehicles of its class.
enum WeightClass {
  WEIGHT_CLASS_NONE = -1, ///< As the argument of a count: all classes together
  WEIGHT_CLASS_LIGHT,
  WEIGHT_CLASS_MEDIUM,
  WEIGHT_CLASS_HEAVY,
};

/// Which vehicles a race allows
enum VehicleRestriction {
  VEHICLE_RESTRICTION_KARTS,
  VEHICLE_RESTRICTION_BIKES,
  VEHICLE_RESTRICTION_NONE,
};

extern "C" {
s32 getVehicleCount(s32 weightClass);
s32 getCharacterCount(s32 weightClass);
s32 getVehicleWeightClass(s32 vehicle);
s32 getCharacterWeightClass(s32 character);
const s32* getVehicles(s32 weightClass);
/// The vehicle at one position of the character's vehicle menu
s32 getVehicleForCharacter(s32 character, u8 idx);
const s32* getCharacters(s32 weightClass);
/// True if the vehicle is unlocked and the race allows it
bool isVehicleAvailable(u32 vehicle, s32 restriction);
bool isCharacterAvailable(s32 character);
/// True for the characters that show a Mii in outfit A or B
bool isMiiOutfitA(s32 character);
bool isMiiOutfitB(s32 character);
}
