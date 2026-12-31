// Function names and layouts informed by Kinoko (MIT, Copyright (c) 2024 Kinoko)
// and Pulsar (MIT, Copyright (c) 2023 MelgMKW) MarioKartWii/Kart/KartLink.hpp

#include "KartObjectProxy.hpp"
#include "camera/RaceCamera.hpp"
#include "egg/math/eggMatrix.hpp"
#include "host_system/SystemManager.hpp"
#include "kart/KartCollide.hpp"
#include "kart/KartModel.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartPart.hpp"
#include "kart/KartPhysics.hpp"
#include "kart/KartState.hpp"
#include "model/Light.hpp"
#include "model/ModelDirector.hpp"
#include "system/KPadController.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"
#include <rvl/mtx/mtx.h>
#include <stddef.h>

#include <kart/KartBody.hpp>
#include <kart/KartDynamics.hpp>
#include <kart/KartMove.hpp>
#include <kart/KartWheel.hpp>
#include <kart/KartWheelPhysics.hpp>

nw4r::ut::List Kart::KartObjectProxy::sList;
extern u32 bss_809c190c;
u32 bss_809c190c;

namespace Kart {

class KartAction : public KartObjectProxy {
public:
  virtual ~KartAction();
  virtual void setDamage(s32 dmg, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5); // 0x0c

  u8 _10[0x1c - 0x10];
  s32 mCurrentAction;    // 0x1c
  u8 _20[0x30 - 0x20];
  EGG::Vector3f mHitDepth; // 0x30
};

class KartAccessor_54 : public KartObjectProxy {
public:
  u8 _0c[0x14 - 0x0c];
  u32 mColor; // 0x14
};

class KartBlink : public KartObjectProxy {
public:
  u8 _0c[0x12 - 0x0c];
  u8 mAreModelsVisible; // 0x12
};

class KartAccessor_60 : public KartObjectProxy {
public:
  u8 _0c[0x34 - 0x0c];
  ModelDirector* mModel; // 0x34
};

class KartNetSenderFlags {
public:
  u8 _00[0x10];
  u32 mEventBits0; // 0x10
  u32 mEventBits1; // 0x14
};

class KartNetSender {
public:
  u8 _00[0x10];
  KartNetSenderFlags* mFlags; // 0x10
};

class KartNetReceiver {
public:
  u8 _00[0x64];
  void* mFlags; // 0x64
};

} // namespace Kart

namespace {

static inline void requestRumbleCond(Kart::KartObjectProxy* self, bool strong,
                                     int idNormal, int idStrong) {
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
      System::RaceConfig::Settings::CAMERA_MODE_REPLAY) {
    return;
  }
  if (self->kartState()->on(Kart::KART_FLAG_VANISH)) {
    return;
  }
  if (self->kartState()->on(Kart::KART_FLAG_BEFORE_RESPAWN)) {
    return;
  }
  // The compiler only picks the original registers when the index is a sum.
  s32 playerIdx = 0;
  playerIdx += self->kartSettings()->playerIdx;
  System::KPad* pad =
      System::RaceManager::spInstance->players[playerIdx]->kpadPlayer;
  int id = idNormal;
  if (strong) {
    id = idStrong;
  }
  pad->requestRumble(id, true, 1.0f);
}

static inline bool checkRumbleStateFlags(Kart::KartState* st) {
  bool ret = true;
  if ((st->field(1) & 0x102) == 0 && (st->field(2) & 0x020c6000) == 0) {
    ret = false;
  }
  return ret;
}

static inline bool checkProxyStateStep1(Kart::KartObjectProxy* self) {
  return (self->kartState()->field(1) & 0x102) != 0 ||
         (self->kartState()->field(2) & 0x020c6000) != 0;
}

static inline bool checkProxyStateStep2(Kart::KartObjectProxy* self) {
  return checkProxyStateStep1(self) ||
         (self->kartState()->field(0) & (1u << 4)) != 0;
}

static inline bool checkProxyStateStep3(Kart::KartObjectProxy* self) {
  return checkProxyStateStep2(self) ||
         (self->kartState()->field(4) & (1u << 7)) != 0;
}

static inline bool checkProxyStateStep4(Kart::KartObjectProxy* self) {
  return checkProxyStateStep3(self) ||
         (self->kartState()->field(1) & 0x80000019) != 0;
}

} // namespace

extern "C" {
bool isMii(System::CharacterId character);
void CharacterActor_playCharacterSoundConditional(void* actor, s32 type);
void KartKiller_toggleVisible(void* obj, bool visible);
void PlayerSub14_setAffectedByPOW(void* action, bool flag);
void KartStarAnmMgr_activate(void* obj);
void KartStarAnmMgr_update(void* obj);
void KartStarAnmMgr_reset(void* obj);
void fn_1_5C694(void* body, s32 animation, bool force, bool blend);
void fn_1_5C7A8(void* body, s32 arg0, u32 arg1, u32 arg2, u32 arg3);
void fn_1_7D0C8(void* sender, u32 arg1, u32 arg2);
void Light_init(void* light, u32 arg, bool flag);
void fn_1_5B954(void* obj, const u8* color);
void KartObjectProxy_toggleVisible(Kart::KartObjectProxy* proxy, bool, bool, bool, bool);
}

