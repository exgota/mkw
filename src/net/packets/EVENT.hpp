#pragma once

#include <rk_types.h>

// EVENT packet handler; struct layout and method names informed by Pulsar
// (MIT license, Copyright (c) 2023 MelgMKW, GameSource/MarioKartWii/RKNet/EVENT.hpp).

namespace Net {

enum EventEntryState {
  EVENT_STATE_FREE = 0,
  EVENT_STATE_FULL = 1,
  EVENT_STATE_EXPIRED = 2,
};

struct EVENTPacket {
  ~EVENTPacket() {}
  u8 entryTypes[0x18];
  u8 entryData[0xe0];
};
static_assert(sizeof(EVENTPacket) == 0xf8);

struct EVENTEntry {
  u32 m_expireFrame;
  u8 m_data[0x15];
  u8 m_state;
  u8 m_itemObjId;
  u8 m_action;
  u8 m_dataLength;
  u8 _1d[3];
};
static_assert(sizeof(EVENTEntry) == 0x20);

class EVENTHandler {
public:
  static void createStaticInstance();
  static void destroyStaticInstance();

  void reset();
  void nop();
  void update();
  void addEntry(s32 itemObjId, s32 action, const void* data, u32 dataLength);
  bool hasFreeEntries() const;

  EVENTHandler();
  ~EVENTHandler();

  void freeExpiredSendEntries();
  void exportSendEntries();
  void importReceivedEntries();
  void processReceivedEntries();
  void resetEntry(EVENTEntry& entry);
  u8 getEntryType(const EVENTEntry& entry) const;
  void setItemAndActionFromType(u8 type, EVENTEntry& entry);
  void processEntry(u32 playerId, EVENTEntry& entry) const;

  static EVENTHandler* getInstance() { return spInstance; }

  friend class MiscPacketHandler;

private:
  inline void resetImpl();
  inline EVENTEntry* findFreeSendEntry();

  bool m_isPrepared;
  EVENTEntry m_toSendEntries[24];
  EVENTEntry m_recvEntries[12][24];
  u32 m_hasProcessedEntry[12][24];
  u32 m_freeDataInSendBuffer;

  static EVENTHandler* spInstance;
};
static_assert(sizeof(EVENTHandler) == 0x2b88);

} // namespace Net
