// Structure and method semantics informed by Kinoko (MIT, Copyright (c) 2024-2025 Kinoko)
// source/game/kart/KartObjectManager.cc

#include "KartObjectManager.hpp"

#include "KartCollide.hpp"
#include "KartState.hpp"
#include "system/RaceConfig.hpp"

namespace Kart {

KartObjectManager* KartObjectManager::spInstance = nullptr;

namespace {

struct KartObjectRaw : public KartObjectProxy {
  virtual ~KartObjectRaw();
  virtual void initSub();
};

struct CompetitionData {
  u8 _00[0x20];
  u16 unk20;
};

struct CompetitionWrapper {
  u8 unk00;
  u8 pad[3];
  CompetitionData* data;
  u8 extra[0x20];
};
static_assert(sizeof(CompetitionWrapper) == 0x28);

struct CameraLinkObj {
  u8 _00[0x10];
  u8 _10[0x0c];
  void* _1c;
  f32 _20;
  u8 _24;
  u8 pad[3];
  u32 _28;
};

struct KartCollideRaw {
  u8 _00[0x30];
  EGG::Vector3f tangentOff; // 0x30
  EGG::Vector3f movement;   // 0x3c
};

struct KartStateRaw {
  u8 _00[0x14];
  u32 bitfield4; // 0x14
  u8 _18[0x84 - 0x18];
  u16 _84;       // 0x84
};

} // namespace

} // namespace Kart

extern "C" {

extern void* ptr_Nwc24Manager__6System;
extern void* spInstance__Q25Enemy9AIManager;
extern void* spInstance__13CameraManager;
extern Kart::CameraLinkObj* spInstance__17RKAwardDemoCamera;

bool getCompetitionWrapper(void* nwc24, Kart::CompetitionWrapper* out);
void loadParams();
void loadStarAnimation();
void loadScaleAnimations();
void fn_1_82528();
void initStaticParams__Q24Kart17KartPhysicsEngineFv();
Kart::KartObjectRaw* Player_create(u8 playerIdx, s32 vehicleId, s32 characterId, s32 isBike);
void Player_createModel(Kart::KartObjectRaw* obj);
void AiHolder_insert(void* aiMgr, void* ptr);
void PlayerSub14_resetPOWParams();
void PlayerSub14_updatePOWParams();
void Player_setStartPosition(Kart::KartObjectRaw* obj);
void showPlayers__17RKAwardDemoCameraFv(Kart::CameraLinkObj* camLink);
void Player_update(Kart::KartObjectRaw* obj);
void Player_update2(Kart::KartObjectRaw* obj);
void calcExtraScreen__13CameraManagerFv(void* camMgr);
void fn_1_7EC98(Kart::KartObject* obj);

} // extern "C"

template <>
EGG::TDisposer<Kart::KartObjectManager>::~TDisposer() {
  Kart::KartObjectManager::destroyInstance();
}

namespace Kart {

KartObjectManager* KartObjectManager::createInstance() {
  if (spInstance == nullptr) {
    spInstance = new KartObjectManager();
  }
  return spInstance;
}

void KartObjectManager::destroyInstance() {
  if (spInstance != nullptr) {
    KartObjectManager* inst = spInstance;
    spInstance = nullptr;
    delete inst;
  }
}

KartObjectManager::KartObjectManager() {
  bool online = false;
  mFlags = 0;
  _2c = nullptr;
  _30 = nullptr;
  mFirstLocal = nullptr;

  mCount = System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;

  System::RaceConfig* rcOnline = System::RaceConfig::spInstance;
  if (rcOnline->mRaceScenario.mSettings.mGameMode >=
          System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS &&
      rcOnline->mRaceScenario.mSettings.mGameMode <=
          System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE) {
    online = true;
  }

  if (online) {
    _2c = new u8[mCount];
    _30 = new u8[mCount];
    for (u8 i = 0; i < mCount; i++) {
      u8 group = 0;
      u8 offset = static_cast<u8>(i << 3);
      if (i >= 8) {
        group = 2;
        offset = static_cast<u8>((i - 8) << 3);
      } else if (i >= 4) {
        group = 1;
        offset = static_cast<u8>((i - 4) << 3);
      }
      _2c[i] = group;
      _30[i] = offset;
    }
  }

  System::RaceConfig* rc2 = System::RaceConfig::spInstance;
  if (rc2->mRaceScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_AWARDS ||
      rc2->mRaceScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_CREDITS) {
    mFlags |= 2;
  }

  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0x23) {
    mFlags |= 0x10;
  }
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0x14) {
    mFlags |= 0x04;
  }
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0x12) {
    mFlags |= 0x08;
  }

  System::RaceConfig* rc = System::RaceConfig::spInstance;
  if ((rc->mRaceScenario.mSettings.mModeFlags &
       System::RaceConfig::Settings::MODE_FLAG_COMPETITION) &&
      rc->mRaceScenario.mSettings.mGameMode ==
          System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT) {
    CompetitionWrapper wrapper;
    wrapper.unk00 = 0;
    wrapper.data = nullptr;
    if (getCompetitionWrapper(ptr_Nwc24Manager__6System, &wrapper)) {
      if (wrapper.data->unk20 == 1) {
        mFlags |= 0x20;
      }
    }
  }

  mObjects = reinterpret_cast<KartObject**>(new KartObjectRaw*[mCount]);

  loadParams();
  loadStarAnimation();
  loadScaleAnimations();
  fn_1_82528();
  initStaticParams__Q24Kart17KartPhysicsEngineFv();

  for (u8 i = 0; i < mCount; i++) {
    u32 base = reinterpret_cast<u32>(System::RaceConfig::spInstance);
    u32 off = static_cast<u32>(i) * sizeof(System::RaceConfig::Player);
    const System::RaceConfig::Player* player =
        reinterpret_cast<const System::RaceConfig::Player*>(base + off + 0x28);
    s32 vehicleId = static_cast<s32>(player->mVehicleId);
    s32 characterId = static_cast<s32>(player->mCharacterId);
    KartObjectRaw* obj = Player_create(i, vehicleId, characterId, vehicleId >= 18);
    Player_createModel(obj);
    mObjects[i] = reinterpret_cast<KartObject*>(obj);
    void* physEng = obj->kartPhysicsEngine();
    AiHolder_insert(spInstance__Q25Enemy9AIManager,
                    *reinterpret_cast<void**>(reinterpret_cast<u8*>(physEng) + 0x20));
  }
}

