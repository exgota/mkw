#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceMenu).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceMenu/RaceMenu.hpp>

namespace UI {

namespace Pages {

class GhostRaceAbandon : public RaceMenu {
public:
  static const PageId id = PAGE_ABANDON_GHOST_RACE;

  GhostRaceAbandon() { mMessageBMGId = 0x459; } // 80624cf4
  NW4R_UT_RTTI_DECL(GhostRaceAbandon);
  ~GhostRaceAbandon() override {}
  u32 getButtonCount() const override { return 2; }
  const u32* getVariantsIdxArray() const override { return sButtonVariants; }
  const char* getButtonsBRCTRName() const override { return "PauseMenuGhostBattleQuit"; }
  bool isPausePage() const override { return false; }
  int getMessageBMG() const override { return mMessageBMGId; }

  static const u32 sButtonVariants[];
};
static_assert(sizeof(GhostRaceAbandon) == 0x344);


} // namespace Pages

} // namespace UI
