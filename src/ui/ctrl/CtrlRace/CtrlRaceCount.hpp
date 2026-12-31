#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/CtrlRace/CtrlRaceCount.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceBase.hpp>

namespace UI {

//_sinit_ at 807ee474
class CtrlRaceCount : public CtrlRaceBase { //FINISH//YOU LOSE etc..
public:

    NW4R_UT_RTTI_DECL(CtrlRaceCount);
    ~CtrlRaceCount() override {} //807ee40c vtable 808d3c18
    void init() override; //0xc 807ee30c
    void onUpdate() override; //0x1c 807ee358
    const char* getTypeName() const override; //0x2c 807ee250
    virtual void load(const char* ctrName, const char* variant); //807ee25c
    virtual void fadeIn(); //807ee3d4 plays fadein animation (idx 1)
    virtual bool isFadingIn(); //807ee39c
}; //total size 0x198

} // namespace UI
