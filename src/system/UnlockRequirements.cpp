#include "system/UnlockRequirements.hpp"

#include "system/RaceConfig.hpp"
#include "system/SaveDataManager.hpp"
#include "ui/Identifiers.hpp"

extern "C" {
int IsCupUnlocked(int cup, int engineClass, int isMirror, int checksAllLicenses); // is a cup unlocked
int characterIsUnlocked(int character, int checksAllLicenses);
int IsKartUnlocked(int vehicle, int checksAllLicenses); // is a vehicle unlocked
int isFastStaffGhostUnlocked(int course);           // 1 for the normal staff ghost, 2 for the fast one
}

using namespace System;

enum { CUP_COUNT = 8, COURSE_COUNT = 32, FAST_STAFF_GHOST = 2 };

/// The cups of the mirror mode are stored like those of a fourth engine class.
enum { ENGINE_CLASS_50, ENGINE_CLASS_100, ENGINE_CLASS_150, ENGINE_CLASS_MIRROR };

/// The results of a cup, as they are stored in the license
enum Trophy { TROPHY_GOLD, TROPHY_SILVER, TROPHY_BRONZE, TROPHY_NONE };

/// Three stars are rank 0, one star is rank 2.
enum { RANK_ONE_STAR = 2 };

static inline bool hasTrophy(License* license, int cup, int engineClass) {
  bool result = false;
  if (license->cupResult(engineClass, cup).mTime.mIsValid &&
      license->cupResult(engineClass, cup).mType != TROPHY_NONE) {
    result = true;
  }
  return result;
}

static inline bool hasTrophies(License* license, int cup1, int cup2, int engineClass) {
  bool result = false;
  if (license->cupResult(engineClass, cup1).mTime.mIsValid &&
      license->cupResult(engineClass, cup1).mType != TROPHY_NONE &&
      license->cupResult(engineClass, cup2).mTime.mIsValid &&
      license->cupResult(engineClass, cup2).mType != TROPHY_NONE) {
    result = true;
  }
  return result;
}

