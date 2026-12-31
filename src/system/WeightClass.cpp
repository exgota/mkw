#include "system/WeightClass.hpp"

#include "ui/Identifiers.hpp"

using namespace UI;

extern "C" {
bool characterIsUnlocked(s32 character, void* license);
bool IsKartUnlocked(u32 vehicle, void* license); // the same for vehicles
}

// A player's model keeps a pointer to its name here. The menus take their names from the message files.
const char* characterNames[] = {
    "Mario",     "Baby Peach", "Waluigi",      "Bowser",    "Baby Daisy", "Dry Bones",
    "Baby Mario", "Luigi",     "Toad",         "Donkey Kong", "Yoshi",    "Wario",
    "Baby Luigi", "Toadette",  "Koopa Troopa", "Daisy",     "Peach",      "Birdo",
    "Diddy Kong", "King Boo",  "Bowser Jr.",   "Bowser Bones", "Funky Kong", "Rosetta",
    "S Mii AM",  "S Mii AF",   "S Mii BM",     "S Mii BF",  "S Mii CM",   "S Mii CF",
    "M Mii AM",  "M Mii AF",   "M Mii BM",     "M Mii BF",  "M Mii CM",   "M Mii CF",
    "L Mii AM",  "L Mii AF",   "L Mii BM",     "L Mii BF",  "L Mii CM",   "L Mii CF",
    "M Mii",     "S Mii",      "L Mii",        "Peach3",    "Daisy3",     "Rosetta3",
};

extern const s32 sLightVehicles[] = {
    STANDARD_KART_S, BABY_BOOSTER, MINI_BEAST, CHEEP_CHARGER, RALLY_ROMPER, BLUE_FALCON,
    STANDARD_BIKE_S, BULLET_BIKE,  BIT_BIKE,   QUACKER,       MAGIKRUISER,  JET_BUBBLE,
};
extern const s32 sMediumVehicles[] = {
    STANDARD_KART_M, CLASSIC_DRAGSTER, WILD_WING, SUPER_BLOOPER, ROYAL_RACER, SPRINTER,
    STANDARD_BIKE_M, MACH_BIKE,        BON_BON,   RAPIDE,        NITROCYCLE,  DOLPHIN_DASHER,
};
extern const s32 sHeavyVehicles[] = {
    STANDARD_KART_L, OFFROADER,   FLAME_FLYER, PIRANHA_PROWLER, JETSETTER, HONEYCOUPE,
    STANDARD_BIKE_L, BOWSER_BIKE, WARIO_BIKE,  SHOOTING_STAR,   SPEAR,     PHANTOM,
};

extern const s32 sLightCharacters[] = {
    BABY_PEACH,   BABY_DAISY,     DRY_BONES,    BABY_MARIO,     TOAD,
    BABY_LUIGI,   TOADETTE,       KOOPA_TROOPA, MII_S_A_MALE,   MII_S_A_FEMALE,
    MII_S_B_MALE, MII_S_B_FEMALE, MII_S_C_MALE, MII_S_C_FEMALE, MII_S,
};
extern const s32 sMediumCharacters[] = {
    MARIO,        LUIGI,          PEACH,        DAISY,          YOSHI,        BIRDO,
    DIDDY_KONG,   BOWSER_JR,      MII_M_A_MALE, MII_M_A_FEMALE, MII_M_B_MALE, MII_M_B_FEMALE,
    MII_M_C_MALE, MII_M_C_FEMALE, MII_M,        PEACH_BIKER,    DAISY_BIKER,
};
extern const s32 sHeavyCharacters[] = {
    WALUIGI,      BOWSER,         DONKEY_KONG,  WARIO,          KING_BOO,     DRY_BOWSER,
    FUNKY_KONG,   ROSALINA,       MII_L_A_MALE, MII_L_A_FEMALE, MII_L_B_MALE, MII_L_B_FEMALE,
    MII_L_C_MALE, MII_L_C_FEMALE, MII_L,        ROSALINA_BIKER,
};

extern const s32 sVehicleCounts[] = {ARRAY_SIZE(sLightVehicles), ARRAY_SIZE(sMediumVehicles),
                                     ARRAY_SIZE(sHeavyVehicles)};
extern const s32 sCharacterCounts[] = {ARRAY_SIZE(sLightCharacters), ARRAY_SIZE(sMediumCharacters),
                                       ARRAY_SIZE(sHeavyCharacters)};

s32 getVehicleCount(s32 weightClass) {
  switch (weightClass) {
  case WEIGHT_CLASS_LIGHT:
    return ARRAY_SIZE(sLightVehicles);
  case WEIGHT_CLASS_MEDIUM:
    return ARRAY_SIZE(sMediumVehicles);
  case WEIGHT_CLASS_HEAVY:
    return ARRAY_SIZE(sHeavyVehicles);
  }
  return 0;
}

