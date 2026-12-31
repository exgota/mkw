#include "MiscPacketHandler.hpp"

#include "host_system/RKSystem.hpp"
#include "host_system/SystemManager.hpp"
#include "net/NetManager.hpp"
#include "net/packets/EVENT.hpp"
#include "net/packets/ITEM.hpp"
#include "net/packets/RACEHEADER1.hpp"
#include "net/packets/USER.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"
#include "ui/section/SectionMgr.hpp"

#include <rvl/os/os.h>
#include <string.h>

struct GameSceneStub {
  u8 _00[0x2538];
  bool _2538;
  bool _2539;
};

extern "C" {
void NetManager_clearSplitSendRACEPointers(Net::NetManager* netMgr);
void Raceinfo_setPlayerDisconnected(System::RaceManager* raceMgr, u8 playerId);
GameSceneStub* getGameScene();

void MiscPacketHandler_updateAsSpectator(Net::MiscPacketHandler* self);
void MiscPacketHandler_updateAsRacer(Net::MiscPacketHandler* self);
bool MiscPacketHandler_isPlayerConnected(Net::MiscPacketHandler* self,
                                         u32 playerId);
}

namespace Net {

// Online race start countdown timer; packet offsets informed by Pulsar
// (MIT license, Copyright (c) 2023 MelgMKW, GameSource/MarioKartWii/RKNet/RH1.hpp).
struct CountdownTimer {
  s16 m_timer;

  bool isFinished() const { return m_timer <= 0; }
  void reset() { m_timer = 3000; }
  void setTimer(s16 timer) { m_timer = timer; }
  s16 getTimer() const { return m_timer; }

  void syncFromPackets() {
    for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
      NetManager* nm = NetManager::getInstance();
      const NetManager::MatchMakingInfo& info = nm->getMatchMakingInfo();
      if (((1u << (u8)aid) & info.m_fullAidBitmap) != 0) {
        if (aid != info.m_myAid) {
          PacketHolder<RACEHEADER1Packet>* holder =
              nm->m_recvRACEPackets[nm->m_lastRecvIdx[(u8)aid][1]][(u8)aid]
                  ->getRaceHeader1Packet();
          if (holder->packetSize != 0) {
            const RACEHEADER1Packet* pkt =
                static_cast<const RACEHEADER1Packet*>(holder->packet);
            if (m_timer > 0 && m_timer > pkt->m_countdownTime) {
              m_timer = pkt->m_countdownTime;
            }
          }
        }
      }
    }
  }

  void update() {
    if (m_timer <= 0) {
      System::RaceManager::spInstance->canCountdownStart = true;
    }
    if (m_timer > 0) {
      f32 frameSize = System::SystemManager::sInstance->mFrameSize60;
      m_timer -= frameSize;
    }
    syncFromPackets();
  }
};

MiscPacketHandler* MiscPacketHandler::spInstance = nullptr;

static inline u8 getCurrRaceNum() {
  return UI::SectionMgr::sInstance->mSectionParams->mOnlineParams
      .mCurrentRaceNumber;
}

static inline void setMyStatusData(NetManager* nm, u8 status, u32 playerCount,
                                   u8 currRace, s32 region) {
  u8 race = currRace;
  nm->m_myStatusData.status = status;
  nm->m_myStatusData.playerCount = (u8)playerCount;
  nm->m_myStatusData.currRace = (race > 5) ? 5 : race;
  nm->m_myStatusData.regionId = region;
}

// One set of received or sent packet holders, indexed by aid
struct RACEPacketHolderRow {
  RACEPacketHolder* holders[MAX_PLAYER_COUNT];

  RACEPacketHolder* const* getHolders() const { return holders; }
};

// Index of each packet type in NetManager::m_lastRecvIdx
enum { RECV_IDX_RACEHEADER1 = 1, RECV_IDX_SELECT = 3 };

static inline const NetManager* getNetManager() { return NetManager::spInstance; }

static inline u32 isAidInMatch(const NetManager* nm, u8 aid) {
  return nm->getMatchMakingInfo().m_fullAidBitmap & (1 << aid);
}

static inline u8 getMyAid(const NetManager* nm) {
  return nm->getMatchMakingInfo().m_myAid;
}

static inline RACEPacketHolder* getRecvHolder(const NetManager* nm, u8 aid,
                                              u32 packetIdx) {
  return reinterpret_cast<const RACEPacketHolderRow*>(
             nm->m_recvRACEPackets)[nm->m_lastRecvIdx[aid][packetIdx]]
      .holders[aid];
}

static inline RACEPacketHolder* getRecvHolderFromRow(const NetManager* nm,
                                                     u8 aid, u32 packetIdx) {
  u32 idx = nm->m_lastRecvIdx[aid][packetIdx];
  const RACEPacketHolderRow* row =
      reinterpret_cast<const RACEPacketHolderRow*>(nm->m_recvRACEPackets) + idx;
  return row->holders[aid];
}

static inline RACEPacketHolder* getSelectRecvHolder(const NetManager* nm,
                                                    u8 aid, u32 packetIdx) {
  return *(*(nm->m_recvRACEPackets + nm->m_lastRecvIdx[aid][packetIdx]) + aid);
}

template <class T> static inline bool hasPacket(const PacketHolder<T>* holder) {
  return holder->packetSize != 0;
}

template <class T> static inline u32 getPacketSize(const PacketHolder<T>* holder) {
  return holder->packetSize;
}

