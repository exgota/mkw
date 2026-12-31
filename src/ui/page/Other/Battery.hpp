#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/Battery.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/page/System/RecognizePad.hpp>

namespace UI {

//_sinit_ at 805c3bb0
namespace Pages {

class BatteryMgr : public Page { //ID 0x55
public:
    static const PageId id = PAGE_BATTERY_MGR;
    BatteryMgr(); //805c35f8
    ~BatteryMgr() override; //805c363c vtable 808b7d5c
    void onInit() override; //0x28 805c36a4
    void onActivate() override; //0x30 805c3700   
    void beforeEntranceAnimations() override; //0x38 805c374c
    void afterEntranceAnimations() override; //0x3c 805c3750
    void beforeExitAnimations() override; //0x40 805c3754
    void afterControlUpdate() override; //0x4c 805c3758
    NW4R_UT_RTTI_DECL(BatteryMgr);
    PageId getNextPage() const override { return mNextPage; } //0x10 805c3b6c
    ManipulatorManager mManipulatorManager; //0x44
    PageId mNextPage;
}; //total size 0x58
static_assert(sizeof(BatteryMgr) == 0x58);

class LowBattery : public Page { //ID 0x56
public:
    static const PageId id = PAGE_LOW_BATTERY;
    LowBattery(); //805c37e0
    ~LowBattery() override; //805c3874 vtable 808b7cec
    void onInit() override; //0x28 805c3900
    void onActivate() override; //0x30 805c3a28 updates controller's battery field
    void beforeEntranceAnimations() override; //0x38 805c3ad8
    void afterExitAnimations() override; //0x44 805c3b1c
    void afterControlUpdate() override; //0x4c 805c3a8c
    NW4R_UT_RTTI_DECL(LowBattery);
    void onClick(u32 hudSlotId); //805c3ac4
    PtmfHolder_1A<LowBattery, void, u32> mOnClickHandler; //0x44 805c3ac4
    PageManipulatorManager mManipulatorManager; //0x58
    PadControl mPadControl; //0x19c
    RecognizePadWindow mRecognizePadWindow; //0x320
    BlackBackControlForMessage mBackground; //0x494
    bool mIsClicked; //0x608
};
static_assert(sizeof(LowBattery) == 0x60c);

}//namespace pages

} // namespace UI
