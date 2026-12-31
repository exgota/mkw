// The pages of a friend room: the buttons, the row of players, the list of messages, and the page
// that connects to the room and leaves it again.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW) and mkw-sp (MIT, Copyright (c)
// 2021-2023 Pablo Stebler).

// First, so that the holder vtables are in the right order.
#include <ui/ctrl/ManipulatorHandlers.hpp>
#include <ui/page/Other/YesNo.hpp>

#include <ui/page/Other/FriendRoom.hpp>

#include <stdio.h>

#include <host_system/SystemManager.hpp>
#include <net/NetManager.hpp>
#include <net/packets/ROOM.hpp>
#include <net/packets/USER.hpp>
#include <system/Friend.hpp>
#include <system/GameScene.hpp>
#include <system/MiiManager.hpp>
#include <system/RaceConfig.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/FriendList.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/page/Menu/BattleKartSelect.hpp>
#include <ui/page/Menu/CharacterSelect.hpp>
#include <ui/page/Menu/DriftSelect.hpp>
#include <ui/page/Menu/KartSelect.hpp>
#include <ui/page/Menu/MultiDriftSelect.hpp>
#include <ui/page/Menu/MultiKartSelect.hpp>
#include <ui/page/Other/FriendList.hpp>
#include <ui/page/Other/Message.hpp>
#include <ui/section/SectionMgr.hpp>
#include <ui/text/Text.hpp>

using Net::NetManager;
using Net::ROOMHandler;
using Net::USERHandler;
using System::RaceConfig;
using System::SaveDataManager;

extern "C" {
void SaveManager_getLocation(SaveDataManager* manager, u32* location);
void SaveDataManager_getLongitude(SaveDataManager* manager, u16* longitude);
void SaveDataManager_getLatitude(SaveDataManager* manager, u16* latitude);
}

