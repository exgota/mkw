#pragma once

#include <string.h>

#include <rk_types.h>

#include <decomp.h>

#include <egg/core/eggDisposer.hpp>
#include <egg/core/eggTaskThread.hpp>

#include <system/GhostFile.hpp>
#include <system/Mii.hpp>
#include <system/Rating.hpp>
#include <system/RawFriend.hpp>
#include <system/ResourceManager.hpp>
#include <system/TimeValue.hpp>

// Layout and field names based on mkw-sp (MIT, Copyright (c) 2021-2023 Pablo
// Stebler) and Pulsar.

extern "C" s16 getSlotForCourseId(System::CourseId courseId);

namespace System {

class License;
class SaveDataManager;
extern "C" bool LicenseMgr_generate5688Bitfield(const License* license);

enum { LICENSE_COUNT = 4 };

struct DwcUserData {
  u32 _00;
  u32 _04;
  u32 _08;
  u32 _0c;
  u32 _10;
  u32 _14;
  u32 _18;
  u32 _1c;
  u32 _20;
  u32 _24;
  u32 _28;
  u32 _2c;
  u32 _30;
  u32 _34;
  u32 _38;
  u32 _3c;
};

//! @brief The friends of one license.
struct Friends {
  virtual ~Friends() {}                           // [vt+0x08]

  //! @return The index of an unused entry, or -1.
  int findFree() const;
  void merge(u32 srcIdx, u32 destIdx);
  void copy(u32 srcIdx, u32 destIdx);

  RawFriends mData;                               // [this+0x08]
};

} // namespace System

template <>
EGG::TDisposer<System::SaveDataManager>::~TDisposer();

namespace System {

class UnlockFlags {
public:
  struct Flags {
    u32 m[4];
  };

  UnlockFlags() { reset(); }
  virtual ~UnlockFlags() { u8 i; }                // [vt+0x08]

  void operator|=(const UnlockFlags& other) {
    mFlags.m[0] |= other.mFlags.m[0];
    mFlags.m[1] |= other.mFlags.m[1];
    mFlags.m[2] |= other.mFlags.m[2];
    mFlags.m[3] |= other.mFlags.m[3];
  }

  void reset();
  void getPosition(int flag, int* word, int* bit) const;
  void set(int flag);
  void clear(int flag);
  bool get(int flag) const;

  Flags mFlags;                                   // [this+0x04]
};

//! @brief Save data of one license.
class License {
public:
  enum { MII_NAME_LENGTH = 10 };

  struct MiiName {
    wchar_t chars[MII_NAME_LENGTH + 1];
  };

  //! @brief Result of a Grand Prix cup.
  struct Cup {
    Cup() : mTime(false) { mTime.setIsValid(false); }
    ~Cup() {}

    RawMii mMii;                                  // [this+0x00]
    Time mTime;                                   // [this+0x4c]
    u32 m_58;
    u32 m_5c;
    s32 mRank;                                    // [this+0x60]
    s32 mType;                                    // [this+0x64]
    u8 m_68;
    u32 m_6c;
  };

  struct LeaderboardEntry {
    LeaderboardEntry() : mTime(false) { mTime.setIsValid(false); }
    ~LeaderboardEntry() {}

    RawMii mMii;                                  // [this+0x00]
    Time mTime;                                   // [this+0x4c]
    u32 mCharacterId;                             // [this+0x58]
    u32 mVehicleId;                               // [this+0x5c]
    u32 mControllerId;                            // [this+0x60]
  };

  struct Unk5920 {
    Unk5920() : mTime(false) { mTime.setIsValid(false); }
    ~Unk5920() {}

    Time mTime;                                   // [this+0x00]
    u32 m_0c;
    u32 m_10;
    u32 m_14;
    u32 m_18;
  };

  struct Unk9188 {
    Unk9188() : mTime(false) { mTime.setIsValid(false); }
    ~Unk9188() {}

    Time mTime;                                   // [this+0x00]
    u32 m_0c;
    u32 m_10;
  };

  //! @brief One bit per course whose staff ghost was beaten.
  struct StaffGhostFlags {
    StaffGhostFlags() { mFlags = 0; }

    bool get(const u32& mask) const { return mFlags & mask; }
    void set(const u32& mask) { mFlags |= mask; }

    u32 mFlags;
  };

