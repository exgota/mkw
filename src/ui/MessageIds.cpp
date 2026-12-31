// The numbers of messages that name things. Names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), UI/UI.hpp
#include <rk_types.h>
#include <system/ResourceManager.hpp>
#include <ui/Identifiers.hpp>

enum { MESSAGE_NONE = 9999 };

static inline bool isCup(s32 id) {
  return 0 <= id && id < 8;
}
static inline bool isBattleCup(s32 id) {
  return 0 <= id && id < 2;
}
static inline bool isArena(s32 id) {
  return System::DELFINO_PIER <= id && id < System::N64_SKYSCRAPER + 1;
}

extern "C" {
BOOL isMii(s32 characterId);

/// The name of a vehicle
u32 fn_1_32312C(s32 vehicleId) {
  if (0 > vehicleId || vehicleId >= System::PHANTOM + 1) {
    return MESSAGE_NONE;
  }
  s32 message = vehicleId + 9100;
  if (vehicleId >= System::STANDARD_BIKE_S) {
    message = vehicleId + 9132;
  }
  return message;
}

/// The name of a vehicle that battles use, with the color of its team
u32 fn_1_32315C(s32 vehicleId, s32 team) {
  if (vehicleId == System::STANDARD_KART_S && team == System::BATTLE_TEAM_RED) {
    return 9118;
  }
  if (vehicleId == System::STANDARD_KART_M && team == System::BATTLE_TEAM_RED) {
    return 9119;
  }
  if (vehicleId == System::STANDARD_KART_L && team == System::BATTLE_TEAM_RED) {
    return 9120;
  }
  if (vehicleId == System::STANDARD_KART_S && team == System::BATTLE_TEAM_BLUE) {
    return 9121;
  }
  if (vehicleId == System::STANDARD_KART_M && team == System::BATTLE_TEAM_BLUE) {
    return 9122;
  }
  if (vehicleId == System::STANDARD_KART_L && team == System::BATTLE_TEAM_BLUE) {
    return 9123;
  }
  if (vehicleId == System::STANDARD_BIKE_S && team == System::BATTLE_TEAM_RED) {
    return 9168;
  }
  if (vehicleId == System::STANDARD_BIKE_M && team == System::BATTLE_TEAM_RED) {
    return 9169;
  }
  if (vehicleId == System::STANDARD_BIKE_L && team == System::BATTLE_TEAM_RED) {
    return 9170;
  }
  if (vehicleId == System::STANDARD_BIKE_S && team == System::BATTLE_TEAM_BLUE) {
    return 9171;
  }
  if (vehicleId == System::STANDARD_BIKE_M && team == System::BATTLE_TEAM_BLUE) {
    return 9172;
  }
  if (vehicleId == System::STANDARD_BIKE_L && team == System::BATTLE_TEAM_BLUE) {
    return 9173;
  }
  return 0;
}

/// The name of a cup
u32 GetCupNameMsgId(s32 cupId) {
  return isCup(cupId) ? cupId + 9200 : MESSAGE_NONE;
}

u32 getArenaBmgId(s32 arenaId);

/// The name of a course, or of an arena
u32 getTrackBmgId(s32 courseId) {
  if (System::MARIO_CIRCUIT <= courseId && courseId < System::DELFINO_PIER) {
    return courseId + 9300;
  }
  if (getArenaBmgId(courseId) != MESSAGE_NONE) {
    return getArenaBmgId(courseId);
  }
  if (courseId == System::GALAXY_COLOSSEUM) {
    return 9208;
  }
  if (courseId == System::SUNSET_LUIGI_CIRCUIT) {
    return 9308;
  }
  return MESSAGE_NONE;
}

/// The name of a battle cup
u32 fn_1_323350(s32 cupId) {
  return isBattleCup(cupId) ? cupId + 9353 : MESSAGE_NONE;
}

/// The name of an arena
u32 getArenaBmgId(s32 arenaId) {
  return isArena(arenaId) ? arenaId + 9368 : MESSAGE_NONE;
}

/// A position
u32 GetPositionBMGId(u32 position) {
  return position + 1300;
}

/// The number that counts down when a player is about to be disqualified
u32 getOrangeOverlayBmgId(u32 number) {
  return number + 1201;
}

/// The name of a character
u32 fn_1_3233C0(s32 characterId, BOOL usesMiiName) {
  if (characterId < 0) {
    return MESSAGE_NONE;
  }
  if (!isMii(characterId)) {
    return characterId + 9000;
  }
  switch (characterId) {
  case UI::MII_S_A_MALE:
  case UI::MII_S_A_FEMALE:
  case UI::MII_M_A_MALE:
  case UI::MII_M_A_FEMALE:
  case UI::MII_L_A_MALE:
  case UI::MII_L_A_FEMALE:
    return usesMiiName ? 9050 : 9052;
  case UI::MII_S_B_MALE:
  case UI::MII_S_B_FEMALE:
  case UI::MII_M_B_MALE:
  case UI::MII_M_B_FEMALE:
  case UI::MII_L_B_MALE:
  case UI::MII_L_B_FEMALE:
    return usesMiiName ? 9051 : 9053;
  }
  return -1;
}

/// The name of a mission level
u32 GetMissionLevelNameMsgId(s32 level, BOOL isIcon) {
  return (isIcon ? 3700 : 3800) + level * 10;
}

/// The stars of a rank
u32 fn_1_323484(s32 rank) {
  return rank + 1424;
}
}
