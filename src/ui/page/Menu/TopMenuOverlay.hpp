#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/TopMenuOverlay.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/page/Menu/Menu.hpp>

namespace UI {

//_sinit_ at 8084edf8
namespace Pages {
class TopMenuOverlay : public Menu { //ID 0x5e but also 0xcc, 0xAB simply a MenuPage in its simplest form with no actions etc...
public:
    static const PageId id = PAGE_TOP_MENU_OVERLAY;
    TopMenuOverlay() : Menu(0, 2, -1, 0) {
        mManipulatorManager.init(0, false);
        setManipulatorManager(&mManipulatorManager);
    } //806261e8
    ~TopMenuOverlay() override; //8084ed6c vtable 808d9e48
    NW4R_UT_RTTI_DECL(TopMenuOverlay);
    int getActivePlayerBitfield() const override; //0x68 8084ed5c
    int getPlayerBitfield() const override; //0x6C 8084ed54
    ManipulatorManager& getManipulatorManager() override; //0x70 8084ed64
    UIControl* createControl(u32 controlId) override; //0x88 MenuObiTop etc... 8084e96c
    virtual int vf_0x98(); //8084ed4c
    u8 unk_0x430[4];
    ManipulatorManager mManipulatorManager; //0x434
    u8 unk_0x444[8];
    static Page* getPageById(PageId id = PAGE_TOP_MENU_OVERLAY); //8084e85c
}; //total size 0x44c
static_assert(sizeof(TopMenuOverlay) == 0x44c);
}//namespace Pages

} // namespace UI
