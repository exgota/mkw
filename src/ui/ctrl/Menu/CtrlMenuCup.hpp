#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/Menu/CtrlMenuCup.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/ctrl/Menu/CtrlMenuMovie.hpp>

namespace UI {

//CtrlMenuCup _sinit_ at 807e63ec 
class CtrlMenuCupSelectCup : public LayoutUIControl {
public:
    CtrlMenuCupSelectCup()
        : mOnCupButtonClickHandler(this, &CtrlMenuCupSelectCup::onCupButtonClick),
          mOnCupButtonSelectHandler(this, &CtrlMenuCupSelectCup::onCupButtonSelect) {}
    ~CtrlMenuCupSelectCup() override {} //80627adc vtable 808d3234
    void initSelf() override; //807e5894 0x18
    NW4R_UT_RTTI_DECL(CtrlMenuCupSelectCup);
    const char* getTypeName() const override; //0x2c 807e566c
    void load(u32 localPlayerBitfield, bool r8); //807e5688 r8 is pushbutton's load r8
    void onCupButtonClick(PushButton& button, u32 hudSlotId); //807e5d68
    void onCupButtonSelect(PushButton& button, u32 hudSlotId); //807e5c58
    static BOOL isCupUnlocked(s32 cupIndex); //807e5dc8 in at least one engine/mirror
    PushButton mCupButtons[8]; //0x174 = 838 for page ends at 1414 = 1ad8 for page
    PtmfHolder_2A<CtrlMenuCupSelectCup, void, PushButton&, u32> mOnCupButtonClickHandler; //807e5d68 //0x1414
    PtmfHolder_2A<CtrlMenuCupSelectCup, void, PushButton&, u32> mOnCupButtonSelectHandler; //807e5c58 //0x1428
    s32 mCurCupID; //0x143c
    CtrlMenuMovieLayout mCtrlMenuMovieLayout; //0x1440 (1b04 for page) ends at 0x15cc (1c90 for page)
}; //total size 0x15cc
static_assert(sizeof(CtrlMenuCupSelectCup) == 0x15cc);

class CtrlMenuCupSelectCourse : public LayoutUIControl {
public:
    //ctor inlined
    ~CtrlMenuCupSelectCourse() override {} //80627b64 vtable 808d31f8
    void initSelf() override; //807e60dc 0x18
    void onUpdate() override; //807e61e0 0x1c
    NW4R_UT_RTTI_DECL(CtrlMenuCupSelectCourse);
    const char* getTypeName() const override; //0x2c 807e5678
    void load(); //807e5ecc
    void updateTrackList(s32 cupIndex); //807e5ff0
    LayoutUIControl mTrackNames[4]; //0x174 to 0x744 (23d4 for page)
}; //total size 0x744
static_assert(sizeof(CtrlMenuCupSelectCourse) == 0x744);

} // namespace UI
