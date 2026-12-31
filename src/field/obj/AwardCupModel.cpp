// The trophy of the award ceremony: it flies in from the side and keeps turning.
// Class layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW).
#pragma legacy_struct_alignment off
#define EGG_VECTOR3F_DESTRUCTOR
#include <egg/math/eggMath.hpp>

#include "field/obj/AwardCupModel.hpp"

#include "audio/RaceAmbience.hpp"
#include "geo/course/EggEffect.hpp"
#include "model/ModelDirector.hpp"
#include "model/AnmDirector.hpp"
#include "system/ResourceManager.hpp"
#include "ui/section/SectionMgr.hpp"

// Texts of the header checks that this unit keeps its own copy of. MWCC emits the strings of an
// inline function after the vtables, last one first.
inline void retainAwardCupModelDiagnostics() {
  const char* const resourceFile = "g3d_resfile_ac.h";
  const char* const alignmentError = "NW4R:Failed assertion !((u32)p & 0x1f)";
}

extern "C" {
int snprintf(char* buffer, size_t size, const char* format, ...);
EGG::Vector3f Vec3_add(const EGG::Vector3f& a, const EGG::Vector3f& b);
extern const EGG::Vector3f lbl_802A4100; // zero

void* EffectResource_construct(void* self, void* breff, void* breft);
}

namespace EGG {
class EffectResource {
public:
  virtual ~EffectResource();

  static EffectResource* create(void* breff, void* breft) {
    void* resource = operator new(0x20);
    if (resource != nullptr) {
      resource = EffectResource_construct(resource, breff, breft);
    }
    return static_cast<EffectResource*>(resource);
  }
};
} // namespace EGG

static f32 sStartX = 700.0f;
static f32 sRotationSpeed = -30.0f;
static f32 sRotationSpeedChange = -29.8f;
static f32 sDistance = 700.0f;
static f32 sPhaseSpeed = 1.8f;

AwardCupModel* AwardCupModel::sInstance;

static EGG::Vector3f sStartPosition(sStartX, 0.0f, 0.0f);

inline f32 toRadians(f32 degrees) {
  degrees *= 0.017453292f;
  return degrees;
}

template <>
EGG::TDisposer<AwardCupModel>::~TDisposer() {
  AwardCupModel::destroyInstance();
}

AwardCupModel* AwardCupModel::createInstance() {
  if (sInstance == nullptr) {
    sInstance = new AwardCupModel();
  }
  return sInstance;
}

void AwardCupModel::destroyInstance() {
  if (sInstance != nullptr) {
    AwardCupModel* instance = sInstance;
    sInstance = nullptr;
    delete instance;
  }
}

AwardCupModel::AwardCupModel() : mModel(nullptr) {
  mPosition = sStartPosition;
  mScale.set(3.0f, 3.0f, 3.0f);
  mRotation = lbl_802A4100;
}

AwardCupModel::~AwardCupModel() {
  if (mEffectResource != nullptr) {
    delete mEffectResource;
  }
  mEffectResource = nullptr;
}

