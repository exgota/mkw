#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceMenu).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceMenu/RaceMenu.hpp>

namespace UI {

namespace Pages {

class VSRaceEnd : public RaceMenu {
public:
  static const PageId id = PAGE_VS_RACEENDMENU;

  VSRaceEnd() { mMessageBMGId = 0; } // 80624e48
  NW4R_UT_RTTI_DECL(VSRaceEnd);
  ~VSRaceEnd() override {}
  u32 getButtonCount() const override { return isFinalRace() ? 1 : 2; }
  const u32* getVariantsIdxArray() const override { return sButtonVariants; }
  const char* getButtonsBRCTRName() const override {
    return isFinalRace() ? "AfterMenuVSLast" : "AfterMenuVS";
  }
  bool isPausePage() const override { return false; }
  int getMessageBMG() const override { return mMessageBMGId; }

  static const u32 sButtonVariants[];
};
static_assert(sizeof(VSRaceEnd) == 0x344);


} // namespace Pages

} // namespace UI
