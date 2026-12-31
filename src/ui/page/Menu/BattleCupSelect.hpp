#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/BattleCupSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/ctrl/Menu/CtrlMenuBattleCup.hpp>

namespace UI {

//_sinit_ at 8083a0c0
namespace Pages {
class BattleCupSelect : public Menu { //ID 0x78
public:
    static const PageId id = PAGE_BATTLE_CUP_SELECT; //ID 0x78
    BattleCupSelect()
        : Menu(0, 2, 3406, 2), mControlCount(0),
          mOnButtonClickHandler(this, &BattleCupSelect::onButtonClick),
          mOnButtonSelectHandler(this, &BattleCupSelect::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &BattleCupSelect::onButtonDeselect),
          mOnBackPressHandler(this, &BattleCupSelect::onBackPress),
          mOnStartPressHandler(this, &BattleCupSelect::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //8062949c
    ~BattleCupSelect() override; //80839fc0 vtable 808d8ea8
    void onInit() override; //0x28 80838f70
    void onActivate() override; //0x30 80839084
    void onDeactivate() override; //0x34 80839d94
    void beforeEntranceAnimations() override; //0x38 80839d98
    void beforeExitAnimations() override; //0x40 80839df4
    void afterControlUpdate() override; //0x4c 808393f4
    void onResume() override; //0x54 80839b7c
    NW4R_UT_RTTI_DECL(BattleCupSelect);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; //0x64  80839904
    int getActivePlayerBitfield() const override; //0x68 80839f54
    int getPlayerBitfield() const override; //80839f4c0x6C
    ManipulatorManager& getManipulatorManager() override; //0x70 80839fb8
    UIControl* createExternalControl(u32 externControlId) override; //0x84 80838fe8
    UIControl* createControl(u32 controlId) override; //0x88 80838ff0
    void setButtonHandlers(PushButton& button) override; //0x8C 80839f5c
    void onTimeout(); //0x92 (course votes) 80839e50 ends page and loads
    void updateText(CtrlMenuBattleCupSelectCup& ctrlMenuBattleCupSelectCup, PushButton& cupButton, u32 hudSlotId); //80839550 updates tracklist
    void loadNextPage(CtrlMenuBattleCupSelectCup& ctrlMenuBattleCupSelectCup, PushButton& cupButton, u32 hudSlotId); //8083955c
    void onButtonClick(PushButton& button, u32 hudSlotId); //80839694
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //80839908
    void onBackPress(u32 hudSlotId); //8083990c
    static BattleCupSelect* getPageById(PageId id = PAGE_BATTLE_CUP_SELECT); //80838e60 only ever used with id = battlecupselect so it's here

    //for back button
    //onButtonClick    vtable = 0x808bd03c function = 80839694
    //onButtonSelect   vtable = 0x808bd03c offset   = 0x64 call is virtual
    //onButtonDeselect vtable = 0x808bd03c function = 80839908
    //onBackPress      vtable = 0x808bd030 function = 8083990c
    //onStartPress     vtable = 0x808bd030 offset   = 0x7c call is virtual
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<BattleCupSelect, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<BattleCupSelect, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<BattleCupSelect, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<BattleCupSelect, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<BattleCupSelect, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0

    CtrlMenuBattleCupSelectCup mCtrlMenuBattleCupSelectCup; //0x6c4
    CtrlMenuBattleCupSelectStage mCtrlMenuBattleCupSelectStage; //0xe98 to 0x1750
    s32 mCurCupId; //0x1750
    u32 unk_0x1754;
    f32 mFloat_0x1758;
}; //0x175c
static_assert(sizeof(BattleCupSelect) == 0x175c);
}//namespace Pages

} // namespace UI
