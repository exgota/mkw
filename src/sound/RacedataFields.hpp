#if !defined(RACEDATA_FIELDS_EMIT_UNPACK) && !defined(RACEDATA_FIELDS_EMIT_PACK)

#include <rk_types.h>

#include <egg/math/eggVector.hpp>

#include "system/PacketField.hpp"
#include "system/RaceModeOnlineVs.hpp"

extern "C" {
s32 fn_1_1CA14(u32 expBits, u32 mantBits, void* buffer, s32 bitPosition, f32 value);
s32 fn_1_1CAA4(f32* value, u32 expBits, u32 mantBits, const void* buffer, s32 bitPosition);
}

#ifdef RACEDATA_FIELDS_DEFER_DEFS

namespace Racedata {

class PosField : public System::PacketField<f32> {
public:
  PosField(const f32& value_) : PacketField<f32>(value_) {}
  ~PosField() override;
  s32 getBitCount() override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 pack(void* buffer, s32 bitPosition) override;
};

class PosVecField {
public:
  PosVecField(const f32& px, const f32& py, const f32& pz) : x(px), y(py), z(pz) {}
  PosVecField(const EGG::Vector3f& v) : x(v.x), y(v.y), z(v.z) {}
  virtual ~PosVecField();
  inline s32 unpack(const void* buffer, s32 bitPosition);
  EGG::Vector3f getValue() __attribute__((never_inline));

  PosField x;
  PosField y;
  PosField z;
};

class DirField : public System::PacketField<f32> {
public:
  DirField(const f32& value_) : PacketField<f32>(value_) {}
  ~DirField() override;
  s32 getBitCount() override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 pack(void* buffer, s32 bitPosition) override;
};

class DirVecField {
public:
  DirVecField(const f32& px, const f32& py, const f32& pz) : x(px), y(py), z(pz) {}
  DirVecField(const EGG::Vector3f& v) : x(v.x), y(v.y), z(v.z) {}
  virtual ~DirVecField();
  inline s32 unpack(const void* buffer, s32 bitPosition);
  EGG::Vector3f getValue() __attribute__((never_inline));

  DirField x;
  DirField y;
  DirField z;
};

class SpeedField : public System::PacketField<f32> {
public:
  SpeedField(const f32& value_) : PacketField<f32>(value_) {}
  ~SpeedField() override;
  s32 getBitCount() override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 pack(void* buffer, s32 bitPosition) override;
};

class AngleField : public System::PacketField<f32> {
public:
  AngleField(const f32& value_) : PacketField<f32>(value_) {}
  ~AngleField() override;
  s32 getBitCount() override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 pack(void* buffer, s32 bitPosition) override;
};

class UnitField : public System::PacketField<f32> {
public:
  UnitField(const f32& value_) : PacketField<f32>(value_) {}
  ~UnitField() override;
  s32 getBitCount() override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 pack(void* buffer, s32 bitPosition) override;
};

class QuatVecField {
public:
  QuatVecField(const f32& px, const f32& py, const f32& pz) : x(px), y(py), z(pz) {}
  QuatVecField(const EGG::Vector3f& v) : x(v.x), y(v.y), z(v.z) {}
  virtual ~QuatVecField();
  inline s32 unpack(const void* buffer, s32 bitPosition);
  EGG::Vector3f getValue() __attribute__((never_inline));

  UnitField x;
  UnitField y;
  UnitField z;
};

class StickField : public System::PacketField<u8> {
public:
  StickField(const u8& value_) : PacketField<u8>(value_) {}
  ~StickField() override;
  s32 getBitCount() override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 pack(void* buffer, s32 bitPosition) override;
};

class Flags16Field : public System::PacketField<u16> {
public:
  Flags16Field(const u16& value_) : PacketField<u16>(value_) {}
  ~Flags16Field() override;
  s32 getBitCount() override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 pack(void* buffer, s32 bitPosition) override;
};

} // namespace Racedata

namespace System {

class FrameField : public PacketField<u32> {
public:
  FrameField(const u32& value_) : PacketField<u32>(value_) {}
  ~FrameField() override;
  s32 getBitCount() override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 pack(void* buffer, s32 bitPosition) override;
};

} // namespace System

