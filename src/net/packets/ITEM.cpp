#include "ITEM.hpp"

#include "item/ItemBehavior.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemObjParam.hpp"
#include "item/ItemSlot.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartState.hpp"
#include "net/FixedPoolList.hpp"
#include "net/MiscPacketHandler.hpp"
#include "net/NetManager.hpp"
#include "net/packets/USER.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"
#include "system/SaveDataManager.hpp"
#include "util/Random.hpp"

#include <stddef.h>
#include <string.h>

// ITEM packet handler; struct layout and field names informed by
// mkw-structures (Seeky) and Pulsar (MIT, Copyright (c) 2023 MelgMKW).

extern "C" {
bool MiscPacketHandler_isPlayerConnected(Net::MiscPacketHandler* self, u32 playerId);
u32 MiscPacketHandler_getHudSlotId(Net::MiscPacketHandler* self, u32 playerId);
}

namespace Net {

ITEMHandler* ITEMHandler::spInstance;

struct PendingPlayerNode {
  u32 m_pid;
  u32 m_time;
  nw4r::ut::Node m_node;
};

struct PendingPlayerCmp {
  s32 operator()(const PendingPlayerNode* a, const PendingPlayerNode* b) const {
    if (a->m_time == b->m_time) {
      return 0;
    }
    return (a->m_time < b->m_time) ? -1 : 1;
  }
};

struct AidRatingNode {
  u8 m_aid;
  u16 m_rating;
  nw4r::ut::Node m_node;
};

struct AidRatingCmp {
  s32 operator()(const AidRatingNode* a, const AidRatingNode* b) const {
    if (a->m_rating == b->m_rating) {
      return 0;
    }
    return (a->m_rating < b->m_rating) ? 1 : -1;
  }
};

static inline bool hasActiveTrailedObj(const Item::ItemPlayer* player) {
  bool ret = (player->mObj.mObjId != Item::OBJ_NONE);
  if (ret) {
    ret = !player->mObj._154;
  }
  return ret;
}

static inline u32 findPlayerIdForAid(NetManager* netMgr, u8 aid, u32 idx) {
  s32 found = -1;
  for (u32 pid = 0; pid < MAX_PLAYER_COUNT; pid++) {
    if (netMgr->m_playerIdToAidMapping[pid] == aid) {
      found++;
      if ((u32)found == idx) {
        return pid;
      }
    }
  }
  return (u32)-1;
}

static inline u16 getRecvRating(u32 aid, bool isVs) {
  if (isVs) {
    return USERHandler::getInstance()->getRecvVR(aid);
  }
  return USERHandler::getInstance()->getRecvBR(aid);
}

static inline const Item::ItemObjParam& getObjParam(Item::ItemObjId objId) {
  return Item::ItemObjParamTable::sParams[objId];
}

inline void ITEMHandler::resetLocalAckStates() {
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    m_localAckState[i] = ACK_NONE;
  }
}

inline void ITEMHandler::resetData() {
  for (u32 i = 0; i < 2; i++) {
    m_sendPackets[i].m_time = 0;
    m_sendPackets[i].m_storedItem = Item::ITEM_NONE;
    m_sendPackets[i].m_trailedItem = Item::ITEM_NONE;
    m_sendPackets[i].m_storedItemState = 0;
    m_sendPackets[i].m_trailedItemState = 0;
    m_sendPackets[i].m_ackFlags = 0;
    m_sendPackets[i].m_ackTimes[0] = 0;
    m_sendPackets[i].m_ackTimes[1] = 0;
  }
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    m_recvPackets[i].m_time = 0;
    m_recvPackets[i].m_storedItem = Item::ITEM_NONE;
    m_recvPackets[i].m_trailedItem = Item::ITEM_NONE;
    m_recvPackets[i].m_storedItemState = 0;
    m_recvPackets[i].m_trailedItemState = 0;
    m_recvPackets[i].m_ackFlags = 0;
    m_recvPackets[i].m_ackTimes[0] = 0;
    m_recvPackets[i].m_ackTimes[1] = 0;
  }
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    m_localAckState[i] = ACK_NONE;
  }
  for (u32 i = 0; i < Item::OBJ_COUNT; i++) {
    mObjCounts[i].mHeld = 0;
    mObjCounts[i].mTrailed = 0;
    mObjCounts[i].mStored = 0;
  }
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    m_itemGetTimes[i] = 0;
  }
}