  License();
  ~License();
  void setIsValid(bool isValid);
  wchar_t* getMiiName();
  void setMiiId(const MiiId& miiId);
  void setDwcUserData(const DwcUserData& userData);
  Friends* getFriends();
  //! The friends as the network library stores them.
  u8* getDwcFriends() { return mFriends.mData.mDwcFriends[0]; }
  Cup* getCup(u32 engineClass, u32 cupId);
  LeaderboardEntry* getLeaderboardEntry(u32 rank, u32 slotId);
  Unk5920* getUnk5920(u8 idx);
  void setUnlockFlags(const UnlockFlags& unlockFlags);
  void setPbGhostFlags(u32 flags);
  void setDownloadedGhostFlags(u32 flags);
  void setHasCompetitionGhost(bool hasGhost);
  void setStaffGhostFlags(const StaffGhostFlags& flags, u32 difficulty);
  void setUnk9398(bool val);
  void setVr(const Rating& vr);
  void setBr(const Rating& br);
  void setOfflineVsWins(u32 val);
  void setOfflineVsLosses(u32 val);
  void setOfflineBattleWins(u32 val);
  void setOfflineBattleLosses(u32 val);
  void setWifiVsWins(u32 val);
  void setWifiVsLosses(u32 val);
  void setWifiBattleWins(u32 val);
  void setWifiBattleLosses(u32 val);
  void setGhostRaceWins(u32 val);
  void setGhostRaceLosses(u32 val);
  void setRaceCount(u32 val);
  void setBattleCount(u32 val);
  void setWheelRaceCount(u32 val);
  void setWheelBattleCount(u32 val);
  void setDistance(f32 val);
  void setSentChallengeCount(u32 val);
  void setReceivedChallengeCount(u32 val);
  void setDeliveredHitCount(u32 val);
  void setReceivedHitCount(u32 val);
  void setTrickCount(u32 val);
  void setFirstPlaceCount(u32 val);
  void setFirstPlaceDistance(f32 val);
  void setVsDistance(f32 val);
  void setCompetitionCount(u32 val);
  void setCharacterRaceCount(u32 characterId, u32 val);
  void setVehicleRaceCount(u32 vehicleId, u32 val);
  void setCourseRaceCount(u32 courseId, u32 val);
  void setArenaBattleCount(u32 courseId, u32 val);
  void setUnk9024(u32 val, u8 idx0, u8 idx1);
  void setDriftType(u32 driftType);
  void setEngineClass(u32 ruleset, u32 engineClass);
  void setCpuDifficulty(u32 ruleset, u32 cpuDifficulty);
  void setVehicleClass(u32 ruleset, u32 vehicleClass);
  void setCourseSelection(u32 ruleset, u32 courseSelection);
  void setItemFrequency(u32 ruleset, u32 itemFrequency);
  void setRoundCount(u32 ruleset, u32 roundCount);
  void setUnk9188(Unk9188* src, u16 idx);
  void setUnk9250(const Time& time, u32 _925c);
  void setDate(const Date& date);
  void setUnk93ea(u32 idx, u8 val);
  void setMii(const RawMii& mii);
  void setUnk9399(bool val) { m_9399 = val; }
  bool isValid() const;
  const wchar_t* getMiiName() const;
  const MiiId& getMiiId() const;
  //! @brief Inline form of getMiiId().
  const MiiId& miiId() const { return mMiiId; }
  //! @brief Inline form of setMiiId().
  void changeMiiId(const MiiId& miiId) { mMiiId = miiId; }
  void changeMiiName(const MiiName& name) { mMiiName = name; }
  const DwcUserData& getDwcUserData() const;
  //! @brief Inline form of getDwcUserData().
  const DwcUserData& dwcUserData() const { return mDwcUserData; }
  const Friends& getFriends() const;
  const Cup& getCup(s32 engineClass, s32 cupId) const;
  //! @brief Inline form of getCup().
  const Cup& cupAt(s32 engineClass, s32 cupId) const { return mCups[engineClass][cupId]; }
  const Cup& cupResult(s32 engineClass, u32 cupId) const { return mCups[engineClass][cupId]; }
  //! @return The results of the eight cups of an engine class.
  const Cup* cupsOf(u32 engineClass) const { return mCups[engineClass]; }
  void setCup(const Cup& cup, s32 engineClass, s32 cupId) { mCups[engineClass][cupId] = cup; }
  const LeaderboardEntry& getLeaderboardEntry(u32 rank, u32 slotId) const;
  const Unk5920& getUnk5920(u32 idx) const;
  const UnlockFlags& getUnlockFlags() const;
  //! @brief Inline form of getUnlockFlags().
  const UnlockFlags& unlockFlags() const { return mUnlockFlags; }
  u32 getPbGhostFlags() const;
  u32 getDownloadedGhostFlags() const;
  bool getHasCompetitionGhost() const;
  bool getUnk9398() const;
  const Rating& getVr() const { return mVr; }
  const Rating& getBr() const { return mBr; }
  u32 getOfflineVsWins() const;
  u32 getOfflineVsLosses() const;
  u32 getOfflineBattleWins() const;
  u32 getOfflineBattleLosses() const;
  u32 getWifiVsWins() const;
  u32 getWifiVsLosses() const;
  u32 getWifiBattleWins() const;
  u32 getWifiBattleLosses() const;
  u32 getGhostRaceWins() const;
  //! @brief Inline form of getGhostRaceWins().
  u32 ghostRaceWins() const { return mGhostRaceWins; }
  u32 getGhostRaceLosses() const;
  u32 getRaceCount() const;
  u32 getBattleCount() const;
  u32 getWheelRaceCount() const;
  u32 getWheelBattleCount() const;
  f32 getDistance() const;
  u32 getSentChallengeCount() const;
  u32 getReceivedChallengeCount() const;
  u32 getDeliveredHitCount() const;
  u32 getReceivedHitCount() const;
  u32 getTrickCount() const;
  u32 getFirstPlaceCount() const;
  f32 getFirstPlaceDistance() const;
  f32 getVsDistance() const;
  u16 getCompetitionCount() const;
  u16 getCharacterRaceCount(u32 characterId) const;
  u16 getVehicleRaceCount(u32 vehicleId) const;
  u16 getCourseRaceCount(u32 courseId) const;
  u32 getUnk9024(u8 idx0, u8 idx1) const;
  const StaffGhostFlags& getStaffGhostFlags(u32 difficulty) const;
  u32 getDriftType() const;
  u32 getEngineClass(u32 ruleset) const;
  u32 getCpuDifficulty(u32 ruleset) const;
  u32 getVehicleClass(u32 ruleset) const;
  u32 getCourseSelection(u32 ruleset) const;
  u32 getItemFrequency(u32 ruleset) const;
  u32 getRoundCount(u32 ruleset) const;
  const Unk9188& getUnk9188(u16 idx) const;
  bool getUnk9250(Time* time, u32* _925c) const;
  const Date& getDate() const;
  //! @brief Inline forms of getDate() and setDate().
  const Date& date() const { return mDate; }
  void changeDate(const Date& date) { mDate = date; }
  u8 getUnk93ea(u32 idx) const;
  const RawMii& getMii() const;
  bool getUnk9399() const;
  LeaderboardEntry* getCourseLeaderboardEntry(u32 rank, CourseId courseId);
  void replaceLeaderboardEntry(const LeaderboardEntry& entry, int rank,
      CourseId courseId);
  void insertLeaderboardEntry(const LeaderboardEntry& entry, int rank,
      CourseId courseId);
  int getLeaderboardRank(const Time& time, CourseId courseId) const;
  s32 getBestRank() const;
  s32 getFavoriteCharacter() const;
  s32 getFavoriteVehicle() const;
  s32 getFavoriteCourse() const;
  s32 getFavoriteArena() const;
  f32 getWheelPercentage() const;
  f32 getFirstPlacePercentage() const;
  void shiftUnk93ea();
  friend bool LicenseMgr_generate5688Bitfield(const License* license);

