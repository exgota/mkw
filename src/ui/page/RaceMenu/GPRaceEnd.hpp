#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceMenu).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceMenu/RaceMenu.hpp>

namespace UI {

namespace Pages {

class GPRaceEnd : public RaceMenu {
public:
  static const PageId id = PAGE_GP_ENDMENU;

  GPRaceEnd() { mMessageBMGId = 0; } // 80624dc0
  NW4R_UT_RTTI_DECL(GPRaceEnd);
  ~GPRaceEnd() override {}
  u32 getButtonCount() const override { return isFinalRace() ? 2 : 3; }
  const u32* getVariantsIdxArray() const override { return sButtonVariants; }
  const char* getButtonsBRCTRName() const override {
    return isFinalRace() ? "AfterMenuGrandPrix2" : "AfterMenuGrandPrix3";
  }
  bool isPausePage() const override { return false; }
  int getMessageBMG() const override { return mMessageBMGId; }

  static const u32 sButtonVariants[];
};
static_assert(sizeof(GPRaceEnd) == 0x344);


} // namespace Pages

} // namespace UI
