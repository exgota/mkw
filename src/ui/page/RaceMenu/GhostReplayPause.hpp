#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceMenu).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceMenu/RaceMenu.hpp>

namespace UI {

namespace Pages {

class GhostReplayPause : public RaceMenu {
public:
  static const PageId id = PAGE_GHOST_REPLAY_PAUSE_MENU;

  GhostReplayPause() { mMessageBMGId = 0; } // 80624d7c
  NW4R_UT_RTTI_DECL(GhostReplayPause);
  ~GhostReplayPause() override {}
  u32 getButtonCount() const override { return 4; }
  const u32* getVariantsIdxArray() const override { return sButtonVariants; }
  const char* getButtonsBRCTRName() const override { return "PauseMenuGhostWatch"; }
  bool isPausePage() const override { return false; }
  int getMessageBMG() const override { return mMessageBMGId; }

  static const u32 sButtonVariants[];
};
static_assert(sizeof(GhostReplayPause) == 0x344);


} // namespace Pages

} // namespace UI