  //! @brief Inline forms of getRaceCount() and getBattleCount().
  u32 raceCount() const { return mRaceCount < 99999 ? mRaceCount : 99999; }
  u32 battleCount() const { return mBattleCount < 99999 ? mBattleCount : 99999; }
  //! The races and battles won over the internet.
  u32 wifiWins() const { return mWifiVsWins + mWifiBattleWins; }

  //! The licence screen shows at most 99999.
  void addSentChallenge() {
    if (mSentChallengeCount < 99999) {
      mSentChallengeCount++;
    }
  }

private:
  friend class MiiManager;
  friend class SaveDataManager;

  bool hasPbGhost(u8 idx) const { return mPbGhostFlags & (1 << idx); }
  bool hasDownloadedGhost(u8 idx) const {
    return mDownloadedGhostFlags & (1 << idx);
  }

  MiiName mMiiName;                               // [this+0x0000]
  MiiId mMiiId;                                   // [this+0x0016]
  Cup mCups[4][8];                                // [this+0x0020]
  LeaderboardEntry mLeaderboards[6][32];          // [this+0x0e20]
  Unk5920 m_5920[6];
  Friends mFriends;                               // [this+0x59c8]
  DwcUserData mDwcUserData;                       // [this+0x8fb8]
  UnlockFlags mUnlockFlags;                       // [this+0x8ff8]
  StaffGhostFlags mStaffGhostFlags[2];            // [this+0x900c]
  Rating mVr;                                     // [this+0x9014]
  Rating mBr;                                     // [this+0x901c]
  u32 m_9024[8][8];
  u32 mDriftType;                                 // [this+0x9124]
  u32 mEngineClasses[4];                          // [this+0x9128]
  u32 mCpuDifficulties[4];                        // [this+0x9138]
  u32 mVehicleClasses[4];                         // [this+0x9148]
  u32 mCourseSelections[4];                       // [this+0x9158]
  u32 mItemFrequencies[4];                        // [this+0x9168]
  u32 mRoundCounts[4];                            // [this+0x9178]
  Unk9188 m_9188[10];
  Time m_9250;
  u32 m_925c;
  u32 mPbGhostFlags;                              // [this+0x9260]
  u32 mDownloadedGhostFlags;                      // [this+0x9264]
  bool mHasCompetitionGhost;                      // [this+0x9268]
  u32 mOfflineVsWins;                             // [this+0x926c]
  u32 mOfflineVsLosses;                           // [this+0x9270]
  u32 mOfflineBattleWins;                         // [this+0x9274]
  u32 mOfflineBattleLosses;                       // [this+0x9278]
  u32 mWifiVsWins;                                // [this+0x927c]
  u32 mWifiVsLosses;                              // [this+0x9280]
  u32 mWifiBattleWins;                            // [this+0x9284]
  u32 mWifiBattleLosses;                          // [this+0x9288]
  u32 mGhostRaceWins;                             // [this+0x928c]
  u32 mGhostRaceLosses;                           // [this+0x9290]
  u32 mRaceCount;                                 // [this+0x9294]
  u32 mBattleCount;                               // [this+0x9298]
  u32 mWheelRaceCount;                            // [this+0x929c]
  u32 mWheelBattleCount;                          // [this+0x92a0]
  u32 mSentChallengeCount;                        // [this+0x92a4]
  u32 mReceivedChallengeCount;                    // [this+0x92a8]
  u32 mDeliveredHitCount;                         // [this+0x92ac]
  u32 mReceivedHitCount;                          // [this+0x92b0]
  u32 mTrickCount;                                // [this+0x92b4]
  u32 mFirstPlaceCount;                           // [this+0x92b8]
  f32 mDistance;                                  // [this+0x92bc]
  f32 mFirstPlaceDistance;                        // [this+0x92c0]
  f32 mVsDistance;                                // [this+0x92c4]
  u16 mCompetitionCount;                          // [this+0x92c8]
  u16 mCharacterRaceCounts[25];                   // [this+0x92ca]
  u16 mVehicleRaceCounts[36];                     // [this+0x92fc]
  u16 mCourseRaceCounts[32 + 10];                 // [this+0x9344]
  bool m_9398;
  bool m_9399;
  RawMii mMii;                                    // [this+0x939a]
  Date mDate;                                     // [this+0x93e6]
  u8 m_93ea[3];
  bool mIsValid;                                  // [this+0x93ed]
};

struct RawCup {
  RawMii mMii;                                    // [this+0x00]
  u32 mMinutes : 7;                               // [this+0x4c]
  u32 mSeconds : 7;
  u32 mMilliseconds : 10;
  u32 mType : 2;
  u32 m_4f_2 : 6;
  u16 m_50_0 : 6;
  u16 m_50_6 : 6;
  u16 mRank : 4;
  u8 mIsCompleted : 1;                            // [this+0x52]
  u8 m_52_1 : 3;
  u8 m_52_4 : 4;
  u8 _53[0x60 - 0x53];
};

struct RawLeaderboardEntry {
  RawMii mMii;                                    // [this+0x00]
  u32 mMinutes : 7;                               // [this+0x4c]
  u32 mSeconds : 7;
  u32 mMilliseconds : 10;
  u32 mVehicleId : 6;
  u32 m_4f_6 : 2;
  u8 mIsValid : 1;                                // [this+0x50]
  u8 mCharacterId : 7;
  u8 mControllerId : 3;                           // [this+0x51]
  u8 m_51_3 : 5;
  u8 _52[0x60 - 0x52];
};

struct RawUnk55c0 {
  u32 mMinutes : 7;
  u32 mSeconds : 7;
  u32 mMilliseconds : 10;
  u32 m_0_24 : 6;
  u32 m_0_30 : 2;
  u16 mIsValid : 1;
  u16 m_4_1 : 7;
  u16 m_4_8 : 3;
  u16 m_4_11 : 5;
  u16 m_6;
};

struct RawUnk5630 {
  u32 mIsValid : 1;
  u32 mMinutes : 7;
  u32 mSeconds : 7;
  u32 mMilliseconds : 10;
  u32 m_0_25 : 3;
  u32 m_0_28 : 4;
  u32 m_4;
};

struct RawUnk55f0 {
  u8 mIsValid : 1;
  u8 m_0_1 : 3;
  u8 m_0_4 : 4;
};

struct RawRules {
  u16 mEngineClass : 2;
  u16 mCpuDifficulty : 2;
  u16 mVehicleClass : 2;
  u16 mCourseSelection : 2;
  u16 mItemFrequency : 2;
  u16 mRoundCount : 4;
  u16 m_0_14 : 2;
};

//! @brief License section of rksys.dat.
struct RawLicense {
  enum { MAGIC = 0x524b5044 }; // RKPD

