#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceMenu).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceMenu/RaceMenu.hpp>

namespace UI {

namespace Pages {

class GhostRacePause : public RaceMenu {
public:
  static const PageId id = PAGE_GHOST_RACE_PAUSE_MENU;

  GhostRacePause() { mMessageBMGId = 0; } // 80624cb0
  NW4R_UT_RTTI_DECL(GhostRacePause);
  ~GhostRacePause() override {}
  u32 getButtonCount() const override { return 3; }
  const u32* getVariantsIdxArray() const override { return sButtonVariants; }
  const char* getButtonsBRCTRName() const override { return "PauseMenuGhostBattle"; }
  bool isPausePage() const override { return true; }
  int getMessageBMG() const override { return mMessageBMGId; }

  static const u32 sButtonVariants[];
};
static_assert(sizeof(GhostRacePause) == 0x344);


} // namespace Pages

} // namespace UI
