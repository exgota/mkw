#include "SELECT.hpp"

#include "net/NetManager.hpp"
#include "net/packets/USER.hpp"
#include "system/RaceConfig.hpp"
#include "util/Random.hpp"

#include <rk_common.h>
#include <rvl/os/os.h>
#include <string.h>

// SELECT packet handler; struct layout and method names informed by Pulsar
// (MIT license, Copyright (c) 2023 MelgMKW, GameSource/MarioKartWii/RKNet/SELECT.hpp).

namespace System {
struct SaveDataManager {
  static u8* spInstance;
};
} // namespace System

extern "C" {
void NetManager_clearSplitSendRACEPointers(Net::NetManager* netMgr);
void fn_1_14F698(u8* outAids, u32 count);
void fn_1_14F7B8(bool isVs, u8* outAids);
}

namespace Net {

SELECTHandler* SELECTHandler::spInstance;

static inline u8* getActiveLicense() {
  u8* saveMgr = System::SaveDataManager::spInstance;
  s16 idx = *(s16*)(saveMgr + 0x36);
  if (idx >= 0) {
    return saveMgr + 0x38 + (u8)idx * 0x93f0;
  }
  return nullptr;
}

void SELECTHandler::createInstance(OnlineMode mode) {
  if (spInstance == nullptr) {
    spInstance = new SELECTHandler(mode);
  }
}

void SELECTHandler::destroyInstance() {
  if (spInstance != nullptr) {
    delete spInstance;
    spInstance = nullptr;
  }
}

void SELECTHandler::initPackets() {
  NetManager_clearSplitSendRACEPointers(NetManager::getInstance());
  resetSendPacket();
  resetReceivedPackets();

  m_lastSentToAid = 0xff;
  m_lastSentTime = 0;
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    m_lastRecvTimes[(u8)i] = 0;
    m_delaysFromPredictedRecvTimes[i] = 0;
    m_delayCounts[i] = 0;
  }

  m_hasNewSELECT = 0;
  m_hasNewRH1 = 0;
  m_aidsWithAccurateRaceSettings = 0;
  m_aidsWithAccurateAidPidMap = 0;
  m_aidsThatHaveVoted = 0;

  USERHandler::getInstance()->setSendVR();
  USERHandler::getInstance()->setSendBR();
  USERHandler::getInstance()->clearRecvAidBitflag();
}

void SELECTHandler::nop() {}

void SELECTHandler::update() {
  if (!NetManager::getInstance()->hasFoundMatch()) {
    return;
  }

  if (!hasAllSELECTPackets()) {
    clearRH1ReceivedBuffers();
  }

  prepareAndExportSELECTandUSER();
  importNewPackets();
  processNewPacketVoting();

  if (!USERHandler::getInstance()->areAllMiisReady() &&
      USERHandler::getInstance()->hasAllRecvPackets() &&
      USERHandler::getInstance()->isRflReady()) {
    USERHandler::getInstance()->updateRflWifiInfo();
  }
}

u8 SELECTHandler::getWinningVoter() const {
  if (m_sendPacket.m_phase == 2) {
    return m_sendPacket.m_winningVoterAid;
  }
  return 0xff;
}

s32 SELECTHandler::getWinningCourse() const {
  if (m_sendPacket.m_phase == 2) {
    return m_sendPacket.m_winningCourse;
  }
  return -1;
}

u32 SELECTHandler::getSelectId() const {
  if (m_sendPacket.m_phase != 0) {
    return m_sendPacket.m_selectId;
  }
  return 0;
}

u8 SELECTHandler::getEngineClass() const {
  if (m_sendPacket.m_phase != 0) {
    return m_sendPacket.m_engineClass;
  }
  return 0;
}

u32 SELECTHandler::getBattleType() const {
  if (m_sendPacket.m_phase != 0) {
    return (m_sendPacket.m_battleTypeAndTeams >> 31) ^ 1;
  }
  return 2;
}

