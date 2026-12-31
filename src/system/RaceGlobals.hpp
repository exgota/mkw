#pragma once

#include <rk_types.h>

#include "system/RaceConfig.hpp"

// Race settings copied out of RaceConfig when a race loads.
namespace RaceGlobals {

extern u8 playerCount;     // 0x809c38b8
extern bool isOnline;      // 0x809c38b9
extern bool isVersus;      // 0x809c38ba
extern bool isBattle;      // 0x809c38bb
extern bool isTimeTrial;   // 0x809c38bc
extern bool isTeamMode;    // 0x809c38bd

extern s32 frame;     // 0x809c38c0, frames since the start of the race
extern s32 frameMod2; // 0x809c38c4
extern u32 frameMod4; // 0x809c38c8, spreads work over four frames
extern s32 frameMod8; // 0x809c38cc

bool isHuman(u8 playerIdx);
// Position in the race. In battles a value between 1 and 3 that depends on the score.
u8 getItemPosition(u8 playerIdx);

// Advances the frame counters.
void calcFrame();

// For work that each object does in one of four frames.
inline bool isUpdateFrame(s32 idx) {
  bool ret = false;
  if (frame <= 0 || (idx & 3) == frameMod4) {
    ret = true;
  }
  return ret;
}

// False for players without a team.
inline bool isSameTeam(u32 playerIdx, u8 otherIdx) {
  bool sameTeam = isTeamMode;
  if (sameTeam) {
    // By byte offset, because the compiler orders the sum differently for an array index.
    u32 offset = playerIdx * sizeof(System::RaceConfig::Player);
    const u8* players = (const u8*)System::RaceConfig::spInstance->mRaceScenario.mPlayers;
    System::BattleTeam team = ((const System::RaceConfig::Player*)(players + offset))->mTeam;
    if (team == System::BATTLE_TEAM_NONE) {
      sameTeam = false;
    } else {
      System::BattleTeam other = System::RaceConfig::spInstance->mRaceScenario.mPlayers[otherIdx].mTeam;
      sameTeam = other == System::BATTLE_TEAM_NONE ? false : team == other;
    }
  }
  return sameTeam;
}

} // namespace RaceGlobals