namespace UI {

enum {
    MESSAGE_ID_YES = 0xfac,
    MESSAGE_ID_NO = 0xfad,
    MESSAGE_ID_ROOM_LOST = 0xfb2,
    MESSAGE_ID_CONFIRM_LEAVE = 0xfb3,
    MESSAGE_ID_CONFIRM_CLOSE = 0xfb4, // for the host
    MESSAGE_ID_ROOM_CLOSED = 0xfb5,
    MESSAGE_ID_JOIN_FAILED = 0xfb6,
    MESSAGE_ID_TITLE = 0x1004,
    MESSAGE_ID_JOINING = 0x1006,
    MESSAGE_ID_CREATING = 0x100c,
    MESSAGE_ID_REGISTER = 0x1037,
    MESSAGE_ID_REGISTER_BACK = 0x103a,
    MESSAGE_ID_RETURNING = 0x10cd,
    MESSAGE_ID_SELECT_COMMENTS = 0x1112,
    MESSAGE_ID_COMMENTS = 0x1113,
    MESSAGE_ID_SELECT_START = 0x1114,
    MESSAGE_ID_START = 0x1115,
    MESSAGE_ID_SELECT_REGISTER = 0x1116,
    MESSAGE_ID_CHOOSE_REGISTER = 0x1117,
    MESSAGE_ID_JOINED = 0x1193,
    MESSAGE_ID_PAGE_NUMBER = 0x7d9,
};

enum {
    SOUND_ID_PLAYER = 0x3a,
    SOUND_ID_MII = 0x3b,
};

// In frames.
enum {
    MESSAGE_DURATION = 180,
    MESSAGE_DURATION_MANY = 120, // when many others are waiting
    MESSAGE_DURATION_STARTING = 90,
    MANY_MESSAGES = 12,
    IDLE_DURATION = 3600, // after this the globe shows the whole world again
    START_TIMEOUT = 5400,
    CLOSED_DURATION = 180,
};

NW4R_UT_RTTI_DEF_DERIVED(Pages::FriendRoom, Page);
NW4R_UT_RTTI_DEF_DERIVED(FriendMatchingPlayer, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(Pages::FriendRoomManager, Page);
NW4R_UT_RTTI_DEF_DERIVED(MessageSelectControl, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(Pages::FriendRoomMessages, Page);
NW4R_UT_RTTI_DEF_DERIVED(Pages::FriendRoomWaiting, Page);

template <typename T> static inline T* getPage(PageId id) {
    return castPage<T>(SectionMgr::sInstance->mCurSection->mPages[id]);
}

static inline FriendList* getFriendList() { return SectionMgr::sInstance->mCurSection->mFriendList; }

namespace Pages {

FriendRoom::FriendRoom()
    : mOnCommentsButtonClickHandler(this, &FriendRoom::onCommentsButtonClick),
      mOnStartButtonClickHandler(this, &FriendRoom::onStartButtonClick),
      mOnRegisterButtonClickHandler(this, &FriendRoom::onRegisterButtonClick),
      mOnBackButtonClickHandler(this, &FriendRoom::onBackButtonClick),
      mOnButtonSelectHandler(this, &FriendRoom::onButtonSelect),
      mOnBackPressHandler(this, &FriendRoom::onBackPress) {}

FriendRoom::~FriendRoom() {}

enum {
    BUTTON_COMMENTS,
    BUTTON_START,
    BUTTON_REGISTER,
    BUTTON_BACK,
};

void FriendRoom::onInit() {
    mManipulatorManager.init(1, false);
    setManipulatorManager(&mManipulatorManager);
    mManipulatorManager.setDistanceFunc(2);
    initControlGroup(5);

    addControl(0, &mCommentsButton, 0);
    mCommentsButton.load("button", "FriendRoom", "Comment", 1, false, false);
    mCommentsButton.mButtonId = BUTTON_COMMENTS;
    mCommentsButton.setOnClickHandler(mOnCommentsButtonClickHandler, false);
    mCommentsButton.setOnSelectHandler(mOnButtonSelectHandler);

    addControl(1, &mStartButton, 0);
    mStartButton.load("button", "FriendRoom", "Close", 1, false, false);
    mStartButton.mButtonId = BUTTON_START;
    mStartButton.setOnClickHandler(mOnStartButtonClickHandler, false);
    mStartButton.setOnSelectHandler(mOnButtonSelectHandler);

    addControl(2, &mRegisterButton, 0);
    mRegisterButton.load("button", "FriendRoom", "Register", 1, false, false);
    mRegisterButton.mButtonId = BUTTON_REGISTER;
    mRegisterButton.setOnClickHandler(mOnRegisterButtonClickHandler, false);
    mRegisterButton.setOnSelectHandler(mOnButtonSelectHandler);

    addControl(3, &mBackButton, 0);
    mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
    mBackButton.mButtonId = BUTTON_BACK;
    mBackButton.setOnClickHandler(mOnBackButtonClickHandler, false);
    mBackButton.setOnSelectHandler(mOnButtonSelectHandler);

    addControl(4, &mInstructionText, 0);
    mInstructionText.load();

    mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    mCommentsButton.selectInitial(0);
    mInstructionText.setMessage(MESSAGE_ID_SELECT_COMMENTS);
    SectionMgr::sInstance->mCurSection->createFriendList();
}

void FriendRoom::onActivate() {
    mOpenedPage = OPENED_NONE;
    mResult = RESULT_NONE;
    mIsStarting = false;
    mIsRegisterRequested = false;
    mCommentsButton.selectInitial(0);
    mInstructionText.setMessage(MESSAGE_ID_SELECT_COMMENTS);
    switch (mRole) {
    case ROLE_HOST:
        mStartButton.setPlayerBitfield(1);
        mStartButton.mIsHidden = false;
        break;
    case ROLE_GUEST:
        mStartButton.setPlayerBitfield(0);
        mStartButton.mIsHidden = true;
        break;
    }
    mRegisterButton.setPlayerBitfield(0);
    mRegisterButton.mIsHidden = true;
}

void FriendRoom::onDeactivate() { mRole = ROLE_NONE; }

void FriendRoom::afterControlUpdate() {
    if (getState() == STATE_ACTIVE) {
        if (mRole == ROLE_GUEST && (!NetManager::getInstance()->isAidConnected(0) ||
                                    NetManager::getInstance()->getHostAid() != 0)) {
            switch (mOpenedPage) {
            case OPENED_NONE: {
                MessageBoxTransparent* page = getPage<MessageBoxTransparent>(PAGE_MESSAGE_BOX_TRANSPARENT);
                page->reset();
                page->setMessageWindowText(MESSAGE_ID_ROOM_CLOSED);
                addPageLayer(PAGE_MESSAGE_BOX_TRANSPARENT, 0);
                mOpenedPage = OPENED_ROOM_CLOSED;
                break;
            }
            case OPENED_COMMENTS:
            case OPENED_REGISTER:
            case OPENED_START:
                getPage<FriendRoomMessages>(PAGE_FRIEND_ROOM_MESSAGES)->close();
                break;
            case OPENED_LEAVE:
                getPage<YesNo>(PAGE_VOTERANDOM_MESSAGE_BOX)->mIsClosing = true;
                break;
            }
        } else if (mIsStarting) {
            switch (mOpenedPage) {
            case OPENED_NONE:
                mResult = RESULT_START;
                endStateAnimated(0, 0.0f);
                break;
            case OPENED_COMMENTS:
            case OPENED_REGISTER:
            case OPENED_START:
                getPage<FriendRoomMessages>(PAGE_FRIEND_ROOM_MESSAGES)->close();
                break;
            case OPENED_LEAVE:
                getPage<YesNo>(PAGE_VOTERANDOM_MESSAGE_BOX)->mIsClosing = true;
                break;
            }
        }
    }

    if (mRole == ROLE_HOST && !mIsStarting) {
        if (getPage<FriendRoomManager>(PAGE_FRIEND_ROOM_MANAGER)->hasSeveralConsoles()) {
            mStartButton.setPlayerBitfield(1);
            mStartButton.mIsHidden = false;
        } else {
            if (mStartButton.isSelected()) {
                mCommentsButton.select(0);
            }
            mStartButton.setPlayerBitfield(0);
            mStartButton.mIsHidden = true;
            if (mOpenedPage == OPENED_START) {
                getPage<FriendRoomMessages>(PAGE_FRIEND_ROOM_MESSAGES)->close();
            }
        }
    }

    if (mOpenedPage == OPENED_NONE && SectionMgr::sInstance->mCurSection->isPageTopLayer(this)) {
        bool canRegister = false;
        if (mRole == ROLE_GUEST && !getFriendList()->isFull()) {
            for (u32 i = 0; i < FriendRoomManager::CONSOLE_COUNT; i++) {
                u32 aid = (u8)i;
                if (NetManager::getInstance()->isMyAid(aid)) {
                    continue;
                }
                if (!NetManager::getInstance()->isAidConnected(aid)) {
                    continue;
                }
                if (!USERHandler::getInstance()->hasRecvPacket(aid)) {
                    continue;
                }
                u64 friendCode = USERHandler::getInstance()->getRecvPacket(aid).m_fc;
                if (!getFriendList()->hasFriend(friendCode)) {
                    canRegister = true;
                    break;
                }
            }
        }
        if (canRegister) {
            mRegisterButton.setPlayerBitfield(1);
            mRegisterButton.mIsHidden = false;
            if (mIsRegisterRequested && getState() == STATE_ACTIVE) {
                FriendRoomMessages* page = getPage<FriendRoomMessages>(PAGE_FRIEND_ROOM_MESSAGES);
                page->findCandidates();
                page->mCategory = FriendRoomMessages::CATEGORY_REGISTER;
                addPageLayer(PAGE_FRIEND_ROOM_MESSAGES, 0);
                mInstructionText.setMessage(MESSAGE_ID_CHOOSE_REGISTER);
                mOpenedPage = OPENED_REGISTER;
            }
        } else {
            if (mRegisterButton.isSelected()) {
                mCommentsButton.select(0);
            }
            mRegisterButton.setPlayerBitfield(0);
            mRegisterButton.mIsHidden = true;
        }
    }
    mIsRegisterRequested = false;
}

inline void FriendRoom::leave(Result result) {
    mResult = result;
    endStateAnimated(1, 0.0f);
    getPage<FriendRoomManager>(PAGE_FRIEND_ROOM_MANAGER)->end(1);
}

void FriendRoom::onResume() {
    switch (mOpenedPage) {
    case OPENED_COMMENTS:
    case OPENED_REGISTER:
    case OPENED_START:
        if (mCommentsButton.isSelected()) {
            mInstructionText.setMessage(MESSAGE_ID_SELECT_COMMENTS);
        } else if (mStartButton.isSelected()) {
            mInstructionText.setMessage(MESSAGE_ID_SELECT_START);
        } else if (mRegisterButton.isSelected()) {
            mInstructionText.setMessage(MESSAGE_ID_SELECT_REGISTER);
        } else {
            mInstructionText.setMessage(0);
        }
        break;
    case OPENED_LEAVE: {
        YesNo* page = getPage<YesNo>(PAGE_VOTERANDOM_MESSAGE_BOX);
        if (page->mClickedButtonId == 0 && !mIsStarting) {
            leave(RESULT_LEFT);
        }
        break;
    }
    case OPENED_ROOM_CLOSED:
        leave(RESULT_ROOM_CLOSED);
        break;
    }
    mOpenedPage = OPENED_NONE;
}

void FriendRoom::setRole(s32 role) { mRole = role; }

void FriendRoom::start() {
    NetManager::getInstance()->setToMMSuspensionUnk2();
    mIsStarting = true;
}

void FriendRoom::onCommentsButtonClick(PushButton& button, u32 hudSlotId) {
    getPage<FriendRoomMessages>(PAGE_FRIEND_ROOM_MESSAGES)->mCategory = FriendRoomMessages::CATEGORY_COMMENT;
    addPageLayer(PAGE_FRIEND_ROOM_MESSAGES, 0);
    mInstructionText.setMessage(MESSAGE_ID_COMMENTS);
    mOpenedPage = OPENED_COMMENTS;
}

void FriendRoom::onStartButtonClick(PushButton& button, u32 hudSlotId) {
    getPage<FriendRoomMessages>(PAGE_FRIEND_ROOM_MESSAGES)->mCategory = FriendRoomMessages::CATEGORY_MODE;
    addPageLayer(PAGE_FRIEND_ROOM_MESSAGES, 0);
    mInstructionText.setMessage(MESSAGE_ID_START);
    mOpenedPage = OPENED_START;
}

void FriendRoom::onRegisterButtonClick(PushButton& button, u32 hudSlotId) { mIsRegisterRequested = true; }

void FriendRoom::onBackButtonClick(PushButton& button, u32 hudSlotId) {
    YesNo* page = getPage<YesNo>(PAGE_VOTERANDOM_MESSAGE_BOX);
    page->reset();
    s32 messageId = mRole == ROLE_HOST ? 0xfb4 : 0xfb3;
    page->setMessageBoxMsg(messageId, nullptr);
    page->prepareButton(0, MESSAGE_ID_YES, nullptr, -1, nullptr);
    page->prepareButton(1, MESSAGE_ID_NO, nullptr, -1, nullptr);
    page->mInitialButtonIdx = 1;
    addPageLayer(PAGE_VOTERANDOM_MESSAGE_BOX, 0);
    mOpenedPage = OPENED_LEAVE;
}

void FriendRoom::onButtonSelect(PushButton& button, u32 hudSlotId) {
    switch (button.mButtonId) {
    case BUTTON_COMMENTS:
        mInstructionText.setMessage(MESSAGE_ID_SELECT_COMMENTS);
        break;
    case BUTTON_START:
        mInstructionText.setMessage(MESSAGE_ID_SELECT_START);
        break;
    case BUTTON_REGISTER:
        mInstructionText.setMessage(MESSAGE_ID_SELECT_REGISTER);
        break;
    case BUTTON_BACK:
        mInstructionText.setMessage(0);
        break;
    }
}

void FriendRoom::onBackPress(u32 hudSlotId) {
    YesNo* page = getPage<YesNo>(PAGE_VOTERANDOM_MESSAGE_BOX);
    page->reset();
    s32 messageId = mRole == ROLE_HOST ? 0xfb4 : 0xfb3;
    page->setMessageBoxMsg(messageId, nullptr);
    page->prepareButton(0, MESSAGE_ID_YES, nullptr, -1, nullptr);
    page->prepareButton(1, MESSAGE_ID_NO, nullptr, -1, nullptr);
    page->mInitialButtonIdx = 1;
    addPageLayer(PAGE_VOTERANDOM_MESSAGE_BOX, 0);
    mOpenedPage = OPENED_LEAVE;
}

} // namespace Pages

const f32 FriendMatchingPlayer::SPEED = 3.2f;
const f32 FriendMatchingPlayer::DISTANCE = 50.0f;
const f32 FriendMatchingPlayer::Y = 140.0f;

const char* FriendMatchingPlayer::getTypeName() const { return "FriendMatchingPlayer"; }

FriendMatchingPlayer::FriendMatchingPlayer()
    : mOnMessageShownHandler(this, &FriendMatchingPlayer::onMessageShown) {}

FriendMatchingPlayer::~FriendMatchingPlayer() {}

void FriendMatchingPlayer::load(MiiGroup* miiGroup, u32 aid, u32 playerIdx) {
    mMiiGroup = miiGroup;
    mAid = aid;
    mPlayerIdx = playerIdx;
    mMiiIdx = (u8)playerIdx + (u8)aid * 2;

    ControlLoader loader(this);
    const char* animations[] = {
        "Loop",     "Loop",     nullptr,                                        //
        "Select",   "Free",     "FreeToSelect", "Select", "SelectToFree", nullptr, //
        "SelectIn", "SelectIn", "SelectStop",   nullptr,                        //
        "OK",       "OK",       "OKStop",       nullptr,                        //
        "Fade",     "Hide",     "Fadein",       "Show",   "Fadeout",      nullptr, //
        nullptr,
    };
    loader.load("globe", "FriendMatchingPlayer", "FriendMatchingPlayer", animations);
    mPane = getPaneByName("all_null");
    if (::System::SystemManager::sInstance->mAspectRatio == 1) {
        nw4r::math::VEC2 scale;
        scale.x = 1.2f;
        scale.y = 1.2f;
        mPane->SetScale(scale);
    }
}

void FriendMatchingPlayer::initSelf() {
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_LOOP).playAnimationAtFrameAndDisable(0, 0.0f);
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT).playAnimationAtFrame(0, 0.0f);
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT_IN).playAnimationAtFrame(1, 0.0f);
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_OK).playAnimationAtFrame(1, 0.0f);
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE).playAnimationAtFrame(ANIMATION_HIDE, 0.0f);
    setPicturePane("chara", "no_linkmii");
    setPicturePane("chara_light_01", "no_linkmii");
    setPicturePane("chara_light_02", "no_linkmii");
    mHasMii = false;
}

