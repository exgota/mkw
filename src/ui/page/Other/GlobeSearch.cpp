// The page that searches for opponents all over the world, and what it shows on top of the globe:
// the bubbles of the players and the window for the messages.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW) and mkw-sp (MIT, Copyright (c)
// 2021-2023 Pablo Stebler).

#define VEC2_DTOR_INLINE

#include <ui/ctrl/ManipulatorHandlers.hpp>

#include <ui/page/Other/GlobeSearch.hpp>

#include <host_system/SystemManager.hpp>
#include <net/NetManager.hpp>
#include <net/packets/RACEHEADER1.hpp>
#include <net/packets/USER.hpp>
#include <system/GameScene.hpp>
#include <system/RaceConfig.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/page/Menu/BattleKartSelect.hpp>
#include <ui/page/Menu/CharacterSelect.hpp>
#include <ui/page/Menu/DriftSelect.hpp>
#include <ui/page/Menu/KartSelect.hpp>
#include <ui/page/Menu/MultiDriftSelect.hpp>
#include <ui/page/Menu/MultiKartSelect.hpp>
#include <ui/page/Other/Globe.hpp>
#include <ui/page/Other/Message.hpp>
#include <ui/section/SectionMgr.hpp>
#include <util/Random.hpp>

using Net::NetManager;
using Net::RACEHEADER1Handler;
using Net::USERHandler;
using System::RaceConfig;
using System::SaveDataManager;

extern "C" {
void SaveManager_getLocation(SaveDataManager* manager, u32* location);
void SaveDataManager_getLongitude(SaveDataManager* manager, u16* longitude);
void SaveDataManager_getLatitude(SaveDataManager* manager, u16* latitude);
}

inline EGG::Vector2f::~Vector2f() {}

namespace UI {

enum {
    MESSAGE_ID_NOT_FOUND = 0xfb2,
    MESSAGE_ID_JOIN_FAILED = 0xfb6,
    MESSAGE_ID_JOINING = 0x1006,
    MESSAGE_ID_SEARCHING = 0x100a,
    MESSAGE_ID_MATCHED = 0x100b,
    MESSAGE_ID_TITLE_WORLDWIDE_VS = 0x106d,
    MESSAGE_ID_TITLE_WORLDWIDE_BATTLE = 0x106e,
    MESSAGE_ID_TITLE_REGIONAL_VS = 0x106f,
    MESSAGE_ID_TITLE_REGIONAL_BATTLE = 0x1070,
};

enum {
    SOUND_ID_BACK = 0x6,
    SOUND_ID_PLAYER = 0x3a,
    SOUND_ID_MII = 0x3b,
};

// In frames.
enum {
    MII_DURATION = 120,
    MII_DURATION_SKIPPED = 60,
    MATCHED_DURATION = 120,
};

enum {
    DEFAULT_RATING = 5000,
    DEFAULT_MII_COUNT = 6,
    CHARACTER_ID_MAX = 0x2f,
    VEHICLE_ID_MAX = 0x23,
    REGION_MAX = 6,
    REGION_NONE = 0xf,
    ENGINE_CLASS_100CC = 1,
    ENGINE_CLASS_150CC = 2,
    ENGINE_CLASS_MIRROR = 3,
};

NW4R_UT_RTTI_DEF_DERIVED(RandomMatchingPlayer, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(MatchingMessageWindow, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(Pages::GlobeSearch, Page);

static inline Page* getBasePage(PageId id) { return SectionMgr::sInstance->mCurSection->mPages[id]; }

template <typename T> static inline T* getPage(PageId id) { return castPage<T>(getBasePage(id)); }

static const f32 PI = 3.1415927f;

static inline f32 twoPi() { return 2.0f * PI; }

const f32 RandomMatchingPlayer::ROW_X = 0.0f;
const f32 RandomMatchingPlayer::RADIUS = 140.0f;
const f32 RandomMatchingPlayer::ROW_Y = 141.0f;
const f32 RandomMatchingPlayer::DISTANCE = 50.0f;
const f32 RandomMatchingPlayer::ANGLE_SPEED = 0.02f;
const f32 RandomMatchingPlayer::SPEED = 2.8f;

const char* RandomMatchingPlayer::getTypeName() const { return "RandomMatchingPlayer"; }

RandomMatchingPlayer::RandomMatchingPlayer() : mOnMiiShownHandler(this, &RandomMatchingPlayer::onMiiShown) {}

RandomMatchingPlayer::~RandomMatchingPlayer() {}


void RandomMatchingPlayer::load(s32 idx) {
    mIdx = idx;

    ControlLoader loader(this);
    const char* animations[] = {
        "Loop",     "Loop",     nullptr,                                           //
        "Select",   "Free",     "FreeToSelect", "Select", "SelectToFree", nullptr, //
        "SelectIn", "SelectIn", "SelectStop",   nullptr,                           //
        "OK",       "OK",       "OKStop",       nullptr,                           //
        "Fade",     "Hide",     "Fadein",       "Show",   "Fadeout",      nullptr, //
        nullptr,
    };
    loader.load("globe", "RandomMatchingPlayer", "RandomMatchingPlayer", animations);
    mPane = getPaneByName("all_null");
    if (::System::SystemManager::sInstance->mAspectRatio == 1) {
        nw4r::math::VEC2 scale;
        scale.x = 1.2f;
        scale.y = 1.2f;
        mPane->SetScale(scale);
    }
    mState = STATE_HIDDEN;
    calcAngle();
    calcPosition();
}

void RandomMatchingPlayer::initSelf() {
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_LOOP).playAnimationAtFrameAndDisable(0, 0.0f);
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT).playAnimationAtFrame(0, 0.0f);
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT_IN).playAnimationAtFrame(1, 0.0f);
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_OK).playAnimationAtFrame(1, 0.0f);
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE).playAnimationAtFrame(ANIMATION_HIDE, 0.0f);
    setPicturePane("chara", "no_linkmii");
    setPicturePane("chara_light_01", "no_linkmii");
    setPicturePane("chara_light_02", "no_linkmii");
    mState = STATE_HIDDEN;
    calcAngle();
    calcPosition();
}