  bool isMagicValid() const { return mMagic == MAGIC; }

  u32 readUnk55f0(u8 idx0, u32 idx1) const {
    const RawUnk55f0& src = m_55f0[idx0][idx1];
    return src.mIsValid == 1 ? src.m_0_1 : 8;
  }

  bool readUnk1bc(Time* dest, u32* _1bc_1) {
    if (m_1bc_isValid == 1) {
      dest->set(m_1bc_minutes, m_1bc_seconds, m_1bc_milliseconds);
      *_1bc_1 = m_1bc_1;
    } else {
      dest->setIsValid(false);
    }
    return dest->mIsValid;
  }

  void writeUnk55f0(u32 val, u8 idx0, u32 idx1) {
    m_55f0[idx0][idx1].mIsValid = true;
    m_55f0[idx0][idx1].m_0_1 = val;
  }

  void reset();
  void init(const MiiId& miiId, const wchar_t* miiName);
  void readCup(License::Cup* dest, u32 engineClass, u32 cupId) const;
  void readLeaderboardEntry(License::LeaderboardEntry* dest, u32 rank,
      u32 slotId) const;
  void readUnk55c0(License::Unk5920* dest, u32 idx) const;
  void readUnk5630(License::Unk9188* dest, u16 idx) const;
  void writeCup(const License::Cup& cup, u32 engineClass, u32 cupId);
  void writeLeaderboardEntry(const License::LeaderboardEntry& entry,
      u32 rank, u32 slotId);
  void writeUnk55c0(const License::Unk5920& src, u32 idx);
  void writeUnk5630(const License::Unk9188& src, u16 idx);

  u32 mMagic;                                     // [this+0x0000]
  u32 mPbGhostFlags;                              // [this+0x0004]
  u32 mDownloadedGhostFlags;                      // [this+0x0008]
  License::StaffGhostFlags mStaffGhostFlags[2];   // [this+0x000c]
  wchar_t mMiiName[License::MII_NAME_LENGTH];     // [this+0x0014]
  MiiId mMiiId;                                   // [this+0x0028]
  UnlockFlags::Flags mUnlockFlags;                // [this+0x0030]
  DwcUserData mDwcUserData;                       // [this+0x0040]
  RawRules mRules[4];                             // [this+0x0080]
  u32 mOfflineVsWins;                             // [this+0x0088]
  u32 mOfflineVsLosses;                           // [this+0x008c]
  u32 mOfflineBattleWins;                         // [this+0x0090]
  u32 mOfflineBattleLosses;                       // [this+0x0094]
  u32 mWifiVsWins;                                // [this+0x0098]
  u32 mWifiVsLosses;                              // [this+0x009c]
  u32 mWifiBattleWins;                            // [this+0x00a0]
  u32 mWifiBattleLosses;                          // [this+0x00a4]
  u32 mGhostRaceWins;                             // [this+0x00a8]
  u32 mGhostRaceLosses;                           // [this+0x00ac]
  u16 mVr;                                        // [this+0x00b0]
  u16 mBr;                                        // [this+0x00b2]
  u32 mRaceCount;                                 // [this+0x00b4]
  u32 mBattleCount;                               // [this+0x00b8]
  u32 mWheelRaceCount;                            // [this+0x00bc]
  u32 mWheelBattleCount;                          // [this+0x00c0]
  f32 mDistance;                                  // [this+0x00c4]
  u32 mSentChallengeCount;                        // [this+0x00c8]
  u32 mReceivedChallengeCount;                    // [this+0x00cc]
  u32 mDeliveredHitCount;                         // [this+0x00d0]
  u32 mReceivedHitCount;                          // [this+0x00d4]
  u32 mTrickCount;                                // [this+0x00d8]
  u32 mFirstPlaceCount;                           // [this+0x00dc]
  f32 mFirstPlaceDistance;                        // [this+0x00e0]
  f32 mVsDistance;                                // [this+0x00e4]
  u16 mCompetitionCount;                          // [this+0x00e8]
  u16 mDriftType : 2;                             // [this+0x00ea]
  u16 mHasCompetitionGhost : 1;
  u16 m_ea_3 : 13;
  u16 mCharacterRaceCounts[25];                   // [this+0x00ec]
  u16 mVehicleRaceCounts[36];                     // [this+0x011e]
  u16 mCourseRaceCounts[32];                      // [this+0x0166]
  u16 mArenaBattleCounts[10];                     // [this+0x01a6]
  u8 _01ba[0x1bc - 0x1ba];
  u32 m_1bc_isValid : 1;                          // [this+0x01bc]
  u32 m_1bc_1 : 6;
  u32 m_1bc_minutes : 7;
  u32 m_1bc_seconds : 7;
  u32 m_1bc_milliseconds : 10;
  u32 m_1bc_31 : 1;
  RawCup mCups[4][8];                             // [this+0x01c0]
  RawLeaderboardEntry mLeaderboards[6][32];       // [this+0x0dc0]
  RawUnk55c0 m_55c0[6];
  RawUnk55f0 m_55f0[8][8];
  RawUnk5630 m_5630[10];
  u32 mYear : 7;                                  // [this+0x5680]
  u32 mMonth : 4;
  u32 mDay : 5;
  u32 m_5680_16 : 5;
  u32 m_5680_21 : 5;
  u32 m_5680_26 : 5;
  u32 m_5680_31 : 1;
  RawMii mMii;                                    // [this+0x5684]
  u8 mFriends[0x35e8];                            // [this+0x56d0]
  u8 _8cb8[0x8cc0 - 0x8cb8];
};
static_assert(sizeof(RawLicense) == 0x8cc0);

//! @brief Section of rksys.dat shared by all licenses.
struct RawGlobalSave {
  enum { MAGIC = 0x524b4744 }; // RKGD
  enum {
    FLAG_GC_RUMBLE = 1 << 0,
    FLAG_SHARE_LOCATION = 1 << 1,
    FLAG_SHOW_MIIS = 1 << 5,
    DEFAULT_FLAGS = 0x27
  };