template <class T> static inline const T* getPacket(const PacketHolder<T>* holder) {
  return static_cast<const T*>(holder->packet);
}

static inline void setAidBit(u32& aids, u8 aid) { aids |= 1 << aid; }

static inline s32 findPlayerIdForAid(NetManager* nm, u8 aid, u32 idx) {
  s32 found = -1;
  for (u32 pid = 0; pid < MAX_PLAYER_COUNT; pid++) {
    if (nm->m_playerIdToAidMapping[pid] == aid) {
      found++;
      if ((u32)found == idx) {
        return pid;
      }
    }
  }
  return -1;
}

} // namespace Net

extern "C" void RKNetPacketCreator_initStaticInstance() {
  if (!Net::MiscPacketHandler::spInstance) {
    Net::MiscPacketHandler::spInstance = new Net::MiscPacketHandler();
  }
}

extern "C" void RKNetPacketCreator_destroyStaticInstance() {
  if (Net::MiscPacketHandler::spInstance) {
    delete Net::MiscPacketHandler::spInstance;
    Net::MiscPacketHandler::spInstance = nullptr;
  }
}

extern "C" void RKNetPacketCreator_init(Net::MiscPacketHandler* self) {
  using namespace Net;

  if (!System::RaceConfig::spInstance->mRaceScenario.mSettings.isOnline()) {
    return;
  }

  NetManager_clearSplitSendRACEPointers(NetManager::getInstance());

  self->m_receivedRh1Aids = 0;
  self->m_receivedSelectAids = 0;
  self->m_finishedRaceAids = 0;
  memset(&self->m_sendRACEDATAPacket0, 0, sizeof(RACEDATAPacket) * 2);
  memset(&self->m_sendEVENTPackets, 0, sizeof(self->m_sendEVENTPackets));
  self->m_lastFriendStatusUpdateTime = 0;
  for (s32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    self->m_lastRecvRaceTimers[i] = 0;
  }

  NetManager* nm = NetManager::getInstance();
  switch (nm->m_roomType) {
  case NetManager::ROOM_TYPE_HOST_PRIVATE:
    switch (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode) {
    case System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS: {
      u8 race = getCurrRaceNum();
      u32 count = nm->m_matchMakingInfos[nm->m_currMMInfo].m_playerCount;
      setMyStatusData(nm, FRIEND_STATUS_FROOM_VS_HOST, count, race, -1);
      break;
    }
    case System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE: {
      u8 race = getCurrRaceNum();
      u32 count = nm->m_matchMakingInfos[nm->m_currMMInfo].m_playerCount;
      setMyStatusData(nm, FRIEND_STATUS_FROOM_BATTLE_HOST, count, race, -1);
      break;
    }
    }
    break;
  case NetManager::ROOM_TYPE_NONHOST_PRIVATE:
    switch (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode) {
    case System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS: {
      u8 race = getCurrRaceNum();
      u32 count = nm->m_matchMakingInfos[nm->m_currMMInfo].m_playerCount;
      setMyStatusData(nm, FRIEND_STATUS_FROOM_VS_NON_HOST, count, race, -1);
      break;
    }
    case System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE: {
      u8 race = getCurrRaceNum();
      u32 count = nm->m_matchMakingInfos[nm->m_currMMInfo].m_playerCount;
      setMyStatusData(nm, FRIEND_STATUS_FROOM_BATTLE_NON_HOST, count, race, -1);
      break;
    }
    }
    break;
  case NetManager::ROOM_TYPE_JOINING_FRIEND_VS_WW:
  case NetManager::ROOM_TYPE_JOINING_FRIEND_BT_WW:
    switch (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode) {
    case System::RaceConfig::Settings::GAMEMODE_PUBLIC_VS:
      setMyStatusData(
          NetManager::getInstance(), FRIEND_STATUS_PUBLIC_VS,
          NetManager::getInstance()
              ->m_matchMakingInfos[NetManager::getInstance()->m_currMMInfo]
              .m_playerCount,
          getCurrRaceNum(), -1);
      break;
    case System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE:
      setMyStatusData(
          NetManager::getInstance(), FRIEND_STATUS_PUBLIC_BT,
          NetManager::getInstance()
              ->m_matchMakingInfos[NetManager::getInstance()->m_currMMInfo]
              .m_playerCount,
          getCurrRaceNum(), -1);
      break;
    }
    break;
  default:
    switch (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode) {
    case System::RaceConfig::Settings::GAMEMODE_PUBLIC_VS: {
      s32 region = (nm->m_roomType == NetManager::ROOM_TYPE_VS_WW)
                       ? -1
                       : (s32)System::SystemManager::sInstance->mMatchingArea;
      setMyStatusData(
          NetManager::getInstance(), FRIEND_STATUS_PUBLIC_VS,
          NetManager::getInstance()
              ->m_matchMakingInfos[NetManager::getInstance()->m_currMMInfo]
              .m_playerCount,
          getCurrRaceNum(), region);
      break;
    }
    case System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE: {
      s32 region = (nm->m_roomType == NetManager::ROOM_TYPE_BT_WW)
                       ? -1
                       : (s32)System::SystemManager::sInstance->mMatchingArea;
      setMyStatusData(
          NetManager::getInstance(), FRIEND_STATUS_PUBLIC_BT,
          NetManager::getInstance()
              ->m_matchMakingInfos[NetManager::getInstance()->m_currMMInfo]
              .m_playerCount,
          getCurrRaceNum(), region);
      break;
    }
    }
    break;
  }

  self->m_isInitialized = true;
}