namespace Kart {

void KartObjectProxy::InitList() {
  List_Init(&sList, offsetof(KartObjectProxy, mNode));
}

void KartObjectProxy::SetupInList(KartAccessor* accessor) {
  KartObjectProxy* component = nullptr;
  while ((component = (KartObjectProxy*)List_GetNext(&sList, component))) {
    component->mAccessor = accessor;
  }
}

KartObjectProxy::KartObjectProxy() : mAccessor(nullptr) {
  List_Append(&sList, this);
}

} // namespace Kart

extern "C" void setupSingle(Kart::KartObjectProxy* self, s32 idx) {
  Kart::KartObject* obj = Kart::KartObjectManager::spInstance->getObject(idx);
  self->setAccessor(obj->accessor());
}

namespace Kart {

const EGG::Vector3f& KartObjectProxy::getPos() const {
  return kartDynamics()->pos;
}

} // namespace Kart

extern "C" const EGG::Vector3f* PlayerPointers_getPlayerPhysicsHolderPosition(
    const Kart::KartObjectProxy* self) {
  return &self->kartPhysics()->pos;
}

namespace Kart {

void KartObjectProxy::setPos(const EGG::Vector3f& pos) {
  kartDynamics()->pos = pos;
}

const EGG::Matrix34f& KartObjectProxy::getPose() const {
  return kartPhysics()->pose;
}

const EGG::Matrix34f& KartObjectProxy::getBodyRot() const {
  return kartBody()->getTransfoMtx();
}

void KartObjectProxy::setRot(EGG::Quatf rot) {
  KartDynamics* dynamics = kartDynamics();
  dynamics->mainRot = dynamics->fullRot = rot;
}

u16 KartObjectProxy::getSuspCount() { return kartSettings()->susCount; }
u16 KartObjectProxy::getWheelCount() { return kartSettings()->wheelCount; }
float KartObjectProxy::getWheelCountRecip() {
  return kartSettings()->wheelCountRecip;
}
float KartObjectProxy::getWheelCountPlusOneRecip() {
  return kartSettings()->wheelCountPlusOneRecip;
}

const EGG::Vector3f& KartObjectProxy::getWheelPos(u32 wheelIdx) {
  return kartWheel(wheelIdx)->getPhysics()->wheelPos;
}

bool KartObjectProxy::wheelIdxHasFloorCollision(u32 wheelIdx) {
  return kartWheel(wheelIdx)->getPhysics()->hasFloorCollision();
}

} // namespace Kart

extern "C" void KartObjectProxy_setBody0x94(Kart::KartObjectProxy* self, f32 val) {
  self->kartBody()->setAngle(val);
}

extern "C" void KartObjectProxy_setBodyHandleDistance(Kart::KartObjectProxy* self, f32 val) {
  self->kartBody()->setHandleAngle(val);
}

namespace Kart {

void KartObjectProxy::setStartBoostIdx(s32 idx) {
  kartState()->setStartBoostIdx(idx);
}

} // namespace Kart

extern "C" const EGG::Vector3f* KartObjectProxy_getWheelSpeed(Kart::KartObjectProxy* self,
                                           u32 wheelIdx) {
  return &self->kartWheel(wheelIdx)->getPhysics()->wheelEdgePos;
}

namespace Kart {

KartPhysics* KartObjectProxy::kartPhysics() {
  return mAccessor->mBody->getPhysics();
}

const KartPhysics* KartObjectProxy::kartPhysics() const {
  return mAccessor->mBody->getPhysics();
}

KartDynamics* KartObjectProxy::kartDynamics() {
  return mAccessor->mBody->getPhysics()->mpDynamics;
}

const KartDynamics* KartObjectProxy::kartDynamics() const {
  return mAccessor->mBody->getPhysics()->mpDynamics;
}

KartInput& KartObjectProxy::getInput() const {
  return *reinterpret_cast<KartInput*>(
      System::RaceManager::spInstance->players[kartSettings()->playerIdx]
          ->kpadPlayer);
}

} // namespace Kart

extern "C" {

void fn_1_80068(Kart::KartObjectProxy* self, int id, bool replace,
                f32 strength) {
  0.0f; // matches 0.0f at .rodata + 0x00 before 1.0f
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
      System::RaceConfig::Settings::CAMERA_MODE_REPLAY) {
    return;
  }
  if (self->kartState()->on(Kart::KART_FLAG_VANISH)) {
    return;
  }
  if (self->kartState()->on(Kart::KART_FLAG_BEFORE_RESPAWN)) {
    return;
  }
  System::RaceManager::spInstance->players[self->kartSettings()->playerIdx]
      ->kpadPlayer->requestRumble(id, replace, strength);
}

void fn_1_800C4(Kart::KartObjectProxy* self, bool strong) {
  if (self->kartState()->on(Kart::KART_FLAG_THUNDER_CLOUD)) {
    requestRumbleCond(self, strong, 0x19, 0x1a);
  } else if (self->kartState()->on(Kart::KART_FLAG_MEGA)) {
    requestRumbleCond(self, strong, 0x1d, 0x1e);
  }
}

void fn_1_801BC(Kart::KartObjectProxy* self) {
  if (self->kartState()->on(Kart::KART_FLAG_THUNDER_CLOUD)) {
    fn_1_80068(self, 0x19, true, 1.0f);
  } else if (self->kartState()->on(Kart::KART_FLAG_MEGA)) {
    fn_1_80068(self, 0x1d, true, 1.0f);
  }
}

} // extern "C"

