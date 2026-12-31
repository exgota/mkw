#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceMenu).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceMenu/RaceMenu.hpp>

namespace UI {

namespace Pages {

class TTPause : public RaceMenu {
public:
  static const PageId id = PAGE_TT_PAUSE_MENU;

  TTPause() { mMessageBMGId = 0; } // 80624be4
  NW4R_UT_RTTI_DECL(TTPause);
  ~TTPause() override {}
  u32 getButtonCount() const override { return 5; }
  const u32* getVariantsIdxArray() const override { return sButtonVariants; }
  const char* getButtonsBRCTRName() const override { return "PauseMenuTimeAttack"; }
  bool isPausePage() const override { return true; }
  int getMessageBMG() const override { return mMessageBMGId; }

  static const u32 sButtonVariants[];
};
static_assert(sizeof(TTPause) == 0x344);


} // namespace Pages

} // namespace UI