void FriendMatchingPlayer::onUpdate() {
    s32 animation = mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE).mCurAnimation;
    if (animation == ANIMATION_FADE_IN || animation == ANIMATION_SHOW) {
        nw4r::lyt::Pane* pane = mPane;
        f32 targetX = mTargetX;
        f32 x = pane->mTranslate.x;
        if (x - targetX > SPEED) {
            x -= SPEED;
        } else if (x - targetX < -SPEED) {
            x += SPEED;
        } else {
            x = targetX;
        }
        mPane->SetTranslate(nw4r::math::VEC2(x, Y));
        if (mMiiGroup->hasMiiTexObjs(mMiiIdx) == true && !mHasMii) {
            setMiiPane("chara", *mMiiGroup, mMiiIdx, 2);
            setMiiPane("chara_light_01", *mMiiGroup, mMiiIdx, 2);
            setMiiPane("chara_light_02", *mMiiGroup, mMiiIdx, 2);
            mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT_IN).playAnimationAtFrame(0, 0.0f);
            mAnimator.getAnimationGroupById(ANIMATION_GROUP_OK).playAnimationAtFrame(0, 0.0f);
            mHasMii = true;
            playSound(SOUND_ID_MII, -1);
        }
    }
}

void FriendMatchingPlayer::appear(s32 position, s32 playerCount) {
    f32 center = 0.5f * (playerCount - 1);
    f32 x = DISTANCE * (position - center);
    mTargetX = x;
    mPane->SetTranslate(nw4r::math::VEC2(x, Y));
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE).playAnimationAtFrame(ANIMATION_FADE_IN, 0.0f);
    setPicturePane("chara", "no_linkmii");
    setPicturePane("chara_light_01", "no_linkmii");
    setPicturePane("chara_light_02", "no_linkmii");
    mHasMii = false;
    playSound(SOUND_ID_PLAYER, -1);
}

void FriendMatchingPlayer::moveTo(s32 position, s32 playerCount) {
    f32 center = 0.5f * (playerCount - 1);
    mTargetX = DISTANCE * (position - center);
}

void FriendMatchingPlayer::disappear() {
    AnimationGroup& group = mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE);
    switch (group.mCurAnimation) {
    case ANIMATION_FADE_IN:
        group.playAnimationAtPercent(ANIMATION_FADE_OUT, 1.0f - group.getPercent(group.mCurAnimation));
        break;
    case ANIMATION_SHOW:
        group.playAnimationAtFrame(ANIMATION_FADE_OUT, 0.0f);
        break;
    }
}

void FriendMatchingPlayer::onMessageShown(const Mii& mii) {
    if (mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE).mCurAnimation == ANIMATION_SHOW) {
        if (mMiiGroup->hasMiiTexObjs(mMiiIdx)) {
            mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT_IN).playAnimationAtFrame(0, 0.0f);
            mAnimator.getAnimationGroupById(ANIMATION_GROUP_OK).playAnimationAtFrame(0, 0.0f);
        }
    }
}

namespace Pages {

FriendRoomManager::FriendRoomManager() {}

FriendRoomManager::~FriendRoomManager() {}

void FriendRoomManager::onInit() {
    mManipulatorManager.init(0, false);
    setManipulatorManager(&mManipulatorManager);
    mMiiGroup.init(PLAYER_CONTROL_COUNT, 4, getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM2]);
    initControlGroup(PLAYER_CONTROL_COUNT + 2);
    addControl(0, &mTitleText, 0);
    mTitleText.load(0);
    mTitleText.setMessage(MESSAGE_ID_TITLE);
    FriendMatchingPlayer* player;
    for (u32 aid = 0; aid < CONSOLE_COUNT; aid++) {
        for (u32 playerIdx = 0; playerIdx < 2; playerIdx++) {
            u8 idx = getMiiIdx(aid, playerIdx);
            player = &mPlayers[idx];
            addControl(idx + 1, player, 0);
            player->load(&mMiiGroup, (u8)aid, (u8)playerIdx);
        }
    }
    addControl(PLAYER_CONTROL_COUNT + 1, &mBusySymbol, 0);
    mBusySymbol.load("message_window", "FriendRoomBusySymbol", "BusySymbol");
}

void FriendRoomManager::onActivate() {
    mIsEnding = false;
    mEndAnimDirection = 0;
    addPageLayer(PAGE_FRIEND_ROOM, 0);
    // Writes past the end of the array, but the next statements set all of that.
    for (int i = 0; i < PLAYER_CONTROL_COUNT; i++) {
        mPlayerMiiIdxs[i] = -1;
    }
    mPlayerCount = 0;
    mMessages.reset();
    mTimer = -1;
    mMode = ROOM_MODE_NONE;
    mIsStarting = false;
    mSequence = 0;
    for (int i = 0; i < CONSOLE_COUNT; i++) {
        mIsRequestedBy[i] = false;
    }
    mMiiGroup.reset();
}

void FriendRoomManager::afterEntranceAnimations() {
    if (getPage<FriendRoomWaiting>(PAGE_FRIEND_ROOM_WAITING)->mRole == FriendRoomWaiting::ROLE_GUEST) {
        RoomMessage message;
        message.mFields.type = RoomMessage::TYPE_JOIN;
        message.mFields.parameter = 0;
        message.mFields.sequence = getNextSequence();
        ROOMHandler::getInstance()->setAllToSendPackets(message.mPacket);
        setOutgoing(message);
    }
}

void FriendRoomManager::beforeExitAnimations() {
    Globe* globe = getPage<Globe>(PAGE_GLOBE);
    if (mAnimDirection == 0) {
        globe->setView2();
    } else {
        globe->setView1();
    }
}

void FriendRoomManager::onDeactivate() {
    UI::FriendList* friendList = getFriendList();
    if (friendList->isUpdating()) {
        friendList->stopSendingFriendCodes();
    }
}

//! The number of this console in the room.
static inline u8 getMyAid(const NetManager* netManager) {
    const u8* aid = &netManager->m_matchMakingInfos[0].m_myAid;
    aid += netManager->m_currMMInfo * sizeof(NetManager::MatchMakingInfo);
    return *aid;
}

