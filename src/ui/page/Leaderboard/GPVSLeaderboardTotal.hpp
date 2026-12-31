#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Leaderboard/GPVSLeaderboardTotal.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/page/Leaderboard/GPVSLeaderboardUpdate.hpp>

namespace UI {

//_sinit_ at 8085e644
namespace Pages {
class GPVSLeaderboardTotal : public GPVSLeaderboardUpdate {
public:
    static const PageId id = PAGE_GPVS_TOTAL_LEADERBOARDS; //ID 0x30
    GPVSLeaderboardTotal() {} //806252a8
    ~GPVSLeaderboardTotal() override; //8085e540 vtable 808daba4
    PageId getNextPage() const override; //0x10 8085cc40
    void onInit() override; //0x28 8085c9b0
    NW4R_UT_RTTI_DECL(GPVSLeaderboardTotal);
    void fillRows() override; //0x68 8085cae8

    static int comparePlayers(const Player* first, const Player* second); //8085cc84 qsort func
}; //total size 0x1A8
static_assert(sizeof(GPVSLeaderboardTotal) == 0x1A8);
}//namespace Pages

} // namespace UI
