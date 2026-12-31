#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/ActionLess.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>

namespace UI {

//_sinit_ at 805bb294
namespace Pages {

class ActionLess : public Page { //has to be ended by another Page
public:
    ActionLess(); //805bab40 inlined
    ~ActionLess() override; //805bab84 vtable 808b7480
    void onInit() override; //0x28 805babec
    void onActivate() override; //0x30 805bac40  
    void afterControlUpdate() override; //0x4c 805bac4c, ends the page
    NW4R_UT_RTTI_DECL(ActionLess);
    virtual void resetText() = 0; //0x64
    virtual void setMessageWindowText(u32 bmgId, const Text::Info* text = nullptr) = 0; //0x68
    void requestEnd(); //805bac84
    ManipulatorManager mManipulatorManager;
    bool mCanEnd; //0x54
    u8 padding[3];
}; //0x58

class AutoEndingTransparent : public ActionLess { //ID 0x4C on top of another page https://imgur.com/Z3zJZLd
public:
    static const PageId id = PAGE_AUTO_ENDING_TRANSPARENT;
    AutoEndingTransparent(); //805bac90
    ~AutoEndingTransparent() override; //805bacf8
    void onInit() override; //0x28 805bad8c
    NW4R_UT_RTTI_DECL(AutoEndingTransparent);
    void resetText() override; //0x64 805bae80
    void setMessageWindowText(u32 bmgId, const Text::Info* text = nullptr) override; //0x68 805bae90
    BusySymbol mBusySymbol; //0x58
    MessageWindowControlScaleFade mMessageWindow; //0x1cc
    BlackBackControlForMessage mBg; //0x340
};

class AutoEnding : public ActionLess { //ID 0x4F but also ID 0x50 and ID 0xc7 used for msg that have a spinner "waiting for"
public:
    static const PageId id = PAGE_AUTO_ENDING;
    AutoEnding(); //805bae98
    ~AutoEnding() override; //805baf68 vtable 808b73a8
    NW4R_UT_RTTI_DECL(AutoEnding);
    PageId getNextPage() const override { return mNextPageId; } //0x10 805bb264
    void onInit() override; //0x28 805bb024
    void resetText() override; //0x64 805bb1c0
    void setMessageWindowText(u32 bmgId, const Text::Info* text = nullptr) override; //0x68 805bb218
    void setTitleText(u32 bmgId, const Text::Info* text = nullptr); //805bb210
    CtrlMenuPageTitleText mTitleText; //0x58 to 0x1CC
    BusySymbol mBusySymbol; //0x1CC to 0x340
    LayoutUIControl* mMessageWindow; //0x340 SimpleMessageWindowControl for page 0x50, else MessageWindowControl
    PageId mNextPageId; //0x344 set to PAGE_NONE by onInit and resetText
}; //total size 0x348
static_assert(sizeof(AutoEnding) == 0x348);

}//namespace pages

} // namespace UI
