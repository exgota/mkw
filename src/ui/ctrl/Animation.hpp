#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/Animation.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>


namespace UI {

class MainLayout;

class Animation {
public:
    Animation(); //8063c53c
    nw4r::lyt::AnimTransform* mTransform;
    s32 mOnEndAnimationId; //animation to play when current ends
    f32 mSpeed; //0x8
    bool mIsReversed; //0xc
    u8 padding[3];
}; //total size 0x10

class AnimationGroup {
public:
    AnimationGroup(); //8063c844
    ~AnimationGroup(); //8063c8ac
    void playAnimationAtFrame(u32 id, f32 frame); //8063c91c
    void playAnimationAtPercent(u32 id, f32 percent); //8063ca98
    void playAnimationAtFrameAndDisable(u32 id, f32 frame); //8063cb20
    void playAnimationAtPercentAndDisable(u32 id, f32 percent); //8063cb54
    void update(); //8063cbe4
    void applyFrame(); //8063cddc shows mCurFrame
    void setActive(bool isActive) { mIsActive = isActive; }

    //! Continue the current animation, if there is one.
    void activate() {
        if (mAnimations[mCurAnimation].mTransform != nullptr) {
            mIsActive = true;
        }
    }

    //! @return How much of an animation has passed, from 0 to 1.
    f32 getPercent(s32 id) const {
        return mCurFrame / mAnimations[id].mTransform->GetFrameSize();
    }

    Animation* mAnimations; //0x0
    u32 mAnimationsCount; //0x4
    nw4r::lyt::Group mGroup; //0x8
    bool mIsRecursive; //0x34
    bool mIsActive; //0x35
    u8 unk_0x36[2];
    s32 mCurAnimation; //0x38
    f32 mCurFrame;
    f32 mSpeed; //0x40
}; //total size 0x44
static_assert(sizeof(AnimationGroup) == 0x44);

class UIAnimator {
public:
    UIAnimator(); //8063c3ec
    ~UIAnimator(); //8063c404
    void init(u32 groupCount); //8063c470
    void initAnimationGroup(u32 groupId, u32 animationCount); //8063c4d4
    void appendGroup(u32 groupId, const char* groupName, UIControl* control); //8063c560 appends brlyt group to animationGroup
    void setLayout(MainLayout* layout, nw4r::lyt::Pane* rootPane); //8063c464
    void update(); //8063c7bc
    void loadAnimation(u32 groupId, u32 animationId, const char* brlanName, u32 onEndAnimationId, bool isReversed, f32 speed); //8063c714
    void loadNewAnimation(u32 groupId, u32 animationId, const char* brlanName, u32 onEndAnimationId, bool isReversed, f32 speed);
    //8063c650 unused, the file is called <name of the layout>_<brlanName>.brlan
    void debug(); //8063c840 effective no-op
    AnimationGroup& getAnimationGroupById(u32 groupId); //8063c820
    const AnimationGroup& getAnimationGroupById(u32 groupId) const; //8063c830
    AnimationGroup* mAnimationGroups; //array of animation groups
    u32 mAnimationCount; //0x4 the number of groups
    nw4r::lyt::Pane* mRootPane;
    MainLayout* mLayout; //0xC
}; //Total Size 0x10
static_assert(sizeof(UIAnimator) == 0x10);

} // namespace UI