void RandomMatchingPlayer::onUpdate() {
    if (mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT).mCurAnimation != 0) {
        mAnimator.getAnimationGroupById(ANIMATION_GROUP_LOOP).activate();
    } else {
        mAnimator.getAnimationGroupById(ANIMATION_GROUP_LOOP).playAnimationAtFrameAndDisable(0, 30.0f);
    }

    switch (mState) {
    case STATE_CIRCLING: {
        mAngle += ANGLE_SPEED;
        calcPosition();
        EGG::Vector2f way = mTarget - mPosition;
        EGG::Vector2f normal(EGG::Mathf::cos(mAngle), EGG::Mathf::sin(mAngle));
        EGG::Vector2f tangent(-normal.y, normal.x);
        if (way.x * normal.x + way.y * normal.y >= 0.0f && way.x * tangent.x + way.y * tangent.y >= 0.0f) {
            mState = STATE_WALKING;
        }
        break;
    }
    case STATE_WALKING: {
        EGG::Vector2f way = mTarget - mPosition;
        if (way.x * way.x + way.y * way.y <= SPEED * SPEED) {
            mPosition = mTarget;
            mState = STATE_ARRIVED;
        } else {
            way.normalise();
            way.x *= SPEED;
            way.y *= SPEED;
            mPosition.x += way.x;
            mPosition.y += way.y;
        }
        break;
    }
    }

    nw4r::math::VEC2 position = *(nw4r::math::VEC2*)&mPosition;
    AspectRatio aspectRatio = (AspectRatio)::System::SystemManager::sInstance->mAspectRatio;
    if (aspectRatio == ASPECT_RATIO_16_9) {
        position.x *= Section::sWideScaleX;
    }
    mPane->SetTranslate(position);
}

void RandomMatchingPlayer::appear() {
    mState = STATE_WAITING;
    calcAngle();
    calcPosition();
    AnimationGroup& group = mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE);
    switch (group.mCurAnimation) {
    case ANIMATION_HIDE:
        group.playAnimationAtFrame(ANIMATION_FADE_IN, 0.0f);
        break;
    case ANIMATION_FADE_OUT:
        group.playAnimationAtPercent(ANIMATION_FADE_IN, 1.0f - group.getPercent(group.mCurAnimation));
        break;
    }
    playSound(SOUND_ID_PLAYER, -1);
}

void RandomMatchingPlayer::disappear() {
    mState = STATE_HIDDEN;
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

void RandomMatchingPlayer::moveToRow(s32 playerCount) {
    f32 center = 0.5f * (playerCount - 1);
    mTarget.x = DISTANCE * (mIdx - center);
    mTarget.y = ROW_Y;
    if (::System::SystemManager::sInstance->mAspectRatio == ASPECT_RATIO_16_9) {
        mTarget.x *= Section::sWideScaleY;
    }
    mState = STATE_CIRCLING;
}

void RandomMatchingPlayer::showOnGlobe() {
    Pages::GlobeSearch* page = castPage<Pages::GlobeSearch>(getPage());
    bool isNear = false;
    switch (page->mSearchMode) {
    case Pages::GlobeSearch::SEARCH_MODE_WORLDWIDE:
    case Pages::GlobeSearch::SEARCH_MODE_FRIEND_WORLDWIDE:
        isNear = false;
        break;
    case Pages::GlobeSearch::SEARCH_MODE_REGIONAL:
    case Pages::GlobeSearch::SEARCH_MODE_FRIEND_REGIONAL:
        isNear = true;
        break;
    }
    UI::getPage<Pages::Globe>(PAGE_GLOBE)
        ->showMii(*mMiiGroup->getMii(mMiiIdx), mLongitude, mLatitude, mLocation, isNear, &mOnMiiShownHandler);
}

void RandomMatchingPlayer::setMii(MiiGroup* miiGroup, u32 miiIdx, u32 longitude, u32 latitude, u32 location) {
    mMiiGroup = miiGroup;
    mMiiIdx = miiIdx;
    mLongitude = longitude;
    mLatitude = latitude;
    mLocation = location;
}

void RandomMatchingPlayer::loadMiiPicture() {
    setMiiPane("chara", *mMiiGroup, mMiiIdx, 2);
    setMiiPane("chara_light_01", *mMiiGroup, mMiiIdx, 2);
    setMiiPane("chara_light_02", *mMiiGroup, mMiiIdx, 2);
    playSound(SOUND_ID_MII, -1);
}

bool RandomMatchingPlayer::isShown() const {
    return getFadeAnimation() == ANIMATION_SHOW;
}

void RandomMatchingPlayer::onMiiShown(const Mii& mii) {
    setMiiPane("chara", *mMiiGroup, mMiiIdx, 2);
    setMiiPane("chara_light_01", *mMiiGroup, mMiiIdx, 2);
    setMiiPane("chara_light_02", *mMiiGroup, mMiiIdx, 2);
    playSound(SOUND_ID_MII, -1);
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT_IN).playAnimationAtFrame(0, 0.0f);
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_OK).playAnimationAtFrame(0, 0.0f);
}

