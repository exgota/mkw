#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/CtrlRace/CtrlRaceLap.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceBase.hpp>

namespace UI {

//_sinit_ at 807ef9e4
class CtrlRaceLap : public CtrlRaceBase {
public:
    NW4R_UT_RTTI_DECL(CtrlRaceLap);
    ~CtrlRaceLap() override {} //807ef97c vtable 808d3d18
    void init() override; //807ef6e8
    void onUpdate() override; //807ef810
    const char* getTypeName() const override; //807ef6dc
    void load(const char* variant, u8 hudSlotId); //807ef8d0
    u8 mMaxLap;
    u8 padding[3];
}; //0x19c
static_assert(sizeof(CtrlRaceLap) == 0x19c);

} // namespace UI
