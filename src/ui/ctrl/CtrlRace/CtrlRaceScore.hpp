#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/CtrlRace/CtrlRaceScore.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceBase.hpp>

namespace UI {

//_sinit_ at 807f7bb0

class CtrlRaceScore : public CtrlRaceBase { //https://imgur.com/6vAMhch "+5" in this screenshot
public:
    NW4R_UT_RTTI_DECL(CtrlRaceScore);
    ~CtrlRaceScore() override {} //807f7b48 vtable 808d3fc0
    void initSelf() override; //0x18 807f76f8
    void onUpdate() override; //0x1c 807f784c
    const char* getTypeName() const override; //0x2c 807f76ec
    void load(); //807f7914
    void setMessage(int score); //807f7970

    s32 mMessageId; //0x198 depends on the number of digits
    s32 mScore; //0x19c
    s32 mMaxScore; //0x1a0
};
static_assert(sizeof(CtrlRaceScore) == 0x1a4);

} // namespace UI