namespace Kart {

bool KartObjectProxy::isLocal() { return kartState()->on(KART_FLAG_LOCAL); }

bool KartObjectProxy::isCpu() const { return kartState()->on(KART_FLAG_CPU); }

bool KartObjectProxy::isGhost() { return kartState()->on(KART_FLAG_GHOST); }

} // namespace Kart

extern "C" bool PlayerModel_isMii(const Kart::KartObjectProxy* self) {
  return isMii(self->kartSettings()->character);
}

namespace Kart {

KartBody* KartObjectProxy::kartBody() { return mAccessor->mBody; }

const KartBody* KartObjectProxy::kartBody() const { return mAccessor->mBody; }

KartSus* KartObjectProxy::kartSus(s32 idx) { return mAccessor->mSus[idx]; }

const KartSus* KartObjectProxy::kartSus(s32 idx) const {
  return mAccessor->mSus[idx];
}

KartWheel* KartObjectProxy::kartWheel(s32 idx) {
  return mAccessor->mWheels[idx];
}

const KartWheel* KartObjectProxy::kartWheel(s32 idx) const {
  return mAccessor->mWheels[idx];
}

KartSusPhysics* KartObjectProxy::kartSusPhysics(s32 idx) {
  return kartSus(idx)->getPhysics();
}

const KartSusPhysics* KartObjectProxy::kartSusPhysics(s32 idx) const {
  return kartSus(idx)->getPhysics();
}

KartWheelPhysics* KartObjectProxy::kartWheelPhysics(s32 idx) {
  return mAccessor->mWheels[idx]->getPhysics();
}

const KartWheelPhysics* KartObjectProxy::kartWheelPhysics(s32 idx) const {
  return mAccessor->mWheels[idx]->getPhysics();
}

KartPhysicsEngine* KartObjectProxy::kartPhysicsEngine() {
  return mAccessor->mPhysicsEngine;
}

const KartPhysicsEngine* KartObjectProxy::kartPhysicsEngine() const {
  return mAccessor->mPhysicsEngine;
}

KartMove* KartObjectProxy::kartMove() { return mAccessor->mMove; }

const KartMove* KartObjectProxy::kartMove() const { return mAccessor->mMove; }

KartSnd* KartObjectProxy::kartSnd() { return mAccessor->mSnd; }

} // namespace Kart

extern "C" {

void* KartObjectProxy_getCharacterActor(Kart::KartObjectProxy* self) {
  return self->accessor()->mModel->mCharacterActor;
}

void KartObjectProxy_playCharacterSound(Kart::KartObjectProxy* self, s32 type) {
  CharacterActor_playCharacterSoundConditional(
      self->accessor()->mModel->mCharacterActor, type);
}

} // extern "C"

namespace Kart {

KartAccessor_34* KartObjectProxy::kartAccessor_34() { return mAccessor->m_34; }

MaybeShadow* KartObjectProxy::maybeShadow() { return mAccessor->mMaybeShadow; }

HitboxGroup* KartObjectProxy::hitboxGroup() {
  return kartBody()->getPhysics()->mpHitboxGroup;
}

const HitboxGroup* KartObjectProxy::hitboxGroup() const {
  return kartBody()->getPhysics()->mpHitboxGroup;
}

const HitboxGroup* KartObjectProxy::wheelHitbox(s32 wheelIdx) const {
  return kartWheel(wheelIdx)->getPhysics()->getHitbox();
}

const KartCollisionInfo* KartObjectProxy::bodyColInfo() const {
  return &hitboxGroup()->getKartCollisionInfo();
}

const KartCollisionInfo* KartObjectProxy::wheelColInfo(s32 idx) const {
  return &kartWheel(idx)->getPhysics()->getKartCollisionInfo();
}

KartCollide* KartObjectProxy::kartCollide() { return mAccessor->mCollide; }

const KartCollide* KartObjectProxy::kartCollide() const {
  return mAccessor->mCollide;
}

KartParam* KartObjectProxy::kartParam() const {
  return mAccessor->kartSettings->kartParam;
}
KartStats* KartObjectProxy::kartStats() const {
  return mAccessor->kartSettings->kartParam->stats;
}
BSP* KartObjectProxy::bsp() const {
  return mAccessor->kartSettings->kartParam->bsp;
}
BspHitbox* KartObjectProxy::bspHitboxes() const {
  return mAccessor->kartSettings->kartParam->bsp->hitboxes;
}
BspWheel* KartObjectProxy::bspWheel(s32 idx) const {
  return &mAccessor->kartSettings->kartParam->bsp->wheels[idx];
}

} // namespace Kart

