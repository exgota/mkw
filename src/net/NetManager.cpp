#include "NetManager.hpp"

#include "net/MatchMakingStrings.hpp"
#include "net/MiscPacketHandler.hpp"
#include "net/packets/ROOM.hpp"
#include "net/packets/USER.hpp"

#include "host_system/RKSystem.hpp"
#include "host_system/SystemManager.hpp"
#include "host_system/eggAsyncDvdStatus.hpp"
#include "system/RaceConfig.hpp"
#include "system/SaveDataManager.hpp"
#include "ui/section/SectionMgr.hpp"

#include <dwc/common/dwc_error.h>
#include <dwc/common/dwc_init.h>
#include <rvl/net.h>

#include <string.h>

extern "C" int snprintf(char* s, size_t n, const char* format, ...);

// Layout and method roles informed by Pulsar (MIT license, Copyright (c) 2023
// MelgMKW, GameSource/MarioKartWii/RKNet/RKNetController.hpp) and
// mkw-structures (Seeky).

namespace System {
extern void* ptr_Nwc24Manager;
bool LicenseMgr_generate5688Bitfield(const License* license);
} // namespace System

namespace {

struct FriendManagerLayout {
  u8 _00[0x1c];
  u8 userData[0x80];
  u8 friends[30][0xc];
  u8 friends2[30][0xc];
  u32 pids[30];
  inline s32 collectPids();
};

struct SaveDataManagerLayout {
  u8 _00[0x36];
  s16 mCurrentLicenseId;
  System::License mLicenses[4];
};

struct USERHandlerLayout {
  bool isPrepared;
  u8 _01[7];
  Net::USERPacket toSend;
};

struct RaceHeaderRaw {
  u32 magic;
  u32 crc;
  u8 sizes[8];
};

struct SOLibraryConfig {
  void* (*alloc)(u32, u32);
  void (*free)(u32, void*);
};

struct RatingRangeEntry {
  u16 m_upperDelta;
  u16 m_lowerDelta;
};

struct RatingRangeTable {
  RatingRangeEntry m_entries[5];
};

struct MatchMakingRange {
  RatingRangeTable m_ranges[2]; // VR, BR
};

struct LicenseRatingLayout {
  u8 _00[0x9018];
  u16 vr;
  u8 _901a[0x6];
  u16 br;
};

static inline System::License* getCurrentLicense() {
  SaveDataManagerLayout* sdm = reinterpret_cast<SaveDataManagerLayout*>(
      System::SaveDataManager::spInstance);
  s16 id = sdm->mCurrentLicenseId;
  if (id >= 0) {
    return &sdm->mLicenses[static_cast<u8>(id)];
  }
  return nullptr;
}

static inline LicenseRatingLayout* getCurrentLicenseRating() {
  return reinterpret_cast<LicenseRatingLayout*>(getCurrentLicense());
}

} // namespace

extern "C" {
extern const u32 lbl_1_rodata_AA70 = 0;

//! Buffer size of each packet type in a RACE packet, then their total.
extern const u32 lbl_1_rodata_AA74[9] = {0x10, 0x28, 0x28, 0x38, 0x80,
                                         0xc0, 0x10, 0xf8, 0x2e0};

// DWC game name and secret key
extern const char lbl_1_rodata_AA98[16] = "mariokartwii";
extern const char lbl_1_rodata_AAA8[8] = "9r3Rmy";
const char* lbl_1_data_DD90 = lbl_1_rodata_AA98;
const char* lbl_1_data_DD94 = lbl_1_rodata_AAA8;

//! Default VR/BR search range of each rating group.
RatingRangeTable lbl_1_data_DD98 = {
    {{3000, 3000}, {1500, 1500}, {750, 750}, {1500, 1500}, {2500, 2500}}};
extern FriendManagerLayout* lbl_1_bss_4A30;

void RKNetController_mainNetworkLoop(Net::NetManager* self);
void RKNetController_trySendNextRACEPacket(Net::NetManager* self);
void RKNetController_processRACEPacket(Net::NetManager* self, u8 aid,
                                       u8* cursor, u32 size);
void RKNetController_updateStatusData(Net::NetManager* self);
void NetManager_connect(Net::NetManager* self);

void NetManager_updateFriendsStatus(Net::NetManager* self);
void NetManager_clearSplitSendRACEPointers(Net::NetManager* self);
void NetManager_mainNetworkLoop(void* arg);
void NetManager_sendPacketsAndUpdateUSER(Net::NetManager* self);
void NetManager_combineSplitSendPackets(Net::NetManager* self);
bool NetManager_sendAidNextRACEPacket(Net::NetManager* self, u8 aid);
u32 NetManager_getSplitSendPacketsTotalSize(Net::NetManager* self, u8 aid);
void NetManager_userRecvCallback(u8 aid, void* packet, u32 size);
void NetManager_loginCallback(s32 error, s32 profileId, Net::NetManager* self);
void NetManager_matchedSCCallback(s32 error, s32 cancel, s32 isSelf, s32 isServer, s32 index,
                 Net::NetManager* self);
bool NetManager_connectionAttemptCallback(const u8* newClientUserData, Net::NetManager* self);
void NetManager_connectionClosedCallback(s32 error, s32 isLocal, s32 isServer, u8 aid, s32 index,
                 Net::NetManager* self);
void fn_1_148524(s32 error, s32 isChanged, void* param);
void NetManager_friendStatusChangeCallback();
void NetManager_setDWCRecvBuffers(Net::NetManager* self);
void NetManager_processPlayerDisconnect(Net::NetManager* self, u8 aid);
void NetManager_updateSubsAndVR(Net::NetManager* self);
void NetManager_startMatching(Net::NetManager* self);
void NetManager_connectToAnybodyAsync(Net::NetManager* self);
void NetManager_setupGameServer(Net::NetManager* self);
void fn_1_149268(Net::NetManager* self);
void NetManager_connectToGameServerFromGroupId(Net::NetManager* self);
void fn_1_149510(Net::NetManager* self, u8 aid);
void NetManager_calcRACEPacketCRC32(Net::NetManager* self, u8 aid);

u32 RatingRangeMaker_getRatingGroup(const void* range, u32 rating, u32 mode);
void RKNet_GPReverseBuddiesListCallback(void* conn, void* arg, void* param);
void RKNet_setGPError(s32 result);
void FriendMgr_createInstance();
void FriendMgr_destroyInstance();
void FriendMgr_update(FriendManagerLayout* fm);
void FriendMgr_createAccUserData(FriendManagerLayout* fm);
s32 FriendMgr_checkAccUserData(FriendManagerLayout* fm);
s32 FriendMgr_isBuddyFriend(FriendManagerLayout* fm, u32 idx);
void fn_1_165D28(void* nwc24Mgr);
void fn_1_165D7C(void* nwc24Mgr);
s32 fn_1_1664B8(void* nwc24Mgr, void* rangeMaker);

s32 DWC_getGsProfileId(const void* userData, const void* friendData);
void** DWCi_GetMatchCntExt();
s32 thunk_unk_800ed680();
void* getMii__Q22UI8MiiGroupFl(void* group, u32 idx);
u8 DWC_getFriendStatusData(const void* friendData, void* statusData, u32* size);
s32 DWC_setOwnStatusData(const void* statusData, u32 size);
void DWC_SetBuddyFriendCallback(void* callback, void* param);

s32 SOInit(SOLibraryConfig* config);
s32 SOStartup();
void SOCleanup();
void SOFinish();
s32 NETGetStartupErrorCode();
void VIWaitForRetrace();

s32 gpGetReversBuddiesList(void* conn, u32* targets, u32 numTargets,
                           s32 blocking, void* callback, void* param);
void DWC_SetReportLevel(u32 level);
void DWC_InitFriendsMatch(void* matchCtrl, void* userData, u32 productId,
                          const char* gameName, const char* secretKey,
                          u32 sendBufSize, u32 recvBufSize, void* friendList,
                          s32 friendListLen);
void DWC_ShutdownFriendsMatch();
void DWC_SetSendSplitMax(u32 max);
void DWC_SetConnectionClosedCallback(void* callback, void* param);
void DWC_SetUserRecvCallback(void* callback);
void DWC_LoginAsync(const void* ingamesn, const char* reserved, void* callback,
                    void* param);
s32 DWC_CheckProfanityProcess();
void DWC_ProcessFriendsMatch();
void DWC_CloseAllConnectionsHard();
void DWC_RegisterMatchingStatus();
s32 DWC_IsValidMatchCancel();
void DWC_CancelMatch();
void DWC_RequestSuspendMatchAsync(s32 suspend);
u32 DWC_GetAidBitmap();
s32 DWC_GetNumConnectionHost();
u32 DWC_GetDirectConnectedAIDBitmap();
u32 DWC_GetGroupId();
u8 DWC_GetMyAid();
u8 DWC_GetServerAid();
s32 DWC_GetSuspendMatch();
s32 DWC_UpdateServersAsync(const char* playerName, void* updateCallback,
                           void* updateParam, void* statusCallback,
                           void* statusParam, void* deleteCallback,
                           void* deleteParam);
s32 DWC_SendUnreliable(u8 aid, const void* buffer, s32 size);
s32 DWC_CheckProfanityAsync(const void* words, s32 wordNum,
                            const char* reserved, s32 timeout, void* result,
                            s32* badWordsNum);
s32 DWC_GetConnectionUserData(u8 aid, void* userData);
void DWC_SetRecvBuffer(u8 aid, void* recvBuffer, s32 size);
s32 DWC_SetupGameServer(u8 maxEntry, void* matchedCallback, void* matchedParam,
                        void* newClientCallback, void* newClientParam,
                        void* evalCallback, void* userData, void* evalParam);
s32 DWC_ConnectToGameServerAsync(s32 friendIdx, void* matchedCallback,
                                 void* matchedParam, void* newClientCallback,
                                 void* newClientParam, void* evalCallback,
                                 void* userData, void* evalParam);
s32 DWC_AddMatchKeyString(u8 keyId, const char* keyString, const char* value);
s32 DWC_AddMatchKeyInt(u8 keyId, const char* keyString, const void* value);
s32 DWC_ConnectToAnybodyAsync(u8 numEntry, const char* addFilter,
                              void* matchedCallback, void* matchedParam,
                              void* evalCallback, void* evalParam,
                              void* newClientCallback, void* newClientParam,
                              void* userDataEvalCallback, void* userData,
                              void* userDataEvalParam);
s32 DWC_ConnectToGameServerFromGroupID(u32 groupId, void* matchedCallback,
                                       void* matchedParam,
                                       void* newClientCallback,
                                       void* newClientParam, void* evalCallback,
                                       void* userData, void* evalParam);
}