const u8* SELECTHandler::getPlayerIdToAidMapping() const {
  return m_sendPacket.m_playerIdToAidMapping;
}

s32 SELECTHandler::getCharacterId(u8 aid, u32 hudSlotId) const {
  NetManager* netMgr = NetManager::getInstance();
  if (aid == netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_myAid) {
    return m_sendPacket.m_playersData[hudSlotId].m_character;
  }
  return m_recvPackets[aid].m_playersData[hudSlotId].m_character;
}

s32 SELECTHandler::getKartId(u8 aid, u32 hudSlotId) const {
  NetManager* netMgr = NetManager::getInstance();
  if (aid == netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_myAid) {
    return m_sendPacket.m_playersData[hudSlotId].m_kart;
  }
  return m_recvPackets[aid].m_playersData[hudSlotId].m_kart;
}

s32 SELECTHandler::getCourseVote(u8 aid, u32 hudSlotId) const {
  NetManager* netMgr = NetManager::getInstance();
  if (aid == netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_myAid) {
    return m_sendPacket.m_playersData[hudSlotId].m_courseVote;
  }
  return m_recvPackets[aid].m_playersData[hudSlotId].m_courseVote;
}

const SELECTPlayerData* SELECTHandler::getPlayerData(u8 aid,
                                                     u32 hudSlotId) const {
  NetManager* netMgr = NetManager::getInstance();
  if (aid == netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_myAid) {
    return &m_sendPacket.m_playersData[hudSlotId];
  }
  return &m_recvPackets[aid].m_playersData[hudSlotId];
}

u8 SELECTHandler::getStarRank(u8 aid, u32 hudSlotId) const {
  NetManager* netMgr = NetManager::getInstance();
  if (aid == netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_myAid) {
    return m_sendPacket.m_playersData[hudSlotId].m_starRank;
  }
  return m_recvPackets[aid].m_playersData[hudSlotId].m_starRank;
}

u32 SELECTHandler::getTeam(u32 aid, u32 hudSlotId) const {
  if (m_sendPacket.m_phase != 0) {
    return (m_sendPacket.m_battleTypeAndTeams &
            (1 << (hudSlotId + (aid << 1)))) == 0;
  }
  return 2;
}

bool SELECTHandler::hasAllSELECTPackets() const {
  if (!NetManager::getInstance()->hasFoundMatch()) {
    return true;
  }
  u32 bits = m_hasNewSELECT;
  NetManager* netMgr = NetManager::getInstance();
  bits |= 1 << netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_myAid;
  u32 full = netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_fullAidBitmap;
  return full == (full & bits);
}

bool SELECTHandler::isPrepared() const {
  u32 battleType;
  if (m_sendPacket.m_phase != 0) {
    if ((m_sendPacket.m_battleTypeAndTeams & 0x80000000) != 0) {
      battleType = 0;
    } else {
      battleType = 1;
    }
  } else {
    battleType = 2;
  }
  return battleType != 2;
}

void SELECTHandler::setPlayerData(s32 character, s32 kart, s32 courseVote,
                                  u32 hudSlotId, u8 starRank) {
  SELECTPlayerData& data = m_sendPacket.m_playersData[hudSlotId];
  data.m_character = character;
  data.m_kart = kart;
  data.m_courseVote = courseVote;
  data.m_starRank = starRank;
}

SELECTHandler::SELECTHandler(OnlineMode mode) {
  m_mode = mode;
  m_hasNewSELECT = 0;
  m_hasNewRH1 = 0;
  m_aidsWithAccurateRaceSettings = 0;
  m_aidsWithAccurateAidPidMap = 0;
  m_aidsThatHaveVoted = 0;
  NetManager* netMgr = NetManager::getInstance();
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    netMgr->m_avgDelays[i] = 0;
  }
}

