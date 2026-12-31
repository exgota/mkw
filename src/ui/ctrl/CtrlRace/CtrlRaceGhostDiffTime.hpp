#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/CtrlRace/CtrlRaceGhostDiffTime.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceBase.hpp>

namespace UI {

//_sinit_ at 807eea20
class CtrlRaceGhostDiffTime : public CtrlRaceBase {
public:
    NW4R_UT_RTTI_DECL(CtrlRaceGhostDiffTime);
    ~CtrlRaceGhostDiffTime() override {} //807ee990 vtable 808d3c78
    void init() override; //0xc 807ee494
    void onUpdate() override; //0x1c 807ee548
    const char* getTypeName() const override; //0x2c 807ee488
    void load(const char* variant); //807ee8e0
    static Timer addTimers(const Timer& first, const Timer& second); //807ee7c0
    static Timer subtractTimers(const Timer& minuend, const Timer& subtrahend); //807ee860 2 - 1

    u8 unk_0x198;
    u8 mMaxLap; //0x199
    u8 padding4[2];
    System::GhostFile mGhostFile; //0x19c
    Timer mPlayerTime; //0x274 time at the last completed lap
    Timer mGhostTime; //0x280
}; //total size 0x28c
static_assert(sizeof(CtrlRaceGhostDiffTime) == 0x28c);

} // namespace UI
