#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/PushButton.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/Manipulator.hpp>

namespace UI {
class PushButton;
} // namespace UI

// The pages that are not converted yet call these functions by their plain names.
extern "C" void PushButton_setFrontHandler(UI::PushButton* button,
    const UI::PtmfHolderBase_2A<void, UI::PushButton&, u32>& handler, bool repeatable);
extern "C" void PushButton_setSelectHandler(UI::PushButton* button,
    const UI::PtmfHolderBase_2A<void, UI::PushButton&, u32>& handler);
extern "C" void PushButton_setDeselectHandler(UI::PushButton* button,
    const UI::PtmfHolderBase_2A<void, UI::PushButton&, u32>& handler);

namespace UI {

//_sinit_ at 805be64c
class PushButton : public LayoutUIControl {
public:
    PushButton(); //805bd3a8
    void init() override; //0xc 805bdbe0
    void update() override; //0x10 805bdd98
    NW4R_UT_RTTI_DECL(PushButton);
    const char* getTypeName() const override; //0x2c 805bd39c
    ~PushButton() override; //805bd4b0 vtable 808B776C
    virtual void onLoad(); //0x3c 805bd710
    virtual void onSelect(u32 hudSlotId); //0x40 805be12c
    virtual void onDeselect(u32 hudSlotId); //0x44 805be354
    virtual void onClick(u32 hudSlotId, u32 r5); //0x48 805be42c
    void selectInitial(u32 hudSlotId); //805bdaf0
    void selectFocus();
    void select(u32 hudSlotId);

    //Adds Loop, Select, SelectIn and Ok groups to the anims array
    void loadWithAnims(const char** newAnims, const char* folderName, const char* ctrName,
        const char* variant, u32 localPlayerBitfield, bool r8); //805bd720
    void load(const char* folderName, const char* ctrName, const char* variant, u32 localPlayerBitfield, bool r8, bool inaccessible); //805bd518
    // The leading :: matters: without it the compiler completes the handler class here, which
    // moves its table in the data section of every page.
    void setOnClickHandler(const PtmfHolderBase_2A<void, PushButton&, u32>& handler, bool repeatable) { //805bdac8
        ::PushButton_setFrontHandler(this, handler, repeatable);
    }
    void setOnSelectHandler(const PtmfHolderBase_2A<void, PushButton&, u32>& handler) { //805bdae0
        ::PushButton_setSelectHandler(this, handler);
    }
    void setOnDeselectHandler(const PtmfHolderBase_2A<void, PushButton&, u32>& handler) { //805bdae8
        ::PushButton_setDeselectHandler(this, handler);
    }

    f32 getAnimationFrameSize() const; //805bdf88
    void handleSelect(u32 hudSlotId, u32 r5); //805bdffc
    void handleDeselect(u32 hudSlotId, u32 r5); //805be130
    void handleClick(u32 hudSlotId, u32 r5); //805be358
    void setPlayerBitfield(u32 bitField); //805bdbd4
    void setClickSoundId(u32 soundId); //805be430
    bool isSelected() const; //805bdf44

    ControlManipulator mManipulator; //0x174
    PtmfHolder_2A<PushButton, void, u32, u32> mOnSelectHandlerObj; //0x1F8
    PtmfHolder_2A<PushButton, void, u32, u32> mOnDeselectHandlerObj; //0x20C
    PtmfHolder_2A<PushButton, void, u32, u32> mOnClickHandlerObj; //0x220
    const PtmfHolderBase_2A<void, PushButton&, u32>* mOnClickHandler; //0x234
    const PtmfHolderBase_2A<void, PushButton&, u32>* mOnSelectHandler; //0x238
    const PtmfHolderBase_2A<void, PushButton&, u32>* mOnDeselectHandler; //0x23C
    s32 mButtonId; //0x240
    u32 mLocalPlayerBitfield; //0x244
    nw4r::lyt::Pane* mFuchiPattern; //0x248
    nw4r::lyt::Pane* mColorBase; //0x24c
    u32 mClickSoundId;
};//Total Size 0x254
static_assert(sizeof(PushButton) == 0x254);

class PushButtonScaleFade : public PushButton {
public:
    PushButtonScaleFade(); //805be448
    ~PushButtonScaleFade() override; //805be55c vtable 808b7720
    void setPositionAnim(Element& positionAndScale, f32 curFrame) override; //0x20 805be5c8
    NW4R_UT_RTTI_DECL(PushButtonScaleFade);
    const char* getTypeName() const override; //0x2c 805be438
};

} // namespace UI