extern "C" {

void* KartObjectProxy_getValues0x18(const Kart::KartObjectProxy* self) {
  return self->kartSettings()->_18;
}

KartDriverDispParams* PlayerPointers_getKartDriverDispParams(
    const Kart::KartObjectProxy* self) {
  return self->kartSettings()->kartDriverDispParams;
}

const void* KartObjectProxy_getRotatingItemsParams(const Kart::KartObjectProxy* self) {
  return &self->kartStats()->rotatingItemParams;
}

KartPartsDispParams* various_stuff_get_kart_parts_disp_params(
    const Kart::KartObjectProxy* self) {
  return self->kartSettings()->kartPartsDispParams;
}

BikePartsDispParams* various_stuff_get_bike_parts_disp_params(
    const Kart::KartObjectProxy* self) {
  return self->kartSettings()->bikePartsDispParams;
}

const void* KartObjectProxy_getExhaustParticleSet2(const Kart::KartObjectProxy* self) {
  const Kart::KartSettings* s = self->kartSettings();
  if (s->isBike == 0) {
    return s->kartPartsDispParams->exhaustParticles;
  }
  return s->bikePartsDispParams->exhaustParticles;
}

const void* KartObjectProxy_getExhaustParticleSet(const Kart::KartObjectProxy* self, s32 idx) {
  const Kart::KartSettings* s = self->kartSettings();
  const ExhaustParticleSet* base;
  if (s->isBike == 0) {
    base = s->kartPartsDispParams->exhaustParticles;
  } else {
    base = s->bikePartsDispParams->exhaustParticles;
  }
  return &base[idx];
}

const void* KartObjectProxy_getBalloonsPosition(const Kart::KartObjectProxy* self) {
  const Kart::KartSettings* s = self->kartSettings();
  if (s->isBike == 0) {
    return &s->kartPartsDispParams->balloonsYZPos;
  }
  return &s->bikePartsDispParams->balloonsYZPos;
}

DriverDispParams* KartObjectProxy_getDriverDispEntry(const Kart::KartObjectProxy* self) {
  return self->kartSettings()->driverDispParams;
}

f32 KartObjectProxy_getCameraVerticalDistance(const Kart::KartObjectProxy* self) {
  const Kart::KartSettings* s = self->kartSettings();
  if (s->isBike == 0) {
    return s->kartPartsDispParams->cameraYDist;
  }
  return s->bikePartsDispParams->cameraYDist;
}

} // extern "C"

namespace Kart {

s32 KartObjectProxy::getHopStickX() { return kartMove()->hopStickX(); }

s32 KartObjectProxy::getAppliedHopStickX() {
  return kartMove()->getAppliedHopStickX();
}

} // namespace Kart

extern "C" {

u32 PlayerPointers_getVehicleType(const Kart::KartObjectProxy* self) {
  return self->kartStats()->driftType;
}

u32 KartObjectProxy_getStatsWheelCount(const Kart::KartObjectProxy* self) {
  return self->kartStats()->axleType;
}

} // extern "C"

namespace Kart {

KartModel* KartObjectProxy::kartModel() { return mAccessor->mModel; }

} // namespace Kart

extern "C" f32 KartObjectProxy_getTriggersCollisionRadius(const Kart::KartObjectProxy* self) {
  return self->kartCollide()->boundingRadius;
}

namespace Kart {

u8 KartObjectProxy::getPlayerIdx() const { return kartSettings()->playerIdx; }

} // namespace Kart

extern "C" {

u32 PlayerPointers_isBike(const Kart::KartObjectProxy* self) {
  return self->kartSettings()->isBike;
}

System::VehicleId PlayerPointers_getVehicle(const Kart::KartObjectProxy* self) {
  return self->kartSettings()->vehicle;
}

void KartObjectProxy_toggleKartVisible(Kart::KartObjectProxy* self, bool visible) {
  KartObjectProxy_toggleVisible(self, visible, false, false, false);
}

void KartObjectProxy_toggleVisible(Kart::KartObjectProxy* self, bool isKartVisible,
                bool isBillVisible, bool evenIfVanished, bool isDriverVisible) {
  Kart::KartAccessor* acc = self->accessor();
  if (acc->mKartState->on(Kart::KART_FLAG_VANISH) && !evenIfVanished) {
    return;
  }

  acc->mBody->setVisible(isKartVisible);

  for (s32 i = 0; i < self->getSuspCount(); i++) {
    self->kartSus(i)->setVisible(isKartVisible);
  }

  for (s32 i = 0; i < self->getWheelCount(); i++) {
    self->kartWheel(i)->setVisible(isKartVisible);
  }

  reinterpret_cast<ModelDirector*>(self->maybeShadow())->setVisible(isKartVisible);

  if (isDriverVisible) {
    for (s32 i = 0; i < self->kartModel()->mModelCount; i++) {
      self->kartModel()->mModels[i]->setDraw(isKartVisible);
    }
  } else {
    for (s32 i = 0; i < self->kartModel()->mModelCount; i++) {
      self->kartModel()->mModels[i]->setVisible(isKartVisible);
    }
  }

  KartKiller_toggleVisible(self->kartAccessor_60(), isBillVisible);
}

} // extern "C"

namespace Kart {

void KartObjectProxy::getBodyForward(EGG::Vector3f& out) {
  const EGG::Matrix34f& pose = kartPhysics()->pose;
  out.x = pose.mtx[0][0];
  out.y = pose.mtx[1][0];
  out.z = pose.mtx[2][0];
}

} // namespace Kart

