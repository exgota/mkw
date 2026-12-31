#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceMenu).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceMenu/RaceMenu.hpp>

namespace UI {

namespace Pages {

class BattleEnd : public RaceMenu {
public:
  static const PageId id = PAGE_BATTLEENDMENU;

  BattleEnd() { mMessageBMGId = 0; } // 80624e8c
  NW4R_UT_RTTI_DECL(BattleEnd);
  ~BattleEnd() override {}
  u32 getButtonCount() const override { return 2; }
  const u32* getVariantsIdxArray() const override { return sButtonVariants; }
  const char* getButtonsBRCTRName() const override { return "AfterMenuBT"; }
  bool isPausePage() const override { return false; }
  int getMessageBMG() const override { return mMessageBMGId; }

  static const u32 sButtonVariants[];
};
static_assert(sizeof(BattleEnd) == 0x344);


} // namespace Pages

} // namespace UI