  struct Flags {
    Flags() { m[0] = 0; }
    void set(u32 flags) { m[0] |= flags; }
    void setBit(int bit) { m[bit >> 5] |= 1 << (bit & 0x1f); }
    u32 m[1];
  };

  struct Competition {
    s32 mId;                                      // [this+0x000]
    u8 mData[2][0x1c0];                           // [this+0x004]
  };

  //! @brief Best time of a course in a Mario Kart Channel ranking.
  struct Record {
    u32 mIsValid : 1;                             // [this+0x00]
    u32 mMinutes : 7;
    u32 mSeconds : 7;
    u32 mMilliseconds : 10;
    u32 m_00_25 : 7;
    RawMii mMii;                                  // [this+0x04]
  };

  BOOL readRecord(Time* time, u16 slotId, u32 region) const {
    if (mRecords[slotId][region].mIsValid == true) {
      time->set(mRecords[slotId][region].mMinutes,
          mRecords[slotId][region].mSeconds,
          mRecords[slotId][region].mMilliseconds);
      return TRUE;
    }
    return FALSE;
  }

  BOOL readRecordMii(RawMii* mii, u16 slotId, u32 region) const {
    if (mRecords[slotId][region].mIsValid == true) {
      *mii = mRecords[slotId][region].mMii;
      return TRUE;
    }
    return FALSE;
  }

  void writeRecord(u16 slotId, u32 region, const Time& time,
      const RawMii& mii) {
    if (!time.isValid()) {
      mRecords[slotId][region].mIsValid = false;
      return;
    }
    mRecords[slotId][region].mIsValid = true;
    mRecords[slotId][region].mMinutes = time.getClampedMinutes();
    mRecords[slotId][region].mSeconds = time.getClampedSeconds();
    mRecords[slotId][region].mMilliseconds = time.getClampedMilliseconds();
    mRecords[slotId][region].mMii = mii;
  }

  //! @brief Best result of a competition.
  struct CompetitionRecord {
    u32 mIsValid : 1;                             // [this+0x00]
    u32 mMinutes : 7;
    u32 mSeconds : 7;
    u32 mMilliseconds : 10;
    u32 m_00_25 : 7;
    s32 mCompetitionId;                           // [this+0x04]
    RawMii mMii;                                  // [this+0x08]
  };

  BOOL readCompetitionRecord(RecordTime* time, s32 region) const {
    if (mCompetitionRecords[region].mIsValid == true) {
      time->set(mCompetitionRecords[region].mMinutes,
          mCompetitionRecords[region].mSeconds,
          mCompetitionRecords[region].mMilliseconds);
      return TRUE;
    }
    return FALSE;
  }

  BOOL readCompetitionRecordMii(RawMii* mii, s32 region) const {
    if (mCompetitionRecords[region].mIsValid == true) {
      *mii = mCompetitionRecords[region].mMii;
      return TRUE;
    }
    return FALSE;
  }

  void writeCompetitionRecord(s32 region, const s32& competitionId,
      const Time& time, const RawMii& mii) {
    if (!time.isValid()) {
      mCompetitionRecords[region].mIsValid = false;
      return;
    }
    mCompetitionRecords[region].mIsValid = true;
    mCompetitionRecords[region].mCompetitionId = competitionId;
    mCompetitionRecords[region].mMinutes = time.getClampedMinutes();
    mCompetitionRecords[region].mSeconds = time.getClampedSeconds();
    mCompetitionRecords[region].mMilliseconds = time.getClampedMilliseconds();
    mCompetitionRecords[region].mMii = mii;
  }

  void reset();
  int findCompetition(s32 id) const;
  bool setCompetitionData(const void* data, s32 id, u32 dataId);

  u32 mMagic;                                     // [this+0x0000]
  Flags mFlags;                                   // [this+0x0004]
  Competition mCompetitions[10];                  // [this+0x0008]
  Record mRecords[32][2];                         // [this+0x2330]
  CompetitionRecord mCompetitionRecords[2];       // [this+0x3730]
  u8 _37d8[0x3802 - 0x37d8];
  u16 mRegion : 4;                                // [this+0x3802]
  u16 m_3802_4 : 12;
};
static_assert(sizeof(RawGlobalSave) == 0x3804);

//! @brief Not used by the game. Perhaps a table that has one row and one column.
struct Unk26b0c {
  void reset() {
    for (int i = 0; i < 1; i++) {
      for (int j = 0; j < 1; j++) {
        memset(mData, 0, sizeof(mData));
      }
    }
  }

  u8 mData[0x14f0];
};

//! @brief In-memory copy of rksys.dat.
struct RawSave {
  enum { MAGIC = 0x524b5344, VERSION = 0x30303036 }; // RKSD, 0006