namespace Racedata {

class Bits3AField : public System::PacketField<s8> {
public:
  Bits3AField(const s8& value_) : PacketField<s8>(value_) {}
  ~Bits3AField() override;
  s32 getBitCount() override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 pack(void* buffer, s32 bitPosition) override;
};

class Bits2Field : public System::PacketField<s8> {
public:
  Bits2Field(const s8& value_) : PacketField<s8>(value_) {}
  ~Bits2Field() override;
  s32 getBitCount() override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 pack(void* buffer, s32 bitPosition) override;
};

class Bits3BField : public System::PacketField<s8> {
public:
  Bits3BField(const s8& value_) : PacketField<s8>(value_) {}
  ~Bits3BField() override;
  s32 getBitCount() override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 pack(void* buffer, s32 bitPosition) override;
};

class Bits3CField : public System::PacketField<s8> {
public:
  Bits3CField(const s8& value_) : PacketField<s8>(value_) {}
  ~Bits3CField() override;
  s32 getBitCount() override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 pack(void* buffer, s32 bitPosition) override;
};

} // namespace Racedata

namespace System {

class SyncPointField : public PacketField<u8> {
public:
  SyncPointField(const u8& value_) : PacketField<u8>(value_) {}
  ~SyncPointField() override;
  s32 getBitCount() override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 pack(void* buffer, s32 bitPosition) override;
};

} // namespace System

#else // !RACEDATA_FIELDS_DEFER_DEFS

namespace Racedata {

class PosField : public System::PacketField<f32> {
public:
  PosField(const f32& value_) : PacketField<f32>(value_) {}

  s32 getBitCount() override { return 0x1C; }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    s32 r = fn_1_1CAA4(&value, 5, 0x17, buffer, bitPosition);
    value += -1000001.0f;
    return r;
  }
  s32 pack(void* buffer, s32 bitPosition) override {
    f32 v = value - (-1000000.0f);
    return fn_1_1CA14(5, 0x17, buffer, bitPosition, 1.0f + v);
  }
};

class PosVecField {
public:
  PosVecField(const f32& px, const f32& py, const f32& pz) : x(px), y(py), z(pz) {}
  PosVecField(const EGG::Vector3f& v) : x(v.x), y(v.y), z(v.z) {}
  virtual ~PosVecField() {}

  inline s32 pack(void* buffer, s32 bitPosition) {
    bitPosition = x.pack(buffer, bitPosition);
    bitPosition = y.pack(buffer, bitPosition);
    return z.pack(buffer, bitPosition);
  }
  inline s32 unpack(const void* buffer, s32 bitPosition) {
    bitPosition = x.unpack(buffer, bitPosition);
    bitPosition = y.unpack(buffer, bitPosition);
    return z.unpack(buffer, bitPosition);
  }
  EGG::Vector3f getValue() __attribute__((never_inline)) { return EGG::Vector3f(x.value, y.value, z.value); }

  PosField x;
  PosField y;
  PosField z;
};

class DirField : public System::PacketField<f32> {
public:
  DirField(const f32& value_) : PacketField<f32>(value_) {}

  s32 getBitCount() override { return 0x11; }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    s32 r = fn_1_1CAA4(&value, 2, 0xF, buffer, bitPosition);
    value += -2.0f;
    return r;
  }
  s32 pack(void* buffer, s32 bitPosition) override {
    f32 v = value - (-1.0f);
    return fn_1_1CA14(2, 0xF, buffer, bitPosition, 1.0f + v);
  }
};

class DirVecField {
public:
  DirVecField(const f32& px, const f32& py, const f32& pz) : x(px), y(py), z(pz) {}
  DirVecField(const EGG::Vector3f& v) : x(v.x), y(v.y), z(v.z) {}
  virtual ~DirVecField() {}

  inline s32 pack(void* buffer, s32 bitPosition) {
    bitPosition = x.pack(buffer, bitPosition);
    bitPosition = y.pack(buffer, bitPosition);
    return z.pack(buffer, bitPosition);
  }
  inline s32 unpack(const void* buffer, s32 bitPosition) {
    bitPosition = x.unpack(buffer, bitPosition);
    bitPosition = y.unpack(buffer, bitPosition);
    return z.unpack(buffer, bitPosition);
  }
  EGG::Vector3f getValue() __attribute__((never_inline)) { return EGG::Vector3f(x.value, y.value, z.value); }

  DirField x;
  DirField y;
  DirField z;
};

class SpeedField : public System::PacketField<f32> {
public:
  SpeedField(const f32& value_) : PacketField<f32>(value_) {}

  s32 getBitCount() override { return 0x13; }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    s32 r = fn_1_1CAA4(&value, 4, 0xF, buffer, bitPosition);
    value += -1001.0f;
    return r;
  }
  s32 pack(void* buffer, s32 bitPosition) override {
    f32 v = value - (-1000.0f);
    return fn_1_1CA14(4, 0xF, buffer, bitPosition, 1.0f + v);
  }
};

class AngleField : public System::PacketField<f32> {
public:
  AngleField(const f32& value_) : PacketField<f32>(value_) {}

