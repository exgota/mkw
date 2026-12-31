// The coins of a coin battle: where they are, who has them, and what the other consoles have to know about that.
#pragma once

#include <egg/math/eggVector.hpp>

namespace System {
class MapdataGeoObj;
}

class ObjBattleCoin;
class ObjPileCoin;
class ObjPileCoin2D;

namespace Battle {

class CoinManager {
public:
  enum {
    MAX_COINS = 100,
    MAX_POINTS = 0xff,
    MAX_PLAYERS = 12,
    MAX_SCREENS = 4,
    MAX_EVENTS = 0x40,
    NO_GROUP = 0xff,
    NO_POINT = 0xff,
  };

  CoinManager();
  ~CoinManager();

  static void createInstance();
  static void destroyInstance();

  void setHudTarget(s8 hudSlotId, const EGG::Vector3f& target) __attribute__((never_inline)); // 807ecf5c

  /// Adds a place where a coin can appear, and a coin if there are not enough yet.
  bool addCoin(const System::MapdataGeoObj& gobj);
  void init();
  void update();
  void calc();
  void calcScreenPiles();

  /// A player on this console drives into a coin.
  void touchCoin(u8 playerId, u8 coinIdx);
  /// A coin has been on the ground for a while and may move to another place.
  void setMovable(u8 coinIdx);
  /// A player loses coins, which fly in all directions.
  void dropCoins(u8 playerId, u8 count);
  void stealCoins(u8 playerId, u8 victimId, u8 count);
  /// False as long as another console could still change who has which coin.
  bool isSettled() const;
  void stopEffects();
  void vf();

  u8 getCoinCount() const { return mCoinCount; }
  ObjBattleCoin* getCoin(u8 idx) const { return idx < mCoinCount ? mCoins[idx].object : nullptr; }

  /// Gets what this console sends to the others. Both parameters may be null.
  void getSendPacket(const void** packet, u32* size) const {
    if (packet != nullptr) {
      *packet = mPacket;
    }
    if (size != nullptr) {
      *size = mPacketSize;
    }
  }

  static CoinManager* spInstance;

private:
  struct Coin {
    ObjBattleCoin* object;           // 0x00
    u8 group;                        // 0x04, coins of a group appear together
    u8 previousOwner;                // 0x05
    u8 owner;                        // 0x06
    u8 claimant;                     // 0x07, the player on this console that wants to have it
    u32 frame;                       // 0x08, of the last change
    bool isMovable;                  // 0x0c
    u8 point;                        // 0x0d
    u8 order;                        // 0x0e
    bool isKnownToPlayer[MAX_PLAYERS]; // 0x0f
  };

  enum PointType {
    POINT_TYPE_BIG,
    POINT_TYPE_SMALL,
    POINT_TYPE_FALL_BIG,
    POINT_TYPE_FALL_SMALL,
  };

  /// A place where a coin can be
  struct Point {
    Point() {}
    ~Point() {}

    EGG::Vector3f position; // 0x00
    PointType type;         // 0x0c
    bool isUsed;            // 0x10
    bool isFree;            // 0x11, no coin starts here
  };

  struct Event {
    enum Type {
      TYPE_NONE,
      TYPE_LOSE,
      TYPE_DROP,
      TYPE_STEAL,
      TYPE_MOVE,
      TYPE_VANISH,
      TYPE_SYNC,
    };

    void setPosition(const EGG::Vector3f& position) {
      coin.x = position.x;
      coin.y = position.y;
      coin.z = position.z;
    }

    Type type; // 0x00
    u32 frame; // 0x04
    union {
      struct {
        u8 count;
        u8 playerId;
        u32 frame;
      } lose;
      struct {
        f32 x, y, z;
        f32 angle;
        u8 totalCount; // 0x18
        u32 frame;     // 0x1c
        u8 count;      // 0x20
        u8 coins[MAX_COINS];
        u8 part; // 0x85
      } drop;
      struct {
        u8 playerId;
        u32 frame;
        u8 count; // 0x10
        u8 coins[MAX_COINS];
        u8 part; // 0x75
      } steal;
      struct {
        u8 coin;
        u8 point;
        bool isForced;
        u32 frame;
        f32 x, y, z;
      } coin;
    };
  };