  void readMiiName(wchar_t* dest, u32 licenseId) const;
  void readMiiId(MiiId* dest, u32 licenseId) const;
  void readDwcUserData(DwcUserData* dest, u32 licenseId) const;
  void readFriends(Friends* dest, u32 licenseId) const;
  void readCup(License::Cup* dest, u32 licenseId, u32 engineClass,
      u32 cupId) const;
  void readLeaderboardEntry(License::LeaderboardEntry* dest, u32 licenseId,
      u32 rank, u32 slotId) const;
  void readUnk55c0(License::Unk5920* dest, u32 licenseId, u32 idx) const;
  void readUnlockFlags(UnlockFlags* dest, u32 licenseId) const;
  void readPbGhostFlags(u32* dest, u32 licenseId) const;
  void readDownloadedGhostFlags(u32* dest, u32 licenseId) const;
  bool readHasCompetitionGhost(u32 licenseId) const;
  void readStaffGhostFlags(License::StaffGhostFlags* dest, u32 licenseId,
      u32 difficulty) const;
  bool readUnk1bc31(u32 licenseId) const;
  void readVr(Rating* dest, u32 licenseId) const;
  void readBr(Rating* dest, u32 licenseId) const;
  u32 readOfflineVsWins(u32 licenseId) const;
  u32 readOfflineVsLosses(u32 licenseId) const;
  u32 readOfflineBattleWins(u32 licenseId) const;
  u32 readOfflineBattleLosses(u32 licenseId) const;
  u32 readWifiVsWins(u32 licenseId) const;
  u32 readWifiVsLosses(u32 licenseId) const;
  u32 readWifiBattleWins(u32 licenseId) const;
  u32 readWifiBattleLosses(u32 licenseId) const;
  u32 readGhostRaceWins(u32 licenseId) const;
  u32 readGhostRaceLosses(u32 licenseId) const;
  u32 readRaceCount(u32 licenseId) const;
  u32 readBattleCount(u32 licenseId) const;
  u32 readWheelRaceCount(u32 licenseId) const;
  u32 readWheelBattleCount(u32 licenseId) const;
  f32 readDistance(u32 licenseId) const;
  u32 readSentChallengeCount(u32 licenseId) const;
  u32 readReceivedChallengeCount(u32 licenseId) const;
  u32 readDeliveredHitCount(u32 licenseId) const;
  u32 readReceivedHitCount(u32 licenseId) const;
  u32 readTrickCount(u32 licenseId) const;
  u32 readFirstPlaceCount(u32 licenseId) const;
  f32 readFirstPlaceDistance(u32 licenseId) const;
  f32 readVsDistance(u32 licenseId) const;
  u16 readCompetitionCount(u32 licenseId) const;
  u16 readCharacterRaceCount(u16 characterId, u32 licenseId) const;
  u16 readVehicleRaceCount(u16 vehicleId, u32 licenseId) const;
  u16 readCourseRaceCount(u16 courseId, u32 licenseId) const;
  u16 readArenaBattleCount(u16 arenaId, u32 licenseId) const;
  u32 readUnk55f0(u32 licenseId, u8 idx0, u32 idx1) const;
  u32 readDriftType(u32 licenseId) const;
  u32 readEngineClass(u32 ruleset, u32 licenseId) const;
  u32 readCpuDifficulty(u32 ruleset, u32 licenseId) const;
  u32 readVehicleClass(u32 ruleset, u32 licenseId) const;
  u32 readCourseSelection(u32 ruleset, u32 licenseId) const;
  u32 readItemFrequency(u32 ruleset, u32 licenseId) const;
  u32 readRoundCount(u32 ruleset, u32 licenseId) const;
  void readUnk5630(License::Unk9188* dest, u16 idx, u32 licenseId) const;
  bool readUnk1bc(Time* dest, u32* _1bc_1, u32 licenseId);
  void readDate(u8* year, u8* month, u8* day, u32 licenseId) const;
  u8 readUnk5680(int idx, u32 licenseId) const;
  void readMii(RawMii* dest, u32 licenseId) const;
  bool readUnk5680_31(u32 licenseId) const;
  void writeMiiName(const wchar_t* miiName, u32 licenseId);
  void writeMiiId(const MiiId& miiId, u32 licenseId);
  void writeDwcUserData(const DwcUserData& userData, u32 licenseId);
  void writeFriends(const Friends& friends, u32 licenseId);
  void writeCup(const License::Cup& cup, u32 licenseId, u32 engineClass,
      u32 cupId);
  void writeLeaderboardEntry(const License::LeaderboardEntry& entry,
      u32 licenseId, u32 rank, u32 slotId);
  void writeUnk55c0(const License::Unk5920& src, u32 licenseId, u32 idx);
  void writeUnlockFlags(const UnlockFlags& unlockFlags, u32 licenseId);
  void writePbGhostFlags(u32 flags, u32 licenseId);
  void writeDownloadedGhostFlags(u32 flags, u32 licenseId);
  void writeHasCompetitionGhost(bool hasGhost, u32 licenseId);
  void writeUnk1bc31(bool val, u32 licenseId);
  void writeVr(const Rating& vr, u32 licenseId);
  void writeBr(const Rating& br, u32 licenseId);
  void writeOfflineVsWins(u32 val, u32 licenseId);
  void writeOfflineVsLosses(u32 val, u32 licenseId);
  void writeOfflineBattleWins(u32 val, u32 licenseId);
  void writeOfflineBattleLosses(u32 val, u32 licenseId);
  void writeWifiVsWins(u32 val, u32 licenseId);
  void writeWifiVsLosses(u32 val, u32 licenseId);
  void writeWifiBattleWins(u32 val, u32 licenseId);
  void writeWifiBattleLosses(u32 val, u32 licenseId);
  void writeGhostRaceWins(u32 val, u32 licenseId);
  void writeGhostRaceLosses(u32 val, u32 licenseId);
  void writeRaceCount(u32 val, u32 licenseId);
  void writeBattleCount(u32 val, u32 licenseId);
  void writeWheelRaceCount(u32 val, u32 licenseId);
  void writeWheelBattleCount(u32 val, u32 licenseId);
  void writeDistance(f32 val, u32 licenseId);
  void writeSentChallengeCount(u32 val, u32 licenseId);
  void writeReceivedChallengeCount(u32 val, u32 licenseId);
  void writeDeliveredHitCount(u32 val, u32 licenseId);
  void writeReceivedHitCount(u32 val, u32 licenseId);
  void writeTrickCount(u32 val, u32 licenseId);
  void writeFirstPlaceCount(u32 val, u32 licenseId);
  void writeFirstPlaceDistance(f32 val, u32 licenseId);
  void writeVsDistance(f32 val, u32 licenseId);
  void writeCompetitionCount(u16 val, u32 licenseId);
  void writeCharacterRaceCount(u16 characterId, u16 val, u32 licenseId);
  void writeVehicleRaceCount(u16 vehicleId, u16 val, u32 licenseId);
  void writeCourseRaceCount(u16 courseId, u16 val, u32 licenseId);
  void writeArenaBattleCount(u16 arenaId, u16 val, u32 licenseId);
  void writeUnk55f0(u32 licenseId, u32 val, u8 idx0, u32 idx1);
  void writeStaffGhostFlags(const License::StaffGhostFlags& flags,
      u32 licenseId, u32 difficulty);
  void writeDriftType(u32 driftType, u32 licenseId);
  void writeEngineClass(u32 ruleset, u32 engineClass, u32 licenseId);
  void writeCpuDifficulty(u32 ruleset, u32 cpuDifficulty, u32 licenseId);
  void writeVehicleClass(u32 ruleset, u32 vehicleClass, u32 licenseId);
  void writeCourseSelection(u32 ruleset, u32 courseSelection, u32 licenseId);
  void writeItemFrequency(u32 ruleset, u32 itemFrequency, u32 licenseId);
  void writeRoundCount(u32 ruleset, u32 roundCount, u32 licenseId);
  void writeUnk5630(const License::Unk9188& src, u16 idx, u32 licenseId);
  void writeUnk1bc(const Time& time, u32 _1bc_1, u32 licenseId);
  void writeDate(u8 year, u8 month, u8 day, u32 licenseId);
  void writeUnk5680(int idx, u8 val, u32 licenseId);
  void writeMii(const RawMii& mii, u32 licenseId);
  void writeUnk5680_31(bool val, u32 licenseId);
  void writeMagic(u32 licenseId);
  void reset();
  void updateCrc();
  bool isCrcValid() const;
  bool isMagicValid() const;
  bool isRegionValid() const;

