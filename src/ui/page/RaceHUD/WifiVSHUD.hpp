#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceHUD).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceHUD/RaceHUD.hpp>

namespace UI {

namespace Pages {

class WifiVSHUD : public RaceHUD {
public:
  static const PageId id = PAGE_WIFI_VS_HUD;

  WifiVSHUD() { mNextPageId = PAGE_WW_LEADERBOARDS_UPDATE; } // 8062577c
  NW4R_UT_RTTI_DECL(WifiVSHUD);
  ~WifiVSHUD() override {}
  PageId getPausePageId() const override { return PAGE_NONE; }
  int getEnabledCtrlRaceBases() const override { return 0x87e; }
  int getCtrlRaceNameBalloonCount() const override { return 3; }
};
static_assert(sizeof(WifiVSHUD) == 0x1dc);

class WifiVSMultiHUD : public RaceHUD {
public:
  static const PageId id = PAGE_P2WIFI_VS_HUD;

  WifiVSMultiHUD() { mNextPageId = PAGE_WW_LEADERBOARDS_UPDATE; } // 806257fc
  NW4R_UT_RTTI_DECL(WifiVSMultiHUD);
  ~WifiVSMultiHUD() override {}
  PageId getPausePageId() const override { return PAGE_NONE; }
  int getEnabledCtrlRaceBases() const override { return 0x87c; }
  int getCtrlRaceNameBalloonCount() const override { return 4; }
};
static_assert(sizeof(WifiVSMultiHUD) == 0x1dc);


} // namespace Pages

} // namespace UI
