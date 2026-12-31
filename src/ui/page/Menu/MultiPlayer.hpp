#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/MultiPlayer.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/ctrl/Menu/CtrlMenuMovie.hpp>
#include <ui/ctrl/Menu/CtrlMenuCharacterSelect.hpp>
#include <ui/ctrl/Menu/CtrlMenuMission.hpp>
#include <ui/ctrl/Menu/CtrlMenuMultiKartBox.hpp>

namespace UI {

//_sinit_ at 8084dcd8
namespace Pages { //MultiPlayerMenu
class MultiPlayer : public Menu { //ID 0x80
public:
    static const PageId id = PAGE_MULTIPLAYER_MENU;
    MultiPlayer()
        : Menu(2, 0, 2012, 2), mControlCount(0),
          mOnButtonClickHandler(this, &MultiPlayer::onButtonClick),
          mOnButtonSelectHandler(this, &MultiPlayer::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &MultiPlayer::onButtonDeselect),
          mOnBackPressHandler(this, &MultiPlayer::onBackPress),
          mOnStartPressHandler(this, &MultiPlayer::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //8062b240
    ~MultiPlayer() override; //8084dc4c vtable 808d9d08
    void onInit() override; //0x28 8084d200
    void onActivate() override; //0x30 8084d3b0
    void onDeactivate() override; //0x34 8084dbd4
    void afterControlUpdate() override; //0x4c 8084d4d8
    NW4R_UT_RTTI_DECL(MultiPlayer);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; //0x64  8084d6fc
    int getActivePlayerBitfield() const override; //0x68 8084dbe0
    int getPlayerBitfield() const override; //0x6c 8084dbd8
    ManipulatorManager& getManipulatorManager() override; //0x70 8084dc44
    UIControl* createExternalControl(u32 externControlId) override; //0x84 8084d260
    UIControl* createControl(u32 controlId) override; //0x88 8084d3a8
    void setButtonHandlers(PushButton& button) override; //0x8C 8084dbe8

    void onButtonClick(PushButton& button, u32 hudSlotId); //8084d4dc
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //8084db7c
    void onBackPress(u32 hudSlotId); //8084db80
    static Page* getPageById(PageId id = PAGE_MULTIPLAYER_MENU); //8084d0f0
    //onButtonClick    vtable = 0x808bd204 function = 8084d4dc
    //onButtonSelect   vtable = 0x808bd204 offset   = 0x64 call is virtual
    //onButtonDeselect vtable = 0x808bd204 function = 8084db7c
    //onBackPress      vtable = 0x808bd1f8 function = 8084db80
    //onStartPress     vtable = 0x808bd1f8 offset   = 0x7c call is virtual Handler
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<MultiPlayer, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<MultiPlayer, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<MultiPlayer, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<MultiPlayer, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<MultiPlayer, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0

}; //total size 0x6c4
static_assert(sizeof(MultiPlayer) == 0x6c4);
}//namespace Pages

} // namespace UI