#pragma push
#pragma inline_max_auto_size(0)
SELECTHandler::~SELECTHandler() {
  NetManager* netMgr = NetManager::getInstance();
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    const NetManager::MatchMakingInfo& mm =
        netMgr->m_matchMakingInfos[netMgr->m_currMMInfo];
    if (((1u << (u8)aid) & mm.m_fullAidBitmap) != 0 && aid != mm.m_myAid) {
      netMgr->m_avgDelays[(u8)aid] =
          m_delaysFromPredictedRecvTimes[(u8)aid] / m_delayCounts[(u8)aid];
    }
  }
}
#pragma pop

void SELECTHandler::resetSendPacket() {
  resetPacket(m_sendPacket);
  for (u32 i = 0;
       i < NetManager::getInstance()
               ->m_matchMakingInfos[NetManager::getInstance()->m_currMMInfo]
               .m_localPlayerCount;
       i++) {
    s32 pid = NetManager::getInstance()->getLocalPlayerId(i);
    if (pid >= 0 && pid < MAX_PLAYER_COUNT) {
      const System::RaceConfig::Player& player =
          System::RaceConfig::spInstance->mMenuScenario.mPlayers[(u8)pid];
      m_sendPacket.m_playersData[i].m_prevRaceRank = player.mPrevFinishPos;
      m_sendPacket.m_playersData[i].m_sumPoints = player.mPreviousScore;
    } else {
      m_sendPacket.m_playersData[i].m_prevRaceRank = 0;
      m_sendPacket.m_playersData[i].m_sumPoints = 0;
    }
  }
}

void SELECTHandler::resetReceivedPackets() {
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    resetPacket(m_recvPackets[i]);
  }
}

void SELECTHandler::resetPacket(SELECTPacket& packet) {
  resetPlayerData(packet.m_playersData);
  packet.m_winningCourse = -1;
  packet.m_selectId = 0;
  packet.m_battleTypeAndTeams = 0;
  packet.m_phase = 0;
  packet.m_winningVoterAid = 0xff;
  packet.m_engineClass = 0;
  packet.m_timeSender = 0;
  packet.m_timeReceived = 0;
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    packet.m_playerIdToAidMapping[i] = 0xff;
  }
}

void SELECTHandler::resetPlayerData(SELECTPlayerData* playersData) {
  for (u32 i = 0; i < 2; i++) {
    memset(&playersData[i], 0, 4);
    playersData[i].m_character = 0x30;
    playersData[i].m_kart = 0x24;
    playersData[i].m_courseVote = 0x43;
    playersData[i].m_starRank = 0;
  }
}

void SELECTHandler::handleReceivedPacketTimes(u8 aid) {
  OSTime now = OSGetTime();
  if (m_recvPackets[aid].m_timeSender != 0 &&
      m_recvPackets[aid].m_timeReceived != 0) {
    u64 nowMs = OSTicksToMilliseconds(now);
    if (nowMs >= m_recvPackets[aid].m_timeReceived) {
      u64 delaySum = m_delaysFromPredictedRecvTimes[aid];
      u64 delay = (nowMs - m_recvPackets[aid].m_timeReceived) / 2;
      m_delaysFromPredictedRecvTimes[aid] = delaySum + delay;
      u32 delayCount = m_delayCounts[aid];
      delayCount++;
      m_delayCounts[aid] = delayCount;
    }
  }
}

bool SELECTHandler::hasBattleTypeAndTeams() const {
  return m_sendPacket.m_battleTypeAndTeams != 0;
}

bool SELECTHandler::isTrackDecided() const {
  return m_sendPacket.m_winningCourse != -1;
}

bool SELECTHandler::everyoneHasAccurateRaceSettings() const {
  u32 bits = m_aidsWithAccurateRaceSettings;
  if (bits == 0) {
    return false;
  }
  if (m_sendPacket.m_battleTypeAndTeams != 0) {
    NetManager* netMgr = NetManager::getInstance();
    bits |= 1 << netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_myAid;
  }
  NetManager* netMgr = NetManager::getInstance();
  u32 full = netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_fullAidBitmap;
  return full == (full & bits);
}