extern "C" void RKNetPacketCreator_calc(Net::MiscPacketHandler* self) {
  using namespace Net;

  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
          System::RaceConfig::Settings::GAMEMODE_GHOST_RACE &&
      NetManager::getInstance()->isConnectionStateIdleOrInMM()) {
    u64 now = OSGetTime();
    u32 elapsedMs =
        OSTicksToMilliseconds(now - self->m_lastFriendStatusUpdateTime);
    if (elapsedMs > 10000) {
      NetManager::getInstance()->m_shouldUpdateFriendStatus = true;
      self->m_lastFriendStatusUpdateTime = now;
    }
    return;
  }

  if (!self->m_isInitialized) {
    return;
  }

  switch (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode) {
  case System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_NO_INTRO:
    MiscPacketHandler_updateAsRacer(self);
    break;
  case System::RaceConfig::Settings::CAMERA_MODE_LIVE_VIEW:
    MiscPacketHandler_updateAsSpectator(self);
    break;
  }

  u64 now = OSGetTime();
  u32 elapsedMs =
      OSTicksToMilliseconds(now - self->m_lastFriendStatusUpdateTime);
  if (elapsedMs > 10000) {
    NetManager::getInstance()->m_shouldUpdateFriendStatus = true;
    self->m_lastFriendStatusUpdateTime = now;
  }
}

static inline s32 findPidLocalIdx(u8 targetAid, u32 playerId) {
  s32 idx = -1;
  for (u32 pid = 0; pid < MAX_PLAYER_COUNT; pid++) {
    if (Net::NetManager::getInstance()->getAidFromPlayerId(pid) == targetAid) {
      idx++;
      if (pid == playerId) {
        break;
      }
    }
  }
  return idx;
}

extern "C" void MiscPacketHandler_exportRacedata(Net::MiscPacketHandler* self, const void* data,
                            u32 size, u32 playerId) {
  using namespace Net;

  if (!NetManager::getInstance()->hasFoundMatch()) {
    return;
  }

  s32 idx = findPidLocalIdx(
      NetManager::getInstance()
          ->m_matchMakingInfos[NetManager::getInstance()->m_currMMInfo]
          .m_myAid,
      playerId);
  memcpy((u8*)&self->m_sendRACEDATAPacket0 + idx * size, data, size);
}

extern "C" Net::RACEDATAPacket* MiscPacketHandler_getRacedata(Net::MiscPacketHandler* self,
                                            u32 playerId) {
  using namespace Net;

  u8 aid = NetManager::getInstance()->getAidFromPlayerId(playerId);
  s32 idx = findPidLocalIdx(aid, playerId);
  NetManager* nm = NetManager::getInstance();
  return (RACEDATAPacket*)nm->m_recvRACEPackets[nm->m_lastRecvIdx[aid][4]][aid]
             ->getRaceDataPacket()
             ->packet +
         idx;
}

extern "C" void MiscPacketHandler_exportRH2(Net::MiscPacketHandler* self,
                            const Net::RACEHEADER2Packet* data) {
  using namespace Net;

  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    NetManager* nm = NetManager::getInstance();
    const NetManager::MatchMakingInfo& mm =
        nm->m_matchMakingInfos[nm->m_currMMInfo];
    if (((1 << (u8)aid) & mm.m_fullAidBitmap) && (u8)aid != mm.m_myAid) {
      nm->m_sendRACEPackets[nm->m_lastSendIdx[(u8)aid]][(u8)aid]
          ->getRaceHeader2Packet()
          ->copy(data, sizeof(RACEHEADER2Packet));
    }
  }
}

extern "C" Net::RACEHEADER2Packet* MiscPacketHandler_getRH2(Net::MiscPacketHandler* self,
                                               u32 playerId) {
  using namespace Net;

  u8 aid = NetManager::getInstance()->getAidFromPlayerId(playerId);
  NetManager* nm = NetManager::getInstance();
  return (RACEHEADER2Packet*)nm->m_recvRACEPackets[nm->m_lastRecvIdx[aid][2]]
                                                  [aid]
      ->getRaceHeader2Packet()
      ->packet;
}

namespace Net {

void MiscPacketHandler::clearSendRACEDATAs() {
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    NetManager* nm = NetManager::getInstance();
    nm->m_sendRACEPackets[nm->m_lastSendIdx[(u8)aid]][(u8)aid]
        ->getRaceDataPacket()
        ->reset();
  }
}

} // namespace Net

extern "C" void MiscPacketHandler_clearSentRH2(Net::MiscPacketHandler* self) {
  using namespace Net;

  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    NetManager* nm = NetManager::getInstance();
    nm->m_sendRACEPackets[nm->m_lastSendIdx[(u8)aid]][(u8)aid]
        ->getRaceHeader2Packet()
        ->reset();
  }
}

namespace Net {

void MiscPacketHandler::clearAidFromUnkBitfield(u32 aid) {
  m_receivedRh1Aids &= ~(1 << aid);
}

MiscPacketHandler::MiscPacketHandler()
    : m_isInitialized(false), m_unk1(false), m_receivedRh1Aids(0),
      m_receivedSelectAids(0), m_finishedRaceAids(0), m_localLagFrames(0),
      m_startCountdown(3000) {
  EVENTHandler::createStaticInstance();
  ITEMHandler::createStaticInstance();
}

MiscPacketHandler::~MiscPacketHandler() {
  EVENTHandler::destroyStaticInstance();
  ITEMHandler::destroyStaticInstance();
}

} // namespace Net