namespace Net {

static char sMatchFilter[0x80];
static char sMatchKey[0x80];
static char sRatingFilter[0x80];
NetManager* NetManager::spInstance;

static inline u16 getMinRatingInline(const NetManager* nm, u32 rating,
                                     u32 mode) {
  u32 tier = RatingRangeMaker_getRatingGroup(nm->_2934, rating, mode);
  const RatingRangeTable* tables =
      reinterpret_cast<const RatingRangeTable*>(nm->_2934);
  s32 minRating =
      static_cast<s32>(rating - tables[mode].m_entries[tier].m_lowerDelta);
  if (minRating < 1) {
    minRating = 1;
  }
  return static_cast<u16>(minRating);
}

static inline u16 getMaxRatingInline(const NetManager* nm, u32 rating,
                                     u32 mode) {
  u32 tier = RatingRangeMaker_getRatingGroup(nm->_2934, rating, mode);
  const RatingRangeTable* tables =
      reinterpret_cast<const RatingRangeTable*>(nm->_2934);
  u32 maxRating = rating + tables[mode].m_entries[tier].m_upperDelta;
  if (maxRating > 9999) {
    maxRating = 9999;
  }
  return static_cast<u16>(maxRating);
}

extern "C" void RKNetController_initStaticInstance(EGG::ExpHeap* heap) {
  if (NetManager::spInstance == nullptr) {
    NetManager::spInstance = new (heap, 4) NetManager(heap);
    DWC_Init(DWC_SVR_RELEASE, lbl_1_data_DD90, 0x524d434a,
             reinterpret_cast<DWCAllocEx>(&NetManager::DWCAlloc),
             reinterpret_cast<DWCFreeEx>(&NetManager::DWCFree));
  }
}

extern "C" void NetManager_destroyInstance() {
  if (NetManager::spInstance != nullptr) {
    DWC_Shutdown();
    delete NetManager::spInstance;
    NetManager::spInstance = nullptr;
  }
}

static inline void resetPacketHolderInline(PacketHolderBase* h) {
  memset(h->packet, 0, h->bufferSize);
  h->packetSize = 0;
}

static inline void resetRACEPacketHolder(RACEPacketHolder* raceHolder) {
  for (u32 i = 0; i < 8; i++) {
    resetPacketHolderInline(raceHolder->getPacketHolder(i));
  }
}

static inline void setRKSystemUnk6c(System::RKSystem* rkSystem, bool value) {
  rkSystem->_6c = value;
}

static inline NetManager::RoomType getRoomTypeInline(const NetManager* self) {
  return self->m_roomType;
}

static inline void clearSplitSendRACEPointersInline(NetManager* self) {
  for (u32 i = 0; i < 2; i++) {
    for (u32 j = 0; j < MAX_PLAYER_COUNT; j++) {
      resetRACEPacketHolder(self->m_sendRACEPackets[i][j]);
      resetRACEPacketHolder(self->m_recvRACEPackets[i][j]);
    }
  }
}

static inline void setupGameServerInline(NetManager* self) {
  NetManager::LocalPlayerCountDWC ud;
  *reinterpret_cast<u32*>(&ud) = 0;
  ud.localPlayerCount =
      self->m_matchMakingInfos[self->m_currMMInfo].m_localPlayerCount;
  DWC_SetupGameServer(MAX_PLAYER_COUNT, reinterpret_cast<void*>(NetManager_matchedSCCallback),
                      self, nullptr, nullptr,
                      reinterpret_cast<void*>(NetManager_connectionAttemptCallback), &ud, self);
}

static inline void connectToGameServerInline(NetManager* self) {
  NetManager::LocalPlayerCountDWC ud;
  *reinterpret_cast<u32*>(&ud) = 0;
  NetManager::MatchMakingInfo& info =
      self->m_matchMakingInfos[self->m_currMMInfo];
  ud.localPlayerCount = info.m_localPlayerCount;
  DWC_ConnectToGameServerAsync(info.m_hostFriendId,
                               reinterpret_cast<void*>(NetManager_matchedSCCallback), self,
                               nullptr, nullptr,
                               reinterpret_cast<void*>(NetManager_connectionAttemptCallback), &ud, self);
}

static inline void startMatchingInline(NetManager* self) {
  self->m_aidLastSentTo = 0xff;
  self->m_matchMakingInfos[self->m_currMMInfo].m_MMStartTime = OSGetTime();
  switch (getRoomTypeInline(self)) {
  case NetManager::ROOM_TYPE_VS_WW:
  case NetManager::ROOM_TYPE_VS_REGIONAL:
  case NetManager::ROOM_TYPE_BT_WW:
  case NetManager::ROOM_TYPE_BT_REGIONAL:
    NetManager_connectToAnybodyAsync(self);
    break;
  case NetManager::ROOM_TYPE_HOST_PRIVATE:
    setupGameServerInline(self);
    break;
  case NetManager::ROOM_TYPE_NONHOST_PRIVATE:
    connectToGameServerInline(self);
    break;
  case NetManager::ROOM_TYPE_JOINING_FRIEND_VS_WW:
  case NetManager::ROOM_TYPE_JOINING_FRIEND_VS_REGIONAL:
  case NetManager::ROOM_TYPE_JOINING_FRIEND_BT_WW:
  case NetManager::ROOM_TYPE_JOINING_FRIEND_BT_REGIONAL:
    NetManager_connectToGameServerFromGroupId(self);
    break;
  default:
    break;
  }
}

static inline PacketHolderBase* getOutgoingHolder(NetManager* self, u8 aid) {
  return self->m_outgoingRACEPacket[aid];
}

static inline void calcRACEPacketCRC32Inline(NetManager* self, u8 aid) {
  u32 crc = NETCalcCRC32(getOutgoingHolder(self, aid)->packet,
                         getOutgoingHolder(self, aid)->getPacketSize());
  static_cast<u32*>(getOutgoingHolder(self, aid)->packet)[1] = crc;
}

static inline u64 getTicksSince(u64 time) { return OSGetTime() - time; }

static inline void setLastAidSentTo(NetManager* self, u8 aid) {
  self->m_aidLastSentTo = aid;
  self->m_timeOfLastSentRACE[aid] = OSGetTime();
}

static inline void resetRangesInline(MatchMakingRange* range) {
  RatingRangeTable defaults = lbl_1_data_DD98;
  for (int mode = 0; mode < 2; mode++) {
    for (int i = 0; i < 5; i++) {
      range->m_ranges[mode].m_entries[i] = defaults.m_entries[i];
    }
  }
}

static inline u8 getAidForPlayerIdInline(const NetManager* self, s32 pid) {
  u8 aid = 0xff;
  if (pid >= 0) {
    if (pid < MAX_PLAYER_COUNT) {
      aid = self->m_playerIdToAidMapping[pid];
    }
  }
  return aid;
}

extern "C" void NetManager_init(NetManager* self, u8 localPlayerCount) {
  setRKSystemUnk6c(System::RKSystem::getStaticInstance(), true);
  self->m_connectionState = NetManager::CONNECTION_STATE_BEGIN_LOGIN;
  OSLockMutex(&self->m_mutex.mutex);
  if (self->m_disconnectInfo.type != DISCONNECT_TYPE_UNRECOVERABLE_ERROR) {
    self->m_disconnectInfo.type = DISCONNECT_TYPE_NONE;
    self->m_disconnectInfo.code = 0;
  }
  OSUnlockMutex(&self->m_mutex.mutex);
  self->m_roomType = NetManager::ROOM_TYPE_NONE;
  self->m_mmSuspension = NetManager::MM_SUSPENSION_NONE;
  self->m_aidLastSentTo = 0xff;
  self->m_friendStatusChanged = false;
  self->m_shutdownScheduled = false;
  self->m_shouldUpdateFriendStatus = false;
  self->m_hasEjectedDisk = false;
  *(reinterpret_cast<u8*>(self) + 0x2758) = 0;
  self->m_badWordsNum = 0;
  self->m_disconnectPenalty = System::LicenseMgr_generate5688Bitfield(getCurrentLicense());
  self->m_vr = 0;
  self->m_br = 0;
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    self->m_lastSendIdx[i] = 0;
    for (u32 j = 0; j < 8; j++) {
      self->m_lastRecvIdx[i][j] = 0;
    }
  }
  self->m_currMMInfo = 0;
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    self->m_timeOfLastSentRACE[i] = 0;
    self->m_timeBetweenSendingPackets[i] = 0;
  }
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    self->m_timeOfLastRecvRACE[i] = 0;
    self->m_timeBetweenRecvPackets[i] = 0;
  }
  self->initMMInfos();
  for (u32 i = 0; i < MAX_FRIEND_COUNT; i++) {
    self->m_friends[i].statusData.roomId = 0;
    self->m_friends[i].statusData.regionId = 0;
    self->m_friends[i].statusData.status = 0;
    self->m_friends[i].statusData.playerCount = 0;
    self->m_friends[i].statusData.currRace = 0;
    self->m_friends[i].dwcFriendStatus = 0;
    self->m_friends[i].addedBack = true;
  }
  clearSplitSendRACEPointersInline(self);
  self->m_disconnectedAids = 0;
  self->m_disconnectedPlayerIds = 0;
  memset(self->m_recvRACEPacketBuffer, 0, sizeof(self->m_recvRACEPacketBuffer));
  if (!fn_1_1664B8(System::ptr_Nwc24Manager, self->_2934)) {
    resetRangesInline(reinterpret_cast<MatchMakingRange*>(self->_2934));
  }
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    self->m_playerIdToAidMapping[i] = 0xff;
  }
  self->m_matchMakingInfos[0].m_localPlayerCount = localPlayerCount;
  self->m_matchMakingInfos[1].m_localPlayerCount = localPlayerCount;
  self->m_taskThread->request(NetManager_mainNetworkLoop, self, nullptr);
}

void NetManager::scheduleShutdown() { m_shutdownScheduled = true; }

void NetManager::startWWVSSearch(u32 localPlayerCount) {
  ConnectionState connState = getConnectionState();

  // were online, start search/mm
  if (connState == CONNECTION_STATE_IDLE) {
    initMMInfos();
    m_roomType = ROOM_TYPE_VS_WW;
    m_matchMakingInfos[0].m_localPlayerCount = localPlayerCount;
    m_matchMakingInfos[1].m_localPlayerCount = localPlayerCount;
    // allows the logic in RACEHEADER1Handler_calc() to run
    RACEHEADER1Handler::getInstance()->setPrepared();
  }
}

