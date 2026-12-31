#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/GhostRankings.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <egg/math/eggMath.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/Manipulator.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/text/Text.hpp>

namespace UI {

class RankingGraphControl;

// The numbers that make the crowd move the way it does.
struct RankingSettings {
    RankingSettings();
    f32 mHalfWidth;      // 0x00
    f32 mWidthPerItemWithoutTime; // 0x04
    f32 mTop;            // 0x08
    f32 mBottom;         // 0x0c
    f32 mStartX;         // 0x10
    f32 mStartSpread;    // 0x14
    f32 mArrivalDistance; // 0x18
    f32 mMaxSpeed;       // 0x1c
    f32 mMinSpeed;       // 0x20
    f32 mAcceleration;   // 0x24
    f32 mTurnSpeed;      // 0x28
    f32 mFastDistance;   // 0x2c: squares of distances
    f32 mSlowDistance;   // 0x30
    // How far, in which angle and how strongly a Mii gets out of the way of another. The first word tells who moves.
    f32 mSelectableSelectableDistance; // 0x34
    f32 mSelectableStrangerDistance;   // 0x38
    f32 mStrangerSelectableDistance;   // 0x3c
    f32 mStrangerStrangerDistance;     // 0x40
    f32 mSelectableSelectableAngle;    // 0x44
    f32 mSelectableStrangerAngle;      // 0x48
    f32 mStrangerSelectableAngle;      // 0x4c
    f32 mStrangerStrangerAngle;        // 0x50
    f32 mSelectableSelectableTurn;     // 0x54
    f32 mSelectableStrangerTurn;       // 0x58
    f32 mStrangerSelectableTurn;       // 0x5c
    f32 mStrangerStrangerTurn;         // 0x60
    f32 mPushDistance;   // 0x64
    f32 mPushStrength;   // 0x68
    u8 mFadeSpeed;       // 0x6c
    u8 mSpread[7];       // 0x6d
};
static_assert(sizeof(RankingSettings) == 0x74);
extern RankingSettings sRankingSettings;

class RankingItem : public LayoutUIControl {
public:
    enum Kind {
        KIND_LICENSE,       // the chosen license
        KIND_OTHER_LICENSE,
        KIND_FRIEND,
        KIND_RECORD,        // the best of the area
        KIND_CHANNEL_GHOST,
        KIND_COACH,
        KIND_TOP10,
        KIND_STAFF,
        KIND_STRANGER,
    };
    enum State {
        STATE_HIDDEN,
        STATE_WAITING,
        STATE_WALKING,
        STATE_ARRIVED,
        STATE_FADING,
    };
    enum { MAX_TIME = 5999999 }; // 99:59.999

    RankingItem();
    ~RankingItem() override;
    void onUpdate() override;
    NW4R_UT_RTTI_DECL(RankingItem);
    const char* getTypeName() const override;
    virtual void disable();
    virtual void enable();
    virtual void appear();
    virtual void makeAccessible();
    virtual void disappear();
    // These ask the other Mii to move, which then knows the classes of both.
    virtual void steerAway(RankingItem& other) = 0;
    virtual void steerAwayFromSelectable(RankingItem& other) = 0;
    virtual void steerAwayFromStranger(RankingItem& other) = 0;
    virtual void pushApart(RankingItem& other) = 0;
    virtual void pushApartFromSelectable(RankingItem& other) = 0;
    virtual void pushApartFromStranger(RankingItem& other) = 0;

    void finishLoad(s32 kind, s32 id, s32 miiIndex);
    void place(f32 x, f32 y);
    BOOL isReady();
    void setTime(s32 time) { mTime = time < MAX_TIME ? time : MAX_TIME; }
    void resetTime() { mTime = -1; }
    void steer(RankingItem& other, f32 distance, f32 angle, f32 turn);

