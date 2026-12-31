// Layout and method semantics informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW)
// MarioKartWii/Kart/KartPart.hpp

#include "KartPart.hpp"

#include "KartObjectProxy.hpp"
#include "model/ModelDirector.hpp"
#include "system/RaceConfig.hpp"

namespace Kart {

bool isPlayerOnlineLocal;
bool isPlayerOnlineRemote;

class BRRESHandle {
public:
  u8 _00[0x12];
  bool mHas2ndKartModel; // 0x12
  u8 mPlayerId;          // 0x13
};

class KartBlink : public KartObjectProxy {
public:
  u8 _0c[0x12 - 0x0c];
  bool mAreModelsVisible; // 0x12
};

namespace {

struct Vec3Copy {
  u32 x, y, z;
};

struct PartPosRot {
  Vec3Copy pos;      // 0x00
  EGG::Vector3f rot; // 0x0c
};

} // namespace

} // namespace Kart

extern "C" {

// RaceConfig.hpp declares s32, but the original return type is s8.
s8 getLocalPlayerCount__Q26System10RaceConfigFUc(System::RaceConfig* rc, u8 playerIdx);
void KartMatTEVHandler_setModelTEVSwapMode_8056A780(void* acc5c, ModelDirector* model, s32 arg);
void KartStarAnmMgr_setModelColorsImpl(void* acc54, ModelDirector* model);
bool fn_1_66E6C(Kart::BRRESHandle* handle, ModelDirector* model);
bool fn_1_66F24(Kart::BRRESHandle* handle);

extern s32 lbl_1_data_2020;

ClipInfo* lbl_1_bss_4274;
static const f32* sLodDistances;

void fn_1_82528();
void KartPart_create2ndModelDirector(Kart::KartPart* self, Kart::BRRESHandle* handle, s32 flag);
void fn_1_82844(Kart::KartPart* self, EGG::Matrix34f* outRight, EGG::Matrix34f* outLeft,
                const Kart::PartPosRot* src);
f32 fn_1_82A30(u32 idx);
void initPlayerTypeTemporaries();

f32 lbl_1_data_3850[6] = {
  1000.0f, 4000.0f, 5000.0f, 8000.0f, 10000.0f, 30000.0f,
};

f32 lbl_1_data_3868[6] = {
  500000.0f, 500000.0f, 500000.0f, 500000.0f, 500000.0f, 500000.0f,
};

} // extern "C"

namespace Kart {

KartPart::KartPart(const KartSettings& settings, u32 partType) {
  (void)settings;
  0.0f;
  mModel = nullptr;
  mPartType = partType;
  mLodModel = nullptr;
  mSecondModel = nullptr;
  mScale.x = 1.0f;
  mScale.y = 1.0f;
  mScale.z = 1.0f;
  mTransfoMtx.makeIdentity();
  mTranslationMtx.makeIdentity();
  updateClipDistance();
}

} // namespace Kart

extern "C" void fn_1_82528() {
  System::RaceConfig* rc = System::RaceConfig::spInstance;
  if (rc->mRaceScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_AWARDS ||
      rc->mRaceScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_CREDITS) {
    sLodDistances = lbl_1_data_3868;
    return;
  }
  sLodDistances = lbl_1_data_3850;
}

namespace Kart {

void KartPart::createModelDirectors(void* brresHandle) {
  u32 flags = ModelDirector::FLAG_CLIP_DISTANCE;
  if (static_cast<BRRESHandle*>(brresHandle)->mHas2ndKartModel) {
    flags |= ModelDirector::FLAG_CLIP_BY_SCREEN | ModelDirector::FLAG_CLIP_NEAR;
  }
  mModel = new ModelDirector(10, lbl_1_bss_4274, flags);
  if (static_cast<BRRESHandle*>(brresHandle)->mHas2ndKartModel) {
    if (fn_1_66F24(static_cast<BRRESHandle*>(brresHandle))) {
      s8 localIdx = getLocalPlayerCount__Q26System10RaceConfigFUc(
          System::RaceConfig::spInstance, static_cast<BRRESHandle*>(brresHandle)->mPlayerId);
      mModel->enablePlayerScreen(localIdx);
    } else {
      for (u8 i = 0; i < lbl_1_data_2020; i++) {
        mModel->enablePlayerScreen(i);
      }
    }
  }
  mIsModelLoaded = loadModel(brresHandle);
}

bool KartPart::loadModel(void* brresHandle) {
  (void)brresHandle;
  return false;
}

} // namespace Kart

