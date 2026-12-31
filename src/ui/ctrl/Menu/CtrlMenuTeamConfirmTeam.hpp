#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/Menu/CtrlMenuTeamConfirmTeam.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>

namespace UI {

//_sinit_ at 807ea24c
class CtrlMenuTeamConfirmTeam : public LayoutUIControl {
public:
    CtrlMenuTeamConfirmTeam() {} //80628ab4
    ~CtrlMenuTeamConfirmTeam() override {} //80628b10 vtable 808d37d8
    void initSelf() override; //0x18 807e9f5c
    NW4R_UT_RTTI_DECL(CtrlMenuTeamConfirmTeam);
    const char* getTypeName() const override; //0x2c 807e9db0
    void load(s32 team); //807e9dc0
    s32 mTeam; //1 red, 0 blue
    LayoutUIControl mPlayerElements[6];
}; //0xa30
static_assert(sizeof(CtrlMenuTeamConfirmTeam) == 0xa30);

} // namespace UI
