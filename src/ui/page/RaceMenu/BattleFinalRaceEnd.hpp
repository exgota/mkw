#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceMenu).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceMenu/RaceMenu.hpp>

namespace UI {

namespace Pages {

class BattleFinalRaceEnd : public RaceMenu {
public:
  static const PageId id = PAGE_BATTLE_FINALRACE_ENDMENU;

  BattleFinalRaceEnd() { mMessageBMGId = 0; } // 80624ed0
  NW4R_UT_RTTI_DECL(BattleFinalRaceEnd);
  ~BattleFinalRaceEnd() override {}
  u32 getButtonCount() const override { return 1; }
  const u32* getVariantsIdxArray() const override { return sButtonVariants; }
  const char* getButtonsBRCTRName() const override { return "AfterMenuBTLast"; }
  bool isPausePage() const override { return false; }
  int getMessageBMG() const override { return mMessageBMGId; }

  static const u32 sButtonVariants[];
};
static_assert(sizeof(BattleFinalRaceEnd) == 0x344);


} // namespace Pages

} // namespace UI
