#include <system/RaceGlobals.hpp>
#include <system/RaceManager.hpp>
#include <kart/KartObjectManager.hpp>
#include <battle/CoinManager.hpp>
#include <field/VectorUtil.hpp>

namespace RaceGlobals {

u8 playerCount;
bool isOnline;
bool isVersus;
bool isBattle;
bool isTimeTrial;
bool isTeamMode;

s32 frame;
s32 frameMod2;
u32 frameMod4;
s32 frameMod8;

} // namespace RaceGlobals

extern "C" {
f32 lbl_1_bss_61F0;
bool lbl_1_bss_61F4;
static char pad_809c38d5[3] __attribute__((force_export));
}

extern "C" void RaceGlobals_init() {
  using namespace RaceGlobals;

  playerCount = System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;

  switch (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode) {
  case System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL:
  case System::RaceConfig::Settings::GAMEMODE_GHOST_RACE:
  case System::RaceConfig::Settings::GAMEMODE_UNKNOWN:
  default:
    isVersus = false;
    isOnline = false;
    isBattle = false;
    isTimeTrial = true;
    break;
  case System::RaceConfig::Settings::GAMEMODE_BATTLE:
    isVersus = false;
    isOnline = false;
    isBattle = true;
    isTimeTrial = false;
    break;
  case System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS:
  case System::RaceConfig::Settings::GAMEMODE_PUBLIC_VS:
    isVersus = false;
    isOnline = true;
    isBattle = false;
    isTimeTrial = false;
    break;
  case System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE:
  case System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE:
    isVersus = false;
    isOnline = true;
    isBattle = true;
    isTimeTrial = false;
    break;
  case System::RaceConfig::Settings::GAMEMODE_GRAND_PRIX:
  case System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT:
  case System::RaceConfig::Settings::GAMEMODE_AWARDS:
  case System::RaceConfig::Settings::GAMEMODE_CREDITS:
    isVersus = false;
    isOnline = false;
    isBattle = false;
    isTimeTrial = false;
    break;
  case System::RaceConfig::Settings::GAMEMODE_VS_RACE:
    isVersus = true;
    isOnline = false;
    isBattle = false;
    isTimeTrial = false;
    break;
  }

  isTeamMode = (System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
                             System::RaceConfig::Settings::MODE_FLAG_TEAMS) != 0;

  switch (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId) {
  case System::GCN_COOKIE_LAND:
    lbl_1_bss_61F0 = 150.0f;
    break;
  case System::GBA_BATTLE_COURSE_3:
    lbl_1_bss_61F0 = 200.0f;
    break;
  case System::SNES_BATTLE_COURSE_4:
    lbl_1_bss_61F0 = 200.0f;
    break;
  case System::BLOCK_PLAZA:
    lbl_1_bss_61F0 = 150.0f;
    break;
  default:
    lbl_1_bss_61F0 = 0.0f;
    break;
  }

  // The subtraction is what the original code does.
  lbl_1_bss_61F4 = System::N64_DKS_JUNGLE_PARKWAY - System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0;
}

