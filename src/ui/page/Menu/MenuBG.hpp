#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/MenuBG.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/page/Menu/Menu.hpp>

namespace UI {

namespace Pages {

//_sinit_ at 80838e4c
class MenuBG : public Menu { //ID 0x5B, also ID 0x5D just a layoutUIControl which is the usual moving horizontal lines BG
public:
    //0x5B = MenuBG.brctr
    //0x5D = OptionBG.brctr

    static const PageId id = PAGE_MENU_BG;
    MenuBG() : Menu(0, 1, -1, 0) {
        mManipulatorManager.init(0, false);
        setManipulatorManager(&mManipulatorManager);
    } //80626078
    ~MenuBG() override; //80838dc0 vtable 808d8e10

    void beforeEntranceAnimations() override; //0x38 80838dbc
    void afterControlUpdate() override; //0x4c 80838da0
    NW4R_UT_RTTI_DECL(MenuBG);
    int getActivePlayerBitfield() const override; //0x68 80838dac
    int getPlayerBitfield() const override; //0x6C; 80838da4
    ManipulatorManager& getManipulatorManager() override; //0x70 80838db4
    UIControl* createControl(u32 controlId) override; //0x88 80838c3c

    static Page* getPageById(PageId id = PAGE_MENU_BG); //80838b2c

    ManipulatorManager mManipulatorManager; //0x430
}; //total size 0x440
static_assert(sizeof(MenuBG) == 0x440);

}//namespace Pages

} // namespace UI