bool isUnlockConditionMet(int condition) {
  License* license = SaveDataManager::spInstance->getCurrentLicense();
  switch (condition) {
  case 0:
  case 1:
  case 2:
  case 3: {
    int isMirror = condition == 3;
    int engineClass = condition - isMirror;
    if (IsCupUnlocked(STAR_CUP, engineClass, isMirror, false)) {
      return false;
    }
    return hasTrophies(license, MUSHROOM_CUP, FLOWER_CUP, engineClass + isMirror);
  }
  case 4:
  case 5:
  case 6:
  case 7: {
    int isMirror = condition == 7;
    int engineClass = condition - 4 - isMirror;
    if (IsCupUnlocked(SPECIAL_CUP, engineClass, isMirror, false)) {
      return false;
    }
    return hasTrophy(license, STAR_CUP, engineClass + isMirror);
  }
  case 8:
  case 9:
  case 10:
  case 11: {
    int isMirror = condition == 11;
    int engineClass = condition - 8 - isMirror;
    if (IsCupUnlocked(LEAF_CUP, engineClass, isMirror, false)) {
      return false;
    }
    return hasTrophies(license, SHELL_CUP, BANANA_CUP, engineClass + isMirror);
  }
  case 12:
  case 13:
  case 14:
  case 15: {
    int isMirror = condition == 15;
    int engineClass = condition - 12 - isMirror;
    if (IsCupUnlocked(LIGHTNING_CUP, engineClass, isMirror, false)) {
      return false;
    }
    return hasTrophy(license, LEAF_CUP, engineClass + isMirror);
  }
  case 16:
    if (SaveDataManager::spInstance->getCurrentLicense()->unlockFlags().get(UNLOCK_MIRROR_MODE)) {
      return false;
    }
    for (int cup = 0; cup < CUP_COUNT; cup++) {
      if (!hasGoldTrophy(cup, ENGINE_CLASS_150)) {
        return false;
      }
    }
    return true;
  case 17:
    if (characterIsUnlocked(UI::DRY_BONES, false)) {
      return false;
    }
    return hasGoldTrophy(LEAF_CUP, ENGINE_CLASS_100);
  case 18: {
    if (characterIsUnlocked(UI::TOADETTE, false)) {
      return false;
    }
    for (int course = 0; course < COURSE_COUNT; course++) {
      if (!license->getCourseLeaderboardEntry(0, (CourseId)course)->mTime.mIsValid) {
        return false;
      }
    }
    return true;
  }
  case 19:
    if (characterIsUnlocked(UI::TOADETTE, false)) {
      return false;
    }
    return license->wifiWins() >= 1000;
  case 20:
    if (characterIsUnlocked(UI::BABY_DAISY, false)) {
      return false;
    }
    return hasStars(MUSHROOM_CUP, SPECIAL_CUP, ENGINE_CLASS_50);
  case 21:
    if (characterIsUnlocked(UI::BABY_LUIGI, false)) {
      return false;
    }
    return countFastStaffGhosts() >= 8;
  case 35:
    if (characterIsUnlocked(UI::BABY_LUIGI, false)) {
      return false;
    }
    return license->ghostRaceWins() >= 100;
  case 22:
    if (characterIsUnlocked(UI::DIDDY_KONG, false)) {
      return false;
    }
    return hasGoldTrophy(LIGHTNING_CUP, ENGINE_CLASS_50);
  case 23:
    if (characterIsUnlocked(UI::BOWSER_JR, false)) {
      return false;
    }
    return hasStars(SHELL_CUP, LIGHTNING_CUP, ENGINE_CLASS_100);
  case 24:
    if (characterIsUnlocked(UI::DAISY, false)) {
      return false;
    }
    return hasGoldTrophy(SPECIAL_CUP, ENGINE_CLASS_150);
  case 25: {
    if (characterIsUnlocked(UI::BIRDO, false)) {
      return false;
    }
    int count = 0;
    for (int course = 0; course < COURSE_COUNT; course++) {
      if (license->getCourseLeaderboardEntry(0, (CourseId)course)->mTime.mIsValid) {
        count++;
        if (count >= 16) {
          return true;
        }
      }
    }
    return false;
  }
  case 36:
    if (characterIsUnlocked(UI::BIRDO, false)) {
      return false;
    }
    return license->wifiWins() >= 250;
  case 26:
    if (characterIsUnlocked(UI::ROSALINA, false)) {
      return false;
    }
    return hasStars(MUSHROOM_CUP, LIGHTNING_CUP, ENGINE_CLASS_MIRROR);
  case 27:
    if (characterIsUnlocked(UI::ROSALINA, false)) {
      return false;
    }
    return SaveDataManager::spInstance->hasGalaxySave() && license->raceCount() + license->battleCount() >= 50;
  case 28:
    if (characterIsUnlocked(UI::DRY_BOWSER, false)) {
      return false;
    }
    return hasStars(MUSHROOM_CUP, SPECIAL_CUP, ENGINE_CLASS_150);
  case 29:
    if (characterIsUnlocked(UI::FUNKY_KONG, false)) {
      return false;
    }
    return countFastStaffGhosts() >= 4;
  case 30:
    if (characterIsUnlocked(UI::FUNKY_KONG, false)) {
      return false;
    }
    return license->ghostRaceWins() >= 25;
  case 31:
    if (characterIsUnlocked(UI::KING_BOO, false)) {
      return false;
    }
    return hasGoldTrophy(STAR_CUP, ENGINE_CLASS_50);
  case 32:
    if (license->unlockFlags().get(UNLOCK_MII_A)) {
      return false;
    }
    return hasGoldTrophy(SPECIAL_CUP, ENGINE_CLASS_100);
  case 33:
    if (license->unlockFlags().get(UNLOCK_MII_B)) {
      return false;
    }
    return countFastStaffGhosts() >= 32;
  case 34:
    if (license->unlockFlags().get(UNLOCK_MII_B)) {
      return false;
    }
    return license->wifiWins() >= 5000;
  case 37:
    if (IsKartUnlocked(UI::CHEEP_CHARGER, false)) {
      return false;
    }
    return hasStars(SHELL_CUP, LIGHTNING_CUP, ENGINE_CLASS_50);
  case 38:
    if (IsKartUnlocked(UI::RALLY_ROMPER, false)) {
      return false;
    }
    return countFastStaffGhosts() >= 1;
  case 39:
    if (IsKartUnlocked(UI::RALLY_ROMPER, false)) {
      return false;
    }
    return license->wifiWins() >= 50;
  case 40:
    if (IsKartUnlocked(UI::BLUE_FALCON, false)) {
      return false;
    }
    return hasGoldTrophy(LIGHTNING_CUP, ENGINE_CLASS_MIRROR);
  case 41:
    if (IsKartUnlocked(UI::SUPER_BLOOPER, false)) {
      return false;
    }
    return hasGoldTrophy(LEAF_CUP, ENGINE_CLASS_50);
  case 42:
    if (IsKartUnlocked(UI::ROYAL_RACER, false)) {
      return false;
    }
    return hasGoldTrophy(LEAF_CUP, ENGINE_CLASS_150);
  case 43:
    if (IsKartUnlocked(UI::SPRINTER, false)) {
      return false;
    }
    return countFastStaffGhosts() >= 24;
  case 60:
    if (IsKartUnlocked(UI::SPRINTER, false)) {
      return false;
    }
    return license->wifiWins() >= 3000;
  case 44:
    if (IsKartUnlocked(UI::PIRANHA_PROWLER, false)) {
      return false;
    }
    return hasGoldTrophy(SPECIAL_CUP, ENGINE_CLASS_50);
  case 45:
    if (IsKartUnlocked(UI::JETSETTER, false)) {
      return false;
    }
    return hasStars(SHELL_CUP, LIGHTNING_CUP, ENGINE_CLASS_150);
  case 46:
    if (IsKartUnlocked(UI::HONEYCOUPE, false)) {
      return false;
    }
    return hasGoldTrophy(LIGHTNING_CUP, ENGINE_CLASS_150);
  case 47:
    if (IsKartUnlocked(UI::QUACKER, false)) {
      return false;
    }
    return hasGoldTrophy(STAR_CUP, ENGINE_CLASS_150);
  case 48: {
    if (IsKartUnlocked(UI::MAGIKRUISER, false)) {
      return false;
    }
    int count = 0;
    for (int course = 0; course < COURSE_COUNT; course++) {
      if (license->getCourseLeaderboardEntry(0, (CourseId)course)->mTime.mIsValid) {
        count++;
        if (count >= 8) {
          return true;
        }
      }
    }
    return false;
  }
  case 49:
    if (IsKartUnlocked(UI::MAGIKRUISER, false)) {
      return false;
    }
    return license->ghostRaceWins() >= 5;
  case 50:
    if (IsKartUnlocked(UI::JET_BUBBLE, false)) {
      return false;
    }
    return hasGoldTrophy(LEAF_CUP, ENGINE_CLASS_MIRROR);
  case 51:
    if (IsKartUnlocked(UI::RAPIDE, false)) {
      return false;
    }
    return hasGoldTrophy(LIGHTNING_CUP, ENGINE_CLASS_100);
  case 52:
    if (IsKartUnlocked(UI::NITROCYCLE, false)) {
      return false;
    }
    return hasStars(MUSHROOM_CUP, SPECIAL_CUP, ENGINE_CLASS_100);
  case 53:
    if (IsKartUnlocked(UI::DOLPHIN_DASHER, false)) {
      return false;
    }
    return hasGoldTrophy(STAR_CUP, ENGINE_CLASS_MIRROR);
  case 54:
    if (IsKartUnlocked(UI::SHOOTING_STAR, false)) {
      return false;
    }
    return hasGoldTrophy(STAR_CUP, ENGINE_CLASS_100);
  case 55:
    if (IsKartUnlocked(UI::SPEAR, false)) {
      return false;
    }
    return countFastStaffGhosts() >= 12;
  case 56:
    if (IsKartUnlocked(UI::SPEAR, false)) {
      return false;
    }
    return license->ghostRaceWins() >= 200;
  case 57:
    if (IsKartUnlocked(UI::PHANTOM, false)) {
      return false;
    }
    return hasGoldTrophy(SPECIAL_CUP, ENGINE_CLASS_MIRROR);
  case 58:
    if (license->unlockFlags().get(UNLOCK_BATTLE_STAGES_1)) {
      return false;
    }
    return hasTrophies(license, SPECIAL_CUP, LIGHTNING_CUP, ENGINE_CLASS_50);
  case 59:
    if (license->unlockFlags().get(UNLOCK_BATTLE_STAGES_2)) {
      return false;
    }
    return hasTrophies(license, SPECIAL_CUP, LIGHTNING_CUP, ENGINE_CLASS_100);
  }
  return false;
}