s32 getCharacterCount(s32 weightClass) {
  switch (weightClass) {
  case WEIGHT_CLASS_LIGHT:
    return ARRAY_SIZE(sLightCharacters);
  case WEIGHT_CLASS_MEDIUM:
    return ARRAY_SIZE(sMediumCharacters);
  case WEIGHT_CLASS_HEAVY:
    return ARRAY_SIZE(sHeavyCharacters);
  case WEIGHT_CLASS_NONE:
    return ARRAY_SIZE(sLightCharacters) + ARRAY_SIZE(sMediumCharacters) + ARRAY_SIZE(sHeavyCharacters);
  }
  return 0;
}

s32 getVehicleWeightClass(s32 vehicle) {
  for (s32 i = 0; i < ARRAY_SIZE(sLightVehicles); i++) {
    if (vehicle == sLightVehicles[i]) {
      return WEIGHT_CLASS_LIGHT;
    }
  }
  for (s32 i = 0; i < ARRAY_SIZE(sMediumVehicles); i++) {
    if (vehicle == sMediumVehicles[i]) {
      return WEIGHT_CLASS_MEDIUM;
    }
  }
  for (s32 i = 0; i < ARRAY_SIZE(sHeavyVehicles); i++) {
    if (vehicle == sHeavyVehicles[i]) {
      return WEIGHT_CLASS_HEAVY;
    }
  }
  return WEIGHT_CLASS_NONE;
}

s32 getCharacterWeightClass(s32 character) {
  for (s32 i = 0; i < ARRAY_SIZE(sLightCharacters); i++) {
    if (character == sLightCharacters[i]) {
      return WEIGHT_CLASS_LIGHT;
    }
  }
  for (s32 i = 0; i < ARRAY_SIZE(sMediumCharacters); i++) {
    if (character == sMediumCharacters[i]) {
      return WEIGHT_CLASS_MEDIUM;
    }
  }
  for (s32 i = 0; i < ARRAY_SIZE(sHeavyCharacters); i++) {
    if (character == sHeavyCharacters[i]) {
      return WEIGHT_CLASS_HEAVY;
    }
  }
  return WEIGHT_CLASS_NONE;
}

const s32* getVehicles(s32 weightClass) {
  switch (weightClass) {
  case WEIGHT_CLASS_LIGHT:
    return sLightVehicles;
  case WEIGHT_CLASS_MEDIUM:
    return sMediumVehicles;
  case WEIGHT_CLASS_HEAVY:
    return sHeavyVehicles;
  }
  return nullptr;
}

s32 getVehicleForCharacter(s32 character, u8 idx) { return getVehicles(getCharacterWeightClass(character))[idx]; }

const s32* getCharacters(s32 weightClass) {
  switch (weightClass) {
  case WEIGHT_CLASS_LIGHT:
    return sLightCharacters;
  case WEIGHT_CLASS_MEDIUM:
    return sMediumCharacters;
  case WEIGHT_CLASS_HEAVY:
    return sHeavyCharacters;
  }
  return nullptr;
}

bool isVehicleAvailable(u32 vehicle, s32 restriction) {
  if (restriction != VEHICLE_RESTRICTION_BIKES) {
    switch (vehicle) {
    case STANDARD_KART_S:
    case STANDARD_KART_M:
    case STANDARD_KART_L:
    case BABY_BOOSTER:
    case CLASSIC_DRAGSTER:
    case OFFROADER:
    case MINI_BEAST:
    case WILD_WING:
    case FLAME_FLYER:
      return true;
    case CHEEP_CHARGER:
    case SUPER_BLOOPER:
    case PIRANHA_PROWLER:
    case RALLY_ROMPER:
    case ROYAL_RACER:
    case JETSETTER:
    case BLUE_FALCON:
    case SPRINTER:
    case HONEYCOUPE:
      return IsKartUnlocked(vehicle, nullptr);
    }
  }
  if (restriction != VEHICLE_RESTRICTION_KARTS) {
    switch (vehicle) {
    case STANDARD_BIKE_S:
    case STANDARD_BIKE_M:
    case STANDARD_BIKE_L:
    case BULLET_BIKE:
    case MACH_BIKE:
    case BOWSER_BIKE:
    case BIT_BIKE:
    case BON_BON:
    case WARIO_BIKE:
      return true;
    case QUACKER:
    case RAPIDE:
    case SHOOTING_STAR:
    case MAGIKRUISER:
    case NITROCYCLE:
    case SPEAR:
    case JET_BUBBLE:
    case DOLPHIN_DASHER:
    case PHANTOM:
      return IsKartUnlocked(vehicle, nullptr);
    }
  }
  return false;
}

bool isCharacterAvailable(s32 character) { return characterIsUnlocked(character, nullptr); }

bool isMiiOutfitA(s32 character) {
  switch (character) {
  case MII_S_A_MALE:
  case MII_S_A_FEMALE:
  case MII_M_A_MALE:
  case MII_M_A_FEMALE:
  case MII_L_A_MALE:
  case MII_L_A_FEMALE:
    return true;
  }
  return false;
}

bool isMiiOutfitB(s32 character) {
  switch (character) {
  case MII_S_B_MALE:
  case MII_S_B_FEMALE:
  case MII_M_B_MALE:
  case MII_M_B_FEMALE:
  case MII_L_B_MALE:
  case MII_L_B_FEMALE:
    return true;
  }
  return false;
}
