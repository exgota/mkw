#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/Menu/CtrlMenuPressStart.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>

namespace UI {

//_sinit_ at 807e9d9c
class CtrlMenuPressStart : public LayoutUIControl {
public:
    //no ctor
    ~CtrlMenuPressStart() override {} //8063aa8c vtable 808d3798
    void initSelf() override; //0x18 807e9c50
    void onUpdate() override; //0x1c 807e9ccc
    NW4R_UT_RTTI_DECL(CtrlMenuPressStart);
    const char* getTypeName() const override; //0x2c 807e9c44
    void load(); //807e9cd0
}; //total size 0x174
static_assert(sizeof(CtrlMenuPressStart) == 0x174);

} // namespace UI
