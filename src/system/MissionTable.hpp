#pragma once

#include <rk_types.h>
#include <string.h>

namespace EGG {
class Heap;
}

namespace System {

//! @brief One mission of a KMT file.
//!
//! The same fields as CompetitionSettings, but copied member by member.
struct MissionRecord {
  MissionRecord() { memset(this, 0, sizeof(*this)); }

  u16 mMissionRunFile;                            // [this+0x00] 3 -> mr03.szs
  u16 mObjective;                                 // [this+0x02]
  u8 mCourseId;                                   // [this+0x04]
  u8 mCharacterId;                                // [this+0x05]
  u8 mVehicleId;                                  // [this+0x06]
  u8 mEngineClass;                                // [this+0x07]
  u32 _08;                                        // [this+0x08]
  u32 _0c;                                        // [this+0x0c]
  u8 _10[8];                                      // [this+0x10]
  u8 _18, _19, _1a, _1b;                          // [this+0x18]
  u32 _1c;                                        // [this+0x1c]
  u8 _20[8];                                      // [this+0x20]
  u8 _28, _29, _2a, _2b;                          // [this+0x28]
  u16 mTimeLimit;                                 // [this+0x2c]
  u8 _2e;                                         // [this+0x2e]
  u8 mControllerRestriction;                      // [this+0x2f]
  u32 mScoreRequired;                             // [this+0x30]
  u32 mRankScore0;                                // [this+0x34]
  u32 mRankScore1;                                // [this+0x38]
  u32 mRankScore2;                                // [this+0x3c]
  u32 mRankScore3;                                // [this+0x40]
  u32 mRankScore4;                                // [this+0x44]
  u16 mCameraAngle;                               // [this+0x48]
  u16 _4a[4];                                     // [this+0x4a]
  u16 _52;                                        // [this+0x52]
  u32 _54;                                        // [this+0x54]
  u16 mCpuCount;                                  // [this+0x58]
  u8 mCpuCombinations[16];                        // [this+0x5a]
  u8 _6a, _6b, _6c, _6d, _6e, _6f;                // [this+0x6a]
};
static_assert(sizeof(MissionRecord) == 0x70);

//! @brief The header of a KMT file, followed by its missions.
struct MissionFile {
  char mMagic[4];                                 // [this+0x00]
  u32 mVersion;                                   // [this+0x04]
  u16 mRecordCount;                               // [this+0x08]
  u8 _0a[0x10 - 0x0a];
  MissionRecord mRecords[1];                      // [this+0x10]
};

//! @brief The table of the missions, a KMT file.
class MissionTable {
public:
  MissionTable() : mFile(nullptr) {}
  void load(EGG::Heap* heap);

  MissionRecord getRecord(s32 index) const { return mFile->mRecords[index]; }

  MissionFile* mFile;                             // [this+0x00]
};
static_assert(sizeof(MissionTable) == 0x4);

} // namespace System