extern "C" void MiscPacketHandler_updateAsSpectator(Net::MiscPacketHandler* self) {
  using namespace Net;

  self->exportSpectatorRH1AndUser();
  self->importSpectatorPackets();

  NetManager* nm = NetManager::getInstance();
  if (!nm->m_matchMakingInfos[nm->m_currMMInfo].m_matchingSuspended) {
    nm->setToMMSuspensionUnk2();
  }

  EVENTHandler::getInstance()->update();
  ITEMHandler::getInstance()->update();
  self->disconnectSpectatorPlayers();
}

namespace Net {

// Adds the aid of every player that is still racing to expectedAids, then checks
// that all of them are in receivedAids.
static inline bool hasReceivedAllAids(const NetManager* const nm,
                                      u32 expectedAids,
                                      const u32 receivedAids) {
  for (u32 pid = 0;
       pid < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
       pid++) {
    if (((1 << pid) & nm->m_disconnectedPlayerIds) ||
        (System::RaceManager::spInstance->players[(u8)pid]->flags &
         System::DISCONNECTED)) {
      continue;
    }
    u32 bit = 1 << nm->getAidFromPlayerId(pid);
    if (bit & nm->getMatchMakingInfo().m_fullAidBitmap) {
      expectedAids |= bit;
    }
  }
  return (expectedAids & receivedAids) == expectedAids;
}

// updateAsRacer calls this instead of inlining it.
#pragma auto_inline off
bool MiscPacketHandler::hasAllPlayersRH1() const {
  if (!NetManager::getInstance()->hasFoundMatch()) {
    return true;
  }

  const NetManager* const nm = NetManager::spInstance;
  return hasReceivedAllAids(
      nm, 0, m_receivedRh1Aids | (1 << nm->getMatchMakingInfo().m_myAid));
}
#pragma auto_inline reset

} // namespace Net

#pragma push
#pragma opt_dead_assignments off
extern "C" void MiscPacketHandler_updateAsRacer(Net::MiscPacketHandler* self) {
  using namespace Net;

  self->exportRacerPackets();
  self->importRacerPackets();
  if (!self->hasAllPlayersRH1()) {
    return;
  }

  reinterpret_cast<CountdownTimer*>(&self->m_startCountdown)->update();

  if (System::RaceManager::spInstance->isAtLeastStage((System::RaceStage)4)) {
    NetManager* nm = NetManager::getInstance();
    if (!nm->m_matchMakingInfos[nm->m_currMMInfo].m_matchingSuspended) {
      nm->setToMMSuspensionUnk2();
    }
  }

  if ((NetManager::getInstance()->m_roomType >= NetManager::ROOM_TYPE_VS_WW &&
       NetManager::getInstance()->m_roomType <=
           NetManager::ROOM_TYPE_BT_REGIONAL) ||
      (NetManager::getInstance()->m_roomType >=
           NetManager::ROOM_TYPE_JOINING_FRIEND_VS_WW &&
       NetManager::getInstance()->m_roomType <=
           NetManager::ROOM_TYPE_JOINING_FRIEND_BT_REGIONAL)) {
    if (self->m_startCountdown <= 0) {
      NetManager* nm = NetManager::getInstance();
      if (nm->m_matchMakingInfos[nm->m_currMMInfo].m_matchingSuspended &&
          !System::RaceManager::spInstance->isAtLeastStage(
              (System::RaceStage)4)) {
        NetManager* nm2 = NetManager::getInstance();
        if (nm2->m_matchMakingInfos[nm2->m_currMMInfo].m_matchingSuspended) {
          nm2->setToMMSuspensionUnk3();
        }
      }
    }
  }

  if (self->m_startCountdown <= 0) {
    EVENTHandler::getInstance()->update();
    ITEMHandler::getInstance()->update();
    self->processLagFrames();
  }

  self->disconnectRacerPlayers();
}
#pragma pop

namespace Net {

static inline u32 getRH1RecvIdx(const NetManager* nm, u8 aid) {
  return nm->m_lastRecvIdx[aid][RECV_IDX_RACEHEADER1];
}

static inline RACEPacketHolder* getHolderInRow(const RACEPacketHolderRow* rows,
                                               u32 idx, u32 aid) {
  return rows[idx].getHolders()[aid];
}

static inline RACEPacketHolder* getRH1RecvHolder(const u8 aid) {
  NetManager* nm = NetManager::getInstance();
  return getHolderInRow(
      reinterpret_cast<const RACEPacketHolderRow*>(nm->m_recvRACEPackets),
      getRH1RecvIdx(nm, aid), (u8)aid);
}

static inline u32 getLastRecvRaceTimer(const MiscPacketHandler* self,
                                       const u8& aid) {
  return self->m_lastRecvRaceTimers[(u8)aid];
}

} // namespace Net

