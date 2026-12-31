#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/MultiKartSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/ctrl/Menu/CtrlMenuMachineGraph.hpp>
#include <ui/ctrl/Menu/CtrlMenuMultiKartBox.hpp>
#include <ui/ctrl/ModelControl.hpp>
#include <ui/ctrl/CountDown.hpp>
#include <ui/ctrl/UpDown.hpp>

namespace UI {

//_sinit_ at 8084a9a0
namespace Pages {
class MultiKartSelect : public Menu { //ID 0x81
public:
    static const PageId id = PAGE_MULTIPLAYER_KART_SELECT;
    MultiKartSelect()
        : Menu(0, 0, 3403, 2), mControlCount(0),
          mOnButtonClickHandler(this, &MultiKartSelect::onButtonClick),
          mOnButtonSelectHandler(this, &MultiKartSelect::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &MultiKartSelect::onButtonDeselect),
          mOnBackPressHandler(this, &MultiKartSelect::onBackPress),
          mOnStartPressHandler(this, &MultiKartSelect::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //8062b4f4
    ~MultiKartSelect() override; //8084a824 vtable 808d9b08
    void onInit() override; //0x28 808496a4
    void onActivate() override; //0x30 80849c24
    void beforeEntranceAnimations() override; //0x38 8084a668
    void beforeExitAnimations() override; //0x40 8084a710
    void afterControlUpdate() override; //0x4c 80849d80
    NW4R_UT_RTTI_DECL(MultiKartSelect);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; //0x64 80849f60
    int getActivePlayerBitfield() const override; //0x68 8084a7c0
    int getPlayerBitfield() const override; //0x6C 8084a7b8
    ManipulatorManager& getManipulatorManager() override; //0x70 80849e64
    UIControl* createExternalControl(u32 externControlId) override; //0x84 80849940
    UIControl* createControl(u32 controlId) override; //0x88 80849948
    void setButtonHandlers(PushButton& button) override; //0x8c 8084a7c8

    void onButtonClick(PushButton& button, u32 hudSlotId); //80849e6c
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //80849f64
    void onBackPress(u32 hudSlotId); //80849f68

    void onUpDownChange(UpDownControl& control, u32 hudSlotId, u32 optionId); //8084a2a4
    void onUpDownClick(UpDownControl& control, u32 hudSlotId); //8084a100
    void onTextChange(TextUpDownValueControl::TextControl& control, u32 optionId); //8084a2a8

    u32 fillPossibleKarts(u8 hudSlotId); //8084a3f8 returns number of possible karts

    static Page* getPageById(PageId id = PAGE_MULTIPLAYER_KART_SELECT); //80849594

    //onButtonClick    vtable = 0x808bd06c function = 80849e6c
    //onButtonSelect   vtable = 0x808bd06c offset   = 0x64 call is virtual
    //onButtonDeselect vtable = 0x808bd06c function = 80849f64
    //onBackPress      vtable = 0x808bd060 function = 80849f68
    //onStartPress     vtable = 0x808bd060 offset   = 0x7c call is virtual
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<MultiKartSelect, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<MultiKartSelect, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<MultiKartSelect, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<MultiKartSelect, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<MultiKartSelect, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0

    CountDown* mTimer; //0x6c4

    CharacterId mSelCharacters[4]; //0x6c8
    KartId mPossibleKartIds[12][4]; //0x6d8 first idx is option Id of textcontrol, 2nd is hudSlotId
    u8 unk_0x798[0x7c0 - 0x798];
    MultiKartBox mBoundingBoxes[4]; //0x7c0
    UpDownControl mArrows[4]; //0xd90
    TextUpDownValueControl mText[6]; //0x24b0
    PtmfHolderBase_3A<void, UpDownControl&, u32, u32>* mUpDownChangeHandler; //0x3f68 8084a2a4
    PtmfHolderBase_2A<void, UpDownControl&, u32>* mUpDownClickHandler; //0x3f6c 8084a100
    PtmfHolderBase_2A<void, TextUpDownValueControl::TextControl&, u32>* mOnTextChangeHandler; //0x3f70 8084a2a8
    VehicleModelControl* mVehicleModels; //0x3f74 size local player count
    CtrlMenuMachineGraph mMachineGraphs[2]; //0x3f78
};
static_assert(sizeof(MultiKartSelect) == 0x4280);
}//namespace Pages

} // namespace UI
