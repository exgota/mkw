#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/RegisterPad.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/Page.hpp>
#include <ui/page/System/RecognizePad.hpp>

namespace UI {

//_sinit_ at 806056e4

class ConnectController : public LayoutUIControl {
public:
    ~ConnectController() override; //80603404 vtable 808ba868
    void initSelf() override; //0x18 806035d8
    void onUpdate() override; //0x1c 80603690
    NW4R_UT_RTTI_DECL(ConnectController);
    const char* getTypeName() const override; //0x2c 806033b8
    void load(u32 hudSlotId); //8060345c
    u32 mControllerID; //0x174 same as SectionPad's
};
static_assert(sizeof(ConnectController) == 0x178);

class EasyPairingController : public LayoutUIControl {
public:
    EasyPairingController(); //80604084
    ~EasyPairingController() override; //806040c0 vtable 808ba7b0
    void initSelf() override; //0x18 806042a8
    void onUpdate() override; //0x1c 806043b8
    NW4R_UT_RTTI_DECL(EasyPairingController);
    const char* getTypeName() const override; //0x2c 80604074
    void load(u8 hudSlotId); //80604118
    u32 mControllerID; //0x174 same as SectionPad's
    u8 mHudSlotId; //0x178
    u8 padding[3];
};
static_assert(sizeof(EasyPairingController) == 0x17c);

namespace Pages {
class RegisteredPads : public Page { //ID 0x61 multiple register controllers
public:
    static const PageId id = PAGE_REGISTERED_PADS;
    RegisteredPads(); //80602f04
    ~RegisteredPads() override; //80602f68 vtable 808ba8a4
    PageId getNextPage() const override; //0x10 80603308
    void onInit() override; //0x28 80602fe8
    void onActivate() override; //0x30 806030dc
    void beforeEntranceAnimations() override; //0x38 80603250
    void afterEntranceAnimations() override; //0x3c 80603254
    void afterExitAnimations() override; //0x44 80603304
    void afterControlUpdate() override; //0x4c 80603258
    NW4R_UT_RTTI_DECL(RegisteredPads);
    void registerPad(u32 hudSlotId); //80603350
    PadControl padControls[4]; //0x44
    ManipulatorManager mManipulatorManager; //0x654
    u32 mLocalPlayerCount; //0x664
    bool mCanEnd; //0x668 when back is pressed on page 62 or when OK button
    u8 padding[3];
    u32 mEndAnimDirection; //0x66c
    f32 mEndAnimLength; //0x670
}; //total size 0x674
static_assert(sizeof(RegisteredPads) == 0x674);

class RegisterPad : public Page { //ID 0x62
public:
    static const PageId id = PAGE_REGISTER_PAD;
    RegisterPad(); //80603764
    ~RegisterPad() override; //806038e8 vtable 808ba7ec
    PageId getNextPage() const override; //80603f10 
    int isHomeMenuWorking() const override; //0x14 806055f8
    bool isDVDEnabled() override; //0x18 80603f28 
    void onInit() override; //0x28 806039a4
    void onActivate() override; //0x30 80603b90
    void afterControlUpdate() override; //0x4c 80603ba4
    NW4R_UT_RTTI_DECL(RegisterPad);

    void onBackPress(u32 hudSlotId); //80603f70
    void onStartPress(u32 hudSlotId); //80603fbc display the register wiimote page "press 1 and 2 simultaneously"

