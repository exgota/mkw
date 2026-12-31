// Two pages of the rankings: the list of the ten best players of a course or competition (page 0xaf), and the page
// without a picture that downloads this list from the server first (page 0xae).
// Class layouts of the base classes adapted from Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#pragma legacy_struct_alignment off

#include <ui/page/Other/RankingDetail.hpp>

#include <stdio.h>

#include <net/NetManager.hpp>
#include <system/Competition.hpp>
#include <system/Nwc24Manager.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/FriendList.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/page/Other/ActionLess.hpp>
#include <ui/page/Other/Approve.hpp>
#include <ui/page/Other/Message.hpp>
#include <ui/page/Other/WFCConnect.hpp>
#include <ui/section/Section.hpp>
#include <ui/section/SectionMgr.hpp>

using System::CompetitionWrapper;
using System::License;
using System::RawMii;
using System::SaveDataManager;

inline const License::Unk9188& License::getUnk9188(u16 idx) const {
    return m_9188[idx];
}

extern "C" {
void qsort(void* base, u32 count, u32 size, int (*compare)(const void* left, const void* right));

bool FriendList_isFriendStatusLessThan25(UI::FriendList* list, u32 friendIdx); // is it a friend whose data has arrived
void SaveManager_getLocation(SaveDataManager* manager, u32* location);
// Ask the server for the ten best players of a course and of a competition.
bool fn_1_1636E8(void* nwc24Manager, s32 courseId, s32 region, RankingList* list);
bool fn_1_163838(void* nwc24Manager, s32 competitionId, s32 region, RankingList* list);
wchar_t* fn_1_15BFDC(void* nwc24Manager, s32 competitionId); // the title of the competition
}

// A time that stays in memory, because it has a destructor.
struct RankingTime : public TimeValue {
    ~RankingTime() { u8 i; }
};

// The time that a friend sent.
struct FriendEntry {
    FriendEntry() { mTime.mIsValid = false; }

    RawMii mMii;       // 0x00
    TimeValue mTime;   // 0x4c
    u32 mCharacterId;  // 0x58
    u32 mVehicleId;    // 0x5c
    s32 mControllerId; // 0x60
};

