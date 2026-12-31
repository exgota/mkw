#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/WheelOnlyComp.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>

namespace UI {

//_sinit_ at 805d1e60
namespace Pages {

class HandleDisplayControl : public LayoutUIControl {
public:
    HandleDisplayControl(); //805d1894 inlined
    ~HandleDisplayControl() override; //805d18d0 vtable 808b8884
    void initSelf() override; //0x18 805d1a0c
    NW4R_UT_RTTI_DECL(HandleDisplayControl);
    const char* getTypeName() const override; //0x2c 805d1888

    void load(); //805d1928
};

class WheelOnlyComp : public Page { //ID 0xBA
public:
    static const PageId id = PAGE_COMPETITION_FOR_WHEEL_ONLY;
    WheelOnlyComp(); //805d1ab8
    ~WheelOnlyComp() override; //805d1b24 vtable 808b8820
    void onInit() override; //0x28 805d1ba8
    void onActivate() override; //0x30 805d1cd0 resets pad
    void afterEntranceAnimations() override; //0x3c 805d1ce4 requests wheel
    void afterControlUpdate() override; //0x4c 805d1cf8
    NW4R_UT_RTTI_DECL(WheelOnlyComp);

    ManipulatorManager mManipulatorManager; //0x44
    LayoutUIControl mForceHandleWindow; //0x54 message window "this comp is for wii wheels only"
    HandleDisplayControl mHandleDisplayControl; //0x1c8 forceHandle.brctr in MenuOther/pad_recognize/ctrl the animated wheel

}; //0x33c

}//namespace pages

} // namespace UI
