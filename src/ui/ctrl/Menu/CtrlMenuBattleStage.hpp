#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/Menu/CtrlMenuBattleStage.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/ctrl/Menu/CtrlMenuMovie.hpp>

namespace UI {

//_sinit_ at 807e2540
class CtrlMenuBattleStageSelectCupSub : public LayoutUIControl {
public:
    CtrlMenuBattleStageSelectCupSub() {} //80629ce8
    ~CtrlMenuBattleStageSelectCupSub() override {} //80629d24 vtable 808d2ff8
    void initSelf() override; //807e15cc
    void onUpdate() override; //807e1668
    NW4R_UT_RTTI_DECL(CtrlMenuBattleStageSelectCupSub);
    const char* getTypeName() const override; //807e127c
    virtual void setRelativePosition(const Element& parentPosition); //807e1548
    f32 mSelectFrame; //0x174 how far the icon has moved to its place, 0 to 300
    nw4r::lyt::Pane* mRootNull; //0x178
    EGG::Vector3f mRelativePosition; //0x17C relative to parent
    bool mSelected; //0x188
    bool mIsLeaving; //0x189 the icon moves back
}; //total size 0x18c
static_assert(sizeof(CtrlMenuBattleStageSelectCupSub) == 0x18c);

class CtrlMenuBattleStageSelectCup : public LayoutUIControl {
public:
    //ctor inlined
    ~CtrlMenuBattleStageSelectCup() override {} //80629d7c vtable 808d2fb8
    void initSelf() override; //807e1444 0x18
    NW4R_UT_RTTI_DECL(CtrlMenuBattleStageSelectCup);
    const char* getTypeName() const override; //0x2c 807e1288
    void load(); //807e12b8
    CtrlMenuBattleStageSelectCupSub mCupIcons[2]; //0x174 cup icons after clicking the cup (above the 5 stages)
};  //total 0x48c
static_assert(sizeof(CtrlMenuBattleStageSelectCup) == 0x48c);

class StageButton : public CtrlMenuMovieButton {
public:
    StageButton() {} //80629df0
    ~StageButton() override {} //80629e50 vtable 808d2f40 CtrlMenuMovieHandler
    NW4R_UT_RTTI_DECL(StageButton);
    const char* getTypeName() const override; //0x2c thunk 807e258c function 807e12a8

}; //total size 0x26C
static_assert(sizeof(StageButton) == 0x26c);

class CtrlMenuBattleStageSelectStage : public LayoutUIControl { //layoutUIControl are Stagebutton in the ptmfholder
public:
    CtrlMenuBattleStageSelectStage()
        : mOnStageButtonClickHandler(this, &CtrlMenuBattleStageSelectStage::onStageButtonClick),
          mOnStageButtonSelectHandler(this, &CtrlMenuBattleStageSelectStage::onStageButtonSelect) {}
    ~CtrlMenuBattleStageSelectStage() override {} //80629eb0 vtable 808d2f00
    void initSelf() override; //807e1ed0 0x18
    NW4R_UT_RTTI_DECL(CtrlMenuBattleStageSelectStage);
    const char* getTypeName() const override; //0x2c 807e1298
    void onStageButtonClick(PushButton& stageButton, u32 hudSlotId); //807e22b4
    void onStageButtonSelect(PushButton& stageButton, u32 hudSlotId); //807e230c
    void load(u32 localPlayerBitfield, bool r8); //807e1d80 r8 is the same as pushbutton's r8
    StageButton mStageButtons[5]; //0x174
    LayoutUIControl mControl; //0xd90
    PtmfHolder_2A<CtrlMenuBattleStageSelectStage, void, PushButton&, u32> mOnStageButtonClickHandler;  //0xf04 vtable 808bd078 807e22b4
    PtmfHolder_2A<CtrlMenuBattleStageSelectStage, void, PushButton&, u32> mOnStageButtonSelectHandler; //0xf18 vtable 808bd078 807e230c
}; //total size 0xF2C
static_assert(sizeof(CtrlMenuBattleStageSelectStage) == 0xF2C);

} // namespace UI
