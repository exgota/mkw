#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/TTSplits.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceTime.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceCount.hpp>

namespace UI {

//_sinit_TTSplitsPAGE_cpp; //80856264
namespace Pages {
class TTSplits : public Page { //ID 0x2D
public:
    static const PageId id = PAGE_TT_SPLITS;
    TTSplits(); //808556e4
    ~TTSplits() override; //80855864 vtable 808da5dc
    PageId getNextPage() const override; //0x10 808561dc
    void onInit() override; //0x28 80855924
    void beforeEntranceAnimations() override; //0x38 80855b30
    void beforeExitAnimations() override; //0x40 8085616c
    void afterControlUpdate() override; //0x4c 80855adc
    NW4R_UT_RTTI_DECL(TTSplits);
    void unload(); //80855854 inlined
    static void triggerAction(PtmfHolderBase_1A<void, u32>& triggeredHandler, u32 hudSlotId); //80856234
    CtrlRaceTime** mCtrlRaceTimeArray; //size splitsRowCount
    u8 mSplitsRowCount; //0x48, lap count + 1 for total time
    u8 unk_0x49[3]; //padding
    u32 mMaxActiveFrames; //0x4C set to 600, frames until timeout
    PtmfHolder_1A<TTSplits, void, u32> mOnClickHandler; //0x50 80855854 HandleClick
    PageManipulatorManager mManipulatorManager; //0x64
    Timer mTimers[4]; //0x1A8 total time + up to 3 lap splits
    CtrlRaceCount mCtrlRaceCount; //0x1D8 NEW RECORD
    LayoutUIControl mSavedGhostMessage; //0x370, live_message brctr
};
static_assert(sizeof(TTSplits) == 0x4e4);
}//namespace Pages

} // namespace UI
