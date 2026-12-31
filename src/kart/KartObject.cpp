// Structure and method semantics informed by Kinoko (MIT, Copyright (c) 2024-2025 Kinoko)
// source/game/kart/KartObject.cc
// and Pulsar (MIT, Copyright (c) 2023 MelgMKW)
// MarioKartWii/Kart/KartPointers.hpp

#include <egg/math/eggVector.hpp>

#include "KartBody.hpp"
#include "KartDynamics.hpp"
#include "KartModel.hpp"
#include "KartMove.hpp"
#include "KartObjectManager.hpp"
#include "KartObjectProxy.hpp"
#include "KartParam.hpp"
#include "KartPart.hpp"
#include "KartPhysics.hpp"
#include "KartPhysicsEngine.hpp"
#include "KartSettings.hpp"
#include "KartState.hpp"
#include "KartSus.hpp"
#include "KartWheel.hpp"
#include "enemy/AI.hpp"
#include "field/ObjectCollisionKart.hpp"
#include "geo/ClipInfoManager.hpp"
#include "model/ModelDirector.hpp"
#include "model/ShadowModelDirector.hpp"
#include "sound/ObjectActor.hpp"
#include "system/RaceConfig.hpp"

namespace Kart {

extern bool isPlayerOnlineLocal;
extern bool isPlayerOnlineRemote;

KartPhysics* createPhysicsInstance(bool isBike, const KartParam& stats, void* unk, s32 tireCount);

struct KartObjectGlobalVecBase : public nw4r::math::VEC3 {
  inline KartObjectGlobalVecBase(f32 _x, f32 _y, f32 _z) {
    x = _x;
    y = _y;
    z = _z;
  }
};

struct KartObjectGlobalVec : public KartObjectGlobalVecBase {
  inline KartObjectGlobalVec(const KartObjectGlobalVecBase& v) : KartObjectGlobalVecBase(v) {}
  ~KartObjectGlobalVec();
};

struct KartObjectGlobalParam {
  u32 _00;
  KartObjectGlobalVec _04;
  f32 _10;
  u32 _14;

  ~KartObjectGlobalParam();
};
static_assert(sizeof(KartObjectGlobalParam) == 0x18);

} // namespace Kart

extern "C" {
Kart::KartObjectGlobalParam lbl_1_data_37E8 = {
  0x00010000,
  Kart::KartObjectGlobalVecBase(0.0f, 100.0f, 0.0f),
  35.0f,
  0,
};
}

namespace Kart {

class KartSnd : public Audio::ActorBase, public Audio::LinkedRaceActor {
public:
  virtual Audio::Handle* startSoundLimited(u32 soundId, f32 volume);
  virtual Audio::Handle* startNewSoundLimited(u32 soundId, f32 volume);
  virtual Audio::Handle* holdSoundLimited(u32 soundId);
  virtual void stopAllSound(s32 fadeOutFrames);
  virtual bool startSound(u32 soundId, Audio::Handle* handle);
  virtual bool startSound(u32 soundId, Audio::Handle* handle, const void* startInfo);
  virtual bool holdSound(u32 soundId, Audio::Handle* handle);
  virtual bool holdSound(u32 soundId, Audio::Handle* handle, const void* startInfo);
  virtual void reset();
  virtual EGG::Vector3f& getPosition() const;
  virtual void updateUserParam(u8 param);
  virtual void updateUserParam2(u8 param);
  virtual void disableConditional();
  virtual void updateUserParam3();
  virtual void setupBrasd(void* file);
  virtual void updateBrasdFrame(f32 frame);
  virtual void link(void* subject, u16 objectId); // 0x120
  virtual void unlink();                          // 0x124
};

namespace {

struct KartObjectVirtual : public KartObjectProxy {
  virtual ~KartObjectVirtual();
  virtual void initSub();
  virtual KartBody* createBody(KartPhysics* physics);
  virtual void createTires(void* brresHandle);
  virtual void createSound();
};

struct KartObjectLayout : public KartObjectProxy {
  void** vtable;                    // 0x0c
  KartPhysicsEngine* mPhysicsEngine; // 0x10
  KartSettings* mSettings;          // 0x14
  KartModel* mModel;                // 0x18
  KartAccessor mAccessorData;       // 0x1c..0x80
};
static_assert(sizeof(KartObjectLayout) == 0x80);

struct KartTireFrontCtor {
  u8 data[0x0c];
  void** vtable;
  u8 rest[0xd0 - 0x10];

  inline KartTireFrontCtor(KartSettings* settings, s32 tireType);
};
static_assert(sizeof(KartTireFrontCtor) == 0xd0);

struct BrresHandleBuf {
  u8 data[0x20];
};

static inline void setVtable(void* obj, void** vt) {
  *reinterpret_cast<void***>(static_cast<u8*>(obj) + 0x0c) = vt;
}

} // namespace

} // namespace Kart

