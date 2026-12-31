#include "ROOM.hpp"

#include "net/NetManager.hpp"
#include "net/packets/USER.hpp"

#include <string.h>

// ROOM packet handler; struct layout and method names informed by Pulsar
// (MIT license, Copyright (c) 2023 MelgMKW, GameSource/MarioKartWii/RKNet/ROOM.hpp).

namespace Net {

ROOMHandler* ROOMHandler::spInstance;

void ROOMHandler::createInstance() {
  if (spInstance == nullptr) {
    spInstance = new ROOMHandler();
  }
}

void ROOMHandler::destroyInstance() {
  if (spInstance != nullptr) {
    delete spInstance;
    spInstance = nullptr;
  }
}

void ROOMHandler::init(RoomRole role) {
  resetPackets();
  switch (role) {
  case ROLE_HOST: {
    NetManager* netMgr = NetManager::getInstance();
    u8 playerCount =
        netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_playerCount;
    netMgr->m_myStatusData.status = FRIEND_STATUS_OPEN_ROOM;
    netMgr->m_myStatusData.playerCount = playerCount;
    netMgr->m_myStatusData.currRace = 0;
    netMgr->m_myStatusData.regionId = -1;
    break;
  }
  case ROLE_GUEST: {
    NetManager* netMgr = NetManager::getInstance();
    u8 playerCount =
        netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_playerCount;
    netMgr->m_myStatusData.status = FRIEND_STATUS_PLAYING_WITH_FRIENDS;
    netMgr->m_myStatusData.playerCount = playerCount;
    netMgr->m_myStatusData.currRace = 0;
    netMgr->m_myStatusData.regionId = -1;
    break;
  }
  }
  m_role = role;
  m_initialized = true;
}

void ROOMHandler::reset() {
  m_initialized = false;
  resetPackets();
}

void ROOMHandler::update() {
  if (!m_initialized) {
    return;
  }
  if (!NetManager::getInstance()->hasFoundMatch()) {
    return;
  }

  exportPackets();
  importNewPackets();

  NetManager* netMgr = NetManager::getInstance();
  const NetManager::MatchMakingInfo& mm =
      netMgr->m_matchMakingInfos[netMgr->m_currMMInfo];
  s32 otherAids = mm.m_fullAidBitmap;
  otherAids &= ~(1 << mm.m_myAid);
  if (otherAids != (otherAids & USERHandler::getInstance()->getAidBitflag())) {
    if (USERHandler::getInstance()->hasAllRecvPackets() &&
        USERHandler::getInstance()->isRflReady()) {
      USERHandler::getInstance()->updateRflWifiInfo();
    }
  }
}

void ROOMHandler::setAllToSendPackets(u32 packet) {
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    NetManager* netMgr = NetManager::getInstance();
    if (aid != netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_myAid) {
      m_toSendPackets[aid] = packet;
    }
  }
}

u32 ROOMHandler::getRecvPacket(u32 aid) const { return m_recvPackets[aid]; }

void ROOMHandler::setToSendPacket(u32 aid, u32 packet) {
  m_toSendPackets[aid] = packet;
}

ROOMHandler::ROOMHandler() { reset(); }

ROOMHandler::~ROOMHandler() {}

void ROOMHandler::exportPackets() {
  u64 now = OSGetTime();
  u32 elapsedMs = OSTicksToMilliseconds(now - m_lastSentTime);
  if (elapsedMs < 170) {
    return;
  }

  u8 aid = m_lastSentAid + 1;
  NetManager* netMgr = NetManager::getInstance();
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    if (aid >= MAX_PLAYER_COUNT) {
      aid = 0;
    }
    const NetManager::MatchMakingInfo& mm =
        netMgr->m_matchMakingInfos[netMgr->m_currMMInfo];
    if (((1u << aid) & mm.m_fullAidBitmap) == 0) {
      aid++;
      continue;
    }
    if (aid == mm.m_myAid) {
      aid++;
      continue;
    }

    USERHandler::getInstance()->copySendToPacketHolder(aid);
    NetManager* nm = NetManager::getInstance();
    nm->m_sendRACEPackets[nm->m_lastSendIdx[aid]][aid]
        ->getSelectPacket()
        ->copy(&m_toSendPackets[aid], sizeof(ROOMPacket));
    m_lastSentAid = aid;
    m_lastSentTime = now;
    break;
  }
}

void ROOMHandler::importNewPackets() {
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    NetManager* netMgr = NetManager::getInstance();
    const NetManager::MatchMakingInfo& mm =
        netMgr->m_matchMakingInfos[netMgr->m_currMMInfo];
    if (((1u << (u8)aid) & mm.m_fullAidBitmap) && aid != mm.m_myAid) {
      PacketHolder<SELECTPacket>* holder =
          netMgr->m_recvRACEPackets[netMgr->m_lastRecvIdx[(u8)aid][3]][(u8)aid]
              ->getSelectPacket();
      if (holder->packetSize == sizeof(ROOMPacket)) {
        memcpy(&m_recvPackets[aid], holder->packet, sizeof(ROOMPacket));
      }
    }
  }
}

void ROOMHandler::resetPackets() {
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    clearToSendPacket(aid);
    clearRecvPacket(aid);
  }
  m_lastSentAid = 0xff;
  m_lastSentTime = 0;
  m_unk78 = 0;
}

void ROOMHandler::clearPacket(u32* packet) { *packet = 0u; }

void ROOMHandler::clearToSendPacket(u32 aid) {
  clearPacket(&m_toSendPackets[aid]);
}

void ROOMHandler::clearRecvPacket(u32 aid) { clearPacket(&m_recvPackets[aid]); }

void ROOMHandler::setToSendPacket2(u32 aid, u32 packet) {
  m_toSendPackets[aid] = packet;
}

void ROOMHandler::setRecvPacket(u32 aid, u32 packet) {
  m_recvPackets[aid] = packet;
}

u32* ROOMHandler::getToSendPacketPtr(u32 aid) { return &m_toSendPackets[aid]; }

u32* ROOMHandler::getRecvPacketPtr(u32 aid) { return &m_recvPackets[aid]; }

} // namespace Net
