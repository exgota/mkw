#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/FriendRoom.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/page/Other/Globe.hpp>
#include <ui/page/Other/GlobeSearch.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/ctrl/SheetSelect.hpp>
#include <ui/ctrl/CountDown.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>

namespace UI {

//! What a player says to the others in a friend room. Fits into one ROOM packet.
union RoomMessage {
    enum Type {
        TYPE_NONE,
        TYPE_START, //!< The host starts a race or battle, the parameter is the RoomMode.
        TYPE_REGISTER_FRIEND,
        TYPE_JOIN,
        TYPE_COMMENT, //!< The parameter is the number of the comment.
    };

    enum {
        MODE_COUNT = 4,
        COMMENT_COUNT = 96,
    };

    void reset() { mPacket = 0; }
    bool isValid() const; //805dada4

    struct {
        u32 type : 8;
        u32 parameter : 16;
        u32 sequence : 8; //!< Makes two equal messages in a row differ.
    } mFields;
    u32 mPacket;
};
static_assert(sizeof(RoomMessage) == 0x4);

enum RoomMode {
    ROOM_MODE_NONE = -1,
    ROOM_MODE_VS = 0,
    ROOM_MODE_TEAM_VS = 1,
    ROOM_MODE_BALLOON_BATTLE = 2,
    ROOM_MODE_COIN_BATTLE = 3,
};

//! The messages that wait until the globe can show them, oldest first.
class RoomMessageQueue {
public:
    enum {
        CAPACITY = 30,
        AID_COUNT = 24, //twice as many as there are consoles
    };

    struct Entry {
        void operator=(const Entry& other) {
            mMessage.mPacket = other.mMessage.mPacket;
            mSender = other.mSender;
            mRecipient = other.mRecipient;
        }

        RoomMessage mMessage;
        u8 mSender; //0x4 aid
        u8 mRecipient; //0x5 aid
    };

    RoomMessageQueue(); //805dae7c
    ~RoomMessageQueue(); //805dae80
    void reset(); //805daec0
    //! Adds the messages that arrived since the last frame.
    void update(); //805daf38
    //! @return Whether there was a message.
    bool pop(u8* sender, u8* recipient, RoomMessage* message); //805db204
    void removePlayer(u32 aid); //805db278
    void setOutgoing(const RoomMessage& message); //805db320
    void setOutgoing(const RoomMessage& message, u8 recipient); //805db348

private:
    void push(u8 sender, u8 recipient, RoomMessage message); //805db358
    void removeChat(); //805db634

public:
    Entry mEntries[CAPACITY];
    int mCount; //0xf0
    RoomMessage mPrevious[AID_COUNT]; //0xf4 the last message of each console
    u8 mPreviousRecipient; //0x154
    RoomMessage mOutgoing; //0x158 what this console said last
    u8 mOutgoingRecipient; //0x15c
}; //0x160
static_assert(sizeof(RoomMessageQueue) == 0x160);

//! @return The place of a player in the Mii group and among the controls.
inline u8 getMiiIdx(u8 aid, u8 playerIdx) { return playerIdx + aid * 2; }
inline u8 getAid(u8 miiIdx) { return miiIdx / 2u; }

namespace Pages {

class FriendJoinMgr : public Page { //ID 0x9a when joining via channel
public:
    static const PageId id = PAGE_FRIEND_JOIN_MGR;
    FriendJoinMgr(); //805d796c
    ~FriendJoinMgr() override; //805d79b0
    PageId getNextPage() const override; //0x10 805d7d6c
    void onInit() override; //0x28 805d7a18
    void onActivate() override; //0x30 805D7A84
    void beforeEntranceAnimations() override; //0x38 805D7D54
    void afterEntranceAnimations() override; //0x3c 805d7d58
    void beforeExitAnimations() override; //0x40 805d7d68
    NW4R_UT_RTTI_DECL(FriendJoinMgr);
    ManipulatorManager mManipulatorManager;
    PageId mNextPage; //0x54
}; //0x58

//! The buttons of the room.
class FriendRoom : public Page { //ID 0x9d
public:
    static const PageId id = PAGE_FRIEND_ROOM;

