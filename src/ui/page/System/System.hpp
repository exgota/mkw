#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/System/System.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>

namespace UI {

namespace Pages {
class System : public Page { //name from vtable of recognizepad which has strings
public:
    System(); //80602d2c
    ~System() override; //80602dc0 vtable 808ba554
    void changeSectionBySceneChange(SectionId sectionId, u32 animDirection, f32 delay); //0x1c 805c9720
    void changeSectionByReinit(); //0x20 805c971c
    Page* addPageLayer(PageId id, u32 animDirection) override; //0x24 805c9714
    virtual bool checkForConditions(); //0x64 80602eec the page is loaded if it returns true; checks for conditions specific to the page
    virtual bool isVisible(); //0x68 805c9724
    void getAnimDelay() const; //806028cc
    void setup(); //80602e54
}; //0x44
}

} // namespace UI
