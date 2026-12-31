#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/Suggest60Hz.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/ctrl/PushButton.hpp>

namespace UI {

//_sinit_ at 
namespace Pages {

class Suggest60Hz : public Page { //ID 0x2 background page that manages the section of the same name
public:
    static const PageId id = PAGE_HZ60_SUGGESTION;
    Suggest60Hz(); //806376e8
    ~Suggest60Hz() override; //80637734 vtable 808be9f0
    void onInit() override; //0x28 806377a8
    void onActivate() override; //0x30 80637850 
    void afterControlUpdate() override; //0x4c 8063789c
    NW4R_UT_RTTI_DECL(Suggest60Hz);
    int isHomeMenuWorking() const override { return 2; } //0x14 80637954

    ManipulatorManager mManipulatorManager; //0x44
    LayoutUIControl mHzSuggestion; //0x54
    bool mHasAController; //0x1c8
    u8 padding[3];
}; //0x1cc
static_assert(sizeof(Suggest60Hz) == 0x1cc);

}//namespace Pages

} // namespace UI