void RandomMatchingPlayer::calcAngle() {
    mAngle = 0.5f * PI - mIdx * twoPi() / 12.0f;
}

void RandomMatchingPlayer::calcPosition() {
    mPosition.x = RADIUS * EGG::Mathf::cos(mAngle);
    mPosition.y = RADIUS * EGG::Mathf::sin(mAngle);
}

const char* MatchingMessageWindow::getTypeName() const { return "MatchingMessageWindow"; }

MatchingMessageWindow::MatchingMessageWindow() {}

MatchingMessageWindow::~MatchingMessageWindow() {}

const char* MatchingMessageWindow::ANIMATIONS[] = {
    "Loop", "Loop", nullptr,                              //
    "Fade", "Hide", "Fadein", "Show", "Fadeout", nullptr, //
    nullptr,
};

void MatchingMessageWindow::load(const char* variant) {
    ControlLoader loader(this);
    loader.load("globe", "MatchingMessageWindow", variant, ANIMATIONS);
}

void MatchingMessageWindow::initSelf() {
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_LOOP).playAnimationAtFrame(0, 0.0f);
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE).playAnimationAtFrame(ANIMATION_HIDE, 0.0f);
}

void MatchingMessageWindow::onUpdate() {}

void MatchingMessageWindow::setMessage(u32 bmgId, const Text::Info* text) {
    LayoutUIControl::setMessage(bmgId, text);
    AnimationGroup& group = mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE);
    switch (group.mCurAnimation) {
    case ANIMATION_HIDE:
        group.playAnimationAtFrame(ANIMATION_FADE_IN, 0.0f);
        break;
    case ANIMATION_FADE_OUT:
        group.playAnimationAtPercent(ANIMATION_FADE_IN, 1.0f - group.getPercent(group.mCurAnimation));
        break;
    }
}

void MatchingMessageWindow::hide() {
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

namespace Pages {

GlobeSearch::GlobeSearch()
    : mOnBackPressHandler(this, &GlobeSearch::onBackPress),
      mOnFrontPressHandler(this, &GlobeSearch::onFrontPress) {}

GlobeSearch::~GlobeSearch() {}

void GlobeSearch::onInit() {
    mState = STATE_SELECTING;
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
    mPlayerCount = 0;
    mShownPlayerCount = 0;

    mManipulatorManager.init(1, false);
    setManipulatorManager(&mManipulatorManager);
    mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false);
    mManipulatorManager.setGlobalHandler(FORWARD_PRESS, mOnFrontPressHandler, false);

    initControlGroup(PLAYER_COUNT + 4);
    addControl(0, &mTitleText, 0);
    mTitleText.load(0);
    mTitleText.mIsHidden = true;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        addControl(1 + i, &mPlayers[i], 0);
        mPlayers[i].load(i);
    }
    addControl(1 + PLAYER_COUNT, &mMessageWindow, 0);
    mMessageWindow.load("RandomMatchingMessageWindow");
    addControl(2 + PLAYER_COUNT, &mCountdownControl, 0);
    mCountdownControl.load(mCountdown);
    addControl(3 + PLAYER_COUNT, &mDummyBack, 0);
    mDummyBack.load("button", "Back", "ButtonBack", 1);
    mDummyBack.mIsHidden = true;

    mMiiGroup.init(PLAYER_COUNT, 1 << 2, getGameScene()->getStructHeap(0));
    setTransitionSound(0, 0);
}

inline void GlobeSearch::setRaceGameMode() {
    switch (mGameMode) {
    case GAME_MODE_VS:
        RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode = RaceConfig::Settings::GAMEMODE_PUBLIC_VS;
        break;
    case GAME_MODE_BATTLE:
        RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode = RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE;
        break;
    }
}

