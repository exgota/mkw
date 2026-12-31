#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/SinglePlayer.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/ctrl/Menu/CtrlMenuMovie.hpp>

namespace UI {

//_sinit_ at 8084fc88
namespace Pages {
class SinglePlayer : public Menu { //ID 0x69
public:
    static const PageId id = PAGE_SINGLE_PLAYER_MENU;
    SinglePlayer()
        : Menu(4, 0, 2011, 2), mControlCount(0),
          mOnButtonClickHandler(this, &SinglePlayer::onButtonClick),
          mOnButtonSelectHandler(this, &SinglePlayer::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &SinglePlayer::onButtonDeselect),
          mOnBackPressHandler(this, &SinglePlayer::onBackPress),
          mOnStartPressHandler(this, &SinglePlayer::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //80626698
    ~SinglePlayer() override; //8084fbfc vtable 808d9f00
    void onInit() override; //0x28 8084ef1c
    void onActivate() override; //0x30 8084f110
    void onDeactivate() override; //0x34 8084fb8c
    void afterControlUpdate() override; //0x4c 8084f294
    NW4R_UT_RTTI_DECL(SinglePlayer);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; //0x64  8084f688
    int getActivePlayerBitfield() const override; //0x68 8084fb98
    int getPlayerBitfield() const override; //0x6c 8084fb90
    ManipulatorManager& getManipulatorManager() override; //0x70 8084efbc
    UIControl* createExternalControl(u32 externControlId) override; //0x84 8084efc4
    UIControl* createControl(u32 controlId) override; //0x88 8084f108
    void setButtonHandlers(PushButton& button) override; //0x8C 8084fba0

    void onButtonClick(PushButton& button, u32 hudSlotId); //8084f298
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //8084fb34
    void onBackPress(u32 hudSlotId); //8084fb38
    static Page* getPageById(PageId id = PAGE_SINGLE_PLAYER_MENU); //8084ee0c
    //onButtonClick    vtable = 0x808bd204 function = 8084f298
    //onButtonSelect   vtable = 0x808bd204 offset   = 0x64 call is virtual
    //onButtonDeselect vtable = 0x808bd204 function = 8084fb34
    //onBackPress      vtable = 0x808bd1f8 function = 8084fb38
    //onStartPress     vtable = 0x808bd1f8 offset   = 0x7c call is virtual Handler
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<SinglePlayer, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<SinglePlayer, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<SinglePlayer, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<SinglePlayer, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<SinglePlayer, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0

}; //total size 0x6c4
static_assert(sizeof(SinglePlayer) == 0x6c4);
}//namespace Pages

} // namespace UI