extern "C" u32 MiscPacketHandler_getPlayerRH1Timer(Net::MiscPacketHandler* self, u32 playerId) {
  using namespace Net;

  u32 aid = NetManager::getInstance()->getAidFromPlayerId(playerId);
  NetManager* nm = NetManager::getInstance();
  if ((1 << (u8)aid) & nm->getMatchMakingInfo().m_fullAidBitmap) {
    if (getRH1RecvHolder(aid)->getRaceHeader1Packet()->packetSize != 0) {
      const RACEHEADER1Packet* pkt = static_cast<const RACEHEADER1Packet*>(
          getRH1RecvHolder(aid)->getRaceHeader1Packet()->packet);
      if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode !=
          System::RaceConfig::Settings::CAMERA_MODE_LIVE_VIEW) {
        u32 lastTimer = getLastRecvRaceTimer(self, aid);
        if (pkt->m_timer - lastTimer >= 600) {
          return lastTimer;
        }
      }
      return pkt->m_timer;
    }
  }
  return 0;
}

namespace Net {

u16 MiscPacketHandler::getLagFrames(u8 aid) const {
  NetManager* nm = NetManager::getInstance();
  if ((1 << aid) & nm->m_matchMakingInfos[nm->m_currMMInfo].m_fullAidBitmap) {
    if (aid == nm->m_matchMakingInfos[nm->m_currMMInfo].m_myAid) {
      return m_localLagFrames;
    }
    return ((RACEHEADER1Packet*)nm->m_recvRACEPackets[nm->m_lastRecvIdx[aid][1]]
                                                     [aid]
                ->getRaceHeader1Packet()
                ->packet)
        ->m_lagFrames;
  }
  return 0;
}

} // namespace Net

extern "C" u32 MiscPacketHandler_getMaxRH1Timer(const Net::MiscPacketHandler* self) {
  using namespace Net;

  u32 maxTimer = 0;

  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    if (!NetManager::getInstance()->isMyAid(aid)) {
      if (getPacketSize(getRecvHolderFromRow(getNetManager(), aid,
                                             RECV_IDX_RACEHEADER1)
                            ->getRaceHeader1Packet())) {
        const RACEHEADER1Packet& pkt = *getPacket(
            getRecvHolderFromRow(getNetManager(), aid, RECV_IDX_RACEHEADER1)
                ->getRaceHeader1Packet());
        maxTimer = pkt.m_timer > maxTimer ? pkt.m_timer : maxTimer;
      }
    }
  }

  u32 lastTimer = NetManager::getInstance()->m_lastRaceTimer;
  if (maxTimer < lastTimer) {
    maxTimer = lastTimer;
  }
  return maxTimer + 1;
}

namespace Net {

void MiscPacketHandler::setItem(s32 itemId, u8 playerIdx) {
  ITEMHandler::getInstance()->setItem(playerIdx, itemId);
}

bool MiscPacketHandler::isItemNew(u8 playerIdx) const {
  return ITEMHandler::getInstance()->isItemNew(playerIdx);
}

s32 MiscPacketHandler::getStoredItem(u8 playerIdx) const {
  return ITEMHandler::getInstance()->getStoredItem(playerIdx);
}

void MiscPacketHandler::addItemEvent(Item::ItemObjId objId, s32 action,
                                     const void* data, u32 dataLength) {
  EVENTHandler::getInstance()->addEntry(objId, action, data, dataLength);
}

bool MiscPacketHandler::canAddItemEvent() {
  return EVENTHandler::getInstance()->hasFreeEntries();
}

u32 MiscPacketHandler::getUsedEventEntryCount() const {
  const EVENTEntry* entries = EVENTHandler::getInstance()->m_toSendEntries;
  u32 count = 0;
  for (u32 i = 0; i < 24; i++) {
    if (entries[i].m_state != EVENT_STATE_FREE) {
      count++;
    }
  }
  return count;
}

u32 MiscPacketHandler::getEventSpace() {
  return EVENTHandler::getInstance()->m_freeDataInSendBuffer;
}

} // namespace Net

extern "C" bool MiscPacketHandler_isPlayerConnected(Net::MiscPacketHandler* self,
                                                    u32 playerId) {
  using namespace Net;

  if (playerId < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount) {
    NetManager* nm = NetManager::getInstance();
    u8 aid = nm->getAidFromPlayerId(playerId);
    bool ret = false;
    if (((1 << aid) &
         NetManager::getInstance()
             ->m_matchMakingInfos[NetManager::getInstance()->m_currMMInfo]
             .m_fullAidBitmap) &&
        !((1 << playerId) & nm->m_disconnectedPlayerIds)) {
      ret = true;
    }
    return ret;
  }
  return false;
}

namespace Net {

bool MiscPacketHandler::isPlayerLocal(u32 playerId) {
  bool isPlayerIdLocal = false;
  if (playerId == NetManager::getInstance()->getLocalPlayerId(0) ||
      playerId == NetManager::getInstance()->getLocalPlayerId(1)) {
    isPlayerIdLocal = true;
  }
  return isPlayerIdLocal;
}

} // namespace Net

extern "C" s32 MiscPacketHandler_getHudSlotId(Net::MiscPacketHandler* self, u32 playerId) {
  for (u32 i = 0; i < 2; i++) {
    if (Net::NetManager::getInstance()->getLocalPlayerId(i) == playerId) {
      return i;
    }
  }
  return -1;
}