extern "C" {

void KartObjectProxy_getBodyMatCol1_80590C6C(const Kart::KartObjectProxy* self, EGG::Vector3f& out) {
  const EGG::Matrix34f& pose = self->kartPhysics()->pose;
  out.x = pose.mtx[0][1];
  out.y = pose.mtx[1][1];
  out.z = pose.mtx[2][1];
}

void PlayerPointers_getBodyFront(Kart::KartObjectProxy* self,
                                 EGG::Vector3f* out) {
  const EGG::Matrix34f& pose = self->kartPhysics()->pose;
  out->x = pose.mtx[0][2];
  out->y = pose.mtx[1][2];
  out->z = pose.mtx[2][2];
}

const EGG::Vector3f* KartObjectProxy_getBodyMatCol0(const Kart::KartObjectProxy* self) {
  return &self->kartPhysics()->xAxis;
}

const EGG::Vector3f* KartObjectProxy_getBodyMatCol1_80590CD0(const Kart::KartObjectProxy* self) {
  return &self->kartPhysics()->yAxis;
}

const EGG::Vector3f* PlayerPointers_getMalCol2(
    const Kart::KartObjectProxy* self) {
  return &self->kartPhysics()->zAxis;
}

} // extern "C"

namespace Kart {

f32 KartObjectProxy::getVehicleSpeed() { return kartMove()->speed(); }

} // namespace Kart

extern "C" EGG::Vector3f* playerPointers_getSpeed(Kart::KartObjectProxy* self) {
  return &self->kartDynamics()->speed;
}

namespace Kart {

KartAction* KartObjectProxy::kartAction() { return mAccessor->mAction; }

const KartAction* KartObjectProxy::kartAction() const {
  return mAccessor->mAction;
}

} // namespace Kart

extern "C" {

void fn_1_80984(Kart::KartObjectProxy* self, const EGG::Vector3f& vec) {
  self->kartAction()->mHitDepth = vec;
}

void KartObjectProxy_setDamageType(Kart::KartObjectProxy* self, s32 damageType) {
  self->kartAction()->setDamage(damageType, 0, 0, 0, 12, 0);
}

void KartObjectProxy_setAffectedByPOW(Kart::KartObjectProxy* self, bool affected) {
  PlayerSub14_setAffectedByPOW(self->kartAction(), affected);
}

} // extern "C"

namespace Kart {

void KartObjectProxy::empty(s16 arg) { kartMove()->empty(arg); }

} // namespace Kart

extern "C" s32 KartObjectProxy_getCurDamageType(const Kart::KartObjectProxy* self) {
  return self->kartAction()->mCurrentAction;
}

namespace Kart {

void KartObjectProxy::clearBoost() { kartMove()->clearBoost(); }

f32 KartObjectProxy::getSpeedRatioCapped() {
  return kartMove()->speedRatioCapped();
}

f32 KartObjectProxy::getSpeedRatio() { return kartMove()->speedRatio(); }

bool KartObjectProxy::hasCamera() { return mAccessor->mCamera; }

void KartObjectProxy::setCamera(KartCamera* camera) {
  mAccessor->mCamera = camera;
}

} // namespace Kart

extern "C" {

s32 KartObjectProxy_getScreenIdx(const Kart::KartObjectProxy* self) {
  RaceCamera* cam = reinterpret_cast<RaceCamera*>(self->accessor()->mCamera);
  if (cam != nullptr) {
    return cam->mScreen->mIdx;
  }
  return -1;
}

void fn_1_80A74(Kart::KartObjectProxy* self) {
  RaceCamera* cam = reinterpret_cast<RaceCamera*>(self->accessor()->mCamera);
  if (cam != nullptr) {
    cam->reset();
  }
}

void fn_1_80A8C(Kart::KartObjectProxy* self, f32 strength) {
  RaceCamera* cam = reinterpret_cast<RaceCamera*>(self->accessor()->mCamera);
  if (cam != nullptr) {
    cam->startBoost(strength);
  }
}

void fn_1_80AA4(Kart::KartObjectProxy* self) {
  RaceCamera* cam = reinterpret_cast<RaceCamera*>(self->accessor()->mCamera);
  if (cam != nullptr) {
    cam->endBoost();
  }
}

void fn_1_80ABC(Kart::KartObjectProxy* self) {
  RaceCamera* cam = reinterpret_cast<RaceCamera*>(self->accessor()->mCamera);
  if (cam != nullptr) {
    cam->startExplosion();
  }
}

} // extern "C"

namespace Kart {

void KartObjectProxy::empty() {}

} // namespace Kart

extern "C" {

void fn_1_80AD8(Kart::KartObjectProxy* self) {
  RaceCamera* cam = reinterpret_cast<RaceCamera*>(self->accessor()->mCamera);
  if (cam != nullptr) {
    cam->endExplosion();
  }
}

void fn_1_80AF0(Kart::KartObjectProxy* self) {
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId ==
      0x0d) {
    RaceCamera* cam = reinterpret_cast<RaceCamera*>(self->accessor()->mCamera);
    if (cam != nullptr) {
      cam->mFlags |= RaceCamera::FLAG_FOLLOW_TARGET;
    }
  }
}

void KartObjectProxy_stopCloseCamera(Kart::KartObjectProxy* self) {
  RaceCamera* cam = reinterpret_cast<RaceCamera*>(self->accessor()->mCamera);
  if (cam != nullptr) {
    cam->mFlags &= ~RaceCamera::FLAG_FOLLOW_TARGET;
  }
}