void GlobeSearch::onActivate() {
    Page* base;
    mState = STATE_SELECTING;
    mPlayerCount = 0;
    mShownPlayerCount = 0;
    mResult = RESULT_NONE;
    SectionMgr::sInstance->mSectionParams->mOnlineParams.reset();
    for (int i = 0; i < mLocalPlayerCount; i++) {
        SectionMgr::sInstance->mSectionParams->mCombos[i].reset();
    }
    mCountdown.setInitial(10.0f);
    mMiiGroup.reset();
    for (int i = 0; i < mLocalPlayerCount; i++) {
        mMiiGroup.copyMiiFrom(SectionMgr::sInstance->mSectionParams->mLocalPlayerMiis, i, i);
    }
    setRaceGameMode();

    switch (mSearchMode) {
    case SEARCH_MODE_WORLDWIDE:
        switch (mGameMode) {
        case GAME_MODE_VS:
            NetManager::getInstance()->startWWVSSearch(mLocalPlayerCount);
            mTitleText.setMessage(MESSAGE_ID_TITLE_WORLDWIDE_VS);
            break;
        case GAME_MODE_BATTLE:
            NetManager::getInstance()->startWWBattleSearch(mLocalPlayerCount);
            mTitleText.setMessage(MESSAGE_ID_TITLE_WORLDWIDE_BATTLE);
            break;
        }
        break;
    case SEARCH_MODE_REGIONAL:
        switch (mGameMode) {
        case GAME_MODE_VS:
            NetManager::getInstance()->startRegionalVSSearch(mLocalPlayerCount);
            mTitleText.setMessage(MESSAGE_ID_TITLE_REGIONAL_VS);
            break;
        case GAME_MODE_BATTLE:
            NetManager::getInstance()->startRegionalBattleSearch(mLocalPlayerCount);
            mTitleText.setMessage(MESSAGE_ID_TITLE_REGIONAL_BATTLE);
            break;
        }
        break;
    case SEARCH_MODE_FRIEND_WORLDWIDE:
        switch (mGameMode) {
        case GAME_MODE_VS:
            NetManager::getInstance()->joinFriendPublicVS(mFriendIdx, mLocalPlayerCount);
            mTitleText.setMessage(MESSAGE_ID_TITLE_WORLDWIDE_VS);
            break;
        case GAME_MODE_BATTLE:
            NetManager::getInstance()->joinFriendPublicBT(mFriendIdx, mLocalPlayerCount);
            mTitleText.setMessage(MESSAGE_ID_TITLE_WORLDWIDE_BATTLE);
            break;
        }
        break;
    case SEARCH_MODE_FRIEND_REGIONAL:
        switch (mGameMode) {
        case GAME_MODE_VS:
            NetManager::getInstance()->joinFriendPublicVS(mFriendIdx, mLocalPlayerCount);
            mTitleText.setMessage(MESSAGE_ID_TITLE_REGIONAL_VS);
            break;
        case GAME_MODE_BATTLE:
            NetManager::getInstance()->joinFriendPublicBT(mFriendIdx, mLocalPlayerCount);
            mTitleText.setMessage(MESSAGE_ID_TITLE_REGIONAL_BATTLE);
            break;
        }
        break;
    }

    // Not every section has all of these pages.
    {
        base = SectionMgr::sInstance->mCurSection->mPages[PAGE_CHARACTER_SELECT];
        CharacterSelect* page = castPage<CharacterSelect>(castPage<Menu>(base));
        if (page) {
            page->mTimer = &mCountdown;
            page->mCtrlMenuCharSelect.mTimer = &mCountdown;
        }
    }
    {
        base = SectionMgr::sInstance->mCurSection->mPages[PAGE_KART_SELECT];
        KartSelect* page = castPage<KartSelect>(castPage<Menu>(base));
        if (page) {
            page->mTimer = &mCountdown;
        }
    }
    {
        base = SectionMgr::sInstance->mCurSection->mPages[PAGE_MULTIPLAYER_KART_SELECT];
        MultiKartSelect* page = castPage<MultiKartSelect>(castPage<Menu>(base));
        if (page) {
            page->mTimer = &mCountdown;
        }
    }
    {
        base = SectionMgr::sInstance->mCurSection->mPages[PAGE_BATTLE_KART_SELECT];
        BattleKartSelect* page = castPage<BattleKartSelect>(castPage<Menu>(base));
        if (page) {
            page->mTimer = &mCountdown;
        }
    }
    {
        base = SectionMgr::sInstance->mCurSection->mPages[PAGE_DRIFT_SELECT];
        DriftSelect* page = castPage<DriftSelect>(castPage<Menu>(base));
        if (page) {
            page->mTimer = &mCountdown;
            page->mSectionId = SECTION_NONE;
        }
    }
    {
        base = SectionMgr::sInstance->mCurSection->mPages[PAGE_MULTIPLAYER_DRIFT_SELECT];
        MultiDriftSelect* page = castPage<MultiDriftSelect>(castPage<Menu>(base));
        if (page) {
            page->mTimer = &mCountdown;
            page->mNextSectionOnButtonClick = SECTION_NONE;
        }
    }
    addPageLayer(PAGE_CHARACTER_SELECT, 0);
    mNextPageId = PAGE_NONE;
}

void GlobeSearch::beforeEntranceAnimations() {}

