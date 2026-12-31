// The page that loads, saves and erases ghosts for the other pages.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/page/Other/GhostManager.hpp>

#include <host_system/SystemManager.hpp>
#include <string.h>
#include <system/GameScene.hpp>
#include <system/RaceConfig.hpp>
#include <system/ResourceManager.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/section/SectionMgr.hpp>

using System::RaceConfig;
using System::SaveDataManager;

extern "C" {
void qsort(void* base, size_t count, size_t size, int (*compare)(const void*, const void*));
// 1 for the easy staff ghost of a course, 2 if the expert one is unlocked.
int isFastStaffGhostUnlocked(UI::CourseId courseId);
int ENCConvertStringTo(void* dest, u32* destLength, const void* src, u32* encoding);
}

namespace UI {
namespace Pages {

NW4R_UT_RTTI_DEF_DERIVED(GhostManager, Page);

enum { ENGINE_CLASS_150CC = 2 };

static inline RKSYSRequester* getRequester() { return SectionMgr::sInstance->mRksysRequester; }

GhostManager::GhostManager() : mList(this) {
  mDecompressedGhost.reset();
  RKG* rawGhost = (RKG*)new ((u32)0x20) u8[sizeof(RKG)];
  if (rawGhost != nullptr) {
    rawGhost->reset();
  }
  mRawGhost = rawGhost;
}

GhostManager::~GhostManager() {
  for (int i = 0; i < SOURCE_COUNT; i++) {
    if (mGroups[i] != nullptr) {
      delete mGroups[i];
    }
  }
  delete mRawGhost;
}

void GhostManager::onInit() {
  mManager.init(0, false);
  setManipulatorManager(&mManager);
  initControlGroup(0);

  for (int i = 0; i < 4; i++) {
    if (SaveDataManager::spInstance->hasLicense(i)) {
      setGroup(i, new GhostGroup(
                      getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM2],
                      GROUP_SAVED));
    } else {
      setGroup(i, nullptr);
    }
  }
  mGroups[SOURCE_DOWNLOADED] =
      new GhostGroup(
          getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM2],
          GROUP_DOWNLOADED);
  mGroups[SOURCE_EASY_STAFF] =
      new GhostGroup(
          getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM2],
          GROUP_EASY_STAFF);
  mGroups[SOURCE_EXPERT_STAFF] =
      new GhostGroup(
          getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM2],
          GROUP_EXPERT_STAFF);
  mCurrentLicenseGroup = mGroups[SaveDataManager::spInstance->getCurrentLicenseId()];

  getRequester()->requestGetGroupGhosts(mGroups[SOURCE_EASY_STAFF]);
  getRequester()->handleAllRequests();
  getRequester()->requestGetGroupGhosts(mGroups[SOURCE_EXPERT_STAFF]);
  getRequester()->handleAllRequests();

  for (int i = 0; i < DOWNLOADED_GHOST_COUNT; i++) {
    mIsNew[i] = false;
  }
  mState = STATE_IDLE;
  setTransitionSound(0, 0);
}

inline void GhostManager::requestGroup() {
  if (mGroupIdx < SOURCE_COUNT && mGroups[mGroupIdx] != nullptr) {
    switch (mGroupIdx) {
    case SOURCE_LICENSE_0:
    case SOURCE_LICENSE_1:
    case SOURCE_LICENSE_2:
    case SOURCE_LICENSE_3:
      getRequester()->requestGetGroupGhostsFromLicense(mGroupIdx, mGroups[mGroupIdx]);
      break;
    case SOURCE_DOWNLOADED:
      getRequester()->requestGetGroupGhosts(mGroups[SOURCE_DOWNLOADED]);
      break;
    }
  }
}

void GhostManager::onActivate() {
  requestAllGhosts();
  mList.reset();
  mNextState = STATE_IDLE;
  switch (SectionMgr::sInstance->getSectionId()) {
  case SECTION_SINGLE_P_CHAN_RACE_GHOST:
  case SECTION_SINGLE_P_LIST_RACE_GHOST:
    prepareRaceState(false, false);
    break;
  case SECTION_SINGLE_P_LB_RACE_GHOST:
    RaceConfig::spInstance->mMenuScenario.playerAt(1).mPlayerType = RaceConfig::Player::TYPE_NONE;
    RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId =
        (::System::CourseId)SectionMgr::sInstance->mSectionParams->mCourseId;
    break;
  }
}

