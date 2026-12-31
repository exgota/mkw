#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/RaceIntro.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>

namespace UI {

namespace Pages {
//_sinit_ at 808556d0
class RaceIntro : public Page { //ID 0x8, also ID 0x7 ID 0x9 ID 0xa ID 0xb
public:
    static const PageId id = PAGE_VS_INTRO;
    RaceIntro() {} //80624690
    ~RaceIntro() override; //80855644 vtable 808da568
    void onInit() override; //80855200
    NW4R_UT_RTTI_DECL(RaceIntro);
    LayoutUIControl mTrackName; //0x44
    LayoutUIControl mTitleText; //0x1b8 cup_name brlyt, "VS Race - 1 of 16"
    ManipulatorManager mManipulatorManager; //0x32c
}; //0x33c
static_assert(sizeof(RaceIntro) == 0x33c);
}//namespace Pages

} // namespace UI