bool SELECTHandler::everyoneHasVoted() const {
  u32 bits = m_aidsThatHaveVoted;
  if (bits == 0) {
    return false;
  }
  if (m_sendPacket.m_playersData[0].m_courseVote != 0x43) {
    NetManager* netMgr = NetManager::getInstance();
    bits |= 1 << netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_myAid;
  }
  NetManager* netMgr = NetManager::getInstance();
  u32 full = netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_fullAidBitmap;
  return full == (full & bits);
}

bool SELECTHandler::everyoneHasAccurateAidPidMap() const {
  u32 bits = m_aidsWithAccurateAidPidMap;
  if (bits == 0) {
    return false;
  }
  if (m_sendPacket.m_winningCourse != -1) {
    NetManager* netMgr = NetManager::getInstance();
    bits |= 1 << netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_myAid;
  }
  NetManager* netMgr = NetManager::getInstance();
  u32 full = netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_fullAidBitmap;
  return full == (full & bits);
}

void SELECTHandler::clearRH1ReceivedBuffers() {
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    NetManager* netMgr = NetManager::getInstance();
    netMgr->m_recvRACEPackets[netMgr->m_lastRecvIdx[(u8)aid][1]][(u8)aid]
        ->getRaceHeader1Packet()
        ->reset();
  }
}

void SELECTHandler::prepareAndExportSELECTandUSER() {
  u64 now = OSGetTime();
  u32 elapsedMs = OSTicksToMilliseconds(now - m_lastSentTime);
  if (elapsedMs < 170) {
    return;
  }

  u8 aid = m_lastSentToAid + 1;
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
    preparePacket(aid, now);
    NetManager* netMgr2 = NetManager::getInstance();
    netMgr2->m_sendRACEPackets[netMgr2->m_lastSendIdx[aid]][aid]
        ->getSelectPacket()
        ->copy(&m_sendPacket, sizeof(SELECTPacket));
    m_lastSentToAid = aid;
    m_lastSentTime = now;
    break;
  }
}

void SELECTHandler::importNewPackets() {
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    NetManager* netMgr = NetManager::getInstance();
    if (((1u << (u8)aid) &
         netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_fullAidBitmap) !=
            0 &&
        aid != netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_myAid) {
      PacketHolder<SELECTPacket>* holder =
          netMgr->m_recvRACEPackets[netMgr->m_lastRecvIdx[(u8)aid][3]][(u8)aid]
              ->getSelectPacket();
      if (holder->packetSize == sizeof(SELECTPacket)) {
        u64 now = OSGetTime();
        m_lastRecvTimes[(u8)aid] = now;
        m_hasNewSELECT |= 1u << (u8)aid;
        memcpy(&m_recvPackets[aid], holder->packet, sizeof(SELECTPacket));
        handleReceivedPacketTimes(aid);
        holder->reset();
      }
      if (hasAllSELECTPackets()) {
        NetManager* netMgr2 = NetManager::getInstance();
        PacketHolder<RACEHEADER1Packet>* rh1Holder =
            netMgr2
                ->m_recvRACEPackets[netMgr2->m_lastRecvIdx[(u8)aid][1]][(u8)aid]
                ->getRaceHeader1Packet();
        if (rh1Holder->packetSize != 0) {
          m_hasNewRH1 |= 1u << (u8)aid;
        }
      }
    }
  }
}

void SELECTHandler::preparePacket(u8 destAid, u64 now) {
  if (!hasAllSELECTPackets()) {
    return;
  }

  m_sendPacket.m_timeSender = OSTicksToMilliseconds(now);
  if (m_recvPackets[destAid].m_timeSender != 0) {
    m_sendPacket.m_timeReceived =
        m_recvPackets[destAid].m_timeSender +
        OSTicksToMilliseconds(now - m_lastRecvTimes[destAid]);
  } else {
    m_sendPacket.m_timeReceived = 0;
  }

  if (NetManager::getInstance()->hasFoundMatch()) {
    NetManager* netMgr = NetManager::getInstance();
    const NetManager::MatchMakingInfo& mm =
        netMgr->m_matchMakingInfos[netMgr->m_currMMInfo];
    if (mm.m_myAid == mm.m_hostAid) {
      if (m_sendPacket.m_battleTypeAndTeams == 0) {
        decideBattleTypeAndTeams();
        generateOwnSelectId();
        decideEngineClass();
      }
      if (everyoneHasVoted() && m_sendPacket.m_winningCourse == -1) {
        decideTrack();
        allocatePlayerIdsToAids();
      }
    }
  }
}

