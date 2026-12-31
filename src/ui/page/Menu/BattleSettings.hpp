#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/BattleSettings.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/ctrl/UpDown.hpp>
#include <ui/ctrl/RadioButton.hpp>

namespace UI {

//_sinit_ at 8083cb44
namespace Pages {
class BattleSettings : public Menu { //ID 0x77
public:
    static const PageId id = PAGE_BATTLE_SETTINGS;
    BattleSettings()
        : Menu(1, 5, 3400, 2), mControlCount(0),
          mOnButtonClickHandler(this, &BattleSettings::onButtonClick),
          mOnButtonSelectHandler(this, &BattleSettings::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &BattleSettings::onButtonDeselect),
          mOnBackPressHandler(this, &BattleSettings::onBackPress),
          mOnStartPressHandler(this, &BattleSettings::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //80629184
    ~BattleSettings() override; //8083c9b0 808d9188
    void onInit() override; //0x28 8083bc5c
    void onActivate() override; //0x30 8083c3a4
    void afterControlUpdate() override; //0x4c 8083c504
    NW4R_UT_RTTI_DECL(BattleSettings);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; //0x64  8083c50c
    int getActivePlayerBitfield() const override; //0x68 8083c944
    int getPlayerBitfield() const override; //0x6C 8083c93c
    ManipulatorManager& getManipulatorManager() override; //0x70 8083c9a8
    UIControl* createExternalControl(u32 externControlId) override; //0x84 8083bf50
    UIControl* createControl(u32 controlId) override; //0x88 8083bfe0
    void setButtonHandlers(PushButton& button) override; //0x8C 8083c94c

    void onButtonClick(PushButton& button, u32 hudSlotId); //8083c508 refers to back button
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //8083c538
    void onBackPress(u32 hudSlotId); //8083c53c

    void onRadioClick(RadioButtonControl* control, u32 hudSlotId, u32 buttonId); //8083c580
    void onRadioChange(RadioButtonControl* control, u32 hudSlotId, u32 buttonId); //8083c6ec
    void onUpDownChange(UpDownControl* control, u32 hudSlotId, u32 optionId); //8083c848
    void onUpDownClick(UpDownControl* control, u32 hudSlotId); //8083c7cc
    void onUpDownSelect(UpDownControl* control, u32 hudSlotId); //8083c838
    void onTextChange(TextUpDownValueControl::TextControl* control, u32 hudSlotId); //8083c8c0

    static Page* getPageById(PageId id = PAGE_BATTLE_SETTINGS); //8083bb4c
    static void triggerRadioPtmf(PtmfHolder_3A<Page, void, RadioButtonControl*, u32, s32>, RadioButtonControl* control, u32 hudSlotId, u32 buttonId); //8083cab4
    static void triggerUpDown2APtmf(PtmfHolder_2A<Page, void, UpDownControl*, u32>, UpDownControl* control, u32 hudSlotId); //8083cb14
    static void triggerUpDown3APtmf(PtmfHolder_3A<Page, void, UpDownControl*, u32, u32>, UpDownControl* control, u32 hudSlotId, u32 optionId); //8083ca84
    static void triggerTextPtmf(PtmfHolder_2A<Page, void, TextUpDownValueControl::TextControl*, u32>, TextUpDownValueControl::TextControl*, u32 hudSlotId); //8083cae4

    //onButtonClick    vtable = 0x808bd18c function = 8083c508
    //onButtonSelect   vtable = 0x808bd18c offset   = 0x64 call is virtual
    //onButtonDeselect vtable = 0x808bd18c function = 8083c538
    //onBackPress      vtable = 0x808bd18c function = 8083c53c
    //onStartPress     vtable = 0x808bd18c offset   = 0x7c call is virtual

    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<BattleSettings, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<BattleSettings, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<BattleSettings, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<BattleSettings, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<BattleSettings, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0


    RadioButtonControl mRadioButtonControls[4]; //0x6c4
    UpDownControl mUpDownControl[1]; //0x1124
    TextUpDownValueControl mTextUpDownValueControl[1]; //0x16ec
    PtmfHolderBase_3A<void, RadioButtonControl&, u32, s32>* mRadioButtonClickHandler; //0x1b60
    PtmfHolderBase_3A<void, RadioButtonControl&, u32, s32>* mRadioButtonChangeHandler;  //0x1b64
    PtmfHolderBase_3A<void, UpDownControl&, u32, u32>* mUpDownChangeHandler; //0x1b68 //when you scroll
    PtmfHolderBase_2A<void, UpDownControl&, u32>* mUpDownClickHandler; //0x1b6c
    PtmfHolderBase_2A<void, UpDownControl&, u32>* mUpDownSelectHandler; //0x1b70
    PtmfHolderBase_2A<void, TextUpDownValueControl::TextControl*, u32>* mOnTextChangeHandler; //0x1b74
    //0x1b60
}; //0x1b78
static_assert(sizeof(BattleSettings) == 0x1b78);
}//namespace Pages

} // namespace UI
