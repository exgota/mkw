#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/GhostRace.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/page/Other/Message.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/ctrl/GhostInfoControl.hpp>

namespace UI {

//_sinit_ at 805e0c18
namespace Pages {
class GhostRaceExplanation : public Page { //ID 0x9f
public:
    static const PageId id = PAGE_GHOST_RACE_EXPLANATION;
    GhostRaceExplanation(); //805de9f0
    ~GhostRaceExplanation() override; //805deb08 vtable 808b91a0
    int isHomeMenuWorking() const; //0x14 805deeac
    void onInit() override; //0x28 805deba8
    void onActivate() override; //0x30 805ded24
    NW4R_UT_RTTI_DECL(GhostRaceExplanation);
    void onButtonClick(PushButton& button, u32 hudSlotId); //805deefc
    void onBackPress(u32 hudSlotId); //805def88
    PtmfHolder_2A<GhostRaceExplanation, void, PushButton&, u32> mOnButtonClickHandler; //0x44 805deefc vtable 808b9210
    PtmfHolder_1A<GhostRaceExplanation, void, u32> mOnBackPressHandler; //0x58 805def88 vtable 808b9204
    ControlsManipulatorManager mManipulatorManager; //0x6c
    CtrlMenuPageTitleText mTitleText; //0x290
    MessageWindowControl mMessageWindow; //0x404
    PushButton mNextButton; //0x578
    CtrlMenuBackButton mBackButton; //0x7cc
}; //0xa30
static_assert(sizeof(GhostRaceExplanation) == 0xa30);

class GhostRaceMgr : public Page { //ID 0xa0
public:
    static const PageId id = PAGE_GHOST_RACE_MGR;
    GhostRaceMgr(); //805defd4
    ~GhostRaceMgr() override; //805df058 vtable 808b9130
    PageId getNextPage() const override; //805e0b08
    void onInit() override; //0x28 805df0c0
    void onActivate() override; //0x30 805df1d0
    void beforeEntranceAnimations() override; //0x38 805df2f0
    void beforeExitAnimations() override; //0x40 805df2f4
    void afterControlUpdate() override; //0x4c 805df2f8
    void onResume() override; //0x54 805df540
    NW4R_UT_RTTI_DECL(GhostRaceMgr);

    //only called if RKSYS DLd ghost request failed; also displays errors if one occurs
    void downloadGhost(); //805df978 
    void prepareRace(); //805e0344
    void onErrorBoxClick(MessageBox& msgBoxPage); //805e053c

    PtmfHolder_1A<GhostRaceMgr, void, MessageBox&> mOnErrorBoxClickHandler;//0x44 805e053c vtable 808b9194 
    ManipulatorManager mManipulatorManager; //0x58
    u8 unk_0x68[4];
    bool mHasRKG; //0x6c
    u8 padding2[3];
    RKG mRkg; //0x70
    PageId mNextPage; //0x2870
}; //0x2874
static_assert(sizeof(GhostRaceMgr) == 0x2874);

class GhostRaceInfo : public Page { //ID 0xA1
public:
    static const PageId id = PAGE_GHOST_RACE_INFO;
    GhostRaceInfo(); //805e0584
    ~GhostRaceInfo() override; //805e069c vtable 808b90b4
    void onInit() override; //0x28 805e073c
    void onActivate() override; //0x30 805e08b4
    NW4R_UT_RTTI_DECL(GhostRaceInfo);
    void onButtonClick(PushButton& button, u32 hudSlotId); //805e0918
    void onBackPress(u32 hudSlotId); //805e0a44
    void updateGhostInfo(const RKG& rkg); //805e08c0
    PtmfHolder_2A<GhostRaceInfo, void, PushButton&, u32> mOnButtonClickHandler; //0x44 805e0918 vtable 808b3124
    PtmfHolder_1A<GhostRaceInfo, void, u32> mOnBackPressHandler; //0x58 805e0a44 vtable 808b9118
    ControlsManipulatorManager mManipulatorManager; //0x6c
    CtrlMenuPageTitleText mTitleText; //0x290
    GhostInfoControl mGhostInfoControl; //0x404
    PushButton mChallengexButton; //0x650
    CtrlMenuBackButton mBackButton; //0x8a4
    u32 mActionTaken; //0xb08 0 = challenge, 1 back
}; //0xb0c
static_assert(sizeof(GhostRaceInfo) == 0xb0c);
}//namespace Pages

} // namespace UI
