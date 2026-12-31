#pragma once

#include <rk_types.h>

extern "C" {
//! Writes the lowest bits of a value.
//! @param size The size of the value in bytes
//! @return The position of the next bit
s32 fn_1_1C7B8(const void* value, s32 bitCount, void* buffer, s32 bitPosition, s32 size);
//! Reads the lowest bits of a value.
//! @param size The size of the value in bytes
//! @return The position of the next bit
s32 fn_1_1C8F0(void* value, s32 bitCount, const void* buffer, s32 bitPosition, s32 size);
}

namespace System {

//! One value of the RACEHEADER2 packet, which is packed without any padding between the bits
template <typename T> class PacketField {
public:
  PacketField() {}
  PacketField(const T& value_) : value(value_) {}
  virtual ~PacketField() {}
  //! Writes the value.
  //! @return The position of the next bit
  virtual s32 pack(void* buffer, s32 bitPosition) = 0;
  //! Reads the value.
  //! @return The position of the next bit
  virtual s32 unpack(const void* buffer, s32 bitPosition) = 0;
  virtual s32 getBitCount() = 0;

  T value;
};

// The fields of the race packets ask for their size through the base class. Calling their own
// getBitCount() would place it right after pack() instead of after unpack().

//! How many players of the sender follow, 2 bits
class PlayerCountField : public PacketField<u8> {
public:
  PlayerCountField() {}
  PlayerCountField(const u8& value_) : PacketField<u8>(value_) {}

  s32 getBitCount() override { return 2; }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 pack(void* buffer, s32 bitPosition) override {
    u8 packedValue = value;
    return fn_1_1C7B8(&packedValue, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition, sizeof(packedValue));
  }
};

} // namespace System