inline s32 ITEMHandler::getStoredItemImpl(u32 playerIdx) const {
  if (MiscPacketHandler::getInstance()->isPlayerLocal(playerIdx)) {
    u32 localIdx = MiscPacketHandler_getHudSlotId(MiscPacketHandler::getInstance(), playerIdx);
    return m_sendPackets[localIdx].m_storedItem;
  }
  if (MiscPacketHandler_isPlayerConnected(MiscPacketHandler::getInstance(), playerIdx)) {
    return m_recvPackets[playerIdx].m_storedItem;
  }
  return Item::ITEM_NONE;
}

void ITEMHandler::createStaticInstance() {
  if (spInstance == nullptr) {
    spInstance = new ITEMHandler();
  }
}

void ITEMHandler::destroyStaticInstance() {
  if (spInstance != nullptr) {
    delete spInstance;
    spInstance = nullptr;
  }
}

ITEMHandler::ITEMHandler() { resetData(); }

void ITEMHandler::nop() {}

void ITEMHandler::update() {
  switch (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode) {
  case System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_NO_INTRO:
    updateLocalPlayers();
    updateObjCountsAndAcks();
    exportPackets();
    importNewPackets();
    updateLocalPendingItems();
    break;
  case System::RaceConfig::Settings::CAMERA_MODE_LIVE_VIEW:
    importNewPackets();
    break;
  }
}

void ITEMHandler::setItem(u32 playerIdx, s32 itemId) {
  u32 localIdx = MiscPacketHandler_getHudSlotId(MiscPacketHandler::getInstance(), playerIdx);
  m_sendPackets[localIdx].m_time =
      (u8)((System::RaceManager::spInstance->timer >> 3) & 0xff);
  m_sendPackets[localIdx].m_storedItem = itemId;
  m_sendPackets[localIdx].m_storedItemState = 1;
  m_itemGetTimes[playerIdx] = System::RaceManager::spInstance->timer & ~7u;
}

void ITEMHandler::removeItem(u8 playerIdx, s32 itemId) {
  (void)itemId;
  u32 pid = playerIdx;
  (void)getStoredItemImpl(pid);
  setSendStoredItem(pid, 0, Item::ITEM_NONE);
}

void ITEMHandler::onRouletteEnd(u8 playerIdx, s32 itemId) {
  (void)itemId;
  u32 pid = playerIdx;
  (void)getStoredItemImpl(pid);
  setSendStoredItemState(pid, 3);
}

ITEMHandler::AckStatus ITEMHandler::getAckStatus(u32 localPid, u32 remotePid) const {
  if (!MiscPacketHandler_isPlayerConnected(MiscPacketHandler::getInstance(), remotePid)) {
    return ACK_NONE;
  }
  if (MiscPacketHandler::getInstance()->isPlayerLocal(remotePid)) {
    return m_localAckState[localPid];
  }
  u32 localIdx = MiscPacketHandler_getHudSlotId(MiscPacketHandler::getInstance(), localPid);
  u8 time = getTime(localPid);
  if (time == m_recvPackets[remotePid].m_ackTimes[localIdx] &&
      getStoredItemState(localPid) == 1) {
    return ((1 << localIdx) & m_recvPackets[remotePid].m_ackFlags) ? ACK_ACCEPTED
                                                                   : ACK_REJECTED;
  }
  return ACK_NONE;
}

bool ITEMHandler::hasAllAcks(u32 playerIdx) const {
  for (u32 pid = 0; pid < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
       pid++) {
    if (MiscPacketHandler_isPlayerConnected(MiscPacketHandler::getInstance(), pid)) {
      if (getAckStatus(playerIdx, pid) != ACK_ACCEPTED) {
        return false;
      }
    }
  }
  return true;
}

