#include "RACEHEADER1.hpp"

#include "net/NetManager.hpp"
#include "net/packets/USER.hpp"

#include <rk_common.h>
#include <rvl/os/os.h>
#include <string.h>

// RACEHEADER1 packet handler; struct layout and method names informed by Pulsar
// (MIT license, Copyright (c) 2023 MelgMKW, GameSource/MarioKartWii/RKNet/RH1.hpp).

extern "C" {
void NetManager_clearSplitSendRACEPointers(Net::NetManager* netMgr);
}

namespace Net {

RACEHEADER1Handler* RACEHEADER1Handler::spInstance;

static inline System::CourseId getValidCourseId(const RACEHEADER1Data& d) {
  if (d.m_courseId >= (System::CourseId)0 &&
      d.m_courseId <= (System::CourseId)0x42) {
    return d.m_courseId;
  } else {
    return (System::CourseId)-1;
  }
}

static inline void resetDataEntry(RACEHEADER1Data& data) {
  data.m_timer = 0;
  data.m_courseId = (System::CourseId)-1;
  data.m_teams = 0;
  data.m_selectId = 0;
  data.m_engineClass = 0;
  for (u32 i = 0; i < 2; i++) {
    data.m_kartIds[i] = -1;
    data.m_charIds[i] = -1;
    data.m_starRank[i] = 0;
  }
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    data.m_playerIdToAidMapping[i] = 0xff;
  }
}

static inline void resetAllDataEntries(RACEHEADER1Data* datas) {
  for (u8 i = 0; i < MAX_PLAYER_COUNT; i++) {
    resetDataEntry(datas[i]);
  }
}

static inline s32 getPlayerIdFromAid(u8 aid, u8 hudSlotId) {
  NetManager* netMgr = NetManager::getInstance();
  s32 count = -1;
  for (s32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    if (aid == netMgr->m_playerIdToAidMapping[i]) {
      count++;
      if ((u32)count == hudSlotId) {
        return i;
      }
    }
  }
  return -1;
}

inline s32 RACEHEADER1Handler::getCourseIdImpl() const {
  s32 otherCourseId;
  u32 adjustedCourseId;
  for (u8 i = 0; i < MAX_PLAYER_COUNT; i++) {
    // Apply the array offset after the stride so both inlined scans share the same base.
    const u8* entry = reinterpret_cast<const u8*>(this) + i * sizeof(RACEHEADER1Data);
    const RACEHEADER1Data* data = reinterpret_cast<const RACEHEADER1Data*>(
        entry + offsetof(RACEHEADER1Handler, m_RH1Datas));
    adjustedCourseId = data->m_courseId;
    if (adjustedCourseId <= 0x42) {
      adjustedCourseId = data->m_courseId;
      otherCourseId = data->m_courseId;
    } else {
      otherCourseId = -1;
    }

    if (otherCourseId != -1 && data->m_timer != 0) {
      if (adjustedCourseId <= 0x42) {
        return data->m_courseId;
      } else {
        return -1;
      }
    }
  }
  return -1;
}

inline const u8* RACEHEADER1Handler::getPlayerIdToAidMappingImpl() const {
  for (u8 i = 0; i < MAX_PLAYER_COUNT; i++) {
    if (getValidCourseId(m_RH1Datas[i]) != -1) {
      return m_RH1Datas[i].m_playerIdToAidMapping;
    }
  }
  return nullptr;
}

void RACEHEADER1Handler::createInstance() {
  if (spInstance == nullptr) {
    spInstance = new RACEHEADER1Handler();
  }
}

void RACEHEADER1Handler::destroyInstance() {
  if (spInstance != nullptr) {
    delete spInstance;
    spInstance = nullptr;
  }
}

void RACEHEADER1Handler::setPrepared() { m_prepared = true; }

void RACEHEADER1Handler::reset() {
  m_prepared = false;
  NetManager_clearSplitSendRACEPointers(NetManager::getInstance());
  m_hasNewRH1 = 0;
  m_hasNewValidRH1 = 0;
  m_unkC = 0;
  m_lastSentAid = 0xff;
  m_lastSendTime = 0;
  resetAllDataEntries(m_RH1Datas);
}