void NetManager::startRegionalVSSearch(u32 localPlayerCount) {
  ConnectionState connState = getConnectionState();

  if (connState == CONNECTION_STATE_IDLE) {
    initMMInfos();
    m_roomType = ROOM_TYPE_VS_REGIONAL;
    m_matchMakingInfos[0].m_localPlayerCount = localPlayerCount;
    m_matchMakingInfos[1].m_localPlayerCount = localPlayerCount;
    RACEHEADER1Handler::getInstance()->setPrepared();
  }
}

void NetManager::startWWBattleSearch(u32 localPlayerCount) {
  ConnectionState connState = getConnectionState();

  if (connState == CONNECTION_STATE_IDLE) {
    initMMInfos();
    m_matchMakingInfos[0].m_localPlayerCount = localPlayerCount;
    m_matchMakingInfos[1].m_localPlayerCount = localPlayerCount;
    m_roomType = ROOM_TYPE_BT_WW;
    RACEHEADER1Handler::getInstance()->setPrepared();
  }
}

void NetManager::startRegionalBattleSearch(u32 localPlayerCount) {
  ConnectionState connState = getConnectionState();

  if (connState == CONNECTION_STATE_IDLE) {
    initMMInfos();
    m_matchMakingInfos[0].m_localPlayerCount = localPlayerCount;
    m_matchMakingInfos[1].m_localPlayerCount = localPlayerCount;
    m_roomType = ROOM_TYPE_BT_REGIONAL;
    RACEHEADER1Handler::getInstance()->setPrepared();
  }
}

void NetManager::joinFriendPublicVS(u32 friendIdx, u32 localPlayerCount) {
  ConnectionState connState = getConnectionState();

  if (connState == CONNECTION_STATE_IDLE) {
    FriendJoinableStatus status = getFriendJoinableStatus(friendIdx);
    switch (status) {
    case STATUS_WW_VS:
      m_roomType = ROOM_TYPE_JOINING_FRIEND_VS_WW;
      break;
    case STATUS_JOINABLE_REGIONAL_VS:
      m_roomType = ROOM_TYPE_JOINING_FRIEND_VS_REGIONAL;
      break;
    default:
      OSLockMutex(&m_mutex.mutex);

      if (m_disconnectInfo.type != DISCONNECT_TYPE_UNRECOVERABLE_ERROR) {
        m_disconnectInfo.type = DISCONNECT_TYPE_CANT_JOIN_FRIEND;
        m_disconnectInfo.code = 0;
      }

      OSUnlockMutex(&m_mutex.mutex);
      return;
    }
    initMMInfos();
    m_matchMakingInfos[0].m_hostFriendId = friendIdx;
    m_matchMakingInfos[1].m_hostFriendId = friendIdx;
    m_matchMakingInfos[0].m_localPlayerCount = localPlayerCount;
    m_matchMakingInfos[1].m_localPlayerCount = localPlayerCount;
    RACEHEADER1Handler::getInstance()->setPrepared();
  }
}

void NetManager::joinFriendPublicBT(u32 friendIdx, u32 localPlayerCount) {
  ConnectionState connState = getConnectionState();

  if (connState == CONNECTION_STATE_IDLE) {
    FriendJoinableStatus status = getFriendJoinableStatus(friendIdx);
    switch (status) {
    case STATUS_WW_BT:
      m_roomType = ROOM_TYPE_JOINING_FRIEND_BT_WW;
      break;
    case STATUS_JOINABLE_REGIONAL_BT:
      m_roomType = ROOM_TYPE_JOINING_FRIEND_BT_REGIONAL;
      break;
    default:
      OSLockMutex(&m_mutex.mutex);

      if (m_disconnectInfo.type != DISCONNECT_TYPE_UNRECOVERABLE_ERROR) {
        m_disconnectInfo.type = DISCONNECT_TYPE_CANT_JOIN_FRIEND;
        m_disconnectInfo.code = 0;
      }

      OSUnlockMutex(&m_mutex.mutex);
      return;
    }
    initMMInfos();
    m_matchMakingInfos[0].m_hostFriendId = friendIdx;
    m_matchMakingInfos[1].m_hostFriendId = friendIdx;
    m_matchMakingInfos[0].m_localPlayerCount = localPlayerCount;
    m_matchMakingInfos[1].m_localPlayerCount = localPlayerCount;
    RACEHEADER1Handler::getInstance()->setPrepared();
  }
}

void NetManager::joinFriendRoom(u32 friendIdx, u8 localPlayerCount) {
  ConnectionState connState = getConnectionState();

  if (connState == CONNECTION_STATE_IDLE) {
    initMMInfos();
    m_matchMakingInfos[0].m_hostFriendId = friendIdx;
    m_matchMakingInfos[1].m_hostFriendId = friendIdx;
    m_roomType = ROOM_TYPE_NONHOST_PRIVATE;
    m_matchMakingInfos[0].m_localPlayerCount = localPlayerCount;
    m_matchMakingInfos[1].m_localPlayerCount = localPlayerCount;
    ROOMHandler::getInstance()->init(ROLE_GUEST);
  }
}

void NetManager::createFriendRoom(u8 localPlayerCount) {
  ConnectionState connState = getConnectionState();

  if (connState == CONNECTION_STATE_IDLE) {
    initMMInfos();
    m_roomType = ROOM_TYPE_HOST_PRIVATE;
    m_matchMakingInfos[0].m_localPlayerCount = localPlayerCount;
    m_matchMakingInfos[1].m_localPlayerCount = localPlayerCount;
    ROOMHandler::getInstance()->init(ROLE_HOST);
  }
}

void NetManager::resetRH1andROOM() {
  if (RACEHEADER1Handler::getInstance() != nullptr) {
    RACEHEADER1Handler::getInstance()->reset();
  }
  if (ROOMHandler::getInstance() != nullptr) {
    ROOMHandler::getInstance()->reset();
  }
  m_mmSuspension = MM_SUSPENSION_ERROR;
}

void NetManager::setToMMSuspensionUnk2() {
  if (m_mmSuspension == MM_SUSPENSION_ERROR) {
    return;
  }
  m_mmSuspension = MM_SUSPENSION_UNK2;
}

void NetManager::setToMMSuspensionUnk3() {
  if (m_mmSuspension == MM_SUSPENSION_ERROR) {
    return;
  }
  m_mmSuspension = MM_SUSPENSION_UNK3;
}

void NetManager::setDisconnectInfo(DisconnectType dcType, s32 errorCode) {
  OSLockMutex(&m_mutex.mutex);

  if (dcType == DISCONNECT_TYPE_DISK_EJECTED) {
    m_hasEjectedDisk = true;
  } else if (m_disconnectInfo.type != DISCONNECT_TYPE_UNRECOVERABLE_ERROR) {
    m_disconnectInfo.type = dcType;
    m_disconnectInfo.code = errorCode;
    switch (dcType) {
    case DISCONNECT_TYPE_ERROR_CODE:
    case DISCONNECT_TYPE_BAD_MII_NAME:
    case DISCONNECT_TYPE_UNRECOVERABLE_ERROR:
      m_connectionState = CONNECTION_STATE_ERROR;
      break;
    }
  }
  OSUnlockMutex(&m_mutex.mutex);
}

DisconnectInfo NetManager::getDisconnectInfo() {
  DisconnectInfo dcInfo;

  OSLockMutex(&m_mutex.mutex);

  if (m_disconnectInfo.type != DISCONNECT_TYPE_UNRECOVERABLE_ERROR &&
      m_hasEjectedDisk) {
    dcInfo.type = DISCONNECT_TYPE_DISK_EJECTED;
    dcInfo.code = 0;

  } else {
    dcInfo.type = m_disconnectInfo.type;
    dcInfo.code = m_disconnectInfo.code;
  }
  OSUnlockMutex(&m_mutex.mutex);
  return dcInfo;
}

void NetManager::resetDisconnectInfo() {
  m_hasEjectedDisk = false;
  OSLockMutex(&m_mutex.mutex);
  if (m_disconnectInfo.type != DISCONNECT_TYPE_UNRECOVERABLE_ERROR) {
    m_disconnectInfo.type = DISCONNECT_TYPE_NONE;
    m_disconnectInfo.code = 0;
  }
  OSUnlockMutex(&m_mutex.mutex);
}

s32 NetManager::matchMakingElapsedSeconds() {
  s32 time = m_matchMakingInfos[m_currMMInfo].m_MMStartTime;

  // has to do u64 comparison
  if (m_matchMakingInfos[m_currMMInfo].m_MMStartTime == 0) {
    return 0;
  }

  OSTime currTime = OSGetTime();
  return OSTicksToSeconds((s32)currTime - time);
}

extern "C" void NetManager_updateServersAsyncAlt(NetManager* self) {
  DWC_UpdateServersAsync(nullptr, reinterpret_cast<void*>(fn_1_148524), self,
                         reinterpret_cast<void*>(NetManager_friendStatusChangeCallback), self, nullptr,
                         nullptr);
  self->m_connectionState = NetManager::CONNECTION_STATE_SOMETHING_GP_FRIENDS;
}

extern "C" void NetManager_updateServersAsync(NetManager* self) {
  DWC_UpdateServersAsync(
      nullptr, reinterpret_cast<void*>(NetManager::updateDWCServersAsyncCallback),
      self, reinterpret_cast<void*>(NetManager_friendStatusChangeCallback), self, nullptr, nullptr);
}

} // namespace Net

namespace {
inline s32 FriendManagerLayout::collectPids() {
  s32 count = 0;
  for (u32 i = 0; i < 30; i++) {
    pids[i] = 0;
  }
  for (u32 i = 0; i < 30; i++) {
    if (DWC_getGsProfileId(userData, friends[i]) > 0) {
      pids[count++] = DWC_getGsProfileId(userData, friends[i]);
    }
  }
  return count;
}
} // namespace

