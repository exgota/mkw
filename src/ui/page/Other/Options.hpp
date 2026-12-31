#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/Options.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/PushButton.hpp>

namespace UI {

//_sinit_ at 80601284
namespace Pages {
class Options : public Page { //ID 0xC0
public:
    static const PageId id = PAGE_OPTIONS;
    Options(); //805fd518
    ~Options() override; //805fd638 vtable 808ba3ec
    PageId getNextPage() const override; //80601060
    void onInit() override; //805fd6e4
    void onDispose() override; //805fd8e4
    void onActivate() override; //805fd8e8
    NW4R_UT_RTTI_DECL(Options);

    void onButtonClick(PushButton& pushButton, u32 hudSlotId); //805fd90c
    void onBackPress(u32 hudSlotId); //805fda80
    static void triggerPtmf(PtmfHolderBase_2A<void, PushButton&, u32>& handler, PushButton& button, u32 hudSlotId); //80601134
    static void triggerBackPtmf(PtmfHolderBase_1A<void, u32>* handler, u32 hudSlotId); //80601254
    PtmfHolder_2A<Options, void, PushButton&, u32> mOnButtonClickHandler; //0x44 vtable 808ba45c 805fd90c
    PtmfHolder_1A<Options, void, u32> mOnBackPressHandler; //0x58 vtable 808ba450 805fda80
    ControlsManipulatorManager mManipulatorManager; //0x6C
    CtrlMenuPageTitleText mTitleText; //0x290
    PushButton mGcnRumble; //0x404
    PushButton mNintendoWiFi; //0x658
    PushButton mAddMarioKartChannel; //0x8ac
    CtrlMenuBackButton mBackButton; //0xb00 ends at d64
    PageId mNextPageId; //when you press a button

}; //total size 0xd68
static_assert(sizeof(Options) == 0xD68);

class WiFiOptions : public Page { //ID 0xC1
public:
    static const PageId id = PAGE_WIFI_OPTIONS;
    WiFiOptions(); //805fdaa8
    ~WiFiOptions() override; //805fdbd8 vtable 808ba370
    PageId getNextPage() const override; //0x10 8060104c
    void onInit() override; //0x28 805fdc9c
    void onActivate() override; //0x30 805fdf34
    NW4R_UT_RTTI_DECL(WiFiOptions);
    void onButtonClick(PushButton& pushButton, u32 hudSlotId); //805fdf58
    void onBackPress(u32 hudSlotId); //805fe110
    static void triggerPtmf(PtmfHolderBase_2A<void, PushButton&, u32>* handler, PushButton& button, u32 hudSlotId); //80601104
    static void triggerBackPtmf(PtmfHolderBase_1A<void, u32>* handler, u32 hudSlotId); //80601224
    PtmfHolder_2A<WiFiOptions, void, PushButton&, u32> mOnButtonClickHandler; //0x44 805fdf58 808ba3e0
    PtmfHolder_1A<WiFiOptions, void, u32> mOnBackPressHandler; //0x58 805fe110 808ba3d4
    ControlsManipulatorManager mManipulatorManager; //0x6C
    CtrlMenuPageTitleText mTitleText; //0x290
    PushButton mRegionSetting; //0x404
    PushButton mFlagAndRegion; //0x658
    PushButton mMessageService; //0xb00
    PushButton mDataSharing; //0x8ac
    PushButton mMiiDisplay; //0xd54
    CtrlMenuBackButton mBackButton; //0xfa8 to 120C
    PageId mNextPageId;
};
static_assert(sizeof(WiFiOptions) == 0x1210);

class OptionExplanation : public Page {//ID 0xc2 a message box with explanations about the upcoming OptionBox, and a next button
public:
    static const PageId id = PAGE_OPTION_EXPLANATION;
    OptionExplanation(); //805fe128
    ~OptionExplanation() override; //805fe240 vtable 808ba2f4
    void onInit() override; //0x28 805fe2e0
    void onActivate() override; //0x30 805fe460
    NW4R_UT_RTTI_DECL(OptionExplanation);
    void onButtonClick(PushButton& pushButton, u32 hudSlotId); //805fe48c
    void onBackPress(u32 hudSlotId); //805fe57c
    static void triggerPtmf(PtmfHolderBase_2A<void, PushButton&, u32>* handler, PushButton& button, u32 hudSlotId); //806010d4
    static void triggerPtmf(PtmfHolderBase_1A<void, u32>* handler, u32 hudSlotId); //806011f4
    PtmfHolder_2A<OptionExplanation, void, PushButton&, u32> mOnButtonClickHandler; //0x44 805fe48c 808ba364
    PtmfHolder_1A<OptionExplanation, void, u32> mOnBackPressHandler; //0x58 805fe57c 808ba358
    ControlsManipulatorManager mManipulatorManager; //0x6C
    CtrlMenuPageTitleText mTitleText; //0x290
    MessageWindowControl mMessageWindow; //0x404
    PushButton mNextButton; //0x578
    CtrlMenuBackButton mBackButton; //0x7cc
    PageId mNextPageId; //a30, if set to 0, chains into itself
};
static_assert(sizeof(OptionExplanation) == 0xa34);

class OptionChoice : public Page { //ID 0xc3 (2used buttons) and ID 0xc4(3 buttons), a message box with yes/no buttons
public:
    static const PageId id = PAGE_OPTIONS_2CHOICES;
    // "master" page inits and sets the controls to the correct values
    OptionChoice(); //805fe5f8
    ~OptionChoice() override; //805fe728 vtable 808ba278
    void onInit() override; //0x28 805fe7d4
    void onActivate() override; //0x30 805fea58
    void onResume() override; //0x54 805fea88
    NW4R_UT_RTTI_DECL(OptionChoice);
    void onButtonClick(PushButton& pushButton, u32 hudSlotId); //805febe4
    void onBackPress(u32 hudSlotId); //805fed8c
    void setTitleText(u32 bmgId); //805feb60 inlined
    void setMessageWindowText(u32 bmgId); //805feb6c inlined
    void setButtonText(u32 buttonId, u32 bmgId, u32 ed8); //805feb78 inlined
    void setInitialButton(u8 buttonId); //805febdc
    static void triggerPtmf(PtmfHolderBase_2A<void, PushButton&, u32>* handler, PushButton& button, u32 hudSlotId); //806010a4
    static void triggerBackPtmf(PtmfHolderBase_1A<void, u32>* handler, u32 hudSlotId); //806011c4
    PtmfHolder_2A<OptionChoice, void, PushButton&, u32> mOnButtonClickHandler; //0x44 805febe4 808ba2e8
    PtmfHolder_1A<OptionChoice, void, u32> mOnBackPressHandler; //0x58 805fed8c 808ba2dc
    ControlsManipulatorManager mManipulatorManager; //0x6C
    CtrlMenuPageTitleText mTitleText; //0x290
    MessageWindowControl mMessageWindow; //0x404
    PushButton mButtons[3]; //0x578
    CtrlMenuBackButton mBackButton; //c74 to ed8
    u32 mConfirmationWindowBmgId[3]; //0xed8 tied to which button is pressed
    u32 mUsedButtons; //0xee4
    u32 mChoiceChosen;
    u8 mInitialButton; //0xeec based on rksys setting, mostly
    u8 padding[3];
};
static_assert(sizeof(OptionChoice) == 0xef0);

class RegionOptions : public Page {//ID 0xc5
public:
    static const PageId id = PAGE_REGION_OPTIONS;
    RegionOptions(); //805feda4
    ~RegionOptions() override; //805feefc vtable 808ba1fc
    PageId getNextPage() const override; //0x10 805ff134
    void onInit() override; //0x28 805fef9c
    void onActivate() override; //0x30 805ff128
    NW4R_UT_RTTI_DECL(RegionOptions);
    void onButtonClick(PushButton& pushButton, u32 hudSlotId); //805ff194
    void onBackButtonClick(CtrlMenuBackButton& backButton, u32 hudSlotId); //805ff1e0
    void onBackPress(u32 hudSlotId); //805ff2a0
    static void triggerPtmf(PtmfHolderBase_2A<void, PushButton&, u32>* handler, PushButton& button, u32 hudSlotId); //80601074
    static void triggerBackPtmf(PtmfHolderBase_1A<void, u32>* handler, u32 hudSlotId); //80601194
    PtmfHolder_2A<OptionChoice, void, PushButton&, u32> mOnButtonClickHandler; //0x44 805ff194 808ba26c
    PtmfHolder_2A<OptionChoice, void, CtrlMenuBackButton&, u32> mOnBackButtonClickHandler; //0x58 805ff1e0 808ba26c
    PtmfHolder_1A<OptionChoice, void, u32> mOnBackPressHandler; //0x6c 805ff2a0 808ba260
    ControlsManipulatorManager mManipulatorManager; //0x80
    CtrlMenuPageTitleText mTitleText; //0x2A4
    MessageWindowControl mMessageWindow; //418
    PushButton mYesButton; //0x58c
    CtrlMenuBackButton mBackButton; //0x7e0
}; //0xa44
static_assert(sizeof(RegionOptions) == 0xa44);

class MasterOptions : public Page { //ID 0xc6 chooses which option to load depending on the section and which button was pressed in the generic box pages
public:
    static const PageId id = PAGE_MASTER_OPTIONS;
    //0xc2 = choice, 0xc3 and c4 = choice, 0xc7 = waiting, 0xc8 = choice saved
    MasterOptions(); //805ffloat8
    ~MasterOptions() override; //805ff3a4 vtable 808ba180
    PageId getNextPage() const override; //0x10 80601014
    void onInit() override; //0x28 805FF40C
    void onActivate() override; //0x30 805fF478
    void beforeEntranceAnimations() override; //0x38 805ff4d8
    void beforeExitAnimations() override; //0x40 805ff4dc
    void afterControlUpdate() override; //0x4c 805ff4e0
    void onResume() override; //0x54 805ff6c4 sets the option in rksys too
    NW4R_UT_RTTI_DECL(MasterOptions);
    void setNextPageType(u32 r4); //806000c4 inlined at 805fe070, no idea what r4 is
    void loadOptionChoice(u32 r4); //806003e0 called by OnDeactivate r4 is add page layer r5, called if type = 0
    void loadOptionFirstExplanation(u32 r4); //80600128 same, called if type >= 1
    void loadOptionNextExplanation(u32 r4); //806002e4 inlined
    void loadOptionChoiceSaved(); //806009fc loads message box page 0xc8
    void loadOptionWaitingNetwork(); //8060079c inlined loads waiting page 0xC7
    void loadOptionWaiting(); //806008cc, inlined
    void loadOptionChoiceSavedNetwork(); //806009fc to get error code
    static void triggerPtmf(PtmfHolderBase_1A<void, u32>& handler, u32 hudSlotId); //80601164
    PtmfHolder_1A<MasterOptions, void, u32> mOnClickHandler; //0x44 80600F88 back press and ChoiceSaved boxes
    ManipulatorManager mManipulatorManager; //0x58
    u32 mNextPageType; //0x68 0 = choice box, >= 1 explanation box
    u32 unk_0x6C; //0x6C
    PageId mNextPageId; //0x70
    u32 mChoiceChosen; //0x74 used to set the correct text
};
static_assert(sizeof(MasterOptions) == 0x78);
}//namespace Pages

} // namespace UI
