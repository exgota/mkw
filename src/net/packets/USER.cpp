#include "USER.hpp"

#include "host_system/SystemManager.hpp"
#include "net/NetManager.hpp"
#include "system/MiiManager.hpp"
#include "system/SaveDataManager.hpp"
#include "ui/mii/MiiGroup.hpp"
#include "ui/section/SectionMgr.hpp"
#include "ui/section/SectionParams.hpp"

#include <rvl/rfl.h>
#include <string.h>

// USER packet handler; struct layout and method names informed by Pulsar
// (MIT license, Copyright (c) 2023 MelgMKW, GameSource/MarioKartWii/RKNet/USER.hpp).

namespace System {
struct Nwc24ManagerStub {
  u8 _0000[0x7580];
  u64 m_wiiFc;
};
extern Nwc24ManagerStub* ptr_Nwc24Manager;
} // namespace System

extern "C" {
u32 RFL_getWifiInfoBufferSize(u32 a, u32 b);
void RFL_initWiFiInformation(void* info, void* buf, u8 myAid, u32 maxCount, u32 a);
void fn_800CC3F0(void* info, const void* pkt, u16 aid);
void fn_800CC480(void* info);
void fn_800CC490(void* info);
void RFL_initWiFiPacket(void* pkt, u32 a);

void readPacket__Q26System10MiiManagerFPCvUsUl(System::MiiManager* miiMgr, const void* info, u16 aid);
u64 FriendMgr_createFriendCode(void* friendMgr);
void SaveManager_getLocation(void* saveMgr, u32* outLocation);
void SaveDataManager_getLongitude(void* saveMgr, u16* outLon);
void SaveDataManager_getLatitude(void* saveMgr, u16* outLat);
const char* SystemManager_getRegionCode(System::SystemManager* sysMgr);

extern u8* lbl_1_bss_4A30;
}

