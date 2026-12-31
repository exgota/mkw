// What a player has to do for the cups, characters, vehicles and other extras that are locked at first. Everything can
// be had in two ways: by meeting its condition, or by simply playing often enough.
#pragma once

#include <rk_types.h>

namespace System {

/// The bits of a license's UnlockFlags
enum UnlockFlag {
  UNLOCK_CHARACTERS = 0,
  UNLOCK_MII_A = 12,
  UNLOCK_MII_B = 13,
  UNLOCK_STAR_CUP = 14,      // four in a row: 50cc, 100cc, 150cc and mirror mode
  UNLOCK_SPECIAL_CUP = 18,   // the same
  UNLOCK_LEAF_CUP = 22,      // the same
  UNLOCK_LIGHTNING_CUP = 26, // the same
  UNLOCK_BATTLE_STAGES_1 = 30,
  UNLOCK_BATTLE_STAGES_2 = 31,
  UNLOCK_VEHICLES = 34,
  UNLOCK_MIRROR_MODE = 52,
  UNLOCK_NONE = 58,
};

enum { UNLOCK_CONDITION_COUNT = 61 };

} // namespace System

extern "C" {

/// Whether the player has met the condition, but does not have the thing it unlocks yet
bool isUnlockConditionMet(int condition);

bool hasGoldTrophy(int cup, int engineClass);
/// Whether the player has at least one star in all cups from the first to the last one
bool hasStars(int firstCup, int lastCup, int engineClass);
/// The number of courses on which the player has unlocked the fast staff ghost
int countFastStaffGhosts();

/// Whether the player has played often enough, but does not have the thing yet
bool isRequiredRaceCountReached(int unlockFlag);
int getRequiredRaceCount(int unlockFlag);

int getUnlockFlagOfCondition(int condition);
/// -1 if it does not unlock a character
int getCharacterOfCondition(int condition);
int getCharacterOfUnlockFlag(int unlockFlag);
/// -1 if it does not unlock a vehicle
int getVehicleOfCondition(int condition);
int getVehicleOfUnlockFlag(int unlockFlag);
}