extern "C" {

void __ct__Q24Kart15KartObjectProxyFv(void* self);
Kart::KartSettings*
__ct__Q24Kart12KartSettingsFScQ26System9VehicleIdQ26System11CharacterIdUlPQ24Kart9KartParamPvP20KartDriverDispParamsP19KartPartsDispParamsP19BikePartsDispParamsP16DriverDispParams(
    void* mem,
    s32 playerIdx,
    System::VehicleId vehicle,
    System::CharacterId character,
    u32 isBike,
    Kart::KartParam* kartParam,
    void* arg6,
    KartDriverDispParams* kartDriverDispParams,
    KartPartsDispParams* kartPartsDispParams,
    BikePartsDispParams* bikePartsDispParams,
    DriverDispParams* driverDispParams);
Kart::KartPhysics* createPhysicsInstance__4KartFbRCQ24Kart9KartParamPvl(
    u32 isBike, const Kart::KartParam& stats, void* unk, s32 tireCount);

extern void* __vt__Q24Kart17KartPhysicsEngine[];
extern ClipInfo* lbl_1_bss_4274;
extern void* spInstance__Q26System11RaceManager;

extern void* lbl_1_data_39E0[];
extern void* lbl_1_data_3A28[];
extern void* lbl_1_data_3AF0[];
extern void* lbl_1_data_3B38[];
extern void* lbl_1_data_3B80[];
extern void* lbl_1_data_3BC8[];

void* ScnMgr_acquireLight();
void Light_init(void* obj, s32 a, s32 b);
void KartBRRESHandle_construct(void* handle, void* p44, u32 isGhost, u8 playerIdx);
void KartBRRESHandle_loadKartBRRES(void* handle, u8 playerIdx);
void KartBRRESHandle_destroy(void* handle, s32 dtor);
void KartBRRESHandle_loadShadowModel(void* handle, ShadowModelDirector* shadow);
f32 fn_1_82A30(u32 idx);

void fn_1_5C34C(Kart::KartBody* body);
void KartBody_init(Kart::KartBody* body, KartPartsDispParams* kartDisp, BikePartsDispParams* bikeDisp, void* handle);
Kart::KartBody* KartBodyKart_ct(void* mem, Kart::KartSettings* settings, Kart::KartPhysics* physics);
Kart::KartBody* KartBodyBike_ct(void* mem, Kart::KartSettings* settings, Kart::KartPhysics* physics);
Kart::KartBody* KartBodyQuacker_ct(void* mem, Kart::KartSettings* settings, Kart::KartPhysics* physics);

Kart::KartSus* KartSus_ct(void* mem, Kart::KartSettings* settings);
void KartSus_init(Kart::KartSus* sus, void* handle, s32 wheelIdx, u32 tireType, u32 bspWheelIdx);
void KartSus_initPhysics(Kart::KartSus* sus);

Kart::KartWheel* KartTire_ct(void* mem, Kart::KartSettings* settings, u32 tireType, s32 isRear);
void KartTire_init(Kart::KartWheel* wheel, s32 wheelIdx, void* handle);
void KartTire_initBsp(Kart::KartWheel* wheel);

Kart::KartAccessor_60* __ct__Q24Kart6KillerFRCQ24Kart11BRRESHandle(void* mem, void* handle);
Kart::KartSnd* __ct__Q25Audio9KartActorFv(void* mem);
void AudioKartActor_setActorType(Kart::KartSnd* snd, s32 type);

void* __ct__Q24Kart20RacedataFactoryFlagsFv(void* mem);
Kart::KartNetSender* __ct__Q24Kart15RacedataFactoryFPv(void* mem, void* flags);
void* __ct__Q24Kart12KartNetEventFv(void* mem);
Kart::KartNetReceiver* __ct__Q24Kart15RacedataHandlerFPv(void* mem, void* flags);

Kart::KartAccessor_54* KartStarAnmMgr_construct(void* mem);
Kart::KartBlink* KartModelsVisibility_construct(void* mem);
Kart::KartAccessor_5c* KartMatTEVHandler_construct(void* mem);

void Raceinfo_getInitialPosAndRotForPlayer(void* raceMgr, EGG::Vector3f* pos, EGG::Vector3f* rot, u8 playerIdx);
void PlayerSub10_setInitialPhysicsValues(Kart::KartMove* move, const EGG::Vector3f* pos, const EGG::Vector3f* rot);
void fn_1_74294(Kart::KartMove* move, const EGG::Vector3f* pos);

void PlayerModel_update(Kart::KartModel* model);
bool PlayerPointers_isBike(Kart::KartObjectProxy* self);
Kart::KartModel* __ct__16DriverControllerFv(void* mem);
Kart::KartModel* __ct__20DriverControllerBikeFv(void* mem);
void PlayerModel_init(Kart::KartModel* model);

void initPlayerTypeTemporaries();
KartDriverDispParams* get_kart_driver_disp_params(System::VehicleId vehicle, System::CharacterId character);
Kart::BSP* getBsp(s32 playerIdx);
Kart::KartStats* computeStats(System::VehicleId vehicle, System::CharacterId character);
DriverDispParams* getDriverDispParams(System::CharacterId character);
BikePartsDispParams* getBikePartsDispParams(u32 isBike, System::VehicleId vehicle);
KartPartsDispParams* getKartPartsDispParams(u32 isBike, System::VehicleId vehicle);

Kart::KartObjectLayout* Player_construct(
    Kart::KartObjectLayout* self,
    s32 playerIdx,
    System::VehicleId vehicle,
    System::CharacterId character,
    u32 isBike,
    Kart::KartParam* kartParam,
    void* arg6,
    KartDriverDispParams* kartDriverDispParams,
    KartPartsDispParams* kartPartsDispParams,
    BikePartsDispParams* bikePartsDispParams,
    DriverDispParams* driverDispParams);
void* fn_1_7DAFC(void* self, s32 dtor);
void* Player_destroy(Kart::KartObjectLayout* self, s32 dtor);
void fn_1_7DBAC(Kart::KartObjectLayout* self);
void fn_1_7DBC8(Kart::KartObjectLayout* self);
void fn_1_7DC60(Kart::KartObjectLayout* self);
void Player_initSub(Kart::KartObjectLayout* self);
void Player_init(Kart::KartObjectLayout* self);
Kart::KartBody* Player_createBody(Kart::KartObjectLayout* self, Kart::KartPhysics* physics);
void fn_1_7E294(Kart::KartObjectLayout* self, void* handle);
void fn_1_7E370(Kart::KartObjectLayout* self);
void* fn_1_7E410(void* self, s32 dtor);
void Player_prepareTiresAndSuspensions(Kart::KartObjectLayout* self);
void fn_1_7E5DC(Kart::KartObjectLayout* self, void* handle);
void PlayerKart_createTires(Kart::KartObjectLayout* self, void* handle);
void* KartTire_destroy(void* self, s32 dtor);
void fn_1_7E894(Kart::KartObjectLayout* self, void* handle);
void Player_createSound(Kart::KartObjectLayout* self);
void fn_1_7E974(Kart::KartObjectLayout* self);
void fn_1_7E9B4(Kart::KartObjectLayout* self);
void Player_setStartPosition(Kart::KartObjectLayout* self);
void Player_update(Kart::KartObjectLayout* self);
void Player_update2(Kart::KartObjectLayout* self);
void fn_1_7EC98(Kart::KartObjectLayout* self);
void KartTire_vf_0x24(Kart::KartPart* self);
Kart::KartObjectLayout* fn_1_7EE58(
    Kart::KartObjectLayout* self,
    s32 playerIdx,
    System::VehicleId vehicle,
    System::CharacterId character,
    u32 isBike,
    Kart::KartParam* kartParam,
    void* arg6,
    KartDriverDispParams* kartDriverDispParams,
    KartPartsDispParams* kartPartsDispParams,
    BikePartsDispParams* bikePartsDispParams,
    DriverDispParams* driverDispParams);
Kart::KartBody* PlayerBike_createBody(Kart::KartObjectLayout* self, Kart::KartPhysics* physics);
void PlayerBike_createTires(Kart::KartObjectLayout* self, void* handle);
void* KartWheelFront_destroy(void* self, s32 dtor);
void* KartWheelBikeFront_destroy(void* self, s32 dtor);
void* KartSus_destroy(void* self, s32 dtor);
void KartPlayerBike_createSound(Kart::KartObjectLayout* self);
Kart::KartObjectLayout* Player_create(s32 playerIdx, System::VehicleId vehicle, System::CharacterId character, u32 isBike);
void Player_createModel(Kart::KartObjectLayout* self);
void* KartPlayerBike_destroy(Kart::KartObjectLayout* self, s32 dtor);

void* lbl_1_data_3800[7] = {
  nullptr,
  nullptr,
  (void*)&KartPlayerBike_destroy,
  (void*)&Player_initSub,
  (void*)&PlayerBike_createBody,
  (void*)&PlayerBike_createTires,
  (void*)&KartPlayerBike_createSound,
};

void* lbl_1_data_381C[7] = {
  nullptr,
  nullptr,
  (void*)&Player_destroy,
  (void*)&Player_initSub,
  (void*)&Player_createBody,
  (void*)&PlayerKart_createTires,
  (void*)&Player_createSound,
};

} // extern "C"

