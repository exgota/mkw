#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/MultiPlayerTeamSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/page/Menu/MultiKartSelect.hpp>
#include <ui/ctrl/Menu/CtrlMenuMovie.hpp>

namespace UI {

//_sinit_ at 8084d0dc
namespace Pages {
class MultiTeamSelect : public Menu { //ID 0x83
public:
    static const PageId id = PAGE_MULTIPLAYER_TEAM_SELECT;
    MultiTeamSelect()
        : Menu(0, 0, 3500, 2), mControlCount(0),
          mOnButtonClickHandler(this, &MultiTeamSelect::onButtonClick),
          mOnButtonSelectHandler(this, &MultiTeamSelect::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &MultiTeamSelect::onButtonDeselect),
          mOnBackPressHandler(this, &MultiTeamSelect::onBackPress),
          mOnStartPressHandler(this, &MultiTeamSelect::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //8062bb70
    ~MultiTeamSelect() override; //8084d050 vtable 808d9c60
    void onInit() override; //0x28 8084bb34
    void onActivate() override; //0x30 8084c444
    void beforeEntranceAnimations() override; //0x38 8084c074
    void beforeExitAnimations() override; //0x40 8084c11c
    void afterControlUpdate() override; //0x4c 8084c714
    void onResume() override; //0x54 8084cd30
    NW4R_UT_RTTI_DECL(MultiTeamSelect);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; //0x64  8084cc1c
    int getActivePlayerBitfield() const override; //0x68 8084c004
    int getPlayerBitfield() const override; //0x6c 8084c00c
    ManipulatorManager& getManipulatorManager() override; //0x70 8084bffc
    void onControlsInitialized() override; //0x80 8084c070
    UIControl* createExternalControl(u32 externControlId) override; //0x84 8084c1c4
    UIControl* createControl(u32 controlId) override; //0x88 8084c314
    void setButtonHandlers(PushButton& button) override; //0x8C 8084c014

    void onButtonClick(PushButton& button, u32 hudSlotId); //8084c718
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //8084cc20
    void onBackPress(u32 hudSlotId); //8084cc24
    static Page* getPageById(PageId id = PAGE_MULTIPLAYER_TEAM_SELECT); //8084ba24
    void assignCPUTeams(); //8084ce1c
    bool isEveryoneInOneTeam(); //8084cff4
    //onButtonClick    vtable = 0x808bd204 function = 8084c718
    //onButtonSelect   vtable = 0x808bd204 offset   = 0x64 call is virtual
    //onButtonDeselect vtable = 0x808bd204 function = 8084cc20
    //onBackPress      vtable = 0x808bd1f8 function = 8084cc24
    //onStartPress     vtable = 0x808bd1f8 offset   = 0x7c call is virtual Handler
    PushButton* getButton(int buttonId) { return mExternControls[buttonId]; }
    PushButton* getTeamButton(int playerId, int team) {
        return mExternControls[playerId * 2 + team];
    }

    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<MultiTeamSelect, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<MultiTeamSelect, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<MultiTeamSelect, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<MultiTeamSelect, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<MultiTeamSelect, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0
    MultiKartBox* mKartBoxes; //0x6c4, one per local player
    DriverModelControl* mDriverModelControls; //0x6c8, one per model
}; //total size 0x6cc
static_assert(sizeof(MultiTeamSelect) == 0x6cc);
}//namespace Pages

} // namespace UI