void GlobeSearch::beforeExitAnimations() {
    if (mState == STATE_QUITTING && NetManager::getInstance()->isConnectionStateIdle()) {
        endExitState();
    }
}

void GlobeSearch::beforeControlUpdate() {
    if (mState == STATE_SEARCHING) {
        if (NetManager::getInstance()->getDisconnectInfo().type == Net::DISCONNECT_TYPE_CANT_JOIN_FRIEND) {
            Page* base = SectionMgr::sInstance->mCurSection->mPages[PAGE_MESSAGE_BOX_TRANSPARENT];
            MessageBoxTransparent* page = castPage<MessageBoxTransparent>(base);
            page->reset();
            switch (mSearchMode) {
            case SEARCH_MODE_WORLDWIDE:
            case SEARCH_MODE_REGIONAL:
                page->setMessageWindowText((u32)MESSAGE_ID_NOT_FOUND);
                break;
            case SEARCH_MODE_FRIEND_WORLDWIDE:
            case SEARCH_MODE_FRIEND_REGIONAL:
                page->setMessageWindowText((u32)MESSAGE_ID_JOIN_FAILED);
                break;
            }
            page->mOnCloseHandler = nullptr;
            addPageLayer(PAGE_MESSAGE_BOX_TRANSPARENT, 0);
            mState = STATE_ERROR;
        }
    }

    switch (mState) {
    case STATE_SELECTING:
    case STATE_SEARCHING:
        if (mResult == RESULT_NONE) {
            updatePlayers();
            if (mResult != RESULT_NONE && mState == STATE_SELECTING) {
                mCountdown.mIsActive = true;
                mCountdownControl.fadeIn();
            }
        }
        break;
    }

    if (mState == STATE_SEARCHING) {
        if (mShownPlayerCount < mPlayerCount) {
            for (int i = mShownPlayerCount; i < mPlayerCount; i++) {
                if (i < mLocalPlayerCount) {
                    u16 longitude;
                    SaveDataManager_getLongitude(SaveDataManager::spInstance, &longitude);
                    u16 latitude;
                    SaveDataManager_getLatitude(SaveDataManager::spInstance, &latitude);
                    u32 location;
                    SaveManager_getLocation(SaveDataManager::spInstance, &location);
                    mPlayers[i].setMii(&mMiiGroup, i, longitude, latitude, location);
                    mPlayers[i].loadMiiPicture();
                }
                mPlayers[i].appear();
            }
        } else if (mShownPlayerCount > mPlayerCount) {
            for (int i = mPlayerCount; i < mShownPlayerCount; i++) {
                mPlayers[i].disappear();
            }
        }
        mShownPlayerCount = mPlayerCount;
        if (mPlayerCount > mLocalPlayerCount) {
            mMessageWindow.hide();
        }
    }
    mCountdown.update();
}

void GlobeSearch::afterControlUpdate() {
    switch (mState) {
    case STATE_SEARCHING:
        if (mResult != RESULT_NONE) {
            bool isReady = true;
            for (int i = 0; i < PLAYER_COUNT; i++) {
                if (i < mPlayerCount) {
                    if (mPlayers[i].getFadeAnimation() != RandomMatchingPlayer::ANIMATION_SHOW) {
                        isReady = false;
                        break;
                    }
                } else {
                    if (mPlayers[i].getFadeAnimation() == RandomMatchingPlayer::ANIMATION_SHOW) {
                        isReady = false;
                        break;
                    }
                }
            }
            if (isReady) {
                for (int i = 0; i < mPlayerCount; i++) {
                    if (!mMiiGroup.hasMiiTexObjs(i)) {
                        isReady = false;
                        break;
                    }
                }
            }
            if (isReady) {
                for (int i = 0; i < mShownPlayerCount; i++) {
                    mPlayers[i].moveToRow(mShownPlayerCount);
                }
                mState = STATE_LINING_UP;
                RACEHEADER1Handler::getInstance()->endMatching();
            }
        }
        break;
    case STATE_LINING_UP: {
        bool isReady = true;
        for (int i = 0; i < mShownPlayerCount; i++) {
            if (mPlayers[i].mState != RandomMatchingPlayer::STATE_ARRIVED) {
                isReady = false;
                break;
            }
        }
        if (isReady) {
            mState = STATE_SHOWING_MIIS;
            mCurrentPlayer = 0;
            mPlayers[mCurrentPlayer].showOnGlobe();
            mMiiTime = mCurStateDuration;
            mIsSkipRequested = false;
        }
        break;
    }
    case STATE_SHOWING_MIIS: {
        s32 duration = mCurStateDuration - mMiiTime;
        if (duration > MII_DURATION || (duration > MII_DURATION_SKIPPED && mIsSkipRequested)) {
            mCurrentPlayer++;
            if (mCurrentPlayer < mShownPlayerCount) {
                mPlayers[mCurrentPlayer].showOnGlobe();
                mMiiTime = mCurStateDuration;
                mIsSkipRequested = false;
            } else {
                mState = STATE_MATCHED;
                mMessageWindow.setMessage(MESSAGE_ID_MATCHED);
                mMatchedTime = mCurStateDuration;
            }
        }
        break;
    }
    case STATE_MATCHED:
        if (mCurStateDuration - mMatchedTime > MATCHED_DURATION) {
            const NetManager::MatchMakingInfo& info = NetManager::getInstance()->getMatchMakingInfo();
            if (info.m_numConnectedConsoles <= 1 || info.m_matchingSuspended == true) {
                SectionId section = SECTION_NONE;
                switch (SectionMgr::sInstance->mCurSection->getSectionId()) {
                case SECTION_P1_WIFI:
                case SECTION_P1_WIFI_FROM_FROOM_RACE:
                case SECTION_P1_WIFI_FROM_FIND_FRIEND:
                case SECTION_FRIENDS_LIST_1:
                case SECTION_FRIENDS_LIST_2:
                    switch (mGameMode) {
                    case GAME_MODE_VS:
                        section = SECTION_P1_WIFI_VS_VOTING;
                        break;
                    case GAME_MODE_BATTLE:
                        section = SECTION_P1_WIFI_BATTLE_VOTING;
                        break;
                    }
                    break;
                case SECTION_P2_WIFI:
                case SECTION_P2_WIFI_FROM_FROOM_RACE:
                case SECTION_P2_WIFI_FROM_FIND_FRIEND:
                    switch (mGameMode) {
                    case GAME_MODE_VS:
                        section = SECTION_P2_WIFI_VS_VOTING;
                        break;
                    case GAME_MODE_BATTLE:
                        section = SECTION_P2_WIFI_BATTLE_VOTING;
                        break;
                    }
                    break;
                }
                SectionMgr::sInstance->setNextSection(section, 0);
                SectionMgr::sInstance->requestSceneChange(0, 0xff);
            } else {
                startLiveView();
                SectionMgr::sInstance->requestSceneChange(0, 0xff);
            }
            mState = STATE_LEAVING_SECTION;
        }
        break;
    case STATE_QUITTING:
        if (getState() == STATE_ACTIVE && NetManager::getInstance()->isConnectionStateIdle() == true) {
            endStateAnimated(1, 0.0f);
        }
        break;
    }

    mDummyBack.mIsHidden = (mState == STATE_SEARCHING && mResult == RESULT_NONE) == false;
    mTitleText.mIsHidden = !(mState != STATE_SELECTING && mState != STATE_QUITTING);
}

