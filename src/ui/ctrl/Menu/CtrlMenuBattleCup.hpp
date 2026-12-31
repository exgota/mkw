#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/Menu/CtrlMenuBattleCup.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/ctrl/Menu/CtrlMenuMovie.hpp>

namespace UI {

//_sinit at 807e1260
class CtrlMenuBattleCupSelectCup : public LayoutUIControl {
public:
    CtrlMenuBattleCupSelectCup()
        : mOnCupButtonClickHandler(this, &CtrlMenuBattleCupSelectCup::onCupButtonClick),
          mOnCupButtonSelectHandler(this, &CtrlMenuBattleCupSelectCup::onCupButtonSelect) {}
    ~CtrlMenuBattleCupSelectCup() override {} //80629858 vtable 808d2ec4
    void initSelf() override;  //807e0b50 0x18
    NW4R_UT_RTTI_DECL(CtrlMenuBattleCupSelectCup);
    const char* getTypeName() const override; //0x2c 807e093c
    void load(u32 localPlayerBitfield, bool r8); //807e0958 r8 is pushbutton's load r8
    void onCupButtonClick(PushButton& button, u32 hudSlotId); //807e0d60
    void onCupButtonSelect(PushButton& button, u32 hudSlotId); //807e0c90
    PushButton mCupButtons[2]; //0x174
    PtmfHolder_2A<CtrlMenuBattleCupSelectCup, void, PushButton&, u32> mOnCupButtonClickHandler; //0x61c 807e0d60
    PtmfHolder_2A<CtrlMenuBattleCupSelectCup, void, PushButton&, u32> mOnCupButtonSelectHandler; //0x630 807e0c90
    s32 mCurCupID; //0x644
    CtrlMenuMovieLayout mCtrlMenuMovieLayout; //0x648
}; //total size 0x7d4
static_assert(sizeof(CtrlMenuBattleCupSelectCup) == 0x7d4);

class CtrlMenuBattleCupSelectStage : public LayoutUIControl {
public:
    //no ctor
    ~CtrlMenuBattleCupSelectStage() override {} //806298e0 vtable 808d2e88
    void initSelf() override; //807e0fd0 0x18
    void onUpdate() override; //807e10d4 0x1c
    NW4R_UT_RTTI_DECL(CtrlMenuBattleCupSelectStage);
    const char* getTypeName() const override; //0x2c 807e0948
    void load(); //807e0dc0
    void updateStageList(s32 cupIndex); //807e0ee4
    LayoutUIControl mStageNames[5]; //0x174 to 8b8
}; //total size 0x8b8
static_assert(sizeof(CtrlMenuBattleCupSelectStage) == 0x8b8);

} // namespace UI
