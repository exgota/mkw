#pragma once

#include <rk_types.h>
#include <rk_common.h>

#include "item/ItemId.hpp"

// ITEM packet handler; struct layout and field names informed by
// mkw-structures (Seeky) and Pulsar (MIT, Copyright (c) 2023 MelgMKW).

namespace Net {

struct ITEMPacket {
  u8 m_time;             // 0x0
  u8 m_storedItem;       // 0x1 (Item::ItemId)
  u8 m_trailedItem;      // 0x2 (Item::ItemId)
  u8 m_storedItemState;  // 0x3
  u8 m_trailedItemState; // 0x4
  u8 m_ackFlags;         // 0x5
  u8 m_ackTimes[2];      // 0x6..0x7
};
static_assert(sizeof(ITEMPacket) == 0x8);

class ITEMHandler {
public:
  static void createStaticInstance();
  static void destroyStaticInstance();

  ITEMHandler();
  ~ITEMHandler();

  void nop();
  void update();

  // Answer of the other consoles to a decided item
  enum AckStatus {
    ACK_NONE = 0,
    ACK_ACCEPTED = 1,
    ACK_REJECTED = 2,
  };

  // Item ids are Item::ItemId.
  void setItem(u32 playerIdx, s32 itemId);
  void removeItem(u8 playerIdx, s32 itemId);
  void onRouletteEnd(u8 playerIdx, s32 itemId);
  AckStatus getAckStatus(u32 localPid, u32 remotePid) const;
  bool hasAllAcks(u32 playerIdx) const;
  bool hasAnyReject(u32 playerIdx) const;
  u32 getStoredItemCount(u32 playerIdx) const;
  u32 getTrailedItemCount(u32 playerIdx) const;
  void setSendStoredItem(u32 playerIdx, u8 state, u8 item);
  void setSendStoredItemState(u32 playerIdx, u8 state);
  void setSendTrailedItem(u32 playerIdx, u8 state, u8 item);
  void setSendTrailedItemState(u32 playerIdx, u8 state);
  s32 getStoredItem(u8 playerIdx) const;
  s32 getTrailedItem(u32 playerIdx) const;
  s32 getStoredItemState(u32 playerIdx) const;
  s32 getTrailedItemState(u32 playerIdx) const;
  u8 getTime(u32 playerIdx) const;
  bool isPlayerConnected(u32 playerIdx) const;
  bool isItemNew(u8 playerIdx) const;
  bool hasTrailedItem(u32 playerIdx) const;
  bool hasTrailedStateChanged(u32 playerIdx, s32 prevState) const;
  void reset();

  static ITEMHandler* getInstance() { return spInstance; }

  // Objects of one kind that other consoles hold
  struct ObjCount {
    s32 mHeld;
    s32 mTrailed;
    s32 mStored;
  };

  s32 getObjCount(s32 objId) const {
    return mObjCounts[objId].mTrailed + (mObjCounts[objId].mStored + mObjCounts[objId].mHeld);
  }

private:
  void exportPackets();
  void importNewPackets();
  void updateObjCountsAndAcks();
  void fillAckForAid(u32 localIdx, u8 destAid) NEVER_INLINE;
  void updateLocalPlayers();
  void updateLocalStoredItem(u32 playerIdx);
  void updateLocalTrailedItem(u32 playerIdx);
  void updateLocalPendingItems();
  u32 collectSortedPendingPlayers(Item::ItemObjId objId, u32* outPids) const;

  inline void resetData();
  inline void resetLocalAckStates();
  inline s32 getStoredItemImpl(u32 playerIdx) const;

public:
  ITEMPacket m_sendPackets[2];                 // 0x000
  ITEMPacket m_recvPackets[MAX_PLAYER_COUNT];  // 0x010
  AckStatus m_localAckState[MAX_PLAYER_COUNT]; // 0x070
  u32 m_itemGetTimes[MAX_PLAYER_COUNT];        // 0x0a0
  ObjCount mObjCounts[15];                     // 0x0d0

  static ITEMHandler* spInstance;
};
static_assert(sizeof(ITEMHandler) == 0x184);

} // namespace Net
