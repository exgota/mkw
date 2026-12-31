#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Leaderboard/GPVSLeaderboardUpdate.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceResult.hpp>
#include <ui/page/Leaderboard/Leaderboard.hpp>

namespace UI {

//_sinit_ at 8085e644
namespace Pages {

class GPVSLeaderboardUpdate : public ResultLeaderboard { //ID 0x2f
public:
    struct Player {
        u32 mTotalScore;
        u32 mLastRaceScore; //the score just obtained
        u8 mPlayerId; //0x8
        u8 padding[3];
    }; //total size 0xC
    static const PageId id = PAGE_GPVS_LEADERBOARD_UPDATE;
    GPVSLeaderboardUpdate() {} //8062526c
    ~GPVSLeaderboardUpdate() override; //8085e5bc vtable 808dac18
    PageId getNextPage() const override; //0x10 8085c974
    NW4R_UT_RTTI_DECL(GPVSLeaderboardUpdate);
    void fillRows() override; //0x68 8085c858

    CtrlRaceResult** mResults; //0x1A0, size of the array = row count
    Player* mSortedArray; //0x1a4
}; //total size 0x1A8
static_assert(sizeof(GPVSLeaderboardUpdate) == 0x1A8);
}//namespace Pages

} // namespace UI
