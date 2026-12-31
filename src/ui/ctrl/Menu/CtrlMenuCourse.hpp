#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/Menu/CtrlMenuCourse.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/ctrl/Menu/CtrlMenuMovie.hpp>

namespace UI {

//_sinit_ at 807e5628
class CtrlMenuCourseSelectCupSub : public LayoutUIControl {
public:
    CtrlMenuCourseSelectCupSub() {} //80627f6c
    ~CtrlMenuCourseSelectCupSub() override {} //80627fa8 vtable 808d31b8
    void initSelf() override; //807e47c8
    void onUpdate() override; //807e4864
    NW4R_UT_RTTI_DECL(CtrlMenuCourseSelectCupSub);
    const char* getTypeName() const override; //807e4410
    virtual void setRelativePosition(const Element& parentPosition); //807e4744
    f32 mSelectFrame; //0x174 how far the icon has moved to its place, 0 to 300
    nw4r::lyt::Pane* mRootNull; //0x178
    EGG::Vector3f mRelativePosition; //0x17C relative to parent
    bool mSelected; //0x188
    bool mIsLeaving; //0x189 the icon moves back
}; //total size 0x18c
static_assert(sizeof(CtrlMenuCourseSelectCupSub) == 0x18c);

class CtrlMenuCourseSelectCup : public LayoutUIControl {
public:
    //ctor inlined
    ~CtrlMenuCourseSelectCup() override {} //80628000 vtable 808d3178
    void initSelf() override; //807e45c0 0x18
    NW4R_UT_RTTI_DECL(CtrlMenuCourseSelectCup);
    const char* getTypeName() const override; //0x2c 807e441c
    void load(); //807e444c
    CtrlMenuCourseSelectCupSub mCupIcons[8]; //0x174 <=> 0x83c cup icons after clicking the cup (above the 4 tracks)
};  //total 0xDD4
static_assert(sizeof(CtrlMenuCourseSelectCup) == 0xdd4);

class CourseButton : public CtrlMenuMovieButton {
public:
    CourseButton() {} //80628074
    ~CourseButton() override {} //80628130 vtable 808d3100 for CtrlMenuMovieHandler

    NW4R_UT_RTTI_DECL(CourseButton);
    const char* getTypeName() const override; //0x2c thunk 807e565c function 807e443c
}; //total size 0x26C
static_assert(sizeof(CourseButton) == 0x26c);

class CtrlMenuCourseSelectCourse : public LayoutUIControl { //layoutUIControl are coursebutton in the ptmfholder
public:
    CtrlMenuCourseSelectCourse()
        : mOnCourseButtonClickHandler(this, &CtrlMenuCourseSelectCourse::onCourseButtonClick),
          mOnCourseButtonSelectkHandler(this, &CtrlMenuCourseSelectCourse::onCourseButtonSelect) {}
    ~CtrlMenuCourseSelectCourse() override {} //80628190 vtable 808d30c0
    void initSelf() override; //807e5118 0x18
    NW4R_UT_RTTI_DECL(CtrlMenuCourseSelectCourse);
    const char* getTypeName() const override; //0x2c 807e442c
    void onCourseButtonClick(PushButton& courseButton, u32 hudSlotId); //807e5434
    void onCourseButtonSelect(PushButton& courseButton, u32 hudSlotId); //807e548c
    void load(u32 localPlayerBitfield, bool r8); //807e4f7c same as pushbutton's load r8
    CourseButton mCourseButtons[4]; //0x174 <=> 0x1610
    LayoutUIControl mControl; //0xb24 <=> 0x1FC0 no idea
    PtmfHolder_2A<CtrlMenuCourseSelectCourse, void, PushButton&, u32> mOnCourseButtonClickHandler;  //0xC98 <=> 0x2134 vtable 808bd090 807e5434
    PtmfHolder_2A<CtrlMenuCourseSelectCourse, void, PushButton&, u32> mOnCourseButtonSelectkHandler; //0xCAC <=> 0x2148 vtable 808bd090 807e548c
}; //total size 0xCC0
static_assert(sizeof(CtrlMenuCourseSelectCourse) == 0xcc0);

} // namespace UI