void AwardCupModel::load(u32 cupId, u8 position) {
  retainAwardCupModelDiagnostics();
  mModel = new ModelDirector(18, 0);

  nw4r::g3d::ResFile file;
  char path[0x40];
  char fileName[0x20];
  char modelName[0x20];
  switch (cupId) {
  case 0:
    snprintf(fileName, sizeof(fileName), "kinoko_trophy.brres");
    snprintf(modelName, sizeof(modelName), "kinoko_trophy");
    break;
  case 1:
    snprintf(fileName, sizeof(fileName), "flower_trophy.brres");
    snprintf(modelName, sizeof(modelName), "flower_trophy");
    break;
  case 2:
    snprintf(fileName, sizeof(fileName), "star_trophy.brres");
    snprintf(modelName, sizeof(modelName), "star_trophy");
    break;
  case 3:
    snprintf(fileName, sizeof(fileName), "special_trophy.brres");
    snprintf(modelName, sizeof(modelName), "special_trophy");
    break;
  case 4:
    snprintf(fileName, sizeof(fileName), "koura_trophy.brres");
    snprintf(modelName, sizeof(modelName), "koura_trophy");
    break;
  case 5:
    snprintf(fileName, sizeof(fileName), "banana_trophy.brres");
    snprintf(modelName, sizeof(modelName), "banana_trophy");
    break;
  case 6:
    snprintf(fileName, sizeof(fileName), "konoha_trophy.brres");
    snprintf(modelName, sizeof(modelName), "konoha_trophy");
    break;
  case 7:
    snprintf(fileName, sizeof(fileName), "thunder_trophy.brres");
    snprintf(modelName, sizeof(modelName), "thunder_trophy");
    break;
  case 8:
    snprintf(fileName, sizeof(fileName), "battle_trophy.brres");
    snprintf(modelName, sizeof(modelName), "battle_trophy");
    break;
  }
  snprintf(path, sizeof(path), "/Demo/Trophy/%s", fileName);

  ModelDirector::ripResFile(file, path, nullptr, true);
  mModel->load(modelName, file, nullptr);
  mModel->linkAnimation(0, file, modelName, ANM_TYPE_CHR, false, nullptr, 9);
  mModel->linkAnimation(1, file, modelName, ANM_TYPE_CLR, false, nullptr, 9);
  mMetal = position;

  void* breff = System::ResourceManager::spInstance.nonvol->getFile(7, "Effect/rk_trophy.breff", nullptr);
  void* breft = System::ResourceManager::spInstance.nonvol->getFile(7, "Effect/rk_trophy.breft", nullptr);
  mEffectResource = EGG::EffectResource::create(breff, breft);

  char effectName[0x20];
  switch (mMetal) {
  case METAL_GOLD:
    snprintf(effectName, sizeof(effectName), "rk_trophyGold");
    break;
  case METAL_SILVER:
    snprintf(effectName, sizeof(effectName), "rk_trophySilver");
    break;
  case METAL_BRONZE:
    snprintf(effectName, sizeof(effectName), "rk_trophyCopper");
    break;
  }
  mEffect = new EGG::Effect(effectName, 0);
  mGoldEffect = new EGG::Effect("rk_trophyGold", 0);
  mSilverEffect = new EGG::Effect("rk_trophySilver", 0);
  mBronzeEffect = new EGG::Effect("rk_trophyCopper", 0);
}

void AwardCupModel::prepare() {
  if (mModel != nullptr) {
    mModel->setPosition(mPosition);
    mModel->setScale(mScale);
    mModel->setVisible(false);
    f32 frame;
    if (mMetal == METAL_GOLD) {
      frame = 0.0f;
    } else if (mMetal == METAL_SILVER) {
      frame = 5.0f;
    } else {
      frame = 9.0f;
    }
    mModel->getAnmDirector()->play(1, frame, 0.0f);
  }
}

void AwardCupModel::activate() {
  mState = STATE_ENTERING;
  mModel->setVisible(true);
  mPosition = sStartPosition;
  mRotation = EGG::Vector3f(0.0f, 3.1415927f, 0.0f);
  mRotationSpeed = sRotationSpeed;
  mPhase = 0.0f;
  RaceAmbience::spInstance->playSound(0x21a);
}

void AwardCupModel::update() {
  if (!UI::SectionMgr::sInstance->mCurSection->mIsPaused) {
    if (mState == STATE_ENTERING) {
      updatePosition();
    }
    updateRotation();
    updateEffect();
  }
}

void AwardCupModel::updatePosition() {
  mPhase += sPhaseSpeed;
  mPosition = Vec3_add(sStartPosition, EGG::Vector3f(-sDistance * EGG::Mathf::sin(toRadians(mPhase)), 0.0f, 0.0f));
  mRotationSpeed = sRotationSpeed - sRotationSpeedChange * EGG::Mathf::sin(toRadians(mPhase));
  mModel->setPosition(mPosition);
  if (mPosition.x <= 0.0f) {
    mPosition.x = 0.0f;
    mState = STATE_IDLE;
  }
}

void AwardCupModel::updateRotation() {
  f32 speed = mRotationSpeed;
  mRotation.y += toRadians(speed);
  EGG::Matrix34f mtx;
  mtx.makeR(mRotation);
  mtx.setBase(3, mPosition);
  mModel->setMtx(mtx);
}

void AwardCupModel::updateEffect() {
  EGG::Matrix34f mtx;
  mModel->getMtx(mtx);
  mEffect->create();
  mEffect->setPos(mPosition);
  mEffect->setScale(mScale);
  mEffect->calc();
}

void AwardCupModel::reset() {
  if (mIsActive) {
    mPosition = sStartPosition;
    mModel->setPosition(mPosition);
    activate();
    mEffect->fade();
    mGoldEffect->fade();
    mSilverEffect->fade();
    mBronzeEffect->fade();
    mIsActive = false;
  }
}

inline EGG::Vector3f::~Vector3f() {}
