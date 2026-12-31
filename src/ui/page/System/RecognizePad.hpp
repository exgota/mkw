#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/System/RecognizePad.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/page/System/System.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/ctrl/PadControl.hpp>

namespace UI {

namespace Pages {
class RecognizePad : public System {
public:

    RecognizePad(); //8061bffc always inlined
    ~RecognizePad() override; //8061c058 vtable 808bb594
    void onInit() override; //0x28 8061c0d8
    void onActivate() override; //0x30 8061c1c0
    void onDeactivate() override; //0x34 8061c288
    void beforeEntranceAnimations() override; //0x38 8061c384
    void afterExitAnimations() override; //0x44 8061c3c8
    void afterControlUpdate() override; //0x4c 8061c2e4
    NW4R_UT_RTTI_DECL(RecognizePad);
    bool checkForConditions() override; //0x64 8061c40c checks if controller has been disconnected obviously
    bool isVisible() override; //0x68 8061c518
    PadControl padControl; //0x44
    RecognizePadWindow mRecognizePadWindow; //0x1c8
    BlackBackControlForMessage mBackground; //0x33c
    s32 mHudSlotId; //0x4b0
    bool mIsMultiplayer; //0x4b4
    u8 padding[3];
    s32 padID; //0x4b8
    s32 unk_0x4bc; //type? setting it to 4 auto clicks A
};//total size 0x4c0
static_assert(sizeof(RecognizePad) == 0x4c0);

class RecognizePadMenu : public RecognizePad {
public:
    RecognizePadMenu(); //8061c53c
    ~RecognizePadMenu() override; //8061c5a4 vtable 808bb528
    const char* getTypeName() const override; //8061d1c8 0xc
    bool isDVDEnabled() override; //8061c86c 0x18
    void beforeEntranceAnimations() override; //0x38 8061c628
    void afterEntranceAnimations() override; //0x3c 8061c720
    void beforeExitAnimations() override; //0x40 8061c76c
    void afterExitAnimations() override; //0x44 8061c780
    void beforeControlUpdate() override; //0x48 8061c7c4
    NW4R_UT_RTTI_DECL(RecognizePadMenu);
}; //0x4c0

//! The version for races on one console.
class RecognizePadLocalRace : public RecognizePad {
public:
    RecognizePadLocalRace(); //8061c880
    ~RecognizePadLocalRace() override; //8061c8e8
    const char* getTypeName() const override; //8061d1b0
    NW4R_UT_RTTI_DECL(RecognizePadLocalRace);
};

//! The version for online races.
class RecognizePadWifiRace : public RecognizePad {
public:
    RecognizePadWifiRace(); //8061cd40
    ~RecognizePadWifiRace() override; //8061cda8
    const char* getTypeName() const override; //8061d198
    NW4R_UT_RTTI_DECL(RecognizePadWifiRace);
};
}//namespace Pages

} // namespace UI