void KartObjectProxy_setCamera(Kart::KartObjectProxy* self) {
  RaceCamera* cam = reinterpret_cast<RaceCamera*>(self->accessor()->mCamera);
  if (cam != nullptr) {
    cam->mFlags |= RaceCamera::FLAG_FIXED;
  }
}

void KartObjectProxy_stopCameraMovAndRotation(Kart::KartObjectProxy* self) {
  RaceCamera* cam = reinterpret_cast<RaceCamera*>(self->accessor()->mCamera);
  if (cam != nullptr) {
    cam->mFlags |= RaceCamera::FLAG_FIXED | RaceCamera::FLAG_FIXED_TARGET;
  }
}

void fn_1_80B84(Kart::KartObjectProxy* self) {
  RaceCamera* cam = reinterpret_cast<RaceCamera*>(self->accessor()->mCamera);
  if (cam != nullptr) {
    cam->mFlags |= RaceCamera::FLAG_FIXED | RaceCamera::FLAG_100;
  }
}

void fn_1_80BA4(Kart::KartObjectProxy* self) {
  RaceCamera* cam = reinterpret_cast<RaceCamera*>(self->accessor()->mCamera);
  if (cam != nullptr) {
    cam->startRespawn();
  }
}

void KartObjectProxy_updateCameraOnOOBHit(Kart::KartObjectProxy* self) {
  RaceCamera* cam = reinterpret_cast<RaceCamera*>(self->accessor()->mCamera);
  if (cam != nullptr) {
    cam->mFlags |= RaceCamera::FLAG_400;
  }
}

void KartObjectProxy_activateStarAnm(Kart::KartObjectProxy* self) {
  KartStarAnmMgr_activate(self->accessor()->m_54);
}

void fn_1_80BE8(Kart::KartObjectProxy* self, u8 idx) {
  RaceCamera* cam = reinterpret_cast<RaceCamera*>(self->accessor()->mCamera);
  if (cam != nullptr) {
    s32 a[3] = {3, 4, 5};
    s32 b[3] = {37, 38, 20};
    cam->startShake(a[idx], b[idx], 1.0f);
  }
}

void KartObjectProxy_updateStarAnm(Kart::KartObjectProxy* self) {
  KartStarAnmMgr_update(self->accessor()->m_54);
}

void KartObjectProxy_stopStarAnm(Kart::KartObjectProxy* self) {
  KartStarAnmMgr_reset(self->accessor()->m_54);
}

void fn_1_80C90(Kart::KartObjectProxy* self, s32 animation, bool force, bool blend) {
  fn_1_5C694(self->accessor()->mBody, animation, force, blend);
}

void fn_1_80C9C(Kart::KartObjectProxy* self, u32 a, u32 b, u32 c) {
  fn_1_5C7A8(self->accessor()->mBody, 9, a, b, c);
}

} // extern "C"

namespace Kart {

KartAccessor_54* KartObjectProxy::kartAccessor_54() { return mAccessor->m_54; }

} // namespace Kart

extern "C" u32 KartObjectProxy_getStarColor(const Kart::KartObjectProxy* self) {
  return self->accessor()->m_54->mColor;
}

namespace Kart {

KartBlink* KartObjectProxy::kartBlink() { return mAccessor->mBlink; }

const KartBlink* KartObjectProxy::kartBlink() const {
  return mAccessor->mBlink;
}

KartAccessor_5c* KartObjectProxy::kartAccessor_5c() { return mAccessor->m_5c; }

f32 KartObjectProxy::getBaseSpeed() { return kartMove()->baseSpeed(); }

KartEnemy* KartObjectProxy::kartEnemy() { return mAccessor->mEnemy; }

} // namespace Kart

extern "C" {

u32 KartObjectProxy_getBodyClosestFloorFlags(const Kart::KartObjectProxy* self) {
  return self->bodyColInfo()->floorKclTypeMask;
}

s32 KartObjectProxy_getBodyClosestFloorSettings(const Kart::KartObjectProxy* self) {
  return self->bodyColInfo()->floorKclVariant;
}

bool KartObjectProxy_isWheelHittingWall(const Kart::KartObjectProxy* self, s32 wheelIdx) {
  return (self->kartWheel(wheelIdx)->getPhysics()->getKartCollisionInfo().flags &
          COL_FLAG_FLOOR) != 0;
}

u32 KartObjectProxy_getClosestFloorKCLFlags(const Kart::KartObjectProxy* self, s32 wheelIdx) {
  return self->kartWheel(wheelIdx)
      ->getPhysics()
      ->getKartCollisionInfo()
      .floorKclTypeMask;
}

s32 KartObjectProxy_getClosestFloorKCLSettingss(const Kart::KartObjectProxy* self, s32 wheelIdx) {
  return self->kartWheel(wheelIdx)
      ->getPhysics()
      ->getKartCollisionInfo()
      .floorKclVariant;
}

u32 KartObjectProxy_getBodyKCLIntensity(const Kart::KartObjectProxy* self) {
  return self->bodyColInfo()->wallKclType;
}

s32 fn_1_80E0C(const Kart::KartObjectProxy* self) {
  return self->bodyColInfo()->wallKclVariant;
}

} // extern "C"