  /// How far the last packet of one player has been read
  struct PacketReader {
    void setPacket(const void* newPacket, const u32& newSize) {
      packet = newPacket;
      size = newSize;
    }
    void reset() {
      packet = nullptr;
      size = 0;
      position = 0;
      isInvalid = false;
      isDuplicate = false;
      frame = 0xffffffff;
      playerCount = 0;
    }

    const void* packet;       // 0x00
    u32 size;                 // 0x04
    u32 position;             // 0x08, in bits
    bool isInvalid;           // 0x0c, there is no new packet
    bool isDuplicate;         // 0x0d, another player of the same console has the same packet
    u32 frame;                // 0x10, when the packet was made
    u8 playerCount;           // 0x14, on the other console
    u8 players[MAX_PLAYERS];  // 0x15
    u8 localIdx[MAX_PLAYERS]; // 0x21, of every player on the other console
  };

  static u32 getNextEvent(u32 idx) {
    u32 next = idx + 1;
    if (next < MAX_EVENTS) {
      return next;
    }
    return 0;
  }

  /// Nobody has the coin or is about to get it.
  bool isAvailable(const Coin& coin) const { return coin.owner >= mPlayerCount && coin.claimant >= mPlayerCount; }
  void freePoint(const Coin& coin);
  bool isLocal(u8 playerId) const { return mLocalIdx[playerId] < mLocalPlayerCount; }
  bool isOut(u8 playerId) const;
  void pushEvent(Event::Type type) {
    u32 idx = getNextEvent(mLastEvent);
    if (mFirstEvent != idx) {
      mLastEvent = idx;
      mEvents[mLastEvent].type = type;
    }
  }
  void pushVanishEvent(u8 coin) {
    u32 idx = getNextEvent(mLastEvent);
    if (mFirstEvent != idx) {
      mLastEvent = idx;
      mEvents[mLastEvent].type = Event::TYPE_VANISH;
      mEvents[mLastEvent].coin.coin = coin;
    }
  }
  void pushMoveEvent(u8 coin, u8 point, bool isForced) {
    u32 idx = getNextEvent(mLastEvent);
    if (mFirstEvent != idx) {
      mLastEvent = idx;
      mEvents[mLastEvent].type = Event::TYPE_MOVE;
      mEvents[mLastEvent].coin.coin = coin;
      mEvents[mLastEvent].coin.point = point;
      mEvents[mLastEvent].coin.isForced = isForced;
    }
  }
  /// Tells the other consoles that the coin is nowhere.
  void pushHiddenEvent(u8 coin) {
    u32 idx = mLastEvent + 1 < MAX_EVENTS ? mLastEvent + 1 : 0; // spelled out: getNextEvent() allocates differently here
    if (mFirstEvent != idx) {
      mLastEvent = idx;
      mEvents[mLastEvent].type = Event::TYPE_SYNC;
      mEvents[mLastEvent].coin.coin = coin;
      mEvents[mLastEvent].coin.isForced = true;
    }
  }
  /// Tells the other consoles where the coin is.
  void pushSyncEvent(u8 coinIdx, const EGG::Vector3f& position) {
    u32 idx = getNextEvent(mLastEvent);
    if (mFirstEvent != idx) {
      u32 frame;
      u8 point;
      point = mCoins[coinIdx].point;
      frame = mCoins[coinIdx].frame;
      mLastEvent = idx;
      mEvents[mLastEvent].type = Event::TYPE_SYNC;
      mEvents[mLastEvent].coin.coin = coinIdx;
      mEvents[mLastEvent].coin.isForced = false;
      mEvents[mLastEvent].coin.point = point;
      mEvents[mLastEvent].coin.frame = frame;
      mEvents[mLastEvent].setPosition(position);
    }
  }
  /// Nobody has the coin any more.
  void releaseCoin(Coin& coin);
  /// Whether the players on the other consoles know where the coin is
  void setKnown(Coin& coin, const bool& isKnown);
  void claimCoin(Coin& coin, u8 player);
  void setCoin(Coin& coin, const u8& owner, const u32& frame, u8 point, const bool& isKnown);
  /// Keeps a player's coins from arriving all at once.
  u32 getCollectDelay(u8 localIdx, const u32& frame) {
    if (frame <= mNextCollectFrames[localIdx]) {
      mNextCollectFrames[localIdx]++;
      return mNextCollectFrames[localIdx] - frame;
    }
    mNextCollectFrames[localIdx] = frame;
    return 0;
  }
  void writePacket();
  void readPackets();

public:
  u8 mCoinCount;                            // 0x0000
  u8 mMaxCoinCount;                         // 0x0001
  u8 mStartPointCount;                      // 0x0002
  u8 mGroupSize;                            // 0x0003
  u8 mMinAvailableCoins;                    // 0x0004
  u8 mAvailableCoinCount;                   // 0x0005
  u8 mMinHitLoss;                           // 0x0006
  u8 mAccidentLoss;                         // 0x0007
  u8 mStealCount;                           // 0x0008
  u8 _0009;                                 // 0x0009
  u8 mHitLossPercent;                       // 0x000a
  Coin mCoins[MAX_COINS];                   // 0x000c
  u8 mPointCount;                           // 0x0afc
  Point mPoints[MAX_POINTS];                // 0x0b00
  u8 mPlayerCount;                          // 0x1eec
  u8 mLocalPlayerCount;                     // 0x1eed
  u8 mLocalPlayers[MAX_PLAYERS];            // 0x1eee
  u8 mLocalIdx[MAX_PLAYERS];                // 0x1efa
  u8 mPriorities[MAX_PLAYERS];              // 0x1f06
  u8 mCoinCounts[MAX_PLAYERS];              // 0x1f12
  u32 mNextCollectFrames[MAX_PLAYERS];      // 0x1f20
  bool mHasFinished[MAX_PLAYERS];           // 0x1f50
  bool mIsDisconnected[MAX_PLAYERS];        // 0x1f5c
  bool _1f68[MAX_PLAYERS];                  // 0x1f68
  ObjPileCoin* mPiles[MAX_PLAYERS];         // 0x1f74
  s8 mScreenCount;                          // 0x1fa4
  ObjPileCoin2D* mScreenPiles[MAX_SCREENS]; // 0x1fa8
  u8 mPacket[0x100];                        // 0x1fb8
  u32 mPacketSize;                          // 0x20b8
  u32 mMaxPacketSize;                       // 0x20bc
  u32 mLastFrames[MAX_PLAYERS];             // 0x20c0
  u32 mMaxFrame;                            // 0x20f0
  u32 mFrame;                               // 0x20f4
  u8 mGroup;                                // 0x20f8
  u8 mGroupCount;                           // 0x20f9
  u32 mGroupFrame;                          // 0x20fc
  u32 mHeaderPosition;                      // 0x2100
  u32 mHeaderBits;                          // 0x2104
  u8 mCoinsPerWord;                         // 0x2108
  u8 mWordCount;                            // 0x2109
  bool mHasCoinChange;                      // 0x210a
  u32 mCoinPosition;                        // 0x210c
  u32 mCoinBits;                            // 0x2110
  Event mEvents[MAX_EVENTS];                // 0x2114
  u32 mFirstEvent;                          // 0x4314
  u32 mLastEvent;                           // 0x4318
  u32 mEventCounter;                        // 0x431c
  u32 mEventFrame;                          // 0x4320
  u32 mEventCounters[MAX_PLAYERS];          // 0x4324
  bool mHasReadEvent[MAX_PLAYERS];          // 0x4354
  u8 mMaxCoinsPerEvent;                     // 0x4360
  bool mHasNoEvent[MAX_PLAYERS];            // 0x4361
  bool mHasEventChange;                     // 0x436d
  u32 mEventPosition;                       // 0x4370
  u32 mEventBits;                           // 0x4374
  s32 mGameMode;                            // 0x4378
  bool mHasObjects;                         // 0x437c
  bool mIsOnline;                           // 0x437d
  bool mIsSpectator;                        // 0x437e
  bool mIsTitleDemo;                        // 0x437f
  u32 mFirstGroupFrame;                     // 0x4380
  u32 mMaxDelays[MAX_PLAYERS];              // 0x4384
};
static_assert(sizeof(CoinManager) == 0x43b4);

} // namespace Battle