namespace Net {

extern "C" void NetManager_updateFriendsStatus(NetManager* self) {
  FriendManagerLayout* fm = lbl_1_bss_4A30;
  s32 count = fm->collectPids();
  s32 res = gpGetReversBuddiesList(*DWCi_GetMatchCntExt(), fm->pids, count, 0,
                                   reinterpret_cast<void*>(RKNet_GPReverseBuddiesListCallback), self);
  if (res == 0) {
    self->m_connectionState = NetManager::CONNECTION_STATE_SYNC_FRIENDS;
  } else {
    RKNet_setGPError(res);
  }
}

extern "C" void NetManager_setFriendsAddedBack(NetManager* self, s32* pids, u32 count) {
  for (u32 i = 0; i < 30; i++) {
    u32 j;
    for (j = 0; j < count; j++) {
      FriendManagerLayout* fm = lbl_1_bss_4A30;
      if (pids[j] == DWC_getGsProfileId(fm->userData, fm->friends[i])) {
        self->m_friends[i].addedBack = true;
        break;
      }
    }
    if (j == count) {
      FriendManagerLayout* fm = lbl_1_bss_4A30;
      if (DWC_getGsProfileId(fm->userData, fm->friends[i]) == 0) {
        self->m_friends[i].addedBack = true;
      } else {
        self->m_friends[i].addedBack = false;
      }
    }
  }
}

void NetManager::resetFriendData(u32 friendIdx) {
  m_friends[friendIdx].statusData.roomId = 0;
  m_friends[friendIdx].statusData.regionId = 0;
  m_friends[friendIdx].statusData.status = 0;
  m_friends[friendIdx].statusData.playerCount = 0;
  m_friends[friendIdx].statusData.currRace = 0;
  m_friends[friendIdx].dwcFriendStatus = 0;
  m_friends[friendIdx].addedBack = true;
}

bool NetManager::isConnectionStateIdleOrInMM() const {
  bool idleOrMM = false;

  switch (getConnectionState()) {
  case CONNECTION_STATE_IDLE:
  case CONNECTION_STATE_IN_MM:
    idleOrMM = true;
    break;
  }

  return idleOrMM;
}

bool NetManager::isTaskThreadIdle() { return !m_taskThread->isTaskExist(); }

bool NetManager::isConnectionStateIdle() const {
  return getConnectionState() == CONNECTION_STATE_IDLE;
}

bool NetManager::hasFoundMatch() const {
  bool inMatch = false;

  bool isMyAidInMatch = (1 << m_matchMakingInfos[m_currMMInfo].m_myAid) &
                        m_matchMakingInfos[m_currMMInfo].m_fullAidBitmap;
  // were in a match if my aid is in the room and we have connected to another
  // console
  if (isMyAidInMatch &&
      m_matchMakingInfos[m_currMMInfo].m_numConnectedConsoles > 1) {
    inMatch = true;
  }
  return inMatch;
}

extern "C" void NetManager_clearSplitSendRACEPointers(NetManager* self) {
  for (u32 i = 0; i < 2; i++) {
    for (u32 j = 0; j < MAX_PLAYER_COUNT; j++) {
      resetRACEPacketHolder(self->m_sendRACEPackets[i][j]);
      resetRACEPacketHolder(self->m_recvRACEPackets[i][j]);
    }
  }
}

void NetManager::setConnectionStateIdle() {
  m_connectionState = CONNECTION_STATE_IDLE;
}

//! PacketHolderBase with its constructor inlined.
struct InlinePacketHolder {
  InlinePacketHolder(u32 size) {
    packet = nullptr;
    bufferSize = size;
    packetSize = 0;
    packet = new u8[size];
    memset(packet, 0, bufferSize);
    packetSize = 0;
  }

  void* packet;
  u32 bufferSize;
  u32 packetSize;
};
static_assert(sizeof(InlinePacketHolder) == sizeof(PacketHolderBase));

//! RACEPacketHolder with its constructor inlined.
struct InlineRACEPacketHolder {
  InlineRACEPacketHolder() {
    for (u32 i = 0; i < 8; i++) {
      m_packetHolders[i] = new InlinePacketHolder(lbl_1_rodata_AA74[i]);
    }
  }

  InlinePacketHolder* m_packetHolders[8];
};
static_assert(sizeof(InlineRACEPacketHolder) == sizeof(RACEPacketHolder));

NetManager::NetManager(EGG::ExpHeap* heap) {
  m_connectionState = CONNECTION_STATE_SHUTDOWN;
  m_disconnectedAids = 0;
  m_disconnectedPlayerIds = 0;
  m_heap = EGG::ExpHeap::create(0x9b000, heap, 0);
  m_taskThread = EGG::TaskThread::create(1, 0x11, 0x4000, nullptr);
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    m_outgoingRACEPacket[i] = reinterpret_cast<PacketHolder<void*>*>(
        new (m_heap, 0x20) InlinePacketHolder(0x2e0));
  }
  for (u32 i = 0; i < 2; i++) {
    for (u32 j = 0; j < MAX_PLAYER_COUNT; j++) {
      m_sendRACEPackets[i][j] = reinterpret_cast<RACEPacketHolder*>(
          new (m_heap, 0x20) InlineRACEPacketHolder());
      m_recvRACEPackets[i][j] = reinterpret_cast<RACEPacketHolder*>(
          new (m_heap, 0x20) InlineRACEPacketHolder());
    }
  }
  for (u8 i = 0; i < MAX_PLAYER_COUNT; i++) {
    m_timeOfLastSentRACE[i] = 0;
    m_timeBetweenSendingPackets[i] = 0;
  }
  for (u8 i = 0; i < MAX_PLAYER_COUNT; i++) {
    m_timeOfLastRecvRACE[i] = 0;
    m_timeBetweenRecvPackets[i] = 0;
  }
  m_aidLastSentTo = 0xff;
  FriendMgr_createInstance();
  USERHandler::createInstance();
}

static inline void destroyOutgoingPacketHolder(PacketHolder<void*>* h) {
  if (h != nullptr) {
    delete[] static_cast<u8*>(h->packet);
    h->packet = nullptr;
    ::operator delete(h);
  }
}

NetManager::~NetManager() {
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    destroyOutgoingPacketHolder(m_outgoingRACEPacket[i]);
  }
  for (u32 i = 0; i < 2; i++) {
    ::operator delete[](m_sendRACEPackets[i]);
    ::operator delete[](m_recvRACEPackets[i]);
  }
  m_taskThread->destroy();
  m_heap->destroy();
  FriendMgr_destroyInstance();
  USERHandler::destroyInstance();
}

extern "C" void NetManager_mainNetworkLoop(void* arg) {
  RKNetController_mainNetworkLoop(static_cast<NetManager*>(arg));
}

extern "C" void RKNetController_mainNetworkLoop(NetManager* self) {
  fn_1_165D28(System::ptr_Nwc24Manager);
  NetManager_connect(self);
  while (!self->m_shutdownScheduled) {
    if (EGG::AsyncDvdStatus::sInstance->_51) {
      OSLockMutex(&self->m_mutex.mutex);
      self->m_hasEjectedDisk = true;
      OSUnlockMutex(&self->m_mutex.mutex);
      break;
    }
    switch (self->getConnectionState()) {
    case NetManager::CONNECTION_STATE_CHECK_PROFANITY:
      if (DWC_CheckProfanityProcess() == 2) {
        if (static_cast<s8>(*(reinterpret_cast<u8*>(self) + 0x2758)) == 0) {
          DWC_UpdateServersAsync(nullptr, reinterpret_cast<void*>(fn_1_148524),
                                 self, reinterpret_cast<void*>(NetManager_friendStatusChangeCallback),
                                 self, nullptr, nullptr);
          self->m_connectionState =
              NetManager::CONNECTION_STATE_SOMETHING_GP_FRIENDS;
        } else {
          OSLockMutex(&self->m_mutex.mutex);
          if (self->m_disconnectInfo.type !=
              DISCONNECT_TYPE_UNRECOVERABLE_ERROR) {
            self->m_disconnectInfo.type = DISCONNECT_TYPE_BAD_MII_NAME;
            self->m_disconnectInfo.code = 0;
            self->m_connectionState = NetManager::CONNECTION_STATE_ERROR;
          }
          OSUnlockMutex(&self->m_mutex.mutex);
        }
      }
      self->handleError();
      break;
    case NetManager::CONNECTION_STATE_BEGIN_LOGIN:
    case NetManager::CONNECTION_STATE_SOMETHING_GP_FRIENDS:
    case NetManager::CONNECTION_STATE_SYNC_FRIENDS:
    case NetManager::CONNECTION_STATE_IDLE:
    case NetManager::CONNECTION_STATE_IN_MM:
      DWC_ProcessFriendsMatch();
      self->handleError();
      FriendMgr_update(lbl_1_bss_4A30);
      RKNetController_updateStatusData(self);
      if (self->getConnectionState() == NetManager::CONNECTION_STATE_IDLE) {
        if (self->m_roomType != NetManager::ROOM_TYPE_NONE) {
          startMatchingInline(self);
          self->m_connectionState = NetManager::CONNECTION_STATE_IN_MM;
        }
      } else if (self->getConnectionState() ==
                 NetManager::CONNECTION_STATE_IN_MM) {
        switch (self->m_mmSuspension) {
        case NetManager::MM_SUSPENSION_ERROR: {
          DisconnectInfo dcInfo = self->getDisconnectInfo();
          if (dcInfo.type == DISCONNECT_TYPE_CANT_JOIN_FRIEND) {
            OSLockMutex(&self->m_mutex.mutex);
            if (self->m_disconnectInfo.type !=
                DISCONNECT_TYPE_UNRECOVERABLE_ERROR) {
              self->m_disconnectInfo.type = DISCONNECT_TYPE_NONE;
              self->m_disconnectInfo.code = 0;
            }
            OSUnlockMutex(&self->m_mutex.mutex);
            DWC_ClearError();
          }
          if (DWC_GetNumConnectionHost() > 0) {
            DWC_CloseAllConnectionsHard();
            DWC_RegisterMatchingStatus();
          }
          if (DWC_IsValidMatchCancel()) {
            DWC_CancelMatch();
            DWC_RegisterMatchingStatus();
          }
          self->m_myStatusData.status = FRIEND_STATUS_ONLINE;
          self->m_myStatusData.playerCount = 0;
          self->m_myStatusData.currRace = 0;
          self->m_myStatusData.regionId = -1;
          self->initMMInfos();
          self->m_connectionState = NetManager::CONNECTION_STATE_IDLE;
          self->m_roomType = NetManager::ROOM_TYPE_NONE;
          self->m_mmSuspension = NetManager::MM_SUSPENSION_NONE;
          break;
        }
        case NetManager::MM_SUSPENSION_UNK2:
          if (!DWC_GetSuspendMatch()) {
            DWC_RequestSuspendMatchAsync(1);
          } else {
            self->m_mmSuspension = NetManager::MM_SUSPENSION_NONE;
          }
          break;
        case NetManager::MM_SUSPENSION_UNK3:
          if (DWC_GetSuspendMatch()) {
            DWC_RequestSuspendMatchAsync(0);
          } else {
            self->m_mmSuspension = NetManager::MM_SUSPENSION_NONE;
          }
          break;
        }
        NetManager_updateSubsAndVR(self);
        NetManager_combineSplitSendPackets(self);
        RKNetController_trySendNextRACEPacket(self);
        USERHandler::getInstance()->update();
      }
      break;
    }
    VIWaitForRetrace();
  }
  if (USERHandler::getInstance()->isPrepared()) {
    USERHandler::getInstance()->reset();
  }
  DWC_ShutdownFriendsMatch();
  DWC_Shutdown();
  DWC_Init(DWC_SVR_RELEASE, lbl_1_data_DD90, 0x524d434a,
           reinterpret_cast<DWCAllocEx>(&NetManager::DWCAlloc),
           reinterpret_cast<DWCFreeEx>(&NetManager::DWCFree));
  SOCleanup();
  SOFinish();
  fn_1_165D7C(System::ptr_Nwc24Manager);
  self->initMMInfos();
  OSLockMutex(&self->m_mutex.mutex);
  if (self->m_disconnectInfo.type != DISCONNECT_TYPE_UNRECOVERABLE_ERROR) {
    self->m_disconnectInfo.type = DISCONNECT_TYPE_NONE;
    self->m_disconnectInfo.code = 0;
  }
  OSUnlockMutex(&self->m_mutex.mutex);
  self->m_connectionState = NetManager::CONNECTION_STATE_SHUTDOWN;
  System::RKSystem::getStaticInstance()->_6c = false;
}

