#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/Menu/CtrlMenuCharacterSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/CountDown.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/ctrl/PushButton.hpp>

namespace UI {

//! One of the character buttons.
class ButtonDriver : public PushButton {
public:
    ButtonDriver() {} //807e2808
    ~ButtonDriver() override {} //807e2844 vtable 808d3074
    void initSelf() override; //0x18 807e3e10
    void setPositionAnim(Element& positionAndScale, f32 curFrame) override; //0x20 807e3eac
    NW4R_UT_RTTI_DECL(ButtonDriver);
    const char* getTypeName() const override; //0x2c 807e3e00

    //! The alpha isn't used.
    void setButtonColours(s32 hudSlotId, u8 alpha); //807e4130
    void resetButtonColours(s32 hudSlotId); //807e3efc
    bool mIsMii; //0x254
    f32 mOffset; //0x258 how far the button is moved to the left
    nw4r::lyt::Pane* mBlackBase; //0x25c
}; //total size 0x260

//_sinit_ at 807e43ec
class CtrlMenuCharacterSelect : public LayoutUIControl {
public:
    CtrlMenuCharacterSelect()
        : mOnButtonClick(this, &CtrlMenuCharacterSelect::onButtonClick),
          mOnButtonSelect(this, &CtrlMenuCharacterSelect::onButtonSelect),
          mOnButtonDeselect(this, &CtrlMenuCharacterSelect::onButtonDeselect),
          mOnMiiButtonPress(this, &CtrlMenuCharacterSelect::onMiiButtonClick),
          mOnMiiButtonSelect(this, &CtrlMenuCharacterSelect::onMiiButtonSelect),
          mOnMiiButtonDeselect(this, &CtrlMenuCharacterSelect::onMiiButtonDeselect) {}
    ~CtrlMenuCharacterSelect() override {} //80627008 vtable 808d3038
    void initSelf() override; //0x18 807e2d18
    void onUpdate() override; //0x1c 807e30ac
    NW4R_UT_RTTI_DECL(CtrlMenuCharacterSelect);
    const char* getTypeName() const override; //0x2c 807e259c
    ButtonDriver* getButtonDriver(s32 characterId); //807e35b0
    void getUnlockedStatus(); //807e289c inlined, fills the bool array
    void onButtonClick(PushButton& button, s32 hudSlotId); //807e35fc
    void onButtonSelect(PushButton& button, s32 hudSlotId); //807e36f4
    void onButtonDeselect(PushButton& button, s32 hudSlotId); //807e37d4
    void onMiiButtonClick(PushButton& button, s32 hudSlotId); //807e3880
    void onMiiButtonSelect(PushButton& button, s32 hudSlotId); //807e39cc
    void onMiiButtonDeselect(PushButton& button, s32 hudSlotId); //807e3aac
    void load(s32 playerCount); //807e25a8
    void loadButton(s32 idx, bool isMii); //807e2928
    s32 getUnlockedCharacterCountByWeight(s32 weight); //807e3bec
    s32 getCorrectButtonDriverId(s32 category, s32 idx); //807e3cac based on unlocked chars category == weight if all unlocked
    void onMultiplayerMiiSelected(s32 hudSlotId, Mii* mii); //807e3b58 sets the OK material and calls the page's on buttonDriverClick
    s32 mSelectedCharacters[4]; //0x174 per player
    CountDown* mTimer; //0x184 807e25d4
    s32 mPlayerCount; //0x188
    bool mIsUnlocked[3][8]; //0x18c per weight class, result of 8081d020
    bool mIsMiiUnlocked[2]; //0x1a4 per outfit
    s32 mCategoryCount; //0x1a8 characters of a weight class in a row, up to 4
    s32 mUnlockedCharactersCount; //0x1ac,  0x1a if all unlocked
    ButtonDriver* mDriverButtonsArray; //0x1b0
    ButtonDriver* mLastSelectedMii; //0x1b4
    PtmfHolder_2A<CtrlMenuCharacterSelect, void, PushButton&, s32> mOnButtonClick;    //0x1b8 vtable = 0x808bd2c4 function = 807e35fc 
    PtmfHolder_2A<CtrlMenuCharacterSelect, void, PushButton&, s32> mOnButtonSelect;   //0x1CC vtable = 0x808bd2c4 function = 807e36f4 
    PtmfHolder_2A<CtrlMenuCharacterSelect, void, PushButton&, s32> mOnButtonDeselect; //0x1E0 vtable = 0x808bd2c4 function = 807e37d4 
    PtmfHolder_2A<CtrlMenuCharacterSelect, void, PushButton&, s32> mOnMiiButtonPress; //0x1F4 vtable = 0x808bd2c4 function = 807e3880   
    PtmfHolder_2A<CtrlMenuCharacterSelect, void, PushButton&, s32> mOnMiiButtonSelect;  //0x208 vtable = 0x808bd2c4 function = 807e39cc 
    PtmfHolder_2A<CtrlMenuCharacterSelect, void, PushButton&, s32> mOnMiiButtonDeselect; //0x21c vtable = 0x808bd2c4 function = 807e3aac
}; //total size 0x230
static_assert(sizeof(ButtonDriver) == 0x260);
static_assert(sizeof(CtrlMenuCharacterSelect) == 0x230);

} // namespace UI
