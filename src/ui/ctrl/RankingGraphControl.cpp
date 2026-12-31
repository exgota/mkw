// The graph of a ranking page: it fills the axis with the Miis of the licenses, of friends, of the records and of the
// crowd, and shows and hides them when the player chooses another course or area. One class is for the courses, one for
// the competitions.
// Class layouts adapted from Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#pragma legacy_struct_alignment off

#include <system/GameScene.hpp>
#include <system/Nwc24Manager.hpp>
#include <system/ResourceManager.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/FriendList.hpp>
#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/RankingGraphControl.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/page/Other/GhostManager.hpp>
#include <ui/page/Other/GhostRankings.hpp>
#include <ui/section/Section.hpp>
#include <ui/section/SectionMgr.hpp>

using System::License;
using System::Nwc24Manager;
using System::RawMii;
using System::SaveDataManager;

inline const License::Unk9188& License::getUnk9188(u16 idx) const {
    return m_9188[idx];
}

struct RankingTime : public System::RecordTime {
    ~RankingTime();
    void operator=(const TimeValue& other) { TimeValue::operator=(other); }
};

// The same for one course and one area, as the disc has it for players who are not connected to the internet.
struct DummyDistribution {
    struct Time {
        u16 mMinutes;
        u16 mSeconds;
        u16 mMilliseconds;
    };

    s32 mPlayerCount;      // 0x00
    Time mAverage;         // 0x04
    Time mBest;            // 0x0a
    u8 mBestMii[0x4c];     // 0x10
    u8 mDistribution[100]; // 0x5c
}; // 0xc0

struct DummyDistributionMap {
    DummyDistribution mEntries[32 * 2]; // one for each region of a course
};

// The time that a friend sent.
struct FriendEntry {
    FriendEntry() { mTime.mIsValid = false; }

    RawMii mMii;       // 0x00
    TimeValue mTime;   // 0x4c
    u32 mCharacterId;
    u32 mVehicleId;
    u32 mControllerId;
};

extern "C" {
bool FriendList_isFriendStatusLessThan25(UI::FriendList* list, u32 friendIdx); // is it a friend whose data has arrived
s32 isFastStaffGhostUnlocked(s32 courseId);
void fn_1_1096A4(UI::RankingItemSelector* self, s32 type, UI::RankingItem** items, s32 itemCount);
void fn_1_1096B4(UI::RankingItemSelector* self, u32 time);
void fn_1_10989C(UI::RankingItemSelector* self, UI::RankingItem* item);
void fn_1_1098BC(UI::RankingItemSelector* self);
void fn_1_109908(UI::RankingItemSelector* self);
void fn_1_109BA8(UI::RankingItemSelector* self);
void fn_1_109BC4(UI::RankingItemSelector* self);
void fn_1_109E88(UI::RankingItemSelector* self, UI::RankingRuler* ruler, s32 index);
void fn_1_10A1F0(UI::RankingItemSelector* self);
void fn_1_10A23C(UI::RankingItemSelector* self, int type);
void fn_1_10A29C(UI::RankingItemSelector* self, const RankingRecord* record, bool isWorldwide);
void fn_1_10A4C4(UI::RankingItemSelector* self, UI::RankingItemStranger* strangers);
void fn_1_10A7EC(UI::RankingItemSelector* self);
void fn_1_10A838(UI::RankingItemSelector* self, int type);
void fn_1_10A898(UI::RankingItemSelector* self);
}

namespace UI {

// Decides where the Miis stand on the axis.
struct RankingItemSelector {
    void init(s32 type, RankingItem** items, s32 itemCount) { fn_1_1096A4(this, type, items, itemCount); }
    void reset(u32 time) { fn_1_1096B4(this, time); }
    void add(RankingItem* item) { fn_1_10989C(this, item); }
    void countItemsWithoutTime() { fn_1_1098BC(this); }
    void placeItems() { fn_1_109908(this); }
    void sort() { fn_1_109BA8(this); }
    void startItems() { fn_1_109BC4(this); }
    void updateRuler(RankingRuler* ruler, s32 index) { fn_1_109E88(this, ruler, index); }

    u8 _00[0xc0];
};

struct RankingItemSelectorTA : public RankingItemSelector {
    void construct() { fn_1_10A1F0(this); }
    void destroy() { fn_1_10A23C(this, -1); }
    void setRanking(const RankingRecord* record, bool isWorldwide) { fn_1_10A29C(this, record, isWorldwide); }
    void addCrowd(RankingItemStranger* strangers) { fn_1_10A4C4(this, strangers); }

