#include <system/SaveDataManager.hpp>

#include <stddef.h>

#include <host_system/SystemManager.hpp>
#include <system/InitScene.hpp>

extern "C" {
int __fpclassifyf(f32 val);
u32 NETCalcCRC32(const void* data, u32 size);
s32 getTrackIdForSlot(u8 slotId);
int snprintf(char* s, size_t n, const char* format, ...);
bool SystemManager_ripFromDisc3(const char* path, void* dest, u32* size);
s32 NandManager_checkSaveLength(void* manager, u32 size);
s32 NandManager_getBannerType(void* manager, u8* bannerType);
s32 NandManager_erase(void* manager, u32 size, bool _r5);
s32 NandManager_readSave(void* manager, void* dest, u32 size, u32 offset,
                         bool _r7);
s32 NandManager_writeSave(void* manager, const void* data, u32 size, u32 offset,
                          bool _r7);
void FriendMgr_readDataFromRKSYS(void* _r3);
bool SystemManager_getCountry(System::SystemManager* systemManager, u32* location,
                 bool isShared);
bool getLatitude(System::SystemManager* systemManager, u16* longitude,
                 bool isShared);
bool SystemManager_getLatitude(System::SystemManager* systemManager, u16* latitude,
                 bool isShared);

extern void* lbl_1_bss_40; // NandManager instance
extern void* lbl_1_bss_4A30;
}

