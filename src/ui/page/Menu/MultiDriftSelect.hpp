#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/MultiDriftSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/page/Menu/MultiKartSelect.hpp>
#include <ui/ctrl/CountDown.hpp>

namespace UI {

//_sinit_ at 8084ba10
namespace Pages {
class MultiDriftSelect : public Menu { //ID 0x82
public:
    static const PageId id = PAGE_MULTIPLAYER_DRIFT_SELECT;
    MultiDriftSelect()
        : Menu(0, 0, 3305, 2), mControlCount(0),
          mOnButtonClickHandler(this, &MultiDriftSelect::onButtonClick),
          mOnButtonSelectHandler(this, &MultiDriftSelect::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &MultiDriftSelect::onButtonDeselect),
          mOnBackPressHandler(this, &MultiDriftSelect::onBackPress),
          mOnStartPressHandler(this, &MultiDriftSelect::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //8062b8bc
    ~MultiDriftSelect() override; //8084b984 vtable 808d9bc8
    void onInit() override; //0x28 8084aac4
    void onActivate() override; //0x30 8084b280
    void afterControlUpdate() override; //0x4c 8084b388
    void onResume() override; //0x54 8084b8c4
    NW4R_UT_RTTI_DECL(MultiDriftSelect);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; //0x64 8084b7ec
    int getActivePlayerBitfield() const override; //0x68 8084af84
    int getPlayerBitfield() const override; //0x6C 8084af8c
    ManipulatorManager& getManipulatorManager() override; //0x70 8084af7c
    void onControlsInitialized() override; //0x80 8084aff0
    UIControl* createExternalControl(u32 externControlId) override; //0x84 8084aff4
    UIControl* createControl(u32 controlId) override; //0x88 8084b150
    void setButtonHandlers(PushButton& button) override; //0x8c 8084af94

    void onButtonClick(PushButton& button, u32 hudSlotId); //8084b500
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //8084b7f0
    void onBackPress(u32 hudSlotId); //8084b7f4
    static Page* getPageById(PageId id = PAGE_MULTIPLAYER_DRIFT_SELECT); //8084a9b4

    //onButtonClick    vtable = 0x808bd06c function = 8084b500
    //onButtonSelect   vtable = 0x808bd06c offset   = 0x64 call is virtual
    //onButtonDeselect vtable = 0x808bd06c function = 8084b7f0
    //onBackPress      vtable = 0x808bd060 function = 8084b7f4
    //onStartPress     vtable = 0x808bd060 offset   = 0x7c call is virtual
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<MultiDriftSelect, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<MultiDriftSelect, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<MultiDriftSelect, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<MultiDriftSelect, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<MultiDriftSelect, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0

    CountDown* mTimer;
    MultiKartBox* mBoundingBoxes; //0x6c8
    SectionId mNextSectionOnButtonClick;
};
static_assert(sizeof(MultiDriftSelect) == 0x6d0);
}//namespace Pages

} // namespace UI