    enum Role {
        ROLE_NONE = -1,
        ROLE_HOST = 0,
        ROLE_GUEST = 1,
    };

    enum OpenedPage {
        OPENED_NONE = 0,
        OPENED_COMMENTS = 1,
        OPENED_REGISTER = 2,
        OPENED_START = 3,
        OPENED_LEAVE = 4,
        OPENED_ROOM_CLOSED = 5,
    };

    enum Result {
        RESULT_NONE = -1,
        RESULT_START = 0,
        RESULT_LEFT = 1,
        RESULT_ROOM_CLOSED = 2,
        RESULT_START_FAILED = 3,
        RESULT_TIMED_OUT = 4,
    };

    FriendRoom(); //805d7f78
    ~FriendRoom() override; //805d8160 vtable 808b8fd8
    void onInit() override; //0x28 805d820c
    void onActivate() override; //0x30 805d8444
    void onDeactivate() override; //0x34 805d84fc
    void afterControlUpdate() override; //0x4c 805d8508
    void onResume() override; //0x54 805d8c98
    NW4R_UT_RTTI_DECL(FriendRoom);
    void setRole(s32 role); //805d8f40
    //! Nobody can join from now on.
    void start(); //805d8f48
    Result getResult() const { return mResult; }

private:
    void onCommentsButtonClick(PushButton& button, u32 hudSlotId); //805d8f84
    void onStartButtonClick(PushButton& button, u32 hudSlotId); //805d906c
    void onRegisterButtonClick(PushButton& button, u32 hudSlotId); //805d9154
    void onBackButtonClick(PushButton& button, u32 hudSlotId); //805d9160
    void onButtonSelect(PushButton& button, u32 hudSlotId); //805d92a0
    void onBackPress(u32 hudSlotId); //805d930c
    void leave(Result result);

public:
    PtmfHolder_2A<FriendRoom, void, PushButton&, u32> mOnCommentsButtonClickHandler; //0x44
    PtmfHolder_2A<FriendRoom, void, PushButton&, u32> mOnStartButtonClickHandler; //0x58
    PtmfHolder_2A<FriendRoom, void, PushButton&, u32> mOnRegisterButtonClickHandler; //0x6c
    PtmfHolder_2A<FriendRoom, void, PushButton&, u32> mOnBackButtonClickHandler; //0x80
    PtmfHolder_2A<FriendRoom, void, PushButton&, u32> mOnButtonSelectHandler; //0x94
    PtmfHolder_1A<FriendRoom, void, u32> mOnBackPressHandler; //0xa8
    ControlsManipulatorManager mManipulatorManager; //0xbc
    PushButton mCommentsButton; //0x2e0
    PushButton mStartButton; //0x534
    PushButton mRegisterButton; //0x788
    CtrlMenuBackButton mBackButton; //0x9dc
    CtrlMenuInstructionText mInstructionText; //0xc40
    s32 mRole; //0xdb4
    s32 mOpenedPage; //0xdb8
    Result mResult; //0xdbc
    bool mIsStarting; //0xdc0
    bool mIsRegisterRequested; //0xdc1 set for one frame when the button is pressed
}; //total size 0xdc4
static_assert(sizeof(FriendRoom) == 0xdc4);

} // namespace Pages

//! The Mii of one player at the bottom of the screen.
class FriendMatchingPlayer : public LayoutUIControl {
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

    static const f32 SPEED; //!< Per frame.
    static const f32 DISTANCE; //!< Between two players.
    static const f32 Y;

    FriendMatchingPlayer(); //805d945c
    ~FriendMatchingPlayer() override; //805d94d0 vtable 808b8f90
    void initSelf() override; //0x18 805d9614
    void onUpdate() override; //0x1c 805d9700
    NW4R_UT_RTTI_DECL(FriendMatchingPlayer);
    const char* getTypeName() const override; //0x2c 805d944c
    void load(MiiGroup* miiGroup, u32 aid, u32 playerIdx); //805d9528
    //! @param position Where the player stands in the row of all players.
    void appear(s32 position, s32 playerCount); //805d987c
    //! The player walks there.
    void moveTo(s32 position, s32 playerCount); //805d9994
    void disappear(); //805d99f8
    void onMessageShown(const Mii& mii); //805d9aa8 the Mii jumps

