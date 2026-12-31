#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/CtrlRace/CtrlRaceBattleSetPoint.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>

namespace UI {

//_sinit_ at 807edd98
class CtrlRaceBattleSetPoint : public LayoutUIControl {
public:
    NW4R_UT_RTTI_DECL(CtrlRaceBattleSetPoint);
    ~CtrlRaceBattleSetPoint() override {} //807ee1d8 vtable 808d3bd8
    void initSelf() override; //0x18 807edeb8
    const char* getTypeName() const override; //0x2c 807edd98

    void load(s32 team, s32 idx); //807edda4

    void playAnimation(u32 groupId, u32 animation) {
        mAnimator.getAnimationGroupById(groupId).playAnimationAtFrame(animation, 0.0f);
    }

    s32 mTeam; //0x174
    u8 unk_0x178[4];
    s32 mIdx; //0x17c
};
static_assert(sizeof(CtrlRaceBattleSetPoint) == 0x180);

} // namespace UI
