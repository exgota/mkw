#pragma once

#include <rk_types.h>

#include <rvl/os/os.h>

namespace Net {

enum RoomRole {
  ROLE_HOST = 0x0,
  ROLE_GUEST = 0x1,
};

// Credits: https://wiki.tockdom.com/wiki/Network_Protocol/ROOM
// Layout & method names informed by Pulsar (MIT, Copyright (c) MelgMKW).
#pragma options align = packed
struct ROOMPacket {
  // Message Type:
  // 1: Starting room
  // 2: Adding another as a friend
  // 3: Someone joined room
  // 4: Chat
  u8 messageType;

  // These are parameters, but its use depends on the message type.
  u16 _1;
  u8 _3;
};
#pragma options align = reset
static_assert(sizeof(ROOMPacket) == 0x4);

class ROOMHandler {
public:
  static void createInstance();
  static void destroyInstance();

  void init(RoomRole role);
  void reset();
  void update();
  void setAllToSendPackets(u32 packet);
  u32 getRecvPacket(u32 aid) const;
  void setToSendPacket(u32 aid, u32 packet);

  ROOMHandler();
  ~ROOMHandler();

  void exportPackets();
  void importNewPackets();
  void resetPackets();
  void clearPacket(u32* packet);
  void clearToSendPacket(u32 aid);
  void clearRecvPacket(u32 aid);
  void setToSendPacket2(u32 aid, u32 packet);
  void setRecvPacket(u32 aid, u32 packet);
  u32* getToSendPacketPtr(u32 aid);
  u32* getRecvPacketPtr(u32 aid);

  static ROOMHandler* getInstance() { return spInstance; }

private:
  bool m_initialized;
  RoomRole m_role;
  u32 m_toSendPackets[12];
  u32 m_recvPackets[12];
  u8 m_lastSentAid;
  u64 m_lastSentTime;
  u64 m_unk78;

  static ROOMHandler* spInstance;
};
static_assert(sizeof(ROOMHandler) == 0x80);

} // namespace Net