inline void GlobeSearch::quit() {
    NetManager::getInstance()->resetRH1andROOM();
    mState = STATE_QUITTING;
    switch (mSearchMode) {
    case SEARCH_MODE_WORLDWIDE:
    case SEARCH_MODE_REGIONAL:
        mNextPageId = PAGE_WFC_MODE_SELECT;
        break;
    case SEARCH_MODE_FRIEND_WORLDWIDE:
    case SEARCH_MODE_FRIEND_REGIONAL:
        mNextPageId = PAGE_FRIEND_LIST;
        break;
    }
}

void GlobeSearch::onResume() {
    switch (mState) {
    case STATE_SELECTING:
        if (SectionMgr::sInstance->mSectionParams->mCombos[0].mSelCharacter == -1) {
            quit();
        } else {
            if (NetManager::getInstance()->getMatchMakingInfo().m_playerCount <= mLocalPlayerCount) {
                switch (mSearchMode) {
                case SEARCH_MODE_WORLDWIDE:
                case SEARCH_MODE_REGIONAL:
                    mMessageWindow.setMessage(MESSAGE_ID_SEARCHING);
                    break;
                case SEARCH_MODE_FRIEND_WORLDWIDE:
                case SEARCH_MODE_FRIEND_REGIONAL:
                    mMessageWindow.setMessage(MESSAGE_ID_JOINING);
                    break;
                }
            }
            mState = STATE_SEARCHING;
        }
        mCountdownControl.fadeOut();
        break;
    case STATE_ERROR:
        quit();
        break;
    }
}

void GlobeSearch::setGameMode(GameMode gameMode) {
    mGameMode = gameMode;
    setRaceGameMode();
}

void GlobeSearch::updatePlayers() {
    if (mResult != RESULT_NONE) {
        return;
    }
    s32 playerCount = mLocalPlayerCount;
    s32 matchedPlayerCount = NetManager::getInstance()->getMatchMakingInfo().m_playerCount;
    if (matchedPlayerCount > playerCount) {
        playerCount = matchedPlayerCount;
    }
    mPlayerCount = playerCount;
    if (!USERHandler::getInstance()->areAllMiisReady()) {
        return;
    }
    if (NetManager::getInstance()->getMatchMakingInfo().m_matchingSuspended) {
        mResult = RESULT_FOUND;
    } else if (RACEHEADER1Handler::getInstance()->courseValid()) {
        mResult = RESULT_RACE_RUNNING;
    }
    if (mResult == RESULT_NONE) {
        return;
    }

    s32 player = mLocalPlayerCount;
    for (u32 aid = 0; aid < PLAYER_COUNT; aid++) {
        if (NetManager::getInstance()->isMyAid(aid)) {
            continue;
        }
        u32 count = NetManager::getInstance()->getPlayerCountForAid(aid);
        for (int i = 0; (u8)i < count; i++) {
            mMiiGroup.loadPlayerMii(player, (u8)aid, (u8)i);
            u16 longitude = USERHandler::getInstance()->getRecvLongitude((u8)aid);
            u16 latitude = USERHandler::getInstance()->getRecvLatitude((u8)aid);
            u32 location = USERHandler::getInstance()->getRecvLocation((u8)aid);
            mPlayers[player].setMii(&mMiiGroup, player, longitude, latitude, location);
            player++;
        }
    }
}