static inline void copyMap(SELECTPacket& dst, const SELECTPacket& src) {
  memcpy(dst.m_playerIdToAidMapping, src.m_playerIdToAidMapping,
         MAX_PLAYER_COUNT);
}

static inline bool hasMatchingMap(const SELECTPacket& lhs,
                                  const SELECTPacket& rhs) {
  const u8* a = lhs.m_playerIdToAidMapping;
  const u8* b = rhs.m_playerIdToAidMapping;
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    if (a[i] != b[i]) {
      return false;
    }
  }
  return true;
}

void SELECTHandler::processNewPacketVoting() {
  if (!hasAllSELECTPackets()) {
    return;
  }

  u32 bit;
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    NetManager* netMgr = NetManager::getInstance();
    bit = 1u << (u8)aid;
    u32 fullBitmap =
        netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_fullAidBitmap;
    if ((bit & fullBitmap) != 0) {
      if (aid != netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_myAid) {
        if (netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_myAid ==
            netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_hostAid) {
          switch (m_sendPacket.m_phase) {
          case 0:
            if (m_sendPacket.m_battleTypeAndTeams != 0 &&
                m_sendPacket.m_battleTypeAndTeams ==
                    m_recvPackets[aid].m_battleTypeAndTeams &&
                m_sendPacket.m_selectId == m_recvPackets[aid].m_selectId &&
                m_sendPacket.m_engineClass ==
                    m_recvPackets[aid].m_engineClass) {
              m_aidsWithAccurateRaceSettings |= bit;
            }
            if (everyoneHasAccurateRaceSettings()) {
              m_sendPacket.m_phase = 1;
            }
            break;
          case 1:
            if (m_sendPacket.m_winningCourse != -1 &&
                m_sendPacket.m_winningCourse ==
                    m_recvPackets[aid].m_winningCourse &&
                m_sendPacket.m_winningVoterAid ==
                    m_recvPackets[aid].m_winningVoterAid &&
                hasMatchingMap(m_sendPacket, m_recvPackets[aid])) {
              m_aidsWithAccurateAidPidMap |= bit;
            }
            if (everyoneHasAccurateAidPidMap()) {
              m_sendPacket.m_phase = 2;
            }
            break;
          }
        } else if (aid ==
                   netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_hostAid) {
          switch (m_sendPacket.m_phase) {
          case 0:
            m_sendPacket.m_battleTypeAndTeams =
                m_recvPackets[aid].m_battleTypeAndTeams;
            m_sendPacket.m_selectId = m_recvPackets[aid].m_selectId;
            m_sendPacket.m_engineClass = m_recvPackets[aid].m_engineClass;
            if (m_recvPackets[aid].m_phase != 0) {
              m_sendPacket.m_phase = 1;
            }
            break;
          case 1:
            if (everyoneHasVoted()) {
              u8 voterAid = m_recvPackets[aid].m_winningVoterAid;
              s32 course = m_recvPackets[aid].m_winningCourse;
              if (((1u << voterAid) & fullBitmap) == 0 && course != -1) {
                m_recvPackets[voterAid].m_playersData[0].m_courseVote = course;
              }
              m_sendPacket.m_winningVoterAid = voterAid;
              m_sendPacket.m_winningCourse = course;
              copyMap(m_sendPacket, m_recvPackets[aid]);
            }
            if (m_recvPackets[aid].m_phase > 1) {
              m_sendPacket.m_phase = 2;
            }
            break;
          }
        }

        if (hasAllSELECTPackets() &&
            m_recvPackets[aid].m_playersData[0].m_courseVote != 0x43) {
          m_aidsThatHaveVoted |= bit;
        }
        if (m_hasNewRH1 != 0) {
          m_sendPacket.m_phase = 2;
        }
      }
    }
  }
}

