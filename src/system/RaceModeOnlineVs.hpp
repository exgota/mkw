#pragma once

#include "GhostFile.hpp"
#include "PacketField.hpp"
#include "RaceMode.hpp"

// The members were first described by Pulsar (MIT license, Copyright (c) 2023 MelgMKW,
// GameModeData.hpp).

namespace System {

//! A player, 4 bits
class PlayerIdField : public PacketField<u8> {
public:
  PlayerIdField(const u8& value_) : PacketField<u8>(value_) {}
  ~PlayerIdField() override {}

  s32 getBitCount() override { return 4; }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 pack(void* buffer, s32 bitPosition) override {
    u8 packedValue = value;
    return fn_1_1C7B8(&packedValue, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition, sizeof(packedValue));
  }
};

//! The minutes of a finish time, 6 bits
class MinutesField : public PacketField<u8> {
public:
  MinutesField(const u8& value_) : PacketField<u8>(value_) {}
  ~MinutesField() override {}

  s32 getBitCount() override { return 6; }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 pack(void* buffer, s32 bitPosition) override {
    u8 packedValue = value;
    return fn_1_1C7B8(&packedValue, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition, sizeof(packedValue));
  }
};

//! The seconds of a finish time, 6 bits
class SecondsField : public PacketField<u8> {
public:
  SecondsField(const u8& value_) : PacketField<u8>(value_) {}
  ~SecondsField() override {}

  s32 getBitCount() override { return 6; }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 pack(void* buffer, s32 bitPosition) override {
    u8 packedValue = value;
    return fn_1_1C7B8(&packedValue, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition, sizeof(packedValue));
  }
};

//! The milliseconds of a finish time, 10 bits
class MillisecondsField : public PacketField<u16> {
public:
  MillisecondsField(const u16& value_) : PacketField<u16>(value_) {}
  ~MillisecondsField() override {}

  s32 getBitCount() override { return 10; }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 pack(void* buffer, s32 bitPosition) override {
    u16 packedValue = value;
    return fn_1_1C7B8(&packedValue, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition, sizeof(packedValue));
  }
};

//! A set of players, 13 bits
class PlayerMaskField : public PacketField<u16> {
public:
  PlayerMaskField(const u16& value_) : PacketField<u16>(value_) {}
  ~PlayerMaskField() override {}

  s32 getBitCount() override { return 13; }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 pack(void* buffer, s32 bitPosition) override {
    u16 packedValue = value;
    return fn_1_1C7B8(&packedValue, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition, sizeof(packedValue));
  }
};

//! A race over Wi-Fi: every console tells the others when its own players reach the goal.
class RaceModeOnlineVs : public RaceMode {
public:
  inline RaceModeOnlineVs(RaceManager* raceManager_);

  bool canEndRace() override;
  void endRace() override;
  void calc() override;
  void calcPosition() override;
  void init() override;
  bool tryEndRace(u32 doneCount, u32 playerCount) override;

private:
  enum { LOCAL_PLAYER_COUNT = 2, NO_PLAYER = 0xff };

  u8 getLocalPlayerId(u8 i) const { return mLocalPlayerIds[i]; }

  //! What the console of a player last said
  struct PlayerState {
    Time finishTime;
    u16 finishedPlayers;     //!< 0x0c The players whose time this console has
    u16 confirmedPlayers;    //!< 0x0e The players whose time every console has
    u16 disconnectedPlayers; //!< 0x10
    u16 playersAhead;        //!< 0x12
  };

  void readPacket(u32 playerId);
  void finishConfirmedPlayers();
  s32 writePacket();
  void endLocalPlayers(u32 reason);
  bool checkRemainingTime();
  bool checkTimeUp();
  bool checkSlowPlayers();
  bool checkPlayersWithoutProgress();
  bool checkInactivePads();

  PlayerState mStates[12]; //!< 0x008
  u32 mPacket[4];          //!< 0x0f8
  u8 mLocalPlayerIds[LOCAL_PLAYER_COUNT];
  u8 mRemotePlayers; //!< 0x10a One bit per player
  u8 mLocalPlayerCount;
  u32 mWaitFrames; //!< 0x10c Frames since the first player has finished
  u32 mTimeLimit;  //!< 0x110 Milliseconds after which a race with a winner is stopped

public:
  bool mIsPlayerIdle; //!< 0x114 Set after a player of this console has not moved for a while.

private:
  u16 mSlowFrames[LOCAL_PLAYER_COUNT];       //!< 0x116
  u16 mStoppedFrames[LOCAL_PLAYER_COUNT];    //!< 0x11a
  f32 mBestCompletion[LOCAL_PLAYER_COUNT];   //!< 0x120
  u16 mNoProgressFrames[LOCAL_PLAYER_COUNT]; //!< 0x128

  PlayerIdField mPlayerId;               //!< 0x12c
  MinutesField mMinutes;                 //!< 0x134
  SecondsField mSeconds;                 //!< 0x13c
  MillisecondsField mMilliseconds;       //!< 0x144
  PlayerMaskField mFinishedPlayers;      //!< 0x14c
  PlayerMaskField mConfirmedPlayers;     //!< 0x154
  PlayerMaskField mDisconnectedPlayers;  //!< 0x15c
  PlayerCountField mPlayerCount;         //!< 0x164
  PlayerMaskField mPlayersAhead;         //!< 0x16c
};
static_assert(sizeof(RaceModeOnlineVs) == 0x174);

} // namespace System
