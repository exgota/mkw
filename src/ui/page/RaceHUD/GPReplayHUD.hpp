#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceHUD).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceHUD/RaceHUD.hpp>

namespace UI {

namespace Pages {

class GPReplayHUD : public RaceHUD {
public:
  static const PageId id = PAGE_GP_REPLAY_HUD;

  GPReplayHUD() { mNextPageId = PAGE_NONE; } // 806255f4
  NW4R_UT_RTTI_DECL(GPReplayHUD);
  ~GPReplayHUD() override {}
  PageId getPausePageId() const override { return PAGE_GP_REPLAY_PAUSE; }
  int getEnabledCtrlRaceBases() const override { return 0x4; }
};
static_assert(sizeof(GPReplayHUD) == 0x1dc);


} // namespace Pages

} // namespace UI
