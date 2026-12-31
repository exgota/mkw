#pragma once

// Class sizes and the names of the base classes from Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/Manipulator.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/ctrl/RankingGraphControl.hpp>
#include <ui/mii/MiiGroup.hpp>

// One of the ten best players.
struct RankingListEntry {
    RankingListEntry() {}
    ~RankingListEntry() {}

    TimeValue mTime;   // 0x00
    System::RawMii mMii;       // 0x0c
    s32 mControllerId; // 0x58
    s32 mCharacterId;  // 0x5c
    s32 mVehicleId;    // 0x60
    u8 mCountry;       // 0x64
    u8 _65[3];
}; // 0x68

struct RankingList {
    enum { MAX_COUNT = 10 };

    const RankingListEntry& getEntry(s32 idx) const { return mEntries[idx]; }

    s32 mCount;
    RankingListEntry mEntries[MAX_COUNT];
}; // 0x414

// A license or a friend in the list of the friends.
struct FriendRankingEntry {
    enum Kind {
        KIND_LICENSE,
        KIND_FRIEND,
    };

    FriendRankingEntry() {}
    ~FriendRankingEntry() {}

    s32 mKind;         // 0x00
    s32 mId;           // 0x04
    TimeValue mTime;   // 0x08
    s32 mControllerId; // 0x14
    bool mIsCurrent;   // 0x18: the chosen license
    u32 mLocation;     // 0x1c
}; // 0x20

namespace UI {
namespace Pages {

// One line of the list.
class RankingDetailItem : public LayoutUIControl {
public:
    RankingDetailItem();
    ~RankingDetailItem() override;
    void initSelf() override;
    NW4R_UT_RTTI_DECL(RankingDetailItem);
    const char* getTypeName() const override;

    void load(s32 number, MiiGroup* miis, s32 miiIndex);
    void show(const RankingListEntry& entry);
    void show(const FriendRankingEntry& entry);

private:
    MiiGroup* mMiis; // 0x174
    s32 mMiiIndex;   // 0x178
}; // 0x17c
static_assert(sizeof(RankingDetailItem) == 0x17c);

//! The list of the ten best players of a course or competition.
class RankingDetail : public Page {
public:
    static const PageId id = PAGE_AF;

    enum {
        CONTROL_BACK = 0,
        CONTROL_TITLE = 1,
        CONTROL_ITEMS = 2,
        CONTROL_MESSAGE_WINDOW = 12,
        CONTROL_COUNT = 13,
    };
    enum { ITEM_COUNT = 10 };

    RankingDetail();
    ~RankingDetail() override;
    void onInit() override;
    void onActivate() override;
    void beforeControlUpdate() override;
    NW4R_UT_RTTI_DECL(RankingDetail);

    void showCourseRanking(s32 courseId, s32 area, const RankingList* list);
    void showCourseFriends(s32 courseId);
    void showCompetitionRanking(s32 competitionId, s32 area, const RankingList* list);
    void showCompetitionFriends(s32 competitionId);

private:
    static int compareFriends(const void* a, const void* b);
    void onBackButtonClick(PushButton& button, u32 playerId);
    void onBackPress(u32 playerId);

    PtmfHolder_2A<RankingDetail, void, PushButton&, u32> mOnBackButtonClick; // 0x44
    PtmfHolder_1A<RankingDetail, void, u32> mOnBackPress; // 0x58
    ControlsManipulatorManager mManipulatorManager;  // 0x6c
    CtrlMenuBackButton mBackButton;                  // 0x290
    LayoutUIControl mTitle;                          // 0x4f4
    RankingDetailItem mItems[ITEM_COUNT];            // 0x668
    MessageWindowControl mMessageWindow;             // 0x1540
    s32 _16b4;                                       // always 0
    s32 _16b8;
    MiiGroup mMiis;                                  // 0x16bc
}; // 0x1754
static_assert(sizeof(RankingDetail) == 0x1754);

//! Has no picture. It downloads the list from the server and then shows it.
class RankingTopTenDownload : public Page {
public:
    static const PageId id = PAGE_AE;

    enum State {
        STATE_ASKING,      // whether to connect to the internet
        STATE_CONNECTING,
        STATE_DOWNLOADING,
        STATE_DOWNLOADED,
        STATE_FAILED,
        STATE_SHOWING_LIST,
        STATE_SHOWING_ERROR,
    };
    enum Kind {
        KIND_COURSE,
        KIND_COMPETITION,
    };

    RankingTopTenDownload();
    ~RankingTopTenDownload() override;
    PageId getNextPage() const override;
    void onInit() override;
    void onActivate() override;
    void afterControlUpdate() override;
    void onResume() override;
    NW4R_UT_RTTI_DECL(RankingTopTenDownload);

    //! Has to be called before the page opens.
    void setRanking(s32 id, s32 area);

private:
    void startDownload();
    void saveCourseRecord();
    void saveCompetitionRecord();
    void showError();
    void showList();

    ManipulatorManager mManipulatorManager; // 0x44
    s32 mState;                             // 0x54
    s32 mArea;                              // 0x58
    s32 mId;                                // 0x5c: the course or competition
    RankingList mList;                      // 0x60
    s32 mKind;                              // 0x474
}; // 0x478
static_assert(sizeof(RankingTopTenDownload) == 0x478);

} // namespace Pages
} // namespace UI
