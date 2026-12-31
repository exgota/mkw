#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Leaderboard/Leaderboard.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>

namespace UI {

//_sinit_ at 8085e644
namespace Pages {
class Leaderboard : public Page { //used for tt leaderboard, GP/VS score table etc..
public:
    Leaderboard(); //8085be44
    ~Leaderboard() override {} //80625198 vtable 808da9cc
    virtual PageId getNextPage() const = 0;
    virtual void onInit() = 0; //0x28
    void onActivate() override; //0x30 8085bf94
    void afterControlUpdate() override; //0x4c 8085c0c4
    NW4R_UT_RTTI_DECL(Leaderboard);
    virtual bool canEnd() = 0; //0x64
    virtual void fillRows() = 0; //0x68

    u32 mMaxDuration; //300 frames online, 600 online Compared to the page frame counter
    PtmfHolder_1A<Leaderboard, void, u32> mOnUnfocusHandler; //ends state
    PageManipulatorManager mInputController; //0x5c ends at 0x1A0. The page's controlController is replaced by this 8085bf38
}; //total size 0x1A0

// Common base of the leaderboards that list the race results.
class ResultLeaderboard : public Leaderboard {
public:
    ~ResultLeaderboard() override {} //80625200 vtable 808dac8c
    void onInit() override; //0x28 8085c3e0
    NW4R_UT_RTTI_DECL(ResultLeaderboard); //8085e638
    bool canEnd() override; //0x64 8085c504
    virtual void func_0x6c(); //0x6c 8085c5a0
    virtual int getRowCount() const; //0x70, 8085c4f4 simply playerCount
};
}//namespace Pages

} // namespace UI
