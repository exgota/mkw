#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/Menu/CtrlMenuMachineGraph.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>

namespace UI {

//! The menu's statistics of one character or vehicle.
struct MachineStats {
    static const s32 COUNT = 7;

    s16 mValues[COUNT];
};
static_assert(sizeof(MachineStats) == 0xe);

//! One statistic's bar.
class MachineAbility : public LayoutUIControl { //somehow, get class name isn't changed
public:
    MachineAbility() {} //807e7d88
    ~MachineAbility() override {} //807e7dc4 vtable 808d345c
    void initSelf() override; //807e7f44
    nw4r::lyt::Pane* mAbilityGraphPane;
    u32 mHudSlotId;
}; //total size 0x17C

//_sinit_ at 807e8124
class CtrlMenuMachineGraph : public LayoutUIControl {
public:
    CtrlMenuMachineGraph() {} //80627338
    ~CtrlMenuMachineGraph() override {} //80627374 vtable 808d3420
    void initSelf() override; //807e7e1c
    NW4R_UT_RTTI_DECL(CtrlMenuMachineGraph);
    const char* getTypeName() const override; //0x2c 807e7a2c
    void load(s32 statsCountPerKart, u32 hudSlotId, BOOL isMultiplayer); //807e7a38
    void showStats(s32 character, s32 vehicle); //807e7e20
    MachineAbility* mAbilityArray; //0x174 of size statsCountPerKart
    const MachineStats** mCharacterStats; //0x178 [27]
    const MachineStats** mVehicleStats; //0x17c [36]
    s32 mStatsCountPerKart; //0x180
}; //total size 0x184

} // namespace UI
