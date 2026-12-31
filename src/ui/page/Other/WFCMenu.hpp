#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/WFCMenu.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/page/Other/Approve.hpp>

namespace UI {

//_sinit_ at 8064d804

//Anims do no follow the brctr, instead:

class FriendStatusButton : public PushButton {
public:
    static const char stateAnmGroup[]; //80899984
    static const char state2AnmGroup[]; //808999b8
    static const char offlineAnm[]; //80899990
    static const char randomMatchingAnm[]; //8089998
    static const char friendParentAnm[]; //808999a8
    static const char offline2Anm[]; //808999c0
    static const char randomMatching2Anm[]; //808999d0
    static const char friendParent2Anm[]; //808999e0

    FriendStatusButton(); //8064b2c0 inlined
    ~FriendStatusButton() override; //8064b2fc vtable 808bffc0
    void initSelf(); //0x18 8064b444
    void onUpdate(); //0x1c 8064b450
    NW4R_UT_RTTI_DECL(FriendStatusButton);
    const char* getTypeName() const override; //0x2c 8064b2b4
    void onSelect(u32 hudSlotId) override; //0x40 8064b4c0
    void onDeselect(u32 hudSlotId) override; //0x44 8064b4c4

    void load(const char* folderName, const char* ctrName, const char* variant); //8064b354
    void updateButtonStatus(); //8064b4c8
    s32 mFrames; //increments by 1 each frame, resets at 300, used to know when to call updatestatus
    s32 mCurStatus; //0x258 0 = nothing, 1 = public, 2 = froom 

}; //total size 0x25C

namespace Pages {
class Approve2PWFC : public Page { //ID 0x8a, just a wrapper that activates Approve with "X and Y will connect to WFC together. Is this OK?"
public:
    static const PageId id = PAGE_APPROVE2P_WFC;
    Approve2PWFC(); //8064aef8
    ~Approve2PWFC(); //8064af74 vtable 808c000c
    PageId getNextPage() const override; //8064b224
    void onInit() override; //0x28 8064afdc
    void onActivate() override; //0x30 8064b048
    void beforeEntranceAnimations() override; //0x38 8064b15c
    void beforeExitAnimations() override; //0x40 8064b160
    void onResume() override; //0x54 8064b164
    NW4R_UT_RTTI_DECL(Approve2PWFC);

    void onApprove(Approve& approvePage, f32 delay); //8064b23c

    PtmfHolder_2A<Approve2PWFC, void, Approve&, f32> mOnApproveHandler; //0x44
    ManipulatorManager mManipulatorManager; //0x58
};
static_assert(sizeof(Approve2PWFC) == 0x68);

class WFCMainMenu : public Page { //ID 0x8B
public:
    static const PageId id = PAGE_WFC_MAIN;
    WFCMainMenu(); //8064b640
    ~WFCMainMenu() override; //8064b850 vtable 808bff44 
    PageId getNextPage() const override; //8064d688
    void onInit() override; //8064b910 
    void onActivate() override; //8064bc90
    NW4R_UT_RTTI_DECL(WFCMainMenu);

    void onWorldwideButtonClick(PushButton& button, u32 hudSlotId); //8064bce8
    void onRegionalButtonClick(PushButton& button, u32 hudSlotId); //8064bdc4
    void onFriendsButtonClick(FriendStatusButton& button, u32 hudSlotId); //8064bea0
    void onBackButtonClick(CtrlMenuBackButton& backButton, u32 hudSlotId); //8064bee4
    void onButtonSelect(PushButton& button, u32 hudSlotId); //8064bf4c
    void onBackPress(u32 hudSlotId); //8064bfb8

    PtmfHolder_2A<WFCMainMenu, void, PushButton&, u32> mOnWorldwideClick; //0x44 vtable 808bffb4 8064bce8
    PtmfHolder_2A<WFCMainMenu, void, PushButton&, u32> mOnRegionalClick; //0x58 vtable 808bffb4 8064bdc4
    PtmfHolder_2A<WFCMainMenu, void, PushButton&, u32> mOnFriendsClick; //0x6C vtable 808bffb4 8064bea0
    PtmfHolder_2A<WFCMainMenu, void, PushButton&, u32> mOnBackButtonClick; //0x80 vtable 808bffb4 8064bee4 ctrlmenubackbutton
    PtmfHolder_2A<WFCMainMenu, void, PushButton&, u32> mOnButtonSelectHandler; //0x94 vtable 808bffb4 8064bf4c
    PtmfHolder_1A<WFCMainMenu, void, u32> mOnBackPress; //0xA8 vtable 808bffa8 8064bfb8
    CtrlMenuPageTitleText mCtrlMenuPageTitleText; //0xBC
    PushButton mWorldwideButton; //0x230
    PushButton mRegionalButton; //0x484
    FriendStatusButton mFriendsButton; //0x6D8
    CtrlMenuBackButton mBackButton; //0x934
    CtrlMenuInstructionText mBottomText; //0xb98
    ControlsManipulatorManager mManipulatorManager; //0xd0c
    PageId mNextPageId; //when you press a button
};//total size 0xf34
static_assert(sizeof(WFCMainMenu) == 0xf34);

class WFCModeSelect : public Page { //ID 0x8C
public:
    static const PageId id = PAGE_WFC_MODE_SELECT;
    WFCModeSelect(); //8064bfd8
    ~WFCModeSelect() override; //8064c170
    PageId getNextPage() const override; //8064d674
    void onInit() override; //8064c220
    void onActivate() override; //8064c4f8
    NW4R_UT_RTTI_DECL(WFCModeSelect);

