#pragma once

#include <rk_types.h>

// USER packet handler; struct layout and method names informed by Pulsar
// (MIT license, Copyright (c) 2023 MelgMKW, GameSource/MarioKartWii/RKNet/USER.hpp).

namespace Net {

struct USERPacket {
  u8 m_rflPacket[0xa0];
  u64 m_wiiFc;
  u64 m_fc;
  u32 m_location;
  u16 m_longitude;
  u16 m_latitude;
  u16 m_vr;
  u16 m_br;
  u8 m_gameRegion;
  u8 m_matchingArea;
  u16 _be;
};
static_assert(sizeof(USERPacket) == 0xc0);

class USERHandler {
public:
  static void createInstance();
  static void destroyInstance();

  void prepare();
  void reset();
  void update();
  void copySendToPacketHolder(u8 aid);
  void processPlayerDisconnect(u8 aid);
  void updateRflWifiInfo();
  bool isRflReady() const;
  bool isAidRegistered(u8 aid) const;
  bool areAllMiisReady() const;
  bool hasAllRecvPackets() const;
  void setSendVR();
  void setSendBR();

  USERHandler();
  ~USERHandler();

  void importNewPackets();
  void updateRflStatus();
  void createSendPacket();

  bool isPrepared() const { return m_isPrepared; }
  s32 getAidBitflag() const { return m_aidBitflag; }
  void clearRecvAidBitflag() { m_recvAidBitflag = 0; }
  bool hasRecvPacket(u8 aid) const { return (1 << aid) & m_aidBitflag; }
  const USERPacket& getRecvPacket(u32 aid) const { return m_recvPackets[aid]; }
  const void* getRflWifiInfo() const { return m_rflWifiInfo; }
  u16 getRecvVR(u32 aid) const { return m_recvPackets[aid].m_vr; }
  u16 getRecvBR(u32 aid) const { return m_recvPackets[aid].m_br; }
  u16 getRecvLongitude(u32 aid) const { return m_recvPackets[aid].m_longitude; }
  u16 getRecvLatitude(u32 aid) const { return m_recvPackets[aid].m_latitude; }
  u32 getRecvLocation(u32 aid) const { return m_recvPackets[aid].m_location; }

  static USERHandler* getInstance() { return spInstance; }

private:
  bool m_isPrepared;
  USERPacket m_toSendPacket;
  USERPacket m_recvPackets[12];
  u8 m_rflWifiInfo[0x10];
  u8* m_rflWifiInfoBuffer;
  s32 m_rflState;
  s32 m_aidBitflag;
  s32 m_recvAidBitflag;
  s32 m_pendingAidBitflag;
  u32 _9ec;

  static USERHandler* spInstance;
};
static_assert(sizeof(USERHandler) == 0x9f0);

} // namespace Net