namespace Net {

void MiscPacketHandler::disconnectRacerPlayers() {
  for (u32 pid = 0;
       pid < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
       pid++) {
    NetManager* nm = NetManager::getInstance();
    u8 aid = nm->getAidFromPlayerId(pid);
    if (((1 << pid) & nm->m_disconnectedPlayerIds) ||
        !((1 << aid) &
          NetManager::getInstance()
              ->m_matchMakingInfos[NetManager::getInstance()->m_currMMInfo]
              .m_fullAidBitmap)) {
      Raceinfo_setPlayerDisconnected(System::RaceManager::spInstance, (u8)pid);
    }
  }
}

void MiscPacketHandler::disconnectSpectatorPlayers() {
  for (u32 pid = 0;
       pid < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
       pid++) {
    NetManager* nm = NetManager::getInstance();
    u8 aid = nm->getAidFromPlayerId(pid);
    if (((1 << pid) & nm->m_disconnectedPlayerIds) ||
        aid == NetManager::getInstance()
                   ->m_matchMakingInfos[NetManager::getInstance()->m_currMMInfo]
                   .m_myAid ||
        !((1 << aid) &
          NetManager::getInstance()
              ->m_matchMakingInfos[NetManager::getInstance()->m_currMMInfo]
              .m_fullAidBitmap) ||
        (m_finishedRaceAids & (1 << aid))) {
      Raceinfo_setPlayerDisconnected(System::RaceManager::spInstance, (u8)pid);
    }
  }
}

void MiscPacketHandler::processLagFrames() {
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    NetManager* nm = NetManager::getInstance();
    if (aid == nm->m_matchMakingInfos[nm->m_currMMInfo].m_myAid) {
      continue;
    }
    if (!((1 << (u8)aid) &
          nm->m_matchMakingInfos[nm->m_currMMInfo].m_fullAidBitmap)) {
      continue;
    }

    if (System::RKSystem::getStaticInstance()->_69) {
      u16 otherLag = getLagFrames((u8)aid);
      NetManager* nm2 = NetManager::getInstance();
      u16 myLag =
          ((1 << nm2->m_matchMakingInfos[nm2->m_currMMInfo].m_myAid) &
           nm2->m_matchMakingInfos[nm2->m_currMMInfo].m_fullAidBitmap)
              ? m_localLagFrames
              : 0;
      if (otherLag > myLag + 1) {
        GameSceneStub* scene = getGameScene();
        scene->_2539 = true;
        m_localLagFrames += 2;
        return;
      }
    } else {
      u16 otherLag = getLagFrames((u8)aid);
      NetManager* nm2 = NetManager::getInstance();
      u16 myLag =
          ((1 << nm2->m_matchMakingInfos[nm2->m_currMMInfo].m_myAid) &
           nm2->m_matchMakingInfos[nm2->m_currMMInfo].m_fullAidBitmap)
              ? m_localLagFrames
              : 0;
      if (otherLag > myLag) {
        GameSceneStub* scene = getGameScene();
        scene->_2539 = true;
        m_localLagFrames++;
        return;
      }
    }
  }

  if (getGameScene()->_2538) {
    m_localLagFrames += System::RKSystem::getStaticInstance()->_69 ? 2 : 1;
  }
}

static inline u32 getLocalVehicleId(u8 pid) {
  return System::RaceConfig::spInstance->mRaceScenario.mPlayers[pid].mVehicleId;
}

void MiscPacketHandler::exportRacerPackets() {
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    NetManager* nm = NetManager::getInstance();
    if (!((1 << (u8)aid) &
          nm->m_matchMakingInfos[nm->m_currMMInfo].m_fullAidBitmap) ||
        aid == nm->m_matchMakingInfos[nm->m_currMMInfo].m_myAid) {
      continue;
    }

    RACEHEADER1Packet rh1;
    rh1.m_timer = System::RaceManager::spInstance->timer;
    System::RaceConfig* rc = System::RaceConfig::spInstance;
    rh1.m_selectId = rc->mRaceScenario.mSettings.mSeed1;
    {
      u32 fullMap = nm->m_matchMakingInfos[nm->m_currMMInfo].m_fullAidBitmap;
      u32 myAid = static_cast<const volatile u8&>(
          nm->m_matchMakingInfos[nm->m_currMMInfo].m_myAid);
      rh1.m_lagFrames = ((1 << myAid) & fullMap) ? m_localLagFrames : 0;
    }

    u32 i;
    u32 teams = 0;
    if ((s32)rc->mRaceScenario.mSettings.mBattleType == 1) {
      teams |= 0x80000000;
    }
    System::RaceConfig::Player* players = rc->mRaceScenario.mPlayers;
    for (i = 0; i < MAX_PLAYER_COUNT; i++) {
      if (players[(u8)i].mTeam == 0) {
        teams |= (1 << i);
      }
    }
    rh1.m_teams = teams;

    System::RaceConfig* rc2 = System::RaceConfig::spInstance;
    rh1.m_courseId = rc2->mRaceScenario.mSettings.mCourseId;
    rh1.m_unk17 = 0;
    {
      u8 engineClass;
      if (rc2->mRaceScenario.mSettings.mModeFlags &
          System::RaceConfig::Settings::MODE_FLAG_MIRROR) {
        engineClass = 3;
      } else {
        s32 value = static_cast<const volatile u32&>(rc->mRaceScenario.mSettings.mEngineClass);
        engineClass = 1;
        if (value == 2) {
          engineClass = 2;
        }
      }
      rh1.m_engineClass = engineClass;
    }

    NetManager* nm2 = NetManager::getInstance();
    rh1.m_countdownTime = m_startCountdown - nm2->m_avgDelays[(u8)aid];

    for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
      rh1.m_playerIdToAidMapping[i] = nm2->getAidFromPlayerId(i);
    }

    for (u32 i = 0;
         i < NetManager::getInstance()
                 ->m_matchMakingInfos[NetManager::getInstance()->m_currMMInfo]
                 .m_localPlayerCount;
         i++) {
      u8 pid0 = NetManager::getInstance()->getLocalPlayerId(i);
      u32 vehicle = getLocalVehicleId(pid0);
      u8 pid1 = NetManager::getInstance()->getLocalPlayerId(i);
      u16 val = (u16)((vehicle << 8) & 0xff00);
      val = (u16)((val & 0xff00) |
                  (System::RaceConfig::spInstance->mRaceScenario.mPlayers[pid1]
                       .mCharacterId &
                   0xff));
      rh1.m_kartAndChar[i] = val;
      rh1.m_starRank[i] =
          UI::SectionMgr::sInstance->mSectionParams->mCombos[i].mRank;
    }

    if (NetManager::getInstance()
            ->m_matchMakingInfos[NetManager::getInstance()->m_currMMInfo]
            .m_localPlayerCount == 1) {
      rh1.m_kartAndChar[1] = 0xffff;
      rh1.m_starRank[1] = 0;
    }

    NetManager* nm3 = NetManager::getInstance();
    nm3->m_sendRACEPackets[nm3->m_lastSendIdx[(u8)aid]][(u8)aid]
        ->getRaceHeader1Packet()
        ->copy(&rh1, sizeof(RACEHEADER1Packet));

    NetManager* nm4 = NetManager::getInstance();
    nm4->m_sendRACEPackets[nm4->m_lastSendIdx[(u8)aid]][(u8)aid]
        ->getRaceDataPacket()
        ->copy(&m_sendRACEDATAPacket0,
               nm4->m_matchMakingInfos[nm4->m_currMMInfo].m_localPlayerCount *
                   sizeof(RACEDATAPacket));

    if (USERHandler::getInstance()->isPrepared() &&
        !(m_receivedRh1Aids & (1 << (u8)aid))) {
      USERHandler::getInstance()->copySendToPacketHolder((u8)aid);
    }
  }
}

