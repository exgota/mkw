#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/LicenseSettings.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/page/Other/Message.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/mii/MiiGroup.hpp>
#include <ui/page/Other/Approve.hpp>

namespace UI {

//_sinit_ at 805ee894
class LicenseControl : public LayoutUIControl {
public:
    //the destructor at 805ebf10 is generated, vtable 808b992c
    NW4R_UT_RTTI_DECL(LicenseControl);
    const char* getTypeName() const override; //0x2c 805ea818
}; //total size 0x174

class LicenseButton : public PushButton {
public:
    //the constructor at 805eaa6c and the destructor at 805eaaa8 are generated, vtable 808b98e0
    NW4R_UT_RTTI_DECL(LicenseButton);
    const char* getTypeName() const override; //0x2c 805ea824
};

//! Shows a license on a control. It has no state, but the game passes an object all the same.
class LicenseDisplay {
public:
    //! Loads the Mii of a license, or removes the Mii if there is no such license.
    void loadMii(u32 licenseId, MiiGroup& miiGroup, u32 miiIdx); //805ea7c4
    //! Control is LicenseButton (805eae94) or LicenseControl (805ec4e8).
    template <typename Control>
    void show(Control& control, u8 licenseId, MiiGroup& miiGroup, u32 miiIdx);
};

namespace Pages {
class LicenseSelect : public Page { //ID 0x65
public:
    static const PageId id = PAGE_LICENSE_SELECT;
    LicenseSelect(); //805ea834
    ~LicenseSelect() override; //805eab00 vtable 808b984c
    void onInit() override; //0x28 805eabb8 
    void onActivate() override; //0x30 805eb774
    void afterControlUpdate() override; //0x4c 805eb79c
    void onResume() override; //0x54 805eb798
    NW4R_UT_RTTI_DECL(LicenseSelect);
    PageId getNextPage() const override { return mNextPageId; } //0x10 805ee658
    void onLicenseButtonClick(PushButton& button, u32 hudSlotId); //805eb7a0
    void onOptionsButtonClick(PushButton& button, u32 hudSlotId); //805ebb44
    void onBackButtonClick(PushButton& button, u32 hudSlotId); //805ebc8c
    void onBackPress(u32 hudSlotId); //805ebcd0
    void onNewLicenseApprove(Approve& page, f32 delay); //805ebce8
    void onChangeMiiApprove(Approve& page, f32 delay); //805ebd44
    void onDisapprove(Approve& page, f32 delay); //805ebda0

    PtmfHolder_2A<LicenseSelect, void, PushButton&, u32> mOnLicenseButtonClickHandler; //0x44
    PtmfHolder_2A<LicenseSelect, void, PushButton&, u32> mOnOptionsButtonClickHandler; //0x58
    PtmfHolder_2A<LicenseSelect, void, PushButton&, u32> mOnBackButtonClickHandler; //0x6c
    PtmfHolder_1A<LicenseSelect, void, u32> mOnBackPressHandler; //0x80
    PtmfHolder_2A<LicenseSelect, void, Approve&, f32> mOnNewLicenseApproveHandler; //0x94 the player wants to create a license
    PtmfHolder_2A<LicenseSelect, void, Approve&, f32> mOnChangeMiiApproveHandler; //0xa8 the Mii of the license is gone
    PtmfHolder_2A<LicenseSelect, void, Approve&, f32> mOnDisapproveHandler; //0xbc
    ControlsManipulatorManager mControlManipulatorManager; //0xd0
    CtrlMenuPageTitleText mTitleText; //0x2f4
    LicenseButton mLicenseButtons[4]; //0x468
    PushButton mOptionsButton; //0xdb8
    CtrlMenuBackButton mBackButton; //0x100c
    MiiGroup mMiiGroup; //0x1270
    PageId mNextPageId; //0x1308
}; //total size 0x130c
static_assert(sizeof(LicenseSelect) == 0x130c);

class LicenseChangeMii : public Page { //ID 0x66 comes after choose mii
public:
    static const PageId id = PAGE_LICENSE_CHANGE_MII;
    LicenseChangeMii(); //805ebdac
    ~LicenseChangeMii() override; //805ebf68 vtable 808b97b8
    void onInit() override; //0x28 805ec008
    void onActivate() override; //0x30 805ec274
    NW4R_UT_RTTI_DECL(LicenseChangeMii);
    PageId getNextPage() const override { return PAGE_MESSAGEBOX; } //0x10 805ee644
    void updateMiiGroup(const RFLCreateID* createId); //805ecdc8 updates MiiGroup with selected mii in case it is then chosen
    void prepareMessageBox(); //805ecdd8 updates page 52 with the correct text
    void createLicense(); //805ecf2c
    void updateLicense(); //805ecff0 gives the Mii to the current license
    void prepareResultMessage(); //805ed16c updates page 51 with the correct text
    void onClick(u32 hudSlotId); //805ed2d4
    void onMiiApprove(Approve& page, f32 delay); //805ed450
    void onMiiDisapprove(Approve& page, f32 delay); //805ed45c
    void onMessageBoxClose(Click& page); //805ed468

