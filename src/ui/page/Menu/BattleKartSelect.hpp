#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/BattleKartSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/page/Menu/CharacterSelect.hpp>
#include <ui/page/Menu/KartSelect.hpp>
#include <ui/ctrl/ModelControl.hpp>

namespace UI {

//_sinit_ at 8083b0cc
namespace Pages {
class BattleKartSelect : public Menu { //ID 0x76
public:
    static const PageId id = PAGE_BATTLE_KART_SELECT;
    BattleKartSelect()
        : Menu(2, 3, 3403, 2), mControlCount(0),
          mOnButtonClickHandler(this, &BattleKartSelect::onButtonClick),
          mOnButtonSelectHandler(this, &BattleKartSelect::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &BattleKartSelect::onButtonDeselect),
          mOnBackPressHandler(this, &BattleKartSelect::onBackPress),
          mOnStartPressHandler(this, &BattleKartSelect::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //80628e3c 
    ~BattleKartSelect() override; //8083b014 vtable 808D8F40
    void onInit() override; //0x28 8083a1e4
    void onActivate() override; //0x30 8083a458
    void beforeEntranceAnimations() override; //0x38 8083af3c
    void beforeExitAnimations() override; //0x40 8083af9c
    void afterControlUpdate() override; //0x4c 8083a78c
    NW4R_UT_RTTI_DECL(BattleKartSelect);
    void onExternalButtonSelect(PushButton& button, u32 r5) override; //80x64 083aaa4
    int getActivePlayerBitfield() const override; //0x68 8083b004
    int getPlayerBitfield() const override; //0x6c 8083affc
    ManipulatorManager& getManipulatorManager() override; //0x70 8083b00c
    UIControl* createExternalControl(u32 id) override; //0x84 8083a1f8
    UIControl* createControl(u32 id) override; //0x88 8083a33c
    void setButtonHandlers(PushButton& pushButton) override; //0x8C 8083a2e0
    void onButtonClick(PushButton& button, u32 hudSlotId); //8083a918 refers to back button
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //8083ab78
    void onBackPress(u32 hudSlotId); //8083ab80
    static void func_8083ac54(); //some weird random stuff that stores different karts in racedata scenario1, akin to char select
    static void func_8083ad54(); //same, but without the random
    static Page* getPageById(PageId id = PAGE_BATTLE_KART_SELECT); //8083a0d4
    //onButtonClick    vtable = 0x808bd114 function = 8083A918
    //onButtonSelect   vtable = 0x808bd114 offset   = 0x64 call is virtual
    //onButtonDeselect vtable = 0x808bd114 function = 8083AB78
    //onBackPress      vtable = 0x808BD108 function = 8083AB80
    //onStartPress     vtable = 0x808BD108 offset   = 0x7c call is virtual
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<BattleKartSelect, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<BattleKartSelect, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<BattleKartSelect, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<BattleKartSelect, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<BattleKartSelect, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0

    u32 mUnknwown_0x6C4; //init at -1
    CountDown* mTimer;
    u32 unk_0x6CC;
    VehicleModelControl mVehicleModel; //0x6D0
    CharaName mName; //0x854
    CtrlMenuMachineGraph mCtrlMenuMachineGraph;
}; // Total Size 0xb50
static_assert(sizeof(BattleKartSelect) == 0xB50);
}//namespace Pages

} // namespace UI
