#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/BackModel.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/ModelControl.hpp>

namespace UI {

//_sinit_ at 805fb80c
namespace Pages {
class BackModel : public Page { //ID 0x5c
public:
    static const PageId id = PAGE_BACKMODEL;
    BackModel(); //805fb5bc
    ~BackModel() override; //805fb610 vtable 808b9ffc
    void onInit() override; //0x28 805fb690
    NW4R_UT_RTTI_DECL(BackModel);
    ManipulatorManager mManager; //0x44
    LayoutUIControl mBg; //0x54
    BackGroundModelControl mBackgroundModel; //0x1c8
}; //total size 0x348
static_assert(sizeof(BackModel) == 0x348);
}//namespace Pages

} // namespace UI
