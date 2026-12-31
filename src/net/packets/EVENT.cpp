#include "EVENT.hpp"

#include "item/ItemNet.hpp"
#include "net/MiscPacketHandler.hpp"
#include "net/NetManager.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"

#include <string.h>

// EVENT packet handler; struct layout and method names informed by Pulsar
// (MIT license, Copyright (c) 2023 MelgMKW, GameSource/MarioKartWii/RKNet/EVENT.hpp).

namespace Net {

static inline s32 findLocalIdx(NetManager* netMgr, u8 aid, u32 playerId) {
  s32 localIdx = -1;
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    if (aid == netMgr->getAidFromPlayerId(i)) {
      localIdx++;
      if (i == playerId) {
        break;
      }
    }
  }
  return localIdx;
}

static inline void resetSendArr(EVENTEntry* toSend) {
  for (u32 i = 0; i < 24; i++) {
    EVENTEntry& e = toSend[i];
    e.m_expireFrame = 0;
    e.m_state = EVENT_STATE_FREE;
    e.m_itemObjId = 0x10;
    e.m_action = 0;
    e.m_dataLength = 0;
    memset(e.m_data, 0, sizeof(e.m_data));
  }
}

static inline void resetRecvArr(EVENTEntry (*recv)[24], u32 (*processed)[24]) {
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    EVENTEntry* recvBase = recv[aid];
    for (u32 i = 0; i < 24; i++) {
      EVENTEntry& e = recvBase[i];
      e.m_expireFrame = 0;
      e.m_state = EVENT_STATE_FREE;
      e.m_itemObjId = 0x10;
      e.m_action = 0;
      e.m_dataLength = 0;
      memset(e.m_data, 0, sizeof(e.m_data));
      processed[aid][i] = 0;
    }
  }
}

EVENTHandler* EVENTHandler::spInstance;

inline void EVENTHandler::resetImpl() {
  EVENTEntry* sendBase = m_toSendEntries;
  for (u32 i = 0; i < 24; i++) {
    resetEntry(sendBase[i]);
  }
  u32 i;
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    EVENTEntry* recvBase = m_recvEntries[aid];
    for (i = 0; i < 24; i++) {
      resetEntry(recvBase[i]);
      m_hasProcessedEntry[aid][i] = 0;
    }
  }
  m_freeDataInSendBuffer = 0xe0;
  m_isPrepared = true;
}

inline EVENTEntry* EVENTHandler::findFreeSendEntry() {
  EVENTEntry* entry = m_toSendEntries;
  for (u32 i = 0; i < 24; entry++, i++) {
    if (entry->m_state == EVENT_STATE_FREE) {
      return entry;
    }
  }
  return nullptr;
}

void EVENTHandler::createStaticInstance() {
  if (spInstance == nullptr) {
    spInstance = new EVENTHandler();
  }
}

void EVENTHandler::destroyStaticInstance() {
  if (spInstance != nullptr) {
    delete spInstance;
    spInstance = nullptr;
  }
}

void EVENTHandler::reset() {
  resetSendArr(m_toSendEntries);
  resetRecvArr(m_recvEntries, m_hasProcessedEntry);
  m_freeDataInSendBuffer = 0xe0;
  m_isPrepared = true;
}

void EVENTHandler::nop() {}

#pragma push
#pragma dont_inline on
void EVENTHandler::update() {
  if (m_isPrepared) {
    freeExpiredSendEntries();
    exportSendEntries();
    importReceivedEntries();
    processReceivedEntries();
  }
}
#pragma pop

void EVENTHandler::addEntry(s32 itemObjId, s32 action, const void* data,
                            u32 dataLength) {
  EVENTEntry* entry = findFreeSendEntry();

  entry->m_expireFrame = System::RaceManager::spInstance->timer + 200;
  entry->m_state = EVENT_STATE_FULL;
  entry->m_itemObjId = itemObjId;
  entry->m_action = action;
  memset(entry->m_data, 0, sizeof(entry->m_data));

  if (dataLength != 0) {
    memcpy(entry->m_data, data, dataLength);
    entry->m_dataLength = dataLength;
  } else {
    entry->m_dataLength = 0;
  }
}

bool EVENTHandler::hasFreeEntries() const {
  const EVENTEntry* entry = m_toSendEntries;
  for (u32 i = 0; i < 24; entry++, i++) {
    if (entry->m_state == EVENT_STATE_FREE) {
      return true;
    }
  }
  return false;
}

EVENTHandler::EVENTHandler() {
  m_isPrepared = false;
  resetImpl();
}

EVENTHandler::~EVENTHandler() {}

void EVENTHandler::freeExpiredSendEntries() {
  EVENTEntry* entry = m_toSendEntries;
  for (u32 i = 0; i < 24; i++, entry++) {
    if (entry->m_itemObjId != 0x10) {
      switch (entry->m_state) {
      case EVENT_STATE_FULL:
        if (entry->m_expireFrame < System::RaceManager::spInstance->timer) {
          entry->m_state = EVENT_STATE_EXPIRED;
        }
        break;
      case EVENT_STATE_EXPIRED:
        if (entry->m_expireFrame + 200 <
            System::RaceManager::spInstance->timer) {
          resetEntry(*entry);
        }
        break;
      }
    }
  }
}

