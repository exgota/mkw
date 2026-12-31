#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceHUD/TournamentHUD.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/page/RaceHUD/RaceHUD.hpp>

namespace UI {

namespace Pages { //also mission
class TournamentHUD : public RaceHUD { //ID 0x16
public:
    static const PageId id = PAGE_MISSION_TOURNAMENT_HUD;
    TournamentHUD() { mNextPageId = PAGE_COMPETITION_LEADERBOARD; } //80624a74
    ~TournamentHUD() override; //80858b98 vtable 808da690
    NW4R_UT_RTTI_DECL(TournamentHUD);
    PageId getPausePageId() const override; //0x64 80858b90
    int getEnabledCtrlRaceBases() const override; //0x68 8085896c
    int getCtrlRaceNameBalloonCount() const override; //0x6c 80858b88
}; //total size 0x1DC
static_assert(sizeof(TournamentHUD) == 0x1DC);
}//namespace Pages

} // namespace UI
