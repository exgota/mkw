#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/CupSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/ctrl/Menu/CtrlMenuCup.hpp>
#include <ui/ctrl/Menu/CtrlMenuCourse.hpp>
#include <ui/ctrl/Menu/CtrlMenuBattleCup.hpp>
#include <ui/ctrl/Menu/CtrlMenuBattleStage.hpp>

namespace UI {

//_sinit_ at 80842340
namespace Pages {
class CupSelect : public Menu { //ID 0x6e
public:
    static const PageId id = PAGE_CUP_SELECT;
    static CourseId mIdxToCourseId[32]; //808ad320
    static const char cupTPLs[0x8][0x10]; //808AF8E0
    CupSelect()
        : Menu(0, 2, 3405, 2), mControlCount(0),
          mOnButtonClickHandler(this, &CupSelect::onButtonClick),
          mOnButtonSelectHandler(this, &CupSelect::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &CupSelect::onButtonDeselect),
          mOnBackPressHandler(this, &CupSelect::onBackPress),
          mOnStartPressHandler(this, &CupSelect::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //80627684
    ~CupSelect() override; //80842240 vtable 808d94e8
    void onInit() override; //0x28 80840efc
    void onActivate() override; //0x30 80841110
    void onDeactivate() override; //0x34 80841ff8
    void beforeEntranceAnimations() override; //0x38 80842020
    void beforeExitAnimations() override; //0x40 8084207c
    void afterControlUpdate() override; //0x4c 808414b8
    void onResume() override; //0x54 80841de4
    NW4R_UT_RTTI_DECL(CupSelect);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; //0x64  80841b4c
    int getActivePlayerBitfield() const override; //0x68 808421dc
    int getPlayerBitfield() const override; //0x6C 808421d4
    ManipulatorManager& getManipulatorManager() override; //0x70 808414b0
    UIControl* createExternalControl(u32 externControlId) override; //0x84 80841000
    UIControl* createControl(u32 controlId) override; //0x88 80841008
    void setButtonHandlers(PushButton& button) override; //0x8C 808421e4 8083716C

    void updateText(CtrlMenuCupSelectCup& ctrlMenuCupSelectCup, PushButton& cupButton, u32 hudSlotId); //80841614 updates tracklist and bottomtext if grandprix (with trophy and rank)
    void loadNextPage(CtrlMenuCupSelectCup& ctrlMenuCupSelectCup, PushButton& cupButton, u32 hudSlotId); //80841744
    void onTimeout(); //0x92 (course votes) 808420d8 ends page and loads
    void onButtonClick(PushButton& button, u32 hudSlotId); //808418e8 refers to back button
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //80841b50
    void onBackPress(u32 hudSlotId); //80841b54
    static CupSelect* getPageById(PageId id = PAGE_CUP_SELECT); //80840dec only ever used with id = cup select so it's here

    //for back button
    //onButtonClick    vtable = 0x808bd06c function = 808418e8
    //onButtonSelect   vtable = 0x808bd06c offset   = 0x64 call is virtual
    //onButtonDeselect vtable = 0x808bd06c function = 80841b50
    //onBackPress      vtable = 0x808bd060 function = 80841b54
    //onStartPress     vtable = 0x808bd060 offset   = 0x7c call is virtual
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<CupSelect, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<CupSelect, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<CupSelect, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<CupSelect, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<CupSelect, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0

    CtrlMenuCupSelectCup mCtrlMenuCupSelectCup; //0x6c4
    CtrlMenuCupSelectCourse mCtrlMenuCupSelectCourse; //0x1c90
    s32 mClickedCupId; //0x23d4
    u32 unk_0x23D8;
    f32 mFloat_0x23dc;
}; //total size 0x23e0
static_assert(sizeof(CupSelect) == 0x23e0);
}//namespace Pages

} // namespace UI