    PtmfHolder_1A<FriendMatchingPlayer, void, const Mii&> mOnMessageShownHandler; //0x174
    MiiGroup* mMiiGroup; //0x188
    u8 mAid; //0x18c
    u8 mPlayerIdx; //0x18d 1 for the guest of a console
    u32 mMiiIdx; //0x190 aid * 2 + playerIdx
    nw4r::lyt::Pane* mPane; //0x194
    f32 mTargetX; //0x198
    bool mHasMii; //0x19c
}; //total size 0x1a0
static_assert(sizeof(FriendMatchingPlayer) == 0x1a0);

namespace Pages {

//! Shows the players and hands the messages to the globe, one after the other.
class FriendRoomManager : public Page { //ID 0x9c
public:
    static const PageId id = PAGE_FRIEND_ROOM_MANAGER;

    enum {
        CONSOLE_COUNT = 12,
        PLAYER_COUNT = 12,
        PLAYER_CONTROL_COUNT = CONSOLE_COUNT * 2,
    };

    FriendRoomManager(); //805d9b38
    ~FriendRoomManager() override; //805d9bcc vtable 808b8f2c
    void onInit() override; //0x28 805d9c74
    void onActivate() override; //0x30 805d9db0
    void onDeactivate() override; //0x34 805da0f4
    void afterEntranceAnimations() override; //0x3c 805d9f20
    void beforeExitAnimations() override; //0x40 805da028
    void afterControlUpdate() override; //0x4c 805da140
    NW4R_UT_RTTI_DECL(FriendRoomManager);
    void end(s32 animDirection); //805dac50
    //! @return Whether somebody else than this console is here.
    bool hasSeveralConsoles() const; //805dac60
    //! @param isRequested Whether the other player has registered this one already.
    static u32 getMessageBmg(RoomMessage message, bool isRequested); //805dacb0
    void setOutgoing(const RoomMessage& message); //805dae30
    void setOutgoing(const RoomMessage& message, u8 recipient); //805dae58
    u8 getNextSequence(); //805dae68
    RoomMode getMode() const { return mMode; }

    ManipulatorManager mManipulatorManager; //0x44
    CtrlMenuPageTitleText mTitleText; //0x54
    FriendMatchingPlayer mPlayers[PLAYER_CONTROL_COUNT]; //0x1c8 by console and player
    BusySymbol mBusySymbol; //0x28c8
    s32 mEndAnimDirection; //0x2a3c
    bool mIsEnding; //0x2a40
    MiiGroup mMiiGroup; //0x2a44
    s8 mPlayerMiiIdxs[PLAYER_COUNT]; //0x2adc in the order in which the players came
    s32 mPlayerCount; //0x2ae8
    s32 mTimer; //0x2aec frames since the last message, or -1
    bool mIsStarting; //0x2af0
    RoomMode mMode; //0x2af4
    u8 mSequence; //0x2af8
    bool mIsRequestedBy[CONSOLE_COUNT]; //0x2af9 who has registered this player
    RoomMessageQueue mMessages; //0x2b08
}; //0x2c68
static_assert(sizeof(FriendRoomManager) == 0x2c68);

} // namespace Pages

//! Four buttons with messages. There are two of these, so that one can slide in while the other
//! one slides out.
class MessageSelectControl : public LayoutUIControl {
public:
    enum {
        BUTTON_COUNT = 4,
    };

    enum {
        ANIMATION_HIDE,
        ANIMATION_SLIDE_IN_FROM_LEFT,
        ANIMATION_SLIDE_IN_FROM_RIGHT,
        ANIMATION_SHOW,
        ANIMATION_SLIDE_OUT_TO_LEFT,
        ANIMATION_SLIDE_OUT_TO_RIGHT,
    };

