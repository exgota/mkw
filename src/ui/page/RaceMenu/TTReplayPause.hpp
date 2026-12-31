#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceMenu).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceMenu/RaceMenu.hpp>

namespace UI {

namespace Pages {

class TTReplayPause : public RaceMenu {
public:
  static const PageId id = PAGE_TT_REPLAY_PAUSE;

  TTReplayPause() { mMessageBMGId = 0; } // 80625738
  NW4R_UT_RTTI_DECL(TTReplayPause);
  ~TTReplayPause() override {}
  u32 getButtonCount() const override { return 3; }
  const u32* getVariantsIdxArray() const override { return sButtonVariants; }
  const char* getButtonsBRCTRName() const override { return "PauseMenuReplayTA"; }
  bool isPausePage() const override { return false; }
  int getMessageBMG() const override { return mMessageBMGId; }

  static const u32 sButtonVariants[];
};
static_assert(sizeof(TTReplayPause) == 0x344);


} // namespace Pages

} // namespace UI