bool ITEMHandler::hasAnyReject(u32 playerIdx) const {
  for (u32 pid = 0; pid < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
       pid++) {
    if (MiscPacketHandler_isPlayerConnected(MiscPacketHandler::getInstance(), pid)) {
      if (getAckStatus(playerIdx, pid) == ACK_REJECTED) {
        return true;
      }
    }
  }
  return false;
}

u32 ITEMHandler::getStoredItemCount(u32 playerIdx) const {
  switch (getStoredItemState(playerIdx)) {
  case 6:
    return 1;
  case 5:
    return 2;
  case 4:
    return 3;
  default:
    return 0;
  }
}

u32 ITEMHandler::getTrailedItemCount(u32 playerIdx) const {
  switch (getTrailedItemState(playerIdx)) {
  case 3:
  case 7:
    return 1;
  case 2:
  case 6:
    return 2;
  case 1:
  case 5:
    return 3;
  default:
    return 0;
  }
}

void ITEMHandler::setSendStoredItem(u32 playerIdx, u8 state, u8 item) {
  u32 localIdx = MiscPacketHandler_getHudSlotId(MiscPacketHandler::getInstance(), playerIdx);
  m_sendPackets[localIdx].m_storedItem = item;
  m_sendPackets[localIdx].m_storedItemState = state;
}

void ITEMHandler::setSendStoredItemState(u32 playerIdx, u8 state) {
  u8 item = (u8)getStoredItemImpl(playerIdx);
  setSendStoredItem(playerIdx, state, item);
}

void ITEMHandler::setSendTrailedItem(u32 playerIdx, u8 state, u8 item) {
  u32 localIdx = MiscPacketHandler_getHudSlotId(MiscPacketHandler::getInstance(), playerIdx);
  m_sendPackets[localIdx].m_trailedItem = item;
  m_sendPackets[localIdx].m_trailedItemState = state;
}

void ITEMHandler::setSendTrailedItemState(u32 playerIdx, u8 state) {
  u8 item = (u8)getTrailedItem(playerIdx);
  setSendTrailedItem(playerIdx, state, item);
}

s32 ITEMHandler::getStoredItem(u8 playerIdx) const {
  u32 pid = playerIdx;
  return getStoredItemImpl(pid);
}

s32 ITEMHandler::getTrailedItem(u32 playerIdx) const {
  if (playerIdx == (u32)NetManager::getInstance()->getLocalPlayerId(0) ||
      playerIdx == (u32)NetManager::getInstance()->getLocalPlayerId(1)) {
    u32 localIdx = MiscPacketHandler_getHudSlotId(MiscPacketHandler::getInstance(), playerIdx);
    return m_sendPackets[localIdx].m_trailedItem;
  }
  if (MiscPacketHandler_isPlayerConnected(MiscPacketHandler::getInstance(), playerIdx)) {
    return m_recvPackets[playerIdx].m_trailedItem;
  }
  return Item::ITEM_NONE;
}

s32 ITEMHandler::getStoredItemState(u32 playerIdx) const {
  if (MiscPacketHandler::getInstance()->isPlayerLocal(playerIdx)) {
    u32 localIdx = MiscPacketHandler_getHudSlotId(MiscPacketHandler::getInstance(), playerIdx);
    return m_sendPackets[localIdx].m_storedItemState;
  }
  if (MiscPacketHandler_isPlayerConnected(MiscPacketHandler::getInstance(), playerIdx)) {
    return m_recvPackets[playerIdx].m_storedItemState;
  }
  return 0;
}

s32 ITEMHandler::getTrailedItemState(u32 playerIdx) const {
  if (playerIdx == (u32)NetManager::getInstance()->getLocalPlayerId(0) ||
      playerIdx == (u32)NetManager::getInstance()->getLocalPlayerId(1)) {
    u32 localIdx = MiscPacketHandler_getHudSlotId(MiscPacketHandler::getInstance(), playerIdx);
    return m_sendPackets[localIdx].m_trailedItemState;
  }
  if (MiscPacketHandler_isPlayerConnected(MiscPacketHandler::getInstance(), playerIdx)) {
    return m_recvPackets[playerIdx].m_trailedItemState;
  }
  return 0;
}

