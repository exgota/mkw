#pragma once

#include <rk_types.h>

#include "system/ResourceManager.hpp"

#include "KartParam.hpp"
#include "KartDispParams.hpp"

namespace Kart {
class RaceStats {
public:
  f32 distanceTraveled;    // 0x00
  f32 distanceInFirst;     // 0x04
  union {
    u8 _08[0x08];
    struct {
      u32 itemsHitCount;       // 0x08
      u32 itemsCollisionCount; // 0x0c
    };
  };
  u32 trickCount;          // 0x10
};
static_assert(sizeof(RaceStats) == 0x14);

class GpStats {
public:
  union {
    u8 _unk[0x14];
    struct {
      bool startBoostSuccessful; // 0x00
      u8 _01[3];                 // 0x01
      u32 mtCount;               // 0x04
      u32 offroadFrames;         // 0x08
      u32 unk_0c;                // 0x0c
      u32 objectCollisionCount;  // 0x10
    };
  };
  u32 oobCount;            // 0x14
  union {
    u8 _18[0x4];
    struct {
      u16 unk_18;          // 0x18
      u8 _1a[2];           // 0x1a
    };
  };
};
static_assert(sizeof(GpStats) == 0x1c);

class KartSettings {
public:
  KartSettings(
      s8 playerIdx,
      System::VehicleId vehicle,
      System::CharacterId character,
      u32 isBike,
      KartParam* kartParam,
      void* arg6,
      KartDriverDispParams* kartDriverDispParams,
      KartPartsDispParams* kartPartsDispParams,
      BikePartsDispParams* bikePartsDispParams,
      DriverDispParams* driverDispParams);

  u32 isBike;
  System::VehicleId vehicle;
  System::CharacterId character;
  u16 susCount;
  u16 wheelCount;
  u8 playerIdx;
  KartParam* kartParam;
  void* _18;
  KartDriverDispParams* kartDriverDispParams;
  KartPartsDispParams* kartPartsDispParams;
  BikePartsDispParams* bikePartsDispParams;
  DriverDispParams* driverDispParams;
  f32 wheelCountRecip;
  f32 wheelCountPlusOneRecip;
  GpStats* gpStats;
  RaceStats* raceStats;
};
static_assert(sizeof(KartSettings) == 0x3c);
}
