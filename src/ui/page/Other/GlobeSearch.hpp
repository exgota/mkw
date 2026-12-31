#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/GlobeSearch.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/CountDown.hpp>

namespace UI {

//! A bubble on the globe that turns into the Mii of a player who was found.
class RandomMatchingPlayer : public LayoutUIControl {
public:
    enum {
        ANIMATION_GROUP_LOOP,
        ANIMATION_GROUP_SELECT,
        ANIMATION_GROUP_SELECT_IN,
        ANIMATION_GROUP_OK,
        ANIMATION_GROUP_FADE,
    };

    enum {
        ANIMATION_HIDE,
        ANIMATION_FADE_IN,
        ANIMATION_SHOW,
        ANIMATION_FADE_OUT,
    };

    enum State {
        STATE_HIDDEN = 0,
        STATE_WAITING = 1,
        STATE_CIRCLING = 2, //!< Until the way to the target is a tangent.
        STATE_WALKING = 3,
        STATE_ARRIVED = 4,
    };

    static const f32 ROW_X; //!< Of the middle of the row.
    static const f32 RADIUS; //!< Of the circle around the globe.
    static const f32 ROW_Y;
    static const f32 DISTANCE; //!< Between two players in the row.
    static const f32 ANGLE_SPEED; //!< Per frame.
    static const f32 SPEED; //!< Per frame.

    RandomMatchingPlayer(); //80607158
    ~RandomMatchingPlayer() override; //806071cc vtable 808bab7c
    void initSelf() override; //0x18 80607368
    void onUpdate() override; //0x1c 806074c0
    NW4R_UT_RTTI_DECL(RandomMatchingPlayer);
    const char* getTypeName() const override; //0x2c 8060714c
    void load(s32 idx); //80607224
    void appear(); //80607730
    void disappear(); //8060786c
    //! The player leaves the circle and walks to its place in the row of all players.
    void moveToRow(s32 playerCount); //80607924
    //! Turns the globe to the place of this player.
    void showOnGlobe(); //806079bc
    void setMii(MiiGroup* miiGroup, u32 miiIdx, u32 longitude, u32 latitude, u32 location); //80607b40
    void loadMiiPicture(); //80607b58
    bool isShown() const; //80607be4
    s32 getFadeAnimation() const { return mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE).mCurAnimation; }
    void onMiiShown(const Mii& mii); //80607c1c the globe has arrived
    void calcAngle(); //80607cdc
    void calcPosition(); //80607d2c


    PtmfHolder_1A<RandomMatchingPlayer, void, const Mii&> mOnMiiShownHandler; //0x174
    nw4r::lyt::Pane* mPane; //0x188
    State mState; //0x18c
    s32 mIdx; //0x190
    EGG::Vector2f mPosition; //0x194
    f32 mAngle; //0x19c
    EGG::Vector2f mTarget; //0x1a0
    MiiGroup* mMiiGroup; //0x1a8
    u32 mMiiIdx; //0x1ac
    u16 mLongitude; //0x1b0
    u16 mLatitude; //0x1b2
    u32 mLocation; //0x1b4
}; //total size 0x1b8
static_assert(sizeof(RandomMatchingPlayer) == 0x1b8);

class MatchingMessageWindow : public LayoutUIControl {
public:
    enum {
        ANIMATION_GROUP_LOOP,
        ANIMATION_GROUP_FADE,
    };

    enum {
        ANIMATION_HIDE,
        ANIMATION_FADE_IN,
        ANIMATION_SHOW,
        ANIMATION_FADE_OUT,
    };

    MatchingMessageWindow(); //80607d98
    ~MatchingMessageWindow() override; //80607dd4 vtable 808bab40
    void initSelf() override; //0x18 80607e90
    void onUpdate() override; //0x1c 80607ef4
    NW4R_UT_RTTI_DECL(MatchingMessageWindow);
    const char* getTypeName() const override; //0x2c 80607d88
    void load(const char* variant); //80607e2c
    void setMessage(u32 bmgId, const Text::Info* text = nullptr); //80607ef8
    void hide(); //80607fb0

