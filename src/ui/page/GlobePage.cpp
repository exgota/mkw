// The page with the globe (page 0x95): shows where on earth a player lives, with their Mii, name, friend code and flag,
// and a small window that says what they are doing. Other pages tell it whom to show.
// Class layouts adapted from Pulsar (MIT, Copyright (c) 2023 MelgMKW), names informed by mkw-sp (MIT, Copyright (c)
// 2021-2023 Pablo Stebler).

#pragma legacy_struct_alignment off

#include <stdio.h>

#include <system/Friend.hpp>
#include <system/Mii.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/FriendList.hpp>
#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/mii/MiiGroup.hpp>
#include <ui/page/Other/Globe.hpp>
#include <ui/section/Section.hpp>
#include <ui/section/SectionMgr.hpp>
#include <ui/section/SectionParams.hpp>
#include <ui/text/Text.hpp>


struct GlobeMgr;
struct StreamsMgr;
struct FriendMgr;

struct MenuScene {
    u8 _000[0xc94];
    u8 mHeapCollection[4]; // 0xc94
};

extern "C" {
extern GlobeMgr* sInstance__8GlobeMgr;
extern FriendMgr* lbl_1_bss_4A30;
extern StreamsMgr* lbl_1_bss_4C50;

MenuScene* getGameScene();
void setGroupIdAll__14HeapCollectionFl(void*, u16 groupId);
void fn_1_14AFA0();

void setView__8GlobeMgrFl(GlobeMgr*, s32 view);
bool isMiiEnabled__8GlobeMgrFv(GlobeMgr*);                                              // isMiiEnabled
void setPosition__8GlobeMgrFlff(GlobeMgr*, s32 movement, f32 longitude, f32 latitude);   // setPosition
void setMii__8GlobeMgrFRCQ26System3Mii(GlobeMgr*, const System::Mii* mii);                      // setMii
void displayMii__8GlobeMgrFv(GlobeMgr*);                                              // displayMii
void resetGlobeMii__8GlobeMgrFv(GlobeMgr*);                                              // resetMii

void SaveManager_getLocation(System::SaveDataManager*, u32* location);
void SaveDataManager_getLongitude(System::SaveDataManager*, s16* longitude);
void SaveDataManager_getLatitude(System::SaveDataManager*, s16* latitude);

const UI::FriendListEntry* FriendList_getFriendEntry(const UI::FriendList*, u32 idx);    // getFriendEntry
s32 FriendList_getFriendStatus(const UI::FriendList*, u32 idx);                           // getFriendStatus
u64 FriendMgr_createFriendCode(FriendMgr*);                                              // createFriendCode
void AudioStreamsMgr_changeStream(StreamsMgr*, s32, u32 delay);                            // changeStream
UI::Mii* getMii__Q22UI8MiiGroupFl(UI::MiiGroup*, u8 index);
}

