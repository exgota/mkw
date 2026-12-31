#pragma once

#include "GhostFile.hpp"
#include "PacketField.hpp"
#include "RaceManager.hpp"
#include "RaceMode.hpp"

// The members and most virtual functions were first described by Pulsar (MIT license,
// Copyright (c) 2023 MelgMKW, GameModeData.hpp).

namespace System {

//! A set of up to 32 groups. Higher numbers are never part of it.
class GroupMask {
public:
  GroupMask() : mBits(0) {}

  bool isSet(u8 group) const { return group < 32 ? (mBits & (1 << group)) != 0 : false; }
  void set(u8 group) {
    if (group < 32) {
      mBits |= 1 << group;
    }
  }
  void clear(u8 group) {
    if (group < 32) {
      mBits &= ~(1 << group);
    }
  }

  u32 mBits;
};

//! What balloon and coin battles have in common.
class RaceModeBattle : public RaceMode {
public:
  RaceModeBattle(RaceManager* raceManager_) : RaceMode(raceManager_) {}

  bool canEndRace() override;
  void calc() override;
  void calcPosition() override;
  MapdataJugemPoint* getJugemPoint(u8 playerId) override;
  void init() override;

  //! Called when a player has been hit by an item of another player.
  virtual void onHit(u8 attackerId, u8 victimId) {}
  //! Called when a player has bumped into another one and takes something away.
  virtual void onSteal(u8 thiefId, u8 victimId) {}
  //! Called when a player has been hit, but not by another player.
  virtual void onAccident(u8 playerId) {}
  //! Called when a player has fallen off the course.
  virtual void onFall(u8 playerId) {}
  //! Called when the connection of a player was lost.
  virtual void onDisconnect(u8 playerId) {}
  //! @return How many frames a player waits the first time
  virtual s16 getFirstWaitFrames() { return 0; }
  //! @return How many frames the wait gets longer each time
  virtual s16 getExtraWaitFrames() { return 0; }
  //! @return How many frames a player waits at most
  virtual s16 getMaxWaitFrames() { return 0; }

  s16 increaseWaitFrames(u8 playerId);
  //! @return Whether all players who are still connected are in the same team.
  bool isOneTeamLeft();
  void calcRespawnGroups();
  //! Notices when nobody has touched the controller of a local player for a while.
  bool checkInactivePads();

protected:
  inline void popBalloon(const RaceConfig* config, u8 attackerId, u8 victimId);
  inline void stealBalloon(const RaceConfig* config, u8 thiefId, u8 victimId);
  inline void popBalloon(u8 playerId);
  inline void dropBalloon(u8 playerId);
  inline void replaceBalloons(u8 playerId);

public:
  GroupMask mRespawnGroups;     //!< 0x08 Where players can come back at the moment
  u16 mJugemPointId;            //!< 0x0c The last one that was used
  u16 mLastRespawnGroup;        //!< 0x0e
  u8 mCheckedGroup;             //!< 0x10 One group is checked per frame.
  f32* mMaxHeights;             //!< 0x14 The highest respawn point of each group
  f32* mMinHeights;             //!< 0x18 The lowest respawn point of each group
  s16 mWaitFrames[12];          //!< 0x1c
  bool mIsPlayerIdle;           //!< 0x34 Set after a player of this console has not moved for a while.
};
static_assert(sizeof(RaceModeBattle) == 0x38);

class RaceModeBalloonBattle : public RaceModeBattle {
public:
  RaceModeBalloonBattle(RaceManager* raceManager_) : RaceModeBattle(raceManager_) {}

  void onHit(u8 attackerId, u8 victimId) override;
  void onSteal(u8 thiefId, u8 victimId) override;
  void onAccident(u8 playerId) override;
  void onFall(u8 playerId) override;
  s16 getFirstWaitFrames() override { return raceManager->kmgFile->data->balloonFirstWait * 60; }
  s16 getExtraWaitFrames() override { return raceManager->kmgFile->data->balloonExtraWait * 60; }
  s16 getMaxWaitFrames() override { return raceManager->kmgFile->data->balloonMaxWait * 60; }

  //! Gives a player new balloons after the last one was lost.
  void refillBalloons(u8 playerId);
};

class RaceModeCoinBattle : public RaceModeBattle {
public:
  RaceModeCoinBattle(RaceManager* raceManager_) : RaceModeBattle(raceManager_) {}

  bool canEndRace() override;
  void calc() override;
  void onHit(u8 attackerId, u8 victimId) override;
  void onSteal(u8 thiefId, u8 victimId) override;
  void onAccident(u8 playerId) override;
  s16 getFirstWaitFrames() override { return raceManager->kmgFile->data->coinFirstWait * 60; }
  s16 getExtraWaitFrames() override { return raceManager->kmgFile->data->coinExtraWait * 60; }
  s16 getMaxWaitFrames() override { return raceManager->kmgFile->data->coinMaxWait * 60; }
};

//! A player of the sender, or 12 for none, 4 bits
class EventPlayerField : public PacketField<u8> {
public:
  EventPlayerField(const u8& value_) : PacketField<u8>(value_) {}
  ~EventPlayerField() override {}

