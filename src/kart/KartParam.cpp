// Structure and stat combination semantics informed by Kinoko (MIT, Copyright (c) 2024-2025 Kinoko)
// source/game/kart/KartParamFileManager.cc and source/game/kart/KartParam.cc

#include "KartParam.hpp"

#include "system/RaceConfig.hpp"
#include "system/ResourceManager.hpp"

namespace {

struct KartStatsRaw {
  s32 axleType;               // 0x000
  s32 driftType;              // 0x004
  s32 weightClass;            // 0x008
  f32 _00c;                   // 0x00c
  f32 weight;                 // 0x010
  f32 yawInertia;             // 0x014
  f32 baseSpeed;              // 0x018
  f32 baseHandling;           // 0x01c
  f32 tilt;                   // 0x020
  f32 accAs[4];               // 0x024
  f32 accTs[3];               // 0x034
  f32 driftAccAs[2];          // 0x040
  f32 driftAccTs[1];          // 0x048
  f32 manualHandling;         // 0x04c
  f32 autoHandling;           // 0x050
  f32 handlingResponsiveness; // 0x054
  f32 manualDrifting;         // 0x058
  f32 autoDrifting;           // 0x05c
  f32 driftingResponsiveness; // 0x060
  f32 driftAngle;             // 0x064
  f32 driftAngleDecr;         // 0x068
  u32 mtDuration;             // 0x06c
  f32 speedFactors[32];       // 0x070
  f32 handlingFactors[32];    // 0x0f0
  u32 rotatingItemParams[4];  // 0x170
  f32 maxVerticalAcc;         // 0x180
  f32 megaScale;              // 0x184
  f32 wheelbase;              // 0x188
};
static_assert(sizeof(KartStatsRaw) == 0x18c);

struct KartDriverDispEntry {
  u8 data[0x38];
};

struct KartDriverDispTable {
  KartDriverDispEntry entries[48]; // 0x38 * 48 = 0xa80
};

struct KartPartsDispEntry {
  u8 data[0x150];
};

struct BikePartsDispEntry {
  u8 data[0xb0];
};

struct MiiDispEntry {
  u8 data[0x0c];
};

struct DriverDispEntry {
  u8 data[0x10];
};

struct CameraParamEntry {
  u8 data[0x20];
};

struct CameraParamWeightGroup {
  CameraParamEntry entries[2]; // 0x40
};

} // namespace

static void* sKartParamFile;                 // 0x00 (lbl_1_bss_4230)
static void* sDriverParamFile;               // 0x04 (lbl_1_bss_4234)
static KartStatsRaw* sKartStats;             // 0x08 (lbl_1_bss_4238)
static KartStatsRaw* sDriverStats;           // 0x0c (lbl_1_bss_423C)
static void* sKartDriverDispFile;            // 0x10 (lbl_1_bss_4240)
static KartDriverDispTable* sKartDriverDisp; // 0x14 (lbl_1_bss_4244)
static void* sKartPartsDispFile;             // 0x18 (lbl_1_bss_4248)
static KartPartsDispEntry* sKartPartsDisp;   // 0x1c (lbl_1_bss_424C)
static void* sBikePartsDispFile;             // 0x20 (lbl_1_bss_4250)
static BikePartsDispEntry* sBikePartsDisp;   // 0x24 (lbl_1_bss_4254)
static void* sMiiDispFile;                   // 0x28 (lbl_1_bss_4258)
static MiiDispEntry* sMiiDisp;               // 0x2c (lbl_1_bss_425C)
static CameraParamWeightGroup* sKartCamera;  // 0x30 (lbl_1_bss_4260)
static void* sDriverDispFile;                // 0x34 (lbl_1_bss_4264)
static DriverDispEntry* sDriverDisp;         // 0x38 (lbl_1_bss_4268)

