#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceHUD).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceHUD/RaceHUD.hpp>
#include <ui/section/SectionMgr.hpp>

namespace UI {

namespace Pages {

class GhostRaceHUD : public RaceHUD {
public:
  static const PageId id = PAGE_GHOST_RACE_HUD;

  GhostRaceHUD() { mNextPageId = PAGE_NONE; } // 80625674
  NW4R_UT_RTTI_DECL(GhostRaceHUD);
  ~GhostRaceHUD() override {}
  PageId getPausePageId() const override {
    switch (SectionMgr::sInstance->mCurSection->getSectionId()) {
    case SECTION_TT_REPLAY:
      return PAGE_TT_REPLAY_PAUSE;
    case SECTION_WATCH_GHOST_FROM_CHANNEL:
    case SECTION_WATCH_GHOST_FROM_DOWNLOADS:
    case SECTION_WATCH_GHOST_FROM_MENU:
      return PAGE_GHOST_REPLAY_PAUSE_MENU;
    default:
      return PAGE_NONE;
    }
  }
  int getEnabledCtrlRaceBases() const override { return 0x4; }
  int getCtrlRaceNameBalloonCount() const override { return 1; }
};
static_assert(sizeof(GhostRaceHUD) == 0x1dc);


} // namespace Pages

} // namespace UI