    static const char* ANIMATIONS[];
}; //total size 0x174
static_assert(sizeof(MatchingMessageWindow) == 0x174);

namespace Pages {

//! Searches for opponents while the players choose their characters.
class GlobeSearch : public Page { //ID 0x8f
public:
    static const PageId id = PAGE_GLOBE_SEARCH;

    enum {
        PLAYER_COUNT = 12,
    };

    enum State {
        STATE_SELECTING = 0, //!< The pages for the character and the vehicle are open.
        STATE_SEARCHING = 1,
        STATE_LINING_UP = 2,
        STATE_SHOWING_MIIS = 3,
        STATE_MATCHED = 4,
        STATE_LEAVING_SECTION = 5,
        STATE_QUITTING = 6,
        STATE_ERROR = 7,
    };

    enum Result {
        RESULT_NONE = 0,
        RESULT_FOUND = 1, //!< The players vote for a course next.
        RESULT_RACE_RUNNING = 2, //!< The players watch the race of the others first.
    };

    enum SearchMode {
        SEARCH_MODE_WORLDWIDE = 0,
        SEARCH_MODE_REGIONAL = 1,
        SEARCH_MODE_FRIEND_WORLDWIDE = 2,
        SEARCH_MODE_FRIEND_REGIONAL = 3,
    };

    enum GameMode {
        GAME_MODE_VS = 0,
        GAME_MODE_BATTLE = 1,
    };

    GlobeSearch(); //80608060
    ~GlobeSearch() override; //80608194 vtable 808baad0
    NW4R_UT_RTTI_DECL(GlobeSearch); //0x60 8060a680
    int isHomeMenuWorking() const override { return 3; } //0x14 8060a678
    PageId getNextPage() const override { return mNextPageId; } //0x10 8060a670
    void onInit() override; //0x28 80608268
    void onActivate() override; //0x30 80608494
    void beforeEntranceAnimations() override; //0x38 80608d18
    void beforeExitAnimations() override; //0x40 80608d1c
    void beforeControlUpdate() override; //0x48 80608d6c
    void afterControlUpdate() override; //0x4c 806092c0
    void onResume() override; //0x54 80609a30

    void setGameMode(GameMode gameMode); //80609cb8
    void updatePlayers(); //80609cf8
    void startLiveView(); //80609e84
    void onBackPress(u32 hudSlotId); //8060a40c
    void onFrontPress(u32 hudSlotId); //8060a658

    inline void setRaceGameMode();
    inline void quit();

    State mState; //0x44
    PageManipulatorManager mManipulatorManager; //0x48
    s32 mLocalPlayerCount; //0x18c
    CtrlMenuPageTitleText mTitleText; //0x190
    RandomMatchingPlayer mPlayers[PLAYER_COUNT]; //0x304
    MatchingMessageWindow mMessageWindow; //0x17a4
    CountDownTimerControl mCountdownControl; //0x1918
    CtrlMenuDummyBack mDummyBack; //0x1a94
    s32 mShownPlayerCount; //0x1c0c
    s32 mPlayerCount; //0x1c10
    s32 mCurrentPlayer; //0x1c14 whose Mii is shown
    s32 mMiiTime; //0x1c18 when it was shown
    bool mIsSkipRequested; //0x1c1c
    MiiGroup mMiiGroup; //0x1c20
    s32 mMatchedTime; //0x1cb8
    CountDown mCountdown; //0x1cbc
    PtmfHolder_1A<GlobeSearch, void, u32> mOnBackPressHandler; //0x1cc8
    PtmfHolder_1A<GlobeSearch, void, u32> mOnFrontPressHandler; //0x1cdc
    Result mResult; //0x1cf0
    SearchMode mSearchMode; //0x1cf4
    GameMode mGameMode; //0x1cf8
    u32 mFriendIdx; //0x1cfc
    PageId mNextPageId; //0x1d00
}; //total size 0x1d04
static_assert(sizeof(GlobeSearch) == 0x1d04);

} // namespace Pages

} // namespace UI
