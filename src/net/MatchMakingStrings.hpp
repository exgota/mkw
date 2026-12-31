#pragma once

#include <rk_types.h>

namespace Net {

// The REL places this string pool after the rating tables, while NetManager's
// code precedes MatchMakingRange. Keep the pool in its own translation unit.
struct MatchMakingStrings {
  struct Room {
    char vsFormat[3];
    char vs[3];
    char regionalVsFormat[6];
    char regionalVs[3];
    char battleFormat[3];
    char battle[3];
    char regionalBattleFormat[6];
    char regionalBattle[3];
  };

  struct Rating {
    char format[22];
    char lowerKey[3];
    char upperKey[3];
  };

  struct Keys {
    char room[3];
    char vr[3];
    char br[3];
    char penalty[2];
  };

  Room search;
  Rating vr;
  Rating br;
  char filterFormat[29];
  char roomKey[3];
  char penaltyKey[2];
  Keys searchKeys;
  Room join;
  Keys joinKeys;
};
static_assert(sizeof(MatchMakingStrings) == 0xac);

extern "C" const MatchMakingStrings gMatchMakingStrings;

} // namespace Net