void FriendRoomManager::afterControlUpdate() {
    Page* base;
    u32 type;
    if (getState() == STATE_ACTIVE) {
        if (mIsEnding) {
            endStateAnimated(mEndAnimDirection, 0.0f);
        }

        for (s32 i = 0; i < mPlayerCount;) {
            u32 miiIdx = (u8)mPlayerMiiIdxs[i];
            const u8 aid = getAid(miiIdx);
            if (!NetManager::getInstance()->isAidConnected(aid)) {
                mPlayers[miiIdx].disappear();
                mMiiGroup.deleteMii(miiIdx);
                mMessages.removePlayer(aid);
                mIsRequestedBy[aid] = false;
                for (s32 j = i; j < mPlayerCount - 1; j++) {
                    mPlayerMiiIdxs[j] = mPlayerMiiIdxs[j + 1];
                }
                mPlayerMiiIdxs[mPlayerCount - 1] = -1;
                mPlayerCount--;
            } else {
                i++;
            }
        }

        for (u32 i = 0; i < RoomMessageQueue::AID_COUNT; i++) {
            NetManager* net = NetManager::getInstance();
            if (!net->isAidConnected(i)) {
                continue;
            }
            bool isKnown = false;
            for (s32 j = 0; j < mPlayerCount; j++) {
                if ((u8)i == getAid(mPlayerMiiIdxs[j])) {
                    isKnown = true;
                    break;
                }
            }
            if (isKnown) {
                continue;
            }
            const u8 playerCount = NetManager::getInstance()->getPlayerCountForAid(i);
            for (s32 playerIdx = 0; playerIdx < playerCount; playerIdx++) {
                u8 miiIdx = getMiiIdx(i, playerIdx);
                mPlayerMiiIdxs[mPlayerCount] = miiIdx;
                mPlayerCount++;
                FriendMatchingPlayer* player = &mPlayers[miiIdx];
                player->appear(mPlayerCount - 1, mPlayerCount);
            }
        }

        for (s32 i = 0; i < mPlayerCount; i++) {
            mPlayers[mPlayerMiiIdxs[i]].moveTo(i, mPlayerCount);
        }

        for (u32 i = 0; i < CONSOLE_COUNT; i++) {
            if (!NetManager::getInstance()->isAidConnected((u8)i)) {
                continue;
            }
            const u8 playerCount = NetManager::getInstance()->getPlayerCountForAid((u8)i);
            for (s32 playerIdx = 0; playerIdx < playerCount; playerIdx++) {
                u8 miiIdx = getMiiIdx(i, playerIdx);
                if (mMiiGroup.hasMii(miiIdx)) {
                    continue;
                }
                if (NetManager::getInstance()->isMyAid((u8)i)) {
                    mMiiGroup.copyMiiFrom(SectionMgr::sInstance->mSectionParams->mLocalPlayerMiis, playerIdx, miiIdx);
                } else if (USERHandler::getInstance()->hasRecvPacket((u8)i)) {
                    mMiiGroup.loadPlayerMii(miiIdx, (u8)i, (u8)playerIdx);
                    if (playerIdx == 0) {
                        s32 friendIdx = getFriendList()->updateFriendData((u8)i);
                        if (friendIdx >= 0) {
                            Page* base = SectionMgr::sInstance->mCurSection->mPages[PAGE_FRIEND_LIST];
                            FriendList* page = castPage<FriendList>(base);
                            page->addNewFriend(friendIdx);
                        }
                    }
                }
            }
        }
        mMessages.update();
        if (mTimer >= 0) {
            mTimer++;
        }

        if (mIsStarting) {
            NetManager* netManager = NetManager::getInstance();
            const NetManager::MatchMakingInfo& info = netManager->getMatchMakingInfo();
            if (info.m_matchingSuspended || info.m_numConnectedConsoles <= 1 || info.m_hostAid != 0 ||
                !(info.m_fullAidBitmap & 1)) {
                if (mTimer > CLOSED_DURATION) {
                    end(0);
                }
            } else if (mTimer > START_TIMEOUT) {
                Page* base = SectionMgr::sInstance->mCurSection->mPages[PAGE_FRIEND_ROOM];
                FriendRoom* page = castPage<FriendRoom>(base);
                page->mResult = FriendRoom::RESULT_TIMED_OUT;
                end(0);
            } else {
                netManager->setToMMSuspensionUnk2();
            }
        } else {
            base = SectionMgr::sInstance->mCurSection->mPages[PAGE_GLOBE];
            Globe* globe = castPage<Globe>(base);
            bool canShow = false;
            if (!mIsStarting) {
                if (mMessages.mCount <= 0) {
                    if (mTimer > IDLE_DURATION) {
                        globe->setView0();
                        mTimer = -1;
                    }
                } else if (mIsStarting) {
                    if ((u32)mTimer > MESSAGE_DURATION_STARTING) {
                        canShow = true;
                    }
                } else if (mMessages.mCount < MANY_MESSAGES) {
                    if ((u32)mTimer > MESSAGE_DURATION) {
                        canShow = true;
                    }
                } else {
                    if ((u32)mTimer > MESSAGE_DURATION_MANY) {
                        canShow = true;
                    }
                }
            }
            if (canShow) {
                u8 sender;
                u8 recipient;
                RoomMessage message;
                mMessages.pop(&sender, &recipient, &message);

                type = message.mFields.type;
                if (type == RoomMessage::TYPE_START && (NetManager::getInstance()->getHostAid() != 0 ||
                                                        !NetManager::getInstance()->isAidConnected(0))) {
                    mIsStarting = true;
                    Page* base = SectionMgr::sInstance->mCurSection->mPages[PAGE_FRIEND_ROOM];
                    FriendRoom* page = castPage<FriendRoom>(base);
                    page->mResult = FriendRoom::RESULT_START_FAILED;
                } else {
                    bool isRequested = false;
                    if (type == RoomMessage::TYPE_REGISTER_FRIEND) {
                        u8 myAid = getMyAid(NetManager::getInstance());
                        if (recipient == myAid) {
                            u64 friendCode = USERHandler::getInstance()->getRecvPacket(sender).m_fc;
                            isRequested = getFriendList()->hasFriend(friendCode);
                        } else if (sender == myAid) {
                            isRequested = mIsRequestedBy[recipient];
                        }
                    }
                    u32 bmgId = getMessageBmg(message, isRequested);

                    u16 longitude = 0;
                    u16 latitude = 0;
                    u32 location = -1;
                    if (NetManager::getInstance()->isMyAid(sender)) {
                        SaveDataManager_getLongitude(SaveDataManager::spInstance, &longitude);
                        SaveDataManager_getLatitude(SaveDataManager::spInstance, &latitude);
                        SaveManager_getLocation(SaveDataManager::spInstance, &location);
                    } else {
                        longitude = USERHandler::getInstance()->getRecvPacket(sender).m_longitude;
                        latitude = USERHandler::getInstance()->getRecvPacket(sender).m_latitude;
                        location = USERHandler::getInstance()->getRecvPacket(sender).m_location;
                    }

                    u32 globeType = Globe::MESSAGE_NORMAL;
                    switch (type) {
                    case RoomMessage::TYPE_START:
                        globeType = Globe::MESSAGE_START;
                        break;
                    case RoomMessage::TYPE_REGISTER_FRIEND:
                        globeType = Globe::MESSAGE_REGISTER_FRIEND;
                        break;
                    case RoomMessage::TYPE_JOIN:
                        globeType = Globe::MESSAGE_NORMAL;
                        break;
                    case RoomMessage::TYPE_COMMENT:
                        globeType = Globe::MESSAGE_NORMAL;
                        break;
                    }

                    Mii* recipientMii;
                    u32 senderIdx = sender * 2;
                    recipientMii = mMiiGroup.getMii(getMiiIdx(recipient, 0));
                    Mii* senderMii = mMiiGroup.getMii((u8)senderIdx);
                    globe->setMessage(*senderMii, longitude, latitude, location, bmgId, globeType, recipientMii,
                                      &mPlayers[(u8)senderIdx].mOnMessageShownHandler);
                    mTimer = 0;
                    if (type == RoomMessage::TYPE_REGISTER_FRIEND) {
                        mIsRequestedBy[sender] = true;
                    }
                    if (type == RoomMessage::TYPE_START) {
                        mIsStarting = true;
                    }
                }
            }
        }
    }
    mBusySymbol.mIsHidden = !mIsStarting;
}

void FriendRoomManager::end(s32 animDirection) {
    mIsEnding = true;
    mEndAnimDirection = animDirection;
}

bool FriendRoomManager::hasSeveralConsoles() const {
    s32 previous = -1;
    for (s32 i = 0; i < mPlayerCount; i++) {
        s32 aid = getAid(mPlayerMiiIdxs[i]);
        if (previous >= 0 && aid != previous) {
            return true;
        }
        previous = aid;
    }
    return false;
}

u32 FriendRoomManager::getMessageBmg(RoomMessage message, bool isRequested) {
    switch (message.mFields.type) {
    case RoomMessage::TYPE_START: {
        const u32 bmgIds[RoomMessage::MODE_COUNT] = {0x100e, 0x100f, 0x1010, 0x1011};
        u32 mode = message.mFields.parameter;
        if (mode < RoomMessage::MODE_COUNT) {
            return bmgIds[mode];
        }
        break;
    }
    case RoomMessage::TYPE_REGISTER_FRIEND:
        if (message.mFields.parameter == 0) {
            return isRequested ? MESSAGE_ID_REGISTER_BACK : MESSAGE_ID_REGISTER;
        }
        break;
    case RoomMessage::TYPE_JOIN:
        if (message.mFields.parameter == 0) {
            return MESSAGE_ID_JOINED;
        }
        break;
    case RoomMessage::TYPE_COMMENT: {
        const u32 bmgIds[RoomMessage::COMMENT_COUNT] = {
            0x1194, 0x1195, 0x1196, 0x1197, 0x1198, 0x1199, 0x119a, 0x119b, 0x119c, 0x119d, 0x119e, 0x119f,
            0x11a0, 0x11a1, 0x11a2, 0x11a3, 0x11a4, 0x11a5, 0x11a6, 0x11a7, 0x11a8, 0x11a9, 0x11aa, 0x11ab,
            0x11ac, 0x11ad, 0x11ae, 0x11af, 0x11b0, 0x11b1, 0x11b2, 0x11b3, 0x11b4, 0x11b5, 0x11b6, 0x11b7,
            0x11b8, 0x11b9, 0x11ba, 0x11bb, 0x11bc, 0x11bd, 0x11be, 0x11bf, 0x11c0, 0x11c1, 0x11c2, 0x11c3,
            0x11c4, 0x11c5, 0x11c6, 0x11c7, 0x11c8, 0x11c9, 0x11ca, 0x11cb, 0x11cc, 0x11cd, 0x11ce, 0x11cf,
            0x11d0, 0x11d1, 0x11d2, 0x11d3, 0x11d4, 0x11d5, 0x11d6, 0x11d7, 0x11d8, 0x11d9, 0x11da, 0x11db,
            0x11dc, 0x11dd, 0x11de, 0x11df, 0x11e0, 0x11e1, 0x11e2, 0x11e3, 0x11e4, 0x11e5, 0x11e6, 0x11e7,
            0x11e8, 0x11e9, 0x11ea, 0x11eb, 0x11ec, 0x11ed, 0x11ee, 0x11ef, 0x11f0, 0x11f1, 0x11f2, 0x11f3,
        };
        u32 comment = message.mFields.parameter;
        if (comment < RoomMessage::COMMENT_COUNT) {
            return bmgIds[comment];
        }
        break;
    }
    }
    return 0;
}

} // namespace Pages

bool RoomMessage::isValid() const {
    switch (mFields.type) {
    case TYPE_START:
        return mFields.parameter < MODE_COUNT;
    case TYPE_REGISTER_FRIEND:
        return mFields.parameter == 0;
    case TYPE_JOIN:
        return mFields.parameter == 0;
    case TYPE_COMMENT:
        return mFields.parameter < COMMENT_COUNT;
    default:
        return false;
    }
}

namespace Pages {

void FriendRoomManager::setOutgoing(const RoomMessage& message) { mMessages.setOutgoing(message); }

void FriendRoomManager::setOutgoing(const RoomMessage& message, u8 recipient) {
    mMessages.setOutgoing(message, recipient);
}

u8 FriendRoomManager::getNextSequence() {
    mSequence++;
    return mSequence;
}

} // namespace Pages

RoomMessageQueue::RoomMessageQueue() {}

RoomMessageQueue::~RoomMessageQueue() {}

void RoomMessageQueue::reset() {
    mCount = 0;
    for (int i = 0; i < AID_COUNT; i++) {
        mPrevious[i].reset();
    }
    mPreviousRecipient = 0xff;
    mOutgoing.reset();
}

