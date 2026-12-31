#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/EmptyPage.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>

namespace UI {

namespace Pages {
class Empty : public Page {
public:
    Empty(); //805c9774
    ~Empty() override; //805c97b8 vtable 808b81b8
    void onInit() override; //805c9820
    void beforeEntranceAnimations() override; //0x38 805c9890
    void beforeExitAnimations() override; //0x40 805c988c
    ManipulatorManager mManipulatorManager;
}; //0x54
static_assert(sizeof(Empty) == 0x54);
}//namespace Pages

} // namespace UI
