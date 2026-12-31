#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceMenu).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceMenu/RaceMenu.hpp>

namespace UI {

namespace Pages {

class GPReplayPause : public RaceMenu {
public:
  static const PageId id = PAGE_GP_REPLAY_PAUSE;

  GPReplayPause() { mMessageBMGId = 0; } // 806256f4
  NW4R_UT_RTTI_DECL(GPReplayPause);
  ~GPReplayPause() override {}
  u32 getButtonCount() const override { return isFinalRace() ? 3 : 4; }
  const u32* getVariantsIdxArray() const override { return sButtonVariants; }
  const char* getButtonsBRCTRName() const override {
    return isFinalRace() ? "PauseMenuReplayGP3" : "PauseMenuReplayGP4";
  }
  bool isPausePage() const override { return false; }
  int getMessageBMG() const override { return mMessageBMGId; }

  static const u32 sButtonVariants[];
};
static_assert(sizeof(GPReplayPause) == 0x344);


} // namespace Pages

} // namespace UI
