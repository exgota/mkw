#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/WifiVSResults.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>

namespace UI {
namespace Pages {

// The line that congratulates the local players, or not.
class WifiAwardCongratulations : public LayoutUIControl {
public:
    WifiAwardCongratulations(); //806453f0
    ~WifiAwardCongratulations() override; //8064542c vtable 808bf890
    void initSelf() override; //0x18 80645524
    NW4R_UT_RTTI_DECL(WifiAwardCongratulations);
    const char* getTypeName() const override; //0x2c 806453e4
    void load(); //80645484
    void fadeIn(); //8064555c
    void fadeOut(); //80645594
};
static_assert(sizeof(WifiAwardCongratulations) == 0x174);

// The row of one player.
class WifiAwardResultItem : public LayoutUIControl {
public:
    WifiAwardResultItem(); //806455dc
    ~WifiAwardResultItem() override; //80645618 vtable 808bf854
    void initSelf() override; //0x18 806457e8
    NW4R_UT_RTTI_DECL(WifiAwardResultItem);
    const char* getTypeName() const override; //0x2c 806455cc
    void load(s32 row, bool isSingleColumn); //80645670
    void setPlayer(u8 playerId, bool isTeamVS, bool hasTwoLocalPlayers); //80645820
};
static_assert(sizeof(WifiAwardResultItem) == 0x174);

class WiFiVSResults : public Page { //ID 0x44
public:
    static const PageId id = PAGE_WIFI_VS_RESULTS;
    WiFiVSResults(); //80645bc8
    ~WiFiVSResults() override; //80645c8c vtable 808bf7e4
    void onInit() override; //0x28 80645d28
    void onActivate() override; //0x30 8064605c
    void beforeEntranceAnimations() override; //0x38 80646148
    void afterEntranceAnimations() override; //0x3c 8064615c
    void beforeExitAnimations() override; //0x40 806461b4
    void afterControlUpdate() override; //0x4c 806461c8
    NW4R_UT_RTTI_DECL(WiFiVSResults);
    PageId getNextPage() const override { return PAGE_WWRACEEND_WAIT; } //0x10 80646750

    void onClick(u32 hudSlotId); //80646200
    void initPlayerCounts(); //8064620c
    void updateModeName(); //80646278
    void updateCongratulations(); //806463a0
    void updateResults(); //806465e0

    PtmfHolder_1A<WiFiVSResults, void, u32> mOnClickHandler; //0x44
    PageManipulatorManager mPageManipulatorManager; //0x58
    LayoutUIControl mModeName; //0x19c
    WifiAwardCongratulations mCongratulations; //0x310
    WifiAwardResultItem mResults[12]; //0x484
    bool mIsTeamVS; //0x15f4
    u8 mLocalPlayerCount; //0x15f5 1 or 2
    u8 mPlayerCount; //0x15f6
    bool mIsShown; //0x15f7 false until the last race of the match
    bool mIsClicked; //0x15f8
}; //total size 0x15fc
static_assert(sizeof(WiFiVSResults) == 0x15fc);

} // namespace Pages
} // namespace UI