namespace Net {

USERHandler* USERHandler::spInstance;

void USERHandler::createInstance() {
  if (spInstance == nullptr) {
    spInstance = new USERHandler();
  }
}

void USERHandler::destroyInstance() {
  if (spInstance != nullptr) {
    delete spInstance;
    spInstance = nullptr;
  }
}

void USERHandler::prepare() {
  if (m_isPrepared) {
    return;
  }

  memset(&m_toSendPacket, 0, sizeof(USERPacket));
  u32 i = 0;
  USERPacket* pkt = m_recvPackets;
  do {
    memset(pkt, 0, sizeof(USERPacket));
    i++;
    pkt++;
  } while (i < MAX_PLAYER_COUNT);

  createSendPacket();

  memset(m_rflWifiInfo, 0, sizeof(m_rflWifiInfo));
  u32 bufSize = RFL_getWifiInfoBufferSize(2, MAX_PLAYER_COUNT);
  memset(m_rflWifiInfoBuffer, 0, bufSize);

  NetManager* netMgr = NetManager::getInstance();
  u8 myAid = netMgr->m_matchMakingInfos[netMgr->m_currMMInfo].m_myAid;
  RFL_initWiFiInformation(m_rflWifiInfo, m_rflWifiInfoBuffer, myAid, MAX_PLAYER_COUNT, 2);

  m_rflState = 0;
  m_aidBitflag = 0;
  m_recvAidBitflag = 0;
  m_pendingAidBitflag = 0;
  m_isPrepared = true;
}

static inline void zeroRecvPackets(Net::USERPacket* packets) {
  for (u32 i = 0; i < MAX_PLAYER_COUNT; i++) {
    memset(&packets[i], 0, sizeof(Net::USERPacket));
  }
}

void USERHandler::reset() {
  m_isPrepared = false;
  m_aidBitflag = 0;
  m_recvAidBitflag = 0;
  m_pendingAidBitflag = 0;
  memset(&m_toSendPacket, 0, sizeof(USERPacket));
  zeroRecvPackets(m_recvPackets);
}

void USERHandler::update() {
  if (NetManager::getInstance()->hasFoundMatch()) {
    if (!m_isPrepared) {
      prepare();
    }
  } else if (m_isPrepared) {
    reset();
  }

  if (m_isPrepared) {
    importNewPackets();
    updateRflStatus();
  }
}

void USERHandler::copySendToPacketHolder(u8 aid) {
  if (!m_isPrepared) {
    return;
  }
  NetManager* netMgr = NetManager::getInstance();
  netMgr->m_sendRACEPackets[netMgr->m_lastSendIdx[aid]][aid]
      ->getUserPacket()
      ->copy(&m_toSendPacket, sizeof(USERPacket));
}

void USERHandler::processPlayerDisconnect(u8 aid) {
  if (!m_isPrepared) {
    return;
  }

  u32 mask = ~(1u << aid);
  m_aidBitflag &= mask;
  m_recvAidBitflag &= mask;
  m_pendingAidBitflag &= mask;

  NetManager* netMgr = NetManager::getInstance();
  netMgr->m_sendRACEPackets[netMgr->m_lastSendIdx[aid]][aid]
      ->getUserPacket()
      ->reset();

  NetManager* netMgr2 = NetManager::getInstance();
  netMgr2->m_recvRACEPackets[netMgr2->m_lastRecvIdx[aid][5]][aid]
      ->getUserPacket()
      ->reset();

  memset(&m_recvPackets[aid], 0, sizeof(USERPacket));
}

void USERHandler::updateRflWifiInfo() {
  if (System::SaveDataManager::spInstance->areMiisShown()) {
    fn_800CC480(m_rflWifiInfo);
  } else {
    fn_800CC490(m_rflWifiInfo);
  }
  m_pendingAidBitflag = m_recvAidBitflag;
  m_rflState = 1;
}

bool USERHandler::isRflReady() const { return m_rflState == 0; }

bool USERHandler::isAidRegistered(u8 aid) const {
  return (m_aidBitflag & (1 << aid)) != 0;
}

bool USERHandler::areAllMiisReady() const {
  if (!m_isPrepared) {
    return false;
  }
  NetManager* netMgr = NetManager::getInstance();
  const NetManager::MatchMakingInfo& mm =
      netMgr->m_matchMakingInfos[netMgr->m_currMMInfo];
  s32 otherAids = mm.m_fullAidBitmap & ~(1 << mm.m_myAid);
  if (otherAids != 0) {
    return ((otherAids & m_aidBitflag) == otherAids) && hasAllRecvPackets();
  }
  return false;
}

bool USERHandler::hasAllRecvPackets() const {
  if (!m_isPrepared) {
    return false;
  }
  NetManager* netMgr = NetManager::getInstance();
  const NetManager::MatchMakingInfo& mm =
      netMgr->m_matchMakingInfos[netMgr->m_currMMInfo];
  s32 otherAids = mm.m_fullAidBitmap;
  otherAids &= ~(1 << mm.m_myAid);
  if (otherAids != 0) {
    return (otherAids & m_recvAidBitflag) == otherAids;
  }
  return false;
}

void USERHandler::setSendVR() {
  System::License* license = System::SaveDataManager::spInstance->getCurrentLicense();
  m_toSendPacket.m_vr = *reinterpret_cast<const u16*>(reinterpret_cast<const u8*>(license) + 0x9018);
}

void USERHandler::setSendBR() {
  System::License* license = System::SaveDataManager::spInstance->getCurrentLicense();
  m_toSendPacket.m_br = *reinterpret_cast<const u16*>(reinterpret_cast<const u8*>(license) + 0x9020);
}

USERHandler::USERHandler() {
  m_isPrepared = false;
  m_aidBitflag = 0;
  m_recvAidBitflag = 0;
  m_pendingAidBitflag = 0;
  m_rflWifiInfoBuffer = new u8[RFL_getWifiInfoBufferSize(2, MAX_PLAYER_COUNT)];
}

USERHandler::~USERHandler() { delete[] m_rflWifiInfoBuffer; }

static inline void registerUserMii(void* rflInfo, const USERPacket* pkt,
                                   u16 aid) {
  fn_800CC3F0(rflInfo, pkt, aid);
  readPacket__Q26System10MiiManagerFPCvUsUl(System::MiiManager::spInstance,
                                            rflInfo, aid);
}

void USERHandler::importNewPackets() {
  for (u32 aid = 0; aid < MAX_PLAYER_COUNT; aid++) {
    NetManager* netMgr = NetManager::getInstance();
    const NetManager::MatchMakingInfo& mm =
        netMgr->m_matchMakingInfos[netMgr->m_currMMInfo];
    if (((1u << (u8)aid) & mm.m_fullAidBitmap) && aid != mm.m_myAid) {
      PacketHolder<USERPacket>* holder =
          netMgr->m_recvRACEPackets[netMgr->m_lastRecvIdx[(u8)aid][5]][(u8)aid]
              ->getUserPacket();
      if (holder->packetSize != 0) {
        memcpy(&m_recvPackets[aid], holder->packet, holder->packetSize);
        if ((m_recvAidBitflag & (1u << (u8)aid)) == 0) {
          m_recvAidBitflag |= (1u << (u8)aid);
          registerUserMii(m_rflWifiInfo, &m_recvPackets[aid], (u16)aid);
        }
        holder->reset();
      }
    }
  }
}

void USERHandler::updateRflStatus() {
  if (m_rflState == 1 && RFLGetAsyncStatus() != 6) {
    m_aidBitflag = m_pendingAidBitflag;
    m_pendingAidBitflag = 0;
    m_rflState = 0;
  }
}

void USERHandler::createSendPacket() {
  RFL_initWiFiPacket(&m_toSendPacket, 2);

  for (u32 i = 0; i < 2; i++) {
    if (UI::SectionMgr::sInstance->mSectionParams->mLocalPlayerMiis.getMii(i) != nullptr) {
      System::Mii* mii = UI::SectionMgr::sInstance->mSectionParams->mLocalPlayerMiis.getMii(i);
      System::MiiManager::writePacket(&m_toSendPacket, mii, (u16)i);
    }
  }

  m_toSendPacket.m_wiiFc = System::ptr_Nwc24Manager->m_wiiFc;
  m_toSendPacket.m_fc = FriendMgr_createFriendCode(lbl_1_bss_4A30);

  SaveManager_getLocation(System::SaveDataManager::spInstance,
                          &m_toSendPacket.m_location);
  SaveDataManager_getLongitude(System::SaveDataManager::spInstance, &m_toSendPacket.m_longitude);
  SaveDataManager_getLatitude(System::SaveDataManager::spInstance, &m_toSendPacket.m_latitude);

  setSendVR();
  setSendBR();

  m_toSendPacket.m_gameRegion =
      SystemManager_getRegionCode(System::SystemManager::sInstance)[3];
  m_toSendPacket.m_matchingArea =
      (u8)System::SystemManager::sInstance->mMatchingArea;
}

} // namespace Net