extern "C" void KartPart_create2ndModelDirector(Kart::KartPart* self, Kart::BRRESHandle* handle, s32 flag) {
  if (!handle->mHas2ndKartModel) {
    return;
  }
  ModelDirector* second = new ModelDirector(
      10, lbl_1_bss_4274,
      ModelDirector::FLAG_CLIP_BY_SCREEN | ModelDirector::FLAG_CLIP_FAR | ModelDirector::FLAG_CLIP_DISTANCE);
  bool useLod = false;
  self->mSecondModel = second;
  if (flag == 0) {
    useLod = fn_1_66E6C(handle, second);
  }
  if (useLod) {
    self->mLodModel = new ModelDirectorPair(self->mModel, self->mSecondModel, 0.0f);
    s8 localIdx = getLocalPlayerCount__Q26System10RaceConfigFUc(
        System::RaceConfig::spInstance, handle->mPlayerId);
    self->mLodModel->enablePlayerScreen(localIdx);
    self->updateClipDistance();
  } else {
    for (u8 i = 0; i < lbl_1_data_2020; i++) {
      self->mModel->enablePlayerScreen(i);
    }
  }
}

namespace Kart {

void KartPart::load(void* brresHandle) {
  createModelDirectors(brresHandle);
}

void KartPart::updateMatrix() {
  ModelDirector* model = mModel;
  if (!model->isLoaded()) {
    return;
  }
  model->setScale(mScale);
  mModel->setMtx(mTransfoMtx);
}

} // namespace Kart

extern "C" void fn_1_82844(Kart::KartPart* self, EGG::Matrix34f* outRight, EGG::Matrix34f* outLeft,
                           const Kart::PartPosRot* src) {
  (void)self;
  EGG::Vector3f rot;
  EGG::Vector3f pos;
  f32 z = 0.017453292f * src->rot.z;
  f32 y = 0.017453292f * src->rot.y;
  f32 x = 0.017453292f * src->rot.x;
  rot.y = y;
  rot.x = x;
  rot.z = z;
  *reinterpret_cast<Kart::Vec3Copy*>(&pos) = src->pos;
  outRight->makeRT(rot, pos);

  rot.x = -rot.x;
  rot.y = -3.1415927f - rot.y;
  rot.z = -rot.z;
  pos.x = -pos.x;
  outLeft->makeRT(rot, pos);
}

namespace Kart {

void KartPart::setVisible(bool visible) {
  if (!mIsModelLoaded) {
    return;
  }
  toggleModelVisible(visible);
}

void KartPart::setModelScale(const EGG::Vector3f& scale) {
  if (mLodModel != nullptr) {
    mLodModel->setScale(scale);
    return;
  }
  mModel->setScale(scale);
}

void KartPart::setModelMtx(const EGG::Matrix34f& mtx) {
  if (mLodModel != nullptr) {
    mLodModel->setMtx(mtx);
    return;
  }
  mModel->setMtx(mtx);
}

void KartPart::toggleModelVisible(bool visible) {
  if (mLodModel != nullptr) {
    mLodModel->setVisible(visible);
    return;
  }
  mModel->setVisible(visible);
}

void KartPart::updateClipDistance() {
  if (!mIsModelLoaded) {
    return;
  }
  f32 dist = sLodDistances[mPartType];
  mModel->mClipDistance->mDistanceSquared = dist * dist;
}

} // namespace Kart

extern "C" f32 fn_1_82A30(u32 idx) {
  return sLodDistances[idx];
}

namespace Kart {

void KartPart::applyStarColors() {
  if (!mIsModelLoaded) {
    return;
  }
  KartStarAnmMgr_setModelColorsImpl(kartAccessor_54(), mModel);
  ModelDirector* second = mSecondModel;
  if (second != nullptr) {
    KartStarAnmMgr_setModelColorsImpl(kartAccessor_54(), second);
  }
}

void KartPart::updateVisibility() {
  if (!mIsModelLoaded) {
    return;
  }
  mModel->setDraw(kartBlink()->mAreModelsVisible);
  if (mSecondModel != nullptr) {
    mSecondModel->setDraw(kartBlink()->mAreModelsVisible);
  }
}

void KartPart::setTEVSwapMode() {
  if (!mIsModelLoaded) {
    return;
  }
  KartMatTEVHandler_setModelTEVSwapMode_8056A780(kartAccessor_5c(), mModel, 0);
  if (mSecondModel != nullptr) {
    mSecondModel->setDraw(mSecondModel != nullptr);
  }
}

void KartPart::updateModelDrawPriority(u32 prio) {
  if (!mIsModelLoaded) {
    return;
  }
  mModel->setDrawPriority(prio);
  if (mSecondModel != nullptr) {
    mSecondModel->setDrawPriority(prio);
  }
}

} // namespace Kart

extern "C" void initPlayerTypeTemporaries() {
  Kart::isPlayerOnlineRemote = false;
  Kart::isPlayerOnlineLocal = false;
}