  s32 getBitCount() override { return 0x13; }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    s32 r = fn_1_1CAA4(&value, 4, 0xF, buffer, bitPosition);
    value += -181.0f;
    return r;
  }
  s32 pack(void* buffer, s32 bitPosition) override {
    f32 v = value - (-180.0f);
    return fn_1_1CA14(4, 0xF, buffer, bitPosition, 1.0f + v);
  }
};

class UnitField : public System::PacketField<f32> {
public:
  UnitField(const f32& value_) : PacketField<f32>(value_) {}

  s32 getBitCount() override { return 0x19; }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    s32 r = fn_1_1CAA4(&value, 2, 0x17, buffer, bitPosition);
    value += -2.0f;
    return r;
  }
  s32 pack(void* buffer, s32 bitPosition) override {
    f32 v = value - (-1.0f);
    return fn_1_1CA14(2, 0x17, buffer, bitPosition, 1.0f + v);
  }
};

class QuatVecField {
public:
  QuatVecField(const f32& px, const f32& py, const f32& pz) : x(px), y(py), z(pz) {}
  QuatVecField(const EGG::Vector3f& v) : x(v.x), y(v.y), z(v.z) {}
  virtual ~QuatVecField() {}

  inline s32 pack(void* buffer, s32 bitPosition) {
    bitPosition = x.pack(buffer, bitPosition);
    bitPosition = y.pack(buffer, bitPosition);
    return z.pack(buffer, bitPosition);
  }
  inline s32 unpack(const void* buffer, s32 bitPosition) {
    bitPosition = x.unpack(buffer, bitPosition);
    bitPosition = y.unpack(buffer, bitPosition);
    return z.unpack(buffer, bitPosition);
  }
  EGG::Vector3f getValue() __attribute__((never_inline)) { return EGG::Vector3f(x.value, y.value, z.value); }

  UnitField x;
  UnitField y;
  UnitField z;
};

class StickField : public System::PacketField<u8> {
public:
  StickField(const u8& value_) : PacketField<u8>(value_) {}

  s32 getBitCount() override { return 8; }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    s32 r = fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
    s8 val = *reinterpret_cast<s8*>(&value);
    *reinterpret_cast<s8*>(&value) = static_cast<s8>(static_cast<s64>(val) - 128);
    return r;
  }
  s32 pack(void* buffer, s32 bitPosition) override {
    u8 val = static_cast<u8>(static_cast<s64>(*reinterpret_cast<s8*>(&value)) + 128);
    return fn_1_1C7B8(&val, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition, 1);
  }
};

class Flags16Field : public System::PacketField<u16> {
public:
  Flags16Field(const u16& value_) : PacketField<u16>(value_) {}

  s32 getBitCount() override { return 16; }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 pack(void* buffer, s32 bitPosition) override {
    u16 packedValue = value;
    return fn_1_1C7B8(&packedValue, static_cast<PacketField*>(this)->getBitCount(), buffer,
                      bitPosition, sizeof(packedValue));
  }
};

} // namespace Racedata

namespace System {

class FrameField : public PacketField<u32> {
public:
  FrameField(const u32& value_) : PacketField<u32>(value_) {}

  s32 getBitCount() override { return 32; }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 pack(void* buffer, s32 bitPosition) override {
    u32 packedValue = value;
    return fn_1_1C7B8(&packedValue, static_cast<PacketField*>(this)->getBitCount(), buffer,
                      bitPosition, sizeof(packedValue));
  }
};

} // namespace System

namespace Racedata {

class Bits3AField : public System::PacketField<s8> {
public:
  Bits3AField(const s8& value_) : PacketField<s8>(value_) {}

  s32 getBitCount() override { return 3; }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 pack(void* buffer, s32 bitPosition) override {
    u8 packedValue = static_cast<u8>(value);
    return fn_1_1C7B8(&packedValue, static_cast<PacketField*>(this)->getBitCount(), buffer,
                      bitPosition, sizeof(packedValue));
  }
};

class Bits2Field : public System::PacketField<s8> {
public:
  Bits2Field(const s8& value_) : PacketField<s8>(value_) {}

  s32 getBitCount() override { return 2; }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 pack(void* buffer, s32 bitPosition) override {
    u8 packedValue = static_cast<u8>(value);
    return fn_1_1C7B8(&packedValue, static_cast<PacketField*>(this)->getBitCount(), buffer,
                      bitPosition, sizeof(packedValue));
  }
};

class Bits3BField : public System::PacketField<s8> {
public:
  Bits3BField(const s8& value_) : PacketField<s8>(value_) {}

