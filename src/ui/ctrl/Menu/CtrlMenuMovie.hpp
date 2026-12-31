#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/Menu/CtrlMenuMovie.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/ctrl/PushButton.hpp>

namespace UI {

namespace Pages {
class Menu;
}

//_sinit_ at 807e917c
class CtrlMenuMovieHandler {
public:
    CtrlMenuMovieHandler() : mIsHidden(false), mDelay(0) {}
    virtual ~CtrlMenuMovieHandler() {} //80627a40 vable 808D3608 
    virtual void toggle(bool hide, u32 delay); //807e8138
    virtual u8 getMovieCount() const = 0;
    virtual const char** getPaneNames() const = 0;
    static BOOL isMirror(); //807e8188
    nw4r::lyt::Pane** mPanes; //0x4
    Pages::Menu* mParentPage; //0x8
    bool mIsHidden; //0xC
    u8 padding[3];
    u32 mDelay; //0x10 in frames, until it appears
    nw4r::math::VEC2* mScales; //0x14 size movie count
}; //total size 0x18
static_assert(sizeof(CtrlMenuMovieHandler) == 0x18);

class CtrlMenuMovieButton : public CtrlMenuMovieHandler, public PushButton {
public:
    CtrlMenuMovieButton() {};
    ~CtrlMenuMovieButton() override {} //806280d4 vtable 808d3590 for Movie
    u8 getMovieCount() const override { return 1; } //807e2520
    const char** getPaneNames() const override; //807e82d0
    NW4R_UT_RTTI_DECL(CtrlMenuMovieButton);
    const char* getTypeName() const override; //0x2c thunk 807e91ac function 807e82f4
    void onLoad() override; //0x3c thunk 807e257c function 807e8300
    void onUpdate() override; //0x1c thunk 807e256c function 807e8698
    void initSelf() override; //0x18 thunk 807e2574 function 807e84ac

}; //total size 0x26C
static_assert(sizeof(CtrlMenuMovieButton) == 0x26c);

class CtrlMenuSingleTopMovieButton : public CtrlMenuMovieHandler, public PushButton {
public:
    ~CtrlMenuSingleTopMovieButton() override {} //807e9114 vtable 808d3518 for thp
    u8 getMovieCount() const override; //807e8954
    const char** getPaneNames() const override; //807e82e8
    NW4R_UT_RTTI_DECL(CtrlMenuSingleTopMovieButton);
    const char* getTypeName() const override; //0x2c thunk 807e91dc function 807e879c
    void onLoad() override; //0x3c thunk 807e91cc function 807e87ac
    void onUpdate() override; //0x1c thunk 807e91bc function 807e8b48
    void initSelf() override; //0x18 thunk 807e91c4 function 807e895c
}; //total size 0x26c
static_assert(sizeof(CtrlMenuSingleTopMovieButton) == 0x26c);

class CtrlMenuMovieLayout : public CtrlMenuMovieHandler, public LayoutUIControl {
public:
    //no ctor
    ~CtrlMenuMovieLayout() override {} //80627a80 808d34b0 for thp part
    u8 getMovieCount() const override; //807e8e04
    const char** getPaneNames() const override; //807e82dc
    NW4R_UT_RTTI_DECL(CtrlMenuMovieLayout);
    const char* getTypeName() const override; //0x2c thunk 807e9204 function 807e8c4c
    void load(); //807e8c5c
    void onUpdate() override; //0x1c thunk 807e91ec function 807e8ff8
    void initSelf() override; //0x18 thunk 807e91f4 function 807e8e0c
}; //total size 0x18C
static_assert(sizeof(CtrlMenuMovieLayout) == 0x18c);

} // namespace UI