void RACEHEADER1Handler::update() {
  if (!m_prepared) {
    return;
  }

  exportPackets();
  importNewPackets();

  if (NetManager::getInstance()->hasFoundMatch()) {
    if ((u32)NetManager::getInstance()->matchMakingElapsedSeconds() >= 40 ||
        NetManager::getInstance()
                ->m_matchMakingInfos[NetManager::getInstance()->m_currMMInfo]
                .m_playerCount >= 6) {
      NetManager* netMgr2 = NetManager::getInstance();
      if (!netMgr2->m_matchMakingInfos[netMgr2->m_currMMInfo]
               .m_matchingSuspended) {
        netMgr2->setToMMSuspensionUnk2();
      }
    }
  }

  NetManager* netMgr3 = NetManager::getInstance();
  const NetManager::MatchMakingInfo& mm3 =
      netMgr3->m_matchMakingInfos[netMgr3->m_currMMInfo];
  if (mm3.m_numConnectedConsoles == 1 && !m_unk1 && mm3.m_matchingSuspended) {
    netMgr3->setToMMSuspensionUnk3();
  }

  if (courseValidImpl() ||
      (NetManager::getInstance()
           ->m_matchMakingInfos[NetManager::getInstance()->m_currMMInfo]
           .m_matchingSuspended &&
       NetManager::getInstance()->hasFoundMatch())) {
    if (!USERHandler::getInstance()->areAllMiisReady() &&
        USERHandler::getInstance()->hasAllRecvPackets() &&
        USERHandler::getInstance()->isRflReady()) {
      USERHandler::getInstance()->updateRflWifiInfo();
    }
  }
}

void RACEHEADER1Handler::resetAid(u8 aid) {
  m_hasNewRH1 &= ~(1u << aid);
  m_hasNewValidRH1 &= ~(1u << aid);
  m_unkC &= ~(1u << aid);
  resetDataEntry(m_RH1Datas[aid]);
}

bool RACEHEADER1Handler::courseValid() { return courseValidImpl(); }

inline bool RACEHEADER1Handler::courseValidImpl() {
  bool result = hasAllValidRH1();
  if (result) {
    return getCourseIdImpl() != -1;
  }
  return result;
}

s32 RACEHEADER1Handler::getKartId(u8 aid, u32 hudSlotId) const {
  return m_RH1Datas[aid].m_kartIds[hudSlotId];
}

s32 RACEHEADER1Handler::getCharId(u8 aid, u32 hudSlotId) const {
  return m_RH1Datas[aid].m_charIds[hudSlotId];
}

// getTeam validates a local copy of the course ID. Sharing the other
// accessors' helper makes the compiler emit an extra load here.
static inline s32 getTeamCourseId(const RACEHEADER1Data& data) {
  System::CourseId courseId = data.m_courseId;
  if ((u32)courseId <= 0x42) {
    return (s32)data.m_courseId;
  } else {
    return -1;
  }
}

u32 RACEHEADER1Handler::getTeam(u8 aid, u8 hudSlotId) const {
  s32 playerId = getPlayerIdFromAid(aid, hudSlotId);
  for (u8 i = 0; i < MAX_PLAYER_COUNT; i++) {
    if (getTeamCourseId(m_RH1Datas[i]) != -1) {
      return (m_RH1Datas[i].m_teams & (1 << playerId)) == 0;
    }
  }
  return 2;
}

u8 RACEHEADER1Handler::getStarRank(u8 aid, u8 hudSlotId) const {
  return m_RH1Datas[aid].m_starRank[hudSlotId];
}

s32 RACEHEADER1Handler::getCourseId() const {
  s32 otherCourseId;
  u32 adjustedCourseId;
  for (u8 i = 0; i < MAX_PLAYER_COUNT; i++) {
    const RACEHEADER1Data* data = &m_RH1Datas[i];
    adjustedCourseId = data->m_courseId;
    if (adjustedCourseId <= 0x42) {
      adjustedCourseId = data->m_courseId;
      otherCourseId = data->m_courseId;
    } else {
      otherCourseId = -1;
    }

    if (otherCourseId != -1 && data->m_timer != 0) {
      if (adjustedCourseId <= 0x42) {
        return data->m_courseId;
      } else {
        return -1;
      }
    }
  }
  return -1;
}

