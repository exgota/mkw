#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/BattleStageSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/ctrl/Menu/CtrlMenuBattleStage.hpp>

namespace UI {

//_sinit_ at 8083d42c
namespace Pages {
class BattleStageSelect : public Menu { //ID 0x79 
public:
    static const PageId id = PAGE_BATTLE_STAGE_SELECT;
    BattleStageSelect()
        : Menu(0, 2, 3406, 2), mControlCount(0),
          mOnButtonClickHandler(this, &BattleStageSelect::onButtonClick),
          mOnButtonSelectHandler(this, &BattleStageSelect::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &BattleStageSelect::onButtonDeselect),
          mOnBackPressHandler(this, &BattleStageSelect::onBackPress),
          mOnStartPressHandler(this, &BattleStageSelect::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //80629954
    ~BattleStageSelect() override; //8083d334 vtable 808d9228
    void onInit() override; //0x28 8083cc68
    void onActivate() override; //0x30 8083cd54
    void onDeactivate() override; //0x34 8083d1f0
    void beforeEntranceAnimations() override; //0x38 8083cea8
    void beforeExitAnimations() override; //0x40 8083d194
    void afterControlUpdate() override; //0x4c 8083cec8
    NW4R_UT_RTTI_DECL(BattleStageSelect);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; //0x64  8083d154
    int getActivePlayerBitfield() const override; //0x68 8083d2d0
    int getPlayerBitfield() const override; //0x6C 8083d2c8
    ManipulatorManager& getManipulatorManager() override { return mControlsManipulatorManager; } //0x70 807e1d78
    UIControl* createExternalControl(u32 externControlId) override; //0x84 8083ccb8
    UIControl* createControl(u32 controlId) override; //0x88 8083ccc0
    void setButtonHandlers(PushButton& button) override; //0x8C 8083d2d8

    void onButtonClick(PushButton& button, u32 hudSlotId); //8083d11c
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //8083d158
    void onBackPress(u32 hudSlotId); //8083d15c
    void updateBottomText(CtrlMenuBattleStageSelectStage& control, PushButton& stageButton, u32 hudSlotId); //8083cfe4
    void onTimeout(); //8083d1f4 ends page and loads 0x92 (Stage votes)
    void loadNextPage(CtrlMenuBattleStageSelectStage& control, PushButton& stageButton, u32 hudSlotId); //8083cfe8
    static BattleStageSelect* getPageById(PageId id = PAGE_BATTLE_STAGE_SELECT); //8083cb58

    //here the button refers to the back button as the Stage buttons are handled via extern controls
    //onButtonClick    vtable = 0x808bd054 function = 8083d11c
    //onButtonSelect   vtable = 0x808bd054 offset   = 0x64 call is virtual
    //onButtonDeselect vtable = 0x808bd054 function = 8083d158
    //onBackPress      vtable = 0x808bd048 function = 8083d15c
    //onStartPress     vtable = 0x808bd048 offset   = 0x7c call is virtual
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<BattleStageSelect, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<BattleStageSelect, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<BattleStageSelect, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<BattleStageSelect, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<BattleStageSelect, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0

    u32 unk_0x6C4;
    CtrlMenuBattleStageSelectCup mCtrlMenuBattleStageSelectCup; //0x6c8
    CtrlMenuBattleStageSelectStage mCtrlMenuBattleStageSelectStage; //0xb54
    bool unk_0x1a80; //init at 0, set to 1 when a button is pressed
    u8 unk_0x1a81[0x1a84 - 0x1a81];//0x1a80
}; //total size 0x1a84
static_assert(sizeof(BattleStageSelect) == 0x1a84);
}//namespace Pages

} // namespace UI
