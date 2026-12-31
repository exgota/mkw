#pragma once

// Class names and layouts informed by mkw-sp (MIT, Copyright 2021-2023 Pablo
// Stebler).

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/UpDown.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/ctrl/Manipulator.hpp>

namespace UI {

//_sinit_ at 80642a20
class UpDownDisplayedText {
public:
    UpDownDisplayedText() {}; //inlined? //808bf3d8 vtable
    virtual LayoutUIControl* getTextControl() const = 0; //0x8 
    virtual void initText(bool state) = 0; //0xc 
    virtual void onSelect(bool state, u32 hudSlotId) = 0; //0x10 
    virtual void setMessage(u32 optionId) = 0; //0x14 
    virtual void setMessageAnimated(u32 optionId) = 0; //0x18 
    virtual void onClick() = 0; //0x1c 
    virtual bool isOKStop(u32 hudSlotId) = 0; //0x20
    virtual f32 get3rdAnimStartFrame() const = 0; //0x24 
    virtual void setBorderColours(GXColorS10* primary, GXColorS10* secondary) = 0; //0x28 
    virtual void setColor_BaseColours(GXColorS10* colour) = 0; //0x2c 
}; //total size 0x4
static_assert(sizeof(UpDownDisplayedText) == 0x4);

class TextUpDownValueControl : public LayoutUIControl, public UpDownDisplayedText {
public:
    class TextControl : public LayoutUIControl {
public:
    private:
        TextControl(); // 806410e0
        ~TextControl() override; //8064111c vtable 808bf430
        void initSelf() override; //0x18 806411e8
        NW4R_UT_RTTI_DECL(TextControl);
        const char* getTypeName() const override; //0x2c 806410d0
        void load(const char* folderName, const char* ctrName, const char* variant); //80641174 inlined
        void toggleSelect(bool state); //806412f8
    }; //total size 0x174

    TextUpDownValueControl(); //806405d0
    //LayoutUIControl vtable 808bf39c
    ~TextUpDownValueControl() override; //8064063C
    void init() override; //0xc 806407dc
    void update() override; //0x10 806408fc
    NW4R_UT_RTTI_DECL(TextUpDownValueControl);
    const char* getTypeName() const override; //0x2c 806405c0
    //UpDownDisplayText vtable 808bf3d8 at 0x174
    LayoutUIControl* getTextControl() const override; //0x8 thunk 80642a98 func 80642988 just a blr
    void initText(bool state) override; //0xc thunk 80642a90 func 80640aa0 bool is true if UpDownControl's parent manipulator manager has a manipulator that matches its own
    void onSelect(bool state, u32 hudSlotId) override; //0x10 thunk 80642a88 func 80640b68
    void setMessage(u32 optionId) override; //0x14 thunk 80642a80 func 80640cdc
    void setMessageAnimated(u32 optionId) override; //0x18 thunk 80642a78 func 80640d0c
    void onClick() override; //0x1c thunk 80642a70 func 80640dfc
    bool isOKStop(u32 hudSlotId) override; //0x20 thunk 80642a68 func 80640e68 checks if animation is not OK to prevent double clicking the arrow
    f32 get3rdAnimStartFrame() const override; //0x24 thunk 80642a60 func 80640f00unsure and it's never called
    void setBorderColours(GXColorS10* primary, GXColorS10* secondary) override; //0x28 thunk 80642a58 func 80640f74 by editing fuchi_pattern mat
    void setColor_BaseColours(GXColorS10* colour) override; //0x2c thunk 80642a50 func 80641028 color_base seems to always be null so doesn't do anything

    void setOnTextChangeHandler(const PtmfHolderBase_2A<void, TextControl&, u32>& handler); //806407d4
    void load(const char* folderName, const char* ctrName, const char* variant,
        const char* textControlCtrName, const char* textControlVariant); //806406b0

    const PtmfHolderBase_2A<void, TextControl&, u32>& mOnTextChangeHandler; //0x178 when you scroll, r5 has button ID
    TextControl mTextControl[2]; //array 0x17C
    TextControl* mActiveTextValueControl; // 0x464
    TextControl* mOtherTextValueControl; // 0x468 they invert everytime the button is moved, might mean each textControl only holds half?
    nw4r::lyt::Pane* mFuchiPattern;
    nw4r::lyt::Pane* mColorBase; //0x470
}; //total size 0x474
static_assert(sizeof(TextUpDownValueControl) == 0x474);
static_assert(sizeof(TextUpDownValueControl::TextControl) == 0x174);

//if you click/select etc... on one of the arrows with the pointer, curChildId is not -1 and the Handle function also triggers
//for example HandleClick triggers the onChangePtmf if the arrow was clicked, but just clicking on the number doesn't
class UpDownControl : public LayoutUIControl {
public:
    class UpDownButton : public LayoutUIControl {
public:
    private:
        UpDownButton(); //8063fdc0
        ~UpDownButton() override; //8063fdfc vtable 808bf4b0
        void init() override; //0xc 8063ff18
        void update() override; //0x10 8063ffb0
        NW4R_UT_RTTI_DECL(UpDownButton);
        const char* getTypeName() const override; //0x2c 8063fdb0
        void load(const char* folderName, const char* ctrName, const char* variant, ControlBoundingBox* boudingBox); //8063fe54 inlined
        void setIsVisibleOnIdle(bool isVisible); //806405b0
        void toggleSelect(bool state, u32 hudSlotId); //8063f8e0 bool 1 = select, 0 = deselect
        void handleClick(); //80640360 inlined just plays some animations

