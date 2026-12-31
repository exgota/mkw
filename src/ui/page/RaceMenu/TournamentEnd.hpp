#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceMenu).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceMenu/RaceMenu.hpp>

namespace UI {

namespace Pages {

class TournamentEnd : public RaceMenu {
public:
  static const PageId id = PAGE_TOURNAMENT_ENDMENU;

  TournamentEnd() { mMessageBMGId = 0; } // 80624f58
  NW4R_UT_RTTI_DECL(TournamentEnd);
  ~TournamentEnd() override {}
  u32 getButtonCount() const override { return 4; }
  const u32* getVariantsIdxArray() const override { return sButtonVariants; }
  const char* getButtonsBRCTRName() const override { return "AfterMenuEvent"; }
  bool isPausePage() const override { return false; }
  int getMessageBMG() const override { return mMessageBMGId; }

  static const u32 sButtonVariants[];
};
static_assert(sizeof(TournamentEnd) == 0x344);


} // namespace Pages

} // namespace UI
