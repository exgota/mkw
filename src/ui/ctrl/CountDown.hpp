#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/CountDown.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>

namespace UI {

//_sinit_ at 805c4754
struct CountDown {
    CountDown(); //805c3bcc
    ~CountDown(); //805c3bec
    void setInitial(f32 countdown); //805c3c2c seconds
    void update(); //805c3c44
    bool isFinished() const { return mCountdown <= 0.0f; }
    f32 mCountdown;
    static const f32 FRAME_TIME;
    bool mIsActive;
    u8 unk_0x5[3];
    s32 mSeconds; // set for one frame when a new second starts, otherwise -1
};//total size 0xC

class CountDownTimerControl : public LayoutUIControl {
public:
    CountDownTimerControl(); //805C3CD4
    ~CountDownTimerControl() override; //805c3d18 808b7dc0
    void initSelf() override; //0x18 805c3dfc
    void onUpdate() override; //0x1c 805c407c
    NW4R_UT_RTTI_DECL(CountDownTimerControl);
    const char* getTypeName() const override; //0x2c 805c3cc8
    void load(CountDown& countdown); //805c3d70
    void fadeIn(); //805c4380
    void fadeOut(); //805c4430
    void updateDigits(); //805c44e0
    void setDigit(u32 groupId, f32 value);
    CountDown* mCountdown; //0x174
    bool mIsTimerDone;
    u8 unk_0x179[0x17C - 0x179];
}; //total size 0x17C
static_assert(sizeof(CountDownTimerControl) == 0x17c);

} // namespace UI
