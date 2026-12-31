#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/VSModeSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/page/Menu/Menu.hpp>

namespace UI {

//_sinit_ at 80852c6c
namespace Pages {
class VSModeSelect : public Menu { //ID 0x72
public:
    static const PageId id = PAGE_VS_MODE_SELECT;
    VSModeSelect()
        : Menu(3, 0, 3409, 2), mControlCount(0),
          mOnButtonClickHandler(this, &VSModeSelect::onButtonClick),
          mOnButtonSelectHandler(this, &VSModeSelect::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &VSModeSelect::onButtonDeselect),
          mOnBackPressHandler(this, &VSModeSelect::onBackPress),
          mOnStartPressHandler(this, &VSModeSelect::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //80628210
    ~VSModeSelect() override; //80852be0 vtable 808da238
    void onInit() override; //0x28 8085223c
    void onActivate() override; //0x30 80852450
    void onDeactivate() override; //80852b28
    void afterControlUpdate() override; //0x4c 808529fc
    NW4R_UT_RTTI_DECL(VSModeSelect);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; //0x64  80852ae0
    int getActivePlayerBitfield() const override; //0x68 80852b7c
    int getPlayerBitfield() const override; //0x6C 80852b74
    ManipulatorManager& getManipulatorManager() override; //0x70 80852290
    UIControl* createExternalControl(u32 externControlId) override; //0x84 80852298
    UIControl* createControl(u32 controlId) override; //0x88 80852448
    void setButtonHandlers(PushButton& button) override; //0x8C 80852b84

    void onButtonClick(PushButton& button, u32 hudSlotId); //80852a00
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //80852b18
    void onBackPress(u32 hudSlotId); //80852b1c
    static Page* getPageById(PageId id = PAGE_VS_MODE_SELECT); //8085212c

    //onButtonClick    vtable = 0x808bd1a4 function = 80852a00
    //onButtonSelect   vtable = 0x808bd1a4 offset   = 0x64 call is virtual
    //onButtonDeselect vtable = 0x808bd1a4 function = 80852b18
    //onBackPress      vtable = 0x808bd198 function = 80852b1c
    //onStartPress     vtable = 0x808bd198 offset   = 0x7c call is virtual
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<VSModeSelect, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<VSModeSelect, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<VSModeSelect, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<VSModeSelect, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<VSModeSelect, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0

}; //0x6c4
static_assert(sizeof(VSModeSelect) == 0x6c4);
}//namespace Pages

} // namespace UI
