#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/Message.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>

namespace UI {

namespace Pages {

// A page that shows a message until A is pressed.
class Click : public Page {
public:
    Click(); //805f8d5c
    ~Click() override; //805f8de0 vtable 808b9d70
    void onInit() override; //0x28 805f8e48
    void onActivate() override; //0x30 805f8eb8
    void afterControlUpdate() override; //0x4c 805f8edc
    NW4R_UT_RTTI_DECL(Click);
    virtual void reset(); //0x64 805f8f40
    virtual void setMessageWindowText(u32 bmgId, const Text::Info* text = nullptr) = 0; //0x68
    virtual void setButtonImage() = 0; //0x6c
    void onClick(u32 hudSlotId); //805f8f54

    PageManipulatorManager mManipulatorManager; //0x44
    const PtmfHolderBase_1A<void, Click&>* mOnCloseHandler; //0x188 tells the page that asked for the message
    PtmfHolder_1A<Click, void, u32> mOnClickHandler; //0x18c 808b9de0
    u32 mLocalPlayerBitfield; //0x1a0
    bool mIsClosing; //0x1a4 set by other pages to close this one without a press
}; //total size 0x1a8
static_assert(sizeof(Click) == 0x1a8);

// The version that opens on top of another page, 0x4d for example explains the drift types.
class MessageBoxTransparent : public Click {
public:
    static const PageId id = PAGE_MESSAGE_BOX_TRANSPARENT;
    MessageBoxTransparent(); //805f8fac
    ~MessageBoxTransparent() override; //805f9054 vtable 808b9d00
    void onInit() override; //0x28 805f90e8
    void beforeEntranceAnimations() override; //0x38 805f924c
    void afterExitAnimations() override; //0x44 805f9290
    NW4R_UT_RTTI_DECL(MessageBoxTransparent);
    void reset() override; //0x64 805f9224
    void setMessageWindowText(u32 bmgId, const Text::Info* text = nullptr) override; //0x68 805f9244
    void setButtonImage() override; //0x6c 805f92d4

    MessageWindowControlScaleFade mMessageWindow; //0x1a8
    LayoutUIControlScaleFade mAButton; //0x31c
    BlackBackControlForMessage mBackground; //0x490
}; //total size 0x604
static_assert(sizeof(MessageBoxTransparent) == 0x604);

// The version with a title that fills the screen, 0x51 and 0xc8 for example.
class MessageBox : public Click {
public:
    static const PageId id = PAGE_MESSAGEBOX;
    MessageBox(); //805f931c
    ~MessageBox() override; //805f93dc vtable 808b9c90
    void onInit() override; //0x28 805f9474
    NW4R_UT_RTTI_DECL(MessageBox);
    PageId getNextPage() const override { return mNextPageId; } //0x10 805f9678
    void reset() override; //0x64 805f95c0
    void setMessageWindowText(u32 bmgId, const Text::Info* text = nullptr) override; //0x68 805f9628
    void setButtonImage() override; //0x6c 805f9630
    void setTitleText(u32 bmgId, const Text::Info* text = nullptr); //805f9620

    CtrlMenuPageTitleText mTitleText; //0x1a8
    MessageWindowControl mMessageWindow; //0x31c
    LayoutUIControl mAButton; //0x490
    PageId mNextPageId; //0x604
}; //total size 0x608
static_assert(sizeof(MessageBox) == 0x608);

} // namespace Pages
} // namespace UI
