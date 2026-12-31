#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Leaderboard/TTLeaderboard.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceResult.hpp>
#include <ui/page/Leaderboard/Leaderboard.hpp>

namespace UI {

namespace Pages {
class TTLeaderboard : public ResultLeaderboard {
public:
    static const PageId id = PAGE_TT_LEADERBOARDS; //ID 0x2E
    TTLeaderboard() {} //80625134
    ~TTLeaderboard() override; //8085e438 vtable 808daabc
    PageId getNextPage() const override; //0x10 8085dc44
    void onInit() override; //0x28 8085d564
    NW4R_UT_RTTI_DECL(TTLeaderboard);
    void fillRows() override; //0x68 8085d78c
    int getRowCount() const override; //0x70 8085d784 returns 6

    CtrlRaceResult** mResults; //0x1A0, size of the array = row count
    u32 _1a4;
    Timer mFastLapPB; //0x1A8 fetched at 8085d5c8
    u32 mStaffGhostState; //1 = easy; 2 = expert unlocked 0x1B4
    LayoutUIControl mGhostMessage; //0x1B8 "You've unlocked an Expert Staff Ghost Data record!"
}; //total size 0x32C
static_assert(sizeof(TTLeaderboard) == 0x32c);
}//namespace Pages

//8085d8d0 updates TTLeaderboardPage

} // namespace UI
