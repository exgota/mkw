#pragma once

#include <rk_types.h>

namespace Net {

class PacketHolderBase {
public:
  PacketHolderBase(u32 bufferSize);
  ~PacketHolderBase();

  void reset();
  void copy(const void* src, u32 len);
  void append(const void* src, u32 len);
  u32 getPacketSize() const { return packetSize; }

  void* packet;
  u32 bufferSize;
  u32 packetSize;
};
static_assert(sizeof(PacketHolderBase) == 0xc);

template <typename T> class PacketHolder : public PacketHolderBase {
public:
  PacketHolder(u32 bufferSize) : PacketHolderBase(bufferSize) {}
  ~PacketHolder() {}

  T* getPacket() const { return static_cast<T*>(packet); }
};

} // namespace Net