    u8 _c0[0x128 - 0xc0];
};

struct RankingItemSelectorFriends : public RankingItemSelector {
    void construct() { fn_1_10A7EC(this); }
    void destroy() { fn_1_10A838(this, -1); }
    void useTimesOfItems() { fn_1_10A898(this); }
};

static inline u32 toMilliseconds(const System::Time& time) {
    return (time.mMinutes * 60 + time.mSeconds) * 1000 + time.mMilliseconds;
}

static inline void* getMenuFile(const char* path) {
    return System::ResourceManager::getInstance()->getFile(2, path, nullptr);
}

static inline BOOL readCompetitionTime(const System::RawFriend::Competition& competition, TimeValue* time) {
    if ((s32)competition.mId >= 0) {
        time->set(competition.mMinutes, competition.mSeconds, competition.mMilliseconds);
        return TRUE;
    }
    return FALSE;
}

inline void RankingGraphControlTimeAttack::displayCurrentLicense(RankingItemSelector* selector,
                                                                 const RankingRecord& record, s32 courseId) {
    s32 licenseId = SaveDataManager::spInstance->getCurrentLicenseId();
    License* license = licenseId >= 0 ? SaveDataManager::spInstance->getLicense((u8)licenseId) : nullptr;
    const License::LeaderboardEntry* entry = license->getCourseLeaderboardEntry(0, (System::CourseId)courseId);
    if (entry && entry->mTime.mIsValid) {
        s32 time = toMilliseconds(entry->mTime);
        mLicenses[licenseId].setTime(time);
        selector->add(&mLicenses[licenseId]);
        if (mArea == AREA_WORLD) {
            // The coach is a ghost that is somewhat faster than the player.
            u32 limit = (record.mBest.toMilliseconds() * 4 + record.mAverage.toMilliseconds()) / 5;
            if (time > limit) {
                mCoach.setTime((u32)((f32)(u32)time - 5.0f * record.mSpread));
                selector->add(&mCoach);
            }
        }
    } else {
        mLicenses[licenseId].resetTime();
        selector->add(&mLicenses[licenseId]);
    }
}

NW4R_UT_RTTI_DEF_DERIVED(RankingGraphControl, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(RankingGraphControlTimeAttack, RankingGraphControl);
NW4R_UT_RTTI_DEF_DERIVED(RankingGraphControlEvent, RankingGraphControl);

const char* RankingGraphControl::getTypeName() const {
    return "RankingGraphControl";
}

RankingGraphControl::RankingGraphControl() : mItems(nullptr), mItemCount(0) {}

RankingGraphControl::~RankingGraphControl() {
    delete[] mItems;
}

void RankingGraphControl::loadLayout() {
    {
        ControlLoader loader(this);
        loader.load("ranking", "RankingBase", "RankingBase", nullptr);
    }
    reset();
}

void RankingGraphControl::reset() {
    mState = STATE_START;
    mCourseId = -1;
    mArea = AREA_NONE;
    disableItems();
}

void RankingGraphControl::updateItems() {
    switch (mState) {
    case STATE_START:
        if (getPage()->mCurrentState == STATE_ACTIVE) {
            mCourseId = getRankingPage()->mCourseId;
            mArea = getRankingPage()->mArea;
            mNextItem = 0;
            displayItems();
            mState = STATE_LOADING;
            mStartTime = getPage()->mDuration;
        }
        break;
    case STATE_LOADING:
        if (mCourseId != getRankingPage()->mCourseId || mArea != getRankingPage()->getArea()) {
            hideItems();
            mState = STATE_FADING;
        } else if (!isAnyItemWalking()) {
            makeItemsAccessible();
            mState = STATE_READY;
        } else {
            if (!isAnyItemWaiting()) {
                if (getPage()->mDuration - mStartTime > MAX_LOADING_TIME) {
                    makeItemsAccessible();
                    mState = STATE_READY;
                    break;
                }
            }
            while (mNextItem < mItemCount) {
                if (mItems[mNextItem]) {
                    if (!mItems[mNextItem]->isReady()) {
                        break;
                    }
                    mItems[mNextItem]->appear();
                    mNextItem++;
                } else {
                    mNextItem++;
                }
            }
        }
        break;
    case STATE_READY:
        if (mCourseId != getRankingPage()->mCourseId || mArea != getRankingPage()->getArea()) {
            hideItems();
            mState = STATE_FADING;
        }
        break;
    case STATE_FADING:
        if (!isAnyItemFading()) {
            mState = STATE_START;
            mNextItem = 0;
        }
        break;
    }

    for (s32 i = 0; i < mItemCount - 1; i++) {
        if (mItems[i]) {
            for (s32 j = i + 1; j < mItemCount; j++) {
                if (mItems[j]) {
                    mItems[i]->pushApart(*mItems[j]);
                }
            }
        }
    }
    for (s32 i = 0; i < mItemCount; i++) {
        if (mItems[i]) {
            for (s32 j = 0; j < mItemCount; j++) {
                if (i != j && mItems[j]) {
                    mItems[i]->steerAway(*mItems[j]);
                }
            }
        }
    }
}

Pages::RankingGraph* RankingGraphControl::getRankingPage() {
    return dynamicCast<Pages::RankingGraph>(getPage());
}

void RankingGraphControl::hideItems() {
    for (s32 i = 0; i < mItemCount; i++) {
        if (mItems[i]) {
            mItems[i]->disappear();
        }
    }
}

void RankingGraphControl::makeItemsAccessible() {
    for (s32 i = 0; i < mItemCount; i++) {
        if (mItems[i]) {
            mItems[i]->makeAccessible();
        }
    }
}

BOOL RankingGraphControl::isAnyItemWaiting() {
    for (s32 i = 0; i < mItemCount; i++) {
        RankingItem* item = mItems[i];
        if (item && item->mState == RankingItem::STATE_WAITING) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL RankingGraphControl::isAnyItemWalking() {
    for (s32 i = 0; i < mItemCount; i++) {
        RankingItem* item = mItems[i];
        if (item && !(item->mState != RankingItem::STATE_WAITING && item->mState != RankingItem::STATE_WALKING)) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL RankingGraphControl::isAnyItemFading() {
    for (s32 i = 0; i < mItemCount; i++) {
        RankingItem* item = mItems[i];
        if (item && item->mState == RankingItem::STATE_FADING) {
            return TRUE;
        }
    }
    return FALSE;
}

const char* RankingGraphControlTimeAttack::getTypeName() const {
    return "RankingGraphControlTimeAttack";
}

RankingGraphControlTimeAttack::RankingGraphControlTimeAttack() {}

RankingGraphControlTimeAttack::~RankingGraphControlTimeAttack() {}

void RankingGraphControlTimeAttack::load() {
    loadLayout();
    mMiis.init(MII_COUNT, 1 << 6, getGameScene()->getStructHeap(0));
    initControlGroup(CONTROL_COUNT);

    s32 control = 0;
    s32 mii = 0;
    for (s32 i = STRANGER_COUNT - 1; i >= 0; i--) {
        addControl(control, &mStrangers[i]);
        mStrangers[i].load(RankingItem::KIND_STRANGER, i, mii);
        control++;
        mii++;
    }

    addControl(control, &mTimeAxis);
    {
        ControlLoader loader(&mTimeAxis);
        loader.load("ranking", "RankingTimeAxis", "TimeAxis", nullptr);
        control++;
    }
    for (s32 i = 0; i < RULER_COUNT; i++) {
        addControl(control, &mRulers[i]);
        mRulers[i].load();
        control++;
    }

    addControl(control, &mStaff);
    mStaff.load(RankingItem::KIND_STAFF, 0, mii, true);
    control++;
    mii++;
    addControl(control, &mTop10);
    mTop10.load(RankingItem::KIND_TOP10, 0, -1, true);
    control++;
    addControl(control, &mCoach);
    mCoach.load(RankingItem::KIND_COACH, 0, -1, true);
    control++;
    addControl(control, &mChannelGhost);
    mChannelGhost.load(RankingItem::KIND_CHANNEL_GHOST, 0, mii, true);
    control++;
    mii++;
    addControl(control, &mRecord);
    mRecord.load(RankingItem::KIND_RECORD, 0, mii, true);
    control++;
    mii++;
    for (s32 i = FRIEND_COUNT - 1; i >= 0; i--) {
        addControl(control, &mFriends[i]);
        mFriends[i].load(RankingItem::KIND_FRIEND, i, mii, true);
        control++;
        mii++;
    }
    // The chosen license comes last, so that it is in front of the others.
    s32 licenseId = SaveDataManager::spInstance->getCurrentLicenseId();
    for (s32 i = System::LICENSE_COUNT - 1; i >= 0; i--) {
        if (i != licenseId) {
            addControl(control, &mLicenses[i]);
            mLicenses[i].load(RankingItem::KIND_OTHER_LICENSE, i, mii, true);
            control++;
            mii++;
        }
    }
    addControl(control, &mLicenses[licenseId]);
    mLicenses[licenseId].load(RankingItem::KIND_LICENSE, 0, mii, true);
    control++;
    mii++;

    addControl(control, &mLicenseWindow);
    mLicenseWindow.load(RankingWindow::TYPE_MYSELF_RANK_PUSH);
    control++;
    addControl(control, &mPlayerWindow);
    mPlayerWindow.load(RankingWindow::TYPE_NORMAL_RANK_PUSH);
    control++;
    addControl(control, &mTimeWindow);
    mTimeWindow.load(RankingWindow::TYPE_NORMAL_TIME_PUSH);
    control++;
    addControl(control, &mCoachWindow);
    mCoachWindow.load(RankingWindow::TYPE_NORMAL_PUSH);
    control++;

    mItemCount = ITEM_COUNT;
    mItems = new RankingItem*[ITEM_COUNT];
    mDummyDistributions = static_cast<DummyDistributionMap*>(getMenuFile("parameter/DummyDistributionMap.bin"));
}

void RankingGraphControlTimeAttack::initSelf() {
    reset();
}

void RankingGraphControlTimeAttack::onUpdate() {
    updateItems();
}

RankingWindow* RankingGraphControlTimeAttack::getWindow(s32 kind) {
    switch (kind) {
    case RankingItem::KIND_LICENSE:
        return &mLicenseWindow;
    case RankingItem::KIND_OTHER_LICENSE:
    case RankingItem::KIND_FRIEND:
    case RankingItem::KIND_RECORD:
        return &mPlayerWindow;
    case RankingItem::KIND_TOP10:
    case RankingItem::KIND_STAFF:
    case RankingItem::KIND_CHANNEL_GHOST:
        return &mTimeWindow;
    case RankingItem::KIND_COACH:
        return &mCoachWindow;
    }
    return nullptr;
}

void RankingGraphControlTimeAttack::readDummyDistribution(s32 courseId, s32 region, RankingRecord* record) {
    const DummyDistribution* distribution = &mDummyDistributions->mEntries[courseId * 2 + region];
    record->mPlayerCount = distribution->mPlayerCount;
    record->mAverage.set(distribution->mAverage.mMinutes, distribution->mAverage.mSeconds,
                         distribution->mAverage.mMilliseconds);
    record->mBest.set(distribution->mBest.mMinutes, distribution->mBest.mSeconds, distribution->mBest.mMilliseconds);
    record->mSpread =
        0.5f * (((f32)record->mAverage.toMilliseconds() - (f32)record->mBest.toMilliseconds()) / 100.0f);
    memcpy(&record->mBestMii, distribution->mBestMii, sizeof(record->mBestMii));
    record->mControllerId = -1;
    record->mCharacterId = -1;
    record->mVehicleId = -1;
    record->mLocation = 0;
    memcpy(record->mDistribution, distribution->mDistribution, sizeof(record->mDistribution));
}

void RankingGraphControlTimeAttack::displayItems() {
    mMiis.resetCreationParams();
    switch (mArea) {
    case AREA_CONTINENT:
    case AREA_WORLD:
        displayRanking();
        break;
    case AREA_FRIENDS:
        displayFriends();
        break;
    }
}

void RankingGraphControlTimeAttack::disableItems() {
    for (s32 i = 0; i < System::LICENSE_COUNT; i++) {
        mLicenses[i].disable();
    }
    for (s32 i = 0; i < FRIEND_COUNT; i++) {
        mFriends[i].disable();
    }
    mRecord.disable();
    mChannelGhost.disable();
    mCoach.disable();
    mTop10.disable();
    mStaff.disable();
    for (s32 i = 0; i < STRANGER_COUNT; i++) {
        mStrangers[i].disable();
    }
}

#pragma legacy_struct_alignment on // copies the Mii byte by byte
void RankingGraphControlTimeAttack::displayRanking() {
    s32 courseId = mCourseId;
    s32 region;
    switch (mArea) {
    case AREA_WORLD:
        region = REGION_WORLD;
        break;
    case AREA_CONTINENT:
        region = REGION_OWN;
        break;
    }
    RankingRecord record;
    if (!fn_1_15B23C(System::ptr_Nwc24Manager, courseId, region, &record)) {
        readDummyDistribution(courseId, region, &record);
    }

    RankingItemSelectorTA selector;
    selector.construct();
    selector.init(0, mItems, mItemCount);
    selector.reset(record.mAverage.toMilliseconds());

    displayCurrentLicense(&selector, record, courseId);

    for (u8 i = 0; i < System::LICENSE_COUNT; i++) {
        if (i != SaveDataManager::spInstance->getCurrentLicenseId()) {
            if (SaveDataManager::spInstance->hasLicense(i)) {
                License* license = SaveDataManager::spInstance->getLicense(i);
                if (license && mMiis.hasMii(mLicenses[i].mMiiIndex)) {
                    const License::LeaderboardEntry* entry =
                        license->getCourseLeaderboardEntry(0, (System::CourseId)courseId);
                    if (entry && entry->mTime.mIsValid) {
                        mLicenses[i].setTime(toMilliseconds(entry->mTime));
                        selector.add(&mLicenses[i]);
                    }
                }
            }
        }
    }

    {
        s32 region;
        switch (mArea) {
        case AREA_WORLD:
            region = REGION_WORLD;
            break;
        case AREA_CONTINENT:
            region = REGION_OWN;
            break;
        }
        RankingTime time;
        bool hasRecord = SaveDataManager::spInstance->getGlobalSave().getRecord((System::CourseId)courseId, region,
                                                                                &time.asTime());
        hasRecord &= SaveDataManager::spInstance->getGlobalSave().hasRecord((System::CourseId)courseId, region);
        if (!hasRecord || record.mBest < time) {
            SaveDataManager::spInstance->getGlobalSave().setRecord((System::CourseId)courseId, region,
                                                                   record.mBest.asTime(), record.mBestMii);
            SectionMgr::sInstance->mRksysRequester->notifyNewLicenseContent();
            time = record.mBest;
        }
        mRecord.setTime(time.toMilliseconds());
        selector.add(&mRecord);
    }

    for (u8 i = 0; i < FRIEND_COUNT; i++) {
        if (FriendList_isFriendStatusLessThan25(SectionMgr::sInstance->mCurSection->mFriendList, i)) {
            FriendEntry entry;
            SectionMgr::sInstance->mCurSection->mFriendList->getFriend(i)->getCourseTime(
                reinterpret_cast<License::LeaderboardEntry*>(&entry), (System::CourseId)courseId);
            if (entry.mTime.mIsValid) {
                mFriends[i].setTime(entry.mTime.toMilliseconds());
                selector.add(&mFriends[i]);
            }
        }
    }

    const ChannelGhostList* ghosts = ServerMgr_getSpecialGhostInfo(System::ptr_Nwc24Manager);
    if (ghosts) {
        const ChannelGhost* ghost = nullptr;
        for (s32 i = 0; i < ghosts->mCount; i++) {
            if (courseId == ghosts->mGhosts[i].mCourseId) {
                ghost = &ghosts->mGhosts[i];
                break;
            }
        }
        if (ghost) {
            mChannelGhost.setTime(ghost->mTime.toMilliseconds());
            selector.add(&mChannelGhost);
        }
    }

    mTop10.setTime(record.mBest.toMilliseconds() + (u32)(5.0f * record.mSpread));
    selector.add(&mTop10);

    if (mArea == AREA_WORLD) {
        Page* page = SectionMgr::sInstance->mCurSection->mPages[PAGE_GHOST_MANAGER];
        Pages::GhostManager* ghostManager = dynamicCast<Pages::GhostManager>(page);
        const GhostData* ghost;
        if (isFastStaffGhostUnlocked(courseId) == 2) {
            ghost = ghostManager->getGhostData(GHOST_EXPERT_STAFF, 0, (CourseId)courseId);
        } else {
            ghost = ghostManager->getGhostData(GHOST_EASY_STAFF, 0, (CourseId)courseId);
        }
        mStaff.setTime(toMilliseconds(ghost->mRaceTime));
        selector.add(&mStaff);
    }

    selector.countItemsWithoutTime();
    selector.setRanking(&record, mArea == AREA_WORLD);
    selector.placeItems();
    selector.addCrowd(mStrangers);
    selector.sort();
    for (s32 i = 0; i < RULER_COUNT; i++) {
        selector.updateRuler(&mRulers[i], i);
    }
    selector.startItems();
    selector.destroy();
}
#pragma legacy_struct_alignment off

} // namespace UI

RankingTime::~RankingTime() {
    u8 i;
}

namespace UI {

void RankingGraphControlTimeAttack::displayFriends() {
    s32 courseId = mCourseId;
    RankingRecord record;
    if (!fn_1_15B23C(System::ptr_Nwc24Manager, courseId, REGION_WORLD, &record)) {
        readDummyDistribution(courseId, REGION_WORLD, &record);
    }

    RankingItemSelectorFriends selector;
    selector.construct();
    selector.init(0, mItems, mItemCount);
    selector.reset(record.mAverage.toMilliseconds());

    for (u8 i = 0; i < System::LICENSE_COUNT; i++) {
        if (SaveDataManager::spInstance->hasLicense(i)) {
            License* license = SaveDataManager::spInstance->getLicense(i);
            if (license && mMiis.hasMii(mLicenses[i].mMiiIndex)) {
                const License::LeaderboardEntry* entry =
                    license->getCourseLeaderboardEntry(0, (System::CourseId)courseId);
                s32 time;
                if (entry && entry->mTime.mIsValid) {
                    time = toMilliseconds(entry->mTime);
                } else {
                    time = -1;
                }
                mLicenses[i].setTime(time);
                selector.add(&mLicenses[i]);
            }
        }
    }

    for (u8 i = 0; i < FRIEND_COUNT; i++) {
        if (FriendList_isFriendStatusLessThan25(SectionMgr::sInstance->mCurSection->mFriendList, i)) {
            FriendEntry entry;
            SectionMgr::sInstance->mCurSection->mFriendList->getFriend(i)->getCourseTime(
                reinterpret_cast<License::LeaderboardEntry*>(&entry), (System::CourseId)courseId);
            s32 time;
            if (entry.mTime.mIsValid) {
                time = entry.mTime.toMilliseconds();
            } else {
                time = -1;
            }
            mFriends[i].setTime(time);
            selector.add(&mFriends[i]);
        }
    }

    selector.add(&mTop10);
    selector.countItemsWithoutTime();
    selector.useTimesOfItems();
    selector.placeItems();
    selector.sort();
    for (s32 i = 0; i < RULER_COUNT; i++) {
        selector.updateRuler(&mRulers[i], i);
    }
    selector.startItems();
    selector.destroy();
}

const char* RankingGraphControlEvent::getTypeName() const {
    return "RankingGraphControlEvent";
}

RankingGraphControlEvent::RankingGraphControlEvent() {}

RankingGraphControlEvent::~RankingGraphControlEvent() {}

void RankingGraphControlEvent::load() {
    loadLayout();
    mMiis.init(MII_COUNT, 1 << 6, getGameScene()->getStructHeap(0));
    initControlGroup(CONTROL_COUNT);

    s32 control = 0;
    s32 mii = 0;
    for (s32 i = STRANGER_COUNT - 1; i >= 0; i--) {
        addControl(control, &mStrangers[i]);
        mStrangers[i].load(RankingItem::KIND_STRANGER, i, mii);
        control++;
        mii++;
    }

    addControl(control, &mTimeAxis);
    {
        ControlLoader loader(&mTimeAxis);
        loader.load("ranking", "RankingTimeAxis", "TimeAxis", nullptr);
        control++;
    }
    for (s32 i = 0; i < RULER_COUNT; i++) {
        addControl(control, &mRulers[i]);
        mRulers[i].load();
        control++;
    }

    // Only the time of the top ten can be chosen here.
    addControl(control, &mTop10);
    mTop10.load(RankingItem::KIND_TOP10, 0, -1, true);
    control++;
    addControl(control, &mRecord);
    mRecord.load(RankingItem::KIND_RECORD, 0, mii, false);
    control++;
    mii++;
    for (s32 i = FRIEND_COUNT - 1; i >= 0; i--) {
        addControl(control, &mFriends[i]);
        mFriends[i].load(RankingItem::KIND_FRIEND, i, mii, false);
        control++;
        mii++;
    }
    s32 licenseId = SaveDataManager::spInstance->getCurrentLicenseId();
    for (s32 i = System::LICENSE_COUNT - 1; i >= 0; i--) {
        if (i != licenseId) {
            addControl(control, &mLicenses[i]);
            mLicenses[i].load(RankingItem::KIND_OTHER_LICENSE, i, mii, false);
            control++;
            mii++;
        }
    }
    addControl(control, &mLicenses[licenseId]);
    mLicenses[licenseId].load(RankingItem::KIND_LICENSE, 0, mii, false);
    control++;
    mii++;

    addControl(control, &mLicenseWindow);
    mLicenseWindow.load(RankingWindow::TYPE_MYSELF_RANK);
    control++;
    addControl(control, &mPlayerWindow);
    mPlayerWindow.load(RankingWindow::TYPE_NORMAL_RANK);
    control++;
    addControl(control, &mTimeWindow);
    mTimeWindow.load(RankingWindow::TYPE_NORMAL_TIME_PUSH);
    control++;

    mItemCount = ITEM_COUNT;
    mItems = new RankingItem*[ITEM_COUNT];
}

void RankingGraphControlEvent::initSelf() {
    reset();
}

void RankingGraphControlEvent::onUpdate() {
    updateItems();
}

RankingWindow* RankingGraphControlEvent::getWindow(s32 kind) {
    switch (kind) {
    case RankingItem::KIND_LICENSE:
        return &mLicenseWindow;
    case RankingItem::KIND_OTHER_LICENSE:
    case RankingItem::KIND_FRIEND:
    case RankingItem::KIND_RECORD:
    case RankingItem::KIND_CHANNEL_GHOST:
        return &mPlayerWindow;
    case RankingItem::KIND_TOP10:
        return &mTimeWindow;
    }
    return nullptr;
}

void RankingGraphControlEvent::displayItems() {
    mMiis.resetCreationParams();
    switch (mArea) {
    case AREA_CONTINENT:
    case AREA_WORLD:
        displayRanking();
        break;
    case AREA_FRIENDS:
        displayFriends();
        break;
    }
}

void RankingGraphControlEvent::disableItems() {
    for (s32 i = 0; i < System::LICENSE_COUNT; i++) {
        mLicenses[i].disable();
    }
    for (s32 i = 0; i < FRIEND_COUNT; i++) {
        mFriends[i].disable();
    }
    mRecord.disable();
    mTop10.disable();
    for (s32 i = 0; i < STRANGER_COUNT; i++) {
        mStrangers[i].disable();
    }
}

#pragma legacy_struct_alignment on // copies the Mii byte by byte
void RankingGraphControlEvent::displayRanking() {
    s32 competitionId = mCourseId;
    s32 region;
    switch (mArea) {
    case AREA_WORLD:
        region = REGION_WORLD;
        break;
    case AREA_CONTINENT:
        region = REGION_OWN;
        break;
    }
    RankingRecord record;
    bool isFinal;
    if (!fn_1_15B504(System::ptr_Nwc24Manager, competitionId, region, &record, &isFinal)) {
        return;
    }

    RankingItemSelectorTA selector;
    selector.construct();
    selector.init(0, mItems, mItemCount);
    selector.reset(record.mAverage.toMilliseconds());

    {
        s32 licenseId = SaveDataManager::spInstance->getCurrentLicenseId();
        s32 time = -1;
        for (u8 i = 0; i < COMPETITION_COUNT; i++) {
            const License::Unk9188& entry = SaveDataManager::spInstance->getCurrentLicense()->getUnk9188(i);
            if (entry.mTime.mIsValid && (s32)entry.m_0c == competitionId) {
                if (entry.mTime.mIsValid) {
                    time = toMilliseconds(entry.mTime);
                    break;
                }
            }
        }
        mLicenses[licenseId].setTime(time);
        selector.add(&mLicenses[licenseId]);
    }

    for (u8 i = 0; i < System::LICENSE_COUNT; i++) {
        if (i != SaveDataManager::spInstance->getCurrentLicenseId()) {
            if (SaveDataManager::spInstance->hasLicense(i)) {
                License* license = SaveDataManager::spInstance->getLicense(i);
                if (license && mMiis.hasMii(mLicenses[i].mMiiIndex)) {
                    for (u8 j = 0; j < COMPETITION_COUNT; j++) {
                        const License::Unk9188& entry = license->getUnk9188(j);
                        if (entry.mTime.mIsValid && (s32)entry.m_0c == competitionId) {
                            if (entry.mTime.mIsValid) {
                                mLicenses[i].setTime(toMilliseconds(entry.mTime));
                                selector.add(&mLicenses[i]);
                            }
                        }
                    }
                }
            }
        }
    }

    // Only the record of the last competition is kept.
    System::CompetitionWrapper competition;
    getCompetitionWrapper(System::ptr_Nwc24Manager, &competition);
    if (competitionId < competition.competitionId) {
        mRecord.setTime(record.mBest.toMilliseconds());
        selector.add(&mRecord);
    } else if (competitionId == competition.competitionId) {
        s32 region;
        switch (mArea) {
        case AREA_WORLD:
            region = REGION_WORLD;
            break;
        case AREA_CONTINENT:
            region = REGION_OWN;
            break;
        }
        RankingTime time;
        s32 savedId;
        System::GlobalSave& save = SaveDataManager::spInstance->getGlobalSave();
        bool hasRecord = save.getCompetitionRecordId(region, &savedId);
        hasRecord &= savedId == competitionId;
        hasRecord &= save.getCompetitionRecord(region, &time);
        hasRecord &= save.hasCompetitionRecord(region);
        if (!hasRecord || record.mBest < time) {
            save.setCompetitionRecord(region, competitionId, record.mBest.asTime(), record.mBestMii);
            SectionMgr::sInstance->mRksysRequester->notifyNewLicenseContent();
            time = record.mBest;
        }
        mRecord.setTime(time.toMilliseconds());
        selector.add(&mRecord);
    }

    for (u8 i = 0; i < FRIEND_COUNT; i++) {
        if (FriendList_isFriendStatusLessThan25(SectionMgr::sInstance->mCurSection->mFriendList, i)) {
            const System::Friend* friend_ = SectionMgr::sInstance->mCurSection->mFriendList->getFriend(i);
            for (u8 j = 0; j < COMPETITION_COUNT; j++) {
                RankingTime time;
                s32 id = friend_->mData.mCompetitions[j].mId;
                if (id >= 0 && competitionId == id) {
                    if (readCompetitionTime(friend_->mData.mCompetitions[j], &time)) {
                        mFriends[i].setTime(time.toMilliseconds());
                        selector.add(&mFriends[i]);
                        break;
                    }
                }
            }
        }
    }

    mTop10.setTime(record.mBest.toMilliseconds() + (u32)(5.0f * record.mSpread));
    selector.add(&mTop10);

    selector.countItemsWithoutTime();
    selector.setRanking(&record, mArea == AREA_WORLD);
    selector.placeItems();
    selector.addCrowd(mStrangers);
    selector.sort();
    for (s32 i = 0; i < RULER_COUNT; i++) {
        selector.updateRuler(&mRulers[i], i);
    }
    selector.startItems();
    selector.destroy();
}
#pragma legacy_struct_alignment off

void RankingGraphControlEvent::displayFriends() {
    s32 competitionId = mCourseId;
    RankingRecord record;
    if (!fn_1_15B504(System::ptr_Nwc24Manager, competitionId, REGION_WORLD, &record, nullptr)) {
        return;
    }

    RankingItemSelectorFriends selector;
    selector.construct();
    selector.init(0, mItems, mItemCount);
    selector.reset(record.mAverage.toMilliseconds());

    for (u8 i = 0; i < System::LICENSE_COUNT; i++) {
        if (SaveDataManager::spInstance->hasLicense(i)) {
            License* license = SaveDataManager::spInstance->getLicense(i);
            if (license && mMiis.hasMii(mLicenses[i].mMiiIndex)) {
                s32 time = -1;
                for (u8 j = 0; j < COMPETITION_COUNT; j++) {
                    const License::Unk9188& entry = license->getUnk9188(j);
                    if (entry.mTime.mIsValid && (s32)entry.m_0c == competitionId) {
                        if (entry.mTime.mIsValid) {
                            time = toMilliseconds(entry.mTime);
                            break;
                        }
                    }
                }
                mLicenses[i].setTime(time);
                selector.add(&mLicenses[i]);
            }
        }
    }

    for (u8 i = 0; i < FRIEND_COUNT; i++) {
        if (FriendList_isFriendStatusLessThan25(SectionMgr::sInstance->mCurSection->mFriendList, i)) {
            const System::Friend* friend_ = SectionMgr::sInstance->mCurSection->mFriendList->getFriend(i);
            s32 time = -1;
            for (u8 j = 0; j < COMPETITION_COUNT; j++) {
                TimeValue friendTime;
                s32 id = friend_->mData.mCompetitions[j].mId;
                if (id >= 0 && competitionId == id) {
                    if (readCompetitionTime(friend_->mData.mCompetitions[j], &friendTime)) {
                        time = friendTime.toMilliseconds();
                        break;
                    }
                }
            }
            mFriends[i].setTime(time);
            selector.add(&mFriends[i]);
        }
    }

    selector.add(&mTop10);
    selector.countItemsWithoutTime();
    selector.useTimesOfItems();
    selector.placeItems();
    selector.sort();
    for (s32 i = 0; i < RULER_COUNT; i++) {
        selector.updateRuler(&mRulers[i], i);
    }
    selector.startItems();
    selector.destroy();
}

} // namespace UI