void EVENTHandler::exportSendEntries() {
  u32 dataOffset = 0;
  EVENTPacket* sendPkt = MiscPacketHandler::getInstance()->getSendEventPacket();
  u8* dstTypes = sendPkt->entryTypes;
  u8* dstData = sendPkt->entryData;
  memset(sendPkt, 0, sizeof(EVENTPacket));

  for (u32 i = 0; i < 24; i++) {
    EVENTEntry& entry = m_toSendEntries[i];
    *dstTypes++ = getEntryType(entry);
    if ((s32)entry.m_state == EVENT_STATE_FULL && entry.m_dataLength != 0) {
      memcpy(dstData, entry.m_data, entry.m_dataLength);
      dataOffset += entry.m_dataLength;
      dstData += entry.m_dataLength;
    }
  }
  m_freeDataInSendBuffer = 0xe0 - dataOffset;

  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    NetManager* netMgr = NetManager::getInstance();
    const NetManager::MatchMakingInfo& mm =
        netMgr->m_matchMakingInfos[netMgr->m_currMMInfo];
    if (((1u << (u8)aid) & mm.m_fullAidBitmap) && aid != mm.m_myAid) {
      netMgr->m_sendRACEPackets[netMgr->m_lastSendIdx[(u8)aid]][(u8)aid]
          ->getEventPacket()
          ->copy(MiscPacketHandler::getInstance()->getSendEventPacket(),
                 dataOffset + 0x18);
    }
  }
}

void EVENTHandler::importReceivedEntries() {
  for (u32 playerId = 0;
       playerId < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
       playerId++) {
    u8 aid = NetManager::getInstance()->getAidFromPlayerId(playerId);
    if (NetManager::getInstance()->isAidConnected(aid) &&
        !NetManager::getInstance()->isMyAid(aid)) {
      NetManager* netMgr = NetManager::getInstance();
      PacketHolder<EVENTPacket>* holder =
          netMgr->m_recvRACEPackets[netMgr->m_lastRecvIdx[aid][7]][aid]
              ->getEventPacket();
      if (holder->packetSize != 0) {
        EVENTPacket* pkt = holder->getPacket();
        u8* srcTypes = pkt->entryTypes;
        u8* srcData = pkt->entryData;
        for (u32 i = 0; i < 24; i++) {
          EVENTEntry& entry = m_recvEntries[playerId][i];
          setItemAndActionFromType(*srcTypes++, entry);
          if (entry.m_itemObjId == 0x10) {
            entry.m_dataLength = 0;
          } else if (entry.m_action == 0) {
            entry.m_dataLength = 0;
          } else {
            entry.m_dataLength =
                Item::ItemNet::getEventSize((Item::ItemObjId)entry.m_itemObjId, entry.m_action);
          }
          if (entry.m_dataLength != 0) {
            memcpy(entry.m_data, srcData, entry.m_dataLength);
            srcData += entry.m_dataLength;
          }
        }
      }
    }
  }
}

void EVENTHandler::processReceivedEntries() {
  for (u32 playerId = 0;
       playerId < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
       playerId++) {
    NetManager* netMgr = NetManager::getInstance();
    u8 aid = netMgr->getAidFromPlayerId(playerId);
    if (NetManager::getInstance()->isAidConnected(aid) &&
        !NetManager::getInstance()->isMyAid(aid)) {
      s32 localIdx = findLocalIdx(netMgr, aid, playerId);
      if (localIdx == 0) {
        EVENTEntry* entry = m_recvEntries[playerId];
        u32* processed = m_hasProcessedEntry[playerId];
        for (u32 i = 0; i < 24; i++, entry++, processed++) {
          if (entry->m_itemObjId == 0x10) {
            *processed = 0;
          } else if (*processed == 0 && entry->m_action != 0) {
            processEntry(playerId, *entry);
            *processed = 1;
          }
        }
      }
    }
  }
}

void EVENTHandler::resetEntry(EVENTEntry& entry) {
  entry.m_expireFrame = 0;
  entry.m_state = EVENT_STATE_FREE;
  entry.m_itemObjId = 0x10;
  entry.m_action = 0;
  entry.m_dataLength = 0;
  memset(entry.m_data, 0, sizeof(entry.m_data));
}

u8 EVENTHandler::getEntryType(const EVENTEntry& entry) const {
  if (entry.m_state == EVENT_STATE_FREE ||
      entry.m_state == EVENT_STATE_EXPIRED || entry.m_itemObjId == 0x10) {
    return 0x10;
  }
  return (entry.m_itemObjId & 0x1f) | ((entry.m_action & 0x7) << 5);
}

void EVENTHandler::setItemAndActionFromType(u8 type, EVENTEntry& entry) {
  entry.m_itemObjId = type & 0x1f;
  entry.m_action = (type >> 5) & 0x7;
}

void EVENTHandler::processEntry(u32 playerId, EVENTEntry& entry) const {
  void* data = nullptr;
  if (entry.m_dataLength != 0) {
    data = entry.m_data;
  }
  Item::ItemNet::receive((Item::ItemObjId)entry.m_itemObjId, entry.m_action,
                         *(Item::ItemEvent*)data, playerId);
}

} // namespace Net
