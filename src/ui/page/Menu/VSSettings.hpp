#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/VSSettings.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/ctrl/UpDown.hpp>
#include <ui/ctrl/RadioButton.hpp>

namespace UI {

//_sinit_ at 80853ca4
namespace Pages {
class VSSettings : public Menu { //ID 0x73
public:
    static const PageId id = PAGE_VS_SETTINGS;
    VSSettings()
        : Menu(1, 6, 3400, 2), mControlCount(0),
          mOnButtonClickHandler(this, &VSSettings::onButtonClick),
          mOnButtonSelectHandler(this, &VSSettings::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &VSSettings::onButtonDeselect),
          mOnBackPressHandler(this, &VSSettings::onBackPress),
          mOnStartPressHandler(this, &VSSettings::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //806284c8
    ~VSSettings() override; //80853b10 vtable 808da3c8
    void onInit() override; //0x28 80852d90
    void onDispose() override; //0x2C 80853a8c
    void onActivate() override; //0x30 8085354c
    void afterControlUpdate() override; //80853650
    NW4R_UT_RTTI_DECL(VSSettings);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; //0x64 80853684
    int getActivePlayerBitfield() const override; //0x68 80853aa4
    int getPlayerBitfield() const override; //0x6C 80853a9c
    ManipulatorManager& getManipulatorManager() override; //0x70 80853b08
    UIControl* createExternalControl(u32 externControlId) override; //0x84 80853028
    UIControl* createControl(u32 controlId) override; //0x88 808530b8
    void setButtonHandlers(PushButton& button) override; //0x8C 80853aac
    void onButtonClick(PushButton& button, u32 hudSlotId); //80853654 refers to back button
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //808536b0
    void onBackPress(u32 hudSlotId); //808536b4
    void onRadioClick(RadioButtonControl& control, u32 hudSlotId, u32 buttonId); //80853714
    void onRadioChange(RadioButtonControl& control, u32 hudSlotId, u32 buttonId); //8085389c
    void onUpDownChange(UpDownControl& control, u32 hudSlotId, u32 optionId); //80853998
    void onUpDownClick(UpDownControl& control, u32 hudSlotId); //80853c74
    void onUpDownSelect(UpDownControl& control, u32 hudSlotId); //80853c74
    void onTextChange(TextUpDownValueControl::TextControl* control, u32 hudSlotId); //80853a10

    static Page* getPageById(PageId id = PAGE_VS_SETTINGS); //80852c80
    static void triggerRadioPtmf(PtmfHolder_3A<Page, void, RadioButtonControl&, u32, s32>, RadioButtonControl* control, u32 hudSlotId, u32 buttonId); //80853c14
    static void triggerUpDown2APtmf(PtmfHolder_2A<Page, void, UpDownControl&, u32>, UpDownControl* control, u32 hudSlotId); //80853c74
    static void triggerUpDown3APtmf(PtmfHolder_3A<Page, void, UpDownControl&, u32, u32>, UpDownControl* control, u32 hudSlotId, u32 optionId); //80853be4
    static void triggerTextPtmf(PtmfHolder_2A<Page, void, TextUpDownValueControl::TextControl&, u32>, TextUpDownValueControl::TextControl&, u32 hudSlotId); //80853c44

    //onButtonClick    vtable = 0x808bd06c function = 80853654
    //onButtonSelect   vtable = 0x808bd06c offset   = 0x64 call is virtual
    //onButtonDeselect vtable = 0x808bd06c function = 808536b0
    //onBackPress      vtable = 0x808bd060 function = 808536b4
    //onStartPress     vtable = 0x808bd060 offset   = 0x7c call is virtual

    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<VSSettings, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<VSSettings, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<VSSettings, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<VSSettings, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<VSSettings, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0

    RadioButtonControl mRadioButtonControls[5]; //0x6c4
    UpDownControl mUpDownControl[1]; //0x13BC
    TextUpDownValueControl mTextUpDownValueControl[1]; //0x1984
    PtmfHolderBase_3A<void, RadioButtonControl&, u32, s32>* mRadioButtonClickHandler; //0x1DF8
    PtmfHolderBase_3A<void, RadioButtonControl&, u32, s32>* mRadioButtonChangeHandler;  //0x1DFC
    PtmfHolderBase_3A<void, UpDownControl&, u32, u32>* mUpDownChangeHandler; //0x1E00 //when you scroll
    PtmfHolderBase_2A<void, UpDownControl&, u32>* mUpDownClickHandler; //0x1E04
    PtmfHolderBase_2A<void, UpDownControl&, u32>* mUpDownSelectHandler; //0x1E08
    PtmfHolderBase_2A<void, TextUpDownValueControl::TextControl&, u32>* mOnTextChangeHandler; //0x1E0C
    static nw4r::ut::detail::RuntimeTypeInfo* mTypeInfo;
}; //0x1E10
static_assert(sizeof(VSSettings) == 0x1e10);
}//namespace Pages

} // namespace UI
