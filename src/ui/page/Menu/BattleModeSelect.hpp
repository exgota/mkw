#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/BattleModeSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/page/Menu/Menu.hpp>

namespace UI {

//_sinit_ at 8083bb38
namespace Pages {
class BattleModeSelect : public Menu { //ID 0x75
public:
    static const PageId id = PAGE_BATTLE_MODE_SELECT;
    BattleModeSelect()
        : Menu(3, 0, 3408, 2), mControlCount(0),
          mOnButtonClickHandler(this, &BattleModeSelect::onButtonClick),
          mOnButtonSelectHandler(this, &BattleModeSelect::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &BattleModeSelect::onButtonDeselect),
          mOnBackPressHandler(this, &BattleModeSelect::onBackPress),
          mOnStartPressHandler(this, &BattleModeSelect::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //80628b84
    ~BattleModeSelect() override; //8083baac vtable 808d9008
    void onInit() override; //0x28 8083b1f0
    void onActivate() override; //0x30 8083b400
    void onDeactivate() override; //0x34 8083b9f4
    void afterControlUpdate() override; //0x4c 8083b8cc
    NW4R_UT_RTTI_DECL(BattleModeSelect);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; //0x64 8083b9ac
    int getActivePlayerBitfield() const override; //0x68 8083ba48
    int getPlayerBitfield() const override; //0x6C 8083ba40
    ManipulatorManager& getManipulatorManager() override; //0x70 8083b244
    UIControl* createExternalControl(u32 externControlId) override; //0x84 8083b24c
    UIControl* createControl(u32 controlId) override; //0x88 8083b3f8
    void setButtonHandlers(PushButton& button) override; //0x8C 8083ba50

    void onButtonClick(PushButton& button, u32 hudSlotId); //8083b8d0
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //8083b9e4
    void onBackPress(u32 hudSlotId); //8083b9e8
    static Page* getPageById(PageId id = PAGE_BATTLE_MODE_SELECT); //8085212c

    //onButtonClick    vtable = 0x808bd1a4 function = 8083b8d0
    //onButtonSelect   vtable = 0x808bd1a4 offset   = 0x64 call is virtual
    //onButtonDeselect vtable = 0x808bd1a4 function = 8083b9e4
    //onBackPress      vtable = 0x808bd198 function = 8083b9e8
    //onStartPress     vtable = 0x808bd198 offset   = 0x7c call is virtual
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<BattleModeSelect, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<BattleModeSelect, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<BattleModeSelect, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<BattleModeSelect, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<BattleModeSelect, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0

}; //total size 0x6c4
static_assert(sizeof(BattleModeSelect) == 0x6c4);
}//namespace Pages

} // namespace UI