enum EngineClass { ENGINE_CLASS_50, ENGINE_CLASS_100, ENGINE_CLASS_150 };
enum BattleType { BATTLE_TYPE_BALLOON, BATTLE_TYPE_COIN };

static inline const System::RaceConfig::Player&
getScenarioPlayer(const System::RaceConfig::Scenario& scenario, u8 pid) {
  return scenario.mPlayers[pid];
}

static inline u32 packTeams(bool isCoinBattle) {
  u32 teams = 0;
  if (isCoinBattle) {
    teams |= 0x80000000;
  }
  for (u32 pid = 0; pid < MAX_PLAYER_COUNT; pid++) {
    if (getScenarioPlayer(System::RaceConfig::spInstance->mRaceScenario, pid)
            .mTeam == 0) {
      teams |= 1 << pid;
    }
  }
  return teams;
}

static inline u32 getRaceTimer() { return System::RaceManager::spInstance->timer; }

static inline System::CourseId getCourseId() {
  return System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId;
}

static inline EngineClass getEngineClass() {
  System::RaceConfig* const config = System::RaceConfig::spInstance;
  return (EngineClass)config->mRaceScenario.mSettings.mEngineClass;
}

static inline RACEPacketHolder* getSendHolder(u32 aid) {
  return NetManager::spInstance
      ->m_sendRACEPackets[NetManager::spInstance->m_lastSendIdx[(u8)aid]]
                         [(u8)aid];
}

void MiscPacketHandler::exportSpectatorRH1AndUser() {
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    const NetManager* const nm = NetManager::spInstance;
    if (!((1 << (u8)aid) & nm->getMatchMakingInfo().m_fullAidBitmap) ||
        aid == nm->getMatchMakingInfo().m_myAid) {
      continue;
    }

    RACEHEADER1Packet rh1;
    rh1.m_timer = getRaceTimer();
    rh1.m_selectId =
        System::RaceConfig::spInstance->mRaceScenario.mSettings.mSeed1;
    rh1.m_lagFrames = 0;
    rh1.m_teams = packTeams((BattleType)System::RaceConfig::spInstance
                                ->mRaceScenario.mSettings.mBattleType ==
                            BATTLE_TYPE_COIN);

    const System::RaceConfig* const config = System::RaceConfig::spInstance;
    rh1.m_courseId = getCourseId();
    rh1.m_unk17 = 2;
    {
      u8 engineClass;
      if (config->mRaceScenario.mSettings.mModeFlags &
          System::RaceConfig::Settings::MODE_FLAG_MIRROR) {
        engineClass = 3;
      } else {
        EngineClass value = getEngineClass();
        engineClass = 1;
        if (value == ENGINE_CLASS_150) {
          engineClass = 2;
        }
      }
      rh1.m_engineClass = engineClass;
    }

    rh1.m_countdownTime = 0;

    for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
      rh1.m_playerIdToAidMapping[i] = nm->getAidFromPlayerId(i);
    }

    rh1.m_kartAndChar[0] = 0xffff;
    rh1.m_starRank[0] = 0;
    rh1.m_kartAndChar[1] = 0xffff;
    rh1.m_starRank[1] = 0;

    getSendHolder(aid)->getRaceHeader1Packet()->copy(&rh1,
                                                     sizeof(RACEHEADER1Packet));

    if (USERHandler::getInstance()->isPrepared() &&
        !(m_receivedRh1Aids & (1 << (u8)aid))) {
      USERHandler::getInstance()->copySendToPacketHolder((u8)aid);
    }
  }
}