    s32 mKind;      // 0x174
    s32 mId;        // 0x178: license or friend
    s32 mMiiIndex;  // 0x17c
    s32 mState;     // 0x180
    s32 mTime;      // 0x184: -1 when there is none
    RankingGraphControl* mGraph; // 0x188
    nw4r::lyt::Pane* mNullAll; // 0x18c
    EGG::Vector2f mTarget;   // 0x190
    EGG::Vector2f mPlace;    // 0x198: the target before others pushed it away
    EGG::Vector2f mWalkPosition; // 0x1a0
    f32 mDirection;     // 0x1a8
    f32 mSpeed;         // 0x1ac
    bool mTurnsRight;   // 0x1b0
    bool mHasArrivalSoundPlayed; // 0x1b1
};
static_assert(sizeof(RankingItem) == 0x1b4);

class RankingItemSelectable : public RankingItem {
public:
    RankingItemSelectable();
    ~RankingItemSelectable() override;
    void initSelf() override;
    NW4R_UT_RTTI_DECL(RankingItemSelectable);
    const char* getTypeName() const override;
    void disable() override;
    void enable() override;
    void makeAccessible() override;
    void disappear() override;
    void steerAway(RankingItem& other) override;
    void steerAwayFromSelectable(RankingItem& other) override;
    void steerAwayFromStranger(RankingItem& other) override;
    void pushApart(RankingItem& other) override;
    void pushApartFromSelectable(RankingItem& other) override;
    void pushApartFromStranger(RankingItem& other) override;

    void load(s32 kind, s32 id, s32 miiIndex, bool isClickable);
    void onSelect(u32 hudSlotId, u32 childId);
    void onDeselect(u32 hudSlotId, u32 childId);
    void onClick(u32 hudSlotId, u32 childId);
    void updateDrawPriority(bool isSelected);

    ControlManipulator mManipulator; // 0x1b4
    PtmfHolder_2A<RankingItemSelectable, void, u32, u32> mOnSelectHandler; // 0x238
    PtmfHolder_2A<RankingItemSelectable, void, u32, u32> mOnDeselectHandler; // 0x24c
    PtmfHolder_2A<RankingItemSelectable, void, u32, u32> mOnClickHandler; // 0x260
};
static_assert(sizeof(RankingItemSelectable) == 0x274);

class RankingItemStranger : public RankingItem {
public:
    RankingItemStranger();
    ~RankingItemStranger() override;
    NW4R_UT_RTTI_DECL(RankingItemStranger);
    const char* getTypeName() const override;
    void enable() override;
    void steerAway(RankingItem& other) override;
    void steerAwayFromSelectable(RankingItem& other) override;
    void steerAwayFromStranger(RankingItem& other) override;
    void pushApart(RankingItem& other) override;
    void pushApartFromSelectable(RankingItem& other) override;
    void pushApartFromStranger(RankingItem& other) override;

    void load(s32 kind, s32 id, s32 miiIndex);
};

// A label of the time axis.
class RankingRuler : public LayoutUIControl {
public:
    RankingRuler();
    ~RankingRuler() override;
    void initSelf() override;
    NW4R_UT_RTTI_DECL(RankingRuler);
    const char* getTypeName() const override;

    void load();
    void showTime(s32 time, bool hasMilliseconds, f32 x);
    void showScore(s32 score, f32 x);
    void hide();
};

class RankingWindow : public LayoutUIControl {
public:
    enum Type {
        TYPE_MYSELF_RANK_PUSH,
        TYPE_MYSELF_RANK,
        TYPE_NORMAL_RANK_PUSH,
        TYPE_NORMAL_RANK,
        TYPE_NORMAL_TIME_PUSH,
        TYPE_NORMAL_PUSH,
    };

    RankingWindow();
    ~RankingWindow() override;
    void initSelf() override;
    void onUpdate() override;
    NW4R_UT_RTTI_DECL(RankingWindow);
    const char* getTypeName() const override;

    void load(s32 type);
    void hide();
    void show(const EGG::Vector2f& position, u32 nameMessage, u32 timeMessage, const Text::Info* info, s32 rank);

    s32 mType; // 0x174
};
static_assert(sizeof(RankingWindow) == 0x178);

} // namespace UI
