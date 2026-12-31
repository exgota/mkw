#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/System/DpdPointer.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/page/System/System.hpp>

namespace UI {

//_sinit_ at 805c9750

namespace Pages {
class DpdPointer;
}

class DpdPointerControl : public LayoutUIControl {
public:
    DpdPointerControl(); //805c89c4
    ~DpdPointerControl() override; //805c8a08 vtable 808b8164
    void initSelf() override; //0x18 805c8d6c
    void onUpdate() override; //0x1c 805c8ebc
    NW4R_UT_RTTI_DECL(DpdPointerControl);
    const char* getTypeName() const override; //0x2c 805c89b8
    void load(u8 idx); //805c8a60
    u8 mIdx; //0x174
    u8 padding[3];
    nw4r::lyt::Pane* mPointNull_1; //0x178
    nw4r::lyt::Pane* mYajirushi; //0x17c
    nw4r::lyt::Pane* mYajirushiSha; //0x180
    nw4r::lyt::Pane* mIndicatorNull; //0x184
    nw4r::lyt::Pane* mLocusRoot; //0x188
    nw4r::lyt::Pane* mLocus0x[15]; //0x18c
    Pages::DpdPointer* mParentPage; //0x1c8
    EGG::Effect* mRkCursor; //0x1cc
    EGG::Vector2f mPosition; //0x1d0
    f32 mAngle; //0x1d8
}; //0x1dc

namespace Pages {
class DpdPointer : public System {
public:
    DpdPointer(); //805c9534
    ~DpdPointer() override; //805c9598 vtable 808b80f8
    const char* getTypeName() const override; //0xC 805c972c
    void onInit() override; //0x28 805c960c
    void onActivate() override; //0x30 805c9698
    void beforeControlUpdate() override; //0x48 805c96a4
    NW4R_UT_RTTI_DECL(DpdPointer);
    bool checkForConditions() override; //0x64 805c970c
    bool isVisible() override; //0x68 805c9724
    DpdPointerControl mControls[4]; //0x44 1 per local player
    ManipulatorManager* mManipulatorManager; //0x7b4
}; //0x7b8
static_assert(sizeof(DpdPointer) == 0x7b8);
}//namespace Pages

} // namespace UI