extern "C" void NetManager_sendPacketsAndUpdateUSER(NetManager* self) {
  NetManager_combineSplitSendPackets(self);
  RKNetController_trySendNextRACEPacket(self);
  USERHandler::getInstance()->update();
}

static inline void copyPacketInline(PacketHolderBase* h, const void* src,
                                    u32 len) {
  memcpy(h->packet, src, len);
  h->packetSize = len;
}

static inline void appendPacketInline(PacketHolderBase* h, const void* src,
                                      u32 len) {
  memcpy(static_cast<u8*>(h->packet) + h->packetSize, src, len);
  h->packetSize += len;
}

//! The RACE packets the game is filling for this aid.
static inline RACEPacketHolder* getCurrentSendHolder(NetManager* self, u8 aid) {
  return self->m_sendRACEPackets[self->m_lastSendIdx[aid]][aid];
}

//! The RACE packets filled before the last swap.
static inline RACEPacketHolder* getPreviousSendHolder(NetManager* self, u8 aid) {
  return self->m_sendRACEPackets[self->m_lastSendIdx[aid] ^ 1][aid];
}

static inline u32 getSplitSendPacketsTotalSizeInline(NetManager* self, u8 aid) {
  u32 totalSize = 0;
  for (u32 i = 0; i < 8; i++) {
    totalSize +=
        getCurrentSendHolder(self, aid)->getPacketHolder(i)->getPacketSize();
  }
  return totalSize;
}

static inline u64 getMillisecondsSince(u64 time) {
  if (time == 0) {
    return static_cast<u64>(-1);
  }
  return OSTicksToMilliseconds(OSGetTime() - static_cast<OSTime>(time));
}

static inline u64 getMillisecondsSinceLastSend(NetManager* self, u8 aid) {
  if (self->m_timeOfLastSentRACE[aid] == 0) {
    return static_cast<u64>(-1);
  }
  return OSTicksToMilliseconds(static_cast<OSTime>(
      getTicksSince(self->m_timeOfLastSentRACE[aid])));
}

static inline void writeRACEHeader(NetManager* self, u8 aid) {
  RaceHeaderRaw header;
  memset(&header, 0, sizeof(header));
  for (u32 i = 0; i < 8; i++) {
    if (i == 0) {
      header.sizes[i] = sizeof(RaceHeaderRaw);
    } else {
      header.sizes[i] =
          getPreviousSendHolder(self, aid)->getPacketHolder(i)->getPacketSize();
    }
  }
  copyPacketInline(getPreviousSendHolder(self, aid)->getPacketHolder(0),
                   &header, sizeof(header));
}

extern "C" void NetManager_combineSplitSendPackets(NetManager* self) {
  if (!self->hasFoundMatch()) {
    return;
  }
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    const NetManager::MatchMakingInfo& info = self->getMatchMakingInfo();
    if (((1 << static_cast<u8>(aid)) & info.m_fullAidBitmap) == 0 ||
        aid == info.m_myAid) {
      continue;
    }
    if (getSplitSendPacketsTotalSizeInline(self, aid) == 0 &&
        getMillisecondsSince(self->m_timeOfLastSentRACE[static_cast<u8>(aid)]) <=
            1000) {
      continue;
    }
    self->m_lastSendIdx[static_cast<u8>(aid)] ^= 1;
    resetPacketHolderInline(getOutgoingHolder(self, aid));
    writeRACEHeader(self, aid);

    for (u32 i = 0; i < 8; i++) {
      const RACEPacketHolder* holder = getPreviousSendHolder(self, aid);
      if (holder->getPacketHolder(i)->getPacketSize() != 0) {
        appendPacketInline(getOutgoingHolder(self, aid),
                           holder->getPacketHolder(i)->packet,
                           holder->getPacketHolder(i)->getPacketSize());
        resetPacketHolderInline(
            getPreviousSendHolder(self, aid)->getPacketHolder(i));
      }
    }
  }
}

static inline s32 sendOutgoingPacket(NetManager* self, u8 aid) {
  return DWC_SendUnreliable(aid, getOutgoingHolder(self, aid)->packet,
                            getOutgoingHolder(self, aid)->getPacketSize());
}

static inline void sendAidBody(NetManager* self, u8 aid, s32& sent) {
  if (getOutgoingHolder(self, aid)->getPacketSize() != 0) {
    calcRACEPacketCRC32Inline(self, aid);
    sent = sendOutgoingPacket(self, aid);
    if (sent != 0) {
      if (self->m_timeOfLastSentRACE[aid] != 0) {
        self->m_timeBetweenSendingPackets[aid] =
            getTicksSince(self->m_timeOfLastSentRACE[aid]);
      }
      setLastAidSentTo(self, aid);
    }
    resetPacketHolderInline(getOutgoingHolder(self, aid));
  }
}

static inline s32 sendAidNextRACEPacketInline(NetManager* self, u8 aid) {
  s32 sent = 0;
  sendAidBody(self, aid, sent);
  return sent;
}

extern "C" void RKNetController_trySendNextRACEPacket(NetManager* self) {
  u32 elapsedMs;
  if (self->m_aidLastSentTo != 0xff) {
    elapsedMs = getMillisecondsSinceLastSend(self, self->m_aidLastSentTo);
  } else {
    elapsedMs = 0xffffffff;
  }
  if (elapsedMs < 17) {
    return;
  }
  u8 aid = self->m_aidLastSentTo + 1;
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    if (aid >= MAX_PLAYER_COUNT) {
      aid = 0;
    }
    const NetManager::MatchMakingInfo& info = self->getMatchMakingInfo();
    if (((1 << aid) & info.m_fullAidBitmap) == 0) {
      aid++;
      continue;
    }
    if (aid == info.m_myAid) {
      aid++;
      continue;
    }
    if (sendAidNextRACEPacketInline(self, aid) == 1) {
      break;
    }
    aid++;
  }
}

static inline u8 passU8(u8 v) { return v; }

extern "C" bool NetManager_sendAidNextRACEPacket(NetManager* self, u8 aid) {
  s32 sent = 0;
  sendAidBody(self, aid, sent);
  return sent == 1;
}

extern "C" u32 NetManager_getSplitSendPacketsTotalSize(NetManager* self, u8 aid) {
  u32 totalSize = 0;
  for (u32 i = 0; i < 8; i++) {
    totalSize +=
        getCurrentSendHolder(self, aid)->getPacketHolder(i)->getPacketSize();
  }
  return totalSize;
}

void NetManager::setConnectionState(ConnectionState connState) {
  m_connectionState = connState;
}

NetManager::ConnectionState NetManager::getConnectionState() const {
  s32 code;
  DWCErrorType type;
  DWC_GetLastErrorEx(&code, &type);

  ConnectionState connState;

  // 4xxxx and 98xxx are sake erorrs, otherwise set connectionState
  if ((code / 10000) == 4 || (code / 1000) == 98) {
    connState = CONNECTION_STATE_SAKE_ERROR;
  } else {
    connState = m_connectionState;
  }

  return connState;
}

void NetManager::handleError() {
  s32 code;
  DWCErrorType type;

  if (DWC_GetLastErrorEx(&code, &type)) {
    // this is functionally equal to code = -code; but this was need to match
    // dwc error codes are negative values, but mkw uses positive error codes.
    // we just need to negate code
    code = code - (code << 1);

    if ((code / 10000) == 4 || (code / 1000) == 98) {
      // return early for sake errors
      return;
    }

    DWC_ClearError();

    u32 errorCode; // this variable was needed for matching purposes

    switch (type) {
    case DWC_ERROR_TYPE_1:
    case DWC_ERROR_TYPE_2:

      errorCode = code; // this is used for matching purposes
      OSLockMutex(&m_mutex.mutex);
      if (m_disconnectInfo.type != DISCONNECT_TYPE_UNRECOVERABLE_ERROR) {
        m_disconnectInfo.type = DISCONNECT_TYPE_CANT_JOIN_FRIEND;
        // code getting set here is somewhat interesting since errors
        // when joining friends dont bring you to the error code screen in game
        m_disconnectInfo.code = errorCode;
      }
      OSUnlockMutex(&m_mutex.mutex);
      break;

    case DWC_ERROR_TYPE_3:
    case DWC_ERROR_TYPE_4:
    case DWC_ERROR_TYPE_5:
    case DWC_ERROR_TYPE_6:
      errorCode = code;
      OSLockMutex(&m_mutex.mutex);
      if (m_disconnectInfo.type != DISCONNECT_TYPE_UNRECOVERABLE_ERROR) {
        m_disconnectInfo.type = DISCONNECT_TYPE_ERROR_CODE;
        m_disconnectInfo.code = errorCode;
        m_connectionState = CONNECTION_STATE_ERROR;
      }
      OSUnlockMutex(&m_mutex.mutex);
      break;

    case DWC_ERROR_TYPE_7:
      OSLockMutex(&m_mutex.mutex);
      if (m_disconnectInfo.type != DISCONNECT_TYPE_UNRECOVERABLE_ERROR) {
        m_disconnectInfo.type = DISCONNECT_TYPE_UNRECOVERABLE_ERROR;
        m_disconnectInfo.code = 0;
        m_connectionState = CONNECTION_STATE_ERROR;
      }
      OSUnlockMutex(&m_mutex.mutex);
      break;
    }
  }
}