    MessageSelectControl(); //805db6c8
    ~MessageSelectControl() override; //805db724 vtable 808b8ef0
    void initSelf() override; //0x18 805db8ec
    void onUpdate() override; //0x1c 805db8f0
    void setPositionAnim(Element& positionAndScale, f32 curFrame) override; //0x20  805db9e8
    NW4R_UT_RTTI_DECL(MessageSelectControl);
    const char* getTypeName() const override; //0x2c 805db6b8
    void load(); //805db798
    void show(); //805dba20
    void hide(); //805dbab8
    void slideIn(bool isFromRight); //805dbb28
    void slideOut(bool isToLeft); //805dbb88
    bool isShown() const; //805dbc20
    bool isHidden() const; //805dbc58
    //! @param id Is passed on to the handler. The button is hidden if it is negative.
    void setButton(s32 idx, s32 id, u32 bmgId, const Text::Info* text); //805dbc8c
    void setOnClickHandler(const PtmfHolderBase_2A<void, PushButton&, u32>& handler); //805dbcc4
    void selectInitialButton(u32 hudSlotId, s32 idx); //805dbd24
    s32 getSelectedButton() const; //805dbd34 or -1

    s32 getAnimation() const { return mAnimator.getAnimationGroupById(0).mCurAnimation; }

    PushButton mButtons[BUTTON_COUNT]; //0x174
}; //total size 0xac4
static_assert(sizeof(MessageSelectControl) == 0xAC4);

namespace Pages {

//! Lets the player choose a comment, a mode or somebody to register.
class FriendRoomMessages : public Page { //ID 0x9e
public:
    static const PageId id = PAGE_FRIEND_ROOM_MESSAGES;

    enum Category {
        CATEGORY_NONE = -1,
        CATEGORY_COMMENT = 0,
        CATEGORY_MODE = 1,
        CATEGORY_REGISTER = 2,
    };

    //! Somebody in the room who is not a friend yet.
    struct Candidate {
        u64 mFriendCode;
        u32 mLocation; //0x8
        u16 mLongitude; //0xc
        u16 mLatitude; //0xe
        u64 mWiiCode; //0x10
        u8 mAid; //0x18
        u8 mRegion; //0x19
        bool mIsRequested; //0x1a they have registered this player
    }; //0x20

    enum {
        MAX_CANDIDATE_COUNT = 10,
    };

    FriendRoomMessages(); //805dbd94
    ~FriendRoomMessages() override; //805dc034 vtable 808b8e5c
    void onInit() override; //0x28 805dc104
    void onActivate() override; //0x30 805dc378
    void onDeactivate() override; //0x34 805dc71c
    void beforeControlUpdate() override; //0x48 805dc7b8
    NW4R_UT_RTTI_DECL(FriendRoomMessages);
    //! @return How many there are.
    s32 findCandidates(); //805dc840
    //! Closes the page without waiting for a button.
    void close(); //805dca9c

private:
    void updateMessages(); //805dcab4
    void onCommentButtonClick(PushButton& button, u32 hudSlotId); //805dcc70
    void onModeButtonClick(PushButton& button, u32 hudSlotId); //805dcd78
    void onRegisterButtonClick(PushButton& button, u32 hudSlotId); //805dce80
    void onRightArrowPress(SheetSelectControl& control, u32 hudSlotId); //805dd0c8
    void onLeftArrowPress(SheetSelectControl& control, u32 hudSlotId); //805dd1d4
    void onBackButtonClick(PushButton& backButton, u32 hudSlotId); //805dd2dc
    void onBackPress(u32 hudSlotId); //805dd318
    void sendMessage(u32 type, u32 parameter);
    void swapControls();

public:
    PtmfHolder_2A<FriendRoomMessages, void, PushButton&, u32> mOnCommentButtonClickHandler; //0x44
    PtmfHolder_2A<FriendRoomMessages, void, PushButton&, u32> mOnModeButtonClickHandler; //0x58
    PtmfHolder_2A<FriendRoomMessages, void, PushButton&, u32> mOnRegisterButtonClickHandler; //0x6c
    PtmfHolder_2A<FriendRoomMessages, void, SheetSelectControl&, u32> mOnRightArrowPressHandler; //0x80
    PtmfHolder_2A<FriendRoomMessages, void, SheetSelectControl&, u32> mOnLeftArrowPressHandler; //0x94
    PtmfHolder_2A<FriendRoomMessages, void, PushButton&, u32> mOnBackButtonClickHandler; //0xa8
    PtmfHolder_1A<FriendRoomMessages, void, u32> mOnBackPressHandler; //0xbc
    ControlsManipulatorManager mManipulatorManager; //0xd0
    LayoutUIControlScaleFade mBackground; //0x2f4
    MessageSelectControl mMessageControls[2]; //0x468
    SheetSelectControlScaleFade mArrows; //0x19f0
    LayoutUIControlScaleFade mPageNumber; //0x1f28
    LayoutUIControl mObiBottom; //0x209c
    CtrlMenuBackButton mBackButton; //0x2210
    MessageSelectControl* mCurrentControl; //0x2474
    MessageSelectControl* mOtherControl; //0x2478
    s32 mCategory; //0x247c
    s32 mMessageCount; //0x2480
    s32 mPageCount; //0x2484
    s32 mPageIdx; //0x2488
    bool mIsEnding; //0x248c
    f32 mEndDelay; //0x2490
    MiiGroup mMiiGroup; //0x2494 the candidates
    Candidate mCandidates[MAX_CANDIDATE_COUNT]; //0x2530
    s32 mCandidateCount; //0x2670
    s32 mLastPageIdx; //0x2674 of the comments
    s32 mLastButtonIdx; //0x2678
}; //total size 0x2680
static_assert(sizeof(FriendRoomMessages) == 0x2680);

//! Connects to the room, opens the other pages and picks the section that follows.
class FriendRoomWaiting : public Page { //ID 0x9b
public:
    static const PageId id = PAGE_FRIEND_ROOM_WAITING;

