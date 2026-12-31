#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Leaderboard/WWLeaderboardUpdate.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/page/Leaderboard/GPVSLeaderboardUpdate.hpp>

namespace UI {

//_sinit_ at 8085e644
namespace Pages {
class WWLeaderboardUpdate : public GPVSLeaderboardUpdate { //ID 0x31
public:
    static const PageId id = PAGE_WW_LEADERBOARDS_UPDATE;
    WWLeaderboardUpdate() {} //806252e4
    ~WWLeaderboardUpdate() override; //8085e4c4 vtable 808dab30
    PageId getNextPage() const override; //0x10 8085d55c
    void onInit() override; //0x28 8085cd18
    NW4R_UT_RTTI_DECL(WWLeaderboardUpdate);
    void fillRows() override; //0x68 8085ce8c
}; //total size 0x1A8
static_assert(sizeof(WWLeaderboardUpdate) == 0x1A8);
}//namespace Pages

} // namespace UI
