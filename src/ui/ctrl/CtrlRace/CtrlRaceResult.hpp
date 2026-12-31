#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/CtrlRace/CtrlRaceResult.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>

namespace UI {

//! One row of the results board: position, character, name, and score or time.
class CtrlRaceResult : public LayoutUIControl {
public:
    CtrlRaceResult() {}
    NW4R_UT_RTTI_DECL(CtrlRaceResult); //807f64e8
    ~CtrlRaceResult() override {} //807f6490 vtable 808d3ee8
    void init() override; //0xc 807f5a4c
    void onUpdate() override; //0x1c 807f5a50
    const char* getTypeName() const override; //0x2c 807f4e5c
    virtual void load(); //0x3c 807f4e68, the variant depends on the row
    virtual bool isCounting(); //0x40 807f5f9c
    virtual const char* getControlName() const; //0x44 807f5f20

    void fill(u8 position, u8 playerId); //807f5fec, first place is position 1
    void fillCharacter(u8 playerId); //807f4fcc
    void fillController(u8 playerId); //807f51d4
    void fillName(u8 playerId); //807f52f4
    void clearName(); //807f5440
    void setCharacter(s32 characterId); //807f544c
    void fillScore(s32 score, u32 messageId); //807f56d4
    void addPoints(s32 points, bool hasSound); //807f579c
    void fillFinishTime(u8 playerId); //807f595c
    void highlightLocalPlayer(u32 playerId); //807f5d24
    void showOtherPlayer(u32 playerId); //807f5e2c

    void playAnimation(u32 groupId, u32 animation) {
        mAnimator.getAnimationGroupById(groupId).playAnimationAtFrame(animation, 0.0f);
    }

    u8 mRow; //0x174, 0 is the top one
    u8 unk_0x175[0x17c - 0x175];
    bool mHasSound; //0x17c
    bool mIsGain; //0x17d
    // The score counts up or down in tenths of a point.
    f32 mRemaining; //0x180
    f32 mStep; //0x184
    f32 mDisplayedScore; //0x188
    s32 mFinalScore; //0x18c
    u32 mScoreMessageId; //0x190
    u8 unk_0x194[4];
};
static_assert(sizeof(CtrlRaceResult) == 0x198);

} // namespace UI