void* NetManager::alloc(u32 size, s32 alignment) {
  void* block = nullptr;
  if (size != 0) {
    OSLockMutex(&m_mutex.mutex);
    block = m_heap->alloc(size, alignment);
    OSUnlockMutex(&m_mutex.mutex);
  }
  return block;
}

void NetManager::free(void* block) {
  if (block != nullptr) {
    OSLockMutex(&m_mutex.mutex);
    m_heap->free(block);
    OSUnlockMutex(&m_mutex.mutex);
  }
}

void* NetManager::SOAlloc(u32 unk, u32 size) {
  void* block = nullptr;
  NetManager* netManager = spInstance;
  if (size != 0) {
    OSLockMutex(&netManager->m_mutex.mutex);
    block = netManager->m_heap->alloc(size, 0x20);
    OSUnlockMutex(&netManager->m_mutex.mutex);
  }
  return block;
}

void NetManager::SOFree(u32 unk, void* block) {
  NetManager* netManager = spInstance;
  if (block != nullptr) {
    OSLockMutex(&netManager->m_mutex.mutex);
    netManager->m_heap->free(block);
    OSUnlockMutex(&netManager->m_mutex.mutex);
  }
}

void* NetManager::DWCAlloc(u32 unk, u32 size, s32 alignment) {
  void* block = nullptr;
  NetManager* netManager = spInstance;
  if (size != 0) {
    OSLockMutex(&netManager->m_mutex.mutex);
    block = netManager->m_heap->alloc(size, alignment);
    OSUnlockMutex(&netManager->m_mutex.mutex);
  }
  return block;
}

void NetManager::DWCFree(u32 unk, void* block) {
  NetManager* netManager = spInstance;
  if (block != nullptr) {
    OSLockMutex(&netManager->m_mutex.mutex);
    netManager->m_heap->free(block);
    OSUnlockMutex(&netManager->m_mutex.mutex);
  }
}

extern "C" void NetManager_userRecvCallback(u8 aid, void* packet, u32 size) {
  RKNetController_processRACEPacket(NetManager::spInstance, aid,
                                    static_cast<u8*>(packet), size);
}

extern "C" void NetManager_loginCallback(s32 error, s32 profileId, NetManager* self) {
  if (error != 0) {
    return;
  }
  if (thunk_unk_800ed680() != 1) {
    OSLockMutex(&self->m_mutex.mutex);
    if (self->m_disconnectInfo.type != DISCONNECT_TYPE_UNRECOVERABLE_ERROR) {
      self->m_disconnectInfo.type = DISCONNECT_TYPE_BAD_MII_NAME;
      self->m_disconnectInfo.code = 0;
      self->m_connectionState = NetManager::CONNECTION_STATE_ERROR;
    }
    OSUnlockMutex(&self->m_mutex.mutex);
    return;
  }
  if (self->m_matchMakingInfos[self->m_currMMInfo].m_localPlayerCount > 1) {
    u8* params = reinterpret_cast<u8*>(UI::SectionMgr::sInstance->mSectionParams);
    void* mii = getMii__Q22UI8MiiGroupFl(params + 0x238, 1);
    void* namePtr = reinterpret_cast<u8*>(mii) + 0x68;
    DWC_CheckProfanityAsync(&namePtr, 1, nullptr, 0,
                            reinterpret_cast<u8*>(self) + 0x2758,
                            &self->m_badWordsNum);
    self->m_connectionState = NetManager::CONNECTION_STATE_CHECK_PROFANITY;
  } else {
    DWC_UpdateServersAsync(nullptr, reinterpret_cast<void*>(fn_1_148524), self,
                           reinterpret_cast<void*>(NetManager_friendStatusChangeCallback), self, nullptr,
                           nullptr);
    self->m_connectionState =
        NetManager::CONNECTION_STATE_SOMETHING_GP_FRIENDS;
  }
}

extern "C" void NetManager_matchedSCCallback(s32 error, s32 cancel, s32 isSelf, s32 isServer,
                            s32 index, NetManager* self) {
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    u32 ud = 0;
    DWC_GetConnectionUserData(i, &ud);
  }
}

extern "C" bool NetManager_connectionAttemptCallback(const u8* newClientUserData, NetManager* self) {
  u32 totalPlayers = 0;
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    u8 ud[4];
    *reinterpret_cast<u32*>(ud) = 0;
    if (DWC_GetConnectionUserData(i, ud) != 0) {
      totalPlayers += ud[0];
    }
  }
  bool ok = (static_cast<s32>(newClientUserData[0] + totalPlayers) <=
             MAX_PLAYER_COUNT);
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    u32 ud = 0;
    DWC_GetConnectionUserData(i, &ud);
  }
  return ok;
}

extern "C" void NetManager_connectionClosedCallback(s32 error, s32 isLocal, s32 isServer, u8 aid,
                            s32 index, NetManager* self) {
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    u32 ud = 0;
    DWC_GetConnectionUserData(i, &ud);
  }
  NetManager_processPlayerDisconnect(self, aid);
  USERHandler::getInstance()->processPlayerDisconnect(aid);
  if (RACEHEADER1Handler::getInstance() != nullptr) {
    RACEHEADER1Handler::getInstance()->resetAid(aid);
  }
  if (MiscPacketHandler::spInstance != nullptr) {
    MiscPacketHandler::spInstance->clearAidFromUnkBitfield(aid);
  }
}

#pragma dont_inline on
extern "C" void fn_1_148524(s32 error, s32 isChanged, void* param) {
  if (error == 0) {
    NetManager* self = static_cast<NetManager*>(param);
    if (isChanged != 0) {
      self->m_friendStatusChanged = true;
    }
    NetManager_updateFriendsStatus(self);
  }
}
#pragma dont_inline reset

void NetManager::updateDWCServersAsyncCallback(u32 r3, u32 r4,
                                               NetManager* netManager) {
  if (r3 != 0)
    return;
  if (r4 == 0)
    return;
  netManager->m_friendStatusChanged = true;
}

extern "C" void NetManager_friendStatusChangeCallback() {}

void NetManager::DWCSetBuddyFriendCallback(u32 r3, NetManager* netManager) {
  netManager->m_friendStatusChanged = true;
}

extern "C" void NetManager_setDWCRecvBuffers(NetManager* self) {
  memset(self->m_recvRACEPacketBuffer, 0, sizeof(self->m_recvRACEPacketBuffer));
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    DWC_SetRecvBuffer(i, self->m_recvRACEPacketBuffer[i], 0x2e0);
  }
}

extern "C" void NetManager_processPlayerDisconnect(NetManager* self, u8 aid) {
  self->m_timeOfLastSentRACE[aid] = 0;
  self->m_timeBetweenSendingPackets[aid] = 0;
  self->m_timeOfLastRecvRACE[aid] = 0;
  self->m_timeBetweenRecvPackets[aid] = 0;
  resetPacketHolderInline(self->m_outgoingRACEPacket[aid]);
  for (u32 i = 0; i < 2; i++) {
    resetRACEPacketHolder(self->m_sendRACEPackets[i][aid]);
    resetRACEPacketHolder(self->m_recvRACEPackets[i][aid]);
  }
  for (u32 pid = 0; pid < MAX_PLAYER_COUNT; pid++) {
    if (aid == self->getAidFromPlayerId(pid)) {
      self->m_disconnectedPlayerIds |= (1 << static_cast<u8>(pid));
    }
  }
  self->m_disconnectedAids |= (1 << aid);
}

extern "C" void NetManager_connect(NetManager* self) {
  SOLibraryConfig cfg;
  cfg.alloc = NetManager::SOAlloc;
  cfg.free = NetManager::SOFree;
  SOInit(&cfg);
  if (SOStartup() == 0) {
    DWC_SetReportLevel(0);
    if (!FriendMgr_checkAccUserData(lbl_1_bss_4A30)) {
      FriendMgr_createAccUserData(lbl_1_bss_4A30);
    }
    FriendManagerLayout* fm = lbl_1_bss_4A30;
    DWC_InitFriendsMatch(nullptr, fm->userData, 0x2b33, lbl_1_data_DD90,
                         lbl_1_data_DD94, 0, 0, fm->friends, 30);
    DWC_SetSendSplitMax(0x1b58);
    DWC_SetConnectionClosedCallback(reinterpret_cast<void*>(NetManager_connectionClosedCallback), self);
    DWC_SetBuddyFriendCallback(reinterpret_cast<void*>(NetManager::DWCSetBuddyFriendCallback),
                self);
    NetManager_setDWCRecvBuffers(self);
    DWC_SetUserRecvCallback(reinterpret_cast<void*>(NetManager_userRecvCallback));
    u8* params =
        reinterpret_cast<u8*>(UI::SectionMgr::sInstance->mSectionParams);
    void* mii = getMii__Q22UI8MiiGroupFl(params + 0x238, 0);
    DWC_LoginAsync(reinterpret_cast<u8*>(mii) + 0x68, nullptr,
                   reinterpret_cast<void*>(NetManager_loginCallback), self);
  } else {
    s32 err = NETGetStartupErrorCode();
    err = err - (err << 1);
    OSLockMutex(&self->m_mutex.mutex);
    if (self->m_disconnectInfo.type != DISCONNECT_TYPE_UNRECOVERABLE_ERROR) {
      self->m_disconnectInfo.type = DISCONNECT_TYPE_ERROR_CODE;
      self->m_disconnectInfo.code = err;
      self->m_connectionState = NetManager::CONNECTION_STATE_ERROR;
    }
    OSUnlockMutex(&self->m_mutex.mutex);
  }
}

void NetManager::initMMInfos() {
  for (u32 i = 0; i < ARRAY_SIZE(m_matchMakingInfos); i++) {
    m_matchMakingInfos[i].m_MMStartTime = 0;
    m_matchMakingInfos[i].m_numConnectedConsoles = 0;
    m_matchMakingInfos[i].m_playerCount = 0;
    m_matchMakingInfos[i].m_fullAidBitmap = 0;
    m_matchMakingInfos[i].m_directConnectedAidBitmap = 0;
    m_matchMakingInfos[i].m_roomId = 0;
    m_matchMakingInfos[i].m_hostFriendId = -1;
    m_matchMakingInfos[i].m_myAid = -1;
    m_matchMakingInfos[i].m_hostAid = -1;
    m_matchMakingInfos[i].m_matchingSuspended = false;
    for (u32 j = 0; j < MAX_PLAYER_COUNT; j++) {
      memset(&m_matchMakingInfos[i].m_localPlayerCounts[j], 0, 4);
    }
  }
}

