#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/CtrlRace/CtrlRaceBase.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>

namespace UI {

//! Base class of everything on the race HUD. It slides the control off screen
//! while the race is paused.
class CtrlRaceBase : public LayoutUIControl {
public:
    enum SlideState {
        SLIDE_STATE_SLIDING_OUT = 0,
        SLIDE_STATE_HIDDEN = 1,
        SLIDE_STATE_SLIDING_IN = 2,
        SLIDE_STATE_SHOWN = 3
    };

    NW4R_UT_RTTI_DECL(CtrlRaceBase); //807ec8ec
    ~CtrlRaceBase() override {} //807ea8d8
    void initSelf() override; //807ec6e8
    const char* getTypeName() const override; //807ebf14
    virtual void updatePausePosition(); //0x3c 807ec3e0
    virtual void setPanePosition(f32 distance); //0x40 807ec20c
    virtual nw4r::lyt::Pane* getPane() const { return mPane; } //0x44 807ebe40
    virtual bool isInactive(); //0x48 807ec3b0
    virtual bool hasStarted(); //0x4c 807ec3c4

    //! Tints a pane with the colour of this player's HUD slot, or of their team.
    void hudSlotColorEnable(const char* pane, bool enable); //807ebf20
    void updateSlideState(); //807ec30c
    s32 getPlayerId() const; //807ec7f8

    void playAnimation(u32 groupId, u32 animation) {
        mAnimator.getAnimationGroupById(groupId).playAnimationAtFrame(animation, 0.0f);
    }

    //! Frame n of a digit's texture animation shows the digit n.
    void setDigit(u32 groupId, s32 digit) {
        mAnimator.getAnimationGroupById(groupId).playAnimationAtFrameAndDisable(0, digit);
    }

    s32 mSlideState; //0x174
    EGG::Vector3f mSlideOffset; //0x178
    f32 mSlideDistance; //0x184
    u32 unk_0x188;
    nw4r::lyt::Pane* mPane; //0x18c
    u8 mHudSlotId; //0x190
    f32* mCurAnimFrame; //0x194 one per animation group
};
static_assert(sizeof(CtrlRaceBase) == 0x198);

} // namespace UI