extern "C" {

const char* GetPath(const char* fmt, ...);

void loadParams();
void Kart_initParamBinsFromRace();
void params_reset();
void* Kart_getParamBinFromCommon(const char* name);
void* Kart_getParamBinFromRace(const char* name);
void* Kart_getParamBin(const char* name, bool isMenu);
void* getBsp(s32 vehicleId);
void Kart_loadKartAndDriverParamBinsFromCommon();
void Kart_loadKartParamBinFromCommon();
void Kart_loadDriverParamBinFromCommon();
void Kart_loadStatsParamFileFromCommon(void** outFile, void** outData, const char* name);
KartStatsRaw* Kart_getKartParamEntry(s32 vehicleId);
KartStatsRaw* Kart_getDriverParamEntry(s32 characterId);
KartStatsRaw* computeStats(s32 vehicleId, s32 characterId);
void Kart_loadKartDriverDisp(bool isMenu);
KartDriverDispEntry* get_kart_driver_disp_params(s32 vehicleId, s32 characterId);
void Kart_loadKartPartsDisp(bool isMenu);
KartPartsDispEntry* getKartPartsDispParams(s32 isBike, s32 vehicleId);
void Kart_loadBikePartsDisp(bool isMenu);
BikePartsDispEntry* getBikePartsDispParams(s32 isBike, s32 vehicleId);
void Kart_setMiiDispParam(void* file);
void Kart_loadMiiDisp();
void Kart_loadMiiDispFromMiiBody();
void Kart_loadCameraParam();
void Kart_loadDriverDisp();
MiiDispEntry* Kart_getMiiDispEntry(s32 idx);
DriverDispEntry* getDriverDispParams(s32 characterId);
CameraParamEntry* getCameraEntries(s32 weightClass, s32 camIdx);

static inline void* loadCommonFile(const char* name) {
  return System::ResourceManager::spInstance.nonvol->getFile(0, name, nullptr);
}

static inline void* loadMenuFile(const char* name) {
  const char* path = GetPath("parameter/%s", name);
  return System::ResourceManager::spInstance.nonvol->getFile(2, path, nullptr);
}

static inline void* loadAwardFile(const char* name) {
  return System::ResourceManager::spInstance.nonvol->getFile(5, name, nullptr);
}

static inline void* loadParamFile(const char* name, bool isMenu) {
  if (isMenu) {
    return loadMenuFile(name);
  } else {
    return loadCommonFile(name);
  }
}

void loadParams() {
  params_reset();

  void* f = Kart_getParamBinFromCommon("kartParam.bin");
  sKartParamFile = f;
  System::ResourceManager* manager = System::ResourceManager::spInstance.nonvol;
  static_cast<KartStatsRaw* volatile&>(sKartStats) = reinterpret_cast<KartStatsRaw*>(static_cast<u8*>(f) + 4);
  const char* driverFile = "driverParam.bin";
  f = manager->getFile(0, driverFile, nullptr);
  sDriverParamFile = f;
  sDriverStats = reinterpret_cast<KartStatsRaw*>(static_cast<u8*>(f) + 4);

  f = loadCommonFile("kartDriverDispParam.bin");
  sKartDriverDispFile = f;
  if (f != nullptr) {
    sKartDriverDisp = reinterpret_cast<KartDriverDispTable*>(static_cast<u8*>(f) + 8);
  }

  f = loadCommonFile("kartPartsDispParam.bin");
  sKartPartsDispFile = f;
  if (f != nullptr) {
    sKartPartsDisp = reinterpret_cast<KartPartsDispEntry*>(static_cast<u8*>(f) + 4);
  }

  f = loadCommonFile("bikePartsDispParam.bin");
  sBikePartsDispFile = f;
  if (f != nullptr) {
    sBikePartsDisp = reinterpret_cast<BikePartsDispEntry*>(static_cast<u8*>(f) + 4);
  }

  f = loadCommonFile("miiDispParam.bin");
  sMiiDispFile = f;
  sMiiDisp = reinterpret_cast<MiiDispEntry*>(static_cast<u8*>(f) + 4);

  sKartCamera = static_cast<CameraParamWeightGroup*>(loadCommonFile("kartCameraParam.bin"));

  f = loadCommonFile("driverDispParam.bin");
  sDriverDispFile = f;
  sDriverDisp = reinterpret_cast<DriverDispEntry*>(static_cast<u8*>(f) + 4);
}

void Kart_initParamBinsFromRace() {
  params_reset();

  void* f = loadMenuFile("kartDriverDispParam.bin");
  sKartDriverDispFile = f;
  if (f != nullptr) {
    sKartDriverDisp = reinterpret_cast<KartDriverDispTable*>(static_cast<u8*>(f) + 8);
  }

  f = loadMenuFile("kartPartsDispParam.bin");
  sKartPartsDispFile = f;
  if (f != nullptr) {
    sKartPartsDisp = reinterpret_cast<KartPartsDispEntry*>(static_cast<u8*>(f) + 4);
  }

  f = loadMenuFile("bikePartsDispParam.bin");
  sBikePartsDispFile = f;
  if (f != nullptr) {
    sBikePartsDisp = reinterpret_cast<BikePartsDispEntry*>(static_cast<u8*>(f) + 4);
  }

  f = loadAwardFile("miiDispParam.bin");
  sMiiDispFile = f;
  sMiiDisp = reinterpret_cast<MiiDispEntry*>(static_cast<u8*>(f) + 4);
}

void params_reset() {
  sKartParamFile = nullptr;
  sDriverParamFile = nullptr;
  sKartStats = nullptr;
  sDriverStats = nullptr;
  sKartDriverDispFile = nullptr;
  sKartDriverDisp = nullptr;
  sKartPartsDispFile = nullptr;
  sKartPartsDisp = nullptr;
  sBikePartsDispFile = nullptr;
  sBikePartsDisp = nullptr;
  sMiiDispFile = nullptr;
  sMiiDisp = nullptr;
  sKartCamera = nullptr;
  sDriverDispFile = nullptr;
  sDriverDisp = nullptr;
}

void* Kart_getParamBinFromCommon(const char* name) {
  return loadCommonFile(name);
}

void* Kart_getParamBinFromRace(const char* name) {
  return loadMenuFile(name);
}

void* Kart_getParamBin(const char* name, bool isMenu) {
  return loadParamFile(name, isMenu);
}

void* getBsp(s32 vehicleId) {
  return System::ResourceManager::spInstance.nonvol->getBspFile(vehicleId, nullptr);
}

void Kart_loadKartAndDriverParamBinsFromCommon() {
  void* f = loadCommonFile("kartParam.bin");
  sKartParamFile = f;
  sKartStats = reinterpret_cast<KartStatsRaw*>(static_cast<u8*>(f) + 4);

  f = loadCommonFile("driverParam.bin");
  sDriverParamFile = f;
  sDriverStats = reinterpret_cast<KartStatsRaw*>(static_cast<u8*>(f) + 4);
}

void Kart_loadKartParamBinFromCommon() {
  void* f = loadCommonFile("kartParam.bin");
  sKartParamFile = f;
  sKartStats = reinterpret_cast<KartStatsRaw*>(static_cast<u8*>(f) + 4);
}

void Kart_loadDriverParamBinFromCommon() {
  void* f = loadCommonFile("driverParam.bin");
  sDriverParamFile = f;
  sDriverStats = reinterpret_cast<KartStatsRaw*>(static_cast<u8*>(f) + 4);
}

void Kart_loadStatsParamFileFromCommon(void** outFile, void** outData, const char* name) {
  void* f = loadCommonFile(name);
  *outFile = f;
  *outData = static_cast<u8*>(f) + 4;
}

KartStatsRaw* Kart_getKartParamEntry(s32 vehicleId) {
  return &sKartStats[vehicleId];
}

static inline s32 resolveDriverIdx(s32 characterId) {
  if (characterId > 23) {
    s32 miiGroup = (characterId - 23) / 6;
    if (miiGroup > 2) {
      miiGroup = 0;
    }
    characterId = miiGroup + 23;
  }
  return characterId;
}

KartStatsRaw* Kart_getDriverParamEntry(s32 characterId) {
  return &sDriverStats[resolveDriverIdx(characterId)];
}

KartStatsRaw* computeStats(s32 vehicleId, s32 characterId) {
  KartStatsRaw* out = new KartStatsRaw;
  *out = sKartStats[vehicleId];

  s32 driverIdx = resolveDriverIdx(characterId);
  KartStatsRaw* driver = &sDriverStats[driverIdx];

  out->weight += driver->weight;
  out->baseSpeed += driver->baseSpeed;
  out->baseHandling += driver->baseHandling;
  out->accAs[0] += driver->accAs[0];
  out->accAs[1] += driver->accAs[1];
  out->accAs[2] += driver->accAs[2];
  out->accAs[3] += driver->accAs[3];
  out->accTs[0] += driver->accTs[0];
  out->accTs[1] += driver->accTs[1];
  out->accTs[2] += driver->accTs[2];
  out->driftAccAs[0] += driver->driftAccAs[0];
  out->driftAccAs[1] += driver->driftAccAs[1];
  out->driftAccTs[0] += driver->driftAccTs[0];
  out->manualHandling += driver->manualHandling;
  out->autoHandling += driver->autoHandling;
  out->handlingResponsiveness += driver->handlingResponsiveness;
  out->manualDrifting += driver->manualDrifting;
  out->autoDrifting += driver->autoDrifting;
  out->driftingResponsiveness += driver->driftingResponsiveness;
  out->driftAngle += driver->driftAngle;
  out->driftAngleDecr += driver->driftAngleDecr;
  out->mtDuration += driver->mtDuration;

  for (u16 i = 0; i < 32; i++) {
    out->speedFactors[i] += driver->speedFactors[i];
    out->handlingFactors[i] += driver->handlingFactors[i];
  }

  return out;
}

void Kart_loadKartDriverDisp(bool isMenu) {
  void* f = loadParamFile("kartDriverDispParam.bin", isMenu);
  sKartDriverDispFile = f;
  if (f != nullptr) {
    sKartDriverDisp = reinterpret_cast<KartDriverDispTable*>(static_cast<u8*>(f) + 8);
  }
}

KartDriverDispEntry* get_kart_driver_disp_params(s32 vehicleId, s32 characterId) {
  if (sKartDriverDispFile != nullptr) {
    return &sKartDriverDisp[vehicleId].entries[characterId];
  }
  return nullptr;
}

void Kart_loadKartPartsDisp(bool isMenu) {
  void* f = loadParamFile("kartPartsDispParam.bin", isMenu);
  sKartPartsDispFile = f;
  if (f != nullptr) {
    sKartPartsDisp = reinterpret_cast<KartPartsDispEntry*>(static_cast<u8*>(f) + 4);
  }
}

KartPartsDispEntry* getKartPartsDispParams(s32 isBike, s32 vehicleId) {
  KartPartsDispEntry* ret = nullptr;
  if (sKartPartsDispFile == nullptr) {
    return nullptr;
  }
  if (isBike == 0) {
    ret = &sKartPartsDisp[vehicleId];
  }
  return ret;
}

void Kart_loadBikePartsDisp(bool isMenu) {
  void* f = loadParamFile("bikePartsDispParam.bin", isMenu);
  sBikePartsDispFile = f;
  if (f != nullptr) {
    sBikePartsDisp = reinterpret_cast<BikePartsDispEntry*>(static_cast<u8*>(f) + 4);
  }
}

BikePartsDispEntry* getBikePartsDispParams(s32 isBike, s32 vehicleId) {
  BikePartsDispEntry* ret = nullptr;
  if (sBikePartsDispFile == nullptr) {
    return nullptr;
  }
  if (isBike == 1) {
    ret = &sBikePartsDisp[vehicleId - 18];
  }
  return ret;
}

void Kart_setMiiDispParam(void* file) {
  sMiiDispFile = file;
  sMiiDisp = reinterpret_cast<MiiDispEntry*>(static_cast<u8*>(file) + 4);
}

void Kart_loadMiiDisp() {
  void* f = loadCommonFile("miiDispParam.bin");
  sMiiDispFile = f;
  sMiiDisp = reinterpret_cast<MiiDispEntry*>(static_cast<u8*>(f) + 4);
}

void Kart_loadMiiDispFromMiiBody() {
  void* f = loadAwardFile("miiDispParam.bin");
  sMiiDispFile = f;
  sMiiDisp = reinterpret_cast<MiiDispEntry*>(static_cast<u8*>(f) + 4);
}

void Kart_loadCameraParam() {
  sKartCamera = static_cast<CameraParamWeightGroup*>(loadCommonFile("kartCameraParam.bin"));
}

void Kart_loadDriverDisp() {
  void* f = loadCommonFile("driverDispParam.bin");
  sDriverDispFile = f;
  sDriverDisp = reinterpret_cast<DriverDispEntry*>(static_cast<u8*>(f) + 4);
}

MiiDispEntry* Kart_getMiiDispEntry(s32 idx) {
  return &sMiiDisp[idx];
}

DriverDispEntry* getDriverDispParams(s32 characterId) {
  return &sDriverDisp[characterId];
}

static inline bool isBattleMode() {
  bool ret = false;
  System::RaceConfig::Settings::GameMode mode =
      System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
  if ((u32)(mode - System::RaceConfig::Settings::GAMEMODE_BATTLE) <= 7u &&
      ((1 << (mode - System::RaceConfig::Settings::GAMEMODE_BATTLE)) & 0xc1)) {
    ret = true;
  }
  return ret;
}

CameraParamEntry* getCameraEntries(s32 weightClass, s32 camIdx) {
  bool isBattle = isBattleMode();
  System::RaceConfig::Settings::GameMode gameMode =
      System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
  if (isBattle) {
    weightClass += 3;
  } else if (gameMode == System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT) {
    s32 compType = System::RaceConfig::spInstance->mRaceScenario.mCompetitionSettings.cameraAngle;
    if (compType == 7) {
      weightClass += 6;
    }
  }

  return &sKartCamera[weightClass].entries[camIdx];
}

} // extern "C"
