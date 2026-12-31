#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/CtrlRace/CtrlRaceWifi.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceBase.hpp>

namespace UI {

//_sinit_ at 807f9258
class CtrlRaceWifiStartMessage : public CtrlRaceBase {
public:
    NW4R_UT_RTTI_DECL(CtrlRaceWifiStartMessage);
    ~CtrlRaceWifiStartMessage() override {} //807f91f0 vtable 808d4110 
    void onUpdate() override; //0x1c 807f8c34
    const char* getTypeName() const override; //0x2c 807f8988
    void setPanePosition(f32 distance) override; //0x40 807f8be8
    nw4r::lyt::Pane* getPane() const override { return mTextBox; } //0x44 807f91e8
    bool isInactive() override; //0x48 807f8bd8 check if raceinfo is above countdown stage, in which case control is made invisible
    bool hasStarted() override; //0x4c 807f8ba4 checks raceinfo->timer //0x4c

    void load(u32 variant, u8 hudSlotId); //807f8994 variant = localPlayerCount except 3 where it's 4 gamemodeType determines the displayed message
    nw4r::lyt::Pane* mTextBox;
    u32 unk_0x19c;

}; //total size 0x1a0
class CtrlRaceWifiFinishMessage : public CtrlRaceBase {
public:
    NW4R_UT_RTTI_DECL(CtrlRaceWifiFinishMessage);
    ~CtrlRaceWifiFinishMessage() override {} //807f9180 vtable 808d40c0
    void onUpdate() override; //0x1c 807f8f8c
    const char* getTypeName() const override; //0x2c 807f8c44
    void setPanePosition(f32 distance) override; //0x40 807f8d90
    nw4r::lyt::Pane* getPane() const override { return mTextBox; } //0x44 807f9178
    bool isInactive() override; //0x48 807f8d88 check if raceinfo is above countdown stage, in which case control is made invisible
    bool hasStarted() override; //0x4c 807f8d08 checks raceinfo->timer //0x4c
    void load(u32 variant, u8 hudSlotId); //807f8c54
    nw4r::lyt::Pane* mTextBox;
    u32 mMessageId; //0x19c
}; //total size 0x1a0

//update pause position calls 807f8bd8 to make the state disappear
class CtrlRaceWaitSymbol : public CtrlRaceBase {
public:
    NW4R_UT_RTTI_DECL(CtrlRaceWaitSymbol);
    ~CtrlRaceWaitSymbol() override {} //807f9110 vtable 808d4070
    void onUpdate() override; //0x1c 807f90f8
    const char* getTypeName() const override; //0x2c 807f8f9c
    void setPanePosition(f32 distance) override; //0x40 807f90ac
    nw4r::lyt::Pane* getPane() const override { return mPartsNull; } //0x44 807f9108
    bool isInactive() override; //0x48 807f909c check if raceinfo is above countdown stage, in which case control is made invisible
    bool hasStarted() override; //0x4c 807f9068 checks raceinfo->timer //0x4c
    nw4r::lyt::Pane* mPartsNull; //0x198
    u32 unk_0x19c;
    void load(u32 r4, u8 hudSlotId); //807f8fac r4 not used
};

} // namespace UI
