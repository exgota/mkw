#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceHUD).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceHUD/RaceHUD.hpp>
#include <system/RaceConfig.hpp>
#include <ui/section/SectionMgr.hpp>

namespace UI {

namespace Pages {

class TTHUD : public RaceHUD {
public:
  static const PageId id = PAGE_TT_HUD;

  TTHUD() {
    ::System::RaceConfig::Settings::GameMode gameMode =
        ::System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
    if (gameMode == ::System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL ||
        gameMode == ::System::RaceConfig::Settings::GAMEMODE_GHOST_RACE) {
      mNextPageId = PAGE_TT_SPLITS;
    } else {
      mNextPageId = PAGE_TT_ENDMENU;
    }
  } // 806247cc
  NW4R_UT_RTTI_DECL(TTHUD);
  ~TTHUD() override {}
  PageId getPausePageId() const override {
    switch (SectionMgr::sInstance->mCurSection->getSectionId()) {
    case SECTION_TT:
      return PAGE_TT_PAUSE_MENU;
    case SECTION_GHOST_RACE_1:
      return PAGE_GHOST_RACE_PAUSE_MENU;
    case SECTION_GHOST_RACE_2:
      return PAGE_GHOST_RACE_PAUSE_MENU;
    default:
      return PAGE_NONE;
    }
  }
  int getEnabledCtrlRaceBases() const override { return 0x116e; }
  int getCtrlRaceNameBalloonCount() const override { return 1; }
};
static_assert(sizeof(TTHUD) == 0x1dc);


} // namespace Pages

} // namespace UI