        bool mIsVisibleOnIdle;
        UpDownControl* getParentControl() const; //8064009c
        u8 padding[3];
        nw4r::lyt::Pane* mFuchiPattern;
        nw4r::lyt::Pane* mColorBase; //can't find it it seems
        nw4r::lyt::Pane* mColorYajirushi; //can't find it either //0x180
        ControlBoundingBox* mBoudingBox; //0x184
    };//total size 0x188

    UpDownControl(); //8063e960
    ~UpDownControl() override; //8063eb5c vtable 808bf46c
    void init() override; //0xc 8063f16c
    void update() override; //0x10 8063f2a8
    NW4R_UT_RTTI_DECL(UpDownControl);
    const char* getTypeName() const override; //0x2c 8063e954
    virtual void onDeactivateingEnd(); //0x3c 8063f01c called at the end of load
    virtual void func_0x40(); //806429a4

    void setOnChangeHandler(const PtmfHolderBase_3A<void, UpDownControl&, u32, u32>& handler); //8063f020
    void setOnClickHandler(const PtmfHolderBase_2A<void, UpDownControl&, u32>& handler); //8063f028
    void setOnSelectHandler(const PtmfHolderBase_2A<void, UpDownControl&, u32>& handler); //8063f030
    void setOnDeselectHandler(const PtmfHolderBase_2A<void, UpDownControl&, u32>& handler); //8063f038

    void load(u32 optionCount, u32 initialOptionId, const char* folderName, const char* ctrName, const char* variant,
        const char* buttonRCtrName, const char* buttonRvariant, char* buttonLCtrName, const char* buttonLvariant,
        UpDownDisplayedText* text, u32 localPlayerBitfield, u8 unk_13, bool isNotSelectable, bool isLooped, bool onClickSendsToNextControl); //8063ebdc
    void handleSelect(u32 hudSlotId, u32 curChildId); //8063f694
    void handleDeselect(u32 hudSlotId, u32 curChildId); //8063f7c4
    void handleClick(u32 hudSlotId, u32 curChildId); //8063f8f8
    void handleRightPress(u32 hudSlotId, u32 curChildId); //8063fb64
    void handleLeftPress(u32 hudSlotId, u32 curChildId); //8063fc90
    void handleButtonSelect(u32 hudSlotId, u32 curChildId); //8063f8c8 only possible with the pointer
    void handleButtonDeselect(u32 hudSlotId, u32 curChildId); //8063f8e0 same
    void selectInitial(u32 optionsCount, u32 initialButton); //8063f0c0
    void selectInitial(u32 initialButton); //8063f0e0
    void setPlayerBitfield(u32 playerBitfield); //8063f160
    PtmfHolder_2A<LayoutUIControl, void, u32, u32> mOnSelectHandlerObj; //0x174 vtable 808bf4ec 8063f694
    PtmfHolder_2A<LayoutUIControl, void, u32, u32> mOnDeselectHandlerObj; //0x188 vtable 808bf4ec 8063f7c4
    PtmfHolder_2A<LayoutUIControl, void, u32, u32> mOnButtonSelectHandlerObj; //0x19C vtable 808bf4ec 8063f8c8
    PtmfHolder_2A<LayoutUIControl, void, u32, u32> mOnButtonDeselectHandlerObj; //0x1B0 vtable 808bf4ec 8063f8e0
    PtmfHolder_2A<LayoutUIControl, void, u32, u32> mOnClickHandlerObj; //0x1C4 vtable 808bf4ec 8063f8f8
    PtmfHolder_2A<LayoutUIControl, void, u32, u32> mOnRightPressHandler; //0x1D8 vtable 808bf4ec 8063fb64
    PtmfHolder_2A<LayoutUIControl, void, u32, u32> mOnLeftPressHandler; //0x1EC vtable 808bf4ec 8063fc90
    u32 mLocalPlayerBitfield; //0x200
    u32 mCurSelectedOption; //0x204
    u32 mOptionsCount; //0x208
    u32 mId; //if there are multiple UpDownControl
    u8 unk_0x210[4];
    UpDownDisplayedText* mText; //0x214
    ControlManipulator mManipulator; //0x218
    const PtmfHolderBase_3A<void, UpDownControl&, u32, u32>& mOnChangeHandler; //0x29c hud slot Id, cur selected option
    const PtmfHolderBase_2A<void, UpDownControl&, u32>& mOnClickHandler; //0x2a0
    const PtmfHolderBase_2A<void, UpDownControl&, u32>& mOnSelectHandler; //0x2a4
    const PtmfHolderBase_2A<void, UpDownControl&, u32>& mOnDeselectHandler; //0x2a8
    nw4r::lyt::Pane* mFuchiPattern; //0x2ac
    nw4r::lyt::Pane* mColorBase; //0x2b0
    UpDownButton mArrowButtons[2];
    u32 mSoundID; //init at 0x13, sound to play when the arrows are pressed
};  //0x5C8
static_assert(sizeof(UpDownControl) == 0x5C8);
static_assert(sizeof(UpDownControl::UpDownButton) == 0x188);

} // namespace UI