u8 ITEMHandler::getTime(u32 playerIdx) const {
  if (playerIdx == (u32)NetManager::getInstance()->getLocalPlayerId(0) ||
      playerIdx == (u32)NetManager::getInstance()->getLocalPlayerId(1)) {
    u32 localIdx = MiscPacketHandler_getHudSlotId(MiscPacketHandler::getInstance(), playerIdx);
    return m_sendPackets[localIdx].m_time;
  }
  if (MiscPacketHandler_isPlayerConnected(MiscPacketHandler::getInstance(), playerIdx)) {
    return m_recvPackets[playerIdx].m_time;
  }
  return 0;
}

bool ITEMHandler::isPlayerConnected(u32 playerIdx) const {
  return MiscPacketHandler_isPlayerConnected(MiscPacketHandler::getInstance(), playerIdx);
}

bool ITEMHandler::isItemNew(u8 playerIdx) const {
  u32 pid = playerIdx;
  return getStoredItemState(pid) == 1;
}

bool ITEMHandler::hasTrailedItem(u32 playerIdx) const {
  s32 state = getTrailedItemState(playerIdx);
  bool ret = false;
  if ((1 <= state && state <= 3) || (5 <= state && state <= 7)) {
    ret = true;
  }
  return ret;
}

bool ITEMHandler::hasTrailedStateChanged(u32 playerIdx, s32 prevState) const {
  s32 curState = getTrailedItemState(playerIdx);
  switch (prevState) {
  case 1:
  case 2:
  case 3:
    if (5 <= curState && curState <= 7) {
      return true;
    }
    if (1 <= curState && curState <= 3) {
      Item::ItemPlayer* player = Item::ItemManager::spInstance->getPlayer((u8)playerIdx);
      bool ret = hasActiveTrailedObj(player);
      if (ret) {
        s32 item = player->mObj.mItemId;
        ret = item != getTrailedItem(playerIdx);
      }
      return ret;
    }
  case 5:
  case 6:
  case 7:
    if (1 <= curState && curState <= 3) {
      return true;
    }
    if (5 <= curState && curState <= 7) {
      Item::ItemPlayer* player = Item::ItemManager::spInstance->getPlayer((u8)playerIdx);
      bool ret = hasActiveTrailedObj(player);
      if (ret) {
        s32 item = player->mObj.mItemId;
        ret = item != getTrailedItem(playerIdx);
      }
      return ret;
    }
  case 0:
  case 4:
  case 8: {
    bool ret = false;
    if (curState != 0 && curState != 4) {
      ret = true;
    }
    return ret;
  }
  default:
    return true;
  }
}

void ITEMHandler::reset() { resetData(); }

ITEMHandler::~ITEMHandler() {}

void ITEMHandler::exportPackets() {
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    NetManager* netMgr = NetManager::spInstance;
    const NetManager::MatchMakingInfo& mm =
        netMgr->m_matchMakingInfos[netMgr->m_currMMInfo];
    if (((1u << (u8)aid) & mm.m_fullAidBitmap) != 0 && aid != mm.m_myAid) {
      for (u32 localIdx = 0;
           localIdx <
           NetManager::spInstance
               ->m_matchMakingInfos[NetManager::spInstance->m_currMMInfo]
               .m_localPlayerCount;
           localIdx++) {
        fillAckForAid(localIdx, (u8)aid);
      }
      NetManager* netMgr2 = NetManager::spInstance;
      u8 localCount =
          netMgr2->m_matchMakingInfos[netMgr2->m_currMMInfo].m_localPlayerCount;
      netMgr2->m_sendRACEPackets[netMgr2->m_lastSendIdx[(u8)aid]][(u8)aid]
          ->m_itemPacket
          ->copy(m_sendPackets, localCount * sizeof(ITEMPacket));
    }
  }
}

