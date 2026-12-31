#include "race/IKParams.hpp"

#include "system/RaceConfig.hpp"
#include "system/ResourceManager.hpp"

#include <string.h>

namespace {

enum { PARAM_COUNT = 32, VEHICLE_CHARACTER_COUNT = 42 };

/// DriverIKParam.bin. Every parameter is one byte between its minimum and its maximum.
struct DriverIKParamFile {
  struct Entry {
    u8 isValid;
    u8 values[PARAM_COUNT];
  };

  u8 _00[0xc];
  f32 max[PARAM_COUNT];                       // 0x00c
  f32 min[PARAM_COUNT];                       // 0x08c
  Entry entries[1][VEHICLE_CHARACTER_COUNT]; // 0x10c, one row per vehicle
};

/// The result is rounded to two decimals.
inline f32 getParam(const DriverIKParamFile* file, const DriverIKParamFile::Entry* entry, const u8& value) {
  s32 idx = (u32)&value - (u32)entry - 1;
  f32 max = file->max[idx];
  f32 min = file->min[idx];
  f32 ret;
  if (max == min) {
    ret = max;
  } else {
    f32 t = value / 255.0f;
    ret = min + t * (max - min);
  }
  return (s32)(0.5f + 100.0f * ret) / 100.0f;
}

} // namespace

IKParams::IKParams(u8 playerIdx) {
  f32 unused = 0.0f; // the original file has this constant first
  _00 = 1.05f;
  _04 = 1.05f;
  _08 = 0.5f;
  _0c = 0.35f;
  _10 = 0.8f;
  _14 = 0.5f;
  _18 = 0.25f;
  _1c = 0.25f;
  _20 = 0.4f;
  _24 = 0.3f;
  _28 = 0.3f;
  _2c = 0.4f;
  _30 = 0.2f;
  _34 = 0.2f;
  _38 = 0.2f;
  _3c = 0.2f;
  _40 = 0.2f;
  _44 = 0.02f;
  _48 = 0.5f;
  _4c = 1.2f;
  _50 = 0.8f;
  _54 = 0.9f;
  _64 = 45.0f;
  _68 = 10.0f;
  _6c = 105.0f;
  _70 = 0.5f;
  _74 = 0.85f;
  _78 = 0.25f;
  _7c = 0.13f;
  _80 = 0.6f;
  _84 = 0.8f;
  _88 = 0.3f;
  _8c = 0.4f;
  _90 = 80.0f;
  _94 = 1.0f;
  _98 = 1.0f;
  _9c = 1.0f;
  _a0 = 1.0f;
  _a4 = 1.0f;
  _a8 = 1.0f;
  _ac = 1.0f;
  _b0 = 1.0f;
  if (!load((u32)playerIdx)) {
    const void* file =
        System::ResourceManager::spInstance.nonvol->getKartArchiveFile(playerIdx, "IKParam.ikp", nullptr);
    if (file) {
      memcpy(this, file, sizeof(IKParams));
    }
  }
  // These two are never read from a file.
  _58 = -1.0f;
  _5c = 1.0f;
}

bool IKParams::load(u8 playerIdx) {
  const char* name = "DriverIKParam.bin";
  const DriverIKParamFile* file =
      (const DriverIKParamFile*)System::ResourceManager::spInstance.nonvol->getFile(0, name, nullptr);
  // Same as mRaceScenario.mPlayers[playerIdx], but the offset of the array is added last.
  const System::RaceConfig::Player& player = *(const System::RaceConfig::Player*)(
      (u32)System::RaceConfig::spInstance + playerIdx * sizeof(System::RaceConfig::Player) + 0x28);
  System::VehicleId vehicle = player.mVehicleId;
  System::CharacterId character = player.mCharacterId;
  const DriverIKParamFile::Entry* entry = &file->entries[vehicle][character];
  if (!entry->isValid) {
    return false;
  }
  _30 = getParam(file, entry, entry->values[0]);
  _34 = getParam(file, entry, entry->values[1]);
  _38 = getParam(file, entry, entry->values[2]);
  _24 = getParam(file, entry, entry->values[3]);
  _28 = getParam(file, entry, entry->values[4]);
  _2c = getParam(file, entry, entry->values[5]);
  _18 = getParam(file, entry, entry->values[6]);
  _1c = getParam(file, entry, entry->values[7]);
  _20 = getParam(file, entry, entry->values[8]);
  _3c = getParam(file, entry, entry->values[9]);
  _48 = getParam(file, entry, entry->values[10]);
  _4c = getParam(file, entry, entry->values[11]);
  _64 = getParam(file, entry, entry->values[12]);
  _68 = getParam(file, entry, entry->values[13]);
  _6c = getParam(file, entry, entry->values[14]);
  _90 = getParam(file, entry, entry->values[15]);
  _70 = getParam(file, entry, entry->values[16]);
  _74 = getParam(file, entry, entry->values[17]);
  _78 = getParam(file, entry, entry->values[18]);
  _7c = getParam(file, entry, entry->values[19]);
  _80 = getParam(file, entry, entry->values[20]);
  _84 = getParam(file, entry, entry->values[21]);
  _88 = getParam(file, entry, entry->values[22]);
  _8c = getParam(file, entry, entry->values[23]);
  _94 = getParam(file, entry, entry->values[24]);
  _98 = getParam(file, entry, entry->values[25]);
  _9c = getParam(file, entry, entry->values[26]);
  _a0 = getParam(file, entry, entry->values[27]);
  _a4 = getParam(file, entry, entry->values[28]);
  _a8 = getParam(file, entry, entry->values[29]);
  _ac = getParam(file, entry, entry->values[30]);
  _b0 = getParam(file, entry, entry->values[31]);
  return true;
}
