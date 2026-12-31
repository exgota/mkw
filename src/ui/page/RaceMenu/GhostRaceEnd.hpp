#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceMenu).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceMenu/RaceMenu.hpp>

namespace UI {

namespace Pages {

class GhostRaceEnd : public RaceMenu {
public:
  static const PageId id = PAGE_GHOST_RACE_ENDMENU;

  GhostRaceEnd() { mMessageBMGId = 0x532; } // 80624f9c
  NW4R_UT_RTTI_DECL(GhostRaceEnd);
  ~GhostRaceEnd() override {}
  u32 getButtonCount() const override { return 2; }
  const u32* getVariantsIdxArray() const override { return sButtonVariants; }
  const char* getButtonsBRCTRName() const override { return "AfterMenuGhostBattle"; }
  bool isPausePage() const override { return false; }
  int getMessageBMG() const override { return mMessageBMGId; }

  static const u32 sButtonVariants[];
};
static_assert(sizeof(GhostRaceEnd) == 0x344);


} // namespace Pages

} // namespace UI