static inline void importPlayerPacketImpl(ITEMHandler* self, s32 pid,
                                          PacketHolder<ITEMPacket>* holder,
                                          u32 i) {
  if (MiscPacketHandler_isPlayerConnected(MiscPacketHandler::getInstance(),
                                          pid)) {
    s32 prevState = self->getStoredItemState(pid);
    memcpy(&self->m_recvPackets[pid], &holder->getPacket()[i],
           sizeof(ITEMPacket));
    s32 newState = self->getStoredItemState(pid);
    if (prevState != 1 && newState == 1) {
      u32 now = (System::RaceManager::spInstance->timer >> 3) & 0xff;
      s8 diff = (s8)(now - self->getTime(pid));
      self->m_itemGetTimes[pid] = (now - diff) << 3;
    }
  }
}

void ITEMHandler::importNewPackets() {
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    NetManager* netMgr = NetManager::getInstance();
    const NetManager::MatchMakingInfo& mm =
        netMgr->m_matchMakingInfos[netMgr->m_currMMInfo];
    if (((1u << (u8)aid) & mm.m_fullAidBitmap) != 0 && aid != mm.m_myAid) {
      PacketHolder<ITEMPacket>* holder =
          netMgr->m_recvRACEPackets[netMgr->m_lastRecvIdx[(u8)aid][6]][(u8)aid]
              ->getItemPacket();
      if (holder->packetSize != 0) {
        for (u32 i = 0;
             i < NetManager::getInstance()->getPlayerCountForAid((u8)aid);
             i++) {
          importPlayerPacketImpl(
              this,
              (s32)findPlayerIdForAid(NetManager::getInstance(), (u8)aid, i),
              holder, i);
        }
      }
    }
  }
}

void ITEMHandler::updateObjCountsAndAcks() {
  resetLocalAckStates();

  for (u32 objId = 0; objId < Item::OBJ_COUNT; objId++) {
    u32 spawnedCount =
        Item::ItemManager::spInstance->getObjHolder((Item::ItemObjId)objId)
            ->getSpawnedCount();
    u32 heldCount = 0;
    u32 trailedCount = 0;
    bool blocked =
        Item::ItemSlotTable::spInstance->isTooEarly((Item::ItemObjId)objId, false);

    for (u32 pid = 0;
         pid < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
         pid++) {
      if (getStoredItemImpl(pid) != Item::ITEM_NONE &&
          (u32)Item::ItemBehavior::sBehaviors[getStoredItemImpl(pid)].mObjId ==
              objId) {
        switch (getStoredItemState(pid)) {
        case 2:
          heldCount +=
              Item::ItemBehavior::sBehaviors[getStoredItemImpl(pid)].mCount;
          break;
        case 4:
          heldCount += 3;
          break;
        case 5:
          heldCount += 2;
          break;
        case 6:
          heldCount += 1;
          break;
        }
      }

      if (getTrailedItem(pid) != Item::ITEM_NONE &&
          (u32)Item::ItemBehavior::sBehaviors[getTrailedItem(pid)].mObjId ==
              objId) {
        switch (getTrailedItemState(pid)) {
        case 1:
        case 5:
          trailedCount += 3;
          break;
        case 2:
        case 6:
          trailedCount += 2;
          break;
        case 3:
        case 7:
          trailedCount += 1;
          break;
        }
      }

      if (objId == Item::OBJ_KILLER) {
        if (Kart::KartObjectManager::spInstance->getObject(pid)
                ->kartState()
                ->on(Kart::KART_FLAG_IN_A_BULLET)) {
          blocked = true;
        }
      }
    }

    mObjCounts[objId].mHeld = heldCount;
    mObjCounts[objId].mTrailed = trailedCount;

    u32 pendingPids[MAX_PLAYER_COUNT] = {0};
    u32 pendingCount =
        collectSortedPendingPlayers((Item::ItemObjId)objId, pendingPids);
    u32 storedCount = 0;
    for (u32 i = 0; i < pendingCount; i++) {
      u32 pid = pendingPids[i];
      u32 count = Item::ItemBehavior::sBehaviors[getStoredItemImpl(pid)].mCount;
      if (!blocked &&
          storedCount + (trailedCount + (spawnedCount + heldCount)) + count <=
              (u32)getObjParam((Item::ItemObjId)objId).mLimit) {
        storedCount += count;
        m_localAckState[pid] = ACK_ACCEPTED;
      } else {
        m_localAckState[pid] = ACK_REJECTED;
      }
    }
    mObjCounts[objId].mStored = storedCount;
  }
}

