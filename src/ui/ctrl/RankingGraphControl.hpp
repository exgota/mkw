#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/GhostRankings.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <system/MiiManager.hpp>
#include <system/SaveDataManager.hpp>
#include <system/TimeValue.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/RankingItem.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/mii/MiiGroup.hpp>

using System::TimeValue;

// A ranking list of the Mario Kart Channel for one course or competition.
struct RankingRecord {
    s32 mPlayerCount;     // 0x00
    f32 mSpread;          // 0x04: seconds from one Mii to the next
    TimeValue mAverage;   // 0x08
    TimeValue mBest;      // 0x14
    System::RawMii mBestMii;      // 0x20
    s32 mControllerId;    // 0x6c
    s32 mCharacterId;     // 0x70
    s32 mVehicleId;       // 0x74
    u8 mLocation;         // 0x78
    u8 _79[3];
    u8 mDistribution[100]; // 0x7c: how many players have a time like this
} __attribute__((aligned(8)));

// The ghosts that the channel downloaded, one for each course.
struct ChannelGhost {
    s32 mCourseId;     // 0x00
    TimeValue mTime;   // 0x04
    u8 _10[4];
    System::RawMii mMii; // 0x14
    u8 _60[0x70 - 0x60];
};

struct ChannelGhostList {
    s32 mCount;
    ChannelGhost mGhosts[1];
};

extern "C" {
bool fn_1_15B23C(void* nwc24Manager, s32 courseId, s32 region, RankingRecord* record);
bool fn_1_15B504(void* nwc24Manager, s32 competitionId, s32 region, RankingRecord* record, bool* isFinal);
const ChannelGhostList* ServerMgr_getSpecialGhostInfo(void* nwc24Manager);
}

struct DummyDistributionMap;

namespace UI {

namespace Pages {
class RankingGraph;
}

struct RankingItemSelector;

// The records in the save file are kept for two regions.
enum RecordRegion {
    REGION_OWN,
    REGION_WORLD,
};

// Whose times a ranking page shows.
enum RankingArea {
    AREA_NONE = -1,
    AREA_FRIENDS,
    AREA_CONTINENT,
    AREA_WORLD,
};

class RankingGraphControl : public LayoutUIControl {
public:
    enum State {
        STATE_START,
        STATE_LOADING,  // the Miis walk in as soon as their pictures are ready
        STATE_READY,
        STATE_FADING,   // the old Miis go before the new ones come
    };
    enum { RULER_COUNT = 6, MAX_LOADING_TIME = 180 };

    RankingGraphControl();
    ~RankingGraphControl() override;
    NW4R_UT_RTTI_DECL(RankingGraphControl);
    const char* getTypeName() const override;
    virtual void load() = 0;
    virtual RankingWindow* getWindow(s32 kind) = 0;
    virtual void displayItems() = 0;
    virtual void disableItems() = 0;

    void loadLayout();
    void reset();
    void updateItems();
    Pages::RankingGraph* getRankingPage();
    void hideItems();
    void makeItemsAccessible();
    BOOL isAnyItemWaiting();
    BOOL isAnyItemWalking();
    BOOL isAnyItemFading();

    MiiGroup mMiis;            // 0x174
    LayoutUIControl mTimeAxis; // 0x20c
    RankingRuler mRulers[RULER_COUNT]; // 0x380
    s32 mCourseId;             // 0xc38: or the competition
    RankingArea mArea;         // 0xc3c
    s32 mState;                // 0xc40
    RankingItem** mItems;      // 0xc44: those that take part now
    s32 mItemCount;            // 0xc48
    s32 mNextItem;             // 0xc4c: the next one that walks in
    s32 mStartTime;            // 0xc50
}; // 0xc54

class RankingGraphControlTimeAttack : public RankingGraphControl {
public:
    enum { FRIEND_COUNT = 30, STRANGER_COUNT = 200, ITEM_COUNT = 239, MII_COUNT = 237, CONTROL_COUNT = 250 };

    RankingGraphControlTimeAttack();
    ~RankingGraphControlTimeAttack() override;
    void initSelf() override;
    void onUpdate() override;
    NW4R_UT_RTTI_DECL(RankingGraphControlTimeAttack);
    const char* getTypeName() const override;
    void load() override;
    RankingWindow* getWindow(s32 kind) override;
    void displayItems() override;
    void disableItems() override;

    void readDummyDistribution(s32 courseId, s32 region, RankingRecord* record);
    void displayRanking();
    inline void displayCurrentLicense(RankingItemSelector* selector, const RankingRecord& record, s32 courseId);
    void displayFriends();

    RankingItemSelectable mLicenses[System::LICENSE_COUNT]; // 0x00c54
    RankingItemSelectable mFriends[FRIEND_COUNT];           // 0x01624
    RankingItemSelectable mRecord;                          // 0x05fbc
    RankingItemSelectable mChannelGhost;                    // 0x06230
    RankingItemSelectable mCoach;                           // 0x064a4
    RankingItemSelectable mTop10;                           // 0x06718
    RankingItemSelectable mStaff;                           // 0x0698c
    RankingItemStranger mStrangers[STRANGER_COUNT];         // 0x06c00
    RankingWindow mLicenseWindow;                           // 0x1c0a0
    RankingWindow mPlayerWindow;                            // 0x1c218
    RankingWindow mTimeWindow;                              // 0x1c390
    RankingWindow mCoachWindow;                             // 0x1c508
    const DummyDistributionMap* mDummyDistributions;        // 0x1c680
};

class RankingGraphControlEvent : public RankingGraphControl {
public:
    enum {
        FRIEND_COUNT = 30,
        STRANGER_COUNT = 200,
        ITEM_COUNT = 236,
        MII_COUNT = 235,
        CONTROL_COUNT = 246,
        COMPETITION_COUNT = 10, // that the save file remembers for each player
    };

    RankingGraphControlEvent();
    ~RankingGraphControlEvent() override;
    void initSelf() override;
    void onUpdate() override;
    NW4R_UT_RTTI_DECL(RankingGraphControlEvent);
    const char* getTypeName() const override;
    void load() override;
    RankingWindow* getWindow(s32 kind) override;
    void displayItems() override;
    void disableItems() override;

    void displayRanking();
    void displayFriends();

    RankingItemSelectable mLicenses[System::LICENSE_COUNT]; // 0x00c54
    RankingItemSelectable mFriends[FRIEND_COUNT];           // 0x01624
    RankingItemSelectable mRecord;                          // 0x05fbc
    RankingItemSelectable mTop10;                           // 0x06230
    RankingItemStranger mStrangers[STRANGER_COUNT];         // 0x064a4
    RankingWindow mLicenseWindow;                           // 0x1b944
    RankingWindow mPlayerWindow;                            // 0x1babc
    RankingWindow mTimeWindow;                              // 0x1bc34
};

} // namespace UI
