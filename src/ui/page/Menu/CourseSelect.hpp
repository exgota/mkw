#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/CourseSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/ctrl/Menu/CtrlMenuCourse.hpp>

namespace UI {

//_sinit_ at 80840dd8
namespace Pages {
class CourseSelect : public Menu { //ID 0x6F    
public:
    static const PageId id = PAGE_COURSE_SELECT;
    CourseSelect()
        : Menu(0, 2, 3405, 2), mControlCount(0),
          mOnButtonClickHandler(this, &CourseSelect::onButtonClick),
          mOnButtonSelectHandler(this, &CourseSelect::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &CourseSelect::onButtonDeselect),
          mOnBackPressHandler(this, &CourseSelect::onBackPress),
          mOnStartPressHandler(this, &CourseSelect::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //80627bd8
    ~CourseSelect() override; //80840ce0 vtable 808d9450
    void onInit() override; //0x28 808402f4
    void onActivate() override; //0x30 808404a0
    void onDeactivate() override; //0x34 80840b78
    void beforeEntranceAnimations() override; //0x38 808405c0
    void beforeExitAnimations() override; //0x40 80840b1c
    void afterControlUpdate() override; //0x4c 8084060c
    NW4R_UT_RTTI_DECL(CourseSelect);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; //0x64  80840aac
    int getActivePlayerBitfield() const override; //0x68 80840c7c
    int getPlayerBitfield() const override; //0x6C 80840c74
    ManipulatorManager& getManipulatorManager() override { return mControlsManipulatorManager; } //0x70 807e4f74
    UIControl* createExternalControl(u32 externControlId) override; //0x84 80840390
    UIControl* createControl(u32 controlId) override; //0x88 80840398
    void setButtonHandlers(PushButton& button) override; //0x8C 80840c84

    void onButtonClick(PushButton& button, u32 hudSlotId); //80840a44
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //80840ab0
    void onBackPress(u32 hudSlotId); //80840ab4
    void updateBottomText(CtrlMenuCourseSelectCourse& course, PushButton& button, u32 hudSlotId); //80840728
    void onTimeout(); //80840ba0 ends page and loads 0x92 (course votes)
    void loadNextPage(CtrlMenuCourseSelectCourse& control, PushButton& courseButton, u32 hudSlotId); //80840830
    static CourseSelect* getPageById(PageId id = PAGE_COURSE_SELECT); //808401e4
    //here the button refers to the back button as the course buttons are handled via extern controls
    //onButtonClick     vtable = 0x808bd054 function = 80840a44
    //onButtonSelect    vtable = 0x808bd054 offset   = 0x64 call is virtual
    //onButtonDeselect  vtable = 0x808bd054 function = 80840ab0
    //onBackPress       vtable = 0x808bd048 function = 80840ab4
    //onStartPress      vtable = 0x808bd048 offset   = 0x7c call is virtual Handler
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<CourseSelect, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<CourseSelect, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<CourseSelect, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<CourseSelect, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<CourseSelect, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0

    u32 unk_0x6C4;
    CtrlMenuCourseSelectCup mCtrlMenuCourseSelectCup; //0x6c8
    CtrlMenuCourseSelectCourse mCtrlMenuCourseSelectCourse; //0x149c
    bool unk_0x215c; //init at 0, set to 1 when a button is pressed
    u8 unk_0x215d[0x2160 - 0x215d];
}; //total size 0x2160
static_assert(sizeof(CourseSelect) == 0x2160);
}//namespace Pages

} // namespace UI
