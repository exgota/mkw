#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/SheetSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/PushButton.hpp>

namespace UI {
class SheetSelectControl;
}

// The pages that are not converted yet call these functions by their plain names.
extern "C" void SheetSelectControl_setRightHandler(UI::SheetSelectControl* control,
    const UI::PtmfHolderBase_2A<void, UI::SheetSelectControl&, u32>& handler);
extern "C" void SheetSelectControl_setLeftHandler(UI::SheetSelectControl* control,
    const UI::PtmfHolderBase_2A<void, UI::SheetSelectControl&, u32>& handler);

namespace UI {

//! Two arrows that turn the pages of a list. An arrow acts as soon as it is selected.
class SheetSelectControl : public UIControl {
public:
    class SheetSelectButton : public LayoutUIControl {
    public:
        enum {
            BUTTON_RIGHT,
            BUTTON_LEFT,
        };

        SheetSelectButton(); //80636470
        ~SheetSelectButton() override; //80636564
        void init() override; //806367f8
        void update() override; //806369e4
        void setPositionAnim(Element& element, f32 frame) override; //80637344
        NW4R_UT_RTTI_DECL(SheetSelectButton);
        const char* getTypeName() const override; //80636460
        void load(s32 buttonId, const char* folderName, const char* ctrName, const char* variant,
            bool r8, bool inaccessible); //806365cc
        void setEnabledHudSlots(u32 localPlayerBitfield); //80636c2c
        //! A button that is not enabled is greyed out and cannot be selected.
        void setEnabled(bool isEnabled); //80636c48
        SheetSelectControl* getSheetSelectControl(); //80636c6c

    private:
        void handleSelect(u32 hudSlotId, u32 childId); //80636d08
        void handleDeselect(u32 hudSlotId, u32 childId); //80636fc4
        void handleClick(u32 hudSlotId, u32 childId); //806371ac
        void press(u32 hudSlotId);

        ControlManipulator mManipulator; //0x174
        PtmfHolder_2A<SheetSelectButton, void, u32, u32> mOnSelectHandlerObj; //0x1f8
        PtmfHolder_2A<SheetSelectButton, void, u32, u32> mOnDeselectHandlerObj; //0x20c
        PtmfHolder_2A<SheetSelectButton, void, u32, u32> mOnClickHandlerObj; //0x220
        s32 mButtonId; //0x234
        u32 mLocalPlayerBitfield; //0x238
        bool mIsEnabled; //0x23c
        nw4r::lyt::Pane* mFuchiPattern; //0x240
        nw4r::lyt::Pane* mColorBase; //0x244
    };
    static_assert(sizeof(SheetSelectButton) == 0x248);

    enum {
        ARROW_ANIMATION_SLIDE = 0, //!< The arrows come in from the sides.
        ARROW_ANIMATION_SCALE = 1, //!< The arrows grow in place.
    };

    SheetSelectControl(); //80635ec4
    ~SheetSelectControl() override; //8063607c
    void init() override; //806362e8
    void update() override; //8063634c
    NW4R_UT_RTTI_DECL(SheetSelectControl);
    const char* getTypeName() const override; //80635eb8
    virtual void onLoad(); //806361e4
    virtual void onRight(u32 hudSlotId); //806363d4
    virtual void onLeft(u32 hudSlotId); //8063645c
    virtual int getArrowAnimationType() const; //80637474

    void load(const char* folderName, const char* rightArrowCtrName, const char* rightArrowVariant,
        const char* leftArrowCtrName, const char* leftArrowVariant, u32 localPlayerBitfield, bool r10,
        bool inaccessible); //80636120
    void setRightArrowHandler(const PtmfHolderBase_2A<void, SheetSelectControl&, u32>& handler) { //806361e8
        ::SheetSelectControl_setRightHandler(this, handler);
    }
    void setLeftArrowHandler(const PtmfHolderBase_2A<void, SheetSelectControl&, u32>& handler) { //806361f0
        ::SheetSelectControl_setLeftHandler(this, handler);
    }
    void setEnabledHudSlots(u32 localPlayerBitfield); //806361f8
    void setArrowsEnabled(bool isLeftEnabled, bool isRightEnabled); //80636264
    void pressRight(u32 hudSlotId); //80636350
    void pressLeft(u32 hudSlotId); //806363d8

    const PtmfHolderBase_2A<void, SheetSelectControl&, u32>* mRightArrowHandler; //0x98
    const PtmfHolderBase_2A<void, SheetSelectControl&, u32>* mLeftArrowHandler; //0x9c
    u32 mLocalPlayerBitfield; //0xa0
    u32 unk_0xA4;
    SheetSelectButton mRightArrow; //0xa8
    SheetSelectButton mLeftArrow; //0x2f0
};
static_assert(sizeof(SheetSelectControl) == 0x538);

class SheetSelectControlScaleFade : public SheetSelectControl {
public:
    SheetSelectControlScaleFade() {}
    NW4R_UT_RTTI_DECL(SheetSelectControlScaleFade);
    ~SheetSelectControlScaleFade() override {} //805dbfdc
    const char* getTypeName() const override; //8063747c
    int getArrowAnimationType() const override; //8063748c
};

} // namespace UI
