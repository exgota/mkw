#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/VSTeamsView.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/ctrl/Menu/CtrlMenuTeamConfirmTeam.hpp>

namespace UI {

//_sinit_ at 808502b8
namespace Pages {
class VSTeamsView : public Menu { //ID 0x74
public:
    static const PageId id =  PAGE_VS_TEAMS_VIEW;
    VSTeamsView()
        : Menu(1, 2, 3503, 2), mControlCount(0),
          mOnButtonClickHandler(this, &VSTeamsView::onButtonClick),
          mOnButtonSelectHandler(this, &VSTeamsView::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &VSTeamsView::onButtonDeselect),
          mOnBackPressHandler(this, &VSTeamsView::onBackPress),
          mOnStartPressHandler(this, &VSTeamsView::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //806287e0
    ~VSTeamsView() override; //80850214 vtable 808d9f98
    void onInit() override; //0x28 8084fdac
    void onActivate() override; //0x30 8084fea8
    void afterControlUpdate() override; //0x4c 8084feac
    NW4R_UT_RTTI_DECL(VSTeamsView);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; //0x64 8084ff80
    int getActivePlayerBitfield() const override; //0x68 808501a8
    int getPlayerBitfield() const override; //0x6C 808501a0
    ManipulatorManager& getManipulatorManager() override; //0x70 8085020c
    UIControl* createExternalControl(u32 externControlId) override; //0x84 8084fdb0
    UIControl* createControl(u32 controlId) override; //0x88 8084fe40
    void setButtonHandlers(PushButton& button) override; //0x8C 808501b0
    void onButtonClick(PushButton& button, u32 hudSlotId); //8084feb0
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //8084ffb8
    void onBackPress(u32 hudSlotId); //8084ffbc
    void assignTeams(); //8084ffc8
    static Page* getPageById(PageId id = PAGE_VS_TEAMS_VIEW); //8084fc9c
    //onButtonClick    vtable = 0x808bd174 function = 8084feb0
    //onButtonSelect   vtable = 0x808bd174 offset   = 0x64 call is virtual
    //onButtonDeselect vtable = 0x808bd174 function = 8084ffb8
    //onBackPress      vtable = 0x808bd168 function = 8084ffbc
    //onStartPress     vtable = 0x808bd168 offset   = 0x7c call is virtual
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<VSTeamsView, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<VSTeamsView, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<VSTeamsView, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<VSTeamsView, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<VSTeamsView, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0
    u32 mReadTeamPlayerCount;
    u32 mBlueTeamPlayerCount;
    CtrlMenuTeamConfirmTeam mTeams[2]; //0x6cc
}; //total size 0x1b2c
static_assert(sizeof(VSTeamsView) == 0x1b2c);
}//namespace Pages

} // namespace UI
