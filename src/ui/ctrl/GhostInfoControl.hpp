#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/GhostInfoControl.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>

namespace UI {

//_sinit_ at 805e2f4c
class GhostInfoControl : public LayoutUIControl {
public:
    GhostInfoControl(); //805e274c
    ~GhostInfoControl() override; //805e27dc vtable 808b92c0
    void initSelf() override; //0x18 805e2964
    void onUpdate() override; //0x1c 805e2968
    NW4R_UT_RTTI_DECL(GhostInfoControl); //0x28 805e2f40
    const char* getTypeName() const override; //0x2c 805e2740
    void load(const char* variantName); //805e2844
    void updateInfo(const GhostData& data, bool isNew); //805e296c
    void clearInfo(); //805e2c80
    //! Shows a ghost and slides the control in.
    void slideIn(const GhostData& data, bool isNew, bool fromRight); //805e2d40
    void slideOut(bool toLeft); //805e2da0
    void playDelete(); //805e2df0
    void playSend(); //805e2e28
    void show(); //805e2e60
    void hide(); //805e2e98
    bool isShown() const; //805e2ed0
    bool isHidden() const; //805e2f08

    MiiGroup mMiiGroup; //0x174
    u8 unk_0x20C[0x230 - 0x20c];
    //Everything from here on is set by the constructor and not used by the control.
    u32 unk_0x230;
    u32 unk_0x234;
    u16 unk_0x238;
    u16 unk_0x23A;
    f32 unk_0x23C;
    f32 unk_0x240;
    u16 unk_0x244;
    u16 unk_0x246;
    u32 unk_0x248_0 : 9;
    u32 unk_0x248_9 : 3; //set to 1
    volatile u32 unk_0x248_12 : 1; //set to 1. The constructor writes the word once more after this than it needs to, hence volatile.
    u32 unk_0x248_13 : 6;
    u32 unk_0x248_19 : 13;
}; //total size 0x24C
static_assert(sizeof(GhostInfoControl) == 0x24C);

} // namespace UI
