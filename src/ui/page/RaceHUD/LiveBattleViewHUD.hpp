#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceHUD).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceHUD/RaceHUD.hpp>

namespace UI {

namespace Pages {

class LiveBattleViewHUD : public RaceHUD {
public:
  static const PageId id = PAGE_LIVEBATTLE_VIEW_HUD;

  LiveBattleViewHUD() { mNextPageId = PAGE_WWRACEEND_WAIT; } // 806259fc
  NW4R_UT_RTTI_DECL(LiveBattleViewHUD);
  ~LiveBattleViewHUD() override {}
  PageId getPausePageId() const override { return PAGE_NONE; }
  int getEnabledCtrlRaceBases() const override { return 0x20a; }
  int getCtrlRaceNameBalloonCount() const override { return 3; }
};
static_assert(sizeof(LiveBattleViewHUD) == 0x1dc);


} // namespace Pages

} // namespace UI
