#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceHUD).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceHUD/RaceHUD.hpp>

namespace UI {

namespace Pages {

class VSHUD : public RaceHUD {
public:
  static const PageId id = PAGE_P1VS_HUD;

  VSHUD() { mNextPageId = PAGE_GPVS_LEADERBOARD_UPDATE; } // 80624874
  NW4R_UT_RTTI_DECL(VSHUD);
  ~VSHUD() override {}
  PageId getPausePageId() const override { return PAGE_VS_RACE_PAUSE_MENU; }
  int getEnabledCtrlRaceBases() const override { return 0x87e; }
  int getCtrlRaceNameBalloonCount() const override { return 3; }
};
static_assert(sizeof(VSHUD) == 0x1dc);

class VSMultiHUD : public RaceHUD {
public:
  static const PageId id = PAGE_P2VS_HUD;

  VSMultiHUD() { mNextPageId = PAGE_GPVS_LEADERBOARD_UPDATE; } // 806248f4
  NW4R_UT_RTTI_DECL(VSMultiHUD);
  ~VSMultiHUD() override {}
  PageId getPausePageId() const override { return PAGE_VS_RACE_PAUSE_MENU; }
  int getEnabledCtrlRaceBases() const override { return 0x87c; }
  int getCtrlRaceNameBalloonCount() const override { return 4; }
};
static_assert(sizeof(VSMultiHUD) == 0x1dc);


} // namespace Pages

} // namespace UI