    PtmfHolder_1A<LicenseChangeMii, void, u32> mOnClickHandler; //0x44
    PtmfHolder_2A<LicenseChangeMii, void, Approve&, f32> mOnMiiApproveHandler; //0x58
    PtmfHolder_2A<LicenseChangeMii, void, Approve&, f32> mOnMiiDisapproveHandler; //0x6c
    PtmfHolder_1A<LicenseChangeMii, void, Click&> mOnMessageBoxCloseHandler; //0x80
    PageManipulatorManager mPageManipulatorManager; //0x94
    CtrlMenuPageTitleText mTitleText; //0x1d8
    LicenseControl mLicenseControl; //0x34c
    MessageWindowControl mMessageWindowControl; //0x4c0
    MiiGroup mMiiGroup; //0x634
}; //total size 0x6cc
static_assert(sizeof(LicenseChangeMii) == 0x6cc);

class LicenseSettings : public Page { //ID 0x67
public:
    static const PageId id = PAGE_LICENSE_SETTINGS;

    enum ButtonId {
        BUTTON_RECORDS = 2,
        BUTTON_CHANGE_MII = 3,
        BUTTON_ERASE_LICENSE = 4,
        BUTTON_BACK = 5
    };

    LicenseSettings(); //805ed4ec 
    ~LicenseSettings() override; //805ed70c vtable 808b973c
    void onInit() override; //0x28 805ed7e4
    void onActivate() override; //0x30 805edbf8
    NW4R_UT_RTTI_DECL(LicenseSettings);
    PageId getNextPage() const override { return mNextPageId; } //0x10 805ee630

    void onRecordsButtonClick(PushButton& button, u32 hudSlotId); //805edc50
    void onChangeMiiButtonClick(PushButton& button, u32 hudSlotId); //805edc94
    void onEraseLicenseButtonClick(PushButton& button, u32 hudSlotId); //805edcd8
    void onBackButtonClick(PushButton& button, u32 hudSlotId); //805edd1c
    void onButtonSelect(PushButton& button, u32 hudSlotId); //805edd68
    void onBackPress(u32 hudSlotId); //805eddd4

    PtmfHolder_2A<LicenseSettings, void, PushButton&, u32> mOnRecordsButtonClickHandler; //0x44
    PtmfHolder_2A<LicenseSettings, void, PushButton&, u32> mOnChangeMiiButtonClickHandler; //0x58
    PtmfHolder_2A<LicenseSettings, void, PushButton&, u32> mOnEraseLicenseButtonClickHandler; //0x6c
    PtmfHolder_2A<LicenseSettings, void, PushButton&, u32> mOnBackButtonClickHandler; //0x80
    PtmfHolder_2A<LicenseSettings, void, PushButton&, u32> mOnButtonSelectHandler; //0x94
    PtmfHolder_1A<LicenseSettings, void, u32> mOnBackPressHandler; //0xa8
    ControlsManipulatorManager mControlsManipulatorManager; //0xbc
    CtrlMenuPageTitleText mTitleText;    //0x2e0
    LicenseControl mLicenseControl; //0x454
    PushButton mRecordsButton; //0x5c8
    PushButton mChangeMiiButton; //0x81c
    PushButton mEraseLicenseButton; //0xa70
    CtrlMenuBackButton mBackButton;  //0xcc4
    CtrlMenuInstructionText mBottomText; //0xf28
    MiiGroup mMiiGroup; //0x109c
    PageId mNextPageId; //0x1134
}; //total size 0x1138
static_assert(sizeof(LicenseSettings) == 0x1138);

class LicenseErase : public Page { //ID 0x68
public:
    static const PageId id = PAGE_ERASE_LICENSE;
    LicenseErase(); //805eddf4
    ~LicenseErase() override; //805edf84 vtable 808b96b4
    PageId getNextPage() const override; //0x10 805ee41c
    void onInit() override; //0x28 805ee030
    void onActivate() override; //0x30 805ee238
    void onResume() override; //0x54 805ee244
    NW4R_UT_RTTI_DECL(LicenseErase);
    void onYesButtonClick(PushButton& button, u32 hudSlotId); //805ee434
    void onNoButtonClick(PushButton& button, u32 hudSlotId); //805ee578
    void onBackPress(u32 hudSlotId); //805ee5cc
    void onMessageBoxClose(Click& page); //805ee5dc

    PtmfHolder_2A<LicenseErase, void, PushButton&, u32> mOnYesButtonClickHandler; //0x44
    PtmfHolder_2A<LicenseErase, void, PushButton&, u32> mOnNoButtonClickHandler; //0x58
    PtmfHolder_1A<LicenseErase, void, u32> mOnBackPressHandler; //0x6c
    PtmfHolder_1A<LicenseErase, void, Click&> mOnMessageBoxCloseHandler; //0x80
    ControlsManipulatorManager mControlsManipulatorManager; //0x94
    CtrlMenuPageTitleText mTitleText; //0x2b8
    MessageWindowControl mMessageWindow; //0x42c
    PushButton mYesButton; //0x5a0
    PushButton mNoButton; //0x7f4
    CtrlMenuBackButton mBackButton; //0xa48
}; //0xcac
static_assert(sizeof(LicenseErase) == 0xcac);
}//namespace Pages

} // namespace UI