void MiscPacketHandler::importRacerPackets() {
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    const NetManager* nm = NetManager::getInstance();
    if (!isAidInMatch(nm, aid) || aid == nm->getMatchMakingInfo().m_myAid) {
      continue;
    }

    if (getPacketSize(
            getRecvHolder(nm, aid, RECV_IDX_RACEHEADER1)->getRaceHeader1Packet())) {
      const RACEHEADER1Packet* pkt = static_cast<const RACEHEADER1Packet*>(
          getRecvHolder(nm, aid, RECV_IDX_RACEHEADER1)
              ->getRaceHeader1Packet()
              ->packet);
      if (pkt->m_selectId != 0) {
        m_receivedRh1Aids = m_receivedRh1Aids | (1 << (u8)aid);
      }

      if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
          System::RaceConfig::Settings::CAMERA_MODE_LIVE_VIEW) {
        u32 timer = pkt->m_timer;
        m_lastRecvRaceTimers[aid] = timer;
      } else if (!(pkt->m_timer - m_lastRecvRaceTimers[aid] >= 600)) {
        if (System::RaceManager::spInstance->isAtLeastStage(System::RACE)) {
          u32 timer = pkt->m_timer;
          m_lastRecvRaceTimers[aid] = timer;
        }
      } else {
        s32 pid = findPlayerIdForAid(NetManager::getInstance(), (u8)aid, 0);
        if (MiscPacketHandler_isPlayerConnected(this, pid)) {
          m_unk1 = true;
        }
      }
    }

    if (getNetManager()
            ->m_recvRACEPackets[getNetManager()
                                    ->m_lastRecvIdx[(u8)aid][RECV_IDX_SELECT]]
                               [(u8)aid]
            ->getSelectPacket()
            ->packetSize != 0) {
      setAidBit(m_receivedSelectAids, aid);
    }
  }
}

void MiscPacketHandler::importSpectatorPackets() {
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    if (!isAidInMatch(NetManager::getInstance(), aid) ||
        aid == getMyAid(NetManager::getInstance())) {
      continue;
    }

    if (hasPacket(getRecvHolder(NetManager::getInstance(), aid,
                                RECV_IDX_RACEHEADER1)
                      ->getRaceHeader1Packet())) {
      const RACEHEADER1Packet* pkt = static_cast<const RACEHEADER1Packet*>(
          getRecvHolder(NetManager::getInstance(), aid, RECV_IDX_RACEHEADER1)
              ->getRaceHeader1Packet()
              ->packet);
      if (pkt->m_selectId != 0) {
        u32 aids = m_receivedRh1Aids;
        aids |= (u32)(1 << (u8)aid);
        m_receivedRh1Aids = aids;
      }
      if (pkt->m_unk17 != 0) {
        u32 aids = m_finishedRaceAids;
        aids |= (u32)(1 << (u8)aid);
        m_finishedRaceAids = aids;
      }
    }

    if (hasPacket(getSelectRecvHolder(NetManager::getInstance(), aid,
                                      RECV_IDX_SELECT)
                      ->getSelectPacket())) {
      setAidBit(m_receivedSelectAids, aid);
    }
  }
}

} // namespace Net

extern "C" void fn_1_14563C(Net::CountdownTimer* self);

extern "C" bool fn_1_145484(const Net::CountdownTimer* self) {
  return self->m_timer <= 0;
}

extern "C" void fn_1_145498(Net::CountdownTimer* self) {
  self->m_timer = 3000;
}

// Keep register allocation consistent in the packet loop and its inlined copy.
#pragma push
#pragma opt_dead_assignments off
extern "C" void fn_1_1454A4(Net::CountdownTimer* self) {
  if (self->m_timer <= 0) {
    System::RaceManager::spInstance->canCountdownStart = true;
  }
  if (self->m_timer > 0) {
    f32 frameSize = System::SystemManager::sInstance->mFrameSize60;
    self->m_timer -= frameSize;
  }
  fn_1_14563C(self);
}

extern "C" void fn_1_145638() {}

extern "C" void fn_1_14563C(Net::CountdownTimer* self) {
  using namespace Net;
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    NetManager* nm = NetManager::getInstance();
    const NetManager::MatchMakingInfo& info = nm->getMatchMakingInfo();
    if (((1u << (u8)aid) & info.m_fullAidBitmap) != 0) {
      if (aid != info.m_myAid) {
        PacketHolder<RACEHEADER1Packet>* holder =
            nm->m_recvRACEPackets[nm->m_lastRecvIdx[(u8)aid][1]][(u8)aid]
                ->getRaceHeader1Packet();
        if (holder->packetSize != 0) {
          const RACEHEADER1Packet* pkt =
              static_cast<const RACEHEADER1Packet*>(holder->packet);
          if (self->m_timer > 0 && self->m_timer > pkt->m_countdownTime) {
            self->m_timer = pkt->m_countdownTime;
          }
        }
      }
    }
  }
}

#pragma pop

extern "C" void fn_1_145760(Net::CountdownTimer* self, s16 timer) {
  self->m_timer = timer;
}

extern "C" s16 fn_1_145768(const Net::CountdownTimer* self) {
  return self->m_timer;
}