namespace Kart {

s16 KartObjectProxy::getDriftState() { return kartMove()->driftState(); }

s16 KartObjectProxy::getMtCharge() { return kartMove()->mtCharge(); }

s16 KartObjectProxy::getSmtCharge() { return kartMove()->smtCharge(); }

s16 KartObjectProxy::getMaxMtCharge() { return kartMove()->getMaxMtCharge(); }

s16 KartObjectProxy::getMaxSmtCharge() { return kartMove()->getMaxSmtCharge(); }

} // namespace Kart

extern "C" {

void KartObjectProxy_translateBody(Kart::KartObjectProxy* self, const EGG::Vector3f& delta) {
  self->kartDynamics()->pos += delta;
}

bool fn_1_80EB0(Kart::KartObjectProxy* self) {
  return checkProxyStateStep4(self) ||
         (self->kartState()->field(2) & 0x0a008000) != 0;
}

bool KartObjectProxy_isRespawning(Kart::KartObjectProxy* self) {
  Kart::KartState* st = self->kartState();
  bool ret = true;
  if (!st->on(Kart::KART_FLAG_TRIGGER_RESPAWN) &&
      (st->field(2) & 0x00086000) == 0) {
    ret = false;
  }
  return ret;
}

bool fn_1_80F90(Kart::KartObjectProxy* self) {
  return checkRumbleStateFlags(self->kartState());
}

bool fn_1_80FC4(Kart::KartObjectProxy* self) {
  Kart::KartState* st = self->kartState();
  bool ret = true;
  if (!st->on(Kart::KART_FLAG_TRIGGER_RESPAWN) &&
      (st->field(2) & 0x00086000) == 0) {
    ret = false;
  }
  return ret;
}

f32 fn_1_80FF4(const Kart::KartObjectProxy* self) {
  f32 h = 100.0f * self->kartMove()->scale().y;
  const EGG::Matrix34f& pose = self->kartPhysics()->pose;
  f32 upX = pose.mtx[0][1];
  f32 upY = pose.mtx[1][1];
  f32 upZ = pose.mtx[2][1];
  EGG::Vector3f up;
  up.x = upX;
  up.y = upY;
  up.z = upZ;
  return up.y * h + self->kartDynamics()->pos.y;
}

} // extern "C"

namespace Kart {

bool KartObjectProxy::isDrivingIdle() {
  return kartMove()->drivingDirection() == KartMove::DRIVING_DIRECTION_IDLE;
}

s16 KartObjectProxy::getBackwardsAllowCounter() {
  return kartMove()->backwardsAllowCounter();
}

KartAccessor_44* KartObjectProxy::kartAccessor_44() { return mAccessor->m_44; }

KartAccessor_48* KartObjectProxy::kartAccessor_48() { return mAccessor->m_48; }

KartNetSender* KartObjectProxy::kartNetSender() { return mAccessor->mSender; }

KartNetReceiver* KartObjectProxy::kartNetReceiver() {
  return mAccessor->mReceiver;
}

} // namespace Kart

extern "C" {

void* PlayerPointers_getRacedataFactoryFlags(
    const Kart::KartObjectProxy* self) {
  return self->accessor()->mSender->mFlags;
}

void* fn_1_810B4(const Kart::KartObjectProxy* self) {
  return self->accessor()->mReceiver->mFlags;
}

} // extern "C"

namespace Kart {

void KartObjectProxy::setScale(const EGG::Vector3f& scale) {
  kartMove()->setScale(scale);
}

const EGG::Vector3f& KartObjectProxy::getScale() { return kartMove()->scale(); }

} // namespace Kart

extern "C" {

bool KartObjectProxy_isWheelieing(Kart::KartObjectProxy* self) {
  return self->kartMove()->canWheelie();
}

f32 KartObjectProxy_getStartBoostCharge(const Kart::KartObjectProxy* self) {
  return *reinterpret_cast<const f32*>(
      reinterpret_cast<const u8*>(self->kartState()) + 0x9c);
}

} // extern "C"

namespace Kart {

bool KartObjectProxy::inRespawn() {
  return kartMove()->respawnTimer() > 0 || kartMove()->someTimer() > 0;
}

BoxColUnit* KartObjectProxy::kartEntity() { return mAccessor->mEntity; }

KartAccessor_50* KartObjectProxy::kartAccessor_50() { return mAccessor->m_50; }

} // namespace Kart

extern "C" {

void KartObjectProxy_callOnAllPartsFunc(Kart::KartObjectProxy* self, void (*func)(void*)) {
  func(self->kartBody());
  for (s32 i = 0; i < self->getSuspCount(); i++) {
    func(self->kartSus(i));
  }
  for (s32 i = 0; i < self->getWheelCount(); i++) {
    func(self->kartWheel(i));
  }
}

u8 KartObjectProxy_areKartModelsVisible(const Kart::KartObjectProxy* self) {
  return self->kartBlink()->mAreModelsVisible;
}

} // extern "C"

namespace Kart {

KartAccessor_60* KartObjectProxy::kartAccessor_60() { return mAccessor->m_60; }

} // namespace Kart

extern "C" void KartObjectProxy_getBillViewMtx(Kart::KartObjectProxy* self, Mtx dst) {
  self->kartAccessor_60()->mModel->mCurScnMdl->getMtx(
      *reinterpret_cast<EGG::Matrix34f*>(dst));
}

namespace Kart {

bool KartObjectProxy::isSomeMoveFlagActive() {
  return kartMove()->flags() & 1 << 2;
}

} // namespace Kart

