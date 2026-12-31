#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceHUD).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceHUD/RaceHUD.hpp>
#include <system/RaceConfig.hpp>

namespace UI {

namespace Pages {

class BattleHUD : public RaceHUD {
public:
  static const PageId id = PAGE_P1BATTLE_HUD;

  BattleHUD() { mNextPageId = PAGE_BATTLE_LEADERBOARDS_UPDATE; } // 80624974
  NW4R_UT_RTTI_DECL(BattleHUD);
  ~BattleHUD() override {}
  PageId getPausePageId() const override {
    return ::System::RaceConfig::spInstance->mRaceScenario.mSettings.isOnline()
               ? PAGE_NONE
               : PAGE_BATTLE_PAUSE_MENU;
  }
  int getEnabledCtrlRaceBases() const override { return 0x8ce; }
  int getCtrlRaceNameBalloonCount() const override { return 3; }
};
static_assert(sizeof(BattleHUD) == 0x1dc);

class BattleMultiHUD : public RaceHUD {
public:
  static const PageId id = PAGE_P2BATTLE_HUD;

  BattleMultiHUD() { mNextPageId = PAGE_BATTLE_LEADERBOARDS_UPDATE; } // 806249f4
  NW4R_UT_RTTI_DECL(BattleMultiHUD);
  ~BattleMultiHUD() override {}
  PageId getPausePageId() const override {
    return ::System::RaceConfig::spInstance->mRaceScenario.mSettings.isOnline()
               ? PAGE_NONE
               : PAGE_BATTLE_PAUSE_MENU;
  }
  int getEnabledCtrlRaceBases() const override { return 0x8ce; }
  int getCtrlRaceNameBalloonCount() const override { return 4; }
};
static_assert(sizeof(BattleMultiHUD) == 0x1dc);


} // namespace Pages

} // namespace UI
