#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/GhostManager.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/Page.hpp>
#include <ui/UITypes.hpp>

namespace UI {

namespace Pages {
class GhostManager;
}

//! A ghost in a list, with where it comes from.
struct GhostListEntry {
  const GhostData* mData; // 0x0
  s32 mSource;            // 0x4 see GhostManager::Source
  s32 mIndex;             // 0x8 in the group of the source
  bool mIsNew;            // 0xc
};

//! The ghosts that a page offers, sorted for display.
class GhostList {
public:
  enum { MAX_COUNT = 38 };

  GhostList(Pages::GhostManager* ghostManager); // 805e208c
  ~GhostList();                                 // 805e209c

  void fillWithAllGhosts();        // 805e20dc
  void fillWithDownloadedGhosts(); // 805e2198
  void init(CourseId courseId);    // 805e2200
  void reset();                    // 805e22c8
  //! isNew is null if the ghosts of the group cannot be new.
  void fillFromGroup(s32 source, GhostGroup* group, s32 courseId, const bool* isNew); // 805e22d4
  void sort();                                                                        // 805e241c
  static int compareEntries(const void* entry0, const void* entry1);                  // 805e2430

  const GhostData* getGhostData(s32 idx) const;      // 805e2500
  bool isNew(s32 idx) const;                         // 805e2528
  bool hasNewGhost() const;                          // 805e2554
  void setSectionParamsGhostValues(s32 idx) const;   // 805e2588
  //! Also erases the ghost from the save file.
  void eraseEntry(s32 idx); // 805e2610

  s32 getCount() const { return mCount; }

private:
  GhostListEntry mEntries[MAX_COUNT];
  s32 mCount;                         // 0x260
  Pages::GhostManager* mGhostManager; // 0x264
};
static_assert(sizeof(GhostList) == 0x268);

namespace Pages {

//! Loads, saves and erases ghosts for the other pages, and sets up the race against a ghost.
class GhostManager : public Page { // ID 0xA7
public:
  static const PageId id = PAGE_GHOST_MANAGER;

  //! The groups of ghosts. The first four are the best times of the licenses.
  enum Source {
    SOURCE_LICENSE_0,
    SOURCE_LICENSE_1,
    SOURCE_LICENSE_2,
    SOURCE_LICENSE_3,
    SOURCE_DOWNLOADED,
    SOURCE_EASY_STAFF,
    SOURCE_EXPERT_STAFF,
    SOURCE_COUNT,
  };

  enum { DOWNLOADED_GHOST_COUNT = 32 };

  enum State {
    STATE_IDLE,
    STATE_LOAD_HEADERS,
    STATE_SAVE,
    STATE_RACE_FROM_MENU,
    STATE_RACE_FROM_RACE,
    STATE_RACE_FROM_REPLAY,
    STATE_REPLAY,
    STATE_LOAD,
    STATE_LOAD_UNCHECKED,
    STATE_STAFF_RACE_FROM_MENU,
    STATE_STAFF_RACE_FROM_RACE,
    STATE_STAFF_RACE_FROM_REPLAY,
    STATE_STAFF_REPLAY,
    STATE_ERASE,
  };

  GhostManager(); // 805e0c38
  ~GhostManager() override; // 805e0cb8
  void onInit() override; // 805e0d84
  void onActivate() override; // 805e0ffc
  void beforeEntranceAnimations() override; // 805e10f8
  void beforeExitAnimations() override; // 805e10fc
  void onDeactivate() override; // 805e1100
  void afterControlUpdate() override; // 805e1104
  void onSectionChange() override; // 805e1108
  NW4R_UT_RTTI_DECL(GhostManager); // 805e2720

  void requestAllGhosts(); // 805e11b0
  void updateState(); // 805e1214
  bool isStaffGhostLoading(); // 805e15c4
  void requestNextGroup(); // 805e15d4
  GhostData* getGhostData(GhostType type, u32 licenseId, CourseId courseId); // 805e163c
  void prepareRaceState(bool isFromRace, bool isFromReplay); // 805e1748
  void prepareReplayState(); // 805e17cc
  void prepareLoadState(s32 isChecked); // 805e1800
  bool areDownloadSlotsFull() const; // 805e1820
  //! Saves a downloaded ghost, over the one of the same type and course if there is one.
  void setRawGhost(::System::RawGhostFile& rawGhost, bool isNew); // 805e1894
  //! Loads the ghost that the section parameters name.
  void requestGhost(bool checkRKGValidity); // 805e1998
  void setupGhostRace(bool isStaffGhost, bool replaceGhostMiiByPlayer,
                      bool replacePlayerMii); // 805e1b04
  void setupGhostReplay(bool isStaffGhost); // 805e1d5c
  void eraseGhost(s32 source, s32 idx); // 805e1ef8
  void convertNames(); // 805e1fd0

  void setGroup(u32 source, GhostGroup* group) { mGroups[source] = group; }
  void requestGroup();
  GhostList* getList() { return &mList; }

  ManipulatorManager mManager;          // 0x44
  GhostGroup* mGroups[SOURCE_COUNT];    // 0x54
  GhostGroup* mCurrentLicenseGroup;     // 0x70
  bool mIsNew[DOWNLOADED_GHOST_COUNT];  // 0x74
  State mState;                         // 0x94
  s32 mGroupIdx;                        // 0x98 the group whose headers are loaded
  State mNextState;                     // 0x9c
  GhostList mList;                      // 0xa0
  RKG* mRawGhost;                       // 0x308 0x20 aligned
  RKG mDecompressedGhost;               // 0x30c
};
static_assert(sizeof(GhostManager) == 0x2B0C);

} // namespace Pages
} // namespace UI
