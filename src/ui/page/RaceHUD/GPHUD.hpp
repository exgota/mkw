#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceHUD).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceHUD/RaceHUD.hpp>

namespace UI {

namespace Pages {

class GPHUD : public RaceHUD {
public:
  static const PageId id = PAGE_GP_HUD;

  GPHUD() { mNextPageId = PAGE_GPVS_LEADERBOARD_UPDATE; } // 806246e4
  NW4R_UT_RTTI_DECL(GPHUD);
  ~GPHUD() override {}
  PageId getPausePageId() const override { return PAGE_GP_PAUSE_MENU; }
  int getEnabledCtrlRaceBases() const override { return 0x87e; }
  int getCtrlRaceNameBalloonCount() const override { return 1; }
};
static_assert(sizeof(GPHUD) == 0x1dc);


} // namespace Pages

} // namespace UI
