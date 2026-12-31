#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceMenu).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceMenu/RaceMenu.hpp>

namespace UI {

namespace Pages {

class GhostRaceQuit : public RaceMenu {
public:
  static const PageId id = PAGE_QUIT_GHOST_RACE;

  GhostRaceQuit() { mMessageBMGId = 0x45a; } // 80624d38
  NW4R_UT_RTTI_DECL(GhostRaceQuit);
  ~GhostRaceQuit() override {}
  u32 getButtonCount() const override { return 2; }
  const u32* getVariantsIdxArray() const override { return sButtonVariants; }
  const char* getButtonsBRCTRName() const override { return "PauseMenuGhostBattleQuit"; }
  bool isPausePage() const override { return false; }
  int getMessageBMG() const override { return mMessageBMGId; }

  static const u32 sButtonVariants[];
};
static_assert(sizeof(GhostRaceQuit) == 0x344);


} // namespace Pages

} // namespace UI