void GhostManager::beforeEntranceAnimations() { endState(); }

void GhostManager::beforeExitAnimations() { endExitState(); }

void GhostManager::onDeactivate() {}

void GhostManager::afterControlUpdate() { updateState(); }

void GhostManager::onSectionChange() {
  while (mState != STATE_IDLE || mNextState != STATE_IDLE) {
    if (getRequester()->hasError()) {
      break;
    }
    getRequester()->handleAllRequests();
    updateState();
    OSSleepMilliseconds(10);
  }
}

void GhostManager::requestAllGhosts() {
  mState = STATE_LOAD_HEADERS;
  mGroupIdx = 0;
  requestGroup();
}

void GhostManager::updateState() {
  switch (mState) {
  case STATE_LOAD_HEADERS:
    switch (mGroupIdx) {
    case SOURCE_LICENSE_0:
    case SOURCE_LICENSE_1:
    case SOURCE_LICENSE_2:
    case SOURCE_LICENSE_3:
    case SOURCE_DOWNLOADED:
      if (!getRequester()->checkRequests()) {
        requestNextGroup();
      }
      break;
    case SOURCE_EASY_STAFF:
    case SOURCE_EXPERT_STAFF:
      requestNextGroup();
      break;
    default:
      mState = STATE_IDLE;
      break;
    }
    break;
  case STATE_SAVE:
    if (!getRequester()->checkRequests()) {
      mState = STATE_IDLE;
    }
    break;
  case STATE_RACE_FROM_MENU:
    if (!getRequester()->checkRequests()) {
      setupGhostRace(false, false, false);
      mState = STATE_IDLE;
    }
    break;
  case STATE_RACE_FROM_RACE:
    if (!getRequester()->checkRequests()) {
      setupGhostRace(false, true, false);
      mState = STATE_IDLE;
    }
    break;
  case STATE_RACE_FROM_REPLAY:
    if (!getRequester()->checkRequests()) {
      setupGhostRace(false, true, true);
      mState = STATE_IDLE;
    }
    break;
  case STATE_REPLAY:
    if (!getRequester()->checkRequests()) {
      setupGhostReplay(false);
      mState = STATE_IDLE;
    }
    break;
  case STATE_LOAD:
  case STATE_LOAD_UNCHECKED:
    if (!getRequester()->checkRequests()) {
      mState = STATE_IDLE;
    }
    break;
  case STATE_STAFF_RACE_FROM_MENU:
    if (!isStaffGhostLoading()) {
      setupGhostRace(true, false, false);
      mState = STATE_IDLE;
    }
    break;
  case STATE_STAFF_RACE_FROM_RACE:
    if (!isStaffGhostLoading()) {
      setupGhostRace(true, true, false);
      mState = STATE_IDLE;
    }
    break;
  case STATE_STAFF_RACE_FROM_REPLAY:
    if (!isStaffGhostLoading()) {
      setupGhostRace(true, true, true);
      mState = STATE_IDLE;
    }
    break;
  case STATE_STAFF_REPLAY:
    if (!isStaffGhostLoading()) {
      setupGhostReplay(true);
      mState = STATE_IDLE;
    }
    break;
  case STATE_ERASE:
    if (!getRequester()->checkRequests()) {
      mState = STATE_IDLE;
    }
    break;
  }

  if (mState == STATE_IDLE) {
    switch (mNextState) {
    case STATE_RACE_FROM_MENU:
    case STATE_RACE_FROM_RACE:
    case STATE_RACE_FROM_REPLAY:
    case STATE_REPLAY:
    case STATE_LOAD:
    case STATE_STAFF_RACE_FROM_MENU:
    case STATE_STAFF_RACE_FROM_RACE:
    case STATE_STAFF_RACE_FROM_REPLAY:
    case STATE_STAFF_REPLAY:
      mState = mNextState;
      requestGhost(true);
      break;
    case STATE_LOAD_UNCHECKED:
      mState = mNextState;
      requestGhost(false);
      break;
    }
    mNextState = STATE_IDLE;
  }
}

__declspec(noinline) bool GhostManager::isStaffGhostLoading() {
  return ::System::SystemManager::sInstance->mTaskThread->isTaskExist();
}