  void initLicense(u32 id, const MiiId& miiId, const wchar_t* miiName) {
    RawLicense* license = getLicense(id);
    license->reset();
    mLicenses[id].mMiiId = miiId;
    memcpy(license->mMiiName, miiName, sizeof(license->mMiiName));
    license->mMagic = RawLicense::MAGIC;
  }

  const RawLicense* getLicense(u32 id) const { return &mLicenses[id]; }
  RawLicense* getLicense(u32 id) { return &mLicenses[id]; }

  u32 mMagic;                                     // [this+0x00000]
  u32 mVersion;                                   // [this+0x00004]
  RawLicense mLicenses[LICENSE_COUNT];            // [this+0x00008]
  RawGlobalSave mGlobal;                          // [this+0x23308]
  Unk26b0c m_26b0c;                               // [this+0x26b0c]
  u32 mCrc;                                       // [this+0x27ffc]
};
static_assert(sizeof(RawSave) == 0x28000);

//! @brief The part of the save file that all licenses share.
class GlobalSave {
public:
  GlobalSave() : m_00(false), mRaw(nullptr) {}

  //! The records of the rankings: region 0 is the own region, 1 the world.
  BOOL getRecord(CourseId courseId, u32 region, Time* time) const {
    s16 slotId = getSlotForCourseId(courseId);
    if (slotId < 0) {
      return false;
    }
    return mRaw->mGlobal.readRecord(time, slotId, region);
  }

  BOOL getRecordMii(CourseId courseId, u32 region, RawMii* mii) const {
    s16 slotId = getSlotForCourseId(courseId);
    if (slotId < 0) {
      return false;
    }
    return mRaw->mGlobal.readRecordMii(mii, slotId, region);
  }

  BOOL hasRecord(CourseId courseId, u32 region) const {
    s16 slotId = getSlotForCourseId(courseId);
    if (slotId < 0) {
      return false;
    }
    return mRaw->mGlobal.mRecords[static_cast<u16>(slotId)][region].mIsValid;
  }

  void setRecord(CourseId courseId, u32 region, const Time& time,
      const RawMii& mii) {
    s16 slotId = getSlotForCourseId(courseId);
    if (slotId < 0) {
      return;
    }
    mRaw->mGlobal.writeRecord(slotId, region, time, mii);
  }

  //! Only the records of the last competition are kept, for the same two regions.
  BOOL getCompetitionRecordId(s32 region, s32* competitionId) const {
    const RawGlobalSave& global = mRaw->mGlobal;
    if (global.mCompetitionRecords[region].mIsValid == true) {
      *competitionId = global.mCompetitionRecords[region].mCompetitionId;
      return TRUE;
    }
    return FALSE;
  }

  BOOL getCompetitionRecord(s32 region, RecordTime* time) const {
    return mRaw->mGlobal.readCompetitionRecord(time, region);
  }

  BOOL getCompetitionRecordMii(s32 region, RawMii* mii) const {
    return mRaw->mGlobal.readCompetitionRecordMii(mii, region);
  }

  BOOL hasCompetitionRecord(s32 region) const {
    return mRaw->mGlobal.mCompetitionRecords[region].mIsValid;
  }

  void setCompetitionRecord(s32 region, const s32& competitionId, const Time& time,
      const RawMii& mii) {
    mRaw->mGlobal.writeCompetitionRecord(region, competitionId, time, mii);
  }

  bool m_00;
  RawSave* mRaw;                                  // [this+0x4]
};

class SaveDataManager {
private:
  EGG::TDisposer<SaveDataManager> mDisposer;      // [this+0x00000]

