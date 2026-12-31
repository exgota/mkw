#pragma once

#include <string.h>

#include <rk_types.h>

#include <decomp.h>

#include <system/Mii.hpp>

namespace System {

//! @brief What the save data knows of a friend.
struct RawFriend {
  enum { COMPETITION_COUNT = 10, COURSE_COUNT = 32 };
  enum { DEFAULT_RATING = 5000 };

  //! @brief Best time in a competition.
  struct Competition {
    u32 mId;                                      // [this+0x0]
    u32 m_4_0 : 1;                                // [this+0x4]
    u32 mMinutes : 7;
    u32 mSeconds : 7;
    u32 mMilliseconds : 10;
    u32 m_4_25 : 3;
    u32 m_4_28 : 4;
  };

  //! @brief Best time on a course.
  struct CourseTime {
    u32 mMinutes : 7;                             // [this+0x0]
    u32 mSeconds : 7;
    u32 mMilliseconds : 10;
    u32 mVehicleId : 6;
    u32 m_0_30 : 2;
    u32 mIsValid : 1;                             // [this+0x4]
    u32 mCharacterId : 6;
    u32 mControllerId : 3;
    u32 m_4_10 : 22;
  };

  enum Flag {
    FLAG_VALID = 0x1,
    FLAG_PENDING = 0x2, //!< The friend has not sent any data yet.
  };

  enum Status {
    STATUS_NONE = 0,
    STATUS_PENDING = 1,
    STATUS_FRIEND = 2,
  };

  void reset() { memset(this, 0, sizeof(RawFriend)); }

  bool isValid() const { return mFlags & FLAG_VALID; }

  Status getStatus() const {
    if (!isValid()) {
      return STATUS_NONE;
    }
    if (mFlags & FLAG_PENDING) {
      return STATUS_PENDING;
    }
    return STATUS_FRIEND;
  }

  u64 mFriendCode;                                // [this+0x00]
  u64 mWiiId;                                     // [this+0x08]
  u16 mFlags;                                     // [this+0x10]
  u16 mLosses; //!< Races lost against this friend.  [this+0x12]
  u16 mWins;                                      // [this+0x14]
  u16 mVr;                                        // [this+0x16]
  u16 mBr;                                        // [this+0x18]
  RawMii mMii;                                    // [this+0x1a]
  u8 mIdx;                                        // [this+0x66]
  u8 mRegion;                                     // [this+0x67]
  u32 mCountry;                                   // [this+0x68]
  u16 mLongitude;                                 // [this+0x6c]
  u16 mLatitude;                                  // [this+0x6e]
  Competition mCompetitions[COMPETITION_COUNT];   // [this+0x70]
  CourseTime mCourseTimes[COURSE_COUNT];          // [this+0xc0]
};
static_assert(sizeof(RawFriend) == 0x1c0);

struct RawFriends {
  enum { FRIEND_COUNT = 30 };

  RawFriend mFriends[FRIEND_COUNT];               // [this+0x0000]
  u8 mDwcFriends[FRIEND_COUNT][0xc];              // [this+0x3480]
};
static_assert(sizeof(RawFriends) == 0x35e8);

} // namespace System