static inline void setModeFlag(RaceConfig::Settings::ModeFlags flag, bool isSet) {
    if (isSet) {
        (u32&)RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags |= flag;
    } else {
        (u32&)RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &= ~flag;
    }
}

static inline void setTeams(bool isTeams) { setModeFlag(RaceConfig::Settings::MODE_FLAG_TEAMS, isTeams); }

static inline void setMirror(bool isMirror) { setModeFlag(RaceConfig::Settings::MODE_FLAG_MIRROR, isMirror); }

static inline bool isCharacterValid(u32 characterId) {
    bool isValid = false;
    if (characterId <= CHARACTER_ID_MAX) {
        isValid = true;
    }
    return isValid;
}

static inline bool isVehicleValid(u32 vehicleId) {
    bool isValid = false;
    if (vehicleId <= VEHICLE_ID_MAX) {
        isValid = true;
    }
    return isValid;
}

static inline bool isComboValid(u32 characterId, u32 vehicleId) {
    bool isValid = false;
    if (isCharacterValid(characterId) && isVehicleValid(vehicleId)) {
        isValid = true;
    }
    return isValid;
}

//! Whether everything is known that is needed to show the players of this console.
static inline bool isConsoleValid(u8 aid) {
    s32 characterId = RACEHEADER1Handler::getInstance()->getKartId(aid, 0);
    s32 vehicleId = RACEHEADER1Handler::getInstance()->getCharId(aid, 0);
    bool isValid = false;
    if (isComboValid(characterId, vehicleId) && USERHandler::getInstance()->isAidRegistered(aid)) {
        isValid = true;
    }
    return isValid;
}