bool hasGoldTrophy(int cup, int engineClass) {
  License* license = SaveDataManager::spInstance->getCurrentLicense();
  return license->cupResult(engineClass, cup).mTime.mIsValid &&
         license->cupResult(engineClass, cup).mType == TROPHY_GOLD;
}

bool hasStars(int firstCup, int lastCup, int engineClass) {
  License* license = SaveDataManager::spInstance->getCurrentLicense();
  for (int cup = firstCup; cup <= lastCup; cup++) {
    const License::Cup& result = license->cupResult(engineClass, cup);
    if (!result.mTime.mIsValid || result.mRank > RANK_ONE_STAR) {
      return false;
    }
  }
  return true;
}

int countFastStaffGhosts() {
  int count = 0;
  for (int course = 0; course < COURSE_COUNT; course++) {
    if (isFastStaffGhostUnlocked(course) == FAST_STAFF_GHOST) {
      count++;
    }
  }
  return count;
}

bool isRequiredRaceCountReached(int unlockFlag) {
  License* license = SaveDataManager::spInstance->getCurrentLicense();
  if (license->unlockFlags().get(unlockFlag)) {
    return false;
  }
  int required = getRequiredRaceCount(unlockFlag);
  int count = license->raceCount() + license->battleCount();
  return required >= 0 && required <= count;
}