void GhostManager::requestNextGroup() {
  mGroupIdx++;
  if (mGroupIdx < SOURCE_COUNT && mGroups[mGroupIdx] != nullptr) {
    switch (mGroupIdx) {
    case SOURCE_LICENSE_0:
    case SOURCE_LICENSE_1:
    case SOURCE_LICENSE_2:
    case SOURCE_LICENSE_3:
      getRequester()->requestGetGroupGhostsFromLicense(mGroupIdx, mGroups[mGroupIdx]);
      break;
    case SOURCE_DOWNLOADED:
      getRequester()->requestGetGroupGhosts(mGroups[SOURCE_DOWNLOADED]);
      break;
    }
  }
}

GhostData* GhostManager::getGhostData(GhostType type, u32 licenseId, CourseId courseId) {
  GhostGroup* group;
  if (type >= GHOST_WORLD_RECORD && type <= GHOST_SPECIAL) {
    goto downloaded;
  }
  if (type == GHOST_BEST_TIME) {
    group = mGroups[licenseId];
  } else if (type >= GHOST_FRIEND_FIRST && type <= GHOST_FRIEND) {
  downloaded:
    group = mGroups[SOURCE_DOWNLOADED];
  } else if (type == GHOST_EASY_STAFF) {
    group = mGroups[SOURCE_EASY_STAFF];
  } else if (type == GHOST_EXPERT_STAFF) {
    group = mGroups[SOURCE_EXPERT_STAFF];
  } else {
    return nullptr;
  }
  if (group == nullptr) {
    return nullptr;
  }
  for (int i = 0; i < group->getCount(); i++) {
    GhostData* ghost = group->get(i);
    if (ghost != nullptr && ghost->isValid() && type == ghost->getType() &&
        courseId == ghost->getCourseId()) {
      return ghost;
    }
  }
  return nullptr;
}

void GhostManager::prepareRaceState(bool isFromRace, bool isFromReplay) {
  GhostType type = SectionMgr::sInstance->mSectionParams->mGhostType;
  if (type >= GHOST_EASY_STAFF && type <= GHOST_EXPERT_STAFF) {
    if (isFromReplay) {
      mNextState = STATE_STAFF_RACE_FROM_REPLAY;
    } else if (isFromRace) {
      mNextState = STATE_STAFF_RACE_FROM_RACE;
    } else {
      mNextState = STATE_STAFF_RACE_FROM_MENU;
    }
  } else {
    if (isFromReplay) {
      mNextState = STATE_RACE_FROM_REPLAY;
    } else if (isFromRace) {
      mNextState = STATE_RACE_FROM_RACE;
    } else {
      mNextState = STATE_RACE_FROM_MENU;
    }
  }
}

void GhostManager::prepareReplayState() {
  GhostType type = SectionMgr::sInstance->mSectionParams->mGhostType;
  if (type >= GHOST_EASY_STAFF && type <= GHOST_EXPERT_STAFF) {
    mNextState = STATE_STAFF_REPLAY;
  } else {
    mNextState = STATE_REPLAY;
  }
}

void GhostManager::prepareLoadState(s32 isChecked) {
  if (isChecked) {
    mNextState = STATE_LOAD;
  } else {
    mNextState = STATE_LOAD_UNCHECKED;
  }
}

bool GhostManager::areDownloadSlotsFull() const {
  GhostGroup* group = mGroups[SOURCE_DOWNLOADED];
  for (int i = 0; i < group->getCount(); i++) {
    GhostData* ghost = group->get(i);
    if (ghost == nullptr || !ghost->isValid()) {
      return false;
    }
  }
  return true;
}

void GhostManager::setRawGhost(::System::RawGhostFile& rawGhost, bool isNew) {
  GhostData ghost(rawGhost);
  int idx = -1;
  GhostGroup* group = mGroups[SOURCE_DOWNLOADED];
  for (int i = 0; i < group->getCount(); i++) {
    GhostData* oldGhost = group->get(i);
    if (oldGhost == nullptr || !oldGhost->isValid()) {
      if (idx < 0) {
        idx = i;
      }
    } else if (oldGhost->getType() == ghost.getType() &&
               oldGhost->getCourseId() == ghost.getCourseId()) {
      idx = i;
      break;
    }
  }
  group->readHeader(idx, rawGhost);
  getRequester()->requestSaveGhost(GROUP_DOWNLOADED, idx, &ghost);
  mIsNew[idx] = isNew;
  mState = STATE_SAVE;
}