void SELECTHandler::decideBattleTypeAndTeams() {
  Util::Random rng;
  u32 val = 0;

  s32 pid = NetManager::getInstance()->getLocalPlayerId(0);
  u32 battleType;
  if (pid >= 0 && pid < MAX_PLAYER_COUNT) {
    battleType = System::RaceConfig::spInstance->mRaceScenario.mSettings
                     .mBattleType != 0;
  } else {
    battleType = rng.nextU32(2);
  }
  if (battleType != 0) {
    val |= 0x80000000;
  }

  switch (m_mode) {
  case ONLINEMODE_PRIVATE_VS:
  case ONLINEMODE_PRIVATE_BATTLE:
    decidePrivateTeams(val);
    break;
  case ONLINEMODE_PUBLIC_VS:
  case ONLINEMODE_PUBLIC_BATTLE:
    decidePublicTeams(val);
    break;
  }

  m_sendPacket.m_battleTypeAndTeams = val;
}

void SELECTHandler::generateOwnSelectId() {
  Util::Random rng;
  m_sendPacket.m_selectId = rng.nextU32();
}

void SELECTHandler::decideEngineClass() {
  Util::Random rng;
  NetManager* netMgr = NetManager::getInstance();
  USERHandler* user = USERHandler::getInstance();
  u32 minVr = 0xffffffff;
  u32 sumVr = 0;
  u16 count = 0;

  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    if (((1u << (u8)aid) &
         netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_fullAidBitmap) !=
        0) {
      count++;
      u16 vr;
      if (aid == netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_myAid) {
        u8* license = getActiveLicense();
        vr = *(u16*)(license + 0x9018);
      } else {
        vr = user->getRecvVR(aid);
      }
      sumVr += vr;
      if (vr < minVr) {
        minVr = vr;
      }
    }
  }

  sumVr /= count;
  u8 engineClass = 1;
  u32 roll = rng.nextU32(100);
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
      System::RaceConfig::Settings::GAMEMODE_PUBLIC_VS) {
    if (minVr >= 5300 && sumVr >= 5700) {
      if (roll < 20) {
        engineClass = 1;
      } else if (roll < 70) {
        engineClass = 2;
      } else {
        engineClass = 3;
      }
    } else if (minVr >= 4800 && sumVr >= 5200) {
      if (roll < 60) {
        engineClass = 1;
      } else if (roll < 100) {
        engineClass = 2;
      } else {
        engineClass = 3;
      }
    }
  } else {
    if (minVr >= 5000 && sumVr >= 5700) {
      if (roll < 20) {
        engineClass = 1;
      } else if (roll < 70) {
        engineClass = 2;
      } else {
        engineClass = 3;
      }
    } else if (minVr >= 4500 && sumVr >= 5200) {
      if (roll < 60) {
        engineClass = 1;
      } else {
        engineClass = 3;
        if (roll < 100) {
          engineClass = 2;
        }
      }
    }
  }
  m_sendPacket.m_engineClass = engineClass;
}

static inline u8 getVoterPlayerCount(const NetManager* manager, u8 aid, u8 myAid) {
  if (aid == myAid) {
    return manager->m_matchMakingInfos[manager->m_currMMInfo].m_localPlayerCount;
  }
  return manager->m_matchMakingInfos[manager->m_currMMInfo]
      .m_localPlayerCounts[aid].localPlayerCount;
}

