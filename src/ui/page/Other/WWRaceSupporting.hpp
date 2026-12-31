#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/WWRaceSupporting.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/ctrl/CountDown.hpp>

namespace UI {

//_sinit_ at 8064fba8
class FriendStatusButtonRaceAfter : public PushButton {
public:
    FriendStatusButtonRaceAfter() {}; //8064db68
    ~FriendStatusButtonRaceAfter() override; //8064dba4 vtable 808c0350
    void initSelf() override; //0x18 8064dd38
    void onUpdate() override; //0x1c 8064dd3c
    NW4R_UT_RTTI_DECL(FriendStatusButtonRaceAfter);
    const char* getTypeName() const override; //0x2c 8064db5c

    void load(); //8064dbfc
    void updateStatus(); //8064dd9c
};//Total Size 0x254
static_assert(sizeof(FriendStatusButtonRaceAfter) == 0x254);

namespace Pages { //WW means continental races too

class WWRaceEndCountDown : public Page { //ID 0x45
public:
    static const PageId id = PAGE_WWRACEEND_COUNTDOWN;
    WWRaceEndCountDown(); //8064d834
    ~WWRaceEndCountDown() override; //8064d888 vtable 808c039c
    PageId getNextPage() const override; //0x10 8064fb34
    void onInit() override; //0x28 8064d908 
    void onActivate() override; //0x30 8064d994
    void beforeControlUpdate() override; //0x48 8064db00
    NW4R_UT_RTTI_DECL(WWRaceEndCountDown);

    ManipulatorManager mManipulatorManager; //0x44
    CountDownTimerControl mCountdownControl; //0x54
    CountDown mCountdown; //0x1d0
    PageId mNextPageId; //0x1dc
};
static_assert(sizeof(WWRaceEndCountDown) == 0x1e0);

class WWRaceEnd : public Page { //ID 0x46
public:
    static const PageId id = PAGE_WWRACEEND_MENU;
    WWRaceEnd(); //8064dee8
    ~WWRaceEnd() override; //8064e014 vtable 808c02d4
    PageId getNextPage() const override; //0x10 8064fb14
    void onInit() override; //0x28 8064e0b0
    void onActivate() override; //0x30 8064e3d8
    void beforeEntranceAnimations() override; //0x38 8064e4dc
    void afterControlUpdate() override; //0x4c 8064e4f0
    NW4R_UT_RTTI_DECL(WWRaceEnd);

    void onContinueRaceClick(PushButton& continueButton, u32 hudSlotId); //8064e690
    void onFriendButtonClick(FriendStatusButtonRaceAfter& friendButton, u32 hudSlotId); //8064e80c
    void onQuitClick(PushButton& quitButton, u32 hudSlotId); //8064e8ec

    ControlsManipulatorManager mManipulatorManager; //0x44
    LayoutUIControl mLayout; //0x268
    PushButton mContinueRace; //0x3dc
    FriendStatusButtonRaceAfter mFriendButton; //0x630
    PushButton mQuit; //0x884
    PtmfHolder_2A<WWRaceEnd, void, PushButton&, u32> mOnContinueRaceClickHandler; //0xad8 8064e690
    PtmfHolder_2A<WWRaceEnd, void, FriendStatusButtonRaceAfter&, u32> mOnFriendButtonClickHandler; //0xaec 8064e80c
    PtmfHolder_2A<WWRaceEnd, void, PushButton&, u32> mOnQuitClickHandler; //0xb00 8064e8ec
    PageId mNextPage; //0xb14
    u8 unk_0xb18[0xb20 - 0xb18];
};//0x344
static_assert(sizeof(WWRaceEnd) == 0xb20);

class WWRaceEndQuit : public Page { //ID 0x47
public:
    static const PageId id = PAGE_WWRACEEND_QUIT;
    WWRaceEndQuit(); //8064e9d0
    ~WWRaceEndQuit() override; //8064ea94 vtable 808c0264
    PageId getNextPage() const override; //0x10 8064fb00
    void onInit() override; //0x28 8064eb20
    void onDispose() override; //0x2c 8064ecb4
    void onActivate() override; //0x30 8064ed34
    void onDeactivate() override; //0x34 8064edf8
    void afterControlUpdate() override; //0x4c 8064ee04
    NW4R_UT_RTTI_DECL(WWRaceEndQuit);

    void onYesButtonClick(PushButton& button, u32 hudSlotId); //8064efa4
    void onNoButtonClick(PushButton& button, u32 hudSlotId); //8064f124

    PtmfHolder_2A<WWRaceEndQuit, void, PushButton&, u32> mOnYesButtonClickHandler; //0x44 8064efa4
    PtmfHolder_2A<WWRaceEndQuit, void, PushButton&, u32> mOnNoButtonClickHandler; //0x58 8064f124
    u8 unk_0x6c[0x4];
    ControlsManipulatorManager mManipulatorManager; //0x70
    LayoutUIControl mRaceMsgWindow; //0x294 "Are you sure you want to quit?"
    PushButton mYesButton; //0x408 
    PushButton mNoButton; //0x65c
    PageId mNextPageId;
    u8 unk_0x8b4[0x8];
};
static_assert(sizeof(WWRaceEndQuit) == 0x8bc);

class WWRaceEndWait : public Page { //ID 0x48 "Please wait a moment" at the end of online races
public:
    static const PageId id = PAGE_WWRACEEND_WAIT;
    static const char msgWindowBRCTR[]; //80899ec7
    WWRaceEndWait(); //8064f168
    ~WWRaceEndWait() override; //8064f1b4 vtable 808c0200
    void onInit() override; //0x28 8064f228
    void onActivate() override; //0x30 8064f320
    void afterControlUpdate() override; //0x4c 8064f374 very interesting, sets next section
    NW4R_UT_RTTI_DECL(WWRaceEndWait);
    ManipulatorManager mManipulatorManager; //0x44
    SimpleMessageWindowControl mMsgWindow; //0x54
    u32 mState; //0x1c8 0 nothing, 1 isDisplayingText? unsure
};
static_assert(sizeof(WWRaceEndWait) == 0x1cc);

class DisableHomeButton : public Page { //ID 0x94 used in online races
public:
    static const PageId id = PAGE_DISABLEHOMEMENU;
    DisableHomeButton(); //8064f9d8
    ~DisableHomeButton() override; //8064fa1c vtable 808c019c
    int isHomeMenuWorking() const override; //0x14 8064fae0 returns 3
    void onInit() override; //0x28 8064fa84
    NW4R_UT_RTTI_DECL(DisableHomeButton);
    ManipulatorManager mManipulatorManager; //0x44
}; //total size 0x54
static_assert(sizeof(DisableHomeButton) == 0x54);

}//namespace Pages

} // namespace UI