extern "C" void NetManager_updateSubsAndVR(NetManager* self) {
  self->m_currMMInfo ^= 1;
  NetManager::MatchMakingInfo& info =
      self->m_matchMakingInfos[self->m_currMMInfo ^ 1];
  info.m_fullAidBitmap = DWC_GetAidBitmap();
  if (info.m_fullAidBitmap == 0) {
    info.m_numConnectedConsoles = 0;
    info.m_playerCount = 0;
    info.m_directConnectedAidBitmap = 0;
    info.m_roomId = 0;
    info.m_myAid = 0xff;
    info.m_hostAid = 0xff;
    for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
      memset(&info.m_localPlayerCounts[i], 0, 4);
    }
  } else {
    info.m_numConnectedConsoles = DWC_GetNumConnectionHost();
    info.m_directConnectedAidBitmap = DWC_GetDirectConnectedAIDBitmap();
    info.m_roomId = DWC_GetGroupId();
    info.m_myAid = DWC_GetMyAid();
    info.m_hostAid = DWC_GetServerAid();
    u32 totalPlayers = 0;
    for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
      if (static_cast<u8>(i) ==
          self->m_matchMakingInfos[self->m_currMMInfo].m_myAid) {
        totalPlayers += info.m_localPlayerCount;
      } else {
        u32 ud = 0;
        if (DWC_GetConnectionUserData(static_cast<u8>(i), &ud) != 0) {
          memcpy(&info.m_localPlayerCounts[static_cast<u8>(i)], &ud, 4);
        } else {
          memset(&info.m_localPlayerCounts[static_cast<u8>(i)], 0, 4);
        }
        totalPlayers +=
            info.m_localPlayerCounts[static_cast<u8>(i)].localPlayerCount;
      }
    }
    info.m_playerCount = totalPlayers;
  }
  info.m_matchingSuspended = (DWC_GetSuspendMatch() == 1);
  USERHandler* userHandler = USERHandler::getInstance();
  if (userHandler->isPrepared()) {
    self->m_vr =
        reinterpret_cast<const USERHandlerLayout*>(userHandler)->toSend.m_vr;
    self->m_br =
        reinterpret_cast<const USERHandlerLayout*>(USERHandler::getInstance())
            ->toSend.m_br;
  }
}

void NetManager::resetFriends() {
  for (u32 i = 0; i < ARRAY_SIZE(m_friends); i++) {
    resetFriendData(i);
  }
}

extern "C" void NetManager_startMatching(NetManager* self) {
  NetManager::LocalPlayerCountDWC udHost;
  self->m_aidLastSentTo = 0xff;
  self->m_matchMakingInfos[self->m_currMMInfo].m_MMStartTime = OSGetTime();
  switch (getRoomTypeInline(self)) {
  case NetManager::ROOM_TYPE_VS_WW:
  case NetManager::ROOM_TYPE_VS_REGIONAL:
  case NetManager::ROOM_TYPE_BT_WW:
  case NetManager::ROOM_TYPE_BT_REGIONAL:
    NetManager_connectToAnybodyAsync(self);
    break;
  case NetManager::ROOM_TYPE_HOST_PRIVATE:
    *reinterpret_cast<u32*>(&udHost) = 0;
    udHost.localPlayerCount =
        self->m_matchMakingInfos[self->m_currMMInfo].m_localPlayerCount;
    DWC_SetupGameServer(MAX_PLAYER_COUNT, reinterpret_cast<void*>(NetManager_matchedSCCallback),
                        self, nullptr, nullptr,
                        reinterpret_cast<void*>(NetManager_connectionAttemptCallback), &udHost, self);
    break;
  case NetManager::ROOM_TYPE_NONHOST_PRIVATE:
    connectToGameServerInline(self);
    break;
  case NetManager::ROOM_TYPE_JOINING_FRIEND_VS_WW:
  case NetManager::ROOM_TYPE_JOINING_FRIEND_VS_REGIONAL:
  case NetManager::ROOM_TYPE_JOINING_FRIEND_BT_WW:
  case NetManager::ROOM_TYPE_JOINING_FRIEND_BT_REGIONAL:
    NetManager_connectToGameServerFromGroupId(self);
    break;
  default:
    break;
  }
}

static inline void formatVRFilterInline(u16 vr) {
  memset(sRatingFilter, 0, 0x7f);
  u16 minVr = getMinRatingInline(NetManager::getInstance(), vr, 0);
  u16 maxVr = getMaxRatingInline(NetManager::getInstance(), vr, 0);
  snprintf(sRatingFilter, 0x7e, gMatchMakingStrings.vr.format,
           gMatchMakingStrings.vr.lowerKey, minVr,
           gMatchMakingStrings.vr.upperKey, maxVr);
}

static inline void formatBRFilterInline() {
  u16 br = getCurrentLicenseRating()->br;
  memset(sRatingFilter, 0, 0x7f);
  u16 minBr = getMinRatingInline(NetManager::getInstance(), br, 1);
  u16 maxBr = getMaxRatingInline(NetManager::getInstance(), br, 1);
  snprintf(sRatingFilter, 0x7e, gMatchMakingStrings.br.format,
           gMatchMakingStrings.br.lowerKey, minBr,
           gMatchMakingStrings.br.upperKey, maxBr);
}

extern "C" void NetManager_connectToAnybodyAsync(NetManager* self) {
  memset(sMatchFilter, 0, 0x7f);
  memset(sMatchKey, 0, 0x7f);
  switch (self->m_roomType) {
  case NetManager::ROOM_TYPE_VS_WW:
    snprintf(sMatchKey, 0x7e, gMatchMakingStrings.search.vsFormat,
             gMatchMakingStrings.search.vs);
    break;
  case NetManager::ROOM_TYPE_VS_REGIONAL:
    snprintf(sMatchKey, 0x7e, gMatchMakingStrings.search.regionalVsFormat,
             gMatchMakingStrings.search.regionalVs,
             System::SystemManager::sInstance->mMatchingArea);
    break;
  case NetManager::ROOM_TYPE_BT_WW:
    snprintf(sMatchKey, 0x7e, gMatchMakingStrings.search.battleFormat,
             gMatchMakingStrings.search.battle);
    break;
  case NetManager::ROOM_TYPE_BT_REGIONAL:
    snprintf(sMatchKey, 0x7e, gMatchMakingStrings.search.regionalBattleFormat,
             gMatchMakingStrings.search.regionalBattle,
             System::SystemManager::sInstance->mMatchingArea);
    break;
  default:
    break;
  }
  switch (getRoomTypeInline(self)) {
  case NetManager::ROOM_TYPE_VS_WW:
  case NetManager::ROOM_TYPE_VS_REGIONAL:
    formatVRFilterInline(getCurrentLicenseRating()->vr);
    break;
  case NetManager::ROOM_TYPE_BT_WW:
  case NetManager::ROOM_TYPE_BT_REGIONAL:
    formatBRFilterInline();
    break;
  default:
    break;
  }
  self->m_vr = getCurrentLicenseRating()->vr;
  self->m_br = getCurrentLicenseRating()->br;
  snprintf(sMatchFilter, 0x7e, gMatchMakingStrings.filterFormat,
           gMatchMakingStrings.roomKey, sMatchKey, sRatingFilter,
           gMatchMakingStrings.penaltyKey, self->m_disconnectPenalty);
  DWC_AddMatchKeyString(100, gMatchMakingStrings.searchKeys.room, sMatchKey);
  DWC_AddMatchKeyInt(101, gMatchMakingStrings.searchKeys.vr, &self->m_vr);
  DWC_AddMatchKeyInt(102, gMatchMakingStrings.searchKeys.br, &self->m_br);
  DWC_AddMatchKeyInt(103, gMatchMakingStrings.searchKeys.penalty,
                     &self->m_disconnectPenalty);
  NetManager::LocalPlayerCountDWC ud;
  *reinterpret_cast<u32*>(&ud) = 0;
  ud.localPlayerCount =
      self->m_matchMakingInfos[self->m_currMMInfo].m_localPlayerCount;
  DWC_ConnectToAnybodyAsync(
      MAX_PLAYER_COUNT, sMatchFilter, reinterpret_cast<void*>(NetManager_matchedSCCallback),
      self, nullptr, nullptr, nullptr, nullptr,
      reinterpret_cast<void*>(NetManager_connectionAttemptCallback), &ud, self);
}

extern "C" void NetManager_setupGameServer(NetManager* self) { setupGameServerInline(self); }

extern "C" void fn_1_149268(NetManager* self) {
  connectToGameServerInline(self);
}

extern "C" void NetManager_connectToGameServerFromGroupId(NetManager* self) {
  memset(sMatchKey, 0, 0x7f);
  switch (self->getFriendJoinableStatus(
      self->m_matchMakingInfos[self->m_currMMInfo].m_hostFriendId)) {
  case STATUS_WW_VS:
    snprintf(sMatchKey, 0x7e, gMatchMakingStrings.join.vsFormat,
             gMatchMakingStrings.join.vs);
    break;
  case STATUS_JOINABLE_REGIONAL_VS:
    snprintf(sMatchKey, 0x7e, gMatchMakingStrings.join.regionalVsFormat,
             gMatchMakingStrings.join.regionalVs,
             System::SystemManager::sInstance->mMatchingArea);
    break;
  case STATUS_WW_BT:
    snprintf(sMatchKey, 0x7e, gMatchMakingStrings.join.battleFormat,
             gMatchMakingStrings.join.battle);
    break;
  case STATUS_JOINABLE_REGIONAL_BT:
    snprintf(sMatchKey, 0x7e, gMatchMakingStrings.join.regionalBattleFormat,
             gMatchMakingStrings.join.regionalBattle,
             System::SystemManager::sInstance->mMatchingArea);
    break;
  default:
    break;
  }
  self->m_vr = getCurrentLicenseRating()->vr;
  self->m_br = getCurrentLicenseRating()->br;
  DWC_AddMatchKeyString(100, gMatchMakingStrings.joinKeys.room, sMatchKey);
  DWC_AddMatchKeyInt(101, gMatchMakingStrings.joinKeys.vr, &self->m_vr);
  DWC_AddMatchKeyInt(102, gMatchMakingStrings.joinKeys.br, &self->m_br);
  DWC_AddMatchKeyInt(103, gMatchMakingStrings.joinKeys.penalty,
                     &self->m_disconnectPenalty);
  NetManager::LocalPlayerCountDWC ud;
  *reinterpret_cast<u32*>(&ud) = 0;
  NetManager::MatchMakingInfo& info =
      self->m_matchMakingInfos[self->m_currMMInfo];
  ud.localPlayerCount = info.m_localPlayerCount;
  DWC_ConnectToGameServerFromGroupID(
      self->m_friends[info.m_hostFriendId].statusData.roomId,
      reinterpret_cast<void*>(NetManager_matchedSCCallback), self, nullptr, nullptr,
      reinterpret_cast<void*>(NetManager_connectionAttemptCallback), &ud, self);
}