KartObjectManager::~KartObjectManager() {
  for (u8 i = 0; i < mCount; i++) {
    KartObjectRaw* obj = reinterpret_cast<KartObjectRaw*>(mObjects[i]);
    delete obj;
  }
  delete[] mObjects;
}

void KartObjectManager::init() {
  PlayerSub14_resetPOWParams();
  for (u8 i = 0; i < mCount; i++) {
    reinterpret_cast<KartObjectRaw*>(mObjects[i])->initSub();
    Player_setStartPosition(reinterpret_cast<KartObjectRaw*>(mObjects[i]));

    if (mFirstLocal == nullptr) {
      KartObjectRaw* o = reinterpret_cast<KartObjectRaw*>(mObjects[i]);
      KartStateRaw* st = reinterpret_cast<KartStateRaw*>(o->kartState());
      if ((st->bitfield4 & 4) != 0) {
        mFirstLocal = reinterpret_cast<KartObject*>(o);
      }
    }
  }

  mFlags |= 1;

  System::RaceConfig* rc = System::RaceConfig::spInstance;
  if (rc->mRaceScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_AWARDS) {
    s32 cam = rc->mRaceScenario.mSettings.mCameraMode;
    if (cam >= 8 && cam <= 10) {
      CameraLinkObj* cl = spInstance__17RKAwardDemoCamera;
      cl->_28 = 0;
      cl->_1c = cl->_10;
      cl->_20 = 0.0f;
      cl->_24 = 0;
      showPlayers__17RKAwardDemoCameraFv(cl);
    }
  }
}

void KartObjectManager::update() {
  1.0f;
  KartObjectRaw** p = reinterpret_cast<KartObjectRaw**>(mObjects);
  for (u8 i = 0; i < mCount; i++, p++) {
    KartStateRaw* st = reinterpret_cast<KartStateRaw*>((*p)->kartState());
    st->_84 = 0;
    KartCollideRaw* col = reinterpret_cast<KartCollideRaw*>((*p)->kartCollide());
    col->tangentOff.z = 0.0f;
    col->tangentOff.y = 0.0f;
    col->tangentOff.x = 0.0f;
    col->movement.z = 0.0f;
    col->movement.y = 0.0f;
    col->movement.x = 0.0f;
  }

  p = reinterpret_cast<KartObjectRaw**>(mObjects);
  for (u8 i = 0; i < mCount; i++, p++) {
    Player_update(*p);
  }

  p = reinterpret_cast<KartObjectRaw**>(mObjects);
  for (u8 i = 0; i < mCount; i++, p++) {
    Player_update2(*p);
  }

  PlayerSub14_updatePOWParams();
  calcExtraScreen__13CameraManagerFv(spInstance__13CameraManager);
}

KartObject* KartObjectManager::getObject(s32 playerId) {
  return mObjects[playerId];
}

} // namespace Kart

extern "C" {

void fn_1_7FD5C(s32 playerIdx) {
  fn_1_7EC98(Kart::KartObjectManager::spInstance->getObject(playerIdx));
}

} // extern "C"
