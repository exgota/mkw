#include <system/Friend.hpp>

namespace System {

Friend::~Friend() {}

bool Friend::load(const RawFriend& src) {
  if (src.isValid()) {
    memcpy(&mData, &src, sizeof(mData));
    return true;
  }
  return false;
}

void Friend::store(RawFriend* dest) const {
  memcpy(dest, &mData, sizeof(mData));
}

void Friend::init(u8 idx, const u64* friendCode) {
  mData.reset();
  memcpy(&mData.mFriendCode, friendCode, sizeof(mData.mFriendCode));
  mData.mFlags |= RawFriend::FLAG_VALID | RawFriend::FLAG_PENDING;
  mData.mVr = RawFriend::DEFAULT_RATING;
  mData.mBr = RawFriend::DEFAULT_RATING;
  mData.mIdx = idx;
}

void Friend::getCourseTime(License::LeaderboardEntry* dest, CourseId courseId) const {
  s16 slotId = getSlotForCourseId(courseId);
  if (mData.isValid() && (u16)slotId <= RawFriend::COURSE_COUNT - 1 &&
      mData.mCourseTimes[slotId].mIsValid == true) {
    dest->mMii = mData.mMii;
    dest->mTime.set(mData.mCourseTimes[slotId].mMinutes,
        mData.mCourseTimes[slotId].mSeconds, mData.mCourseTimes[slotId].mMilliseconds);
    dest->mCharacterId = mData.mCourseTimes[slotId].mCharacterId;
    dest->mVehicleId = mData.mCourseTimes[slotId].mVehicleId;
    dest->mControllerId = mData.mCourseTimes[slotId].mControllerId;
  } else {
    dest->mTime.setIsValid(false);
  }
}

void Friend::setCourseTime(const License::LeaderboardEntry& entry, CourseId courseId) {
  s16 slotId = getSlotForCourseId(courseId);
  if ((u16)slotId > RawFriend::COURSE_COUNT - 1) {
    return;
  }
  if (entry.mTime.mIsValid) {
    mData.mCourseTimes[slotId].mMinutes = entry.mTime.getClampedMinutes();
    mData.mCourseTimes[slotId].mSeconds = entry.mTime.getClampedSeconds();
    mData.mCourseTimes[slotId].mMilliseconds = entry.mTime.getClampedMilliseconds();
    mData.mCourseTimes[slotId].mCharacterId = entry.mCharacterId;
    mData.mCourseTimes[slotId].mVehicleId = entry.mVehicleId;
    mData.mCourseTimes[slotId].mControllerId = entry.mControllerId;
    mData.mCourseTimes[slotId].mIsValid = true;
  } else {
    mData.mCourseTimes[slotId].mIsValid = false;
  }
}

void Friend::setPlayer(const RawMii& mii, u32 country, u16 longitude, u16 latitude,
                       u64 wiiId, u8 region) {
  mData.mMii = mii;
  mData.mFlags &= ~RawFriend::FLAG_PENDING;
  mData.mCountry = country;
  mData.mLongitude = longitude;
  mData.mLatitude = latitude;
  mData.mWiiId = wiiId;
  mData.mRegion = region;
}

void Friend::addLoss() {
  if (mData.mLosses < 0xffff) {
    mData.mLosses++;
  }
}

void Friend::addWin() {
  if (mData.mWins < 0xffff) {
    mData.mWins++;
  }
}

bool Friend::hasFriendCode(const u64* friendCode) const {
  if (mData.isValid()) {
    return memcmp(friendCode, &mData.mFriendCode, sizeof(mData.mFriendCode)) == 0;
  }
  return false;
}

int Friend::findCompetition(s32 id) const {
  for (u8 i = 0; i < RawFriend::COMPETITION_COUNT; i++) {
    if (id == (s32)mData.mCompetitions[i].mId) {
      return i;
    }
  }
  return -1;
}

bool Friend::setCompetitionTime(u32 id, const Time& time, u32 _4_25) {
  s16 idx = -1;
  for (u8 i = 0; i < RawFriend::COMPETITION_COUNT; i++) {
    if (idx == -1 && mData.mCompetitions[i].mId == -1) {
      idx = i;
    } else if (id == mData.mCompetitions[i].mId) {
      idx = i;
      break;
    }
  }

  // Replace the oldest competition when there is no free entry.
  if (idx < 0) {
    u32 minId = id;
    for (u8 i = 0; i < RawFriend::COMPETITION_COUNT; i++) {
      if (mData.mCompetitions[i].mId < minId) {
        idx = i;
        minId = mData.mCompetitions[i].mId;
      }
    }
    if (idx < 0) {
      return false;
    }
  }

  mData.mCompetitions[idx].mId = id;
  mData.mCompetitions[idx].mMinutes = time.getClampedMinutes();
  mData.mCompetitions[idx].mSeconds = time.getClampedSeconds();
  mData.mCompetitions[idx].mMilliseconds = time.getClampedMilliseconds();
  mData.mCompetitions[idx].m_4_25 = _4_25;
  return true;
}

int Friends::findFree() const {
  for (u8 i = 0; i < RawFriends::FRIEND_COUNT; i++) {
    Friend entry;
    entry.load(mData.mFriends[i]);
    if (!entry.mData.isValid()) {
      return i;
    }
  }
  return -1;
}

void Friends::merge(u32 srcIdx, u32 destIdx) {
  Friend src;
  Friend dest;
  bool hasDest = dest.load(mData.mFriends[destIdx]);
  bool hasSrc = src.load(mData.mFriends[srcIdx]);

  if (!hasDest) {
    mData.mFriends[destIdx].reset();
    if (!hasSrc) {
      mData.mFriends[srcIdx].reset();
    }
  } else if (!hasSrc) {
    copy(srcIdx, destIdx);
    mData.mFriends[srcIdx].reset();
  } else if (src.mData.getStatus() != RawFriend::STATUS_FRIEND &&
             dest.mData.getStatus() == RawFriend::STATUS_FRIEND) {
    copy(srcIdx, destIdx);
    mData.mFriends[srcIdx].reset();
  } else {
    mData.mFriends[destIdx].reset();
  }
}

void Friends::copy(u32 srcIdx, u32 destIdx) {
  memcpy(&mData.mFriends[destIdx], &mData.mFriends[srcIdx], sizeof(mData.mFriends[destIdx]));
  mData.mFriends[destIdx].mIdx = srcIdx;
}

} // namespace System