u32 RACEHEADER1Handler::getBattleType() const {
  for (u8 i = 0; i < MAX_PLAYER_COUNT; i++) {
    if (getValidCourseId(m_RH1Datas[i]) != -1) {
      return m_RH1Datas[i].m_teams >> 31;
    }
  }
  return 2;
}

u32 RACEHEADER1Handler::getPlayerCount() const {
  const u8* map = getPlayerIdToAidMappingImpl();
  u32 count = 0;
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    if (map[i] < MAX_PLAYER_COUNT) {
      count++;
    }
  }
  return count;
}

u32 RACEHEADER1Handler::getSelectId() const {
  for (u8 i = 0; i < MAX_PLAYER_COUNT; i++) {
    if (getValidCourseId(m_RH1Datas[i]) != -1) {
      return m_RH1Datas[i].m_selectId;
    }
  }
  return 0;
}

s32 RACEHEADER1Handler::getEngineClass() const {
  for (u8 i = 0; i < MAX_PLAYER_COUNT; i++) {
    if (getValidCourseId(m_RH1Datas[i]) != -1) {
      return m_RH1Datas[i].m_engineClass;
    }
  }
  return 0;
}

const u8* RACEHEADER1Handler::getPlayerIdToAidMapping() const {
  for (u8 i = 0; i < MAX_PLAYER_COUNT; i++) {
    if (getValidCourseId(m_RH1Datas[i]) != (System::CourseId)-1) {
      return m_RH1Datas[i].m_playerIdToAidMapping;
    }
  }
  return nullptr;
}

RACEHEADER1Handler::RACEHEADER1Handler() {
  m_prepared = false;
  m_hasNewRH1 = 0;
  m_hasNewValidRH1 = 0;
  m_unkC = 0;
  m_unk1 = false;
  NetManager_clearSplitSendRACEPointers(NetManager::getInstance());
  m_hasNewRH1 = 0;
  m_hasNewValidRH1 = 0;
  m_unkC = 0;
  m_lastSentAid = 0xff;
  m_lastSendTime = 0;
  resetAllDataEntries(m_RH1Datas);
  NetManager::getInstance()->m_lastRaceTimer = 0;
}

#pragma push
#pragma inline_max_auto_size(0)
RACEHEADER1Handler::~RACEHEADER1Handler() {
  NetManager* netMgr = NetManager::getInstance();
  u32 maxTimer = 0;
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    if (i != netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_myAid) {
      u32 timer = m_RH1Datas[(u8)i].m_timer;
      if (maxTimer < timer) {
        maxTimer = timer;
      }
    }
  }
  netMgr->m_lastRaceTimer = maxTimer;
}
#pragma pop

void RACEHEADER1Handler::resetAllData() {
  for (u8 i = 0; i < MAX_PLAYER_COUNT; i++) {
    resetDataEntry(m_RH1Datas[i]);
  }
}

void RACEHEADER1Handler::resetData(u8 aid) { resetDataEntry(m_RH1Datas[aid]); }

void RACEHEADER1Handler::exportPackets() {
  u64 now = OSGetTime();
  u32 elapsedMs = OSTicksToMilliseconds(now - m_lastSendTime);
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
    if (m_hasNewRH1 != 0) {
      if ((m_unkC & (1u << aid)) != 0) {
        exportDefaultPacket2(aid);
        m_unkC &= ~(1u << aid);
      } else if ((m_hasNewValidRH1 & (1u << aid)) == 0) {
        exportDefaultPacket1(aid);
      }
    }
    m_lastSentAid = aid;
    m_lastSendTime = now;
    break;
  }
}