void GlobeSearch::startLiveView() {
    Util::Random random;
    NetManager::getInstance()->updateAidMapping();
    RaceConfig::spInstance->clear();
    RaceConfig::spInstance->mMenuScenario.mSettings.mSeed1 = RACEHEADER1Handler::getInstance()->getSelectId();
    RaceConfig::spInstance->mMenuScenario.mSettings.mCameraMode = RaceConfig::Settings::CAMERA_MODE_LIVE_VIEW;
    switch (mGameMode) {
    case GAME_MODE_VS:
        RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode = RaceConfig::Settings::GAMEMODE_PUBLIC_VS;
        setTeams(false);
        switch (RACEHEADER1Handler::getInstance()->getEngineClass()) {
        case ENGINE_CLASS_100CC:
            RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = 1;
            setMirror(false);
            break;
        case ENGINE_CLASS_150CC:
            RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = 2;
            setMirror(false);
            break;
        case ENGINE_CLASS_MIRROR:
            RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = 2;
            setMirror(true);
            break;
        }
        RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId =
            (::System::CourseId)RACEHEADER1Handler::getInstance()->getCourseId();
        if (mLocalPlayerCount == 1) {
            SectionMgr::sInstance->setNextSection(SECTION_P1_WIFI_VS_LIVEVIEW, 0);
        } else {
            SectionMgr::sInstance->setNextSection(SECTION_P2_WIFI_VS_LIVEVIEW, 0);
        }
        break;
    case GAME_MODE_BATTLE:
        RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode = RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE;
        RaceConfig::spInstance->mMenuScenario.mSettings.mBattleType = RACEHEADER1Handler::getInstance()->getBattleType();
        setTeams(true);
        RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = 0;
        setMirror(false);
        RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId =
            (::System::CourseId)RACEHEADER1Handler::getInstance()->getCourseId();
        if (mLocalPlayerCount == 1) {
            SectionMgr::sInstance->setNextSection(SECTION_P1_WIFI_BT_LIVEVIEW, 0);
        } else {
            SectionMgr::sInstance->setNextSection(SECTION_P2_WIFI_BT_LIVEVIEW, 0);
        }
        break;
    }

    for (int i = 0; i < PLAYER_COUNT; i++) {
        u8 aid = NetManager::getInstance()->getAidFromPlayerId(i);
        if (aid < PLAYER_COUNT) {
            bool isValid = isConsoleValid(aid);
            // The guest of a console comes right after its owner.
            s32 playerIdx;
            if (i > 0 && aid == NetManager::getInstance()->getAidFromPlayerId(i - 1)) {
                playerIdx = 1;
            } else {
                playerIdx = 0;
            }
            RaceConfig::spInstance->mMenuScenario.playerAt(i).mPlayerType = RaceConfig::Player::TYPE_REAL_ONLINE;
            if (isValid) {
                SectionMgr::sInstance->mSectionParams->mPlayerMiis.loadPlayerMii(i, aid, playerIdx);
                if (playerIdx == 0) {
                    switch (mGameMode) {
                    case GAME_MODE_VS:
                        RaceConfig::spInstance->mMenuScenario.playerAt(i).mRating.setPoints(
                            USERHandler::getInstance()->getRecvVR(aid));
                        break;
                    case GAME_MODE_BATTLE:
                        RaceConfig::spInstance->mMenuScenario.playerAt(i).mRating.setPoints(
                            USERHandler::getInstance()->getRecvBR(aid));
                        break;
                    }
                } else {
                    RaceConfig::spInstance->mMenuScenario.playerAt(i).mRating.setPoints(DEFAULT_RATING);
                }
                s32 characterId = RACEHEADER1Handler::getInstance()->getKartId(aid, playerIdx);
                if ((u32)characterId > CHARACTER_ID_MAX) {
                    characterId = 0;
                }
                RaceConfig::spInstance->mMenuScenario.playerAt(i).mCharacterId = (::System::CharacterId)characterId;
                s32 vehicleId = RACEHEADER1Handler::getInstance()->getCharId(aid, playerIdx);
                if ((u32)vehicleId > VEHICLE_ID_MAX) {
                    vehicleId = 1;
                }
                RaceConfig::spInstance->mMenuScenario.playerAt(i).mVehicleId = (::System::VehicleId)vehicleId;
                u8 starRank = RACEHEADER1Handler::getInstance()->getStarRank(aid, playerIdx);
                SectionMgr::sInstance->mSectionParams->mOnlineParams.setRankBMG(i, starRank);
                u8 region = USERHandler::getInstance()->getRecvPacket(aid).m_matchingArea;
                if (region <= REGION_MAX) {
                    SectionMgr::sInstance->mSectionParams->mOnlineParams.mRegionId[i] = region;
                } else {
                    SectionMgr::sInstance->mSectionParams->mOnlineParams.mRegionId[i] = REGION_NONE;
                }
            } else {
                SectionMgr::sInstance->mSectionParams->mPlayerMiis.loadDefaultMii(
                    i, (u8)random.nextU32(DEFAULT_MII_COUNT));
                RaceConfig::spInstance->mMenuScenario.playerAt(i).mRating.setPoints(DEFAULT_RATING);
                RaceConfig::spInstance->mMenuScenario.playerAt(i).mCharacterId = (::System::CharacterId)0;
                RaceConfig::spInstance->mMenuScenario.playerAt(i).mVehicleId = (::System::VehicleId)1;
                SectionMgr::sInstance->mSectionParams->mOnlineParams.setRankBMG(i, 0);
                SectionMgr::sInstance->mSectionParams->mOnlineParams.mRegionId[i] = REGION_NONE;
            }
            RaceConfig::Player& player = RaceConfig::spInstance->mMenuScenario.playerAt(i);
            player.mPrevFinishPos = 0;
            player.mPreviousScore = 0;
            if (RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags & RaceConfig::Settings::MODE_FLAG_TEAMS) {
                u32 team = RACEHEADER1Handler::getInstance()->getTeam(aid, playerIdx);
                RaceConfig::spInstance->mMenuScenario.playerAt(i).mTeam = (::System::BattleTeam)team;
            } else {
                RaceConfig::spInstance->mMenuScenario.playerAt(i).mTeam = (::System::BattleTeam)2;
            }
        } else {
            RaceConfig::spInstance->mMenuScenario.playerAt(i).mPlayerType = RaceConfig::Player::TYPE_NONE;
            SectionMgr::sInstance->mSectionParams->mPlayerMiis.deleteMii(i);
        }
    }
    SectionMgr::sInstance->mSectionParams->copyMiisToRaceConfig();
}

void GlobeSearch::onBackPress(u32 hudSlotId) {
    if (mState == STATE_SEARCHING && mResult == RESULT_NONE) {
        for (int i = 0; i < mShownPlayerCount; i++) {
            mPlayers[i].disappear();
        }
        mShownPlayerCount = 0;
        mMessageWindow.hide();
        switch (SectionMgr::sInstance->mCurSection->getSectionId()) {
        case SECTION_P1_WIFI:
        case SECTION_P1_WIFI_FROM_FROOM_RACE:
        case SECTION_P1_WIFI_FROM_FIND_FRIEND:
        case SECTION_FRIENDS_LIST_1:
        case SECTION_FRIENDS_LIST_2:
            addPageLayer(PAGE_DRIFT_SELECT, 1);
            break;
        case SECTION_P2_WIFI:
        case SECTION_P2_WIFI_FROM_FROOM_RACE:
        case SECTION_P2_WIFI_FROM_FIND_FRIEND:
            addPageLayer(PAGE_MULTIPLAYER_DRIFT_SELECT, 1);
            break;
        }
        mState = STATE_SELECTING;
        playSound(SOUND_ID_BACK, -1);
    }
}

void GlobeSearch::onFrontPress(u32 hudSlotId) {
    if (mState == STATE_SHOWING_MIIS) {
        mIsSkipRequested = true;
    }
}

} // namespace Pages
} // namespace UI