namespace System {

static const u32 MAX_COUNT = 99999;
static const u32 MAX_U16_COUNT = 0xffff;

#define MAX_DISTANCE 1000000000.0f
#define MAX_PERCENTAGE 100.0f

static inline f32 clampDistance(f32 val) {
  return val < 0.0f ? 0.0f : val < MAX_DISTANCE ? val : MAX_DISTANCE;
}

enum { FP_NORMAL = 4 };

static inline EGG::Heap* getHeap() {
  return InitScene::spInstance->mHeapCollection
      .mpHeaps[HeapCollection::HEAP_ID_MEM2];
}

inline s32 SaveDataManager::writeRawGhostFile() {
  return NandManager_writeSave(lbl_1_bss_40, mRawGhostFile,
                               sizeof(RawGhostFile), mGhostOffset, true);
}

// Small functions that copy one value between the save file and a license. The compiler puts them
// after the function that uses them first, together with the helpers that they need themselves.

inline void RawSave::readMiiName(wchar_t* dest, u32 licenseId) const {
  memset(dest, 0, sizeof(wchar_t) * (License::MII_NAME_LENGTH + 1));
  memcpy(dest, mLicenses[licenseId].mMiiName,
         sizeof(mLicenses[licenseId].mMiiName));
  dest[License::MII_NAME_LENGTH] = L'\0';
}

inline wchar_t* License::getMiiName() { return mMiiName.chars; }

inline void RawSave::readMiiId(MiiId* dest, u32 licenseId) const {
  *dest = mLicenses[licenseId].mMiiId;
}

inline void License::setMiiId(const MiiId& miiId) { mMiiId = miiId; }

inline void RawSave::readDwcUserData(DwcUserData* dest, u32 licenseId) const {
  *dest = mLicenses[licenseId].mDwcUserData;
}

inline void License::setDwcUserData(const DwcUserData& userData) {
  mDwcUserData = userData;
}

inline void RawSave::readFriends(Friends* dest, u32 licenseId) const {
  memcpy(&dest->mData, mLicenses[licenseId].mFriends, sizeof(dest->mData));
}

inline Friends* License::getFriends() { return &mFriends; }

inline void RawSave::readCup(License::Cup* dest, u32 licenseId, u32 engineClass,
                      u32 cupId) const {
  getLicense(licenseId)->readCup(dest, engineClass, cupId);
}

inline License::Cup* License::getCup(u32 engineClass, u32 cupId) {
  return &mCups[engineClass][cupId];
}

inline void RawSave::readLeaderboardEntry(License::LeaderboardEntry* dest,
                                   u32 licenseId, u32 rank,
                                   u32 slotId) const {
  getLicense(licenseId)->readLeaderboardEntry(dest, rank, slotId);
}

inline License::LeaderboardEntry* License::getLeaderboardEntry(u32 rank,
                                                        u32 slotId) {
  return &mLeaderboards[rank][slotId];
}

inline void RawSave::readUnk55c0(License::Unk5920* dest, u32 licenseId,
                          u32 idx) const {
  getLicense(licenseId)->readUnk55c0(dest, idx);
}

inline License::Unk5920* License::getUnk5920(u8 idx) { return &m_5920[idx]; }

inline void RawSave::readUnlockFlags(UnlockFlags* dest, u32 licenseId) const {
  dest->mFlags = mLicenses[licenseId].mUnlockFlags;
}

inline void License::setUnlockFlags(const UnlockFlags& unlockFlags) {
  mUnlockFlags = unlockFlags;
}

inline void RawSave::readPbGhostFlags(u32* dest, u32 licenseId) const {
  *dest = mLicenses[licenseId].mPbGhostFlags;
}

inline void License::setPbGhostFlags(u32 flags) { mPbGhostFlags = flags; }

inline void RawSave::readDownloadedGhostFlags(u32* dest, u32 licenseId) const {
  *dest = mLicenses[licenseId].mDownloadedGhostFlags;
}

inline void License::setDownloadedGhostFlags(u32 flags) {
  mDownloadedGhostFlags = flags;
}

inline void License::setHasCompetitionGhost(bool hasGhost) {
  mHasCompetitionGhost = hasGhost;
}

inline bool RawSave::readHasCompetitionGhost(u32 licenseId) const {
  return mLicenses[licenseId].mHasCompetitionGhost;
}

inline void RawSave::readStaffGhostFlags(License::StaffGhostFlags* dest,
                                  u32 licenseId, u32 difficulty) const {
  *dest = mLicenses[licenseId].mStaffGhostFlags[difficulty];
}

inline void License::setStaffGhostFlags(const StaffGhostFlags& flags,
                                 u32 difficulty) {
  mStaffGhostFlags[difficulty] = flags;
}

inline void License::setUnk9398(bool val) { m_9398 = val; }

inline bool RawSave::readUnk1bc31(u32 licenseId) const {
  return mLicenses[licenseId].m_1bc_31;
}

inline void RawSave::readVr(Rating* dest, u32 licenseId) const {
  dest->setPoints(mLicenses[licenseId].mVr);
}

inline void License::setVr(const Rating& vr) { mVr = vr; }

inline void RawSave::readBr(Rating* dest, u32 licenseId) const {
  dest->setPoints(mLicenses[licenseId].mBr);
}

inline void License::setBr(const Rating& br) { mBr = br; }

inline void License::setOfflineVsWins(u32 val) {
  if (val > MAX_COUNT) {
    val = MAX_COUNT;
  }
  mOfflineVsWins = val;
}

inline u32 RawSave::readOfflineVsWins(u32 licenseId) const {
  return mLicenses[licenseId].mOfflineVsWins;
}

inline void License::setOfflineVsLosses(u32 val) {
  if (val > MAX_COUNT) {
    val = MAX_COUNT;
  }
  mOfflineVsLosses = val;
}

inline u32 RawSave::readOfflineVsLosses(u32 licenseId) const {
  return mLicenses[licenseId].mOfflineVsLosses;
}

inline void License::setOfflineBattleWins(u32 val) {
  if (val > MAX_COUNT) {
    val = MAX_COUNT;
  }
  mOfflineBattleWins = val;
}

inline u32 RawSave::readOfflineBattleWins(u32 licenseId) const {
  return mLicenses[licenseId].mOfflineBattleWins;
}

inline void License::setOfflineBattleLosses(u32 val) {
  if (val > MAX_COUNT) {
    val = MAX_COUNT;
  }
  mOfflineBattleLosses = val;
}

inline u32 RawSave::readOfflineBattleLosses(u32 licenseId) const {
  return mLicenses[licenseId].mOfflineBattleLosses;
}

inline void License::setWifiVsWins(u32 val) {
  if (val > MAX_COUNT) {
    val = MAX_COUNT;
  }
  mWifiVsWins = val;
}

inline u32 RawSave::readWifiVsWins(u32 licenseId) const {
  return mLicenses[licenseId].mWifiVsWins;
}

inline void License::setWifiVsLosses(u32 val) {
  if (val > MAX_COUNT) {
    val = MAX_COUNT;
  }
  mWifiVsLosses = val;
}

inline u32 RawSave::readWifiVsLosses(u32 licenseId) const {
  return mLicenses[licenseId].mWifiVsLosses;
}

inline void License::setWifiBattleWins(u32 val) {
  if (val > MAX_COUNT) {
    val = MAX_COUNT;
  }
  mWifiBattleWins = val;
}

inline u32 RawSave::readWifiBattleWins(u32 licenseId) const {
  return mLicenses[licenseId].mWifiBattleWins;
}

inline void License::setWifiBattleLosses(u32 val) {
  if (val > MAX_COUNT) {
    val = MAX_COUNT;
  }
  mWifiBattleLosses = val;
}

inline u32 RawSave::readWifiBattleLosses(u32 licenseId) const {
  return mLicenses[licenseId].mWifiBattleLosses;
}

inline void License::setGhostRaceWins(u32 val) {
  if (val > MAX_COUNT) {
    val = MAX_COUNT;
  }
  mGhostRaceWins = val;
}

inline u32 RawSave::readGhostRaceWins(u32 licenseId) const {
  return mLicenses[licenseId].mGhostRaceWins;
}

inline void License::setGhostRaceLosses(u32 val) {
  if (val > MAX_COUNT) {
    val = MAX_COUNT;
  }
  mGhostRaceLosses = val;
}

inline u32 RawSave::readGhostRaceLosses(u32 licenseId) const {
  return mLicenses[licenseId].mGhostRaceLosses;
}

inline void License::setRaceCount(u32 val) {
  mRaceCount = val < MAX_COUNT ? val : MAX_COUNT;
}

inline u32 RawSave::readRaceCount(u32 licenseId) const {
  return mLicenses[licenseId].mRaceCount;
}

inline void License::setBattleCount(u32 val) {
  mBattleCount = val < MAX_COUNT ? val : MAX_COUNT;
}

inline u32 RawSave::readBattleCount(u32 licenseId) const {
  return mLicenses[licenseId].mBattleCount;
}

inline void License::setWheelRaceCount(u32 val) {
  mWheelRaceCount = val < MAX_COUNT ? val : MAX_COUNT;
}

inline u32 RawSave::readWheelRaceCount(u32 licenseId) const {
  return mLicenses[licenseId].mWheelRaceCount;
}

inline void License::setWheelBattleCount(u32 val) {
  mWheelBattleCount = val < MAX_COUNT ? val : MAX_COUNT;
}

inline u32 RawSave::readWheelBattleCount(u32 licenseId) const {
  return mLicenses[licenseId].mWheelBattleCount;
}

inline f32 RawSave::readDistance(u32 licenseId) const {
  return mLicenses[licenseId].mDistance;
}

inline void License::setDistance(f32 val) {
  mDistance = clampDistance(val);
}

inline void License::setSentChallengeCount(u32 val) {
  mSentChallengeCount = val < MAX_COUNT ? val : MAX_COUNT;
}

inline u32 RawSave::readSentChallengeCount(u32 licenseId) const {
  return mLicenses[licenseId].mSentChallengeCount;
}

inline void License::setReceivedChallengeCount(u32 val) {
  mReceivedChallengeCount = val < MAX_COUNT ? val : MAX_COUNT;
}

inline u32 RawSave::readReceivedChallengeCount(u32 licenseId) const {
  return mLicenses[licenseId].mReceivedChallengeCount;
}

inline void License::setDeliveredHitCount(u32 val) {
  mDeliveredHitCount = val < MAX_COUNT ? val : MAX_COUNT;
}

inline u32 RawSave::readDeliveredHitCount(u32 licenseId) const {
  return mLicenses[licenseId].mDeliveredHitCount;
}

inline void License::setReceivedHitCount(u32 val) {
  mReceivedHitCount = val < MAX_COUNT ? val : MAX_COUNT;
}

inline u32 RawSave::readReceivedHitCount(u32 licenseId) const {
  return mLicenses[licenseId].mReceivedHitCount;
}

inline void License::setTrickCount(u32 val) {
  mTrickCount = val < MAX_COUNT ? val : MAX_COUNT;
}

inline u32 RawSave::readTrickCount(u32 licenseId) const {
  return mLicenses[licenseId].mTrickCount;
}

inline void License::setFirstPlaceCount(u32 val) {
  mFirstPlaceCount = val < MAX_COUNT ? val : MAX_COUNT;
}

inline u32 RawSave::readFirstPlaceCount(u32 licenseId) const {
  return mLicenses[licenseId].mFirstPlaceCount;
}

inline f32 RawSave::readFirstPlaceDistance(u32 licenseId) const {
  return mLicenses[licenseId].mFirstPlaceDistance;
}

inline void License::setFirstPlaceDistance(f32 val) {
  mFirstPlaceDistance = clampDistance(val);
}

inline f32 RawSave::readVsDistance(u32 licenseId) const {
  return mLicenses[licenseId].mVsDistance;
}

inline void License::setVsDistance(f32 val) {
  mVsDistance = clampDistance(val);
}

inline void License::setCompetitionCount(u32 val) {
  mCompetitionCount = val < MAX_U16_COUNT ? val : MAX_U16_COUNT;
}

inline u16 RawSave::readCompetitionCount(u32 licenseId) const {
  return mLicenses[licenseId].mCompetitionCount;
}

inline void License::setCharacterRaceCount(u32 characterId, u32 val) {
  mCharacterRaceCounts[characterId] = val < MAX_U16_COUNT ? val : MAX_U16_COUNT;
}

inline u16 RawSave::readCharacterRaceCount(u16 characterId, u32 licenseId) const {
  return mLicenses[licenseId].mCharacterRaceCounts[characterId];
}

inline void License::setVehicleRaceCount(u32 vehicleId, u32 val) {
  mVehicleRaceCounts[vehicleId] = val < MAX_U16_COUNT ? val : MAX_U16_COUNT;
}

inline u16 RawSave::readVehicleRaceCount(u16 vehicleId, u32 licenseId) const {
  return mLicenses[licenseId].mVehicleRaceCounts[vehicleId];
}

inline void License::setCourseRaceCount(u32 courseId, u32 val) {
  mCourseRaceCounts[courseId] = val < MAX_U16_COUNT ? val : MAX_U16_COUNT;
}

inline u16 RawSave::readCourseRaceCount(u16 courseId, u32 licenseId) const {
  return mLicenses[licenseId].mCourseRaceCounts[courseId];
}

inline void License::setArenaBattleCount(u32 courseId, u32 val) {
  mCourseRaceCounts[courseId] = val < MAX_U16_COUNT ? val : MAX_U16_COUNT;
}

inline u16 RawSave::readArenaBattleCount(u16 arenaId, u32 licenseId) const {
  return mLicenses[licenseId].mArenaBattleCounts[arenaId];
}

inline void License::setUnk9024(u32 val, u8 idx0, u8 idx1) {
  m_9024[idx0][idx1] = val;
}

inline u32 RawSave::readUnk55f0(u32 licenseId, u8 idx0, u32 idx1) const {
  return mLicenses[licenseId].readUnk55f0(idx0, idx1);
}

inline void License::setDriftType(u32 driftType) { mDriftType = driftType; }

inline u32 RawSave::readDriftType(u32 licenseId) const {
  return mLicenses[licenseId].mDriftType;
}

inline void License::setEngineClass(u32 ruleset, u32 engineClass) {
  mEngineClasses[ruleset] = engineClass;
}

inline u32 RawSave::readEngineClass(u32 ruleset, u32 licenseId) const {
  return mLicenses[licenseId].mRules[ruleset].mEngineClass;
}

inline void License::setCpuDifficulty(u32 ruleset, u32 cpuDifficulty) {
  mCpuDifficulties[ruleset] = cpuDifficulty;
}

inline u32 RawSave::readCpuDifficulty(u32 ruleset, u32 licenseId) const {
  return mLicenses[licenseId].mRules[ruleset].mCpuDifficulty;
}

inline void License::setVehicleClass(u32 ruleset, u32 vehicleClass) {
  mVehicleClasses[ruleset] = vehicleClass;
}

inline u32 RawSave::readVehicleClass(u32 ruleset, u32 licenseId) const {
  return mLicenses[licenseId].mRules[ruleset].mVehicleClass;
}

inline void License::setCourseSelection(u32 ruleset, u32 courseSelection) {
  mCourseSelections[ruleset] = courseSelection;
}

inline u32 RawSave::readCourseSelection(u32 ruleset, u32 licenseId) const {
  return mLicenses[licenseId].mRules[ruleset].mCourseSelection;
}

inline void License::setItemFrequency(u32 ruleset, u32 itemFrequency) {
  mItemFrequencies[ruleset] = itemFrequency;
}

inline u32 RawSave::readItemFrequency(u32 ruleset, u32 licenseId) const {
  return mLicenses[licenseId].mRules[ruleset].mItemFrequency;
}

inline void License::setRoundCount(u32 ruleset, u32 roundCount) {
  mRoundCounts[ruleset] = roundCount;
}

inline u32 RawSave::readRoundCount(u32 ruleset, u32 licenseId) const {
  return mLicenses[licenseId].mRules[ruleset].mRoundCount;
}

inline void RawSave::readUnk5630(License::Unk9188* dest, u16 idx,
                          u32 licenseId) const {
  getLicense(licenseId)->readUnk5630(dest, idx);
}

inline void License::setUnk9188(Unk9188* src, u16 idx) {
  m_9188[idx] = *src;
}

inline bool RawSave::readUnk1bc(Time* dest, u32* _1bc_1, u32 licenseId) {
  return mLicenses[licenseId].readUnk1bc(dest, _1bc_1);
}

inline void License::setUnk9250(const Time& time, u32 _925c) {
  m_9250 = time;
  m_925c = _925c;
}

inline void RawSave::readDate(u8* year, u8* month, u8* day, u32 licenseId) const {
  const RawLicense& license = mLicenses[licenseId];
  if (license.mMonth != 0 && license.mMonth < 13 && license.mDay != 0 &&
      license.mDay < 32 && license.mYear < 100) {
    *year = license.mYear;
    *month = license.mMonth;
    *day = license.mDay;
  } else {
    *year = 7;
    *month = 1;
    *day = 1;
  }
}

inline void License::setDate(const Date& date) { mDate = date; }

inline u8 RawSave::readUnk5680(int idx, u32 licenseId) const {
  const RawLicense& license = mLicenses[licenseId];
  switch (idx) {
  case 0:
    return license.m_5680_16;
  case 1:
    return license.m_5680_21;
  case 2:
    return license.m_5680_26;
  }
  return 0;
}

inline void License::setUnk93ea(u32 idx, u8 val) { m_93ea[idx] = val; }

inline void RawSave::readMii(RawMii* dest, u32 licenseId) const {
  *dest = mLicenses[licenseId].mMii;
}

inline void License::setMii(const RawMii& mii) { mMii = mii; }

inline bool RawSave::readUnk5680_31(u32 licenseId) const {
  return mLicenses[licenseId].m_5680_31;
}


inline bool License::isValid() const { return mIsValid; }

inline void RawSave::writeMiiName(const wchar_t* miiName, u32 licenseId) {
  memcpy(mLicenses[licenseId].mMiiName, miiName,
         sizeof(mLicenses[licenseId].mMiiName));
}

inline const wchar_t* License::getMiiName() const { return mMiiName.chars; }

inline void RawSave::writeMiiId(const MiiId& miiId, u32 licenseId) {
  mLicenses[licenseId].mMiiId = miiId;
}

inline const MiiId& License::getMiiId() const { return mMiiId; }

inline void RawSave::writeDwcUserData(const DwcUserData& userData, u32 licenseId) {
  mLicenses[licenseId].mDwcUserData = userData;
}

inline const DwcUserData& License::getDwcUserData() const { return mDwcUserData; }

inline void RawSave::writeFriends(const Friends& friends, u32 licenseId) {
  memcpy(mLicenses[licenseId].mFriends, &friends.mData, sizeof(friends.mData));
}

inline const Friends& License::getFriends() const { return mFriends; }

inline void RawSave::writeCup(const License::Cup& cup, u32 licenseId,
                       u32 engineClass, u32 cupId) {
  getLicense(licenseId)->writeCup(cup, engineClass, cupId);
}

inline const License::Cup& License::getCup(s32 engineClass, s32 cupId) const {
  return mCups[engineClass][cupId];
}

inline void RawSave::writeLeaderboardEntry(const License::LeaderboardEntry& entry,
                                    u32 licenseId, u32 rank, u32 slotId) {
  getLicense(licenseId)->writeLeaderboardEntry(entry, rank, slotId);
}

inline const License::LeaderboardEntry&
License::getLeaderboardEntry(u32 rank, u32 slotId) const {
  return mLeaderboards[rank][slotId];
}

inline void RawSave::writeUnk55c0(const License::Unk5920& src, u32 licenseId,
                           u32 idx) {
  getLicense(licenseId)->writeUnk55c0(src, idx);
}

inline const License::Unk5920& License::getUnk5920(u32 idx) const {
  return m_5920[idx];
}

inline void RawSave::writeUnlockFlags(const UnlockFlags& unlockFlags, u32 licenseId) {
  mLicenses[licenseId].mUnlockFlags = unlockFlags.mFlags;
}

inline const UnlockFlags& License::getUnlockFlags() const { return mUnlockFlags; }

inline void RawSave::writePbGhostFlags(u32 flags, u32 licenseId) {
  mLicenses[licenseId].mPbGhostFlags = flags;
}

inline u32 License::getPbGhostFlags() const { return mPbGhostFlags; }

inline void RawSave::writeDownloadedGhostFlags(u32 flags, u32 licenseId) {
  mLicenses[licenseId].mDownloadedGhostFlags = flags;
}

inline u32 License::getDownloadedGhostFlags() const { return mDownloadedGhostFlags; }

inline void RawSave::writeHasCompetitionGhost(bool hasGhost, u32 licenseId) {
  mLicenses[licenseId].mHasCompetitionGhost = hasGhost;
}

inline bool License::getHasCompetitionGhost() const { return mHasCompetitionGhost; }

inline void RawSave::writeUnk1bc31(bool val, u32 licenseId) {
  mLicenses[licenseId].m_1bc_31 = val;
}

inline bool License::getUnk9398() const { return m_9398; }

inline void RawSave::writeVr(const Rating& vr, u32 licenseId) {
  mLicenses[licenseId].mVr = vr.getPoints();
}


inline void RawSave::writeBr(const Rating& br, u32 licenseId) {
  mLicenses[licenseId].mBr = br.getPoints();
}


inline void RawSave::writeOfflineVsWins(u32 val, u32 licenseId) {
  mLicenses[licenseId].mOfflineVsWins = val;
}

inline u32 License::getOfflineVsWins() const { return mOfflineVsWins; }

inline void RawSave::writeOfflineVsLosses(u32 val, u32 licenseId) {
  mLicenses[licenseId].mOfflineVsLosses = val;
}

inline u32 License::getOfflineVsLosses() const { return mOfflineVsLosses; }

inline void RawSave::writeOfflineBattleWins(u32 val, u32 licenseId) {
  mLicenses[licenseId].mOfflineBattleWins = val;
}

inline u32 License::getOfflineBattleWins() const { return mOfflineBattleWins; }

inline void RawSave::writeOfflineBattleLosses(u32 val, u32 licenseId) {
  mLicenses[licenseId].mOfflineBattleLosses = val;
}

inline u32 License::getOfflineBattleLosses() const { return mOfflineBattleLosses; }

inline void RawSave::writeWifiVsWins(u32 val, u32 licenseId) {
  mLicenses[licenseId].mWifiVsWins = val;
}

inline u32 License::getWifiVsWins() const { return mWifiVsWins; }

inline void RawSave::writeWifiVsLosses(u32 val, u32 licenseId) {
  mLicenses[licenseId].mWifiVsLosses = val;
}

inline u32 License::getWifiVsLosses() const { return mWifiVsLosses; }

inline void RawSave::writeWifiBattleWins(u32 val, u32 licenseId) {
  mLicenses[licenseId].mWifiBattleWins = val;
}

inline u32 License::getWifiBattleWins() const { return mWifiBattleWins; }

inline void RawSave::writeWifiBattleLosses(u32 val, u32 licenseId) {
  mLicenses[licenseId].mWifiBattleLosses = val;
}

inline u32 License::getWifiBattleLosses() const { return mWifiBattleLosses; }

inline void RawSave::writeGhostRaceWins(u32 val, u32 licenseId) {
  mLicenses[licenseId].mGhostRaceWins = val;
}

inline u32 License::getGhostRaceWins() const { return mGhostRaceWins; }

inline void RawSave::writeGhostRaceLosses(u32 val, u32 licenseId) {
  mLicenses[licenseId].mGhostRaceLosses = val;
}

inline u32 License::getGhostRaceLosses() const { return mGhostRaceLosses; }

inline void RawSave::writeRaceCount(u32 val, u32 licenseId) {
  mLicenses[licenseId].mRaceCount = val;
}

inline u32 License::getRaceCount() const {
  return mRaceCount < MAX_COUNT ? mRaceCount : MAX_COUNT;
}

inline void RawSave::writeBattleCount(u32 val, u32 licenseId) {
  mLicenses[licenseId].mBattleCount = val;
}

inline u32 License::getBattleCount() const {
  return mBattleCount < MAX_COUNT ? mBattleCount : MAX_COUNT;
}

inline void RawSave::writeWheelRaceCount(u32 val, u32 licenseId) {
  mLicenses[licenseId].mWheelRaceCount = val;
}

inline u32 License::getWheelRaceCount() const {
  return mWheelRaceCount < MAX_COUNT ? mWheelRaceCount : MAX_COUNT;
}

inline void RawSave::writeWheelBattleCount(u32 val, u32 licenseId) {
  mLicenses[licenseId].mWheelBattleCount = val;
}

inline u32 License::getWheelBattleCount() const {
  return mWheelBattleCount < MAX_COUNT ? mWheelBattleCount : MAX_COUNT;
}

inline void RawSave::writeDistance(f32 val, u32 licenseId) {
  mLicenses[licenseId].mDistance = val;
}

inline f32 License::getDistance() const {
  return mDistance < MAX_DISTANCE ? mDistance : MAX_DISTANCE;
}

inline void RawSave::writeSentChallengeCount(u32 val, u32 licenseId) {
  mLicenses[licenseId].mSentChallengeCount = val;
}

inline u32 License::getSentChallengeCount() const {
  return mSentChallengeCount < MAX_COUNT ? mSentChallengeCount : MAX_COUNT;
}

inline void RawSave::writeReceivedChallengeCount(u32 val, u32 licenseId) {
  mLicenses[licenseId].mReceivedChallengeCount = val;
}

inline u32 License::getReceivedChallengeCount() const {
  return mReceivedChallengeCount < MAX_COUNT ? mReceivedChallengeCount : MAX_COUNT;
}

inline void RawSave::writeDeliveredHitCount(u32 val, u32 licenseId) {
  mLicenses[licenseId].mDeliveredHitCount = val;
}

inline u32 License::getDeliveredHitCount() const {
  return mDeliveredHitCount < MAX_COUNT ? mDeliveredHitCount : MAX_COUNT;
}

inline void RawSave::writeReceivedHitCount(u32 val, u32 licenseId) {
  mLicenses[licenseId].mReceivedHitCount = val;
}

inline u32 License::getReceivedHitCount() const {
  return mReceivedHitCount < MAX_COUNT ? mReceivedHitCount : MAX_COUNT;
}

inline void RawSave::writeTrickCount(u32 val, u32 licenseId) {
  mLicenses[licenseId].mTrickCount = val;
}

inline u32 License::getTrickCount() const {
  return mTrickCount < MAX_COUNT ? mTrickCount : MAX_COUNT;
}

inline void RawSave::writeFirstPlaceCount(u32 val, u32 licenseId) {
  mLicenses[licenseId].mFirstPlaceCount = val;
}

inline u32 License::getFirstPlaceCount() const {
  return mFirstPlaceCount < MAX_COUNT ? mFirstPlaceCount : MAX_COUNT;
}

inline void RawSave::writeFirstPlaceDistance(f32 val, u32 licenseId) {
  mLicenses[licenseId].mFirstPlaceDistance = val;
}

inline f32 License::getFirstPlaceDistance() const {
  return mFirstPlaceDistance < MAX_DISTANCE ? mFirstPlaceDistance : MAX_DISTANCE;
}

inline void RawSave::writeVsDistance(f32 val, u32 licenseId) {
  mLicenses[licenseId].mVsDistance = val;
}

inline f32 License::getVsDistance() const {
  return mVsDistance < MAX_DISTANCE ? mVsDistance : MAX_DISTANCE;
}

inline void RawSave::writeCompetitionCount(u16 val, u32 licenseId) {
  mLicenses[licenseId].mCompetitionCount = val;
}

inline u16 License::getCompetitionCount() const {
  return mCompetitionCount < MAX_U16_COUNT ? mCompetitionCount : MAX_U16_COUNT;
}

inline void RawSave::writeCharacterRaceCount(u16 characterId, u16 val,
                                   u32 licenseId) {
  mLicenses[licenseId].mCharacterRaceCounts[characterId] = val;
}

inline u16 License::getCharacterRaceCount(u32 characterId) const {
  return mCharacterRaceCounts[characterId] < MAX_U16_COUNT ? mCharacterRaceCounts[characterId]
      : MAX_U16_COUNT;
}

inline void RawSave::writeVehicleRaceCount(u16 vehicleId, u16 val,
                                   u32 licenseId) {
  mLicenses[licenseId].mVehicleRaceCounts[vehicleId] = val;
}

inline u16 License::getVehicleRaceCount(u32 vehicleId) const {
  return mVehicleRaceCounts[vehicleId] < MAX_U16_COUNT ? mVehicleRaceCounts[vehicleId]
      : MAX_U16_COUNT;
}

inline void RawSave::writeCourseRaceCount(u16 courseId, u16 val,
                                   u32 licenseId) {
  mLicenses[licenseId].mCourseRaceCounts[courseId] = val;
}

inline u16 License::getCourseRaceCount(u32 courseId) const {
  return mCourseRaceCounts[courseId] < MAX_U16_COUNT ? mCourseRaceCounts[courseId]
      : MAX_U16_COUNT;
}

inline void RawSave::writeArenaBattleCount(u16 arenaId, u16 val,
                                   u32 licenseId) {
  mLicenses[licenseId].mArenaBattleCounts[arenaId] = val;
}

inline void RawSave::writeUnk55f0(u32 licenseId, u32 val, u8 idx0, u32 idx1) {
  mLicenses[licenseId].writeUnk55f0(val, idx0, idx1);
}

inline u32 License::getUnk9024(u8 idx0, u8 idx1) const {
  return m_9024[idx0][idx1];
}

inline void RawSave::writeStaffGhostFlags(const License::StaffGhostFlags& flags,
                                   u32 licenseId, u32 difficulty) {
  mLicenses[licenseId].mStaffGhostFlags[difficulty] = flags;
}

inline const License::StaffGhostFlags&
License::getStaffGhostFlags(u32 difficulty) const {
  return mStaffGhostFlags[difficulty];
}

inline void RawSave::writeDriftType(u32 driftType, u32 licenseId) {
  mLicenses[licenseId].mDriftType = driftType;
}

inline u32 License::getDriftType() const { return mDriftType; }

inline void RawSave::writeEngineClass(u32 ruleset, u32 engineClass, u32 licenseId) {
  mLicenses[licenseId].mRules[ruleset].mEngineClass = engineClass;
}

inline u32 License::getEngineClass(u32 ruleset) const {
  return mEngineClasses[ruleset];
}

inline void RawSave::writeCpuDifficulty(u32 ruleset, u32 cpuDifficulty, u32 licenseId) {
  mLicenses[licenseId].mRules[ruleset].mCpuDifficulty = cpuDifficulty;
}

inline u32 License::getCpuDifficulty(u32 ruleset) const {
  return mCpuDifficulties[ruleset];
}

inline void RawSave::writeVehicleClass(u32 ruleset, u32 vehicleClass, u32 licenseId) {
  mLicenses[licenseId].mRules[ruleset].mVehicleClass = vehicleClass;
}

inline u32 License::getVehicleClass(u32 ruleset) const {
  return mVehicleClasses[ruleset];
}

inline void RawSave::writeCourseSelection(u32 ruleset, u32 courseSelection, u32 licenseId) {
  mLicenses[licenseId].mRules[ruleset].mCourseSelection = courseSelection;
}

inline u32 License::getCourseSelection(u32 ruleset) const {
  return mCourseSelections[ruleset];
}

inline void RawSave::writeItemFrequency(u32 ruleset, u32 itemFrequency, u32 licenseId) {
  mLicenses[licenseId].mRules[ruleset].mItemFrequency = itemFrequency;
}

inline u32 License::getItemFrequency(u32 ruleset) const {
  return mItemFrequencies[ruleset];
}

inline void RawSave::writeRoundCount(u32 ruleset, u32 roundCount, u32 licenseId) {
  mLicenses[licenseId].mRules[ruleset].mRoundCount = roundCount;
}

inline u32 License::getRoundCount(u32 ruleset) const {
  return mRoundCounts[ruleset];
}

inline void RawSave::writeUnk5630(const License::Unk9188& src, u16 idx,
                           u32 licenseId) {
  getLicense(licenseId)->writeUnk5630(src, idx);
}

inline const License::Unk9188& License::getUnk9188(u16 idx) const {
  return m_9188[idx];
}

inline bool License::getUnk9250(Time* time, u32* _925c) const {
  if (m_9250.mIsValid) {
    *time = m_9250;
    *_925c = m_925c;
    return true;
  }
  return false;
}

inline void RawSave::writeUnk1bc(const Time& time, u32 _1bc_1, u32 licenseId) {
  RawLicense& license = mLicenses[licenseId];
  if (time.mIsValid) {
    license.m_1bc_1 = _1bc_1;
    license.m_1bc_minutes = time.getClampedMinutes();
    license.m_1bc_seconds = time.getClampedSeconds();
    license.m_1bc_milliseconds = time.getClampedMilliseconds();
    license.m_1bc_isValid = true;
  } else {
    license.m_1bc_isValid = false;
    license.m_1bc_1 = 0;
    license.m_1bc_minutes = 0;
    license.m_1bc_seconds = 0;
    license.m_1bc_milliseconds = 0;
  }
}

inline const Date& License::getDate() const { return mDate; }

inline void RawSave::writeDate(u8 year, u8 month, u8 day, u32 licenseId) {
  RawLicense& license = mLicenses[licenseId];
  if (year > 99) {
    year = 7;
  }
  if (month < 1 || month > 12) {
    month = 1;
  }
  if (day < 1 || day > 31) {
    day = 1;
  }
  license.mYear = year;
  license.mMonth = month;
  license.mDay = day;
}

inline u8 License::getUnk93ea(u32 idx) const { return m_93ea[idx]; }

inline void RawSave::writeUnk5680(int idx, u8 val, u32 licenseId) {
  RawLicense& license = mLicenses[licenseId];
  switch (idx) {
  case 0:
    license.m_5680_16 = val;
    break;
  case 1:
    license.m_5680_21 = val;
    break;
  case 2:
    license.m_5680_26 = val;
    break;
  }
}

inline void RawSave::writeMii(const RawMii& mii, u32 licenseId) {
  mLicenses[licenseId].mMii = mii;
}

inline const RawMii& License::getMii() const { return mMii; }

inline void RawSave::writeUnk5680_31(bool val, u32 licenseId) {
  mLicenses[licenseId].m_5680_31 = val;
}

inline bool License::getUnk9399() const { return m_9399; }

inline void RawSave::writeMagic(u32 licenseId) {
  mLicenses[licenseId].mMagic = RawLicense::MAGIC;
}


} // namespace System