void GhostManager::requestGhost(bool checkRKGValidity) {
  GhostType type = SectionMgr::sInstance->mSectionParams->mGhostType;
  CourseId courseId = SectionMgr::sInstance->mSectionParams->mCourseId;
  u32 licenseId = SectionMgr::sInstance->mSectionParams->mLicenseId;
  if (type >= GHOST_WORLD_RECORD && type <= GHOST_SPECIAL) {
    goto downloaded;
  }
  if (type == GHOST_BEST_TIME) {
    getRequester()->requestGetGhostFromLicense(licenseId, GROUP_SAVED, 0, courseId,
                                               checkRKGValidity);
  } else if (type >= GHOST_FRIEND_FIRST && type <= GHOST_FRIEND) {
  downloaded:
    GhostGroup* group = mGroups[SOURCE_DOWNLOADED];
    for (int i = 0; i < group->getCount(); i++) {
      GhostData* ghost = group->get(i);
      if (ghost != nullptr && ghost->isValid() && type == ghost->getType() &&
          courseId == ghost->getCourseId()) {
        getRequester()->requestGetDLdGhost(GROUP_DOWNLOADED, i, courseId, checkRKGValidity);
        break;
      }
    }
  } else if (type == GHOST_RACE) {
  } else if (type >= GHOST_EASY_STAFF && type <= GHOST_EXPERT_STAFF) {
    if (type == GHOST_EASY_STAFF) {
      ::System::ResourceManager::loadStaffGhostAsync(GhostGroup::GHOST_GROUP_TYPE_SLOW_STAFF,
                                                   (::System::CourseId)courseId, (u8*)mRawGhost);
    } else {
      ::System::ResourceManager::loadStaffGhostAsync(GhostGroup::GHOST_GROUP_TYPE_FAST_STAFF,
                                                   (::System::CourseId)courseId, (u8*)mRawGhost);
    }
  } else {
    RaceConfig::spInstance->mMenuScenario.playerAt(1).mPlayerType = RaceConfig::Player::TYPE_NONE;
    RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId =
        (::System::CourseId)SectionMgr::sInstance->mSectionParams->mCourseId;
    mState = STATE_IDLE;
  }
}

static inline void clearModeFlag(RaceConfig::Settings::ModeFlags flag) {
  RaceConfig::Settings& settings = RaceConfig::spInstance->mMenuScenario.mSettings;
  settings.mModeFlags = (RaceConfig::Settings::ModeFlags)(settings.mModeFlags & ~flag);
}

static inline void setupTimeTrial() {
  RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId =
      (::System::CourseId)SectionMgr::sInstance->mSectionParams->mCourseId;
  SectionMgr::sInstance->mSectionParams->copyMiisToRaceConfig();
  RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = ENGINE_CLASS_150CC;
  clearModeFlag(RaceConfig::Settings::MODE_FLAG_MIRROR);
  RaceConfig::spInstance->mMenuScenario.mSettings.mCameraMode =
      RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_NO_INTRO;
  RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode =
      RaceConfig::Settings::GAMEMODE_TIME_TRIAL;
  clearModeFlag(RaceConfig::Settings::MODE_FLAG_TEAMS);
}

void GhostManager::setupGhostRace(bool isStaffGhost, bool replaceGhostMiiByPlayer,
                                  bool replacePlayerMii) {
  if (isStaffGhost) {
    RKG::decompress(*mRawGhost, mDecompressedGhost);
    GhostData ghost(mDecompressedGhost);
    RaceConfig::spInstance->mMenuScenario.playerAt(1).mPlayerType =
        RaceConfig::Player::TYPE_GHOST;
    RaceConfig::spInstance->setGhost(&mDecompressedGhost);
    if (replaceGhostMiiByPlayer) {
      SectionMgr::sInstance->mSectionParams->mPlayerMiis.copyMii(0, 1);
    } else {
      SectionMgr::sInstance->mSectionParams->mPlayerMiis.loadMii(
          1, (const RFLStoreData*)&ghost.mMii);
    }
  } else if (SaveDataManager::spInstance->hasRawGhostFile()) {
    RaceConfig::spInstance->mMenuScenario.playerAt(1).mPlayerType =
        RaceConfig::Player::TYPE_GHOST;
    RaceConfig::spInstance->setGhost(SaveDataManager::spInstance->getRawGhostFile());
    GhostData ghost(*SaveDataManager::spInstance->getRawGhostFile());
    if (replaceGhostMiiByPlayer) {
      SectionMgr::sInstance->mSectionParams->mPlayerMiis.copyMii(0, 1);
    } else {
      SectionMgr::sInstance->mSectionParams->mPlayerMiis.loadMii(
          1, (const RFLStoreData*)&ghost.mMii);
    }
  } else {
    RaceConfig::spInstance->mMenuScenario.playerAt(1).mPlayerType = RaceConfig::Player::TYPE_NONE;
  }
  if (replacePlayerMii) {
    SectionMgr::sInstance->mSectionParams->mPlayerMiis.copyMii(2, 0);
  }
  setupTimeTrial();
}

