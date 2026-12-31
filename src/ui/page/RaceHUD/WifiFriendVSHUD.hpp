#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceHUD).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceHUD/RaceHUD.hpp>

namespace UI {

namespace Pages {

class WifiFriendVSHUD : public RaceHUD {
public:
  static const PageId id = PAGE_WIFI_FRIENDVS_HUD;

  WifiFriendVSHUD() { mNextPageId = PAGE_GPVS_LEADERBOARD_UPDATE; } // 8062587c
  NW4R_UT_RTTI_DECL(WifiFriendVSHUD);
  ~WifiFriendVSHUD() override {}
  PageId getPausePageId() const override { return PAGE_NONE; }
  int getEnabledCtrlRaceBases() const override { return 0x87e; }
  int getCtrlRaceNameBalloonCount() const override { return 3; }
};
static_assert(sizeof(WifiFriendVSHUD) == 0x1dc);

class WifiFriendTeamVSHUD : public RaceHUD {
public:
  static const PageId id = PAGE_WIFI_FRIENDTEAMVS_HUD;

  WifiFriendTeamVSHUD() { mNextPageId = PAGE_GPVS_LEADERBOARD_UPDATE; } // 806258fc
  NW4R_UT_RTTI_DECL(WifiFriendTeamVSHUD);
  ~WifiFriendTeamVSHUD() override {}
  PageId getPausePageId() const override { return PAGE_NONE; }
  int getEnabledCtrlRaceBases() const override { return 0x87c; }
  int getCtrlRaceNameBalloonCount() const override { return 3; }
};
static_assert(sizeof(WifiFriendTeamVSHUD) == 0x1dc);


} // namespace Pages

} // namespace UI