namespace RaceGlobals {

void calcFrame() {
  frame = System::RaceManager::spInstance->timer;
  frameMod2 = frame & 1;
  frameMod4 = frame & 3;
  frameMod8 = frame & 7;
}

// False for players without a team.
static inline bool isSameBattleTeam(u8 playerIdx, u8 otherIdx) {
  typedef System::RaceConfig::Player Player;
  System::RaceConfig* raceConfig = System::RaceConfig::spInstance;
  // By byte offset, because the compiler orders the sums differently for an array index.
  if (((const Player*)((const u8*)raceConfig->mRaceScenario.mPlayers + otherIdx * sizeof(Player)))->mTeam ==
      System::BATTLE_TEAM_NONE) {
    return false;
  }
  if (((const Player*)((const u8*)raceConfig + playerIdx * sizeof(Player) +
                         offsetof(System::RaceConfig, mRaceScenario.mPlayers)))->mTeam ==
      System::BATTLE_TEAM_NONE) {
    return false;
  }
  return ((const Player*)((const u8*)raceConfig->mRaceScenario.mPlayers + otherIdx * sizeof(Player)))->mTeam ==
         ((const Player*)((const u8*)raceConfig + playerIdx * sizeof(Player) +
                         offsetof(System::RaceConfig, mRaceScenario.mPlayers)))->mTeam;
}

static inline bool isSameBattleTeam(const System::RaceConfig::Player* player, u8 otherIdx) {
  System::BattleTeam other = System::RaceConfig::spInstance->mRaceScenario.mPlayers[otherIdx].mTeam;
  if (other == System::BATTLE_TEAM_NONE) {
    return false;
  }
  System::BattleTeam team = player->mTeam;
  if (team == System::BATTLE_TEAM_NONE) {
    return false;
  }
  return other == team;
}

u8 getItemPosition(u8 playerIdx) {
  if (!isBattle) {
    return System::RaceManager::spInstance->players[playerIdx]->position;
  }

  switch ((s32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType) {
  case 0: { // Balloon battle
    u16 best = 0;
    for (s32 i = 0; i < playerCount; i++) {
      if (!isSameBattleTeam(playerIdx, i)) {
        u16 score = System::RaceManager::spInstance->getPlayer(i)->battleScore;
        if (score > best) {
          best = score;
        }
      }
    }
    s32 behind = best - System::RaceManager::spInstance->players[playerIdx]->battleScore;
    s32 firstLimit, secondLimit;
    if (playerCount <= 4) {
      firstLimit = 1;
      secondLimit = 3;
    } else if (playerCount <= 8) {
      firstLimit = 1;
      secondLimit = 4;
    } else {
      firstLimit = 2;
      secondLimit = 5;
    }
    if (behind <= firstLimit) {
      return 1;
    }
    if (behind <= secondLimit) {
      return 2;
    }
    return 3;
  }
  case 1: { // Coin battle
    Battle::CoinManager* coinManager = Battle::CoinManager::spInstance;
    const System::RaceConfig::Player* player = &System::RaceConfig::spInstance->mRaceScenario.mPlayers[playerIdx];
    u8 best = 0;
    s32 i;
    u8 count = playerCount;
    for (i = 0; i < count; i++) {
      if (!isSameBattleTeam(player, i)) {
        u8 coins = coinManager->mCoinCounts[(u8)i];
        if (coins > best) {
          best = coins;
        }
      }
    }
    s32 behind = best - coinManager->mCoinCounts[playerIdx];
    if (behind <= 3) {
      return 1;
    }
    if (behind <= 7) {
      return 2;
    }
    return 3;
  }
  }
  return 1;
}

static inline bool checkPlayerType(System::RaceConfig::Player::Type type) {
  return type != System::RaceConfig::Player::TYPE_CPU &&
         type != System::RaceConfig::Player::TYPE_REAL_ONLINE &&
         type != System::RaceConfig::Player::TYPE_NONE;
}

bool isHuman(u8 playerIdx) {
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
      System::RaceConfig::Settings::GAMEMODE_CREDITS) {
    return true;
  }

  s32 localCount = System::RaceConfig::spInstance->getLocalPlayerCount(playerIdx);
  if (playerIdx == 3 && (s8)localCount == 3) {
    System::RaceConfig* rc = System::RaceConfig::spInstance;
    if (checkPlayerType(rc->mRaceScenario.mPlayers[2].mPlayerType) &&
        !checkPlayerType(rc->mRaceScenario.mPlayers[3].mPlayerType)) {
      return false;
    }
  }

  return checkPlayerType(System::RaceConfig::spInstance->mRaceScenario.mPlayers[playerIdx].mPlayerType) ||
         (s8)localCount >= 0;
}

} // namespace RaceGlobals

extern "C" bool fn_1_2AD330() {
  bool ret = false;
  if ((System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
       System::RaceConfig::Settings::MODE_FLAG_COMPETITION) != 0) {
    if (Kart::KartObjectManager::spInstance->getCount() <= 4) {
      ret = true;
    }
  }
  return ret;
}

namespace Item {

Util::Random* getRandom() {
  bool useRandom2 = RaceGlobals::isOnline || RaceGlobals::isTimeTrial;
  if (useRandom2) {
    return System::RaceManager::spInstance->random2;
  }
  return System::RaceManager::spInstance->random1;
}

} // namespace Item

extern "C" bool fn_1_2AD3B4(const void* proxy) {
  u32 bits = ((const u32* const*)(((const void* const*)proxy)[0]))[1][2];
  return (bits & 0x00408000) != 0;
}

extern "C" bool fn_1_2AD3D8(const void* proxy) {
  u32 bits = ((const u32* const*)(((const void* const*)proxy)[0]))[1][2];
  return (bits & 0x00408001) != 0;
}