void SELECTHandler::decideTrack() {
  u32 activeCount = 0;
  NetManager* netMgr = NetManager::getInstance();
  u32 fullBitmap =
      netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_fullAidBitmap;
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    if (((1u << (u8)aid) & fullBitmap) != 0) {
      activeCount++;
    }
  }

  if (activeCount <= 1) {
    return;
  }

  Util::Random rng;
  u32 chosenIdx = rng.nextU32(activeCount);
  NetManager* netMgr2 = NetManager::getInstance();
  u32 idx = 0;
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    if (((1u << (u8)aid) &
         netMgr2->m_matchMakingInfos[netMgr2->m_currMMInfo].m_fullAidBitmap) !=
        0) {
      if (idx == chosenIdx) {
        m_sendPacket.m_winningVoterAid = aid;
        NetManager* netMgr3 = NetManager::getInstance();
        u8 myAid = netMgr3->getMatchMakingInfo().m_myAid;
        if (aid == myAid) {
          for (u32 i = 0; i < getVoterPlayerCount(netMgr3, aid, myAid); i++) {
          }
          System::CourseId vote =
              (System::CourseId)m_sendPacket.m_playersData[0].m_courseVote;
          m_sendPacket.m_winningCourse = vote;
        } else {
          for (u32 i = 0; i < getVoterPlayerCount(netMgr3, aid, myAid); i++) {
          }
          System::CourseId vote =
              (System::CourseId)m_recvPackets[aid].m_playersData[0].m_courseVote;
          m_sendPacket.m_winningCourse = vote;
        }
        break;
      }
      idx++;
    }
  }

  if (m_sendPacket.m_winningCourse == -1) {
    if (m_mode == ONLINEMODE_PUBLIC_VS || m_mode == ONLINEMODE_PRIVATE_VS) {
      u32 track = rng.nextU32(32);
      System::RaceConfig* rc = System::RaceConfig::spInstance;
      if (track == (u32)rc->mRaceScenario.mSettings.mCourseId) {
        if (rc->mRaceScenario.mSettings.isOnline()) {
          track += rng.nextU32(31) + 1;
          if (track >= 32) {
            track -= 31;
          }
        }
      }
      m_sendPacket.m_winningCourse = track;
    } else {
      u32 stage = rng.nextU32(10);
      System::RaceConfig* rc = System::RaceConfig::spInstance;
      System::CourseId current = rc->mRaceScenario.mSettings.mCourseId;
      if (stage + 32 == (u32)current) {
        if (rc->mRaceScenario.mSettings.isOnline()) {
          stage += rng.nextU32(9) + 1;
          if (stage >= 10) {
            stage -= 9;
          }
        }
      }
      m_sendPacket.m_winningCourse = stage + 32;
    }
  }
}

void SELECTHandler::allocatePlayerIdsToAids() {
  u32 pid = 0;
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    NetManager* netMgr = NetManager::getInstance();
    if (((1u << (u8)aid) &
         netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_fullAidBitmap) !=
        0) {
      for (u32 i = 0;
           i < NetManager::getInstance()->getPlayerCountForAid(aid); i++) {
        m_sendPacket.m_playerIdToAidMapping[pid++] = aid;
      }
    }
  }
  for (u32 i = pid; i < MAX_PLAYER_COUNT; i++) {
    m_sendPacket.m_playerIdToAidMapping[i] = 0xff;
  }
}

bool SELECTHandler::hasMatchingPlayerIdToAid(const u8* lhs,
                                             const u8* rhs) const {
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    if (lhs[i] != rhs[i]) {
      return false;
    }
  }
  return true;
}

// Same result as NetManager::getPlayerCountForAid, which compiles differently.
static inline u8 getAidPlayerCount(NetManager* netMgr, u8 aid) {
  return aid == netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_myAid
             ? netMgr->m_matchMakingInfos[netMgr->m_currMMInfo]
                   .m_localPlayerCount
             : netMgr->m_matchMakingInfos[netMgr->m_currMMInfo]
                   .m_localPlayerCounts[aid]
                   .localPlayerCount;
}

