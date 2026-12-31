#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/StartRace.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>

namespace UI {

//_sinit_ at 80842a64
namespace Pages {
class StartRace : public Menu { //ID 0x4B //tied to one OK button "Start?"
public:
    static const PageId id = PAGE_START_RACE;
    StartRace()
        : Menu(2, 3, 0, 2), mControlCount(0),
          mOnButtonClickHandler(this, &StartRace::onButtonClick),
          mOnButtonSelectHandler(this, &StartRace::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &StartRace::onButtonDeselect),
          mOnBackPressHandler(this, &StartRace::onBackPress),
          mOnStartPressHandler(this, &StartRace::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //80625a7c
    ~StartRace() override; //808429d8 vtable 808d9580
    void onInit() override; //0x28 80842464
    void onActivate() override; //0x30 808428a0
    void afterControlUpdate() override; //0x4c 80842914
    NW4R_UT_RTTI_DECL(StartRace);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; //0x64  808429a4
    int getActivePlayerBitfield() const override; //0x68 808425e0
    int getPlayerBitfield() const override; //0x6C 808429c8
    ManipulatorManager& getManipulatorManager() override; //0x70 808429d0
    UIControl* createExternalControl(u32 externControlId) override; //0x84 8084247c
    UIControl* createControl(u32 controlId) override; //0x88 80842644
    void setButtonHandlers(PushButton& button) override; //0x8C 808425e8
    void onButtonClick(PushButton& button, u32 hudSlotId); //80842948 refers to back button
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //808429a8
    void onBackPress(u32 hudSlotId); //808429ac
    static Page* getPageById(PageId id = PAGE_START_RACE); //80842354
    //onButtonClick    vtable = 0x808bd30c function = 80842948
    //onButtonSelect   vtable = 0x808bd30c offset   = 0x64 call is virtual
    //onButtonDeselect vtable = 0x808bd30c function = 808429a8
    //onBackPress      vtable = 0x808bd300 function = 808429ac
    //onStartPress     vtable = 0x808bd300 offset   = 0x7c call is virtual
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<StartRace, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<StartRace, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<StartRace, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<StartRace, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<StartRace, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0

    bool mHasButtonBeenPressed; //0x6c4 used to select which sound to play 
    u8 padding[3];
    CtrlMenuObiBottom* mCtrlMenuObiBottom; //0x6c8

}; //total size 0x6cc
static_assert(sizeof(StartRace) == 0x6cc);
}//namespace Pages

} // namespace UI