void ITEMHandler::fillAckForAid(u32 localIdx, u8 destAid) {
  for (u32 j = 0; j < 2; j++) {
    u32 pid = findPlayerIdForAid(NetManager::getInstance(), destAid, j);
    if (MiscPacketHandler_isPlayerConnected(MiscPacketHandler::getInstance(),
                                            pid)) {
      m_sendPackets[localIdx].m_ackTimes[j] = getTime(pid);
      if (getStoredItemState(pid) == 1 && m_localAckState[pid] == ACK_ACCEPTED) {
        m_sendPackets[localIdx].m_ackFlags |= (1 << j);
      } else {
        m_sendPackets[localIdx].m_ackFlags &= ~(1 << j);
      }
    }
  }
}

void ITEMHandler::updateLocalPlayers() {
  for (u32 i = 0;
       i < NetManager::getInstance()
               ->m_matchMakingInfos[NetManager::getInstance()->m_currMMInfo]
               .m_localPlayerCount;
       i++) {
    u32 pid = NetManager::getInstance()->getLocalPlayerId(i);
    updateLocalStoredItem(pid);
    updateLocalTrailedItem(pid);
  }
}

void ITEMHandler::updateLocalStoredItem(u32 playerIdx) {
  if (Item::ItemManager::spInstance->getPlayer((u8)playerIdx)->mInventory.mItem !=
      Item::ITEM_NONE) {
    if (getStoredItemImpl(playerIdx) == Item::ITEM_NONE) {
      setSendStoredItemState(playerIdx, 7);
    } else {
      switch (Item::ItemManager::spInstance->getPlayer((u8)playerIdx)
                  ->mInventory.mCount) {
      case 1:
        setSendStoredItemState(playerIdx, 6);
        break;
      case 2:
        setSendStoredItemState(playerIdx, 5);
        break;
      case 3:
        setSendStoredItemState(playerIdx, 4);
        break;
      }
    }
  } else {
    if (getStoredItemState(playerIdx) == 1 ||
        getStoredItemState(playerIdx) == 2) {
      if (Item::ItemManager::spInstance->getPlayer((u8)playerIdx)->mRoulette.mState ==
          Item::ItemRoulette::STATE_IDLE) {
        setSendStoredItem(playerIdx, 0, Item::ITEM_NONE);
      }
    } else {
      setSendStoredItem(playerIdx, 0, Item::ITEM_NONE);
    }
  }
}

void ITEMHandler::updateLocalTrailedItem(u32 playerIdx) {
  s32 curState = getTrailedItemState(playerIdx);
  s32 curItem = getTrailedItem(playerIdx);
  bool isZero = (curState == 0);
  s32 newState = 8;
  bool inGroupA = (1 <= curState && curState <= 3);
  bool inGroupB = (5 <= curState && curState <= 7);
  bool isTrailing = (inGroupA || inGroupB);
  bool useGroupA = (isZero || inGroupA);
  bool itemChanged = false;
  Item::ItemPlayer* player = Item::ItemManager::spInstance->getPlayer((u8)playerIdx);
  bool hasObj = player->mObj.mObjId != Item::OBJ_NONE && !player->mObj._154;

  s32 newItem;
  if (hasObj) {
    if (isTrailing && curItem != player->mObj.mItemId) {
      itemChanged = true;
    }
    switch (player->mObj.mCount) {
    case 1:
      if (itemChanged) {
        newState = useGroupA ? 7 : 3;
      } else {
        newState = useGroupA ? 3 : 7;
      }
      break;
    case 2:
      if (itemChanged) {
        newState = useGroupA ? 6 : 2;
      } else {
        newState = useGroupA ? 2 : 6;
      }
      break;
    case 3:
      if (itemChanged) {
        newState = useGroupA ? 5 : 1;
      } else {
        newState = useGroupA ? 1 : 5;
      }
      break;
    }
    newItem = player->mObj.mItemId;
  } else {
    if (inGroupA) {
      newState = 4;
    }
    if (inGroupB) {
      newState = 0;
    }
    newItem = Item::ITEM_NONE;
  }

  if (newState != 8) {
    setSendTrailedItem(playerIdx, (u8)newState, (u8)newItem);
  }
}

