#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/DriftSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/ctrl/CountDown.hpp>

namespace UI {

//_sinit_ at 8084e848
namespace Pages {
class DriftSelect : public Menu { //ID 0x6D
public:
    static const PageId id = PAGE_DRIFT_SELECT;
    DriftSelect()
        : Menu(3, 0, 3305, 2), mControlCount(0),
          mOnButtonClickHandler(this, &DriftSelect::onButtonClick),
          mOnButtonSelectHandler(this, &DriftSelect::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &DriftSelect::onButtonDeselect),
          mOnBackPressHandler(this, &DriftSelect::onBackPress),
          mOnStartPressHandler(this, &DriftSelect::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //806273cc
    ~DriftSelect() override; //8084E7BC vtable 808d9db0
    void onInit() override; //0x28 8084ddfc
    void onActivate() override; //0x30 8084e13c
    void onDeactivate() override; //0x34 8084e704
    void afterControlUpdate() override; //0x4c 8084e25c
    NW4R_UT_RTTI_DECL(DriftSelect);
    void onExternalButtonSelect(PushButton& button, u32 r5) override; //0x64 8084e6bc
    int getActivePlayerBitfield() const override; //0x68 8084e758
    int getPlayerBitfield() const override; //0x6c 8084e750
    ManipulatorManager& getManipulatorManager() override; //0x70 8084dee0
    UIControl* createExternalControl(u32 id) override; //0x84 8084dee8
    UIControl* createControl(u32 id) override; //0x88 8084e134
    void setButtonHandlers(PushButton& pushButton) override; //0x8C 8084e760

    void onButtonClick(PushButton& button, u32 hudSlotId); //8084e388
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //8084e6f4
    void onBackPress(u32 hudSlotId); //8084e6f8
    static Page* getPageById(PageId id = PAGE_DRIFT_SELECT); //8084dcec

    //onButtonClick    vtable = 0x808bd15c function = 8084e388
    //onButtonSelect   vtable = 0x808bd15c offset   = 0x64 call is virtual
    //onButtonDeselect vtable = 0x808bd15c function = 8084e6f4
    //onBackPress      vtable = 0x808bd150 function = 8084e6f8
    //onStartPress     vtable = 0x808bd150 offset   = 0x7c call is virtual
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<DriftSelect, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<DriftSelect, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<DriftSelect, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<DriftSelect, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<DriftSelect, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0

    CountDown* mTimer; //0x6C4
    SectionId mSectionId;
}; //Total Size 0x6CC
static_assert(sizeof(DriftSelect) == 0x6CC);
}//namespace Pages

} // namespace UI