  // The vtable pointer is at [this+0x00010].
public:
  // -1 when no license is chosen
  s16 getCurrentLicenseId() const { return mCurrentLicenseId; }

  License* getCurrentLicense() {
    return mCurrentLicenseId >= 0 ? &mLicenses[static_cast<u8>(mCurrentLicenseId)] : nullptr;
  }

  GlobalSave& getGlobalSave() { return mGlobalSave; }

  //! @return The ghost that was loaded last, or null if it is damaged.
  RawGhostFile* getRawGhostFile() const {
    return mRawGhostFile->isValid() ? mRawGhostFile : nullptr;
  }

  bool hasRawGhostFile() const { return mRawGhostFile->isValid(); }

  //! @brief Whether the ghost that was loaded last is intact and was driven on the course.
  bool hasRawGhostFile(u32 courseId) const {
    return mRawGhostFile->isValidFor(courseId);
  }

  bool isBusy() const { return mIsBusy; }

  //! @return The result of the last task: 0 if it went well.
  s32 getResult() const { return mResult; }

  bool hasLicense(u8 licenseId) const { return mRaw->getLicense(licenseId)->isMagicValid(); }
  //! @brief Inline form of checkLicenseMagic().
  bool isLicenseMagicValid(u32 licenseId) const { return mRaw->getLicense(licenseId)->isMagicValid(); }

  //! Whether the console has a save file of Super Mario Galaxy.
  bool hasGalaxySave() const { return mBannerType; }

  static SaveDataManager* spInstance;

  static SaveDataManager* createInstance();
  static void destroyInstance();
  SaveDataManager();
  virtual ~SaveDataManager();
  void resetSync();
  void request(EGG::TaskThread::TFunction task);
  static void initTask(void*);
  void init();
  void initAsync();
  static void saveLicensesTask(void*);
  s32 writeRaw();
  void saveLicenses();
  void writeLicenses();
  void saveLicensesAsync();
  void selectLicense(u32 licenseId);
  bool checkLicenseMagic(u32 licenseId) const;
  bool readLicense(u32 licenseId, License& license);
  void writeLicense(u32 licenseId, const License& license);
  void eraseLicense(u8 licenseId);
  void createLicense(u8 licenseId, const MiiId& miiId, const wchar_t* miiName);
  u32 getGhostOffset(u32 licenseId, s32 type, u8 idx) const;
  static void loadGhostTask(void*);
  void loadGhost();
  void loadGhostAsync(u32 licenseId, s32 type, u8 idx, s32 courseId);
  static void loadAllGhostHeadersTask(void*);
  void loadAllGhostHeaders();
  void loadAllGhostHeadersAsync(u32 licenseId, GhostFileGroup* group);
  static void saveGhostTask(void*);
  void saveGhost();
  void saveGhostAsync(u32 licenseId, s32 type, u8 idx,
      const GhostFile* ghostFile, bool shouldSaveRaw);
  static void eraseGhostTask(void*);
  void eraseGhost();
  void eraseGhostAsync(u32 licenseId, s32 type, u8 idx, s32 courseId);
  u8 getLicenseCount() const;
  void getUnlockFlagsUnion(UnlockFlags* dest) const;
  static void resetTask(void*);
  void resetFile();
  void resetAsync();

  bool isGCRumbleEnabled() const {
    return mGlobalSave.mRaw->mGlobal.mFlags.m[0] & RawGlobalSave::FLAG_GC_RUMBLE;
  }

  bool isLocationShared() const {
    return mGlobalSave.mRaw->mGlobal.mFlags.m[0] &
           RawGlobalSave::FLAG_SHARE_LOCATION;
  }

  //! @brief 1 if the player lets the game use the message service of the console, else 0.
  u32 getMessageServiceFlag() const { return (mGlobalSave.mRaw->mGlobal.mFlags.m[0] >> 3) & 1; }

  //! @brief Whether Miis of other players may be shown.
  //! @brief areMiisShown as the flag itself.
  BOOL getShowMiisFlag() const {
    return mGlobalSave.mRaw->mGlobal.mFlags.m[0] & RawGlobalSave::FLAG_SHOW_MIIS;
  }
  bool areMiisShown() const {
    return mGlobalSave.mRaw->mGlobal.mFlags.m[0] & RawGlobalSave::FLAG_SHOW_MIIS;
  }

  License* getLicense(u32 licenseId) { return &mLicenses[licenseId]; }

private:
  void setResult(s32 result) {
    mIsBusy = false;
    mResult = result;
  }

  void reloadLicense(u32 licenseId) {
    readLicense(licenseId, mLicenses[licenseId]);
  }

  void readLicenses() {
    for (u8 i = 0; i < LICENSE_COUNT; i++) {
      if (mIsLoaded) {
        readLicense(i, mLicenses[i]);
      } else {
        mLicenses[i].setIsValid(false);
      }
    }
  }

  inline s32 writeRawGhostFile();

  RawSave* mRaw;                                  // [this+0x00014]
  RawGhostFile* mRawGhostFile;                    // [this+0x00018]
  EGG::TaskThread* mTaskThread;                   // [this+0x0001c]
  u32 mGhostOffset;                               // [this+0x00020]
  u8 mShouldSaveRaw;                            // [this+0x00024]
  GhostFileGroup* mGhostFileGroup;                // [this+0x00028]
  u8 _0002c[0x34 - 0x2c];
  u8 mBannerType;                                 // [this+0x00034]
  s16 mCurrentLicenseId;                          // [this+0x00036]
  License mLicenses[LICENSE_COUNT];               // [this+0x00038]
  GlobalSave mGlobalSave;                         // [this+0x24ff8]
  volatile bool mIsBusy;                          // [this+0x25000]
  bool mIsLoaded;                                 // [this+0x25001]
  bool mCanSave;                                  // [this+0x25002]
  volatile s32 mResult;                                    // [this+0x25004]
};
static_assert(sizeof(SaveDataManager) == 0x25008);

} // namespace System