  s32 getBitCount() override { return 3; }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 pack(void* buffer, s32 bitPosition) override {
    u8 packedValue = static_cast<u8>(value);
    return fn_1_1C7B8(&packedValue, static_cast<PacketField*>(this)->getBitCount(), buffer,
                      bitPosition, sizeof(packedValue));
  }
};

class Bits3CField : public System::PacketField<s8> {
public:
  Bits3CField(const s8& value_) : PacketField<s8>(value_) {}

  s32 getBitCount() override { return 3; }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 pack(void* buffer, s32 bitPosition) override {
    u8 packedValue = static_cast<u8>(value);
    return fn_1_1C7B8(&packedValue, static_cast<PacketField*>(this)->getBitCount(), buffer,
                      bitPosition, sizeof(packedValue));
  }
};

} // namespace Racedata

namespace System {

class SyncPointField : public PacketField<u8> {
public:
  SyncPointField(const u8& value_) : PacketField<u8>(value_) {}

  s32 getBitCount() override { return 8; }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 pack(void* buffer, s32 bitPosition) override {
    u8 packedValue = value;
    return fn_1_1C7B8(&packedValue, static_cast<PacketField*>(this)->getBitCount(), buffer,
                      bitPosition, sizeof(packedValue));
  }
};

} // namespace System

#endif // RACEDATA_FIELDS_DEFER_DEFS

#elif defined(RACEDATA_FIELDS_EMIT_UNPACK)

namespace Racedata {
inline PosField::~PosField() {}
inline PosVecField::~PosVecField() {}
inline DirField::~DirField() {}
inline DirVecField::~DirVecField() {}
inline SpeedField::~SpeedField() {}
inline AngleField::~AngleField() {}
inline QuatVecField::~QuatVecField() {}
inline UnitField::~UnitField() {}
inline StickField::~StickField() {}
inline Flags16Field::~Flags16Field() {}
} // namespace Racedata
namespace System {
inline FrameField::~FrameField() {}
} // namespace System
namespace Racedata {
inline Bits3AField::~Bits3AField() {}
inline Bits2Field::~Bits2Field() {}
inline Bits3BField::~Bits3BField() {}
inline Bits3CField::~Bits3CField() {}
} // namespace Racedata
namespace System {
inline SyncPointField::~SyncPointField() {}
} // namespace System

namespace Racedata {
inline s32 PosVecField::unpack(const void* p, s32 b) {
  b = x.unpack(p, b);
  b = y.unpack(p, b);
  return z.unpack(p, b);
}
inline s32 DirVecField::unpack(const void* p, s32 b) {
  b = x.unpack(p, b);
  b = y.unpack(p, b);
  return z.unpack(p, b);
}
inline s32 QuatVecField::unpack(const void* p, s32 b) {
  b = x.unpack(p, b);
  b = y.unpack(p, b);
  return z.unpack(p, b);
}
inline s32 PosField::unpack(const void* buffer, s32 bitPosition) {
  s32 r = fn_1_1CAA4(&value, 5, 0x17, buffer, bitPosition);
  value += -1000001.0f;
  return r;
}
inline s32 DirField::unpack(const void* buffer, s32 bitPosition) {
  s32 r = fn_1_1CAA4(&value, 2, 0xF, buffer, bitPosition);
  value += -2.0f;
  return r;
}
inline s32 SpeedField::unpack(const void* buffer, s32 bitPosition) {
  s32 r = fn_1_1CAA4(&value, 4, 0xF, buffer, bitPosition);
  value += -1001.0f;
  return r;
}
inline s32 AngleField::unpack(const void* buffer, s32 bitPosition) {
  s32 r = fn_1_1CAA4(&value, 4, 0xF, buffer, bitPosition);
  value += -181.0f;
  return r;
}
inline s32 UnitField::unpack(const void* buffer, s32 bitPosition) {
  s32 r = fn_1_1CAA4(&value, 2, 0x17, buffer, bitPosition);
  value += -2.0f;
  return r;
}
inline s32 StickField::unpack(const void* buffer, s32 bitPosition) {
  s32 r = fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
  s8 val = *reinterpret_cast<s8*>(&value);
  *reinterpret_cast<s8*>(&value) = static_cast<s8>(static_cast<s64>(val) - 128);
  return r;
}
inline s32 StickField::getBitCount() { return 8; }
inline s32 Flags16Field::unpack(const void* buffer, s32 bitPosition) {
  return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
}
inline s32 Flags16Field::getBitCount() { return 16; }
} // namespace Racedata
namespace System {
inline s32 FrameField::unpack(const void* buffer, s32 bitPosition) {
  return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
}
inline s32 FrameField::getBitCount() { return 32; }
} // namespace System
namespace Racedata {
inline s32 Bits3AField::unpack(const void* buffer, s32 bitPosition) {
  return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
}
inline s32 Bits3AField::getBitCount() { return 3; }
inline s32 Bits2Field::unpack(const void* buffer, s32 bitPosition) {
  return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
}
inline s32 Bits2Field::getBitCount() { return 2; }
inline s32 Bits3BField::unpack(const void* buffer, s32 bitPosition) {
  return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
}
inline s32 Bits3BField::getBitCount() { return 3; }
inline s32 Bits3CField::unpack(const void* buffer, s32 bitPosition) {
  return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
}
inline s32 Bits3CField::getBitCount() { return 3; }
} // namespace Racedata
namespace System {
inline s32 SyncPointField::unpack(const void* buffer, s32 bitPosition) {
  return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
}
inline s32 SyncPointField::getBitCount() { return 8; }
} // namespace System
namespace Racedata {
inline EGG::Vector3f PosVecField::getValue() { return EGG::Vector3f(x.value, y.value, z.value); }
inline EGG::Vector3f DirVecField::getValue() { return EGG::Vector3f(x.value, y.value, z.value); }
inline EGG::Vector3f QuatVecField::getValue() { return EGG::Vector3f(x.value, y.value, z.value); }
} // namespace Racedata

