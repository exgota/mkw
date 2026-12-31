#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/Award.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>

namespace Audio {
class PlayersVolumeMgr;
} // namespace Audio

class AwardCupModel;

namespace UI {

namespace Pages {

//__sinit__ at 805bd370

class AwardFade : public Page { //ID 0x3b
public:
    static Audio::PlayersVolumeMgr* getPlayersVolumeMgr(); //805bb2b8
    static const PageId id = PAGE_AWARD_FADE;
    AwardFade(); //805bb2c4
    ~AwardFade() override; //805bb348 vtable 808b7610

    NW4R_UT_RTTI_DECL(AwardFade);
    PageId getNextPage() const override { return PAGE_AWARD_RESULTS; } //0x10 805bd2fc
    void onInit() override; //0x28 805bb3bc
    void onActivate() override; //0x30 805bb4dc
    void beforeEntranceAnimations() override; //0x38 805bb528
    void beforeExitAnimations() override; //0x40 805bb52c
    void afterControlUpdate() override; //0x4c 805bb530
    void onClick(u32 hudSlotId); //805bb678

    PtmfHolder_1A<AwardFade, void, u32> mOnClickHandler; //0x54 805bb678
    PageManipulatorManager mManipulatorManager; //0x58
    u32 mAnimationId; //0x19c
    LayoutUIControl mWinningRunFade; //0x1a0
};
static_assert(sizeof(AwardFade) == 0x314);

class AwardDemoCongratulations : public LayoutUIControl {
public:
    AwardDemoCongratulations(); //805bb734
    ~AwardDemoCongratulations() override; //805bb770 vtable 808b75d4
    void initSelf() override; //0x18 805bb8a0
    NW4R_UT_RTTI_DECL(AwardDemoCongratulations);
    const char* getTypeName() const override; //0x2c 805bb724

    void load(bool isWin, bool isDraw); //805bb7c8
    void show(); //805bb8d8
    void hide(); //805bb910
}; //0x174

class AwardDemoResultItem : public LayoutUIControl {
public:
    AwardDemoResultItem(); //805bb958
    ~AwardDemoResultItem() override; //805bb994 vtable 808b7598
    void initSelf() override; //0x18 805bbb98
    NW4R_UT_RTTI_DECL(AwardDemoResultItem);
    const char* getTypeName() const override; //0x2c 805bb948

    void load(s32 idx, bool isWin, bool isCentered); //805bb9ec
    void setValues(u8 playerIdx, bool isTeams, bool isMultiplayer); //805bbbd0
}; //0x174

class AwardResults : public Page {
public:
    static const PageId id = PAGE_AWARD_RESULTS; //ID 0x3c
    AwardResults(); //805bc03c
    ~AwardResults() override; //805bc108 vtable 808b7528

    void onInit() override; //0x28 805bc1b0
    void onActivate() override; //0x30 805bc620
    void beforeEntranceAnimations() override; //0x38 805bc640
    void afterControlUpdate() override; //0x4c 805bc660
    NW4R_UT_RTTI_DECL(AwardResults);

    void onClick(u32 hudSlotId); //805bc73c
    void countPlayers(); //805bc8dc
    void setAwardType(); //805bc9dc
    void setRank(); //805bcba0 inlined
    void setCongratulations(); //805bcc24
    void setResultItems(); //805bcdc4
    void loadCupModel(); //805bcf30
    void saveCup(); //805bd050

    PtmfHolder_1A<AwardResults, void, u32> mOnClickHandler; //0x44 805bc73c
    AwardCupModel* mAwardCupModel; //0x58
    PageManipulatorManager mManipulatorManager; //0x5c
    LayoutUIControl mAwardTypeWin; //0x1a0
    LayoutUIControl mAwardRankWin; //0x314
    AwardDemoCongratulations mCongratulations; //0x488
    AwardDemoResultItem mDemoResultItems[12]; //0x5fc
    bool mIsTeams; //0x176c
    u8 mBestPosition; //0x176d of the local players
    u8 mLocalPlayerCount; //0x176e
    u8 mPlayerCount; //0x176f
};
static_assert(sizeof(AwardResults) == 0x1770);

}//namespace Pages

} // namespace UI