void SELECTHandler::decidePublicTeams(u32& teams) {
  u8 sortedAids[MAX_PLAYER_COUNT];
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    sortedAids[i] = 0xff;
  }
  fn_1_14F7B8(m_mode == ONLINEMODE_PUBLIC_VS, sortedAids);

  u32 team0Count = 0;
  u32 team1Count = 0;
  u32 seenConsoles = 0;
  u32 lastTeam = 0;
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    u8 aid = sortedAids[i];
    if (((1u << aid) &
         NetManager::getInstance()
             ->m_matchMakingInfos[NetManager::getInstance()->m_currMMInfo]
             .m_fullAidBitmap) != 0) {
      seenConsoles++;
      if (seenConsoles == NetManager::getInstance()
              ->m_matchMakingInfos[NetManager::getInstance()->m_currMMInfo]
              .m_numConnectedConsoles) {
        for (u32 j = 0;
             j < getAidPlayerCount(NetManager::getInstance(), aid); j++) {
          if (team0Count > team1Count) {
            teams |= 1u << ((aid << 1) + j);
            lastTeam = 0;
            team1Count++;
          } else if (team0Count < team1Count) {
            lastTeam = 1;
            team0Count++;
          } else if (lastTeam != 0) {
            lastTeam = 1;
            team0Count++;
          } else {
            teams |= 1u << ((aid << 1) + j);
            lastTeam = 0;
            team1Count++;
          }
        }
      } else if (team0Count > team1Count) {
        for (u32 j = 0;
             j < getAidPlayerCount(NetManager::getInstance(), aid); j++) {
          teams |= 1u << ((aid << 1) + j);
          team1Count++;
          lastTeam = 0;
        }
      } else if (team0Count < team1Count) {
        for (u32 j = 0;
             j < getAidPlayerCount(NetManager::getInstance(), aid); j++) {
          team0Count++;
          lastTeam = 1;
        }
      } else if (lastTeam != 0) {
        for (u32 j = 0;
             j < getAidPlayerCount(NetManager::getInstance(), aid); j++) {
          team0Count++;
          lastTeam = 1;
        }
      } else {
        for (u32 j = 0;
             j < getAidPlayerCount(NetManager::getInstance(), aid); j++) {
          teams |= 1u << ((aid << 1) + j);
          team1Count++;
          lastTeam = 0;
        }
      }
    }
  }
}

void SELECTHandler::decidePrivateTeams(u32& teams) {
  u8 shuffledAids[MAX_PLAYER_COUNT];
  ((u32*)shuffledAids)[0] = 0;
  ((u32*)shuffledAids)[1] = 0;
  ((u32*)shuffledAids)[2] = 0;
  fn_1_14F698(shuffledAids, MAX_PLAYER_COUNT);

  u32 team0Count = 0;
  u32 team1Count = 0;
  u32 seenConsoles = 0;
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    u8 aid = shuffledAids[i];
    if (((1u << aid) &
         NetManager::getInstance()
             ->m_matchMakingInfos[NetManager::getInstance()->m_currMMInfo]
             .m_fullAidBitmap) != 0) {
      NetManager* netMgr = NetManager::getInstance();
      seenConsoles++;
      if (seenConsoles ==
          netMgr->m_matchMakingInfos[netMgr->m_currMMInfo]
              .m_numConnectedConsoles) {
        for (u32 j = 0;
             j < NetManager::getInstance()->getPlayerCountForAid(aid); j++) {
          if (team0Count >= team1Count) {
            teams |= 1u << ((aid << 1) + j);
            team1Count++;
          } else {
            team0Count++;
          }
        }
      } else if (team0Count >= team1Count) {
        for (u32 j = 0;
             j < NetManager::getInstance()->getPlayerCountForAid(aid); j++) {
          teams |= 1u << ((aid << 1) + j);
          team1Count++;
        }
      } else {
        u8 myAid = netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_myAid;
        for (u32 j = 0;
             j < (aid == myAid
                      ? netMgr->m_matchMakingInfos[netMgr->m_currMMInfo]
                            .m_localPlayerCount
                      : netMgr->m_matchMakingInfos[netMgr->m_currMMInfo]
                            .m_localPlayerCounts[aid]
                            .localPlayerCount);
             j++) {
          team0Count++;
        }
      }
    }
  }
}

} // namespace Net