void GhostManager::setupGhostReplay(bool isStaffGhost) {
  if (isStaffGhost) {
    RKG::decompress(*mRawGhost, mDecompressedGhost);
    GhostData ghost(mDecompressedGhost);
    RaceConfig::spInstance->setGhost(&mDecompressedGhost);
    SectionMgr::sInstance->mSectionParams->mPlayerMiis.loadMii(0,
                                                               (const RFLStoreData*)&ghost.mMii);
  } else {
    RaceConfig::spInstance->setGhost(SaveDataManager::spInstance->getRawGhostFile());
    GhostData ghost(*SaveDataManager::spInstance->getRawGhostFile());
    SectionMgr::sInstance->mSectionParams->mPlayerMiis.loadMii(0,
                                                               (const RFLStoreData*)&ghost.mMii);
  }
  RaceConfig::spInstance->clear();
  RaceConfig::spInstance->mMenuScenario.playerAt(0).mPlayerType = RaceConfig::Player::TYPE_GHOST;
  setupTimeTrial();
}

void GhostManager::eraseGhost(s32 source, s32 idx) {
  switch (source) {
  case SOURCE_LICENSE_0:
  case SOURCE_LICENSE_1:
  case SOURCE_LICENSE_2:
  case SOURCE_LICENSE_3:
    getRequester()->requestEraseGhostFromLicense(
        source, GROUP_SAVED, 0, (CourseId)mGroups[source]->get(idx)->getCourseId());
    mGroups[source]->invalidate(idx);
    break;
  case SOURCE_DOWNLOADED:
    getRequester()->requestEraseGhost(GROUP_DOWNLOADED, idx, COURSEID_NONE);
    mGroups[source]->invalidate(idx);
    break;
  }
  mState = STATE_ERASE;
}

// The result is not used.
void GhostManager::convertNames() {
  GhostGroup* group;
  for (int i = 0; i < SOURCE_COUNT; i++) {
    group = mGroups[i];
    if (group != nullptr) {
      for (u16 j = 0; j < group->getCount(); j++) {
        GhostData* ghost = group->get(j);
        if (ghost != nullptr && ghost->isValid()) {
          u8 name[22];
          memset(name, 0, sizeof(name));
          u32 length = 20;
          u32 encoding = 10;
          ENCConvertStringTo(name, &length, (const u8*)&ghost->mMii + 2, &encoding);
        }
      }
    }
  }
}

} // namespace Pages

using Pages::GhostManager;

GhostList::GhostList(GhostManager* ghostManager) {
  mGhostManager = ghostManager;
  reset();
}

GhostList::~GhostList() {}

void GhostList::fillWithAllGhosts() {
  reset();
  for (int i = 0; i < GhostManager::SOURCE_COUNT; i++) {
    if (mGhostManager->mGroups[i] != nullptr) {
      if (i == GhostManager::SOURCE_DOWNLOADED) {
        fillFromGroup(GhostManager::SOURCE_DOWNLOADED,
                      mGhostManager->mGroups[GhostManager::SOURCE_DOWNLOADED], -1,
                      mGhostManager->mIsNew);
      } else {
        fillFromGroup(i, mGhostManager->mGroups[i], -1, nullptr);
      }
    }
  }
  sort();
}

void GhostList::fillWithDownloadedGhosts() {
  reset();
  if (mGhostManager->mGroups[GhostManager::SOURCE_DOWNLOADED] != nullptr) {
    fillFromGroup(GhostManager::SOURCE_DOWNLOADED,
                  mGhostManager->mGroups[GhostManager::SOURCE_DOWNLOADED], -1,
                  mGhostManager->mIsNew);
  }
  sort();
}

void GhostList::init(CourseId courseId) {
  reset();
  for (int i = 0; i < GhostManager::SOURCE_COUNT; i++) {
    if (mGhostManager->mGroups[i] != nullptr) {
      if (i == GhostManager::SOURCE_DOWNLOADED) {
        fillFromGroup(GhostManager::SOURCE_DOWNLOADED,
                      mGhostManager->mGroups[GhostManager::SOURCE_DOWNLOADED], courseId,
                      mGhostManager->mIsNew);
      } else {
        fillFromGroup(i, mGhostManager->mGroups[i], courseId, nullptr);
      }
    }
  }
  sort();
}