namespace UI {

enum {
    FRIEND_COUNT = 30,
    COMPETITION_COUNT = 10,
};

enum {
    BMG_COURSE_NAMES = 0x2490,
    BMG_COMPETITION_NAME = 0x19ca,
    BMG_TITLE_FRIENDS = 0x1775,
    BMG_TITLE_CONTINENT = 0x1776,
    BMG_TITLE_WORLD = 0x1777,
    BMG_TIME = 0x17a4,
    BMG_DOWNLOADING = 0x17e2,
    BMG_DOWNLOAD_FAILED = 0x17e3,
    BMG_NO_RANKING = 0x17e4,
    BMG_CONNECT = 0x17e9,
    BMG_CONNECT_QUESTION = 0x17ea,
    BMG_MII_NAME = 0x251d,
};

static inline Section* getSection() {
    return SectionMgr::sInstance->mCurSection;
}

// The page, if it is of this class.
template <typename T> static inline T* findPage(PageId id) {
    return castPage<T>(getSection()->mPages[id]);
}

static inline void setVisible(nw4r::lyt::Pane* pane, u32 flags) {
    flags |= pane->mFlag & 0xfe;
    pane->mFlag = flags;
}

static inline BOOL readCompetitionTime(const System::RawFriend::Competition& competition, TimeValue* time) {
    if ((s32)competition.mId >= 0) {
        time->set(competition.mMinutes, competition.mSeconds, competition.mMilliseconds);
        return TRUE;
    }
    return FALSE;
}

static inline s32 getCompetitionController(const System::RawFriend& friend_, u8 idx) {
    if ((s32)friend_.mCompetitions[idx].mId >= 0) {
        return friend_.mCompetitions[idx].m_4_25;
    }
    return -1;
}

namespace Pages {

NW4R_UT_RTTI_DEF_DERIVED(RankingDetailItem, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(RankingDetail, Page);
NW4R_UT_RTTI_DEF_DERIVED(RankingTopTenDownload, Page);

const char* RankingDetailItem::getTypeName() const {
    return "RankingDetailItem";
}

RankingDetailItem::RankingDetailItem() {}

RankingDetailItem::~RankingDetailItem() {}

void RankingDetailItem::load(s32 number, MiiGroup* miis, s32 miiIndex) {
    ControlLoader loader(this);
    const char* animations[] = {"Loop", "Loop", nullptr, "MyData", "MyData", "OtherData", nullptr, nullptr};
    char variant[16];
    snprintf(variant, 15, "Item%d", number);
    loader.load("ranking", "RankingDetailItem", variant, animations);
    mAnimator.getAnimationGroupById(1).playAnimationAtFrame(1, 0.0f);
    mMiis = miis;
    mMiiIndex = miiIndex;
    setMiiPane("chara_icon", *mMiis, mMiiIndex, 2);
    setMiiPane("chara_icon_sha", *mMiis, mMiiIndex, 2);
}

void RankingDetailItem::initSelf() {
    mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
}

void RankingDetailItem::show(const RankingListEntry& entry) {
    mMiis->loadMii(mMiiIndex, reinterpret_cast<const RFLStoreData*>(&entry.mMii));
    {
        Text::Info info;
        info.mMiis[0] = mMiis->getMii(mMiiIndex);
        setTextBoxMessage("player_name", BMG_MII_NAME, &info);
    }
    nw4r::lyt::Pane* controllerPane = getPaneByName("controller");
    setVisible(controllerPane, entry.mControllerId == 0);

    char flag[8];
    snprintf(flag, 7, "%03d", entry.mCountry);
    if (picturePaneExists(flag)) {
        setPicturePane("national_flag", flag);
        getPaneByName("national_flag")->SetVisible(true);
    } else {
        getPaneByName("national_flag")->SetVisible(false);
    }

    {
        Text::Info info;
        info.mIntToPass[0] = (u8)entry.mTime.asTime().getClampedMinutes();
        info.mIntToPass[1] = entry.mTime.asTime().getClampedSeconds();
        info.mIntToPass[2] = entry.mTime.asTime().getClampedMilliseconds();
        setTextBoxMessage("time", BMG_TIME, &info);
    }
    mAnimator.getAnimationGroupById(1).playAnimationAtFrame(1, 0.0f);
}

#pragma legacy_struct_alignment on // copies the Mii byte by byte
void RankingDetailItem::show(const FriendRankingEntry& entry) {
    switch (entry.mKind) {
    case FriendRankingEntry::KIND_LICENSE:
        mMiis->loadMii(mMiiIndex, reinterpret_cast<const RFLCreateID*>(
                                      &SaveDataManager::spInstance->getLicense((u8)entry.mId)->miiId()));
        break;
    case FriendRankingEntry::KIND_FRIEND: {
        RawMii mii = getSection()->mFriendList->getFriend(entry.mId)->mData.mMii;
        mMiis->loadMii(mMiiIndex, reinterpret_cast<const RFLStoreData*>(&mii));
        break;
    }
    }
    {
        Text::Info info;
        info.mMiis[0] = mMiis->getMii(mMiiIndex);
        setTextBoxMessage("player_name", BMG_MII_NAME, &info);
    }
    nw4r::lyt::Pane* controllerPane = getPaneByName("controller");
    setVisible(controllerPane, entry.mControllerId == 0);

    char flag[8];
    snprintf(flag, 7, "%03d", entry.mLocation >> 24);
    if (picturePaneExists(flag)) {
        setPicturePane("national_flag", flag);
        getPaneByName("national_flag")->SetVisible(true);
    } else {
        getPaneByName("national_flag")->SetVisible(false);
    }

    {
        Text::Info info;
        info.mIntToPass[0] = (u8)entry.mTime.asTime().getClampedMinutes();
        info.mIntToPass[1] = entry.mTime.asTime().getClampedSeconds();
        info.mIntToPass[2] = entry.mTime.asTime().getClampedMilliseconds();
        setTextBoxMessage("time", BMG_TIME, &info);
    }
    if (entry.mIsCurrent) {
        mAnimator.getAnimationGroupById(1).playAnimationAtFrame(0, 0.0f);
    } else {
        mAnimator.getAnimationGroupById(1).playAnimationAtFrame(1, 0.0f);
    }
}
#pragma legacy_struct_alignment off

RankingDetail::RankingDetail()
    : mOnBackButtonClick(this, &RankingDetail::onBackButtonClick), mOnBackPress(this, &RankingDetail::onBackPress) {}

RankingDetail::~RankingDetail() {}

void RankingDetail::onInit() {
    mManipulatorManager.init(1, false);
    setManipulatorManager(&mManipulatorManager);
    mManipulatorManager.setDistanceFunc(2);
    initControlGroup(CONTROL_COUNT);
    addControl(CONTROL_BACK, &mBackButton, 0);
    addControl(CONTROL_TITLE, &mTitle, 0);
    addControl(CONTROL_MESSAGE_WINDOW, &mMessageWindow, 0);
    mBackButton.load("button", "Back", "ButtonBackPopup", 1, false, true);
    mBackButton.setOnClickHandler(mOnBackButtonClick, false);
    {
        ControlLoader loader(&mTitle);
        loader.load("ranking", "RankingDetailTitle", "Title", nullptr);
    }
    mMiis.init(ITEM_COUNT, 1 << 2, nullptr);
    for (s32 i = 0; i < ITEM_COUNT; i++) {
        addControl(CONTROL_ITEMS + i, &mItems[i], 0);
        mItems[i].load(i + 1, &mMiis, i);
    }
    mMessageWindow.load("message_window", "RankingMessageWindow", "MessageWindow");
    mMessageWindow.setMessage(BMG_NO_RANKING);
    mBackButton.setOnClickHandler(mOnBackButtonClick, false);
    mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPress, false, false);
    mBackButton.selectInitial(0);
}

void RankingDetail::onActivate() {
    mBackButton.selectInitial(0);
    playSound(0x50, -1);
}

void RankingDetail::beforeControlUpdate() {}

void RankingDetail::showCourseRanking(s32 courseId, s32 area, const RankingList* list) {
    Text::Info info;
    info.mBmgToPass[0] = courseId + BMG_COURSE_NAMES;
    switch (area) {
    case AREA_CONTINENT:
        mTitle.setMessage(BMG_TITLE_CONTINENT, &info);
        break;
    case AREA_WORLD:
        mTitle.setMessage(BMG_TITLE_WORLD, &info);
        break;
    }
    _16b4 = 0;
    for (s32 i = 0; i < ITEM_COUNT; i++) {
        if (i < list->mCount) {
            mItems[i].show(list->mEntries[i]);
            mItems[i].mIsHidden = false;
            mItems[i].setSoundIds(0x37, 0x38);
        } else {
            mItems[i].mIsHidden = true;
            mItems[i].setSoundIds(0, 0);
        }
    }
    mMessageWindow.mIsHidden = list->mCount > 0;
}

void RankingDetail::showCourseFriends(s32 courseId) {
    Text::Info info;
    info.mBmgToPass[0] = courseId + BMG_COURSE_NAMES;
    mTitle.setMessage(BMG_TITLE_FRIENDS, &info);
    _16b4 = 0;

    s32 count = 0;
    FriendRankingEntry entries[::System::LICENSE_COUNT + FRIEND_COUNT];
    for (s32 i = 0; i < ::System::LICENSE_COUNT; i++) {
        if (SaveDataManager::spInstance->hasLicense(i)) {
            License* license = SaveDataManager::spInstance->getLicense((u8)i);
            if (license) {
                const License::LeaderboardEntry* best =
                    license->getCourseLeaderboardEntry(0, (::System::CourseId)courseId);
                if (best && best->mTime.mIsValid) {
                    entries[count].mKind = FriendRankingEntry::KIND_LICENSE;
                    entries[count].mId = i;
                    entries[count].mTime = reinterpret_cast<const TimeValue&>(best->mTime);
                    entries[count].mControllerId = reinterpret_cast<const FriendEntry*>(best)->mControllerId;
                    entries[count].mIsCurrent = i == SaveDataManager::spInstance->getCurrentLicenseId();
                    entries[count].mLocation = -1;
                    SaveManager_getLocation(SaveDataManager::spInstance, &entries[count].mLocation);
                    count++;
                }
            }
        }
    }
    for (s32 i = 0; i < FRIEND_COUNT; i++) {
        if (FriendList_isFriendStatusLessThan25(getSection()->mFriendList, i)) {
            FriendEntry best;
            getSection()->mFriendList->getFriend(i)->getCourseTime(reinterpret_cast<License::LeaderboardEntry*>(&best),
                                                                   (::System::CourseId)courseId);
            if (best.mTime.isValid()) {
                entries[count].mKind = FriendRankingEntry::KIND_FRIEND;
                entries[count].mId = i;
                entries[count].mTime = best.mTime;
                entries[count].mControllerId = best.mControllerId;
                entries[count].mIsCurrent = false;
                entries[count].mLocation = getSection()->mFriendList->getFriend(i)->mData.mCountry;
                count++;
            }
        }
    }
    qsort(entries, count, sizeof(FriendRankingEntry), compareFriends);

    for (s32 i = 0; i < ITEM_COUNT; i++) {
        if (i < count) {
            mItems[i].show(entries[i]);
            mItems[i].mIsHidden = false;
            mItems[i].setSoundIds(0x37, 0x38);
        } else {
            mItems[i].mIsHidden = true;
            mItems[i].setSoundIds(0, 0);
        }
    }
    mMessageWindow.mIsHidden = count > 0;
}

void RankingDetail::showCompetitionRanking(s32 competitionId, s32 area, const RankingList* list) {
    CompetitionWrapper competition;
    getCompetitionWrapper(::System::ptr_Nwc24Manager, &competition);
    Text::Info info;
    info.mBmgToPass[0] = BMG_COMPETITION_NAME;
    if (competitionId == competition.competitionId) {
        info.mStrings[0] = competition.titleText;
    } else {
        info.mStrings[0] = fn_1_15BFDC(::System::ptr_Nwc24Manager, competitionId);
    }
    switch (area) {
    case AREA_CONTINENT:
        mTitle.setMessage(BMG_TITLE_CONTINENT, &info);
        break;
    case AREA_WORLD:
        mTitle.setMessage(BMG_TITLE_WORLD, &info);
        break;
    }
    _16b4 = 0;
    for (s32 i = 0; i < ITEM_COUNT; i++) {
        if (i < list->mCount) {
            mItems[i].show(list->mEntries[i]);
            mItems[i].mIsHidden = false;
            mItems[i].setSoundIds(0x37, 0x38);
        } else {
            mItems[i].mIsHidden = true;
            mItems[i].setSoundIds(0, 0);
        }
    }
    mMessageWindow.mIsHidden = list->mCount > 0;
}

void RankingDetail::showCompetitionFriends(s32 competitionId) {
    CompetitionWrapper competition;
    getCompetitionWrapper(::System::ptr_Nwc24Manager, &competition);
    Text::Info info;
    info.mBmgToPass[0] = BMG_COMPETITION_NAME;
    if (competitionId == competition.competitionId) {
        info.mStrings[0] = competition.titleText;
    } else {
        info.mStrings[0] = fn_1_15BFDC(::System::ptr_Nwc24Manager, competitionId);
    }
    mTitle.setMessage(BMG_TITLE_FRIENDS, &info);
    _16b4 = 0;

    s32 count = 0;
    FriendRankingEntry entries[::System::LICENSE_COUNT + FRIEND_COUNT];
    for (s32 i = 0; i < ::System::LICENSE_COUNT; i++) {
        if (SaveDataManager::spInstance->hasLicense(i)) {
            License* license = SaveDataManager::spInstance->getLicense((u8)i);
            if (license) {
                for (u8 j = 0; j < COMPETITION_COUNT; j++) {
                    const License::Unk9188& best = license->getUnk9188(j);
                    if (best.mTime.mIsValid && (s32)best.m_0c == competitionId) {
                        if (best.mTime.mIsValid) {
                            entries[count].mKind = FriendRankingEntry::KIND_LICENSE;
                            entries[count].mId = i;
                            entries[count].mTime = reinterpret_cast<const TimeValue&>(best.mTime);
                            entries[count].mControllerId = best.m_10;
                            entries[count].mIsCurrent = i == SaveDataManager::spInstance->getCurrentLicenseId();
                            entries[count].mLocation = -1;
                            SaveManager_getLocation(SaveDataManager::spInstance, &entries[count].mLocation);
                            count++;
                            break;
                        }
                    }
                }
            }
        }
    }
    for (s32 i = 0; i < FRIEND_COUNT; i++) {
        if (FriendList_isFriendStatusLessThan25(getSection()->mFriendList, i)) {
            const ::System::Friend* friend_ = getSection()->mFriendList->getFriend(i);
            for (u8 j = 0; j < COMPETITION_COUNT; j++) {
                RankingTime time;
                s32 id = friend_->mData.mCompetitions[j].mId;
                if (id >= 0 && competitionId == id) {
                    if (readCompetitionTime(friend_->mData.mCompetitions[j], &time)) {
                        entries[count].mKind = FriendRankingEntry::KIND_FRIEND;
                        entries[count].mId = i;
                        entries[count].mTime = time;
                        entries[count].mControllerId = getCompetitionController(friend_->mData, j);
                        entries[count].mIsCurrent = false;
                        entries[count].mLocation = getSection()->mFriendList->getFriend(i)->mData.mCountry;
                        count++;
                        break;
                    }
                }
            }
        }
    }
    qsort(entries, count, sizeof(FriendRankingEntry), compareFriends);

    for (s32 i = 0; i < ITEM_COUNT; i++) {
        if (i < count) {
            mItems[i].show(entries[i]);
            mItems[i].mIsHidden = false;
            mItems[i].setSoundIds(0x37, 0x38);
        } else {
            mItems[i].mIsHidden = true;
            mItems[i].setSoundIds(0, 0);
        }
    }
    mMessageWindow.mIsHidden = count > 0;
}

// The best time comes first. With the same time the chosen license comes last.
int RankingDetail::compareFriends(const void* left, const void* right) {
    const FriendRankingEntry* a = static_cast<const FriendRankingEntry*>(left);
    const FriendRankingEntry* b = static_cast<const FriendRankingEntry*>(right);
    if (b->mTime < a->mTime) {
        return 1;
    }
    if (a->mTime < b->mTime) {
        return -1;
    }
    if (a->mIsCurrent == true && !b->mIsCurrent) {
        return 1;
    }
    if (!a->mIsCurrent && b->mIsCurrent == true) {
        return -1;
    }
    if (a->mKind > b->mKind) {
        return 1;
    }
    if (a->mKind < b->mKind) {
        return -1;
    }
    return a->mId - b->mId;
}

void RankingDetail::onBackButtonClick(PushButton& button, u32 playerId) {
    endStateAnimated(ANIM_BACK, button.getAnimationFrameSize());
}

void RankingDetail::onBackPress(u32 playerId) {
    endStateAnimated(ANIM_BACK, 0.0f);
}

RankingTopTenDownload::RankingTopTenDownload() {}

RankingTopTenDownload::~RankingTopTenDownload() {}

void RankingTopTenDownload::onInit() {
    switch (getSection()->mSectionId) {
    case 0x7d:
    case 0xa1:
        mKind = KIND_COURSE;
        break;
    case 0x7e:
    case 0xa2:
        mKind = KIND_COMPETITION;
        break;
    }
    mManipulatorManager.init(0, false);
    setManipulatorManager(&mManipulatorManager);
    initControlGroup(0);
    setTransitionSound(0, 0);
}

void RankingTopTenDownload::onActivate() {
    switch (mArea) {
    case AREA_CONTINENT:
    case AREA_WORLD:
        if (Net::NetManager::getInstance()->isConnectionStateIdleOrInMM()) {
            startDownload();
        } else {
            Approve* question = findPage<Approve>(PAGE_APPROVE);
            question->reset();
            question->setMessageWindowMessage(BMG_CONNECT_QUESTION);
            question->setApproveButtonMessage(BMG_CONNECT);
            question->mOnApproveHandler = nullptr;
            addPageLayer(PAGE_APPROVE, 0);
            mState = STATE_ASKING;
        }
        break;
    case AREA_FRIENDS:
        showList();
        break;
    }
}

void RankingTopTenDownload::afterControlUpdate() {
    if (mCurrentState == UI::STATE_ACTIVE && mState == STATE_DOWNLOADING &&
        ::System::ptr_Nwc24Manager->getJobState() != ::System::Nwc24Manager::JOB_STATE_RUNNING) {
        findPage<AutoEnding>(PAGE_AUTO_ENDING2)->requestEnd();
        switch (::System::ptr_Nwc24Manager->getJobResult()) {
        case ::System::Nwc24Manager::JOB_RESULT_SUCCESS:
            switch (mKind) {
            case KIND_COURSE:
                saveCourseRecord();
                break;
            case KIND_COMPETITION:
                saveCompetitionRecord();
                break;
            }
            mState = STATE_DOWNLOADED;
            break;
        case ::System::Nwc24Manager::JOB_RESULT_NOT_FOUND:
        case 4:
            mState = STATE_FAILED;
            break;
        case 5:
            mState = STATE_FAILED;
            break;
        }
    }
}

void RankingTopTenDownload::onResume() {
    switch (mState) {
    case STATE_ASKING:
        switch (findPage<Approve>(PAGE_APPROVE)->mResult) {
        case Approve::RESULT_APPROVED:
            mState = STATE_CONNECTING;
            addPageLayer(PAGE_WFC_CONNECT, 0);
            break;
        case Approve::RESULT_DECLINED:
            endStateAnimated(ANIM_BACK, 0.0f);
            break;
        }
        break;
    case STATE_CONNECTING: {
        WFCConnect* connection = findPage<WFCConnect>(PAGE_WFC_CONNECT);
        if (connection->mIsConnected) {
            startDownload();
        } else {
            endStateAnimated(connection->mAnimDirection, 0.0f);
        }
        break;
    }
    case STATE_DOWNLOADED:
        showList();
        break;
    case STATE_FAILED:
        showError();
        break;
    case STATE_SHOWING_LIST:
    case STATE_SHOWING_ERROR:
        endStateAnimated(ANIM_BACK, 0.0f);
        break;
    }
}

PageId RankingTopTenDownload::getNextPage() const {
    switch (mKind) {
    case KIND_COURSE:
        return PAGE_COURSE_RANKING_GRAPH;
    case KIND_COMPETITION:
        return PAGE_COMPETITION_GHOST_SCATTER_PLOT;
    }
    return PAGE_NONE;
}

void RankingTopTenDownload::setRanking(s32 id, s32 area) {
    mArea = area;
    mId = id;
}

void RankingTopTenDownload::startDownload() {
    mState = STATE_DOWNLOADING;
    s32 region;
    switch (mArea) {
    case AREA_WORLD:
        region = REGION_WORLD;
        break;
    case AREA_CONTINENT:
        region = REGION_OWN;
        break;
    }
    bool isStarted;
    switch (mKind) {
    case KIND_COURSE:
        isStarted = fn_1_1636E8(::System::ptr_Nwc24Manager, mId, region, &mList);
        break;
    case KIND_COMPETITION:
        isStarted = fn_1_163838(::System::ptr_Nwc24Manager, mId, region, &mList);
        break;
    }
    if (!isStarted) {
        showError();
    } else {
        AutoEnding* message = castPage<AutoEnding>(getSection()->mPages[PAGE_AUTO_ENDING2]);
        message->resetText();
        message->setMessageWindowText(BMG_DOWNLOADING);
        addPageLayer(PAGE_AUTO_ENDING2, 0);
        mState = STATE_DOWNLOADING;
    }
}

#pragma legacy_struct_alignment on // copies the Mii byte by byte
void RankingTopTenDownload::saveCourseRecord() {
    if (mList.mCount < 1) {
        return;
    }
    const RankingListEntry& entry = mList.getEntry(0);
    s32 region;
    switch (mArea) {
    case AREA_WORLD:
        region = REGION_WORLD;
        break;
    case AREA_CONTINENT:
        region = REGION_OWN;
        break;
    }
    ::System::CourseId courseId = (::System::CourseId)mId;
    SaveDataManager::spInstance->getGlobalSave().setRecord(
        courseId, region, reinterpret_cast<const ::System::Time&>(entry.mTime), entry.mMii);
    if (mArea == AREA_CONTINENT) {
        // This player may be the best of the world too.
        RankingTime time;
        bool hasRecord = SaveDataManager::spInstance->getGlobalSave().getRecord(courseId, REGION_WORLD, &time.asTime());
        hasRecord &= SaveDataManager::spInstance->getGlobalSave().hasRecord(courseId, REGION_WORLD);
        if (!hasRecord || entry.mTime < time) {
            SaveDataManager::spInstance->getGlobalSave().setRecord(
                courseId, REGION_WORLD, reinterpret_cast<const ::System::Time&>(entry.mTime), entry.mMii);
        }
    }
    SectionMgr::sInstance->mRksysRequester->notifyNewLicenseContent();
}

void RankingTopTenDownload::saveCompetitionRecord() {
    if (mList.mCount < 1) {
        return;
    }
    // Only the record of the last competition is kept.
    CompetitionWrapper competition;
    getCompetitionWrapper(::System::ptr_Nwc24Manager, &competition);
    if (competition.competitionId != mId) {
        return;
    }
    const RankingListEntry& entry = mList.getEntry(0);
    s32 region;
    switch (mArea) {
    case AREA_WORLD:
        region = REGION_WORLD;
        break;
    case AREA_CONTINENT:
        region = REGION_OWN;
        break;
    }
    SaveDataManager::spInstance->getGlobalSave().setCompetitionRecord(
        region, competition.competitionId, reinterpret_cast<const ::System::Time&>(entry.mTime), entry.mMii);
    if (mArea == AREA_CONTINENT) {
        ::System::RecordTime time;
        s32 savedId;
        ::System::GlobalSave& save = SaveDataManager::spInstance->getGlobalSave();
        bool hasRecord = save.getCompetitionRecordId(REGION_WORLD, &savedId);
        hasRecord &= savedId == competition.competitionId;
        hasRecord &= save.getCompetitionRecord(REGION_WORLD, &time);
        hasRecord &= save.hasCompetitionRecord(REGION_WORLD);
        if (!hasRecord || entry.mTime < time) {
            save.setCompetitionRecord(REGION_WORLD, competition.competitionId,
                                      reinterpret_cast<const ::System::Time&>(entry.mTime), entry.mMii);
        }
    }
    SectionMgr::sInstance->mRksysRequester->notifyNewLicenseContent();
}
#pragma legacy_struct_alignment off

void RankingTopTenDownload::showError() {
    Page* page = getSection()->mPages[PAGE_MESSAGEBOX];
    MessageBox* message = castPage<MessageBox>(page);
    message->reset();
    Text::Info info;
    info.mIntToPass[0] = ::System::ptr_Nwc24Manager->getErrorCode();
    message->setMessageWindowText(BMG_DOWNLOAD_FAILED, &info);
    addPageLayer(PAGE_MESSAGEBOX, 0);
    mState = STATE_SHOWING_ERROR;
}

void RankingTopTenDownload::showList() {
    RankingDetail* page = findPage<RankingDetail>(PAGE_AF);
    switch (mKind) {
    case KIND_COURSE:
        switch (mArea) {
        case AREA_CONTINENT:
        case AREA_WORLD:
            page->showCourseRanking(mId, mArea, &mList);
            break;
        case AREA_FRIENDS:
            page->showCourseFriends(mId);
            break;
        }
        break;
    case KIND_COMPETITION:
        switch (mArea) {
        case AREA_CONTINENT:
        case AREA_WORLD:
            page->showCompetitionRanking(mId, mArea, &mList);
            break;
        case AREA_FRIENDS:
            page->showCompetitionFriends(mId);
            break;
        }
        break;
    }
    addPageLayer(PAGE_AF, 0);
    mState = STATE_SHOWING_LIST;
}

} // namespace Pages
} // namespace UI