int getRequiredRaceCount(int unlockFlag) {
  switch (unlockFlag) {
  case 52:
    return 4800;
  case 0:
    return 1050;
  case 1:
    return 2550;
  case 2:
    return 1950;
  case 3:
    return 3150;
  case 4:
    return 450;
  case 5:
    return 3450;
  case 6:
    return 2850;
  case 7:
    return 1350;
  case 11:
    return 4950;
  case 8:
    return 4350;
  case 10:
    return 2250;
  case 9:
    return 750;
  case 12:
    return 1650;
  case 13:
    return 5100;
  case 34:
    return 1800;
  case 35:
    return 1200;
  case 36:
    return 4200;
  case 37:
    return 300;
  case 38:
    return 2700;
  case 39:
    return 4650;
  case 40:
    return 600;
  case 41:
    return 4500;
  case 42:
    return 3000;
  case 43:
    return 2400;
  case 44:
    return 900;
  case 45:
    return 3900;
  case 46:
    return 2100;
  case 47:
    return 3300;
  case 48:
    return 3750;
  case 49:
    return 1500;
  case 50:
    return 3600;
  case 51:
    return 4050;
  default:
    return -1;
  }
}

int getUnlockFlagOfCondition(int condition) {
  switch (condition) {
  case 0:
    return 14;
  case 1:
    return 15;
  case 2:
    return 16;
  case 3:
    return 17;
  case 4:
    return 18;
  case 5:
    return 19;
  case 6:
    return 20;
  case 7:
    return 21;
  case 8:
    return 22;
  case 9:
    return 23;
  case 10:
    return 24;
  case 11:
    return 25;
  case 12:
    return 26;
  case 13:
    return 27;
  case 14:
    return 28;
  case 15:
    return 29;
  case 16:
    return 52;
  case 17:
    return 0;
  case 18:
  case 19:
    return 1;
  case 20:
    return 2;
  case 21:
  case 35:
    return 3;
  case 22:
    return 4;
  case 23:
    return 5;
  case 24:
    return 6;
  case 25:
  case 36:
    return 7;
  case 26:
  case 27:
    return 11;
  case 28:
    return 8;
  case 29:
  case 30:
    return 10;
  case 31:
    return 9;
  case 32:
    return 12;
  case 33:
  case 34:
    return 13;
  case 37:
    return 34;
  case 38:
  case 39:
    return 35;
  case 40:
    return 36;
  case 41:
    return 37;
  case 42:
    return 38;
  case 43:
  case 60:
    return 39;
  case 44:
    return 40;
  case 45:
    return 41;
  case 46:
    return 42;
  case 47:
    return 43;
  case 48:
  case 49:
    return 44;
  case 50:
    return 45;
  case 51:
    return 46;
  case 52:
    return 47;
  case 53:
    return 48;
  case 54:
    return 49;
  case 55:
  case 56:
    return 50;
  case 57:
    return 51;
  case 58:
    return 30;
  case 59:
    return 31;
  default:
    return 58;
  }
}

int getCharacterOfCondition(int condition) {
  return getCharacterOfUnlockFlag(getUnlockFlagOfCondition(condition));
}

int getCharacterOfUnlockFlag(int unlockFlag) {
  switch (unlockFlag) {
  case 0:
    return 5;
  case 1:
    return 13;
  case 2:
    return 4;
  case 3:
    return 12;
  case 4:
    return 18;
  case 5:
    return 20;
  case 6:
    return 15;
  case 7:
    return 17;
  case 11:
    return 23;
  case 8:
    return 21;
  case 10:
    return 22;
  case 9:
    return 19;
  case 12:
    return 24;
  case 13:
    return 26;
  default:
    return -1;
  }
}

int getVehicleOfCondition(int condition) {
  return getVehicleOfUnlockFlag(getUnlockFlagOfCondition(condition));
}

int getVehicleOfUnlockFlag(int unlockFlag) {
  switch (unlockFlag) {
  case 34:
    return 9;
  case 35:
    return 12;
  case 36:
    return 15;
  case 37:
    return 10;
  case 38:
    return 13;
  case 39:
    return 16;
  case 40:
    return 11;
  case 41:
    return 14;
  case 42:
    return 17;
  case 43:
    return 27;
  case 44:
    return 30;
  case 45:
    return 33;
  case 46:
    return 28;
  case 47:
    return 31;
  case 48:
    return 34;
  case 49:
    return 29;
  case 50:
    return 32;
  case 51:
    return 35;
  case 30:
    return 19;
  case 31:
    return 1;
  default:
    return -1;
  }
}
