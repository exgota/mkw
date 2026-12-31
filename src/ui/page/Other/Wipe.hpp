#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/Wipe.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>

namespace UI {

//_sinit_ at 806522dc
class WipeControl : public LayoutUIControl {
public:
    WipeControl(); //80651c0c
    ~WipeControl() override; //80651c48
    void initSelf() override; //0x18 80651d54
    void onUpdate() override; //0x1c 80651d8c
    NW4R_UT_RTTI_DECL(WipeControl);
    const char* getTypeName() const override; //0x2c 80651c00
    void load(u32 hudId, u32 localPlayerCount); //80651ca0
    u32 mIdx; //0x174
}; //0x178

namespace Pages {
class Wipe : public Page { //ID 0x3a respawn fade out/fade in
public:
    static const PageId id = PAGE_WIPE;
    Wipe(); //80651e80
    ~Wipe() override; //80651eec vtable 808c0710
    void onInit() override; //0x28 80651f78
    NW4R_UT_RTTI_DECL(Wipe);

    WipeControl mWipeControls[4]; //0x44
    LayoutUIControl mPartitionLine; //0x624
    ManipulatorManager mManipulatorManager; //0x798
}; //total size 0x7a8
static_assert(sizeof(Wipe) == 0x7A8);
}//namespace Pages

} // namespace UI