  s32 pack(void* buffer, s32 bitPosition) override {
    u8 packedValue = value;
    return fn_1_1C7B8(&packedValue, getBitCount(), buffer, bitPosition, sizeof(packedValue));
  }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 getBitCount() override { return 4; }
};

//! A score up to 99, 7 bits
class ScoreField : public PacketField<u8> {
public:
  ScoreField(const u8& value_) : PacketField<u8>(value_) {}
  ~ScoreField() override {}

  s32 pack(void* buffer, s32 bitPosition) override {
    u8 packedValue = value;
    return fn_1_1C7B8(&packedValue, getBitCount(), buffer, bitPosition, sizeof(packedValue));
  }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 getBitCount() override { return 7; }
};

//! Which events follow, 7 bits
class EventMaskField : public PacketField<u16> {
public:
  EventMaskField(const u16& value_) : PacketField<u16>(value_) {}
  ~EventMaskField() override {}

  s32 pack(void* buffer, s32 bitPosition) override {
    u16 packedValue = value;
    return fn_1_1C7B8(&packedValue, getBitCount(), buffer, bitPosition, sizeof(packedValue));
  }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 getBitCount() override { return 7; }
};

//! What has happened, 4 bits
class EventTypeField : public PacketField<u32> {
public:
  EventTypeField(const u32& value_) : PacketField<u32>(value_) {}
  ~EventTypeField() override {}

  s32 pack(void* buffer, s32 bitPosition) override {
    u32 packedValue = value;
    return fn_1_1C7B8(&packedValue, getBitCount(), buffer, bitPosition, sizeof(packedValue));
  }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 getBitCount() override { return 4; }
};

//! When it takes effect, 15 bits
class EventFrameField : public PacketField<u16> {
public:
  EventFrameField(const u16& value_) : PacketField<u16>(value_) {}
  ~EventFrameField() override {}

  s32 pack(void* buffer, s32 bitPosition) override {
    u16 packedValue = value;
    return fn_1_1C7B8(&packedValue, getBitCount(), buffer, bitPosition, sizeof(packedValue));
  }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 getBitCount() override { return 15; }
};

//! A player who is part of an event, 4 bits
class PlayerField : public PacketField<u8> {
public:
  PlayerField(const u8& value_) : PacketField<u8>(value_) {}
  ~PlayerField() override {}

  s32 pack(void* buffer, s32 bitPosition) override {
    u8 packedValue = value;
    return fn_1_1C7B8(&packedValue, getBitCount(), buffer, bitPosition, sizeof(packedValue));
  }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 getBitCount() override { return 4; }
};

//! A change of the clock from -3 to 3, 3 bits
class ClockStepField : public PacketField<s8> {
public:
  ClockStepField(const s8& value_) : PacketField<s8>(value_) {}
  ~ClockStepField() override {}

  s32 pack(void* buffer, s32 bitPosition) override {
    s8 packedValue = value + 3LL;
    return fn_1_1C7B8(&packedValue, getBitCount(), buffer, bitPosition, sizeof(packedValue));
  }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    s32 nextBitPosition = fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
    value = value - 3LL;
    return nextBitPosition;
  }
  s32 getBitCount() override { return 3; }
};

//! A balloon battle over Wi-Fi. Every console sends what happens to its own players together with
//! the frame in which it takes effect, so that all consoles change the balloons in the same frame.
class RaceModeOnlineBalloonBattle : public RaceModeBattle {
public:
  RaceModeOnlineBalloonBattle(RaceManager* raceManager_);

  bool canEndRace() override { return false; }
  void calc() override;
  void init() override;
  void vf28() override;
  void onHit(u8 attackerId, u8 victimId) override;
  void onSteal(u8 thiefId, u8 victimId) override;
  void onAccident(u8 playerId) override;
  void onFall(u8 playerId) override;
  void onDisconnect(u8 playerId) override;

private:
  enum {
    LOCAL_PLAYER_COUNT = 2,
    MAX_BALLOON_COUNT = 5,
    SENT_EVENT_COUNT = 7,
    EVENT_COUNT = 16,
    NO_PLAYER = 12,
    SEND_BUFFER_SIZE = 0x30,
    EVENT_DELAY = 90, //!< In frames
  };

  // The constants with an address for a name are not used by any code.
  static const s16 UNUSED_8089027A;
  static const s16 MAX_CLOCK_STEP;
  static const s16 MIN_CLOCK_OFFSET; //!< In frames, like the other clock offsets and delays
  static const s16 MAX_CLOCK_OFFSET;
  static const s32 MIN_EVENT_DELAY;
  static const s32 MAX_EVENT_DELAY;
  static const s16 UNUSED_8089028C;
  static const s16 UNUSED_8089028E;
  static const s16 UNUSED_80890290;