template <>
EGG::TDisposer<System::SaveDataManager>::~TDisposer() {
  System::SaveDataManager::destroyInstance();
}

namespace System {

SaveDataManager* SaveDataManager::createInstance() {
  if (spInstance == nullptr) {
    spInstance = new SaveDataManager();
  }
  return spInstance;
}

void SaveDataManager::destroyInstance() {
  if (spInstance == nullptr) {
    return;
  }
  SaveDataManager* instance = spInstance;
  spInstance = nullptr;
  delete instance;
}

SaveDataManager::SaveDataManager()
    : mBannerType(0), mIsBusy(false),
      mResult(0) {
  mTaskThread =
      EGG::TaskThread::create(2, 20, 0x10000, getHeap());
  mRaw = static_cast<RawSave*>(
      operator new(sizeof(RawSave), getHeap(), 0x20));
  RawGhostFile* rawGhostFile =
      new (getHeap(), 0x20) RawGhostFile;
  if (rawGhostFile != nullptr) {
    rawGhostFile->reset();
  }
  mRawGhostFile = rawGhostFile;
}

License::License() : mIsValid(false) {}

void License::setIsValid(bool isValid) { mIsValid = isValid; }

License::~License() {}

SaveDataManager::~SaveDataManager() {
  mTaskThread->destroy();
  mTaskThread = nullptr;
}

void SaveDataManager::resetSync() {
  // The constants of this file start with these two values, but no code reads 1.0f. They belong to
  // something here or above that the compiler removed.
  f32 unused0 = 0.0f;
  f32 unused1 = 1.0f;

  mIsBusy = false;
  mCanSave = false;
  mIsLoaded = false;
  mCurrentLicenseId = 0;
  mResult = 0;
  mRaw->reset();
}

//! Ghost id of the first ghost of each group, per license.
static const u32 FIRST_GHOST_IDS[] = {0, 32, 0, 0, 64, 65};

void SaveDataManager::request(EGG::TaskThread::TFunction task) {
  mIsBusy = true;
  mTaskThread->request(task, nullptr, nullptr);
}

void SaveDataManager::initTask(void*) { spInstance->init(); }

void SaveDataManager::init() {
  s32 result = NandManager_checkSaveLength(lbl_1_bss_40, 0x2bc000);
  if (result == 0) {
    result = NandManager_readSave(lbl_1_bss_40, mRaw, sizeof(RawSave), 0, true);
  }

  if (result != 0) {
    mIsLoaded = false;
    mCanSave = false;
  } else if (mRaw->isCrcValid() && mRaw->isMagicValid()) {
    if (mRaw->isRegionValid()) {
      mIsLoaded = true;
      mCanSave = true;
    } else {
      mIsLoaded = false;
      result = 9;
      mCanSave = false;
    }
  } else {
    mIsLoaded = false;
    result = 3;
    mCanSave = false;
  }

  readLicenses();
  mGlobalSave.mRaw = mRaw;
  mGlobalSave.m_00 = true;

  u8 bannerType = 0;
  if (NandManager_getBannerType(lbl_1_bss_40, &bannerType) == 0) {
    mBannerType = bannerType;
  } else {
    mBannerType = 0;
  }

  setResult(result);
}

void SaveDataManager::initAsync() { request(initTask); }

void SaveDataManager::saveLicensesTask(void*) { spInstance->saveLicenses(); }

s32 SaveDataManager::writeRaw() {
  mRaw->updateCrc();
  return NandManager_writeSave(lbl_1_bss_40, mRaw, sizeof(RawSave), 0, true);
}

void SaveDataManager::saveLicenses() {
  setResult(writeRaw());
}

void SaveDataManager::writeLicenses() {
  for (u8 i = 0; i < LICENSE_COUNT; i++) {
    writeLicense(i, mLicenses[i]);
  }
}

void SaveDataManager::saveLicensesAsync() {
  if (!mCanSave) {
    setResult(0);
    return;
  }
  writeLicenses();
  request(saveLicensesTask);
}

void SaveDataManager::selectLicense(u32 licenseId) {
  if (mRaw->mLicenses[licenseId].isMagicValid()) {
    mCurrentLicenseId = licenseId;
    FriendMgr_readDataFromRKSYS(lbl_1_bss_4A30);
  }
}

bool SaveDataManager::checkLicenseMagic(u32 licenseId) const {
  return mRaw->mLicenses[licenseId].isMagicValid();
}

#pragma push
#pragma legacy_struct_alignment off
bool SaveDataManager::readLicense(u32 idx, License& license) {
  u32 licenseId = idx;
  if (checkLicenseMagic(licenseId)) {
  mRaw->readMiiName(license.getMiiName(), licenseId);

  MiiId miiId;
  mRaw->readMiiId(&miiId, licenseId);
  license.setMiiId(miiId);

  DwcUserData dwcUserData;
  mRaw->readDwcUserData(&dwcUserData, licenseId);
  license.setDwcUserData(dwcUserData);

  mRaw->readFriends(license.getFriends(), licenseId);

  int j;
  int i;
  for (i = 0; i < 4; i++) {
    for (j = 0; j < 8; j++) {
      mRaw->readCup(license.getCup(i, j), licenseId, i, j);
    }
  }

  u8 k;
  for (int i = 0; i < 6; i++) {
    for (k = 0; k < 32; k++) {
      mRaw->readLeaderboardEntry(license.getLeaderboardEntry(i, k), licenseId,
                                 i, k);
    }
  }

  for (int i = 0; i < 6; i++) {
    mRaw->readUnk55c0(license.getUnk5920(i), licenseId, i);
  }

  {
    UnlockFlags unlockFlags;
    mRaw->readUnlockFlags(&unlockFlags, licenseId);
    license.setUnlockFlags(unlockFlags);
  }

  u32 ghostFlags;
  mRaw->readPbGhostFlags(&ghostFlags, licenseId);
  license.setPbGhostFlags(ghostFlags);
  mRaw->readDownloadedGhostFlags(&ghostFlags, licenseId);
  license.setDownloadedGhostFlags(ghostFlags);
  license.setHasCompetitionGhost(mRaw->readHasCompetitionGhost(licenseId));

  for (int i = 0; i < 2; i++) {
    License::StaffGhostFlags staffGhostFlags;
    mRaw->readStaffGhostFlags(&staffGhostFlags, licenseId, i);
    license.setStaffGhostFlags(staffGhostFlags, i);
  }

  license.setUnk9398(mRaw->readUnk1bc31(licenseId));

  {
    Rating rating;
    mRaw->readVr(&rating, licenseId);
    license.setVr(rating);
    mRaw->readBr(&rating, licenseId);
    license.setBr(rating);
  }

  license.setOfflineVsWins(mRaw->readOfflineVsWins(licenseId));
  license.setOfflineVsLosses(mRaw->readOfflineVsLosses(licenseId));
  license.setOfflineBattleWins(mRaw->readOfflineBattleWins(licenseId));
  license.setOfflineBattleLosses(mRaw->readOfflineBattleLosses(licenseId));
  license.setWifiVsWins(mRaw->readWifiVsWins(licenseId));
  license.setWifiVsLosses(mRaw->readWifiVsLosses(licenseId));
  license.setWifiBattleWins(mRaw->readWifiBattleWins(licenseId));
  license.setWifiBattleLosses(mRaw->readWifiBattleLosses(licenseId));
  license.setGhostRaceWins(mRaw->readGhostRaceWins(licenseId));
  license.setGhostRaceLosses(mRaw->readGhostRaceLosses(licenseId));
  license.setRaceCount(mRaw->readRaceCount(licenseId));
  license.setBattleCount(mRaw->readBattleCount(licenseId));
  license.setWheelRaceCount(mRaw->readWheelRaceCount(licenseId));
  license.setWheelBattleCount(mRaw->readWheelBattleCount(licenseId));
  f32 distance = mRaw->readDistance(licenseId);
  if (__fpclassifyf(distance) != FP_NORMAL) {
    distance = 0.0f;
  }
  license.setDistance(distance);
  license.setSentChallengeCount(mRaw->readSentChallengeCount(licenseId));
  license.setReceivedChallengeCount(
      mRaw->readReceivedChallengeCount(licenseId));
  license.setDeliveredHitCount(mRaw->readDeliveredHitCount(licenseId));
  license.setReceivedHitCount(mRaw->readReceivedHitCount(licenseId));
  license.setTrickCount(mRaw->readTrickCount(licenseId));
  license.setFirstPlaceCount(mRaw->readFirstPlaceCount(licenseId));
  f32 firstPlaceDistance = mRaw->readFirstPlaceDistance(licenseId);
  if (__fpclassifyf(firstPlaceDistance) != FP_NORMAL) {
    firstPlaceDistance = 0.0f;
  }
  license.setFirstPlaceDistance(firstPlaceDistance);
  f32 vsDistance = mRaw->readVsDistance(licenseId);
  if (__fpclassifyf(vsDistance) != FP_NORMAL) {
    vsDistance = 0.0f;
  }
  license.setVsDistance(vsDistance);
  license.setCompetitionCount(mRaw->readCompetitionCount(licenseId));

  for (u16 i = 0; i < 25; i++) {
    license.setCharacterRaceCount(i,
                                  mRaw->readCharacterRaceCount(i, licenseId));
  }
  for (u16 i = 0; i < 36; i++) {
    license.setVehicleRaceCount(i, mRaw->readVehicleRaceCount(i, licenseId));
  }
  for (u16 i = 0; i < 32; i++) {
    license.setCourseRaceCount(i, mRaw->readCourseRaceCount(i, licenseId));
  }
  for (u16 i = 0; i < 10; i++) {
    license.setArenaBattleCount(i + 32,
                                mRaw->readArenaBattleCount(i, licenseId));
  }

  for (u8 i = 0; i < 8; i++) {
    for (u8 j = 0; j < 8; j++) {
      license.setUnk9024(mRaw->readUnk55f0(licenseId, i, j), i, j);
    }
  }

  license.setDriftType(mRaw->readDriftType(licenseId));

  for (u32 i = 0; i < 4; i++) {
    if (i == 0 || i == 2) {
      license.setEngineClass(i, mRaw->readEngineClass(i, licenseId));
    }
    license.setCpuDifficulty(i, mRaw->readCpuDifficulty(i, licenseId));
    license.setVehicleClass(i, mRaw->readVehicleClass(i, licenseId));
    license.setCourseSelection(i, mRaw->readCourseSelection(i, licenseId));
    license.setItemFrequency(i, mRaw->readItemFrequency(i, licenseId));
    license.setRoundCount(i, mRaw->readRoundCount(i, licenseId));
  }

  for (int i = 0; i < 10; i++) {
    License::Unk9188 unk9188;
    mRaw->readUnk5630(&unk9188, i, licenseId);
    license.setUnk9188(&unk9188, i);
  }

  {
    Time time(false);
    u32 _1bc_1 = 0;
    if (mRaw->readUnk1bc(&time, &_1bc_1, licenseId)) {
      license.setUnk9250(time, _1bc_1);
    } else {
      time.setIsValid(false);
      license.setUnk9250(time, _1bc_1);
    }
  }

  u8 year, month, day;
  mRaw->readDate(&year, &month, &day, licenseId);
  Date date(year, month, day);
  license.setDate(date);

  for (u8 i = 0; i < 3; i++) {
    u8 val = mRaw->readUnk5680(i, licenseId);
    license.setUnk93ea(i, val);
  }

  RawMii mii;
  mRaw->readMii(&mii, licenseId);
  license.setMii(mii);

  license.setUnk9399(mRaw->readUnk5680_31(licenseId));

  license.setIsValid(true);
  return true;
  }

  license.setIsValid(false);
  return false;
}
#pragma pop

void SaveDataManager::writeLicense(u32 licenseId, const License& license) {
  if (!license.isValid()) {
    return;
  }

  mRaw->writeMiiName(license.getMiiName(), licenseId);
  mRaw->writeMiiId(license.getMiiId(), licenseId);
  mRaw->writeDwcUserData(license.getDwcUserData(), licenseId);
  mRaw->writeFriends(license.getFriends(), licenseId);

  int j;
  for (int i = 0; i < 4; i++) {
    for (j = 0; j < 8; j++) {
      mRaw->writeCup(license.getCup(i, j), licenseId, i, j);
    }
  }

  u8 k;
  for (int i = 0; i < 6; i++) {
    for (k = 0; k < 32; k++) {
      mRaw->writeLeaderboardEntry(license.getLeaderboardEntry(i, k), licenseId,
                                  i, k);
    }
  }

  for (int i = 0; i < 6; i++) {
    mRaw->writeUnk55c0(license.getUnk5920(i), licenseId, i);
  }

  mRaw->writeUnlockFlags(license.getUnlockFlags(), licenseId);
  mRaw->writePbGhostFlags(license.getPbGhostFlags(), licenseId);
  mRaw->writeDownloadedGhostFlags(license.getDownloadedGhostFlags(), licenseId);
  mRaw->writeHasCompetitionGhost(license.getHasCompetitionGhost(), licenseId);
  mRaw->writeUnk1bc31(license.getUnk9398(), licenseId);
  mRaw->writeVr(license.getVr(), licenseId);
  mRaw->writeBr(license.getBr(), licenseId);
  mRaw->writeOfflineVsWins(license.getOfflineVsWins(), licenseId);
  mRaw->writeOfflineVsLosses(license.getOfflineVsLosses(), licenseId);
  mRaw->writeOfflineBattleWins(license.getOfflineBattleWins(), licenseId);
  mRaw->writeOfflineBattleLosses(license.getOfflineBattleLosses(), licenseId);
  mRaw->writeWifiVsWins(license.getWifiVsWins(), licenseId);
  mRaw->writeWifiVsLosses(license.getWifiVsLosses(), licenseId);
  mRaw->writeWifiBattleWins(license.getWifiBattleWins(), licenseId);
  mRaw->writeWifiBattleLosses(license.getWifiBattleLosses(), licenseId);
  mRaw->writeGhostRaceWins(license.getGhostRaceWins(), licenseId);
  mRaw->writeGhostRaceLosses(license.getGhostRaceLosses(), licenseId);
  mRaw->writeRaceCount(license.getRaceCount(), licenseId);
  mRaw->writeBattleCount(license.getBattleCount(), licenseId);
  mRaw->writeWheelRaceCount(license.getWheelRaceCount(), licenseId);
  mRaw->writeWheelBattleCount(license.getWheelBattleCount(), licenseId);
  mRaw->writeDistance(license.getDistance(), licenseId);
  mRaw->writeSentChallengeCount(license.getSentChallengeCount(), licenseId);
  mRaw->writeReceivedChallengeCount(
      license.getReceivedChallengeCount(), licenseId);
  mRaw->writeDeliveredHitCount(license.getDeliveredHitCount(), licenseId);
  mRaw->writeReceivedHitCount(license.getReceivedHitCount(), licenseId);
  mRaw->writeTrickCount(license.getTrickCount(), licenseId);
  mRaw->writeFirstPlaceCount(license.getFirstPlaceCount(), licenseId);
  mRaw->writeFirstPlaceDistance(license.getFirstPlaceDistance(), licenseId);
  mRaw->writeVsDistance(license.getVsDistance(), licenseId);
  mRaw->writeCompetitionCount(license.getCompetitionCount(), licenseId);

  for (u16 i = 0; i < 25; i++) {
    mRaw->writeCharacterRaceCount(i, license.getCharacterRaceCount(i),
                                  licenseId);
  }
  for (u16 i = 0; i < 36; i++) {
    mRaw->writeVehicleRaceCount(i, license.getVehicleRaceCount(i), licenseId);
  }
  for (u16 i = 0; i < 32; i++) {
    mRaw->writeCourseRaceCount(i, license.getCourseRaceCount(i), licenseId);
  }
  for (u16 i = 0; i < 10; i++) {
    mRaw->writeArenaBattleCount(i, license.getCourseRaceCount(i + 32),
                                licenseId);
  }

  for (u8 i = 0; i < 8; i++) {
    for (u8 j = 0; j < 8; j++) {
      mRaw->writeUnk55f0(licenseId, license.getUnk9024(i, j), i, j);
    }
  }

  for (int i = 0; i < 2; i++) {
    mRaw->writeStaffGhostFlags(license.getStaffGhostFlags(i), licenseId, i);
  }

  mRaw->writeDriftType(license.getDriftType(), licenseId);

  for (u32 i = 0; i < 4; i++) {
    if (i == 0 || i == 2) {
      mRaw->writeEngineClass(i, license.getEngineClass(i), licenseId);
    }
    mRaw->writeCpuDifficulty(i, license.getCpuDifficulty(i), licenseId);
    mRaw->writeVehicleClass(i, license.getVehicleClass(i), licenseId);
    mRaw->writeCourseSelection(i, license.getCourseSelection(i), licenseId);
    mRaw->writeItemFrequency(i, license.getItemFrequency(i), licenseId);
    mRaw->writeRoundCount(i, license.getRoundCount(i), licenseId);
  }

  for (int i = 0; i < 10; i++) {
    mRaw->writeUnk5630(license.getUnk9188(i), i, licenseId);
  }

  {
    Time time(false);
    u32 _925c = 0;
    if (license.getUnk9250(&time, &_925c)) {
      mRaw->writeUnk1bc(time, _925c, licenseId);
    } else {
      time.setIsValid(false);
      mRaw->writeUnk1bc(time, _925c, licenseId);
    }
  }

  Date date(license.getDate());
  mRaw->writeDate(date.getYear(), date.getMonth(), date.getDay(), licenseId);

  for (u8 i = 0; i < 3; i++) {
    u8 val = license.getUnk93ea(i);
    mRaw->writeUnk5680(i, val, licenseId);
  }

  mRaw->writeMii(license.getMii(), licenseId);
  mRaw->writeUnk5680_31(license.getUnk9399(), licenseId);
  mRaw->writeMagic(licenseId);
}

void SaveDataManager::eraseLicense(u8 licenseId) {
  mRaw->mLicenses[licenseId].reset();
  reloadLicense(licenseId);
}

void SaveDataManager::createLicense(u8 licenseId, const MiiId& miiId,
                                    const wchar_t* miiName) {
  mRaw->initLicense(licenseId, miiId, miiName);
  reloadLicense(licenseId);
}

extern "C" void fn_1_37D4C() {}

void RawSave::reset() {
  for (u8 i = 0; i < LICENSE_COUNT; i++) {
    mLicenses[i].reset();
  }
  mGlobal.reset();
  m_26b0c.reset();
  mMagic = MAGIC;
  mVersion = VERSION;
  updateCrc();
}

void RawSave::updateCrc() {
  mCrc = NETCalcCRC32(this, offsetof(RawSave, mCrc));
}

bool RawSave::isCrcValid() const {
  u32 crc = NETCalcCRC32(this, offsetof(RawSave, mCrc));
  return crc == mCrc;
}

bool RawSave::isMagicValid() const {
  return mMagic == MAGIC && mVersion == VERSION;
}

bool RawSave::isRegionValid() const {
  s32 region = SystemManager::sInstance->mMatchingArea;
  return mGlobal.mRegion == region;
}

void RawLicense::reset() {
  memset(this, 0, sizeof(RawLicense));

  mUnlockFlags = UnlockFlags().mFlags;
  mVr = 5000;
  mBr = 5000;
  mDriftType = 2;

  for (int i = 0; i < 4; i++) {
    if (i != 1 && i != 3) {
      mRules[i].mEngineClass = 1;
    }
    mRules[i].mCpuDifficulty = 1;
    mRules[i].mVehicleClass = 0;
    mRules[i].mCourseSelection = 0;
    mRules[i].mItemFrequency = 0;
    if (i != 3 && i != 1) {
      mRules[i].mRoundCount = 2;
    } else {
      mRules[i].mRoundCount = 0;
    }
  }
}

void RawLicense::init(const MiiId& miiId, const wchar_t* miiName) {
  reset();
  mMiiId = miiId;
  memcpy(mMiiName, miiName, sizeof(mMiiName));
  mMagic = MAGIC;
}

void RawLicense::readCup(License::Cup* dest, u32 engineClass,
                         u32 cupId) const {
  if (mCups[engineClass][cupId].mIsCompleted) {
    dest->mMii = mCups[engineClass][cupId].mMii;
    dest->mTime.set(mCups[engineClass][cupId].mMinutes,
                    mCups[engineClass][cupId].mSeconds,
                    mCups[engineClass][cupId].mMilliseconds);
    dest->m_58 = mCups[engineClass][cupId].m_50_6;
    dest->m_5c = mCups[engineClass][cupId].m_50_0;
    dest->mRank = mCups[engineClass][cupId].mRank;
    dest->mType = mCups[engineClass][cupId].mType;
    dest->m_68 = mCups[engineClass][cupId].m_4f_2;
    dest->m_6c = mCups[engineClass][cupId].m_4f_2;
  } else {
    dest->mTime.setIsValid(false);
  }
}

void RawLicense::readLeaderboardEntry(License::LeaderboardEntry* dest, u32 rank,
                                      u32 slotId) const {
  if (mLeaderboards[rank][slotId].mIsValid) {
    dest->mMii = mLeaderboards[rank][slotId].mMii;
    dest->mTime.set(mLeaderboards[rank][slotId].mMinutes,
                    mLeaderboards[rank][slotId].mSeconds,
                    mLeaderboards[rank][slotId].mMilliseconds);
    dest->mCharacterId = mLeaderboards[rank][slotId].mCharacterId;
    dest->mVehicleId = mLeaderboards[rank][slotId].mVehicleId;
    dest->mControllerId = mLeaderboards[rank][slotId].mControllerId;
  } else {
    dest->mTime.setIsValid(false);
  }
}

void RawLicense::readUnk55c0(License::Unk5920* dest, u32 idx) const {
  if (m_55c0[idx].mIsValid) {
    dest->mTime.set(m_55c0[idx].mMinutes, m_55c0[idx].mSeconds,
                    m_55c0[idx].mMilliseconds);
    dest->m_0c = m_55c0[idx].m_4_1;
    dest->m_10 = m_55c0[idx].m_0_24;
    dest->m_14 = m_55c0[idx].m_4_8;
    dest->m_18 = m_55c0[idx].m_6;
  } else {
    dest->mTime.setIsValid(false);
  }
}

void RawLicense::readUnk5630(License::Unk9188* dest, u16 idx) const {
  if (m_5630[idx].mIsValid) {
    dest->mTime.set(m_5630[idx].mMinutes, m_5630[idx].mSeconds,
                    m_5630[idx].mMilliseconds);
    dest->m_10 = m_5630[idx].m_0_25;
    dest->m_0c = m_5630[idx].m_4;
  } else {
    dest->mTime.setIsValid(false);
  }
}

void RawLicense::writeCup(const License::Cup& cup, u32 engineClass,
                          u32 cupId) {
  bool isValid = cup.mTime.mIsValid;
  if (isValid) {
    mCups[engineClass][cupId].mIsCompleted = true;
    mCups[engineClass][cupId].mMii = cup.mMii;
    mCups[engineClass][cupId].mMinutes = cup.mTime.getClampedMinutes();
    mCups[engineClass][cupId].mSeconds = cup.mTime.getClampedSeconds();
    mCups[engineClass][cupId].mMilliseconds =
        cup.mTime.getClampedMilliseconds();
    mCups[engineClass][cupId].m_50_6 = cup.m_58;
    mCups[engineClass][cupId].m_50_0 = cup.m_5c;
    mCups[engineClass][cupId].mRank = cup.mRank;
    mCups[engineClass][cupId].mType = cup.mType;
    mCups[engineClass][cupId].m_4f_2 = cup.m_68;
    mCups[engineClass][cupId].m_52_1 = cup.m_6c;
  } else {
    mCups[engineClass][cupId].mIsCompleted = false;
  }
}

void RawLicense::writeLeaderboardEntry(const License::LeaderboardEntry& entry,
                                       u32 rank, u32 slotId) {
  if (entry.mTime.mIsValid) {
    mLeaderboards[rank][slotId].mIsValid = true;
    mLeaderboards[rank][slotId].mMii = entry.mMii;
    mLeaderboards[rank][slotId].mMinutes = entry.mTime.getClampedMinutes();
    mLeaderboards[rank][slotId].mSeconds = entry.mTime.getClampedSeconds();
    mLeaderboards[rank][slotId].mMilliseconds =
        entry.mTime.getClampedMilliseconds();
    mLeaderboards[rank][slotId].mCharacterId = entry.mCharacterId;
    mLeaderboards[rank][slotId].mVehicleId = entry.mVehicleId;
    mLeaderboards[rank][slotId].mControllerId = entry.mControllerId;
  } else {
    mLeaderboards[rank][slotId].mIsValid = false;
  }
}

void RawLicense::writeUnk55c0(const License::Unk5920& src, u32 idx) {
  if (src.mTime.mIsValid) {
    m_55c0[idx].mIsValid = true;
    m_55c0[idx].mMinutes = src.mTime.getClampedMinutes();
    m_55c0[idx].mSeconds = src.mTime.getClampedSeconds();
    m_55c0[idx].mMilliseconds = src.mTime.getClampedMilliseconds();
    m_55c0[idx].m_4_1 = src.m_0c;
    m_55c0[idx].m_0_24 = src.m_10;
    m_55c0[idx].m_4_8 = src.m_14;
    m_55c0[idx].m_6 = src.m_18;
  } else {
    m_55c0[idx].mIsValid = false;
  }
}

void RawLicense::writeUnk5630(const License::Unk9188& src, u16 idx) {
  if (src.mTime.mIsValid) {
    m_5630[idx].mIsValid = true;
    m_5630[idx].mMinutes = src.mTime.getClampedMinutes();
    m_5630[idx].mSeconds = src.mTime.getClampedSeconds();
    m_5630[idx].mMilliseconds = src.mTime.getClampedMilliseconds();
    m_5630[idx].m_4 = src.m_0c;
    m_5630[idx].m_0_25 = src.m_10;
  } else {
    m_5630[idx].mIsValid = false;
  }
}

void RawGlobalSave::reset() {
  memset(this, 0, sizeof(RawGlobalSave));
  for (int i = 0; i < 10; i++) {
    mCompetitions[i].mId = -1;
  }
  Flags flags;
  flags.set(DEFAULT_FLAGS);
  mFlags = flags;
  mRegion = SystemManager::sInstance->mMatchingArea;
  mMagic = MAGIC;
}

int RawGlobalSave::findCompetition(s32 id) const {
  for (u8 i = 0; i < 10; i++) {
    if (id == mCompetitions[i].mId) {
      return i;
    }
  }
  return -1;
}

bool RawGlobalSave::setCompetitionData(const void* data, s32 id, u32 dataId) {
  s16 idx = -1;
  for (u8 i = 0; i < 10; i++) {
    if (idx == -1 && mCompetitions[i].mId == -1) {
      idx = i;
    } else if (id == mCompetitions[i].mId) {
      idx = i;
      break;
    }
  }

  // Replace the oldest competition when there is no free entry.
  if (idx < 0) {
    s32 minId = id;
    for (u8 i = 0; i < 10; i++) {
      if (mCompetitions[i].mId < minId) {
        idx = i;
        minId = mCompetitions[i].mId;
      }
    }
    if (idx < 0) {
      return false;
    }
  }

  mCompetitions[idx].mId = id;
  memcpy(mCompetitions[idx].mData[dataId], data,
         sizeof(mCompetitions[idx].mData[dataId]));
  return true;
}

License::LeaderboardEntry*
License::getCourseLeaderboardEntry(u32 rank, CourseId courseId) {
  s16 slotId = getSlotForCourseId(courseId);
  if (slotId >= 0) {
    return &mLeaderboards[rank][slotId];
  }
  return nullptr;
}

void License::replaceLeaderboardEntry(const LeaderboardEntry& entry, int rank,
                                      CourseId courseId) {
  if (rank == -1) {
    return;
  }
  s16 slotId = getSlotForCourseId(courseId);
  if (slotId < 0) {
    return;
  }
  mLeaderboards[rank][slotId] = entry;
  if (rank == 0) {
    mStaffGhostFlags[1].mFlags |= 1 << (u8)slotId;
    m_9399 = 1;
  }
}

void License::insertLeaderboardEntry(const LeaderboardEntry& entry, int rank,
                                     CourseId courseId) {
  if (rank == -1) {
    return;
  }
  s16 slotId = getSlotForCourseId(courseId);
  if (slotId < 0) {
    return;
  }
  for (int i = 4; i > rank; i--) {
    mLeaderboards[i][slotId] = mLeaderboards[i - 1][slotId];
  }
  mLeaderboards[rank][slotId] = entry;
  if (rank == 0) {
    mStaffGhostFlags[1].mFlags |= 1 << (u8)slotId;
    m_9399 = 1;
  }
}

int License::getLeaderboardRank(const Time& time, CourseId courseId) const {
  s16 slotId = getSlotForCourseId(courseId);
  if (slotId >= 0) {
    for (int i = 0; i < 5; i++) {
      if (time < mLeaderboards[i][slotId].mTime) {
        return i;
      }
    }
  }
  return -1;
}

s32 License::getBestRank() const {
  s32 bestRank = 0;
  for (u32 i = 0; i < 4; i++) {
    for (u32 j = 0; j < 8; j++) {
      s32 rank = 8;
      const Cup& cup = getCup(i, j);
      if (cup.mTime.mIsValid) {
        rank = cup.mRank;
      }
      if (rank > bestRank) {
        bestRank = rank;
      }
      if (bestRank == 8) {
        break;
      }
    }
  }
  for (u32 i = 0; i < 8; i++) {
    for (u32 j = 0; j < 8; j++) {
      s32 rank = getUnk9024(i, j);
      if (rank > bestRank) {
        bestRank = rank;
      }
      if (bestRank == 8) {
        break;
      }
    }
  }
  return bestRank;
}

s32 License::getFavoriteCharacter() const {
  s32 favorite = -1;
  u32 maxCount = 0;
  for (int i = 0; i < 25; i++) {
    if (mCharacterRaceCounts[i] > maxCount) {
      favorite = i;
      maxCount = mCharacterRaceCounts[i];
    }
  }
  return favorite;
}

s32 License::getFavoriteVehicle() const {
  s32 favorite = -1;
  u32 maxCount = 0;
  for (int i = 0; i < 36; i++) {
    if (mVehicleRaceCounts[i] > maxCount) {
      favorite = i;
      maxCount = mVehicleRaceCounts[i];
    }
  }
  return favorite;
}

s32 License::getFavoriteCourse() const {
  s32 favorite = -1;
  u32 maxCount = 0;
  for (int i = 0; i < 32; i++) {
    if (mCourseRaceCounts[i] > maxCount) {
      favorite = i;
      maxCount = mCourseRaceCounts[i];
    }
  }
  return favorite;
}

s32 License::getFavoriteArena() const {
  s32 favorite = -1;
  u32 maxCount = 0;
  for (int i = 0; i < 10; i++) {
    if (mCourseRaceCounts[i + 32] > maxCount) {
      favorite = i + 32;
      maxCount = mCourseRaceCounts[i + 32];
    }
  }
  return favorite;
}

f32 License::getWheelPercentage() const {
  u32 wheelCount = getWheelRaceCount() + getWheelBattleCount();
  u32 count = getRaceCount() + getBattleCount();
  if (count == 0) {
    return 0.0f;
  }
  f32 percentage = MAX_PERCENTAGE * (u64)wheelCount / (u64)count;
  return percentage > MAX_PERCENTAGE ? MAX_PERCENTAGE : percentage;
}

f32 License::getFirstPlacePercentage() const {
  f32 firstPlaceDistance = getFirstPlaceDistance();
  f32 vsDistance = getVsDistance();
  if (0.0f == vsDistance) {
    return 0.0f;
  }
  f32 percentage = MAX_PERCENTAGE * firstPlaceDistance / vsDistance;
  if (percentage > MAX_PERCENTAGE) {
    percentage = MAX_PERCENTAGE;
  }
  return percentage;
}

void License::shiftUnk93ea() {
  m_93ea[2] = m_93ea[1];
  m_93ea[1] = m_93ea[0];
  m_93ea[0] = 0;
}

//! Called by its address name in field/obj/GlobeMii.cpp.
extern "C" bool LicenseMgr_generate5688Bitfield(const License* license) {
  u16 sum = license->m_93ea[0] + license->m_93ea[1] + license->m_93ea[2];
  return sum >= 15;
}

void UnlockFlags::reset() {
  for (int i = 0; i < 4; i++) {
    mFlags.m[i] = 0;
  }
}

void UnlockFlags::getPosition(int flag, int* word, int* bit) const {
  *word = flag >> 5;
  *bit = flag & 0x1f;
}

void UnlockFlags::set(int flag) {
  mFlags.m[flag >> 5] |= 1 << (flag & 0x1f);
}

void UnlockFlags::clear(int flag) {
  mFlags.m[flag >> 5] &= ~(1 << (flag & 0x1f));
}

bool UnlockFlags::get(int flag) const {
  return (mFlags.m[flag >> 5] & (1 << (flag & 0x1f))) != 0;
}

u32 SaveDataManager::getGhostOffset(u32 licenseId, s32 type, u8 idx) const {
  if (type == 2 || type == 3) {
    return 0;
  }
  return sizeof(RawSave) +
         sizeof(RawGhostFile) * (licenseId * 66 + FIRST_GHOST_IDS[type] + idx);
}

void SaveDataManager::loadGhostTask(void*) { spInstance->loadGhost(); }

void SaveDataManager::loadGhost() {
  setResult(NandManager_readSave(lbl_1_bss_40, mRawGhostFile,
                                 sizeof(RawGhostFile), mGhostOffset, true));
}

void SaveDataManager::loadGhostAsync(u32 licenseId, s32 type, u8 idx,
                                     s32 courseId) {
  mRawGhostFile->invalidate();

  switch (type) {
  case GhostFileGroup::GHOST_GROUP_TYPE_SAVED: {
    bool isFound = false;
    for (u8 i = 0; i < 32; i++) {
      if (courseId == getTrackIdForSlot(i)) {
        idx = i;
        isFound = true;
        break;
      }
    }
    if (!isFound) {
      setResult(10);
      return;
    }
    if (!getLicense(licenseId)->hasPbGhost(idx)) {
      setResult(0);
      return;
    }
    break;
  }
  case GhostFileGroup::GHOST_GROUP_TYPE_DOWNLOADED:
    if (!getLicense(licenseId)->hasDownloadedGhost(idx)) {
      setResult(0);
      return;
    }
    break;
  case GhostFileGroup::GHOST_GROUP_TYPE_GHOST_RACE:
    if (idx >= 1) {
      setResult(10);
      return;
    }
    if (!getLicense(licenseId)->mHasCompetitionGhost) {
      setResult(0);
      return;
    }
    break;
  }

  mGhostOffset = getGhostOffset(licenseId, type, idx);
  request(loadGhostTask);
}

void SaveDataManager::loadAllGhostHeadersTask(void*) {
  spInstance->loadAllGhostHeaders();
}

void SaveDataManager::loadAllGhostHeaders() {
  bool isSuccess = true;
  s32 result = 8;
  for (u16 i = 0; i < mGhostFileGroup->mCount; i++) {
    u32 offset = mGhostOffset + i * sizeof(RawGhostFile);
    mGhostFileGroup->invalidate(i);
    if (!mGhostFileGroup->_10[i]) {
      continue;
    }

    s32 type = mGhostFileGroup->mType;
    if (type == GhostFileGroup::GHOST_GROUP_TYPE_SLOW_STAFF ||
        type == GhostFileGroup::GHOST_GROUP_TYPE_FAST_STAFF) {
      char path[0x40];
      u32 size[2];
      result = 0;
      char group =
          type == GhostFileGroup::GHOST_GROUP_TYPE_SLOW_STAFF ? '1' : '2';
      snprintf(path, sizeof(path),
               "/Race/TimeAttack/ghost%c/ghost%c_comp_%02d.rkg", group, group,
               i);
      if (SystemManager_ripFromDisc3(path, mRawGhostFile, size)) {
        mGhostFileGroup->readHeader(i, *mRawGhostFile);
      } else {
        isSuccess = false;
        break;
      }
    } else {
      result = NandManager_readSave(lbl_1_bss_40, mRawGhostFile,
                                    sizeof(RawGhostFile), offset, true);
      if (result != 0) {
        isSuccess = false;
        break;
      }
      mGhostFileGroup->readHeader(i, *mRawGhostFile);
    }
  }

  if (isSuccess) {
    result = 0;
  }
  mRawGhostFile->reset();
  setResult(result);
}

void SaveDataManager::loadAllGhostHeadersAsync(u32 licenseId,
                                               GhostFileGroup* group) {
  mGhostOffset = getGhostOffset(licenseId, group->mType, 0);
  mGhostFileGroup = group;
  const License& license = mLicenses[licenseId];
  for (u16 i = 0; i < group->mCount; i++) {
    bool exists = false;
    if (group->mType < GhostFileGroup::GHOST_GROUP_TYPE_SLOW_STAFF ||
        GhostFileGroup::GHOST_GROUP_TYPE_FAST_STAFF < group->mType) {
      switch (group->mType) {
      case GhostFileGroup::GHOST_GROUP_TYPE_SAVED:
        if (license.mPbGhostFlags & (1 << (u8)i)) {
          exists = true;
        }
        break;
      case GhostFileGroup::GHOST_GROUP_TYPE_DOWNLOADED:
        if (license.mDownloadedGhostFlags & (1 << (u8)i)) {
          exists = true;
        }
        break;
      case GhostFileGroup::GHOST_GROUP_TYPE_GHOST_RACE:
        if (license.mHasCompetitionGhost) {
          exists = true;
        }
        break;
      }
    } else {
      exists = true;
    }
    group->_10[i] = exists;
  }
  request(loadAllGhostHeadersTask);
}

void SaveDataManager::saveGhostTask(void*) { spInstance->saveGhost(); }

void SaveDataManager::saveGhost() {
  s32 result = writeRawGhostFile();
  if (result == 0 && mShouldSaveRaw) {
    result = writeRaw();
  }
  setResult(result);
}

void SaveDataManager::saveGhostAsync(u32 licenseId, s32 type, u8 idx,
                                     const GhostFile* ghostFile,
                                     bool shouldSaveRaw) {
  if (!mCanSave) {
    setResult(0);
    return;
  }

  ghostFile->writeUncompressed(*mRawGhostFile);

  if (type == GhostFileGroup::GHOST_GROUP_TYPE_SAVED) {
    bool isFound = false;
    for (u8 i = 0; i < 32; i++) {
      if (getTrackIdForSlot(i) == ghostFile->getCourseId()) {
        idx = i;
        isFound = true;
        break;
      }
    }
    if (!isFound) {
      setResult(10);
      return;
    }
    License& license = mLicenses[licenseId];
    u32 mask = 1 << idx;
    if (!(license.mPbGhostFlags & mask)) {
      license.mPbGhostFlags |= mask;
      shouldSaveRaw = true;
    }
    if (!license.mStaffGhostFlags[0].get(mask)) {
      license.mStaffGhostFlags[0].set(mask);
      shouldSaveRaw = true;
    }
  } else if (type == GhostFileGroup::GHOST_GROUP_TYPE_DOWNLOADED) {
    License& license = mLicenses[licenseId];
    u32 mask = 1 << idx;
    if (!(license.mDownloadedGhostFlags & mask)) {
      license.mDownloadedGhostFlags |= mask;
      shouldSaveRaw = true;
    }
  } else if (type == GhostFileGroup::GHOST_GROUP_TYPE_GHOST_RACE) {
    License& license = mLicenses[licenseId];
    if (!license.mHasCompetitionGhost) {
      shouldSaveRaw = true;
      license.mHasCompetitionGhost = true;
    }
  }

  if ((mShouldSaveRaw = shouldSaveRaw)) {
    writeLicenses();
  }

  mGhostOffset = getGhostOffset(licenseId, type, idx);
  request(saveGhostTask);
}

void SaveDataManager::eraseGhostTask(void*) { spInstance->eraseGhost(); }

void SaveDataManager::eraseGhost() {
  s32 result = writeRaw();
  if (result == 0) {
    result = writeRawGhostFile();
  }
  setResult(result);
}

void SaveDataManager::eraseGhostAsync(u32 licenseId, s32 type, u8 idx,
                                      s32 courseId) {
  if (!mCanSave) {
    setResult(0);
    return;
  }

  bool isErased = false;
  if (type == GhostFileGroup::GHOST_GROUP_TYPE_SAVED) {
    bool isFound = false;
    for (u8 i = 0; i < 32; i++) {
      if (courseId == getTrackIdForSlot(i)) {
        idx = i;
        isFound = true;
        break;
      }
    }
    if (!isFound) {
      setResult(10);
      return;
    }
    License& license = mLicenses[licenseId];
    u32 mask = 1 << idx;
    if (license.mPbGhostFlags & mask) {
      license.mPbGhostFlags &= ~mask;
      isErased = true;
    }
  } else if (type == GhostFileGroup::GHOST_GROUP_TYPE_DOWNLOADED) {
    License& license = mLicenses[licenseId];
    u32 mask = 1 << idx;
    if (license.mDownloadedGhostFlags & mask) {
      license.mDownloadedGhostFlags &= ~mask;
      isErased = true;
    }
  } else if (type == GhostFileGroup::GHOST_GROUP_TYPE_GHOST_RACE ||
             type == GhostFileGroup::GHOST_GROUP_TYPE_COMPETITION) {
    isErased = true;
  }

  if (isErased) {
    writeLicenses();
    mRawGhostFile->reset();
    mGhostOffset = getGhostOffset(licenseId, type, idx);
    request(eraseGhostTask);
  } else {
    setResult(0);
  }
}

u8 SaveDataManager::getLicenseCount() const {
  const RawLicense* rawLicenses = mRaw->mLicenses;
  u8 count = 0;
  for (u8 i = 0; i < LICENSE_COUNT; i++) {
    if (rawLicenses[i].isMagicValid()) {
      count++;
    }
  }
  return count;
}

void SaveDataManager::getUnlockFlagsUnion(UnlockFlags* dest) const {
  bool isFirst = true;
  for (u8 i = 0; i < LICENSE_COUNT; i++) {
    if (checkLicenseMagic(i)) {
      const License& license = mLicenses[i];
      if (isFirst) {
        isFirst = false;
        *dest = license.getUnlockFlags();
      } else {
        *dest |= license.getUnlockFlags();
      }
    }
  }
}

void SaveDataManager::resetTask(void*) { spInstance->resetFile(); }

void SaveDataManager::resetFile() {
  s32 result = NandManager_erase(lbl_1_bss_40, 0x2bc000, true);
  if (result == 0) {
    result = writeRaw();
  }

  if (result == 0) {
    mCanSave = true;
    mIsLoaded = true;
  } else {
    mCanSave = false;
    mIsLoaded = false;
  }

  for (u8 i = 0; i < LICENSE_COUNT; i++) {
    if (mIsLoaded) {
      readLicense(i, mLicenses[i]);
    } else {
      mLicenses[i].setIsValid(false);
    }
  }
  setResult(result);
}

void SaveDataManager::resetAsync() {
  mRaw->reset();
  request(resetTask);
}

} // namespace System

extern "C" {
bool SaveManager_getLocation(void*, u32* location) {
  return SystemManager_getCountry(System::SystemManager::sInstance, location,
              System::SaveDataManager::spInstance->isLocationShared());
}

bool SaveDataManager_getLongitude(void*, u16* longitude) {
  return getLatitude(System::SystemManager::sInstance, longitude,
              System::SaveDataManager::spInstance->isLocationShared());
}

bool SaveDataManager_getLatitude(void*, u16* latitude) {
  return SystemManager_getLatitude(System::SystemManager::sInstance, latitude,
              System::SaveDataManager::spInstance->isLocationShared());
}
}
