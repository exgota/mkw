#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/MainMenu.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/page/Menu/Menu.hpp>

namespace UI {

//_sinit_ at 80851d38
namespace Pages {

class MainMenu : public Menu { //ID 0x5a
public:
    static const PageId id = PAGE_MAIN_MENU;
    MainMenu()
        : Menu(1, 4, 2018, 2), mControlCount(0),
          mOnButtonClickHandler(this, &MainMenu::onButtonClick),
          mOnButtonSelectHandler(this, &MainMenu::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &MainMenu::onButtonDeselect),
          mOnBackPressHandler(this, &MainMenu::onBackPress),
          mOnStartPressHandler(this, &MainMenu::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //80625da0
    ~MainMenu() override; //80851c94 vtable 808da0a0 
    void onInit() override; //0x28 808503dc
    void onActivate() override; //0x30 80850db0
    void onDeactivate() override; //0x34 80851b88
    void afterControlUpdate() override; //0x4C 80851108
    NW4R_UT_RTTI_DECL(MainMenu);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; //0x64 8085151c 
    int getActivePlayerBitfield() const override; //0x68 80851c8c
    int getPlayerBitfield() const override; //0x6C 80851c84
    ManipulatorManager& getManipulatorManager() override; //0x70 808504dc
    UIControl* createExternalControl(u32 externControlId) override; //0x84 808504e4
    UIControl* createControl(u32 controlId) override; //0x88 80850580
    void setButtonHandlers(PushButton& button) override; //0x8C 80850d54
    void resetSectionParamsAndRaceConfigScenario1(u8 localPlayerCount); //player count = 1 except for 2P/3P/4P buttons
    void showMessageBox(); //80851b8c "Unable to connect to nintendo wi-fi", no idea how to trigger, inlined
    void onButtonClick(PushButton& button, u32 hudSlotId); //8085110c
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //808515a0
    void onBackPress(u32 hudSlotId); //808516ac
    static Page* getPageById(PageId id = PAGE_MAIN_MENU); //808502cc
    //onButtonClick     vtable = 0x808bd2f4 function = 8085110c
    //onButtonSelect    vtable = 0x808bd2f4 offset   = 0x64
    //onButtonDeselect  vtable = 0x808bd2f4 function = 808515a0
    //onBackPress       vtable = 0x808BD2e8 function = 808516ac
    //onStartPress      vtable = 0x808bd2e8 offset   = 0x7c
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<MainMenu, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<MainMenu, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<MainMenu, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<MainMenu, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<MainMenu, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0
    LayoutUIControl mButtonTitles[4]; //0x6c4 the blue thing englobing buttons
    PushButton* mTopMenuSingle; //0xc94 pushbutton part of ctrlmenumoviebutton
    PushButton* mTopMenuMulti2P; //0xc98 same
    PushButton* mTopMenuMulti3P; //0xC9C same
    PushButton* mTopMenuMulti4P; //0xCA0 same
    PushButton* mTopMenuWifi1P; //0xCA4
    PushButton* mTopMenuWifi2P; //0xCA8
    PushButton* mTopMenuChannel; //0xCAC 
    PushButton* mFileAdminCopy; //0xcb0
    PushButton* mFileAdmin; //license settings most likely
}; //total size 0cb8
static_assert(sizeof(MainMenu) == 0xcb8);
}//namespace Pages

} // namespace UI
