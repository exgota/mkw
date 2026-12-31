#pragma once

#include <rk_types.h>

#include "item/ItemId.hpp"
#include "net/packets/RACEDATA.hpp"
#include "net/packets/EVENT.hpp"
#include "net/packets/RACEHEADER2.hpp"

// MiscPacketHandler layout and method roles informed by mkw-structures
// (Seeky, miscpackethandler.h) and Pulsar (MIT license, Copyright (c) 2023 MelgMKW).

namespace Net {

class MiscPacketHandler {
public:
  MiscPacketHandler();
  ~MiscPacketHandler();

  void clearSendRACEDATAs();
  void clearAidFromUnkBitfield(u32 aid);

  bool hasAllPlayersRH1() const;
  u16 getLagFrames(u8 aid) const;

  void setItem(s32 itemId, u8 playerIdx);
  bool isItemNew(u8 playerIdx) const;
  s32 getStoredItem(u8 playerIdx) const;
  u32 getUsedEventEntryCount() const;

  // Bytes left for item events in the next packet
  u32 getEventSpace();
  void addItemEvent(Item::ItemObjId objId, s32 action, const void* data, u32 dataLength);
  bool canAddItemEvent();
  EVENTPacket* getSendEventPacket() { return &m_sendEVENTPackets; }

  bool isPlayerLocal(u32 playerId);

  void disconnectRacerPlayers();
  void disconnectSpectatorPlayers();
  void processLagFrames();
  void exportRacerPackets();
  void exportSpectatorRH1AndUser();
  void importRacerPackets();
  void importSpectatorPackets();

  static MiscPacketHandler* getInstance() { return spInstance; }

  static MiscPacketHandler* spInstance;

  bool m_isInitialized;
  bool m_unk1;
  u32 m_receivedRh1Aids;
  u32 m_receivedSelectAids;
  u32 m_finishedRaceAids;
  u16 m_localLagFrames;
  s16 m_startCountdown;
  RACEDATAPacket m_sendRACEDATAPacket0;    // 0x14 - 0x54
  RACEDATAPacket m_sendRACEDATAPacket1;    // 0x54 - 0x94
  EVENTPacket m_sendEVENTPackets;          // 0x94 - 0x18c
  u8 _18c[0x190 - 0x18c];
  u64 m_lastFriendStatusUpdateTime;        // 0x190 - 0x198
  u32 m_lastRecvRaceTimers[12];            // 0x198 - 0x1c8
};
static_assert(sizeof(MiscPacketHandler) == 0x1c8);

} // namespace Net
