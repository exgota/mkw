#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/CtrlRace/CtrlRaceRankNum.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceBase.hpp>

namespace UI {

//_sinit_ at 807f4e48
class CtrlRaceRankNum : public CtrlRaceBase { //position tracker
public:
    NW4R_UT_RTTI_DECL(CtrlRaceRankNum);
    ~CtrlRaceRankNum() override {} //807f4de0 vtable 808d3e98
    void init() override; //0xc 807f48fc
    void onUpdate() override; //0x1c 807f4a08
    const char* getTypeName() const override; //0x2c 807f48f0
    bool isInactive() override; //0x48 807f4d40

    void load(const char* variant, u8 hudSlotId); //807f4bb4
    u8 mPosition; //0x198 the one on display
    s32 mPlayerId; //0x19c
    nw4r::lyt::Pane* mPositionPane; //0x1a0
};
static_assert(sizeof(CtrlRaceRankNum) == 0x1a4);

} // namespace UI