inline Kart::KartTireFrontCtor::KartTireFrontCtor(Kart::KartSettings* settings, s32 tireType) {
  KartTire_ct(this, settings, tireType, 0);
  vtable = lbl_1_data_3BC8;
}

extern "C" {

static inline void* trivialDeletingDtor(void* self, s32 dtor) {
  if (self != nullptr && dtor > 0) {
    ::operator delete(self);
  }
  return self;
}

static inline void initPartsPhysics(Kart::KartObjectLayout* self) {
  fn_1_5C34C(self->kartBody());
  for (s32 i = 0; i < self->getSuspCount(); ++i) {
    KartSus_initPhysics(self->kartSus(i));
  }
  for (s32 i = 0; i < self->getWheelCount(); ++i) {
    KartTire_initBsp(self->kartWheel(i));
  }
}

static inline void updateShadow(Kart::KartObjectLayout* self) {
  EGG::Vector3f scale = self->getScale();
  if (scale.y < 1.0f) {
    scale.y = 1.0f;
  }
  f32 yScale = self->kartPhysicsEngine()->getUnk64();
  scale.y = scale.y * yScale;
  reinterpret_cast<ModelDirector*>(self->maybeShadow())->setScale(scale);

  EGG::Matrix34f mtx __attribute__((aligned(8))) =
      self->kartPhysicsEngine()->getBodyMtx();
  const EGG::Vector3f& pos = self->getPos();
  mtx.mtx[0][3] = pos.x;
  mtx.mtx[1][3] = pos.y;
  mtx.mtx[2][3] = pos.z;
  mtx.mtx[1][3] -= self->kartMove()->hopPosY();

  ModelDirector* shadow = reinterpret_cast<ModelDirector*>(self->maybeShadow());
  for (s32 i = 0; i < ModelDirector::SCN_MDL_COUNT; ++i) {
    shadow->mScnMdls[0]->setMtx(mtx);
    shadow = reinterpret_cast<ModelDirector*>(reinterpret_cast<u8*>(shadow) + 4);
  }
}

static inline void createPhysicsEngine(Kart::KartObjectLayout* self) {
  Kart::KartPhysicsEngine* pe =
      static_cast<Kart::KartPhysicsEngine*>(::operator new(sizeof(Kart::KartPhysicsEngine)));
  if (pe != nullptr) {
    __ct__Q24Kart15KartObjectProxyFv(pe);
    Kart::setVtable(pe, __vt__Q24Kart17KartPhysicsEngine);
    pe->zeroSuspOvertravel();
  }
  self->mPhysicsEngine = pe;
  self->mPhysicsEngine->createComponents(self->mSettings);
  self->mAccessorData.mKartState = self->mPhysicsEngine->getState();
  self->mAccessorData.mPhysicsEngine = self->mPhysicsEngine;
}

static inline void createBodyAndPhysics(Kart::KartObjectLayout* self, void* handle) {
  Kart::KartSettings* settings = self->mSettings;
  Kart::KartPhysics* phys = createPhysicsInstance__4KartFbRCQ24Kart9KartParamPvl(
      settings->isBike, *settings->kartParam, settings->_18, (u8)settings->wheelCount);

  EGG::Vector3f* pos = &phys->mpDynamics->pos;
  f32 maxSpeed = self->mPhysicsEngine->getMove()->hardSpeedLimit();
  ClipInfo* clip = ClipInfoManager::spInstance->insert(
      pos, false, ClipInfoManager::AREA_CLIP_NONE, 0, -1, 200.0f, maxSpeed, 100000.0f);
  self->mAccessorData.m_50 = reinterpret_cast<Kart::KartAccessor_50*>(clip);
  lbl_1_bss_4274 = clip;

  Kart::KartBody* body = reinterpret_cast<Kart::KartObjectVirtual*>(self)->createBody(phys);
  KartBody_init(body, self->mSettings->kartPartsDispParams, self->mSettings->bikePartsDispParams, handle);
  self->mAccessorData.mBody = body;
}

static inline void initTires(Kart::KartObjectLayout* self, void* handle) {
  for (s32 i = 0; i < self->mSettings->wheelCount; ++i) {
    KartTire_init(self->mAccessorData.mWheels[i], i, handle);
  }
}

static inline void createShadow(Kart::KartObjectLayout* self, void* handle) {
  ShadowModelDirector* shadow = new ShadowModelDirector(
      reinterpret_cast<ClipInfo*>(self->mAccessorData.m_50), 1, 0);
  f32 dist = fn_1_82A30(1);
  shadow->mClipDistance->mDistanceSquared = dist * dist;
  KartBRRESHandle_loadShadowModel(handle, shadow);
  ShadowModelManager::spInstance->insertModel(shadow);
  self->mAccessorData.mMaybeShadow = reinterpret_cast<Kart::MaybeShadow*>(shadow);
}

static inline void createObjectCollision(Kart::KartObjectLayout* self) {
  self->mAccessorData.m_34 = reinterpret_cast<Kart::KartAccessor_34*>(new Field::ObjectCollisionKart());
}

static inline void createNetwork(Kart::KartObjectLayout* self) {
  self->mAccessorData.mSender = nullptr;
  self->mAccessorData.mReceiver = nullptr;
  if (Kart::isPlayerOnlineLocal) {
    void* mem = ::operator new(0x5c);
    Kart::KartNetSender* sender = static_cast<Kart::KartNetSender*>(mem);
    if (mem != nullptr) {
      void* flagMem = ::operator new(0x28);
      if (flagMem != nullptr) {
        flagMem = __ct__Q24Kart20RacedataFactoryFlagsFv(flagMem);
      }
      sender = __ct__Q24Kart15RacedataFactoryFPv(mem, flagMem);
    }
    self->mAccessorData.mSender = sender;
  } else if (Kart::isPlayerOnlineRemote) {
    void* mem = ::operator new(0xb4);
    Kart::KartNetReceiver* receiver = static_cast<Kart::KartNetReceiver*>(mem);
    if (mem != nullptr) {
      void* flagMem = ::operator new(0x28);
      if (flagMem != nullptr) {
        flagMem = __ct__Q24Kart12KartNetEventFv(flagMem);
      }
      receiver = __ct__Q24Kart15RacedataHandlerFPv(mem, flagMem);
    }
    self->mAccessorData.mReceiver = receiver;
  }
}

Kart::KartObjectLayout* Player_construct(
    Kart::KartObjectLayout* self,
    s32 playerIdx,
    System::VehicleId vehicle,
    System::CharacterId character,
    u32 isBike,
    Kart::KartParam* kartParam,
    void* arg6,
    KartDriverDispParams* kartDriverDispParams,
    KartPartsDispParams* kartPartsDispParams,
    BikePartsDispParams* bikePartsDispParams,
    DriverDispParams* driverDispParams) {
  0.0f;
  __ct__Q24Kart15KartObjectProxyFv(self);
  self->vtable = lbl_1_data_381C;

  self->mAccessorData.kartSettings = nullptr;
  self->mAccessorData.mKartState = nullptr;
  self->mAccessorData.mBody = nullptr;
  self->mAccessorData.mSus = nullptr;
  self->mAccessorData.mWheels = nullptr;
  self->mAccessorData.mModel = nullptr;
  self->mAccessorData.mPhysicsEngine = nullptr;
  self->mAccessorData.mSnd = nullptr;
  self->mAccessorData.mCamera = nullptr;
  self->mAccessorData.mMove = nullptr;
  self->mAccessorData.mSender = nullptr;
  self->mAccessorData.mReceiver = nullptr;
  self->mAccessorData.m_44 = nullptr;
  self->mAccessorData.m_48 = nullptr;
  self->mAccessorData.mEntity = nullptr;
  self->mAccessorData.m_50 = nullptr;
  self->mAccessorData.m_54 = nullptr;
  self->mAccessorData.mBlink = nullptr;
  self->mAccessorData.m_60 = nullptr;

  void* mem = ::operator new(sizeof(Kart::KartSettings));
  if (mem != nullptr) {
    mem = __ct__Q24Kart12KartSettingsFScQ26System9VehicleIdQ26System11CharacterIdUlPQ24Kart9KartParamPvP20KartDriverDispParamsP19KartPartsDispParamsP19BikePartsDispParamsP16DriverDispParams(
        mem, playerIdx, vehicle, character, isBike, kartParam, arg6,
        kartDriverDispParams, kartPartsDispParams, bikePartsDispParams, driverDispParams);
  }
  self->mSettings = static_cast<Kart::KartSettings*>(mem);
  return self;
}

void* fn_1_7DAFC(void* self, s32 dtor) {
  return trivialDeletingDtor(self, dtor);
}

void* Player_destroy(Kart::KartObjectLayout* self, s32 dtor) {
  if (self != nullptr) {
    self->vtable = lbl_1_data_381C;
    self->kartSnd()->unlink();
    if (dtor > 0) {
      ::operator delete(self);
    }
  }
  return self;
}

void fn_1_7DBAC(Kart::KartObjectLayout* self) {
  self->mPhysicsEngine->copyPointers(self->mAccessorData);
}

void fn_1_7DBC8(Kart::KartObjectLayout* self) {
  initPartsPhysics(self);
}

void fn_1_7DC60(Kart::KartObjectLayout* self) {
  updateShadow(self);
}

void Player_initSub(Kart::KartObjectLayout* self) {
  self->mPhysicsEngine->initAABB(self->mAccessorData, reinterpret_cast<Kart::KartObject*>(self));
  self->mPhysicsEngine->init();
  self->mModel->init();
  self->kartSnd()->link(self, 0);
  u8 idx = self->getPlayerIdx();
  reinterpret_cast<Field::ObjectCollisionKart*>(self->kartAccessor_34())->init(idx);
}

void Player_init(Kart::KartObjectLayout* self) {
  bool isGhost = System::RaceConfig::spInstance->mRaceScenario.mPlayers[self->mSettings->playerIdx].mPlayerType ==
                 System::RaceConfig::Player::TYPE_GHOST;
  void* p44 = ScnMgr_acquireLight();
  void* p48 = ScnMgr_acquireLight();
  Light_init(p44, 0, 1);
  Light_init(p48, 0, 1);

  Kart::BrresHandleBuf handle;
  KartBRRESHandle_construct(&handle, p44, isGhost, self->mSettings->playerIdx);
  KartBRRESHandle_loadKartBRRES(&handle, self->mSettings->playerIdx);

  Player_prepareTiresAndSuspensions(self);
  createPhysicsEngine(self);
  createBodyAndPhysics(self, &handle);
  reinterpret_cast<Kart::KartObjectVirtual*>(self)->createTires(&handle);
  initTires(self, &handle);
  createShadow(self, &handle);
  reinterpret_cast<Kart::KartObjectVirtual*>(self)->createSound();

  void* killerMem = ::operator new(0x64);
  if (killerMem != nullptr) {
    killerMem = __ct__Q24Kart6KillerFRCQ24Kart11BRRESHandle(killerMem, &handle);
  }
  self->mAccessorData.m_60 = static_cast<Kart::KartAccessor_60*>(killerMem);

  createObjectCollision(self);
  createNetwork(self);

  self->mAccessorData.kartSettings = self->mSettings;
  self->mAccessorData.m_44 = static_cast<Kart::KartAccessor_44*>(p44);
  self->mAccessorData.m_48 = static_cast<Kart::KartAccessor_48*>(p48);

  void* mem54 = ::operator new(0x24);
  if (mem54 != nullptr) {
    mem54 = KartStarAnmMgr_construct(mem54);
  }
  self->mAccessorData.m_54 = static_cast<Kart::KartAccessor_54*>(mem54);

  void* memBlink = ::operator new(0x14);
  if (memBlink != nullptr) {
    memBlink = KartModelsVisibility_construct(memBlink);
  }
  self->mAccessorData.mBlink = static_cast<Kart::KartBlink*>(memBlink);

  void* mem5c = ::operator new(0x14);
  if (mem5c != nullptr) {
    mem5c = KartMatTEVHandler_construct(mem5c);
  }
  self->mAccessorData.m_5c = static_cast<Kart::KartAccessor_5c*>(mem5c);

  KartBRRESHandle_destroy(&handle, -1);
}

Kart::KartBody* Player_createBody(Kart::KartObjectLayout* self, Kart::KartPhysics* physics) {
  void* mem = ::operator new(0x240);
  if (mem != nullptr) {
    mem = KartBodyKart_ct(mem, self->mSettings, physics);
  }
  return static_cast<Kart::KartBody*>(mem);
}

void fn_1_7E294(Kart::KartObjectLayout* self, void* handle) {
  createBodyAndPhysics(self, handle);
}

void fn_1_7E370(Kart::KartObjectLayout* self) {
  createPhysicsEngine(self);
}

void* fn_1_7E410(void* self, s32 dtor) {
  return trivialDeletingDtor(self, dtor);
}

void Player_prepareTiresAndSuspensions(Kart::KartObjectLayout* self) {
  u16 frontCounts[4] = { 2, 1, 1, 1 };
  u16 rearCounts[4] = { 2, 1, 1, 2 };
  u16 wheelCount = 0;

  Kart::BSP* bsp = self->mSettings->kartParam->bsp;
  s32 axleType = self->mSettings->kartParam->stats->axleType;

  for (s32 i = 0; i < 4; ++i) {
    u16* counts = ((i & 1) == 0) ? frontCounts : rearCounts;
    if (bsp->wheels[i].enabled != 0) {
      wheelCount += counts[axleType];
    }
  }

  self->mSettings->wheelCount = wheelCount;
  self->mSettings->susCount = wheelCount;

  Kart::KartSettings* s = self->mSettings;
  s->wheelCountRecip = 1.0f / (f32)s->wheelCount;
  s->wheelCountPlusOneRecip = 1.0f / (f32)(s->wheelCount + 1);

  self->mAccessorData.mWheels = new Kart::KartWheel*[self->mSettings->wheelCount];
  self->mAccessorData.mSus = new Kart::KartSus*[self->mSettings->susCount];
}

void fn_1_7E5DC(Kart::KartObjectLayout* self, void* handle) {
  Kart::KartWheel** wheels;
  for (s32 i = 0; i < self->mSettings->wheelCount; ++i) {
    wheels = self->mAccessorData.mWheels;
    KartTire_init(wheels[i], i, handle);
  }
}

static inline Kart::KartSus* allocKartSus(Kart::KartObjectLayout* self) {
  void* mem = ::operator new(0x94);
  if (mem != nullptr) {
    mem = KartSus_ct(mem, self->mSettings);
  }
  return static_cast<Kart::KartSus*>(mem);
}

static inline Kart::KartWheel* allocKartRearTire(Kart::KartObjectLayout* self, s32* pType) {
  void* mem = ::operator new(0xa0);
  if (mem != nullptr) {
    mem = KartTire_ct(mem, self->mSettings, *pType, 1);
  }
  return static_cast<Kart::KartWheel*>(mem);
}

void PlayerKart_createTires(Kart::KartObjectLayout* self, void* handle) {
  s32 tireTypes[8] = { 0, 1, 0, 1, 0, 1, 0, 1 };
  s32 bspIndices[8] = { 0, 0, 1, 1, 2, 2, 3, 3 };

  s32 count = self->mSettings->wheelCount;
  s32 axleType = self->mSettings->kartParam->stats->axleType;
  if (axleType == Kart::AXLE_TYPE_TRICYCLE) {
    count = 4;
  }

  s32 wheelIdx = 0;
  for (s32 i = 0; i < count; ++i) {
    if (axleType == Kart::AXLE_TYPE_TRICYCLE && i == 0) {
      continue;
    }

    if (bspIndices[i] == 0 || bspIndices[i] == 2) {
      self->mAccessorData.mSus[wheelIdx] = allocKartSus(self);
      self->mAccessorData.mWheels[wheelIdx] =
          reinterpret_cast<Kart::KartWheel*>(new Kart::KartTireFrontCtor(self->mSettings, tireTypes[i]));
    } else {
      self->mAccessorData.mSus[wheelIdx] = allocKartSus(self);
      self->mAccessorData.mWheels[wheelIdx] = allocKartRearTire(self, &tireTypes[i]);
    }

    KartSus_init(self->mAccessorData.mSus[wheelIdx], handle, wheelIdx, tireTypes[i], bspIndices[i]);
    wheelIdx++;
  }
}

void* KartTire_destroy(void* self, s32 dtor) {
  return trivialDeletingDtor(self, dtor);
}

void fn_1_7E894(Kart::KartObjectLayout* self, void* handle) {
  createShadow(self, handle);
}

void Player_createSound(Kart::KartObjectLayout* self) {
  void* mem = ::operator new(0xfc);
  if (mem != nullptr) {
    mem = __ct__Q25Audio9KartActorFv(mem);
  }
  self->mAccessorData.mSnd = static_cast<Kart::KartSnd*>(mem);
  AudioKartActor_setActorType(static_cast<Kart::KartSnd*>(mem), 5);
}

void fn_1_7E974(Kart::KartObjectLayout* self) {
  createObjectCollision(self);
}

void fn_1_7E9B4(Kart::KartObjectLayout* self) {
  createNetwork(self);
}

void Player_setStartPosition(Kart::KartObjectLayout* self) {
  EGG::Vector3f pos;
  EGG::Vector3f rot;
  u8 idx = self->getPlayerIdx();
  Raceinfo_getInitialPosAndRotForPlayer(spInstance__Q26System11RaceManager, &pos, &rot, idx);
  PlayerSub10_setInitialPhysicsValues(self->kartMove(), &pos, &rot);
  fn_1_74294(self->kartMove(), &pos);
}

void Player_update(Kart::KartObjectLayout* self) {
  self->mPhysicsEngine->calcPass0();
}

void Player_update2(Kart::KartObjectLayout* self) {
  self->mPhysicsEngine->calcPass1();
  self->mPhysicsEngine->updateTransforms();
  PlayerModel_update(self->mModel);
  updateShadow(self);
}

void fn_1_7EC98(Kart::KartObjectLayout* self) {
  System::RaceConfig* rc = System::RaceConfig::spInstance;
  if (rc->mRaceScenario.mSettings.mModeFlags & 4) {
    if (rc->mRaceScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_VS_RACE) {
      self->kartState()->field(4) |= 0x8000;
      self->kartState()->field(4) |= 0x1;
    } else {
      self->kartState()->field(4) |= 0x40000;
    }
  } else if (self->isLocal()) {
    self->kartState()->field(4) |= 0x1;
  }

  if (self->isGhost()) {
    self->kartState()->field(4) |= 0x40000;
  }

  self->kartBody()->vf_24();
  for (s32 i = 0; i < self->getSuspCount(); ++i) {
    self->kartSus(i)->vf_24();
  }
  for (s32 i = 0; i < self->getWheelCount(); ++i) {
    self->kartWheel(i)->vf_24();
  }

  f32 dist = fn_1_82A30(5);
  ShadowModelDirector* shadow = reinterpret_cast<ShadowModelDirector*>(self->maybeShadow());
  shadow->mClipDistance->mDistanceSquared = dist * dist;

  self->kartPhysicsEngine()->getEnemyAI()->endRace();
}

void KartTire_vf_0x24(Kart::KartPart* self) {
  self->mPartType = 5;
  self->updateClipDistance();
}

Kart::KartObjectLayout* fn_1_7EE58(
    Kart::KartObjectLayout* self,
    s32 playerIdx,
    System::VehicleId vehicle,
    System::CharacterId character,
    u32 isBike,
    Kart::KartParam* kartParam,
    void* arg6,
    KartDriverDispParams* kartDriverDispParams,
    KartPartsDispParams* kartPartsDispParams,
    BikePartsDispParams* bikePartsDispParams,
    DriverDispParams* driverDispParams) {
  Player_construct(
      self, playerIdx, vehicle, character, isBike, kartParam, arg6,
      kartDriverDispParams, kartPartsDispParams, bikePartsDispParams, driverDispParams);
  self->vtable = lbl_1_data_3800;
  return self;
}

Kart::KartBody* PlayerBike_createBody(Kart::KartObjectLayout* self, Kart::KartPhysics* physics) {
  void* mem;
  if (static_cast<u32>(self->mSettings->kartParam->stats->axleType) == Kart::AXLE_TYPE_QUACKER) {
    mem = ::operator new(0x360);
    if (mem != nullptr) {
      mem = KartBodyQuacker_ct(mem, self->mSettings, physics);
    }
  } else {
    mem = ::operator new(0x360);
    if (mem != nullptr) {
      mem = KartBodyBike_ct(mem, self->mSettings, physics);
    }
  }
  return static_cast<Kart::KartBody*>(mem);
}

static inline Kart::KartWheel* createQuackerFrontTire(Kart::KartObjectLayout* self) {
  Kart::KartWheel* tire = static_cast<Kart::KartWheel*>(::operator new(0xd0));
  if (tire != nullptr) {
    KartTire_ct(tire, self->mSettings, 2, 0);
    Kart::setVtable(tire, lbl_1_data_3AF0);
  }
  return tire;
}

static inline Kart::KartWheel* createBikeFrontTire(Kart::KartObjectLayout* self) {
  Kart::KartWheel* tire = static_cast<Kart::KartWheel*>(::operator new(0xd0));
  if (tire != nullptr) {
    KartTire_ct(tire, self->mSettings, 2, 0);
    Kart::setVtable(tire, lbl_1_data_3B80);
  }
  return tire;
}

void PlayerBike_createTires(Kart::KartObjectLayout* self, void* handle) {
  u32 bspIndices[4] = { 0, 1, 2, 3 };

  for (s32 i = 0; i < self->mSettings->susCount; ++i) {
    if (i == 0 || i == 2) {
      Kart::KartWheel* tire =
          static_cast<u32>(self->mSettings->kartParam->stats->axleType) == Kart::AXLE_TYPE_QUACKER
              ? createQuackerFrontTire(self)
              : createBikeFrontTire(self);
      self->mAccessorData.mWheels[i] = tire;

      Kart::KartSus* sus = static_cast<Kart::KartSus*>(::operator new(0x94));
      if (sus != nullptr) {
        KartSus_ct(sus, self->mSettings);
        Kart::setVtable(sus, lbl_1_data_3A28);
      }
      self->mAccessorData.mSus[i] = sus;
    } else {
      Kart::KartWheel* tire = static_cast<Kart::KartWheel*>(::operator new(0xa0));
      if (tire != nullptr) {
        KartTire_ct(tire, self->mSettings, 2, 1);
        Kart::setVtable(tire, lbl_1_data_3B38);
      }
      self->mAccessorData.mWheels[i] = tire;

      Kart::KartSus* sus = static_cast<Kart::KartSus*>(::operator new(0x94));
      if (sus != nullptr) {
        KartSus_ct(sus, self->mSettings);
        Kart::setVtable(sus, lbl_1_data_39E0);
      }
      self->mAccessorData.mSus[i] = sus;
    }

    KartSus_init(self->mAccessorData.mSus[i], handle, i, 2, bspIndices[i]);
  }
}

void* KartWheelFront_destroy(void* self, s32 dtor) {
  return trivialDeletingDtor(self, dtor);
}

void* KartWheelBikeFront_destroy(void* self, s32 dtor) {
  return trivialDeletingDtor(self, dtor);
}

void* KartSus_destroy(void* self, s32 dtor) {
  return trivialDeletingDtor(self, dtor);
}

void KartPlayerBike_createSound(Kart::KartObjectLayout* self) {
  void* mem = ::operator new(0xfc);
  if (mem != nullptr) {
    mem = __ct__Q25Audio9KartActorFv(mem);
  }
  self->mAccessorData.mSnd = static_cast<Kart::KartSnd*>(mem);
  AudioKartActor_setActorType(static_cast<Kart::KartSnd*>(mem), 6);
}

static inline bool isOnlineGameMode(const System::RaceConfig* rc) {
  bool ret = false;
  if (rc->mRaceScenario.mSettings.mGameMode >= System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS &&
      rc->mRaceScenario.mSettings.mGameMode <= System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE) {
    ret = true;
  }
  return ret;
}

Kart::KartObjectLayout* Player_create(s32 playerIdx, System::VehicleId vehicle, System::CharacterId character, u32 isBike) {
  Kart::KartObjectProxy::InitList();
  initPlayerTypeTemporaries();

  bool online = false;
  System::RaceConfig* rc = System::RaceConfig::spInstance;
  if (rc->mRaceScenario.mSettings.mGameMode >= System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS &&
      rc->mRaceScenario.mSettings.mGameMode <= System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE) {
    online = true;
  }
  if (online) {
    System::RaceConfig::Player::Type pt = rc->mRaceScenario.mPlayers[playerIdx].mPlayerType;
    if (pt == System::RaceConfig::Player::TYPE_REAL_LOCAL) {
      Kart::isPlayerOnlineLocal = true;
    } else if (pt == System::RaceConfig::Player::TYPE_REAL_ONLINE) {
      Kart::isPlayerOnlineRemote = true;
    }
  }

  Kart::KartParam* param = new Kart::KartParam;
  KartDriverDispParams* kddp = get_kart_driver_disp_params(vehicle, character);
  param->bsp = getBsp(playerIdx);
  param->stats = computeStats(vehicle, character);

  Kart::KartObjectLayout* obj;
  if (isBike == 0) {
    obj = static_cast<Kart::KartObjectLayout*>(::operator new(sizeof(Kart::KartObjectLayout)));
    if (obj != nullptr) {
      obj = Player_construct(
          obj, playerIdx, vehicle, character, isBike, param, &lbl_1_data_37E8, kddp,
          getKartPartsDispParams(isBike, vehicle), getBikePartsDispParams(isBike, vehicle),
          getDriverDispParams(character));
    }
  } else {
    obj = static_cast<Kart::KartObjectLayout*>(::operator new(sizeof(Kart::KartObjectLayout)));
    if (obj != nullptr) {
      Player_construct(
          obj, playerIdx, vehicle, character, isBike, param, &lbl_1_data_37E8, kddp,
          getKartPartsDispParams(isBike, vehicle), getBikePartsDispParams(isBike, vehicle),
          getDriverDispParams(character));
      obj->vtable = lbl_1_data_3800;
    }
  }

  Player_init(obj);
  obj->mPhysicsEngine->copyPointers(obj->mAccessorData);
  Kart::KartObjectProxy::SetupInList(&obj->mAccessorData);
  initPartsPhysics(obj);
  return obj;
}

void Player_createModel(Kart::KartObjectLayout* self) {
  Kart::KartObjectProxy::InitList();
  Kart::KartModel* model;
  if (!PlayerPointers_isBike(self)) {
    void* mem = ::operator new(0x6e4);
    if (mem != nullptr) {
      mem = __ct__16DriverControllerFv(mem);
    }
    model = static_cast<Kart::KartModel*>(mem);
  } else {
    void* mem = ::operator new(0x6e4);
    if (mem != nullptr) {
      mem = __ct__20DriverControllerBikeFv(mem);
    }
    model = static_cast<Kart::KartModel*>(mem);
  }
  Kart::KartObjectProxy::SetupInList(&self->mAccessorData);
  PlayerModel_init(model);
  self->mModel = model;
  self->mAccessorData.mModel = model;
}

void* KartPlayerBike_destroy(Kart::KartObjectLayout* self, s32 dtor) {
  if (self != nullptr) {
    if (self != nullptr) {
      self->vtable = lbl_1_data_381C;
      self->kartSnd()->unlink();
    }
    if (dtor > 0) {
      ::operator delete(self);
    }
  }
  return self;
}

} // extern "C"

inline Kart::KartObjectGlobalVec::~KartObjectGlobalVec() {}
inline Kart::KartObjectGlobalParam::~KartObjectGlobalParam() {}
