#pragma legacy_struct_alignment off

#include <rk_types.h>

#include "kart/KartDynamics.hpp"
#include "kart/KartInput.hpp"
#include "kart/KartJump.hpp"
// Dropped by mwldeppc against Matching KartJump::reset (0x80575AE8); emits 0.0f, 1.0f at .rodata+0x0,+0x4.
namespace Kart {
__declspec(weak) void KartJump::reset() {
  mRot.x = 0.0f;
  mRot.y = 0.0f;
  mRot.z = 0.0f;
  mRot.w = 1.0f;
  mTrickDelay = 0;
}
}
#include "kart/KartMove.hpp"
#include "kart/KartObjectProxy.hpp"
#include "kart/KartState.hpp"
#include "net/MiscPacketHandler.hpp"
#include "sound/RacedataFields.hpp"
#include "system/RaceManager.hpp"

extern "C" {
void MiscPacketHandler_exportRacedata(Net::MiscPacketHandler*, const void*, u32, u32);
}

namespace Kart {

struct RacedataFactoryFlagsView {
  u8 _00[0x10];
  u32 mFlags0;   // 0x10
  u32 mFlags1;   // 0x14
  u32 mObjFlags; // 0x18
};

class RacedataFactory : public KartObjectProxy {
public:
  RacedataFactory(void* flags);
  virtual ~RacedataFactory();

  void* mFlags;       // 0x10
  u8 mPacket[0x40];   // 0x14
  s8 mUnk54;          // 0x54
  s8 mUnk55;          // 0x55
  s8 mUnk56;          // 0x56
  s8 mUnk57;          // 0x57
  s8 mUnk58;          // 0x58
  u8 mUnk59;          // 0x59
  u8 mSyncPoint;      // 0x5a
};

// 0x8058ca28
RacedataFactory::RacedataFactory(void* flags) {
  mFlags = flags;
}

// 0x8058ca74
RacedataFactory::~RacedataFactory() {}

} // namespace Kart