void RoomMessageQueue::update() {
    Pages::FriendRoomManager* page = getPage<Pages::FriendRoomManager>(PAGE_FRIEND_ROOM_MANAGER);
    for (u32 i = 0; i < AID_COUNT; i++) {
        if (!NetManager::getInstance()->isAidConnected(i)) {
            continue;
        }
        if (!page->mMiiGroup.hasMii(getMiiIdx(i, 0))) {
            continue;
        }
        if ((u8)i == NetManager::getInstance()->getMatchMakingInfo().m_myAid) {
            RoomMessage message = mOutgoing;
            if (message.mPacket != mPrevious[(u8)i].mPacket || mOutgoingRecipient != mPreviousRecipient) {
                if (message.mFields.type == RoomMessage::TYPE_START) {
                    removeChat();
                }
                push(i, mOutgoingRecipient, message);
                mPrevious[(u8)i].mPacket = message.mPacket;
                mPreviousRecipient = mOutgoingRecipient;
            }
        } else {
            RoomMessage message;
            message.mPacket = ROOMHandler::getInstance()->getRecvPacket((u8)i);
            if (message.mPacket != mPrevious[(u8)i].mPacket) {
                if (message.mFields.type == RoomMessage::TYPE_START) {
                    removeChat();
                }
                push(i, NetManager::getInstance()->getMatchMakingInfo().m_myAid, message);
                mPrevious[(u8)i].mPacket = message.mPacket;
            }
        }
    }
}

bool RoomMessageQueue::pop(u8* sender, u8* recipient, RoomMessage* message) {
    if (mCount <= 0) {
        return false;
    }
    *sender = mEntries[0].mSender;
    *recipient = mEntries[0].mRecipient;
    message->mPacket = mEntries[0].mMessage.mPacket;
    for (s32 i = 0; i < mCount - 1; i++) {
        mEntries[i] = mEntries[i + 1];
    }
    mCount--;
    return true;
}

void RoomMessageQueue::removePlayer(u32 aid) {
    for (s32 i = 0; i < mCount;) {
        Entry* entry = &mEntries[i];
        if ((aid == entry->mSender || aid == entry->mRecipient) &&
            entry->mMessage.mFields.type != RoomMessage::TYPE_START) {
            for (s32 j = i; j < mCount - 1; j++) {
                mEntries[j] = mEntries[j + 1];
            }
            mCount--;
        } else {
            i++;
        }
    }
    mPrevious[(u8)aid].reset();
}

void RoomMessageQueue::setOutgoing(const RoomMessage& message) {
    mOutgoing.mPacket = message.mPacket;
    mOutgoingRecipient = NetManager::getInstance()->getMatchMakingInfo().m_myAid;
}

void RoomMessageQueue::setOutgoing(const RoomMessage& message, u8 recipient) {
    mOutgoing.mPacket = message.mPacket;
    mOutgoingRecipient = recipient;
}

static inline void setMode(const RoomMessage& message) {
    Pages::FriendRoomManager* page = getPage<Pages::FriendRoomManager>(PAGE_FRIEND_ROOM_MANAGER);
    page->mMode = (RoomMode)message.mFields.parameter;
}

void RoomMessageQueue::push(u8 sender, u8 recipient, RoomMessage message) {
    if (!message.isValid()) {
        return;
    }
    if (mCount < CAPACITY) {
        mEntries[mCount].mSender = sender;
        mEntries[mCount].mRecipient = recipient;
        mEntries[mCount].mMessage = message;
        mCount++;
    } else {
        // Replace the message with the highest type.
        u32 highest = message.mPacket;
        s32 idx = -1;
        for (s32 i = 0; i < mCount; i++) {
            if (mEntries[i].mMessage.mPacket > highest) {
                idx = i;
                highest = mEntries[i].mMessage.mPacket;
            }
        }
        if (idx >= 0) {
            // This should start at idx. The packet is always larger than the count, so that the
            // last message is replaced instead.
            for (s32 i = highest; i < mCount - 1; i++) {
                mEntries[i] = mEntries[i + 1];
            }
            mEntries[mCount - 1].mSender = sender;
            mEntries[mCount - 1].mRecipient = recipient;
            mEntries[mCount - 1].mMessage = message;
        }
    }
    if (message.mFields.type == RoomMessage::TYPE_START) {
        getPage<Pages::FriendRoom>(PAGE_FRIEND_ROOM)->start();
        setMode(message);
    }
}

//! Once the race is about to start, nothing else matters.
void RoomMessageQueue::removeChat() {
    for (s32 i = 0; i < mCount;) {
        u32 type = mEntries[i].mMessage.mFields.type;
        if (type == RoomMessage::TYPE_JOIN || type == RoomMessage::TYPE_COMMENT) {
            for (s32 j = i; j < mCount - 1; j++) {
                mEntries[j] = mEntries[j + 1];
            }
            mCount--;
        } else {
            i++;
        }
    }
}

const char* MessageSelectControl::getTypeName() const { return "MessageSelectControl"; }

MessageSelectControl::MessageSelectControl() {}

MessageSelectControl::~MessageSelectControl() {}

void MessageSelectControl::load() {
    {
        ControlLoader loader(this);
        const char* animations[] = {
            "Slide", "Hide", "SlideInFromLeft", "SlideInFromRight", "Show", "SlideOutToLeft", "SlideOutToRight",
            nullptr, nullptr,
        };
        loader.load("globe", "CommentSelectBase", "CommentSelect", animations);
        mAnimator.getAnimationGroupById(0).playAnimationAtFrame(ANIMATION_HIDE, 0.0f);
    }
    initControlGroup(BUTTON_COUNT);
    for (int i = 0; i < BUTTON_COUNT; i++) {
        addControl(i, &mButtons[i]);
        mButtons[i].load("button", "CommentSelectOption", "Option", 1, false, false);
        char paneName[16];
        snprintf(paneName, sizeof(paneName) - 1, "Option%d", i);
        mButtons[i].setRootPane(paneName);
        mButtons[i].mButtonId = i;
    }
}

void MessageSelectControl::initSelf() {}

void MessageSelectControl::onUpdate() {
    s32 animation = mAnimator.getAnimationGroupById(0).mCurAnimation;
    if ((animation == ANIMATION_SLIDE_IN_FROM_LEFT || animation == ANIMATION_SLIDE_IN_FROM_RIGHT) &&
        !mAnimator.getAnimationGroupById(0).mIsActive) {
        for (int i = 0; i < BUTTON_COUNT; i++) {
            if (mButtons[i].mButtonId >= 0) {
                mButtons[i].setPlayerBitfield(1);
                if (i == 0) {
                    mButtons[i].select(0);
                }
            }
        }
        mAnimator.getAnimationGroupById(0).playAnimationAtFrame(ANIMATION_SHOW, 0.0f);
    }
    mIsHidden = mAnimator.getAnimationGroupById(0).mCurAnimation == ANIMATION_HIDE;
}

void MessageSelectControl::setPositionAnim(Element& element, f32 frame) {
    f32 scale;
    if (frame > 0.0f) {
        scale = 1.0f - frame;
    } else {
        scale = 1.0f + frame;
    }
    element.scale.x = scale;
    element.scale.y = scale;
    solve_screenSpace();
}

void MessageSelectControl::show() {
    mAnimator.getAnimationGroupById(0).playAnimationAtFrame(ANIMATION_SHOW, 0.0f);
    for (int i = 0; i < BUTTON_COUNT; i++) {
        if (mButtons[i].mButtonId >= 0) {
            mButtons[i].setPlayerBitfield(1);
        } else {
            mButtons[i].setPlayerBitfield(0);
        }
    }
}

void MessageSelectControl::hide() {
    mAnimator.getAnimationGroupById(0).playAnimationAtFrame(ANIMATION_HIDE, 0.0f);
    for (int i = 0; i < BUTTON_COUNT; i++) {
        mButtons[i].setPlayerBitfield(0);
    }
}

void MessageSelectControl::slideIn(bool isFromRight) {
    if (isFromRight) {
        mAnimator.getAnimationGroupById(0).playAnimationAtFrame(ANIMATION_SLIDE_IN_FROM_RIGHT, 0.0f);
    } else {
        mAnimator.getAnimationGroupById(0).playAnimationAtFrame(ANIMATION_SLIDE_IN_FROM_LEFT, 0.0f);
    }
}

void MessageSelectControl::slideOut(bool isToLeft) {
    if (isToLeft) {
        mAnimator.getAnimationGroupById(0).playAnimationAtFrame(ANIMATION_SLIDE_OUT_TO_LEFT, 0.0f);
    } else {
        mAnimator.getAnimationGroupById(0).playAnimationAtFrame(ANIMATION_SLIDE_OUT_TO_RIGHT, 0.0f);
    }
    for (int i = 0; i < BUTTON_COUNT; i++) {
        mButtons[i].setPlayerBitfield(0);
    }
}

bool MessageSelectControl::isShown() const {
    return mAnimator.getAnimationGroupById(0).mCurAnimation == ANIMATION_SHOW;
}

bool MessageSelectControl::isHidden() const {
    return mAnimator.getAnimationGroupById(0).mCurAnimation == ANIMATION_HIDE;
}

void MessageSelectControl::setButton(s32 idx, s32 id, u32 bmgId, const Text::Info* text) {
    mButtons[idx].mButtonId = id;
    if (id >= 0) {
        mButtons[idx].mIsHidden = false;
        mButtons[idx].setMessage(bmgId, text);
    } else {
        mButtons[idx].mIsHidden = true;
    }
}

void MessageSelectControl::setOnClickHandler(const PtmfHolderBase_2A<void, PushButton&, u32>& handler) {
    for (int i = 0; i < BUTTON_COUNT; i++) {
        mButtons[i].setOnClickHandler(handler, false);
    }
}

void MessageSelectControl::selectInitialButton(u32 hudSlotId, s32 idx) { mButtons[idx].selectInitial(hudSlotId); }

s32 MessageSelectControl::getSelectedButton() const {
    for (int i = 0; i < BUTTON_COUNT; i++) {
        if (mButtons[i].isSelected()) {
            return i;
        }
    }
    return -1;
}

