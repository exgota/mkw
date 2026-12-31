#include "net/NetManager.hpp"

#include <rk_types.h>
#include <rvl/os/os.h>

// Matchmaking VR/BR search range and SAKE friend-status callback handler;
// NetManager layout informed by Pulsar (MIT license, Copyright (c) 2023 MelgMKW).

namespace System {
struct Nwc24Manager;
extern Nwc24Manager* ptr_Nwc24Manager;
} // namespace System

namespace Net {

struct RatingRangeEntry {
  u16 m_upperDelta;
  u16 m_lowerDelta;
};

struct RatingRangeTable {
  RatingRangeEntry m_entries[5];
};

struct MatchMakingRange {
  RatingRangeTable m_ranges[2]; // VR, BR
};
static_assert(sizeof(MatchMakingRange) == 0x28);

struct SakeGetRecordEntry {
  u32 m_value;
  u8 _04[0x18];
};
static_assert(sizeof(SakeGetRecordEntry) == 0x1c);

struct SakeGetRecordsInfo {
  s32 m_result;
  u32 m_count;
  SakeGetRecordEntry* m_entries;
};

} // namespace Net

extern "C" {
bool fn_1_1664B8(System::Nwc24Manager* nwc24, void* outRanges);
void NetManager_setFriendsAddedBack(Net::NetManager* netMgr, const u32* friendStatusData, u32 count);

extern Net::RatingRangeTable lbl_1_data_DD98;
}

namespace Net {

static inline void resetRangesImpl(MatchMakingRange* self) {
  RatingRangeTable defaults = lbl_1_data_DD98;
  for (int mode = 0; mode < 2; mode++) {
    for (int i = 0; i < 5; i++) {
      self->m_ranges[mode].m_entries[i] = defaults.m_entries[i];
    }
  }
}

} // namespace Net

extern "C" u32 RatingRangeMaker_getRatingGroup(const Net::MatchMakingRange* self, u32 rating,
                           u32 mode);
extern "C" void RKNet_setGPError(s32 result);

extern "C" void RatingRangeMaker_init(Net::MatchMakingRange* self) {
  if (!fn_1_1664B8(System::ptr_Nwc24Manager, self)) {
    Net::resetRangesImpl(self);
  }
}

extern "C" u16 RatingRangeMaker_getLowerRange(const Net::MatchMakingRange* self, u32 rating,
                           u32 mode) {
  u32 tier = RatingRangeMaker_getRatingGroup(self, rating, mode);
  const Net::RatingRangeTable* tables = self->m_ranges;
  s32 minRating = (s32)(rating - tables[mode].m_entries[tier].m_lowerDelta);
  if (minRating < 1) {
    minRating = 1;
  }
  return (u16)minRating;
}

extern "C" u16 RatingRangeMaker_getUpperRange(const Net::MatchMakingRange* self, u32 rating,
                           u32 mode) {
  u32 tier = RatingRangeMaker_getRatingGroup(self, rating, mode);
  const Net::RatingRangeTable* tables = self->m_ranges;
  u32 maxRating = rating + tables[mode].m_entries[tier].m_upperDelta;
  if (maxRating > 9999) {
    maxRating = 9999;
  }
  return (u16)maxRating;
}

extern "C" void fn_1_14A300(Net::MatchMakingRange* self) {
  Net::resetRangesImpl(self);
}

extern "C" u32 RatingRangeMaker_getRatingGroup(const Net::MatchMakingRange* self, u32 rating,
                           u32 mode) {
  (void)self;
  const u16 vrBounds[5][2] = {
      {1, 3000},
      {3000, 4250},
      {4250, 5750},
      {5750, 7000},
      {7000, 10000},
  };
  const u16 brBounds[5][2] = {
      {1, 3000},
      {3000, 4250},
      {4250, 5750},
      {5750, 7000},
      {7000, 10000},
  };
  const u16(*bounds)[2] = (mode == 0) ? vrBounds : brBounds;

  u32 tier = 5;
  if (rating >= bounds[0][0] && rating < bounds[0][1]) {
    tier = 0;
  } else if (rating >= bounds[1][0] && rating < bounds[1][1]) {
    tier = 1;
  } else if (rating >= bounds[2][0] && rating < bounds[2][1]) {
    tier = 2;
  } else if (rating >= bounds[3][0] && rating < bounds[3][1]) {
    tier = 3;
  } else if (rating >= bounds[4][0] && rating < bounds[4][1]) {
    tier = 4;
  }
  return tier;
}

extern "C" void RKNet_GPReverseBuddiesListCallback(s32 result, Net::SakeGetRecordsInfo* info,
                            void* param) {
  (void)result;
  Net::NetManager* netMgr = static_cast<Net::NetManager*>(param);
  if (info->m_result == 0) {
    u32 friendData[30] = {0};
    for (u32 i = 0; i < info->m_count; i++) {
      friendData[i] = info->m_entries[i].m_value;
    }
    NetManager_setFriendsAddedBack(netMgr, friendData, info->m_count);
    netMgr->m_connectionState = Net::NetManager::CONNECTION_STATE_IDLE;
  } else {
    RKNet_setGPError(info->m_result);
  }
}

extern "C" void RKNet_setGPError(s32 result) {
  using namespace Net;
  s32 errType;
  s32 errCode;
  switch (result) {
  case 1:
    errType = 9;
    errCode = -1;
    break;
  case 2:
    errType = 9;
    errCode = -2;
    break;
  case 3:
    errType = 6;
    errCode = -10;
    break;
  case 4:
    errType = 6;
    errCode = -20;
    break;
  }

  switch (errType) {
  case 6: {
    NetManager* nm = NetManager::getInstance();
    OSLockMutex(&nm->m_mutex.mutex);
    if (nm->m_disconnectInfo.type != DISCONNECT_TYPE_UNRECOVERABLE_ERROR) {
      nm->m_disconnectInfo.type = DISCONNECT_TYPE_ERROR_CODE;
      nm->m_disconnectInfo.code = -(errCode - 71000);
      nm->m_connectionState = NetManager::CONNECTION_STATE_ERROR;
    }
    OSUnlockMutex(&nm->m_mutex.mutex);
    break;
  }
  case 9: {
    NetManager* nm = NetManager::getInstance();
    OSLockMutex(&nm->m_mutex.mutex);
    if (nm->m_disconnectInfo.type != DISCONNECT_TYPE_UNRECOVERABLE_ERROR) {
      nm->m_disconnectInfo.type = DISCONNECT_TYPE_UNRECOVERABLE_ERROR;
      nm->m_disconnectInfo.code = 0;
      nm->m_connectionState = NetManager::CONNECTION_STATE_ERROR;
    }
    OSUnlockMutex(&nm->m_mutex.mutex);
    break;
  }
  }
}