extern "C" void PlayerPointers_resetInertia(Kart::KartObjectProxy* self,
                                            const EGG::Vector3f& scale) {
  const EGG::Vector3f& c0src = self->bsp()->cuboids[0];
  EGG::Vector3f c0;
  c0.x = c0src.x * scale.x;
  c0.y = c0src.y * scale.y;
  c0.z = c0src.z * scale.z;
  const EGG::Vector3f& c1src = self->bsp()->cuboids[1];
  EGG::Vector3f c1;
  c1.x = c1src.x * scale.x;
  c1.y = c1src.y * scale.y;
  c1.z = c1src.z * scale.z;
  self->kartDynamics()->setInertia(c0, c1);
}

namespace Kart {

void KartObjectProxy::shouldVanishPlayer(bool vanish) {
  KartObjectProxy_toggleVisible(this, !vanish, false, true, false);
  KartState* state = kartState();
  if (vanish) {
    state->set(KART_FLAG_VANISH);
  } else {
    state->reset(KART_FLAG_VANISH);
  }
}

} // namespace Kart

extern "C" {

void fn_1_813D0(Kart::KartObjectProxy* self, s32 state) {
  if (self->accessor()->mCamera != nullptr) {
    self->kartState()->startWipe(state);
  }
}

} // extern "C"

namespace Kart {

s32 KartObject::getOobWipeState() const {
  return *reinterpret_cast<const s32*>(
      reinterpret_cast<const u8*>(kartState()) + 0x90);
}

} // namespace Kart

extern "C" {

f32 fn_1_813FC(const Kart::KartObjectProxy* self) {
  return *reinterpret_cast<const f32*>(
      reinterpret_cast<const u8*>(self->kartState()) + 0x98);
}

void fn_1_8140C(Kart::KartObjectProxy* self, s32 bit) {
  if (self->kartState()->on(Kart::KART_FLAG_ONLINE_LOCAL)) {
    self->accessor()->mSender->mFlags->mEventBits0 ^= (1u << bit);
  }
}

void fn_1_81440(Kart::KartObjectProxy* self, s32 bit) {
  if (self->kartState()->on(Kart::KART_FLAG_ONLINE_LOCAL)) {
    self->accessor()->mSender->mFlags->mEventBits1 ^= (1u << bit);
  }
}

void fn_1_81474(Kart::KartObjectProxy* self, u32 arg1, u32 arg2) {
  if (self->kartState()->on(Kart::KART_FLAG_ONLINE_LOCAL)) {
    fn_1_7D0C8(self->accessor()->mSender->mFlags, arg1, arg2);
  }
}

void fn_1_81498(Kart::KartObjectProxy* self) {
  Kart::GpStats* gpStats = self->kartSettings()->gpStats;
  if (gpStats != nullptr) {
    Kart::KartState* st = self->kartState();
    if (st->on(Kart::KART_FLAG_OVER_ZIPPER)) {
      return;
    }
    if (st->on(Kart::KART_FLAG_ZIPPER_BOOST)) {
      if (*reinterpret_cast<const s16*>(
              reinterpret_cast<const u8*>(self->kartMove()) + 0x12c) < 3) {
        return;
      }
    }
    gpStats->unk_0c += 1;
  }
}

void fn_1_814E4(Kart::KartObjectProxy* self, u16 delta) {
  Kart::GpStats* gpStats = self->kartSettings()->gpStats;
  if (gpStats != nullptr) {
    gpStats->unk_18 += delta;
  }
}

} // extern "C"

namespace Kart {

void KartObjectProxy::incItemHitCount() {
  RaceStats* raceStats = kartSettings()->raceStats;
  if (raceStats != nullptr) {
    raceStats->itemsHitCount += 1;
  }
}

} // namespace Kart

extern "C" void KartObjectProxy_incrementItemsCollisionCount(Kart::KartObjectProxy* self) {
  Kart::RaceStats* raceStats = self->kartSettings()->raceStats;
  if (raceStats != nullptr) {
    raceStats->itemsCollisionCount += 1;
  }
}

namespace Kart {

const KartHalfPipe* KartObjectProxy::kartHalfPipe() {
  return kartMove()->kartHalfPipe();
}

const KartJump* KartObjectProxy::kartJump() { return kartMove()->kartJump(); }

} // namespace Kart

extern "C" {

void KartObjectProxy_initLights(Kart::KartObjectProxy* self, u32 arg) {
  Light_init(self->accessor()->m_44, arg, true);
  Light_init(self->accessor()->m_48, arg, true);
}

void KartObjectProxy_setLightObjIdx(Kart::KartObjectProxy* self, u8 val) {
  reinterpret_cast<Light*>(self->accessor()->m_44)->mShade = val;
  reinterpret_cast<Light*>(self->accessor()->m_48)->mShade = val;
}

void fn_1_815E4(Kart::KartObjectProxy* self) {
  u8 color[4] = {0xc8, 0xc8, 0xc8, 0xff};
  fn_1_5B954(self->accessor()->m_54, color);
}

void fn_1_81634(Kart::KartObjectProxy* self) {
  0.0; // matches trailing 8-byte 0.0 in .rodata (+0x28..0x30)
  KartStarAnmMgr_reset(self->accessor()->m_54);
}

} // extern "C"