void RACEHEADER1Handler::importNewPackets() {
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    NetManager* netMgr = NetManager::getInstance();
    u32 bit = 1u << (u8)aid;
    const NetManager::MatchMakingInfo& mm =
        netMgr->m_matchMakingInfos[netMgr->m_currMMInfo];
    if ((bit & mm.m_fullAidBitmap) != 0 && aid != mm.m_myAid) {
      PacketHolder<RACEHEADER1Packet>* holder =
          netMgr->m_recvRACEPackets[netMgr->m_lastRecvIdx[(u8)aid][1]][(u8)aid]
              ->getRaceHeader1Packet();
      u32 packetSize = holder->packetSize;
      if (packetSize != 0) {
        m_hasNewRH1 |= bit;
        if (packetSize == sizeof(RACEHEADER1Packet)) {
          PacketHolder<RACEHEADER1Packet>* incoming =
              NetManager::getInstance()
                  ->m_recvRACEPackets[NetManager::getInstance()
                                          ->m_lastRecvIdx[(u8)aid][1]][(u8)aid]
                  ->getRaceHeader1Packet();
          const RACEHEADER1Packet* pkt =
              static_cast<const RACEHEADER1Packet*>(incoming->packet);
          m_hasNewValidRH1 |= bit;
          if (pkt->m_unk17 == 1) {
            m_unkC |= bit;
          }
          m_RH1Datas[(u8)aid].m_timer = pkt->m_timer;
          m_RH1Datas[(u8)aid].m_courseId = (System::CourseId)pkt->m_courseId;
          m_RH1Datas[(u8)aid].m_teams = pkt->m_teams;
          m_RH1Datas[(u8)aid].m_selectId = pkt->m_selectId;
          m_RH1Datas[(u8)aid].m_engineClass = pkt->m_engineClass;
          memcpy(m_RH1Datas[(u8)aid].m_playerIdToAidMapping,
                 pkt->m_playerIdToAidMapping, MAX_PLAYER_COUNT);
          for (u8 i = 0; i < 2; i++) {
            u16 kc = pkt->m_kartAndChar[i];
            m_RH1Datas[(u8)aid].m_kartIds[i] = kc & 0xff;
            m_RH1Datas[(u8)aid].m_charIds[i] = (kc >> 8) & 0xff;
            m_RH1Datas[(u8)aid].m_starRank[i] = pkt->m_starRank[i];
          }
          m_RH1Datas[(u8)aid].m_teams = pkt->m_teams;
        }
      }
    }
  }
}

bool RACEHEADER1Handler::hasAllValidRH1() const {
  if (!NetManager::getInstance()->hasFoundMatch()) {
    return false;
  }
  if (m_hasNewValidRH1 != 0) {
    NetManager* netMgr = NetManager::getInstance();
    u32 myAidSlot =
        1 << netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_myAid;
    u32 fullBitmap =
        netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_fullAidBitmap;
    myAidSlot = fullBitmap & (m_hasNewValidRH1 | myAidSlot);
    return fullBitmap == myAidSlot;
  }
  return false;
}

#pragma push
#pragma inline_max_auto_size(0)
void RACEHEADER1Handler::exportDefaultPacket1(u8 aid) {
  RACEHEADER1Packet pkt;
  pkt.m_timer = 0;
  pkt.m_selectId = 0;
  pkt.m_lagFrames = 0;
  pkt.m_kartAndChar[0] = 0xffff;
  pkt.m_kartAndChar[1] = 0xffff;
  pkt.m_teams = 0;
  pkt.m_courseId = 0xff;
  pkt.m_unk17 = 1;
  pkt.m_engineClass = 0;
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    pkt.m_playerIdToAidMapping[i] = 0xff;
  }
  NetManager* netMgr = NetManager::getInstance();
  netMgr->m_sendRACEPackets[netMgr->m_lastSendIdx[aid]][aid]
      ->getRaceHeader1Packet()
      ->copy(&pkt, sizeof(RACEHEADER1Packet));
}

void RACEHEADER1Handler::exportDefaultPacket2(u8 aid) {
  RACEHEADER1Packet pkt;
  pkt.m_timer = 0;
  pkt.m_selectId = 0;
  pkt.m_lagFrames = 0;
  pkt.m_kartAndChar[0] = 0xffff;
  pkt.m_kartAndChar[1] = 0xffff;
  pkt.m_teams = 0;
  pkt.m_courseId = 0xff;
  pkt.m_unk17 = 2;
  pkt.m_engineClass = 0;
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    pkt.m_playerIdToAidMapping[i] = 0xff;
  }
  NetManager* netMgr = NetManager::getInstance();
  netMgr->m_sendRACEPackets[netMgr->m_lastSendIdx[aid]][aid]
      ->getRaceHeader1Packet()
      ->copy(&pkt, sizeof(RACEHEADER1Packet));
}
#pragma pop

} // namespace Net
