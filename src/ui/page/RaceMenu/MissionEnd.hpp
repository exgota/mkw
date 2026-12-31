#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceMenu).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceMenu/RaceMenu.hpp>

namespace UI {

namespace Pages {

class MissionEnd : public RaceMenu {
public:
  static const PageId id = PAGE_MISSION_ENDMENU;

  MissionEnd() { mMessageBMGId = 0; } // 80624f14
  NW4R_UT_RTTI_DECL(MissionEnd);
  ~MissionEnd() override {}
  u32 getButtonCount() const override { return 3; }
  const u32* getVariantsIdxArray() const override { return sButtonVariants; }
  const char* getButtonsBRCTRName() const override { return "AfterMenuMR"; }
  bool isPausePage() const override { return false; }
  int getMessageBMG() const override { return mMessageBMGId; }

  static const u32 sButtonVariants[];
};
static_assert(sizeof(MissionEnd) == 0x344);


} // namespace Pages

} // namespace UI