void ITEMHandler::updateLocalPendingItems() {
  for (u32 i = 0;
       i < NetManager::getInstance()
               ->m_matchMakingInfos[NetManager::getInstance()->m_currMMInfo]
               .m_localPlayerCount;
       i++) {
    u8 pid = (u8)NetManager::getInstance()->getLocalPlayerId(i);
    if (getStoredItemState(pid) == 1) {
      if (getAckStatus(pid, pid) == ACK_REJECTED) {
        setSendStoredItem(pid, 2, Item::ITEM_NONE);
      } else if (hasAllAcks(pid)) {
        setSendStoredItemState(pid, 2);
      } else if (System::RaceManager::spInstance->timer - m_itemGetTimes[pid] >
                 120) {
        if (hasAnyReject(pid)) {
          setSendStoredItem(pid, 2, Item::ITEM_NONE);
        } else {
          setSendStoredItemState(pid, 2);
        }
      }
    }
  }
}

u32 ITEMHandler::collectSortedPendingPlayers(Item::ItemObjId objId,
                                             u32* outPids) const {
  FixedPoolList<PendingPlayerNode, MAX_PLAYER_COUNT> list(
      offsetof(PendingPlayerNode, m_node));
  u32 count = 0;

  for (u32 pid = 0;
       pid < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
       pid++) {
    if (getStoredItemState(pid) == 1 &&
        Item::ItemBehavior::sBehaviors[getStoredItemImpl(pid)].mObjId ==
            objId) {
      u32 time = m_itemGetTimes[pid];
      PendingPlayerNode* node = list.alloc();
      node->m_pid = pid;
      node->m_time = time;
      list.append(node);
      count++;
    }
  }

  list.sort(PendingPlayerCmp());

  for (u32 i = 0; i < count; i++) {
    outPids[i] = list.getNth((u16)i)->m_pid;
  }
  return count;
}

} // namespace Net

extern "C" {

void fn_1_14F698(u8* out, u32 count) {
  Util::Random rng;
  for (u32 i = 0; i < count; i++) {
    out[i] = (u8)i;
  }
  for (s32 i = count - 1; i != 0; i--) {
    u32 j = rng.nextU32(i + 1);
    u8 tmp = out[i];
    out[i] = out[j];
    out[j] = tmp;
  }
}

void fn_1_14F7B8(bool isVs, u8* outAids) {
  Net::FixedPoolList<Net::AidRatingNode, MAX_PLAYER_COUNT> list(
      offsetof(Net::AidRatingNode, m_node));

  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    u8 a = (u8)aid;
    Net::NetManager* netMgr = Net::NetManager::getInstance();
    const Net::NetManager::MatchMakingInfo& mm =
        netMgr->m_matchMakingInfos[netMgr->m_currMMInfo];
    u16 rating;
    if (aid == mm.m_myAid) {
      if (isVs) {
        rating = System::SaveDataManager::spInstance->getCurrentLicense()->getVr().getPoints();
      } else {
        rating = System::SaveDataManager::spInstance->getCurrentLicense()->getBr().getPoints();
      }
    } else if (((1u << a) & mm.m_fullAidBitmap) != 0) {
      rating = Net::getRecvRating(aid, isVs);
    } else {
      rating = 0;
    }

    Net::AidRatingNode* node = list.alloc();
    node->m_aid = a;
    node->m_rating = rating;
    list.append(node);
  }

  list.sort(Net::AidRatingCmp());

  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    outAids[i] = list.getNth((u16)i)->m_aid;
  }
}

} // extern "C"