#elif defined(RACEDATA_FIELDS_EMIT_PACK)

namespace Racedata {
s32 UnitField::pack(void* buffer, s32 bitPosition) {
  f32 v = value - (-1.0f);
  return fn_1_1CA14(2, 0x17, buffer, bitPosition, 1.0f + v);
}
s32 UnitField::getBitCount() { return 0x19; }
s32 AngleField::pack(void* buffer, s32 bitPosition) {
  f32 v = value - (-180.0f);
  return fn_1_1CA14(4, 0xF, buffer, bitPosition, 1.0f + v);
}
s32 AngleField::getBitCount() { return 0x13; }
s32 SpeedField::pack(void* buffer, s32 bitPosition) {
  f32 v = value - (-1000.0f);
  return fn_1_1CA14(4, 0xF, buffer, bitPosition, 1.0f + v);
}
s32 SpeedField::getBitCount() { return 0x13; }
s32 DirField::pack(void* buffer, s32 bitPosition) {
  f32 v = value - (-1.0f);
  return fn_1_1CA14(2, 0xF, buffer, bitPosition, 1.0f + v);
}
s32 DirField::getBitCount() { return 0x11; }
s32 PosField::pack(void* buffer, s32 bitPosition) {
  f32 v = value - (-1000000.0f);
  return fn_1_1CA14(5, 0x17, buffer, bitPosition, 1.0f + v);
}
s32 PosField::getBitCount() { return 0x1C; }
} // namespace Racedata
namespace System {
s32 SyncPointField::pack(void* buffer, s32 bitPosition) {
  u8 v = value;
  return fn_1_1C7B8(&v, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition,
                    sizeof(v));
}
} // namespace System
namespace Racedata {
s32 Bits3CField::pack(void* buffer, s32 bitPosition) {
  u8 v = value;
  return fn_1_1C7B8(&v, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition,
                    sizeof(v));
}
s32 Bits3BField::pack(void* buffer, s32 bitPosition) {
  u8 v = value;
  return fn_1_1C7B8(&v, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition,
                    sizeof(v));
}
s32 Bits2Field::pack(void* buffer, s32 bitPosition) {
  u8 v = value;
  return fn_1_1C7B8(&v, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition,
                    sizeof(v));
}
s32 Bits3AField::pack(void* buffer, s32 bitPosition) {
  u8 v = value;
  return fn_1_1C7B8(&v, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition,
                    sizeof(v));
}
} // namespace Racedata
namespace System {
s32 FrameField::pack(void* buffer, s32 bitPosition) {
  u32 v = value;
  return fn_1_1C7B8(&v, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition,
                    sizeof(v));
}
} // namespace System
namespace Racedata {
s32 Flags16Field::pack(void* buffer, s32 bitPosition) {
  u16 v = value;
  return fn_1_1C7B8(&v, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition,
                    sizeof(v));
}
s32 StickField::pack(void* buffer, s32 bitPosition) {
  u8 val = static_cast<u8>(static_cast<s64>(*reinterpret_cast<s8*>(&value)) + 128);
  return fn_1_1C7B8(&val, static_cast<PacketField*>(this)->getBitCount(), buffer, bitPosition, 1);
}
} // namespace Racedata

#endif