  enum EventType {
    EVENT_NONE,
    EVENT_STEAL,
    EVENT_ACCIDENT,
    EVENT_HIT,
    EVENT_REFILL,
    EVENT_FALL,
    EVENT_DISCONNECT,
    EVENT_END,
    EVENT_KEEP_ALIVE,
  };

  enum BalloonState {
    BALLOONS_NONE,
    BALLOONS_REMOVED,
    BALLOONS_READY,
    BALLOONS_DISCONNECTED,
  };

  struct Event {
    bool operator==(const Event& other) const {
      return type == other.type && frame == other.frame && playerId == other.playerId &&
             otherPlayerId == other.otherPlayerId;
    }

    s32 type;
    u16 frame; //!< When it takes effect
    u8 playerId;
    u8 otherPlayerId;
  };

  //! What the console of a player last said
  struct PlayerState {
    Event events[EVENT_COUNT];
    u8 balloons[MAX_BALLOON_COUNT]; //!< 0x80 0 for none, 1 for a red one, 2 for a blue one
    u8 score;                       //!< 0x85
    u16 disconnectedPlayers;        //!< 0x86 One bit per player
    s8 clockSteps[12];              //!< 0x88 How the clock of each player should change
    bool clockToggles[12];          //!< 0x94 Changes each time the step is a new one
  };
  static_assert(sizeof(PlayerState) == 0xa0);

  //! What this console says
  struct Packet {
    u8 playerIds[LOCAL_PLAYER_COUNT];
    u8 scores[LOCAL_PLAYER_COUNT];
    u8 balloons[MAX_BALLOON_COUNT][LOCAL_PLAYER_COUNT];
    u16 disconnectedPlayers;
    s8 clockSteps[12];   //!< 0x10
    bool clockToggles[12]; //!< 0x1c
    Event events[SENT_EVENT_COUNT]; //!< 0x28
  };
  static_assert(sizeof(Packet) == 0x60);

  void writePacket(void* buffer);
  void addEvent(Event* events, s32 type, u16 frame, u8 playerId, u8 otherPlayerId, s16 owner);
  //! @return Whether frame `a` comes before `b`.
  bool isBefore(u16 a, u16 b);
  //! @return Whether frame `a` comes after `b`.
  bool isAfter(u16 a, u16 b);
  void readPacket(u8 playerId, const void* buffer);
  u16 getFrame();
  bool sendEvent(s32 type, u8 playerId, u8 otherPlayerId);
  void sendRefill(u8 playerId);
  void sendEnd(u8 playerId);
  void finishPlayer(u8 playerId, u16 score);
  bool isNewEvent(u8 playerId, u8 index);
  void updateClock(u8 playerId, u8 index);
  void removePlayer(u8 playerId);
  bool isTimeOver();
  void applyHit(u8 attackerId, u8 victimId) __attribute__((never_inline));
  void applySteal(u8 thiefId, u8 victimId) __attribute__((never_inline));
  void applyAccident(u8 playerId) __attribute__((never_inline));
  void applyRefill(u8 playerId);
  void applyFall(u8 playerId) __attribute__((never_inline));
  inline void applyEvent(u8 playerId, s32 index, bool& isDone);
  inline void getDisconnectedPlayers(u16* playerMask);
  inline bool isEverybodyDone(u16 disconnectedPlayers);
  inline bool isEverybodyDisconnecting();

  void* mSendBuffer;               //!< 0x038
  u16 mSendSize;                   //!< 0x03c
  Packet* mPacket;                 //!< 0x040
  PlayerState* mStates[12];        //!< 0x044
  PlayerState* mPreviousStates[12]; //!< 0x074
  s16 _a4[12];
  s16 mClockWaitFrames[12];        //!< 0x0bc
  s32 mBalloonStates[12];          //!< 0x0d4
  s16 mFirstLocalPlayerId;         //!< 0x104 -1 if there is none
  bool mHasEnded;                  //!< 0x106
  Time mEndTime;                   //!< 0x108
  s16 mClockOffset;                //!< 0x114

  EventPlayerField mPlayerId;      //!< 0x118
  ScoreField mScore;               //!< 0x120
  PlayerCountField mBalloon;       //!< 0x128
  EventMaskField mEventMask;       //!< 0x130
  EventTypeField mEventType;       //!< 0x138
  EventFrameField mEventFrame;     //!< 0x140
  PlayerField mEventPlayerId;      //!< 0x148
  PlayerField mEventOtherPlayerId; //!< 0x150
  PlayerField mDisconnected;       //!< 0x158
  PlayerCountField mClockToggle;   //!< 0x160
  ClockStepField mClockStep;       //!< 0x168
};
static_assert(sizeof(RaceModeOnlineBalloonBattle) == 0x170);

class RaceModeOnlineCoinBattle : public RaceModeCoinBattle {
public:
  RaceModeOnlineCoinBattle(RaceManager* raceManager_) : RaceModeCoinBattle(raceManager_) {}

  void calc() override;

  //! @param size If not null, receives the size of the packet.
  const void* getPacket(u32 playerId, u16* size);
};

} // namespace System