    PtmfHolder_1A<RegisterPad, void, u32> mOnBackPressHandler; //0x44 80603f70
    PtmfHolder_1A<RegisterPad, void, u32> mOnStartPress; //0x58 80603fbc
    PageManipulatorManager mManipulatorManager; //0x6c
    CtrlMenuPageTitleText mTitleText; //0x1b0
    LayoutUIControl mAddWiiRemotesMsg; //0x324
    ConnectController mConnectControllers[4]; //0x498
    CtrlMenuInstructionText mBottomText; //0xa78
    CtrlMenuDummyBack mDummyBackButton; //0xbec
    s32 mPlayerCount; //0xd64
    s32 mPlayerId; //0xd68 the player who has to press a button now, or -1
    bool mIsCancelled; //0xd6c
};
static_assert(sizeof(RegisterPad) == 0xd70);

class PairWiimotes : public Page {
public:
    static const PageId id = PAGE_PAIR_WII_REMOTES; //ID 0x63
    enum Status {
        STATUS_END, //for example when all 4 wiimotes are connected
    };
    PairWiimotes(); //80604584
    ~PairWiimotes() override; //80604638 vtable 808ba740
    void onInit() override; //806046dc
    void onActivate() override; //80604940
    void onDeactivate() override; //0x34 806049e4
    void beforeEntranceAnimations() override; //0x38 806049cc
    void afterEntranceAnimations() override; //0x3c 806049c0
    void beforeExitAnimations() override; //0x40 806049d8
    void afterControlUpdate() override; //0x4c 80604a88
    NW4R_UT_RTTI_DECL(PairWiimotes);

    void syncWiimotes(); //80604b00 also unsyncs based on status
    void onBackAndStartPress(u32 hudSlotId); //80604c84

    PtmfHolder_1A<RegisterPad, void, u32> mOnBackAndStartPressHandler; //0x44 80604c84
    PageManipulatorManager mManipulatorManager; //0x58
    LayoutUIControl mBgWindow; //0x19c
    LayoutUIControl mPress12Msg; //0x310
    LayoutUIControl mOkMsg; //0x484
    EasyPairingController mEasyPairings[4]; //0x5f8
    Status mStatus; //0xbe8
    f32 unk_0xbec;
};
static_assert(sizeof(PairWiimotes) == 0xbf0);

class ConfirmPads : public Page {
public:
    static const PageId id = PAGE_CONFIRM_PAD; //ID 0x64
    ConfirmPads(); //80604cd8
    ~ConfirmPads() override; //80604ea0 vtable 808ba6b8
    PageId getNextPage() const override; //0x10 806055cc
    void onInit() override; //0x28 80604f50
    void onActivate() override; //0x30 80605198
    void onDeactivate() override; //0x34 806051e4
    NW4R_UT_RTTI_DECL(ConfirmPads);

    void onOkButtonClick(PushButton& button, u32 hudSlotId);     //80605204
    void onChangeButtonClick(PushButton& button, u32 hudSlotId); //80605260
    void onBackButtonClick(CtrlMenuBackButton& backButton, u32 hudSlotId); //80605340
    void onButtonSelect(PushButton& button, u32 hudSlotId);      //80605470
    void onBackPress(u32 hudSlotId); //806054c4

    PtmfHolder_2A<ConfirmPads, void, PushButton&, u32> mOnOkButtonClickHandler; //0x44 80605204
    PtmfHolder_2A<ConfirmPads, void, PushButton&, u32> mOnChangeButtonClickHandler; //0x58 80605260
    PtmfHolder_2A<ConfirmPads, void, CtrlMenuBackButton&, u32> mOnBackButtonClickHandler; //0x6c 80605340
    PtmfHolder_2A<ConfirmPads, void, PushButton&, u32> mOnButtonSelectHandler; //0x80 80605470
    PtmfHolder_1A<ConfirmPads, void, u32> mOnBackPressHandler; //0x94 806054c4
    ControlsManipulatorManager mManipulatorManager; //0xa8
    CtrlMenuPageTitleText mTitleText; //0x2cc
    PushButton mOkButton; //0x440
    PushButton mChangeButton; //0x694
    CtrlMenuBackButton mBackButton; //0x8e8
    CtrlMenuInstructionText mBottomText; //0xb4c
    PageId mNextPage; //0xcc0
};
static_assert(sizeof(ConfirmPads) == 0xcc4);

}//namespace Pages

} // namespace UI