extern "C" {

s32 RacedataFactory_packRacedataRecord(Kart::RacedataFactory* self);

// 0x8058cab4
void fn_1_7C700() {}

// 0x8058cab8
void fn_1_7C704() {}

// 0x8058cabc
void RacedataFactory_sendRacedataRecord(Kart::RacedataFactory* self) {
  if (System::RaceManager::spInstance->isAtLeastStage(System::RACE)) {
    RacedataFactory_packRacedataRecord(self);
    Net::MiscPacketHandler* mgr = Net::MiscPacketHandler::spInstance;
    MiscPacketHandler_exportRacedata(mgr, self->mPacket, 0x40, self->getPlayerIdx());
  }
}

static inline f32 getSoftSpeedLimit(const Kart::KartMove* mv) {
  return *reinterpret_cast<const f32*>(reinterpret_cast<const u8*>(mv) + 0x18);
}

static inline f32 getOutsideDriftAngle(const Kart::KartMove* mv) {
  return *reinterpret_cast<const f32*>(reinterpret_cast<const u8*>(mv) + 0x9C);
}

static inline u8 getStickXRaw(const Kart::KartInput& input) {
  return input.currentInputState.mStickXRaw;
}

static inline u8 getStickYRaw(const Kart::KartInput& input) {
  return input.currentInputState.mStickYRaw;
}

// 0x8058cb30
s32 RacedataFactory_packRacedataRecord(Kart::RacedataFactory* self) {
  Racedata::PosVecField pos(self->getPos());
  Racedata::DirVecField dir(self->kartMove()->dir());
  Racedata::SpeedField speed(self->kartMove()->speed());
  Racedata::SpeedField softSpeedLimit(getSoftSpeedLimit(self->kartMove()));
  Racedata::AngleField angle(getOutsideDriftAngle(self->kartMove()));
  Racedata::QuatVecField quat(
      *reinterpret_cast<const EGG::Vector3f*>(&self->kartDynamics()->mainRot));
  Racedata::UnitField quatW(self->kartDynamics()->mainRot.w);
  Racedata::StickField stickX(getStickXRaw(self->getInput()));
  Racedata::StickField stickY(getStickYRaw(self->getInput()));
  Racedata::Bits3AField unk55(self->mUnk55);
  Racedata::Bits2Field unk54(self->mUnk54);
  Racedata::Bits3AField unk56(self->mUnk56);
  Racedata::Bits3BField unk57(self->mUnk57);
  s8 driftState = static_cast<s8>(self->kartMove()->driftState());
  Racedata::Bits3CField drift(driftState);
  Racedata::Bits3CField unk58(self->mUnk58);
  System::PlayerIdField place(
      static_cast<u8>(System::RaceManager::spInstance->getPlayer(self->getPlayerIdx())->position));
  System::SyncPointField syncPoint(self->mSyncPoint);

  u32 flags = self->kartState()->field(0) & 0x7Fu;
  flags |= 0x80u;
  if (self->kartMove()->hopStickX() == 1) {
    flags = static_cast<u16>(flags | 0x100u);
  } else if (self->kartMove()->hopStickX() == -1) {
    flags = static_cast<u16>(flags | 0x200u);
  }
  {
    Kart::KartState* st = self->kartState();
    u32 f0C = st->field(2);
    if ((f0C & 0x2000u) != 0) flags = static_cast<u16>(flags | 0x400u);
    if ((f0C & 0x4000u) != 0) flags = static_cast<u16>(flags | 0x800u);
    if ((f0C & 0x20000000u) != 0) flags = static_cast<u16>(flags | 0x1000u);
    if ((st->field(0) & 0x10u) != 0) {
      if (self->hasCamera()) {
        u8* cam = reinterpret_cast<u8*>(self->accessor()->mCamera);
        if (cam != 0) {
          u16 cf = *reinterpret_cast<u16*>(cam + 0x334);
          if ((cf & 8u) != 0) flags = static_cast<u16>(flags | 0x2000u);
          if ((cf & 0x10u) != 0) flags = static_cast<u16>(flags | 0x4000u);
        }
      }
    }
    if ((self->kartState()->field(4) & 0x4000u) != 0) {
      flags = static_cast<u16>(flags | 0x8000u);
    }
  }
  Racedata::Flags16Field flagsField(static_cast<u16>(flags));
  Kart::RacedataFactoryFlagsView* ev =
      reinterpret_cast<Kart::RacedataFactoryFlagsView*>(self->mFlags);
  System::FrameField flags0(u32(ev->mFlags0));
  System::FrameField flags1(u32(ev->mFlags1));
  System::FrameField objFlags(u32(ev->mObjFlags));

  s32 bitOff = pos.pack(self->mPacket, 0);
  bitOff = dir.pack(self->mPacket, bitOff);
  bitOff = speed.pack(self->mPacket, bitOff);
  bitOff = softSpeedLimit.pack(self->mPacket, bitOff);
  bitOff = angle.pack(self->mPacket, bitOff);
  bitOff = quat.pack(self->mPacket, bitOff);
  bitOff = quatW.pack(self->mPacket, bitOff);
  bitOff = stickX.pack(self->mPacket, bitOff);
  bitOff = stickY.pack(self->mPacket, bitOff);
  bitOff = flagsField.pack(self->mPacket, bitOff);
  bitOff = flags0.pack(self->mPacket, bitOff);
  bitOff = flags1.pack(self->mPacket, bitOff);
  bitOff = unk55.pack(self->mPacket, bitOff);
  bitOff = unk54.pack(self->mPacket, bitOff);
  bitOff = unk56.pack(self->mPacket, bitOff);
  bitOff = unk57.pack(self->mPacket, bitOff);
  bitOff = drift.pack(self->mPacket, bitOff);
  bitOff = unk58.pack(self->mPacket, bitOff);
  bitOff = place.pack(self->mPacket, bitOff);
  bitOff = syncPoint.pack(self->mPacket, bitOff);
  return objFlags.pack(self->mPacket, bitOff);
}

} // extern "C"
