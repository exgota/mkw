#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/RadioButton.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/ctrl/Manipulator.hpp>

namespace UI {

//_sinit_ at 80607130
class RadioButtonControl : public LayoutUIControl {
public:
    class OptionButton : public LayoutUIControl {
public:
    private:
        OptionButton(); //80606858
        ~OptionButton() override; //80606894 vtable 808baa24
        void init() override; //80606994
        void update() override; //0x10 80606a14
        NW4R_UT_RTTI_DECL(OptionButton);
        const char* getTypeName() const override; //0x2c 80606848
        void load(const char* folderName, const char* ctrName, const char* variant); //806068ec inlined
        void toggleSelect(bool State); //80606e24
        void toggleChose(bool State); //80606c48 called by Radio HandleClick, enables or disables the red fuchi
        RadioButtonControl getParentControl() const; //80606ad0
        void setBorderColours(GXColorS10* primary, GXColorS10* secondary); //inlined 80606f88
        void setColor_BaseColours(GXColorS10* colour); //8060703c

        nw4r::lyt::Pane* mFuchiPattern;
        nw4r::lyt::Pane* mColorBase;
    };//total size 0x17c
    RadioButtonControl(); //80605724
    ~RadioButtonControl() override; //806058c8 vtable 808ba9e0
    void init() override; //0xc 80605f24
    void update() override; //0x10 80606100
    NW4R_UT_RTTI_DECL(RadioButtonControl);
    const char* getTypeName() const override; //0x2c 80605718
    virtual void onDeactivateingEnd(); //0x3c 80605d50
    virtual void func_0x40(); //0x40 806070e4

    void load(u32 buttonsCount, u32 initialButtonId, const char* folderName, const char* ctrName, const char* variant,
        const char* optionCtrName, const char** optionVariants, u32 localPlayerBitfield, u8 arg10, u8 arg11); //8060594c
    void selectInitialButton(u8 hudSlotId); //80605d74
    void handleSelect(u32 hudSlotId, u32 curChildId); //806062d8
    void handleDeselect(u32 hudSlotId, u32 curChildId); //80606434
    void handleButtonSelect(u32 hudSlotId, u32 curChildId); //80606568 only possible with the pointer
    void handleClick(u32 hudSlotId, u32 curChildId); //80606620
    void handleRightPress(u32 hudSlotId, u32 curChildId); //806066d4
    void handleLeftPress(u32 hudSlotId, u32 curChildId); //80606790
    void setOnClickHandler(const PtmfHolderBase_3A<void, RadioButtonControl&, u32, u32>& handler); //80605d54
    void setOnSelectHandler(const PtmfHolderBase_3A<void, RadioButtonControl&, u32, u32>& handler);//80605d5c
    void setOnDeselectHandler(const PtmfHolderBase_3A<void, RadioButtonControl&, u32, u32>& handler);  //80605d64
    void setOnChangeHandler(const PtmfHolderBase_3A<void, RadioButtonControl&, u32, u32>& handler); //80605d6c
    static void trigger2APtmf(const PtmfHolderBase_3A<void, RadioButtonControl&, u32, u32>& handler, u32 hudSlotId, u32 curChildId); //80607130
    PtmfHolder_2A<LayoutUIControl, void, u32, u32> mOnSelectHandlerObj; //0x174 vtable 808baa60 806062d8
    PtmfHolder_2A<LayoutUIControl, void, u32, u32> mOnDeselectHandlerObj; //0x188 vtable 808baa60 80606434
    PtmfHolder_2A<LayoutUIControl, void, u32, u32> mOnButtonSelectObj; //0x19C vtable 808baa60 80606568 only possible with the pointer
    PtmfHolder_2A<LayoutUIControl, void, u32, u32> mOnClickHandlerObj; //0x1B0 vtable 808baa60 80606620
    PtmfHolder_2A<LayoutUIControl, void, u32, u32> mOnRightPressHandlerObj; //0x1C4 vtable 808baa60 806066d4
    PtmfHolder_2A<LayoutUIControl, void, u32, u32> mOnLeftPressHandlerObj; //0x1D8 vtable 808baa60 80606790
    u32 mLocalPlayerBitfield; //0x1EC
    const PtmfHolderBase_3A<void, RadioButtonControl&, u32, u32>* mOnClickHandler; //0x1F0
    const PtmfHolderBase_3A<void, RadioButtonControl&, u32, u32>* mOnSelectHandler; //0x14
    const PtmfHolderBase_3A<void, RadioButtonControl&, u32, u32>* mOnDeselectHandler; //0x1f8
    const PtmfHolderBase_3A<void, RadioButtonControl&, u32, u32>* mOnChangeHandler; //0x1fc called by both handle select and deselect
    u32 mButtonsCount; //0x200
    u32 mChosenButtonId; //init at -1
    u32 mSelectedButtonId;
    u32 mId; //if there are multiple radiobuttonctrol
    ControlManipulator mManipulator; //0x210
    RadioButtonControl::OptionButton* mOptionButtonsArray; //0x294
}; //total size 0x298
static_assert(sizeof(RadioButtonControl) == 0x298);
static_assert(sizeof(RadioButtonControl::OptionButton) == 0x17c);

} // namespace UI
