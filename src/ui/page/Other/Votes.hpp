#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/Votes.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/page/Other/Message.hpp>

namespace UI {

// The panel that shows the vote of one player.
class VoteControl : public LayoutUIControl {
public:
    VoteControl(); //80642aac
    ~VoteControl() override; //80642ae8 vtable 808bf67c
    void initSelf() override; //0x18 80642bec
    void onUpdate() override; //0x1c 80642ca0
    NW4R_UT_RTTI_DECL(VoteControl);
    const char* getTypeName() const override; //0x2c 80642aa0

    void load(s32 index); //80642b40
    void fill(bool isRandom, u32 bmgId, const MiiGroup& miiGroup, u32 playerId, bool isLocalPlayer, s32 team); //80642ca4
    void animateSelect(); //80642e14 yellow border and sound
    void animateDeselect(); //80642e68
    void animateChosen(u32 bmgId); //80642ea0 shows the course again, because the vote can be random
    void animateFadeOut(); //80642efc
    bool isShown() const; //80642f58

    s32 getFadeAnimation() const { return mAnimator.getAnimationGroupById(1).mCurAnimation; }

    bool mIsRandom; //0x174
};
static_assert(sizeof(VoteControl) == 0x178);

namespace Pages {

// Shows the course that every online player voted for and picks one of them.
class Vote : public Page { //ID 0x92
public:
    enum State {
        STATE_COLLECT,
        STATE_ROULETTE,
        STATE_DECIDED,
        STATE_DISCONNECTED
    };

    static const PageId id = PAGE_VOTE;
    Vote(); //80642f90
    ~Vote() override; //806430bc vtable 808bf60c
    PageId getNextPage() const override; //0x10 80643f18
    void onInit() override; //0x28 80643168
    void onDispose() override; //0x2c 806433c8
    void beforeEntranceAnimations() override; //0x38 806433cc
    void beforeExitAnimations() override; //0x40 80643e98
    void beforeControlUpdate() override; //0x48 806437e8
    NW4R_UT_RTTI_DECL(Vote);

    void setVotedCourseId(CourseId courseId); //80643f48
    bool fillVoteControl(s32 playerId); //80643f8c
    void startRoulette(); //806441e8 once every vote is shown
    void fillVotesCounter(); //80644430
    void onMessageBoxClick(Click& messageBox); //806445a8

    PtmfHolder_1A<Vote, void, Click&> mOnMessageBoxClick; //0x44
    ManipulatorManager mManipulatorManager; //0x58
    CourseId mVotedCourse; //0x68
    CtrlMenuPageTitleText mTitleText; //0x6c
    CtrlMenuInstructionText mBottomText; //0x1e0
    LayoutUIControl mVotesCounter; //0x354 0/X bottom right
    VoteControl mVotes[12]; //0x4c8
    s32 mVoteOfPlayer[12]; //0x1668 index of the control that shows the vote of a player
    s32 mVoteCount; //0x1698
    s32 mIsBattle; //0x169c
    s32 mState; //0x16a0
    s32 mLocalPlayerCount; //0x16a4
    s32 mSelectedVote; //0x16a8
    s32 mWinningVote; //0x16ac
    u32 mWinningCourseBmgId; //0x16b0
    f32 mRouletteSpeed; //0x16b4
    f32 mRoulettePosition; //0x16b8
    s32 mDecidedTimer; //0x16bc
}; //total size 0x16c0
static_assert(sizeof(Vote) == 0x16c0);

} // namespace Pages
} // namespace UI
