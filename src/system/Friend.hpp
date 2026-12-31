#pragma once

#include <system/RawFriend.hpp>
#include <system/SaveDataManager.hpp>

namespace System {

//! @brief A friend that was read from the save data.
class Friend {
public:
  Friend() { mData.reset(); }
  virtual ~Friend();                              // [vt+0x08]

  //! @return Whether there is a friend in the save data.
  bool load(const RawFriend& src);
  void store(RawFriend* dest) const;

  //! @brief Start a new friend, who has not sent any data yet.
  void init(u8 idx, const u64* friendCode);

  void getCourseTime(License::LeaderboardEntry* dest, CourseId courseId) const;
  void setCourseTime(const License::LeaderboardEntry& entry, CourseId courseId);

  //! @brief Set what the friend sends of the player.
  void setPlayer(const RawMii& mii, u32 country, u16 longitude, u16 latitude,
      u64 wiiId, u8 region);

  void addLoss();
  void addWin();

  bool hasFriendCode(const u64* friendCode) const;

  //! @return The index of the competition, or -1.
  int findCompetition(s32 id) const;
  bool setCompetitionTime(u32 id, const Time& time, u32 _4_25);

  RawFriend mData;                                // [this+0x08]
};
static_assert(sizeof(Friend) == 0x1c8);

} // namespace System