namespace UI {
namespace Pages {

static inline FriendList* getFriendList() { return SectionMgr::sInstance->mCurSection->mFriendList; }

static inline u32 getFriendLocation(const ::System::Friend* data) {
    return data->mData.mCountry;
}

Globe::Globe() : mMii(), mSender() {}

Globe::~Globe() {}

void Globe::onInit() {
    switch (SectionMgr::sInstance->mCurSection->getSectionId()) {
    case SECTION_P1_WIFI:
    case SECTION_P1_WIFI_FROM_FROOM_RACE:
    case SECTION_P1_WIFI_FROM_FIND_FRIEND:
    case SECTION_P2_WIFI:
    case SECTION_P2_WIFI_FROM_FROOM_RACE:
    case SECTION_P2_WIFI_FROM_FIND_FRIEND:
    case SECTION_FRIENDS_LIST_1:
    case SECTION_FRIENDS_LIST_2:
    case (SectionId)0xa5: // no name yet
        setGroupIdAll__14HeapCollectionFl(getGameScene()->mHeapCollection, 0);
        setGroupIdAll__14HeapCollectionFl(getGameScene()->mHeapCollection, 13);
        fn_1_14AFA0();
        setGroupIdAll__14HeapCollectionFl(getGameScene()->mHeapCollection, 0);
        setGroupIdAll__14HeapCollectionFl(getGameScene()->mHeapCollection, 6);
        break;
    }
    mManipulatorManager.init(0, false);
    setManipulatorManager(&mManipulatorManager);
    initControlGroup(2);
    addControl(0, &mMessage, 0);
    mMessage.load("globe", "CommentWindow", "Comment");
    addControl(1, &mMiiName, 0);
    {
        ControlLoader loader(&mMiiName);
        const char* animations[] = {nullptr, nullptr};
        loader.load("globe", "NameWindow", "Name", animations);
    }
    setTransitionSound(0, 0);
}

void Globe::onActivate() { setView0(); }

void Globe::beforeEntranceAnimations() { endState(); }

void Globe::beforeExitAnimations() { endExitState(); }

void Globe::afterControlUpdate() {
    if (mCurrentState == UI::STATE_ACTIVE) {
        switch (mState) {
        case STATE_SELF_MOVING:
            if (mMessage.isHidden() && isMiiEnabled__8GlobeMgrFv(sInstance__8GlobeMgr)) {
                displayMii__8GlobeMgrFv(sInstance__8GlobeMgr);
                setMiiName(getMii__Q22UI8MiiGroupFl(&SectionMgr::sInstance->mSectionParams->mLocalPlayerMiis, 0));
                setFriendCode(FriendMgr_createFriendCode(lbl_1_bss_4A30));
                u32 location = 0xffffffff;
                SaveManager_getLocation(::System::SaveDataManager::spInstance, &location);
                setFlag(location);
                callHandler(*getMii__Q22UI8MiiGroupFl(&SectionMgr::sInstance->mSectionParams->mLocalPlayerMiis, 0));
                mState = STATE_SELF;
            }
            break;
        case STATE_MII_MOVING:
            if (mMessage.isHidden() && isMiiEnabled__8GlobeMgrFv(sInstance__8GlobeMgr)) {
                displayMii__8GlobeMgrFv(sInstance__8GlobeMgr);
                setMiiName(&mMii.get());
                setCountry(mLocation);
                setFlag(mLocation);
                callHandler(reinterpret_cast<Mii&>(mMii));
                mState = STATE_MII;
            }
            break;
        case STATE_FRIEND_MOVING:
        case STATE_FRIEND_MOVING_QUIET:
            if (mMessage.isHidden() && isMiiEnabled__8GlobeMgrFv(sInstance__8GlobeMgr)) {
                displayMii__8GlobeMgrFv(sInstance__8GlobeMgr);
                setMiiName(&mMii.get());
                setFriendCode(FriendList_getFriendEntry(getFriendList(), mFriendIdx)->mFriendCode);
                setFlag(getFriendLocation(getFriendList()->getFriend(mFriendIdx)));
                mFriendStatus = -2;
                callHandler(reinterpret_cast<Mii&>(mMii));
                mState = STATE_FRIEND;
                playSound(60, -1);
            }
            break;
        case STATE_FRIEND_CODE_MOVING:
            if (mMessage.isHidden()) {
                setFriendCode(FriendList_getFriendEntry(getFriendList(), mFriendIdx)->mFriendCode);
                mState = STATE_FRIEND_CODE;
            }
            break;
        case STATE_MESSAGE_MOVING:
            if (mMessage.isHidden() && isMiiEnabled__8GlobeMgrFv(sInstance__8GlobeMgr)) {
                displayMii__8GlobeMgrFv(sInstance__8GlobeMgr);
                setMiiName(&mMii.get());
                s32 icon = ICON_COMMENT;
                switch (mMessageType) {
                case MESSAGE_NORMAL:
                    icon = ICON_COMMENT;
                    break;
                case MESSAGE_REGISTER_FRIEND:
                    icon = ICON_REGISTER_FRIEND;
                    break;
                case MESSAGE_START:
                    icon = ICON_CLOSE_MATCHING;
                    break;
                }
                mMessage.show(mBmgId, icon, &mSender.get());
                setFlag(mLocation);
                callHandler(reinterpret_cast<Mii&>(mMii));
                mState = STATE_MESSAGE;
                playSound(60, -1);
                if (icon == ICON_CLOSE_MATCHING) {
                    AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 1, 60);
                }
            }
            break;
        }
    }
    if (mState == STATE_FRIEND) {
        s32 status = FriendList_getFriendStatus(getFriendList(), mFriendIdx);
        if (status != mFriendStatus) {
            mMessage.hide();
        }
        if (mMessage.isHidden()) {
            mFriendStatus = status;
            s32 icon;
            switch (mFriendStatus) {
            case 3:
                icon = ICON_FRIEND_PARENT;
                break;
            case 21:
            case 22:
            case 23:
            case 24:
                icon = ICON_RANDOM_MATCHING;
                break;
            case 2:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 25:
            case 26:
                icon = ICON_ONLINE;
                break;
            default:
                icon = ICON_OFFLINE;
                break;
            }
            u32 bmgId = getFriendActivityBmg(reinterpret_cast<const u32&>(mFriendStatus));
            if (bmgId != 0) {
                mMessage.show(bmgId, icon, nullptr);
                playSound(60, -1);
            }
        }
    }
}

void Globe::showSelf(const Handler* onShown) {
    mOnShown = onShown;
    clear();
    SaveManager_getLocation(::System::SaveDataManager::spInstance, &mLocation);
    s16 longitude, latitude;
    SaveDataManager_getLongitude(::System::SaveDataManager::spInstance, &longitude);
    SaveDataManager_getLatitude(::System::SaveDataManager::spInstance, &latitude);
    GlobeMgr* globe = sInstance__8GlobeMgr;
    setMii__8GlobeMgrFRCQ26System3Mii(globe, getMii__Q22UI8MiiGroupFl(&SectionMgr::sInstance->mSectionParams->mLocalPlayerMiis, 0));
    setPosition__8GlobeMgrFlff(sInstance__8GlobeMgr, 1, toDegrees(longitude), toDegrees(latitude));
    mState = STATE_SELF_MOVING;
}

#pragma legacy_struct_alignment on // copies the Mii byte by byte
void Globe::showMii(
    const Mii& mii, u16 longitude, u16 latitude, u32 location, bool isNear, const Handler* onShown) {
    mMii.get() = mii;
    mLocation = location;
    mOnShown = onShown;
    clear();
    if (isNear) {
        setPosition__8GlobeMgrFlff(sInstance__8GlobeMgr, 4, toDegrees(longitude), toDegrees(latitude));
    } else {
        setPosition__8GlobeMgrFlff(sInstance__8GlobeMgr, 3, toDegrees(longitude), toDegrees(latitude));
    }
    setMii__8GlobeMgrFRCQ26System3Mii(sInstance__8GlobeMgr, &mMii.get());
    mState = STATE_MII_MOVING;
}
#pragma legacy_struct_alignment off

#pragma legacy_struct_alignment on // copies the Mii byte by byte
void Globe::showFriend(const Mii& mii, u32 friendIdx, const Handler* onShown) {
    mMii.get() = mii;
    mFriendIdx = friendIdx;
    mOnShown = onShown;
    clear();
    setMii__8GlobeMgrFRCQ26System3Mii(sInstance__8GlobeMgr, &mMii.get());
    const ::System::Friend* data = getFriendList()->getFriend(mFriendIdx);
    setPosition__8GlobeMgrFlff(
        sInstance__8GlobeMgr, 2, toDegrees(data->mData.mLongitude), toDegrees(data->mData.mLatitude));
    mLocation = data->mData.mCountry;
    mState = STATE_FRIEND_MOVING;
}
#pragma legacy_struct_alignment off

void Globe::setFriendActivityVisible(bool isVisible) {
    if (isVisible) {
        switch (mState) {
        case STATE_FRIEND_MOVING_QUIET:
            mState = STATE_FRIEND_MOVING;
            break;
        case STATE_FRIEND_QUIET:
            mState = STATE_FRIEND;
            break;
        }
    } else {
        switch (mState) {
        case STATE_FRIEND_MOVING:
            mState = STATE_FRIEND_MOVING_QUIET;
            break;
        case STATE_FRIEND:
            mState = STATE_FRIEND_QUIET;
            break;
        }
        mMessage.hide();
    }
}

void Globe::showFriendCode(u32 friendIdx) {
    mFriendIdx = friendIdx;
    mOnShown = nullptr;
    clear();
    setView__8GlobeMgrFl(sInstance__8GlobeMgr, 1);
    mState = STATE_FRIEND_CODE_MOVING;
}

#pragma legacy_struct_alignment on // copies the Mii byte by byte
void Globe::setMessage(const Mii& mii, u16 longitude, u16 latitude, u32 location, u32 bmgId, u32 type,
    const Mii* sender, const Handler* onShown) {
    mMii.get() = mii;
    mLocation = location;
    mBmgId = bmgId;
    mOnShown = onShown;
    mMessageType = type;
    if (sender != nullptr) {
        mSender.get() = *sender;
    }
    clear();
    setPosition__8GlobeMgrFlff(sInstance__8GlobeMgr, 2, toDegrees(longitude), toDegrees(latitude));
    setMii__8GlobeMgrFRCQ26System3Mii(sInstance__8GlobeMgr, &mMii.get());
    mState = STATE_MESSAGE_MOVING;
}
#pragma legacy_struct_alignment off

void Globe::setView2() {
    mOnShown = nullptr;
    clear();
    setView__8GlobeMgrFl(sInstance__8GlobeMgr, 2);
    mState = STATE_VIEW_2;
}

void Globe::setView1() {
    mOnShown = nullptr;
    clear();
    setView__8GlobeMgrFl(sInstance__8GlobeMgr, 1);
    mState = STATE_VIEW_1;
}

void Globe::setView0() {
    mOnShown = nullptr;
    clear();
    setView__8GlobeMgrFl(sInstance__8GlobeMgr, 0);
    mState = STATE_VIEW_0;
}

void Globe::setPosition6(u16 longitude, u16 latitude) {
    mOnShown = nullptr;
    clear();
    setPosition__8GlobeMgrFlff(sInstance__8GlobeMgr, 6, toDegrees(longitude), toDegrees(latitude));
    mState = STATE_POSITION_6;
}

void Globe::setPosition5(u16 longitude, u16 latitude) {
    mOnShown = nullptr;
    clear();
    setPosition__8GlobeMgrFlff(sInstance__8GlobeMgr, 5, toDegrees(longitude), toDegrees(latitude));
    mState = STATE_POSITION_5;
}

void Globe::clear() {
    mMessage.hide();
    mMiiName.resetMsg();
    resetGlobeMii__8GlobeMgrFv(sInstance__8GlobeMgr);
    mMiiName.setPaneVisibility("flag_null", false);
}

void Globe::setMiiName(Mii* mii) {
    Text::Info info;
    info.mMiis[0] = mii;
    mMiiName.setTextBoxMessage("mii_name", 9501, &info);
    mMiiName.setTextBoxMessage("shadow", 9501, &info);
}

void Globe::setFriendCode(const u64& friendCode) {
    Text::Info info;
    info.mIntToPass[0] = friendCode / 100000000 % 10000;
    info.mIntToPass[1] = friendCode / 10000 % 10000;
    info.mIntToPass[2] = friendCode % 10000;
    mMiiName.setTextBoxMessage("user_id", 2110, &info);
    mMiiName.setTextBoxMessage("user_id_shadow", 2110, &info);
}

void Globe::setCountry(u32 location) {
    u32 bmgId = 5600 + (location >> 24);
    mMiiName.setTextBoxMessage("user_id", bmgId);
    mMiiName.setTextBoxMessage("user_id_shadow", bmgId);
}

void Globe::setFlag(u32 location) {
    char pictureName[8];
    snprintf(pictureName, 7, "%03d", location >> 24);
    if (mMiiName.picturePaneExists(pictureName)) {
        mMiiName.setPicturePane("flag", pictureName);
        mMiiName.setPicturePane("flag_shadow", pictureName);
        mMiiName.setPaneVisibility("flag_null", true);
    }
}

void Globe::callHandler(const Mii& mii) {
    if (mOnShown != nullptr) {
        (*mOnShown)(mii);
        mOnShown = nullptr;
    }
}

f32 Globe::toDegrees(s32 angle) { return 360.0f / 65536.0f * (s16)angle; }

u32 Globe::getFriendActivityBmg(u32 status) {
    switch (status) {
    case 1:
        return 5301;
    case 2:
        return 5300;
    case 3:
        return 5304;
    case 4:
        return 5306;
    case 5:
        return 5311;
    case 6:
        return 5312;
    case 7:
        return 5313;
    case 8:
        return 5314;
    case 9:
        return 5315;
    case 10:
        return 5316;
    case 11:
        return 5317;
    case 12:
        return 5318;
    case 13:
        return 5319;
    case 14:
        return 5320;
    case 15:
        return 5321;
    case 16:
        return 5322;
    case 17:
        return 5323;
    case 18:
        return 5324;
    case 19:
        return 5325;
    case 20:
        return 5326;
    case 21:
        return 5307;
    case 22:
        return 5308;
    case 23:
        return 5309;
    case 24:
        return 5310;
    case 25:
        return 5309;
    case 26:
        return 5310;
    }
    return 0;
}

const char* Globe::MessageWindow::getTypeName() const { return "GlobePage::MessageWindow"; }

void Globe::MessageWindow::load(const char* folderName, const char* ctrName, const char* variant) {
    ControlLoader loader(this);
    static const char sFade[] = "Fade";
    static const char sHide[] = "Hide";
    static const char sFadein[] = "Fadein";
    static const char sShow[] = "Show";
    static const char sFadeout[] = "Fadeout";
    static const char sType[] = "Type";
    static const char sOffline[] = "Offline";
    static const char sOnline[] = "Online";
    static const char sRandomMatching[] = "RandomMatching";
    static const char sFriendParent[] = "FriendParent";
    static const char sComment[] = "Comment";
    static const char sRegisterFriend[] = "RegisterFriend";
    static const char sCloseMatching[] = "CloseMatching";
    const char* animations[] = {
        sFade, sHide, sFadein, sShow, sFadeout, nullptr, sType, sOffline, sOnline, sRandomMatching, sFriendParent,
        sComment, sRegisterFriend, sCloseMatching, nullptr, nullptr,
    };
    loader.load(folderName, ctrName, variant, animations);
}

void Globe::MessageWindow::initSelf() {
    mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
    mAnimator.getAnimationGroupById(1).playAnimationAtFrame(4, 0.0f);
}

void Globe::MessageWindow::show(u32 bmgId, s32 icon, Mii* mii) {
    Text::Info info;
    info.mMiis[0] = mii;
    setMessage(bmgId, &info);
    mAnimator.getAnimationGroupById(0).playAnimationAtFrame(1, 0.0f);
    mAnimator.getAnimationGroupById(1).playAnimationAtFrame(icon, 0.0f);
}

void Globe::MessageWindow::hide() {
    AnimationGroup& fade = mAnimator.getAnimationGroupById(0);
    switch (fade.mCurAnimation) {
    case 1:
        fade.playAnimationAtFrame(3, 1.0f - fade.getPercent(fade.mCurAnimation));
        break;
    case 2:
        fade.playAnimationAtFrame(3, 0.0f);
        break;
    }
}

bool Globe::MessageWindow::isHidden() const {
    const AnimationGroup& group = mAnimator.getAnimationGroupById(0);
    return group.mCurAnimation == 0;
}

NW4R_UT_RTTI_DEF_DERIVED(Globe, Page);
NW4R_UT_RTTI_DEF_DERIVED(Globe::MessageWindow, LayoutUIControl);

} // namespace Pages
} // namespace UI
