#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/YesNo.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>

namespace UI {

//_sinit_ at 806531dc
namespace Pages {
class YesNo : public Page {
public:
    static const PageId id = PAGE_YESNO_FULL; //ID 0x53
    YesNo(); //80652300 inlined
    ~YesNo() override; //806523a4 vtable 808c08e8
    void onInit() override; //0x28 80652430
    void onActivate() override; //0x30 806524c4
    void afterControlUpdate() override; //0x4c 80652564
    NW4R_UT_RTTI_DECL(YesNo);
    virtual void reset(); //0x64 806525a0

    void setMessageBoxMsg(u32 bmgId, Text::Info* text); //806525fc
    void prepareButton(u32 buttonId, u32 bmgId, Text::Info* text, u32 endAnimDir,
        PtmfHolderBase_2A<void, s32, PushButton&>* onClickHandler); //80652604
    void onButtonClick(PushButton& button, u32 hudSlotId); //80652678
    void selectInitialButton(); //80652700

    static void triggerPtmf(PtmfHolderBase_2A<void, PushButton&, u32>& handler, PushButton& button, u32 hudSlotId); //806531ac

    PtmfHolderBase_2A<void, s32, PushButton&>* mOnButtonClickObj[2]; //0x44 called by OnButtonClick, 1st arg is buttonId
    ControlsManipulatorManager mControlsManipulatorManager; //0x4c
    u32 mClickedButtonId; //0x270
    u32 mEndAnimDir[2]; //0x274 animDir this page should end when a given button is clicked
    u32 mInitialButtonIdx; //0x27c
    PtmfHolder_2A<YesNo, void, PushButton&, u32> mOnClickHandler; //80652678
    PushButton mButtons[2]; //0x294
    MessageWindowControl mVoteForNextCourse; //0x73c
    u32 mLocalPlayerBitfield; //0x8b0
    bool mIsClosing; //0x8b4 set by other pages to close this one without a press
    u8 padding[3];
}; //total size 0x8b8
static_assert(sizeof(YesNo) == 0x8b8);

class YesNoPopUp : public YesNo { //ID 0x4e for example Choose/Random online cup select
public:
    class Container : public LayoutUIControl {
    public:
        Container(); //80652be0
        ~Container() override; //80652c1c
        void setPositionAnim(Element& positionAndScale, f32 curFrame) override; //0x20 80652d44
        NW4R_UT_RTTI_DECL(Container);
        const char* getTypeName() const override; //0x2c 80652bd0
        void load(const char* folderName, const char* ctrName, const char* variant); //80652c74
    };
    YesNoPopUp(); //80652774
    ~YesNoPopUp() override; //8065284c vtable 808c0840
    void onInit() override; //0x28 806528fc
    void beforeEntranceAnimations() override; //0x38 80652b48
    void afterExitAnimations() override; //0x44 80652b8c
    NW4R_UT_RTTI_DECL(YesNoPopUp);
    void reset() override; //80652ce8
    BlackBackControlForMessage mBlackMsgBoxBg; //0x8b8
    Container mContainer; //0xa2c
}; //total size 0xba0
static_assert(sizeof(YesNoPopUp) == 0xba0);

class YesNoFull : public YesNo { //ID 0x53 not displayed on top of another page, takes the whole space
public:
    YesNoFull(); //80652d7c
    ~YesNoFull() override; //80652e4c vtable 808c07d8
    void onInit() override; //80652ef0
    void beforeEntranceAnimations() override; //0x38 80653144
    void afterExitAnimations() override; //0x44 80653160
    NW4R_UT_RTTI_DECL(YesNoFull);
    void reset() override; //806530d0
    void setTitleMsg(u32 bmgId, Text::Info* textInfo = nullptr); //8065313c
    CtrlMenuPageTitleText mTitleText; //0x8b8
};
static_assert(sizeof(YesNoFull) == 0xa2c);

}//namespace Pages

} // namespace UI