    void onModeButtonClick(PushButton& modeButton, u32 hudSlotId); //8064c610
    void onBackButtonClick(CtrlMenuBackButton& backButton, u32 hudSlotId); //8064c718
    void onModeButtonSelect(PushButton& modeButton, u32 hudSlotId); //8064c75c
    void onBackPress(u32 hudSlotId); //8064c7b0

    PtmfHolder_2A<WFCModeSelect, void, PushButton&, u32> mOnModeButtonClickHandler; //0x44 8064c610
    PtmfHolder_2A<WFCModeSelect, void, PushButton&, u32> mOnBackButtonClickHandler; //0x58 8064c718
    PtmfHolder_2A<WFCModeSelect, void, PushButton&, u32> mOnButtonSelectHandler; //0x6c 8064c75c
    PtmfHolder_1A<WFCModeSelect, void, u32> mOnBackPressHandler; //0x80 8064c7b0
    CtrlMenuPageTitleText mTitleText; //0x94
    PushButton mVsButton; //0x208
    PushButton mBattleButton; //0x45c
    CtrlMenuBackButton mBackButton; //0x6b0
    CtrlMenuInstructionText mBottomText; //0x914
    ControlsManipulatorManager mManipulatorManager; //0xa88
    PageId mNextPage; //0xCAC
};//total size 0xcb0
static_assert(sizeof(WFCModeSelect) == 0xcb0);

class WFCFriendsMenu : public Page { //ID 0x8D
public:
    static const PageId id = PAGE_WFC_FRIENDS_MENU;
    WFCFriendsMenu(); //8064c7c8
    ~WFCFriendsMenu() override; //8064c9d8 vtable 808bfe4c
    PageId getNextPage() const override; //8064d660
    void onInit() override; //8064ca98
    void onActivate() override; //8064cf18
    void onDeactivate() override; //8064cff8
    NW4R_UT_RTTI_DECL(WFCFriendsMenu);

    void onRosterButtonClick(FriendStatusButton& button, u32 hudSlotId); //8064d0a0
    void onRegisterButtonClick(PushButton& button, u32 hudSlotId); //8064d1e8
    void onCreateRoomButtonClick(PushButton& button, u32 hudSlotId); //8064d330
    void onBackButtonClick(CtrlMenuBackButton& backButton, u32 hudSlotId); //8064d4f4
    void onButtonSelect(PushButton& button, u32 hudSlotId); //8064d5a0
    void onBackPress(u32 hudSlotId); //8064d60c

    PtmfHolder_2A<WFCFriendsMenu, void, PushButton&, u32> mOnRosterButtonClick; //0x44 8064d0a0
    PtmfHolder_2A<WFCFriendsMenu, void, PushButton&, u32> mOnRegisterButtonClick; //0x58 8064d1e8
    PtmfHolder_2A<WFCFriendsMenu, void, PushButton&, u32> mOnCreateRoomButtonClick; //0x6C 8064d330
    PtmfHolder_2A<WFCFriendsMenu, void, PushButton&, u32> mOnBackButtonClick; //0x80 8064d4f4
    PtmfHolder_2A<WFCFriendsMenu, void, PushButton&, u32> mOnButtonSelectHandler; //0x94 8064d5a0
    PtmfHolder_1A<WFCFriendsMenu, void, u32> mOnBackPress; //0xA8 vtable 808bffa8 8064d60c
    CtrlMenuPageTitleText mTitleText; //0xbc
    FriendStatusButton mRosterButton; //0x230
    PushButton mRegisterButton; //0x48c
    PushButton mCreateRoomButton; //0x6e0
    CtrlMenuBackButton mBackButton; //0x934
    CtrlMenuInstructionText mBottomText; //0xb98
    ControlsManipulatorManager mManipulatorManager; //0xd0c
    PageId mNextPage; //0xf30
};//total size 0xf34
static_assert(sizeof(WFCFriendsMenu) == 0xf34);

}//namespace Pages

} // namespace UI