void GhostList::reset() { mCount = 0; }

void GhostList::fillFromGroup(s32 source, GhostGroup* group, s32 courseId, const bool* isNew) {
  if (mCount >= MAX_COUNT) {
    return;
  }
  for (int i = 0; i < group->getCount(); i++) {
    GhostData* ghost = group->get(i);
    if (ghost == nullptr || !ghost->isValid() || ghost->mType == GHOST_NONE) {
      continue;
    }
    if (courseId != -1 && courseId != ghost->getCourseId()) {
      continue;
    }
    if (source == GhostManager::SOURCE_EASY_STAFF) {
      if (isFastStaffGhostUnlocked((CourseId)ghost->getCourseId()) != 1) {
        continue;
      }
    } else if (source == GhostManager::SOURCE_EXPERT_STAFF) {
      if (isFastStaffGhostUnlocked((CourseId)ghost->getCourseId()) != 2) {
        continue;
      }
    }
    mEntries[mCount].mData = ghost;
    mEntries[mCount].mSource = source;
    mEntries[mCount].mIndex = i;
    mEntries[mCount].mIsNew = isNew != nullptr && isNew[i] == true;
    if (++mCount >= MAX_COUNT) {
      return;
    }
  }
}

void GhostList::sort() { qsort(mEntries, mCount, sizeof(GhostListEntry), compareEntries); }

static inline s32 toMilliseconds(const System::Time& time) {
  return (time.mMinutes * 60 + time.mSeconds) * 1000 + time.mMilliseconds;
}

int GhostList::compareEntries(const void* entry0, const void* entry1) {
  const GhostListEntry* a = static_cast<const GhostListEntry*>(entry0);
  const GhostListEntry* b = static_cast<const GhostListEntry*>(entry1);
  if (a->mIsNew != b->mIsNew) {
    return a->mIsNew == true ? -1 : 1;
  }
  s32 trackA = SectionParams::courseIdToTrackIdx((CourseId)a->mData->getCourseId());
  s32 trackB = SectionParams::courseIdToTrackIdx((CourseId)b->mData->getCourseId());
  if (trackA != trackB) {
    return trackA - trackB;
  }
  return toMilliseconds(b->mData->mRaceTime) - toMilliseconds(a->mData->mRaceTime);
}

const GhostData* GhostList::getGhostData(s32 idx) const {
  if (idx >= 0 && idx < mCount) {
    return mEntries[idx].mData;
  }
  return nullptr;
}

bool GhostList::isNew(s32 idx) const {
  if (idx >= 0 && idx < mCount) {
    return mEntries[idx].mIsNew;
  }
  return false;
}

bool GhostList::hasNewGhost() const {
  for (int i = 0; i < mCount; i++) {
    if (mEntries[i].mIsNew) {
      return true;
    }
  }
  return false;
}

void GhostList::setSectionParamsGhostValues(s32 idx) const {
  if (idx < 0) {
    return;
  }
  if (idx >= mCount) {
    return;
  }
  const GhostListEntry& entry = mEntries[idx];
  SectionMgr::sInstance->mSectionParams->mGhostType = (GhostType)entry.mData->mType;
  SectionMgr::sInstance->mSectionParams->mCourseId = (CourseId)entry.mData->getCourseId();
  switch (entry.mSource) {
  case GhostManager::SOURCE_LICENSE_0:
  case GhostManager::SOURCE_LICENSE_1:
  case GhostManager::SOURCE_LICENSE_2:
  case GhostManager::SOURCE_LICENSE_3:
    SectionMgr::sInstance->mSectionParams->mLicenseId = entry.mSource;
    break;
  case GhostManager::SOURCE_DOWNLOADED:
    SectionMgr::sInstance->mSectionParams->mLicenseId =
        SaveDataManager::spInstance->getCurrentLicenseId();
    break;
  }
}

void GhostList::eraseEntry(s32 idx) {
  GhostListEntry* entry = &mEntries[idx];
  mGhostManager->eraseGhost(entry->mSource, entry->mIndex);
  for (; idx < mCount - 1; idx++) {
    entry[0] = entry[1];
    entry++;
  }
  mCount--;
}

} // namespace UI
