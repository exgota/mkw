#include <rk_types.h>

#include "field/MatrixUtil.hpp"
#include "kart/KartObjectProxy.hpp"

namespace Kart {

class RacedataFactoryFlags : public KartObjectProxy {
public:
  RacedataFactoryFlags();
  virtual ~RacedataFactoryFlags();

  u32 mFlags0;   // 0x10
  u32 mFlags1;   // 0x14
  u32 mObjFlags; // 0x18
};

// 0x8058d3cc
RacedataFactoryFlags::RacedataFactoryFlags() {
  mFlags1 = 0;
  mFlags0 = 0;
}

// 0x8058d414
RacedataFactoryFlags::~RacedataFactoryFlags() {}

} // namespace Kart

extern "C" {

// 0x8058d454
void fn_1_7D0A0(Kart::RacedataFactoryFlags* self) {
  self->mFlags1 = 0;
  self->mFlags0 = 0;
}

// 0x8058d464
void fn_1_7D0B0(Kart::RacedataFactoryFlags* self, u32 bit) {
  self->mFlags0 ^= (1u << bit);
}

// 0x8058d47c
void fn_1_7D0C8(Kart::RacedataFactoryFlags* self, u8 playerIdx, u32 slot) {
  u8 bit = static_cast<u8>(slot + (static_cast<u32>(playerIdx) << 1));
  self->mObjFlags ^= (1u << bit);
}

} // extern "C"