namespace Pages {

FriendRoomMessages::FriendRoomMessages()
    : mOnCommentButtonClickHandler(this, &FriendRoomMessages::onCommentButtonClick),
      mOnModeButtonClickHandler(this, &FriendRoomMessages::onModeButtonClick),
      mOnRegisterButtonClickHandler(this, &FriendRoomMessages::onRegisterButtonClick),
      mOnRightArrowPressHandler(this, &FriendRoomMessages::onRightArrowPress),
      mOnLeftArrowPressHandler(this, &FriendRoomMessages::onLeftArrowPress),
      mOnBackButtonClickHandler(this, &FriendRoomMessages::onBackButtonClick),
      mOnBackPressHandler(this, &FriendRoomMessages::onBackPress) {}

FriendRoomMessages::~FriendRoomMessages() {}

void FriendRoomMessages::onInit() {
    mManipulatorManager.init(1, false);
    setManipulatorManager(&mManipulatorManager);
    mManipulatorManager.setDistanceFunc(1);
    initControlGroup(7);

    addControl(0, &mBackground, 0);
    {
        ControlLoader loader(&mBackground);
        loader.load("control", "CommentSelectBG", "CommentSelectBG", nullptr);
    }
    addControl(1, &mMessageControls[0], 0);
    mMessageControls[0].load();
    addControl(2, &mMessageControls[1], 0);
    mMessageControls[1].load();
    addControl(3, &mArrows, 0);
    mArrows.load("button", "CommentSelectArrowRight", "ButtonArrowRight", "CommentSelectArrowLeft", "ButtonArrowLeft",
                 1, false, false);
    addControl(4, &mPageNumber, 0);
    {
        ControlLoader loader(&mPageNumber);
        loader.load("control", "MessageSelectPageNum", "MessageSelectPageNum", nullptr);
    }
    addControl(5, &mObiBottom, 0);
    {
        ControlLoader loader(&mObiBottom);
        loader.load("bg", "FriendRoomMessageSelectObiBottom", "MenuObiBottom", nullptr);
    }
    addControl(6, &mBackButton, 0);
    mBackButton.load("button", "FriendRoomMessageSelectBack", "ButtonBack", 1, false, true);

    mArrows.setRightArrowHandler(mOnRightArrowPressHandler);
    mArrows.setLeftArrowHandler(mOnLeftArrowPressHandler);
    mBackButton.setOnClickHandler(mOnBackButtonClickHandler, false);
    mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    mBackButton.selectInitial(0);
    mLastPageIdx = 0;
    mLastButtonIdx = 0;
    SectionMgr::sInstance->mCurSection->createFriendList();
    mMiiGroup.init(MAX_CANDIDATE_COUNT, 0, nullptr);
    mCandidateCount = 0;
}

void FriendRoomMessages::onActivate() {
    mIsEnding = false;
    mEndDelay = 0.0f;
    mBackButton.selectInitial(0);
    mCurrentControl = &mMessageControls[0];
    mOtherControl = &mMessageControls[1];
    switch (mCategory) {
    case CATEGORY_COMMENT:
        mMessageCount = RoomMessage::COMMENT_COUNT;
        mMessageControls[0].setOnClickHandler(mOnCommentButtonClickHandler);
        mMessageControls[1].setOnClickHandler(mOnCommentButtonClickHandler);
        mBackground.setPaneVisibility("blue_null", true);
        mBackground.setPaneVisibility("yellow_null", false);
        mBackground.setPaneVisibility("pink_null", false);
        break;
    case CATEGORY_MODE:
        mMessageCount = RoomMessage::MODE_COUNT;
        mMessageControls[0].setOnClickHandler(mOnModeButtonClickHandler);
        mMessageControls[1].setOnClickHandler(mOnModeButtonClickHandler);
        mBackground.setPaneVisibility("blue_null", false);
        mBackground.setPaneVisibility("yellow_null", false);
        mBackground.setPaneVisibility("pink_null", true);
        break;
    case CATEGORY_REGISTER:
        mMessageCount = mCandidateCount;
        mMessageControls[0].setOnClickHandler(mOnRegisterButtonClickHandler);
        mMessageControls[1].setOnClickHandler(mOnRegisterButtonClickHandler);
        mBackground.setPaneVisibility("blue_null", false);
        mBackground.setPaneVisibility("yellow_null", true);
        mBackground.setPaneVisibility("pink_null", false);
        break;
    }
    mPageCount = (mMessageCount - 1) / MessageSelectControl::BUTTON_COUNT + 1;
    if (mCategory == CATEGORY_COMMENT) {
        mPageIdx = mLastPageIdx;
    } else {
        mPageIdx = 0;
    }
    mArrows.setArrowsEnabled(mPageCount > 1, mPageCount > 1);
    updateMessages();
    mCurrentControl->show();
    mOtherControl->hide();
    if (mMessageCount > 0) {
        if (mCategory == CATEGORY_COMMENT) {
            mCurrentControl->selectInitialButton(0, mLastButtonIdx);
        } else {
            mCurrentControl->selectInitialButton(0, 0);
        }
    }
}

void FriendRoomMessages::onDeactivate() {
    if (mCategory == CATEGORY_COMMENT) {
        mLastPageIdx = mPageIdx;
        mLastButtonIdx = mCurrentControl->getSelectedButton();
        if (mLastButtonIdx < 0) {
            mLastButtonIdx = 0;
        }
    }
    mCategory = CATEGORY_NONE;
}

void FriendRoomMessages::beforeControlUpdate() {
    if (getState() == STATE_ACTIVE && mIsEnding) {
        if (mCurrentControl->getAnimation() == MessageSelectControl::ANIMATION_SHOW &&
        mOtherControl->getAnimation() == MessageSelectControl::ANIMATION_HIDE) {
            endStateAnimated(1, mEndDelay);
        }
    }
}

s32 FriendRoomMessages::findCandidates() {
    FriendRoomManager* page = getPage<FriendRoomManager>(PAGE_FRIEND_ROOM_MANAGER);
    mMiiGroup.reset();
    mCandidateCount = 0;
    // Those who have registered this player come first.
    for (int i = 0; i < 2; i++) {
        bool isRequested = i == 0;
        for (u8 aid = 0; aid < FriendRoomManager::CONSOLE_COUNT; aid++) {
            if (NetManager::getInstance()->isMyAid(aid)) {
                continue;
            }
            if (!NetManager::getInstance()->isAidConnected(aid)) {
                continue;
            }
            if (!USERHandler::getInstance()->hasRecvPacket(aid)) {
                continue;
            }
            if (isRequested != page->mIsRequestedBy[aid]) {
                continue;
            }
            u64 friendCode = USERHandler::getInstance()->getRecvPacket(aid).m_fc;
            if (getFriendList()->hasFriend(friendCode)) {
                continue;
            }
            mCandidates[mCandidateCount].mFriendCode = friendCode;
            mCandidates[mCandidateCount].mLocation = USERHandler::getInstance()->getRecvPacket(aid).m_location;
            mCandidates[mCandidateCount].mLongitude = USERHandler::getInstance()->getRecvPacket(aid).m_longitude;
            mCandidates[mCandidateCount].mLatitude = USERHandler::getInstance()->getRecvPacket(aid).m_latitude;
            mCandidates[mCandidateCount].mWiiCode = USERHandler::getInstance()->getRecvPacket(aid).m_wiiFc;
            mCandidates[mCandidateCount].mAid = aid;
            mCandidates[mCandidateCount].mRegion = USERHandler::getInstance()->getRecvPacket(aid).m_gameRegion;
            mCandidates[mCandidateCount].mIsRequested = isRequested;
            mMiiGroup.loadPlayerMii(mCandidateCount, aid, 0);
            mCandidateCount++;
        }
    }
    return mCandidateCount;
}

void FriendRoomMessages::close() {
    mIsEnding = true;
    mEndDelay = 0.0f;
}

void FriendRoomMessages::updateMessages() {
    s32 idx;
    u32 firstIdx = mPageIdx * MessageSelectControl::BUTTON_COUNT;
    for (s32 i = 0; i < MessageSelectControl::BUTTON_COUNT; i++) {
        idx = i + firstIdx;
        if (idx < mMessageCount) {
            Text::Info info;
            s32 id;
            u32 bmgId;
            switch (mCategory) {
            case CATEGORY_COMMENT: {
                RoomMessage message;
                message.mFields.type = RoomMessage::TYPE_COMMENT;
                message.mFields.parameter = idx;
                id = idx;
                bmgId = FriendRoomManager::getMessageBmg(message, false);
                break;
            }
            case CATEGORY_MODE: {
                RoomMessage message;
                message.mFields.type = RoomMessage::TYPE_START;
                message.mFields.parameter = idx;
                id = idx;
                bmgId = FriendRoomManager::getMessageBmg(message, false);
                break;
            }
            case CATEGORY_REGISTER: {
                RoomMessage message;
                message.mFields.type = RoomMessage::TYPE_REGISTER_FRIEND;
                bool isRequested = mCandidates[idx].mIsRequested;
                message.mFields.parameter = 0;
                id = idx;
                bmgId = FriendRoomManager::getMessageBmg(message, isRequested);
                info.mMiis[0] = mMiiGroup.getMii(idx);
                break;
            }
            }
            mCurrentControl->setButton(i, id, bmgId, &info);
        } else {
            mCurrentControl->setButton(i, -1, 0, nullptr);
        }
    }
    if (mCategory == CATEGORY_COMMENT) {
        Text::Info info;
        info.mIntToPass[0] = mPageIdx + 1;
        info.mIntToPass[1] = mPageCount;
        mPageNumber.setMessage(MESSAGE_ID_PAGE_NUMBER, &info);
    } else {
        mPageNumber.setMessage(0);
    }
}

//! Tells everybody.
inline void FriendRoomMessages::sendMessage(u32 type, u32 parameter) {
    FriendRoomManager* page = getPage<FriendRoomManager>(PAGE_FRIEND_ROOM_MANAGER);
    RoomMessage message;
    message.mFields.type = type;
    message.mFields.parameter = parameter;
    message.mFields.sequence = page->getNextSequence();
    ROOMHandler::getInstance()->setAllToSendPackets(message.mPacket);
    page->setOutgoing(message);
}

void FriendRoomMessages::onCommentButtonClick(PushButton& button, u32 hudSlotId) {
    sendMessage(RoomMessage::TYPE_COMMENT, button.mButtonId);
    endStateAnimated(0, button.getAnimationFrameSize());
}

void FriendRoomMessages::onModeButtonClick(PushButton& button, u32 hudSlotId) {
    sendMessage(RoomMessage::TYPE_START, button.mButtonId);
    endStateAnimated(0, button.getAnimationFrameSize());
}

void FriendRoomMessages::onRegisterButtonClick(PushButton& button, u32 hudSlotId) {
    s32 idx = button.mButtonId;
    u8 aid = mCandidates[idx].mAid;
    if (NetManager::getInstance()->isAidConnected(aid) && USERHandler::getInstance()->hasRecvPacket(aid) &&
        mCandidates[idx].mFriendCode == USERHandler::getInstance()->getRecvPacket(aid).m_fc) {
        FriendRoomManager* page = getPage<FriendRoomManager>(PAGE_FRIEND_ROOM_MANAGER);
        RoomMessage message;
        message.mFields.type = RoomMessage::TYPE_REGISTER_FRIEND;
        message.mFields.parameter = 0;
        message.mFields.sequence = page->getNextSequence();
        ROOMHandler::getInstance()->setToSendPacket(aid, message.mPacket);

        UI::FriendList* friendList = getFriendList();
        if (friendList->isUpdating()) {
            friendList->stopSendingFriendCodes();
        }
        const Candidate* candidates = mCandidates;
        s32 friendIdx = friendList->addFriend(candidates[idx].mFriendCode);
        ::System::RawMii mii;
        ::System::MiiManager::spInstance->readPacket((RFLStoreData*)&mii, USERHandler::getInstance()->getRflWifiInfo(), aid, 0);
        friendList->getFriend(friendIdx)->setPlayer(mii, mCandidates[idx].mLocation, mCandidates[idx].mLongitude,
                                                    mCandidates[idx].mLatitude, mCandidates[idx].mWiiCode,
                                                    mCandidates[idx].mRegion);
        friendList->saveToRKSYS();
        friendList->sendFriendCodes();
        SaveDataManager::spInstance->getCurrentLicense()->setUnk9399(true);
        page->setOutgoing(message, aid);
    }
    endStateAnimated(0, button.getAnimationFrameSize());
}

//! Makes the control that is not visible the current one.
inline void FriendRoomMessages::swapControls() {
    MessageSelectControl* control = mCurrentControl;
    mCurrentControl = mOtherControl;
    mOtherControl = control;
}

void FriendRoomMessages::onRightArrowPress(SheetSelectControl& control, u32 hudSlotId) {
    if (mCurrentControl->getAnimation() == MessageSelectControl::ANIMATION_SHOW &&
        mOtherControl->getAnimation() == MessageSelectControl::ANIMATION_HIDE) {
        mCurrentControl->slideOut(true);
        mPageIdx++;
        if (mPageIdx >= mPageCount) {
            mPageIdx = 0;
        }
        swapControls();
        updateMessages();
        mCurrentControl->slideIn(true);
    }
}

void FriendRoomMessages::onLeftArrowPress(SheetSelectControl& control, u32 hudSlotId) {
    if (mCurrentControl->getAnimation() == MessageSelectControl::ANIMATION_SHOW &&
        mOtherControl->getAnimation() == MessageSelectControl::ANIMATION_HIDE) {
        mCurrentControl->slideOut(false);
        mPageIdx--;
        if (mPageIdx < 0) {
            mPageIdx = mPageCount - 1;
        }
        swapControls();
        updateMessages();
        mCurrentControl->slideIn(false);
    }
}

void FriendRoomMessages::onBackButtonClick(PushButton& button, u32 hudSlotId) {
    mIsEnding = true;
    mEndDelay = button.getAnimationFrameSize();
}

void FriendRoomMessages::onBackPress(u32 hudSlotId) {
    mIsEnding = true;
    mEndDelay = 0.0f;
}

FriendRoomWaiting::FriendRoomWaiting() {}

FriendRoomWaiting::~FriendRoomWaiting() {}

void FriendRoomWaiting::onInit() {
    switch ((s32)SectionMgr::sInstance->mCurSection->mSectionId) {
    case SECTION_P1_WIFI:
    case SECTION_P1_WIFI_FROM_FIND_FRIEND:
    case SECTION_P2_WIFI:
    case SECTION_P2_WIFI_FROM_FIND_FRIEND:
    case SECTION_FRIENDS_LIST_1:
    case SECTION_FRIENDS_LIST_2:
        mRole = ROLE_NONE;
        break;
    case SECTION_P1_WIFI_FROM_FROOM_RACE:
    case SECTION_P2_WIFI_FROM_FROOM_RACE:
        if (NetManager::getInstance()->getMatchMakingInfo().m_myAid == 0) {
            mRole = ROLE_RETURNING_HOST;
        } else {
            mRole = ROLE_RETURNING_GUEST;
        }
        break;
    }
    switch (SectionMgr::sInstance->mCurSection->getSectionId()) {
    case SECTION_P1_WIFI:
    case SECTION_P1_WIFI_FROM_FROOM_RACE:
    case SECTION_P1_WIFI_FROM_FIND_FRIEND:
    case SECTION_FRIENDS_LIST_1:
    case SECTION_FRIENDS_LIST_2:
        mLocalPlayerCount = 1;
        break;
    case SECTION_P2_WIFI:
    case SECTION_P2_WIFI_FROM_FROOM_RACE:
    case SECTION_P2_WIFI_FROM_FIND_FRIEND:
        mLocalPlayerCount = 2;
        break;
    }
    mManipulatorManager.init(0, false);
    setManipulatorManager(&mManipulatorManager);
    initControlGroup(2);
    addControl(0, &mMessageWindow, 0);
    mMessageWindow.load("FriendMatchingMessageWindow");
    addControl(1, &mCountdownControl, 0);
    mCountdownControl.load(mCountdown);
}

void FriendRoomWaiting::onActivate() {
    mNextPageId = PAGE_NONE;
    FriendRoom* page = getPage<FriendRoom>(PAGE_FRIEND_ROOM);
    switch (mRole) {
    case ROLE_GUEST:
    case ROLE_RETURNING_GUEST:
        page->setRole(FriendRoom::ROLE_GUEST);
        break;
    case ROLE_HOST:
    case ROLE_RETURNING_HOST:
        page->setRole(FriendRoom::ROLE_HOST);
        break;
    }
    switch (mRole) {
    case ROLE_GUEST:
        NetManager::getInstance()->joinFriendRoom(mFriendIdx, mLocalPlayerCount);
        mConnectionState = CONNECTION_JOINING;
        break;
    case ROLE_HOST:
        NetManager::getInstance()->createFriendRoom(mLocalPlayerCount);
        mConnectionState = CONNECTION_CREATING;
        break;
    case ROLE_RETURNING_HOST:
        mConnectionState = CONNECTION_RETURNING;
        break;
    case ROLE_RETURNING_GUEST:
        mConnectionState = CONNECTION_RETURNING;
        break;
    }
    mCountdown.setInitial(20.0f);
}

void FriendRoomWaiting::onDeactivate() {
    mRole = ROLE_NONE;
    mFriendIdx = -1;
}

void FriendRoomWaiting::beforeEntranceAnimations() {
    switch (mRole) {
    case ROLE_GUEST:
        mMessageWindow.setMessage(MESSAGE_ID_JOINING);
        break;
    case ROLE_HOST:
        mMessageWindow.setMessage(MESSAGE_ID_CREATING);
        break;
    case ROLE_RETURNING_HOST:
    case ROLE_RETURNING_GUEST:
        mMessageWindow.setMessage(MESSAGE_ID_RETURNING);
        break;
    }
    endState();
}

void FriendRoomWaiting::beforeExitAnimations() { endExitState(); }

inline void FriendRoomWaiting::showError(u32 bmgId, s32 connectionState) {
    MessageBoxTransparent* page = getPage<MessageBoxTransparent>(PAGE_MESSAGE_BOX_TRANSPARENT);
    page->reset();
    page->setMessageWindowText(bmgId);
    page->mOnCloseHandler = nullptr;
    addPageLayer(PAGE_MESSAGE_BOX_TRANSPARENT, 0);
    mConnectionState = connectionState;
}

inline void FriendRoomWaiting::setPreviousPage() {
    switch (mRole) {
    case ROLE_HOST:
    case ROLE_RETURNING_HOST:
        mNextPageId = PAGE_WFC_FRIENDS_MENU;
        break;
    case ROLE_GUEST:
    case ROLE_RETURNING_GUEST:
        mNextPageId = PAGE_FRIEND_LIST;
        break;
    }
}

void FriendRoomWaiting::afterControlUpdate() {
    switch (mConnectionState) {
    case CONNECTION_CREATING:
        if (NetManager::getInstance()->getMatchMakingInfo().m_myAid == 0) {
            addPageLayer(PAGE_FRIEND_ROOM_MANAGER, 0);
            mConnectionState = CONNECTION_IN_ROOM;
        }
        break;
    case CONNECTION_JOINING:
        if (NetManager::getInstance()->getDisconnectInfo().type == Net::DISCONNECT_TYPE_CANT_JOIN_FRIEND) {
            MessageBoxTransparent* page = getPage<MessageBoxTransparent>(PAGE_MESSAGE_BOX_TRANSPARENT);
            page->reset();
            page->setMessageWindowText(MESSAGE_ID_JOIN_FAILED);
            page->mOnCloseHandler = nullptr;
            addPageLayer(PAGE_MESSAGE_BOX_TRANSPARENT, 0);
            mConnectionState = CONNECTION_JOIN_FAILED;
            mMessageWindow.hide();
        }
        break;
    case CONNECTION_RETURNING:
        if (NetManager::getInstance()->getDisconnectInfo().type == Net::DISCONNECT_TYPE_CANT_JOIN_FRIEND ||
            (NetManager::getInstance()->getMatchMakingInfo().m_numConnectedConsoles <= 1 &&
             mRole == ROLE_RETURNING_GUEST) ||
            !NetManager::getInstance()->isAidConnected(0) || NetManager::getInstance()->getHostAid() != 0) {
            Page* base = SectionMgr::sInstance->mCurSection->mPages[PAGE_MESSAGE_BOX_TRANSPARENT];
            MessageBoxTransparent* page = castPage<MessageBoxTransparent>(base);
            page->reset();
            page->setMessageWindowText(MESSAGE_ID_ROOM_LOST);
            page->mOnCloseHandler = nullptr;
            addPageLayer(PAGE_MESSAGE_BOX_TRANSPARENT, 0);
            mConnectionState = CONNECTION_RETURN_FAILED;
            mMessageWindow.hide();
            NetManager::getInstance()->resetRH1andROOM();
        } else if (NetManager::getInstance()->getMatchMakingInfo().m_matchingSuspended) {
            NetManager::getInstance()->setToMMSuspensionUnk3();
        } else {
            mMessageWindow.hide();
            switch (mRole) {
            case ROLE_RETURNING_HOST:
                ROOMHandler::getInstance()->init(Net::ROLE_HOST);
                break;
            case ROLE_RETURNING_GUEST:
                ROOMHandler::getInstance()->init(Net::ROLE_GUEST);
                break;
            }
            addPageLayer(PAGE_FRIEND_ROOM_MANAGER, 0);
            mConnectionState = CONNECTION_IN_ROOM;
        }
        break;
    case CONNECTION_STARTING:
        mCountdown.update();
        if (mCountdown.mCountdown < 10.0f) {
            mCountdownControl.fadeIn();
        }
        break;
    case CONNECTION_LEAVING:
        if (getState() == STATE_ACTIVE && NetManager::getInstance()->isConnectionStateIdle()) {
            endStateAnimated(1, 0.0f);
        }
        break;
    }

    switch (mRole) {
    case ROLE_HOST:
        if (mConnectionState == CONNECTION_IN_ROOM &&
            NetManager::getInstance()->getMatchMakingInfo().m_numConnectedConsoles >= 2) {
            mMessageWindow.hide();
        }
        break;
    case ROLE_GUEST:
        if (mConnectionState == CONNECTION_JOINING) {
            const NetManager::MatchMakingInfo& info = NetManager::getInstance()->getMatchMakingInfo();
            if (info.m_numConnectedConsoles >= 1 && ((1 << info.m_myAid) & info.m_fullAidBitmap) &&
                info.m_hostAid == 0) {
                mMessageWindow.hide();
                addPageLayer(PAGE_FRIEND_ROOM_MANAGER, 0);
                mConnectionState = CONNECTION_IN_ROOM;
            }
        }
        break;
    }
}

void FriendRoomWaiting::onResume() {
    switch (mConnectionState) {
    case CONNECTION_IN_ROOM:
        switch (getPage<FriendRoom>(PAGE_FRIEND_ROOM)->getResult()) {
        case FriendRoom::RESULT_START:
            startRoom();
            mConnectionState = CONNECTION_STARTING;
            break;
        case FriendRoom::RESULT_LEFT:
        case FriendRoom::RESULT_ROOM_CLOSED:
            setPreviousPage();
            NetManager::getInstance()->resetRH1andROOM();
            mConnectionState = CONNECTION_LEAVING;
            break;
        case FriendRoom::RESULT_START_FAILED:
            showError(MESSAGE_ID_ROOM_CLOSED, CONNECTION_ROOM_CLOSED);
            NetManager::getInstance()->resetRH1andROOM();
            break;
        case FriendRoom::RESULT_TIMED_OUT:
            showError(MESSAGE_ID_ROOM_LOST, CONNECTION_TIMED_OUT);
            NetManager::getInstance()->resetRH1andROOM();
            break;
        }
        break;
    case CONNECTION_JOIN_FAILED:
        setPreviousPage();
        NetManager::getInstance()->resetRH1andROOM();
        mConnectionState = CONNECTION_LEAVING;
        break;
    case CONNECTION_ROOM_CLOSED:
    case CONNECTION_TIMED_OUT:
    case CONNECTION_RETURN_FAILED:
        setPreviousPage();
        mConnectionState = CONNECTION_LEAVING;
        break;
    }
}

void FriendRoomWaiting::setRole(Role role) { mRole = role; }

void FriendRoomWaiting::startRoom() {
    FriendRoomManager* manager = getPage<FriendRoomManager>(PAGE_FRIEND_ROOM_MANAGER);
    SectionId section;
    switch (mLocalPlayerCount) {
    case 1:
        switch ((s32)manager->mMode) {
        case ROOM_MODE_VS:
            section = SECTION_P1_WIFI_FROOM_VS_VOTING;
            break;
        case ROOM_MODE_TEAM_VS:
            section = SECTION_P1_WIFI_FROOM_TEAMVS_VOTING;
            break;
        case ROOM_MODE_BALLOON_BATTLE:
            section = SECTION_P1_WIFI_FROOM_BALLOON_VOTING;
            break;
        case ROOM_MODE_COIN_BATTLE:
            section = SECTION_P1_WIFI_FROOM_COIN_VOTING;
            break;
        }
        break;
    case 2:
        switch ((s32)manager->mMode) {
        case ROOM_MODE_VS:
            section = SECTION_P2_WIFI_FROOM_VS_VOTING;
            break;
        case ROOM_MODE_TEAM_VS:
            section = SECTION_P2_WIFI_FROOM_TEAMVS_VOTING;
            break;
        case ROOM_MODE_BALLOON_BATTLE:
            section = SECTION_P2_WIFI_FROOM_BALLOON_VOTING;
            break;
        case ROOM_MODE_COIN_BATTLE:
            section = SECTION_P2_WIFI_FROOM_COIN_VOTING;
            break;
        }
        break;
    }

    // Not every section has all of these pages.
    {
        Page* base = SectionMgr::sInstance->mCurSection->mPages[PAGE_CHARACTER_SELECT];
        CharacterSelect* page = castPage<CharacterSelect>(castPage<Menu>(base));
        if (page) {
            page->mTimer = &mCountdown;
            page->mCtrlMenuCharSelect.mTimer = &mCountdown;
        }
    }
    {
        Page* base = SectionMgr::sInstance->mCurSection->mPages[PAGE_KART_SELECT];
        KartSelect* page = castPage<KartSelect>(castPage<Menu>(base));
        if (page) {
            page->mTimer = &mCountdown;
        }
    }
    {
        Page* base = SectionMgr::sInstance->mCurSection->mPages[PAGE_MULTIPLAYER_KART_SELECT];
        MultiKartSelect* page = castPage<MultiKartSelect>(castPage<Menu>(base));
        if (page) {
            page->mTimer = &mCountdown;
        }
    }
    {
        Page* base = SectionMgr::sInstance->mCurSection->mPages[PAGE_BATTLE_KART_SELECT];
        BattleKartSelect* page = castPage<BattleKartSelect>(castPage<Menu>(base));
        if (page) {
            page->mTimer = &mCountdown;
        }
    }
    {
        Page* base = SectionMgr::sInstance->mCurSection->mPages[PAGE_DRIFT_SELECT];
        DriftSelect* page = castPage<DriftSelect>(castPage<Menu>(base));
        if (page) {
            page->mTimer = &mCountdown;
            page->mSectionId = section;
        }
    }
    {
        Page* base = SectionMgr::sInstance->mCurSection->mPages[PAGE_MULTIPLAYER_DRIFT_SELECT];
        MultiDriftSelect* page = castPage<MultiDriftSelect>(castPage<Menu>(base));
        if (page) {
            page->mTimer = &mCountdown;
            page->mNextSectionOnButtonClick = section;
        }
    }

    mCountdown.setInitial(20.0f);
    mCountdown.mIsActive = true;
    addPageLayer(PAGE_CHARACTER_SELECT, 0);

    SectionMgr::sInstance->mSectionParams->mOnlineParams.reset();
    SectionMgr::sInstance->mSectionParams->mBattleWins[0] = 0;
    SectionMgr::sInstance->mSectionParams->mBattleWins[1] = 0;
    SectionMgr::sInstance->mSectionParams->mLastBattleWinningTeam = TEAM_NONE;
    switch (manager->getMode()) {
    case ROOM_MODE_VS:
    case ROOM_MODE_TEAM_VS:
        SectionMgr::sInstance->mSectionParams->mVsRaceCount = 4;
        RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode = RaceConfig::Settings::GAMEMODE_PRIVATE_VS;
        break;
    case ROOM_MODE_BALLOON_BATTLE:
    case ROOM_MODE_COIN_BATTLE:
        SectionMgr::sInstance->mSectionParams->mVsRaceCount = 2;
        RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode = RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE;
        break;
    }
}

} // namespace Pages
} // namespace UI