extern "C" void fn_1_149510(NetManager* self, u8 aid) {
  RaceHeaderRaw header;
  memset(&header, 0, sizeof(header));
  for (u32 i = 0; i < 8; i++) {
    if (i == 0) {
      header.sizes[i] = sizeof(RaceHeaderRaw);
    } else {
      PacketHolderBase** holders = reinterpret_cast<PacketHolderBase**>(
          self->m_sendRACEPackets[self->m_lastSendIdx[aid] ^ 1][aid]);
      header.sizes[i] = holders[i]->packetSize;
    }
  }
  PacketHolderBase** holders = reinterpret_cast<PacketHolderBase**>(
      self->m_sendRACEPackets[self->m_lastSendIdx[aid] ^ 1][aid]);
  PacketHolderBase* h = holders[0];
  memcpy(h->packet, &header, sizeof(header));
  h->packetSize = sizeof(header);
}

extern "C" void NetManager_calcRACEPacketCRC32(NetManager* self, u8 aid) {
  PacketHolder<void*>* out = self->m_outgoingRACEPacket[aid];
  u32 crc = NETCalcCRC32(out->packet, out->packetSize);
  static_cast<u32*>(self->m_outgoingRACEPacket[aid]->packet)[1] = crc;
}

static inline void copyPacketToHolderInline(PacketHolderBase* h,
                                            const void* src, u32 sz) {
  memcpy(h->packet, src, sz);
  h->packetSize = sz;
}

static inline u64 lastReceivedTime(NetManager* self, u8 aid) {
  return self->m_timeOfLastRecvRACE[aid];
}

extern "C" void RKNetController_processRACEPacket(NetManager* self, u8 aid,
                                                  u8* cursor,
                                                  u32 size) {
  u32& crc = reinterpret_cast<RaceHeaderRaw*>(cursor)->crc;
  u32 expectedCrc = crc;
  crc = 0;
  if (expectedCrc != NETCalcCRC32(cursor, size)) {
    return;
  }
  u64 lastRecv = lastReceivedTime(self, aid);
  if (lastRecv != 0) {
    self->m_timeBetweenRecvPackets[aid] = OSGetTime() - lastRecv;
  }
  self->m_timeOfLastRecvRACE[aid] = OSGetTime();
  const RaceHeaderRaw* packet = reinterpret_cast<const RaceHeaderRaw*>(cursor);
  for (u32 i = 0; i < 8; i++) {
    if (packet->sizes[i] != 0) {
      PacketHolderBase** holders = reinterpret_cast<PacketHolderBase**>(
          self->m_recvRACEPackets[self->m_lastRecvIdx[aid][i] ^ 1][aid]);
      resetPacketHolderInline(holders[i]);

      u8 sz = passU8(packet->sizes[i]);
      PacketHolderBase** holders2 = reinterpret_cast<PacketHolderBase**>(
          self->m_recvRACEPackets[self->m_lastRecvIdx[aid][i] ^ 1][aid]);
      copyPacketToHolderInline(holders2[i], cursor, sz);

      cursor += packet->sizes[i];
      self->m_lastRecvIdx[aid][i] ^= 1;
    }
  }
}

void NetManager::updateAidMapping() {
  m_disconnectedPlayerIds = 0;
  m_disconnectedAids = 0;

  if (RACEHEADER1Handler::getInstance()) {
    const u8* RH1AidMapping =
        RACEHEADER1Handler::getInstance()->getPlayerIdToAidMapping();
    for (u32 i = 0; i < ARRAY_SIZE(m_playerIdToAidMapping); i++)
      m_playerIdToAidMapping[i] = RH1AidMapping[i];
  } else if (SELECTHandler::getInstance()) {
    const u8* selectAidMapping =
        SELECTHandler::getInstance()->getPlayerIdToAidMapping();
    for (u32 i = 0; i < ARRAY_SIZE(m_playerIdToAidMapping); i++)
      m_playerIdToAidMapping[i] = selectAidMapping[i];
  } else {
    resetPlayerIdToAidMap();
  }
}

void NetManager::resetPlayerIdToAidMap() {
  for (u32 i = 0; i < ARRAY_SIZE(m_playerIdToAidMapping); i++)
    m_playerIdToAidMapping[i] = -1;
}

s32 NetManager::getLocalId(u32 hudId) const {
  u8 myAid = m_matchMakingInfos[m_currMMInfo].m_myAid;
  s32 count = -1;
  for (s32 i = 0; i < ARRAY_SIZE(m_playerIdToAidMapping); i++) {
    if (m_playerIdToAidMapping[i] == myAid) {
      count++;
      if (count == hudId)
        return i;
    }
  }
  return -1;
}

bool NetManager::myAidInRoom() const {
  u32 fullMap = m_matchMakingInfos[m_currMMInfo].m_fullAidBitmap;
  u8 myAid = m_matchMakingInfos[m_currMMInfo].m_myAid;
  return (1 << myAid & fullMap);
}

s32 NetManager::getLocalPlayerId(u32 hudId) const {
  if (MiscPacketHandler::spInstance) {
    System::RaceConfig::Player* players =
        System::RaceConfig::spInstance->mRaceScenario.mPlayers;
    s32 count = 0;
    // this currently just exists to prevent regswaps
    u8 playerId = 0;
    // loop thru player ids, check if player[i] is local
    for (s32 i = 0; i < MAX_PLAYER_COUNT; i++) {

      if (players[playerId].mPlayerType ==
          System::RaceConfig::Player::TYPE_REAL_LOCAL) {

        // there can be at most two local players for online and the guest's
        // player id will be higher than player 1's.
        if (count == hudId) {
          return i;
        }
        count++;
      }
      playerId++;
    }

    return -1;
  }

  if (myAidInRoom()) {
    return getLocalId(hudId);
  }
  return -1;
}

// https://decomp.me/scratch/l8u6Q
FriendJoinableStatus NetManager::getFriendJoinableStatus(u32 friendIdx) const {
  if (!m_friends[friendIdx].addedBack ||
      m_friends[friendIdx].dwcFriendStatus == 0) {
    return STATUS_OFFLINE;
  }

  FriendStatus friendStatus =
      static_cast<FriendStatus>(m_friends[friendIdx].statusData.status);

  // if the friend isn't online but not doing anything
  if (friendStatus != FRIEND_STATUS_IDLE) {
    switch (friendStatus) {

    // maybe the following two cases are an inlined function? its quite
    // repetitive
    case FRIEND_STATUS_PUBLIC_VS:
      if (m_disconnectPenalty != 0) {
        // if im penalized for dc-ing too much show my status as online for
        // others
        return STATUS_ONLINE;
      }

      if (m_friends[friendIdx].statusData.regionId != -1) {
        // i have the same region as my friend, so i can join their regional
        // room
        s32 reg = m_friends[friendIdx].statusData.regionId;
        s32 area = System::SystemManager::sInstance->mMatchingArea;
        if (reg == area) {
          return STATUS_JOINABLE_REGIONAL_VS;
        }
        // otherwise i cant
        return STATUS_UNJOINABLE_REGIONAL_VS;
      }
      return STATUS_WW_VS;

    case FRIEND_STATUS_PUBLIC_BT:
      if (m_disconnectPenalty != 0) {
        return STATUS_ONLINE;
      }

      if (m_friends[friendIdx].statusData.regionId != -1) {
        s32 reg = m_friends[friendIdx].statusData.regionId;
        s32 area = System::SystemManager::sInstance->mMatchingArea;
        if (reg == area) {
          return STATUS_JOINABLE_REGIONAL_BT;
        }
        return STATUS_UNJOINABLE_REGIONAL_BT;
      }
      return STATUS_WW_BT;

    // just return the friendStatus for all other cases
    case FRIEND_STATUS_FROOM_VS_HOST:
    case FRIEND_STATUS_FROOM_BATTLE_HOST:
    case FRIEND_STATUS_FROOM_VS_NON_HOST:
    case FRIEND_STATUS_FROOM_BATTLE_NON_HOST:
    case FRIEND_STATUS_ONLINE:
    case FRIEND_STATUS_OPEN_ROOM:
    case FRIEND_STATUS_PLAYING_WITH_FRIENDS:
      return static_cast<FriendJoinableStatus>(friendStatus);
      break;
    default:
      return static_cast<FriendJoinableStatus>(friendStatus);
    }
  }
  return STATUS_ONLINE;
}

extern "C" void RKNetController_updateStatusData(NetManager* self) {
  if (self->m_myStatusData.status != 0) {
    OSLockMutex(&self->m_mutex.mutex);
    self->m_myStatusData.roomId = DWC_GetGroupId();
    DWC_setOwnStatusData(&self->m_myStatusData, sizeof(StatusData));
    self->m_myStatusData.status = 0;
    self->m_myStatusData.playerCount = 0;
    self->m_myStatusData.currRace = 0;
    self->m_myStatusData.regionId = -1;
    OSUnlockMutex(&self->m_mutex.mutex);
  }
  if (self->isConnectionStateIdleOrInMM() && self->m_shouldUpdateFriendStatus) {
    for (u32 i = 0; i < MAX_FRIEND_COUNT; i++) {
      if (FriendMgr_isBuddyFriend(lbl_1_bss_4A30, i) != 0) {
        union {
          StatusData data;
          u64 align;
        } statusBuf;
        u32 dataSize;
        self->m_friends[i].dwcFriendStatus =
            DWC_getFriendStatusData(lbl_1_bss_4A30->friends2[i], &statusBuf.data,
                        &dataSize);
        if (dataSize == sizeof(StatusData)) {
          self->m_friends[i].statusData = statusBuf.data;
        } else {
          self->m_friends[i].statusData.roomId = 0;
          self->m_friends[i].statusData.status = 0;
        }
      }
    }
    self->m_shouldUpdateFriendStatus = false;
  }
}

} // namespace Net