    enum Role {
        ROLE_NONE = -1,
        ROLE_HOST = 0,
        ROLE_GUEST = 1,
        ROLE_RETURNING_HOST = 2, //!< The room exists already, a race has just ended.
        ROLE_RETURNING_GUEST = 3,
    };

    enum ConnectionState {
        CONNECTION_CREATING = 0,
        CONNECTION_JOINING = 1,
        CONNECTION_RETURNING = 2,
        CONNECTION_IN_ROOM = 3,
        CONNECTION_STARTING = 4,
        CONNECTION_JOIN_FAILED = 6,
        CONNECTION_ROOM_CLOSED = 7,
        CONNECTION_TIMED_OUT = 8,
        CONNECTION_RETURN_FAILED = 9,
        CONNECTION_LEAVING = 10,
    };

    FriendRoomWaiting(); //805dd330
    ~FriendRoomWaiting() override; //805dd38c vtable 808b8df8
    void onInit() override; //0x28 805dd418
    void onActivate() override; //0x30 805dd5ac
    void onDeactivate() override; //0x34 805dd724
    void beforeEntranceAnimations() override; //0x38 805dd734
    void beforeExitAnimations() override; //0x40 805dd7c0
    void afterControlUpdate() override; //0x4c 805dd7c4
    void onResume() override; //0x54 805ddcc8
    NW4R_UT_RTTI_DECL(FriendRoomWaiting);
    int isHomeMenuWorking() const override { return 3; } //0x14 805de84c
    PageId getNextPage() const override { return mNextPageId; } //0x10 805de844
    void setRole(Role role); //805de088
    //! Goes on to the character selection.
    void startRoom(); //805de090

    ManipulatorManager mManipulatorManager; //0x44
    MatchingMessageWindow mMessageWindow; //0x54
    CountDownTimerControl mCountdownControl; //0x1c8
    CountDown mCountdown; //0x344
    s32 mRole; //0x350
    s32 mFriendIdx; //0x354 whose room to join
    u8 mLocalPlayerCount; //0x358
    s32 mConnectionState; //0x35c
    PageId mNextPageId; //0x360

private:
    void showError(u32 bmgId, s32 connectionState);
    void setPreviousPage();
};
static_assert(sizeof(FriendRoomWaiting) == 0x364);

} // namespace Pages
} // namespace UI
