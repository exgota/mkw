#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/WFCConnect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>

namespace UI {


#define _WFCCONNECTPAGEaa&_

namespace Pages {
//_sinit_ at 0x8064944c
class WFCConnect : public Page { //ID 0x84
public:
    static const PageId id = PAGE_WFC_CONNECT;
    enum Status {};
    WFCConnect(); //806467d4
    ~WFCConnect() override; //80646850 vtable 808bfaa4
    PageId getNextPage() const override; //0x10 806478c4
    int isHomeMenuWorking() const override; //0x14 80647998
    void onInit() override; //0x28 806468b8
    void onActivate() override; //0x30 80646924
    void onDeactivate() override; //0x34 80646e00
    void beforeEntranceAnimations() override; //0x38 80646dd4
    void afterEntranceAnimations() override; //0x3c 80646dd8
    void beforeExitAnimations() override; //0x40 80646df8
    void afterExitAnimations() override; //0x44 80646dfc
    void afterControlUpdate() override; //0x4c 80646eb0
    void onResume() override; //0x54 806474e8
    NW4R_UT_RTTI_DECL(WFCConnect);

    void setText(); //806479dc title, globe etc...
    static u32 getTitleBMGId(); //80647cec
    void onDisconnect(); //80647db8 unused?
    PtmfHolder_1A<WFCConnect, void, Click&> mOnDisconnectHandler; //0x44 80647db8
    s32 mStatus; //0x58
    ManipulatorManager mManipulatorManager; //0x5c
    bool mIsScheduleChanged; //0x6c
    bool mIsDataAllowed; //0x6d
    bool mIsConnected; //0x6e
    u8 padding;
};
static_assert(sizeof(WFCConnect) == 0x70);

class WFCDataStatement : public Page { //ID 0x85 https://imgur.com/Qy2s24P
public:
    static const PageId id = PAGE_WFC_DATA_STATEMENT;
    WFCDataStatement(); //80647ecc
    ~WFCDataStatement() override; //80647fe4 vtable 808bfa28
    void onInit() override; //0x28 80648084
    void onActivate() override; //0x30 80648220
    NW4R_UT_RTTI_DECL(WFCDataStatement);

    void onButtonClick(PushButton& button, u32 hudSlotId); //80648404
    void onBackPress(); //80648480
    void setType(u32 type);
    PtmfHolder_2A<WFCDataStatement, void, PushButton&, u32> mOnButtonClickHandler; //0x44 80648404
    PtmfHolder_1A<WFCDataStatement, void, u32> mOnBackPressHandler; //0x58 80648480
    ControlsManipulatorManager mManipulatorManager; //0x6c
    CtrlMenuPageTitleText mTitleText; //0x290
    MessageWindowControl mExplanationBox; //0x404
    PushButton mNextButton; //0x578
    CtrlMenuBackButton mBackButton; //0x7cc
    s32 mType; //0xa30 0: no back button, message bmg id 7401 (when you play) 1: back button, message bmg id 7408 (mii privacy)
    s32 mResult; //0xa34
};
static_assert(sizeof(WFCDataStatement) == 0xa38);

class WFCAllowData : public Page { // ID 0x86 https://imgur.com/o7Gyanj
public:
    static const PageId id = PAGE_WFC_DATA_ALLOW;
    WFCAllowData(); //806484a8
    ~WFCAllowData() override; //80648610 vtable 808bf994
    void onInit() override; //0x28 806486bc
    void onActivate() override; //0x30 806488b4
    void onResume() override; //0x54 80648a24
    NW4R_UT_RTTI_DECL(WFCAllowData);

    void onButtonClick(PushButton& button, u32 hudSlotId); //80648afc
    void onBackButtonClick(CtrlMenuBackButton& backButton, u32 hudSlotId); //80648afc

    PtmfHolder_2A<WFCAllowData, void, PushButton&, u32> mOnButtonClickHandler; //0x44 80648afc
    PtmfHolder_1A<WFCAllowData, void, u32> mOnBackPressHandler; //0x58 80648c9c
    PtmfHolder_2A<WFCAllowData, void, s32, PushButton&> mOnRefuseHandler; //0x6c 80648cb4
    ControlsManipulatorManager mManipulatorManager; //0x80
    CtrlMenuPageTitleText mTitleText; //0x2a4
    MessageWindowControl mExplanationBox; //0x418
    PushButton mAllowButton; //0x58c
    PushButton mRefuseButton; //0x7e0
    CtrlMenuBackButton mBackButton; //0xa34
    s32 mResult; //0xc98

};
static_assert(sizeof(WFCAllowData) == 0xc9c);

class WFCDisconnect : public Page { //ID 0x87, fills YesNo PopUp with "Disconnect from Nintendo WFC"
public:
    static const PageId id = PAGE_WFC_DISCONNECT;
    WFCDisconnect(); //80648de8
    ~WFCDisconnect() override; //80648e64 vtable 808bf924
    void onInit() override; //80648ecc
    void onActivate() override; //0x30 80648f28
    void onDeactivate() override; //0x34 8064912c sets DisconnectMgr's status
    void beforeEntranceAnimations() override; //0x38 80649124
    void beforeExitAnimations() override; //0x40 80649128
    void onResume() override; //0x54 806491dc
    NW4R_UT_RTTI_DECL(WFCDisconnect);

    void onYesNoYesClick(PushButton& button, u32 buttonId); //806491ec

    s32 mIsConnected; //0x44
    ManipulatorManager mManipulatorManager; //0x48
    PtmfHolder_2A<WFCDisconnect, void, s32, PushButton&> mOnYesNoYesClickHandler; //0x58 806491ec "Schedule Disconnection"
};
static_assert(sizeof(WFCDisconnect) == 0x6c);

}//namespace Pages

} // namespace UI
