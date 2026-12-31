#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Leaderboard/TeamLeaderboard.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/page/Leaderboard/GPVSLeaderboardUpdate.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceCount.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceResultTeam.hpp>

namespace UI {

//_sinit_ at 8085f084
namespace Pages {

class TeamLeaderboardBase : public Leaderboard {
public:
    ~TeamLeaderboardBase() override {} //80625460 vtable 808dae44
    void onInit() override; //0x28 8085e674
    void afterControlUpdate() override; //0x4c 8085e7a0
    NW4R_UT_RTTI_DECL(TeamLeaderboardBase);
    bool canEnd() override; //0x64 8085e7fc
    static int calcTeamScoreDiff(); //8085e85c
    static bool mHasTeamScoreDiffBeenCalcd; //809c4714
    static int mTeamScoreDiff; //809c4718
    CtrlRaceResultTeam mResults[2]; //0x1a0
    CtrlRaceCount* mCtrlRaceCount; //0x18c0 THE BLUE TEAM WINS

}; //0x18c4
static_assert(sizeof(TeamLeaderboardBase) == 0x18c4);

class TeamVSLeaderboardTotal : public TeamLeaderboardBase { //ID 0x32
public:
    static const PageId id = PAGE_TEAMVS_TOTAL_LEADERBOARDS;
    TeamVSLeaderboardTotal() {} //80625320
    ~TeamVSLeaderboardTotal() override; //8085efe0 vtable 808dadd8
    PageId getNextPage() const override; //0x10 8085edb4
    NW4R_UT_RTTI_DECL(TeamVSLeaderboardTotal);
    void fillRows() override; //0x68 8085e9e4

};
static_assert(sizeof(TeamVSLeaderboardTotal) == 0x18c4);

class BattleLeaderboardUpdate : public TeamLeaderboardBase { //ID 0x33
public:
    static const PageId id = PAGE_BATTLE_LEADERBOARDS_UPDATE;
    BattleLeaderboardUpdate() {} //806254e8
    ~BattleLeaderboardUpdate() override; //8085ef48 vtable 808dad6c
    PageId getNextPage() const override; //0x10 8085ede4
    NW4R_UT_RTTI_DECL(BattleLeaderboardUpdate);
    void fillRows() override; //0x68 8085ea64

}; //total size 0x18c4

class BattleLeaderboardTotal : public TeamLeaderboardBase { //ID 0x34
public:
    static const PageId id = PAGE_BATTLE_TOTAL_LEADERBOARDS;
    BattleLeaderboardTotal() {} //80625550
    ~BattleLeaderboardTotal() override; //8085eeb0 vtable 808dad00
    PageId getNextPage() const override; //0x10 8085ee14
    NW4R_UT_RTTI_DECL(BattleLeaderboardTotal);
    void fillRows() override; //0x68 8085ea54

}; //total size 0x18c4

}//namespace Pages

} // namespace UI
