#include "net/packets/PacketHolder.hpp"
#include "net/packets/RACEPacketHolder.hpp"

#include <string.h>

// RKNet packet holder and RACE packet holder; struct layout informed by Pulsar
// (MIT license, Copyright (c) 2023 MelgMKW, GameSource/MarioKartWii/RKNet/PacketHolder.hpp).

extern "C" const u32 lbl_1_rodata_AA74[9];

namespace Net {

PacketHolderBase::PacketHolderBase(u32 bufferSize) {
  packet = nullptr;
  this->bufferSize = bufferSize;
  packetSize = 0;
  packet = new u8[bufferSize];
  memset(packet, 0, this->bufferSize);
  packetSize = 0;
}

PacketHolderBase::~PacketHolderBase() {
  delete[] static_cast<u8*>(packet);
  packet = nullptr;
}

void PacketHolderBase::reset() {
  memset(packet, 0, bufferSize);
  packetSize = 0;
}

void PacketHolderBase::copy(const void* src, u32 len) {
  memcpy(packet, src, len);
  packetSize = len;
}

void PacketHolderBase::append(const void* src, u32 len) {
  memcpy(static_cast<u8*>(packet) + packetSize, src, len);
  packetSize += len;
}

RACEPacketHolder::RACEPacketHolder() {
  PacketHolderBase** slots =
      reinterpret_cast<PacketHolderBase**>(&m_headerPacket);
  for (u32 i = 0; i < 8; i++) {
    slots[i] = new PacketHolderBase(lbl_1_rodata_AA74[i]);
  }
}

RACEPacketHolder::~RACEPacketHolder() {
  PacketHolderBase** slots =
      reinterpret_cast<PacketHolderBase**>(&m_headerPacket);
  for (u32 i = 0; i < 8; i++) {
    delete slots[i];
  }
}

} // namespace Net
