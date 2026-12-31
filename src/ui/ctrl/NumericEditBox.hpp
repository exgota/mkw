#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/NumericEditBox.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/Manipulator.hpp>

namespace UI {

// The box that a friend code is typed into.
class NumericEditBox : public LayoutUIControl {
public:
    class EditLetter;

    NumericEditBox(); //805c98a0
    ~NumericEditBox() override; //805c99f8 vtable 808b82b8
    void init() override; //0xc 805ca438
    void update() override; //0x10 805ca53c
    NW4R_UT_RTTI_DECL(NumericEditBox);
    const char* getTypeName() const override; //0x2c 805c9894
    virtual void onLoad(); //0x3c 805c9ebc

    void load(s32 digitCount, const char* folderName, const char* boxCtrName, const char* variant, const char* digitCtrName,
        const char* digitVariant, u32 localPlayerBitfield, bool r5, bool inaccessible); //805c9a7c r5 == manipulator's init r5
    void selectInitial(u32 hudSlotId); //805c9ec0
    void select(u32 hudSlotId); //805c9f14
    void setPlayerBitfield(u32 bitField); //805c9f28
    void removeAllDigits(); //805c9f34
    bool hasFullDigits(); //805c9fe8
    bool hasNoDigits(); //805ca028
    u64 computeSum(); //805ca068 the digits read as one number
    void addDigit(s32 digit); //805ca0c8 moves the digits after the cursor to the right
    void removeDigit(); //805ca250
    void handleSelect(u32 hudSlotId, u32 childId); //805ca6e8
    void handleDeselect(u32 hudSlotId, u32 childId); //805ca7c0
    void handleClick(u32 hudSlotId, u32 childId); //805ca870
    void handleRightPress(u32 hudSlotId, u32 childId); //805ca94c
    void handleLeftPress(u32 hudSlotId, u32 childId); //805caa24

    PtmfHolder_2A<NumericEditBox, void, u32, u32> mOnSelectHandlerObj; //0x174
    PtmfHolder_2A<NumericEditBox, void, u32, u32> mOnDeselectHandlerObj; //0x188
    PtmfHolder_2A<NumericEditBox, void, u32, u32> mOnClickHandlerObj; //0x19c
    PtmfHolder_2A<NumericEditBox, void, u32, u32> mOnRightPressHandlerObj; //0x1b0
    PtmfHolder_2A<NumericEditBox, void, u32, u32> mOnLeftPressHandlerObj; //0x1c4
    u32 mLocalPlayerBitfield; //0x1d8
    s32 mDigitCount; //0x1dc
    s32 mCursor; //0x1e0 index of the letter that the next digit goes to
    ControlManipulator mManipulator; //0x1e4
    nw4r::lyt::Pane* mFuchiPattern; //0x268
    nw4r::lyt::Pane* mColorBase; //0x26c
    EditLetter* mDigits; //0x270 one more than mDigitCount

    // One digit of the box.
    class EditLetter : public LayoutUIControl {
    public:
        EditLetter(); //805caaf0
        ~EditLetter() override; //805cab2c vtable 808b82f8
        void init() override; //0xc 805cac0c
        void update() override; //0x10 805cac8c
        NW4R_UT_RTTI_DECL(EditLetter);
        const char* getTypeName() const override; //0x2c 805caae0
        void load(const char* folderName, const char* ctrName, const char* variant); //805cab84
        void setDigit(s32 digit); //805cac90
        void removeDigit(); //805cace4
        void toggleCursor(bool isEnabled); //805cacf0
        void animateDigit(); //805cad3c
        void func_805cad74(); //empty and not called

        s32 mCurDigit; //0x174 -1 without a digit
    };
};//Total Size 0x274
static_assert(sizeof(NumericEditBox::EditLetter) == 0x178);
static_assert(sizeof(NumericEditBox) == 0x274);

} // namespace UI
