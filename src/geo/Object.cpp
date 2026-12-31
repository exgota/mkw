#include "geo/Object.hpp"

#include <stdio.h>
#include <string.h>

#include <egg/core/eggHeap.hpp>
#include <egg/math/eggMath.hpp>
#include <nw4r/g3d/g3d_anmobj.hpp>

#include "field/CourseModel.hpp"
#include "field/RailLine.hpp"
#include "field/RailSpline.hpp"
#include "geo/BoxColManager.hpp"
#include "geo/ClipInfoManager.hpp"
#include "geo/obj/SphereTest.hpp"
#include "model/AnmDirector.hpp"
#include "sound/ObjectActor.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"

struct GameScene {
  u8 _00[0xc98];
  EGG::Heap* mObjectHeap;
};

// Layout and names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), 3D/Scn/GameScreen.hpp
class GameCamera {
public:
  virtual ~GameCamera();
  virtual void vf0c();
  virtual void vf10();
  virtual void vf14();
  virtual void vf18();
  virtual void vf1c();
  virtual EGG::Vector3f getPosition();
};

struct GameScreen {
  u8 _00[0x6c];
  GameCamera* mCamera; // 0x6c
};

class ScreensHolder {
public:
  virtual ~ScreensHolder();
  virtual void init(u32 screenCount);
  virtual void init(u32 screenCount, bool useHeap);
  virtual void vf14();
  virtual void initDefault();

  s32 mScreenCount;
  GameScreen** mScreens;
};

extern "C" {
extern ScreensHolder lbl_1_bss_4188;
GameScene* getGameScene();
void makeForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRQ23EGG9Matrix34f(const EGG::Vector3f& up, EGG::Matrix34f& mtx);
void makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(const EGG::Vector3f& up, const EGG::Vector3f& forward, EGG::Matrix34f& mtx);
void makeUprightMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(const EGG::Vector3f& position, const EGG::Vector3f& forward, EGG::Matrix34f& mtx);
}

// Defined in field/VectorUtil.hpp, whose constants this file does not have
namespace Field {
EGG::Vector3f getColumn(const EGG::Matrix34f& mtx, int column);
}

#define NO_MODEL "-"

static f32 sLodDistance = 20000.0f;

static ScreensHolder* getScreens() {
  ScreensHolder* screens = &lbl_1_bss_4188;
  if (screens->mScreenCount <= 0) {
    screens->initDefault();
  }
  return &lbl_1_bss_4188;
}

/// Starts the animation of this copy of the object at a random frame.
inline void Object::randomizeFrame(AnmType type) {
  f32 frameCount = mModel->getAnmDirector()->getActive(type)->getFrameCount();
  f32 frame = System::RaceManager::spInstance->random2->nextF32(frameCount);
  mModel->getAnmDirector()->getActive(type)->setFrame(frame);
  if (mHasLodModel) {
    mLodModel->getAnmDirector()->getActive(type)->setFrame(frame);
  }
}

static char* newName() { return new (getGameScene()->mObjectHeap, 4) char[Object::NAME_LENGTH]; }

static inline void copyVector(const EGG::Vector3f& from, EGG::Vector3f& to) { to.set(from.x, from.y, from.z); }

// The constructors that take vectors write every change of the dirty flags to memory, unlike the setters of the
// class. The volatile access gets that here; how the original source did it is not known.
inline void Object::markDirty(DirtyFlag flag) { *(volatile u16*)&mDirtyFlags = mDirtyFlags | flag; }

inline void Object::initPosition(f32 x, f32 y, f32 z) {
  markDirty(DIRTY_POSITION);
  mPosition.set(x, y, z);
}
inline void Object::initPosition(const EGG::Vector3f& position) { initPosition(position.x, position.y, position.z); }

inline void Object::initRotation(f32 x, f32 y, f32 z) {
  markDirty(DIRTY_ROTATION);
  mUsesRotation = true;
  mRotation.set(x, y, z);
}
inline void Object::initRotation(const EGG::Vector3f& rotation) { initRotation(rotation.x, rotation.y, rotation.z); }

inline void Object::initScale(f32 x, f32 y, f32 z) {
  markDirty(DIRTY_SCALE);
  mScale.set(x, y, z);
}
inline void Object::initScale(const EGG::Vector3f& scale) { initScale(scale.x, scale.y, scale.z); }

Object::Object(const System::MapdataGeoObj& gobj, const char* debugName)
    : mType(0), mObjId(gobj.getId()), _99(false), _9a(false), mIsVisible(false), mIsLodVisible(false), _9d(true),
      mGobj(&gobj), managerIdx(-1), _a8(true) {
  mTransform.makeIdentity();
  EGG::Vector3f position;
  EGG::Vector3f rotation;
  EGG::Vector3f degrees = gobj.getRotation();
  f32 z = degrees.z;
  f32 y = degrees.y;
  f32 x = degrees.x;
  z *= 0.017453292f;
  y *= 0.017453292f;
  x *= 0.017453292f;
  rotation = EGG::Vector3f(x, y, z);
  copyVector(gobj.getData()->translation, position);
  EGG::Vector3f scale = gobj.getScale();
  setPosition(position);
  setRotation(rotation);
  setScale(scale);
  mShadowModelName = newName();
  mLowModelName = newName();
  mLodModelName = newName();
}

Object::Object(u16 objId, const EGG::Vector3f& position, const EGG::Vector3f& rotation, const EGG::Vector3f& scale)
    : mType(0), mObjId(objId), _99(false), _9a(false), mIsVisible(false), mIsLodVisible(false), _9d(true),
      mGobj(nullptr), managerIdx(-1), _a8(true) {
  mTransform.makeIdentity();
  initPosition(position);
  initRotation(rotation);
  initScale(scale);
  mShadowModelName = newName();
  mLowModelName = newName();
  mLodModelName = newName();
}

Object::Object(const char* name, const EGG::Vector3f& position, const EGG::Vector3f& rotation,
               const EGG::Vector3f& scale, u32)
    : mType(0), mObjId(MapObjManager::spInstance->mObjFlow->getObjectIdByName(name)), mHasLowModel(false),
      mHasLodModel(false), mIsLodActive(false), _99(false), _9a(false), mIsVisible(false), mIsLodVisible(false),
      _9d(true), mGobj(nullptr), managerIdx(-1), _a8(true) {
  mTransform.makeIdentity();
  initPosition(position);
  initRotation(rotation);
  initScale(scale);
  mShadowModelName = newName();
  mLowModelName = newName();
  mLodModelName = newName();
}

void Object::onStart() {
  if (mSound && static_cast<ObjectId>(getId()) != OBJECT_ID_200) {
    mSound->link(this, getId());
  }
}

void Object::loadModels() { loadGraphics(nullptr); }

void Object::loadModels(Light* light) { loadGraphics(light); }

void Object::loadGraphics(Light* light) {
  if (strcmp(getBrresName(), NO_MODEL) == 0) {
    return;
  }

  char path[0x20];
  snprintf(path, sizeof(path), "%s.brres", getBrresName());
  if (!ModelDirector::resFileExists(1, path)) {
    return;
  }

  ModelDirector::bindResFile(mResFile, 1, path, Field::CourseModel::spInstance->getCourseRes());

  ClipInfo* clipInfo = getClipInfo();
  if (clipInfo) {
    if (!_99 && !_9a) {
      if (ModelDirector::hasModel(getSubFileName(), mResFile)) {
        mModel = new ModelDirector(getDrawPriority(), clipInfo, 0);
      }
      snprintf(mLodModelName, NAME_LENGTH, "%s-lod", getSubFileName());
      if (ModelDirector::hasModel(mLodModelName, mResFile)) {
        mHasLodModel = true;
        mLodModel = new ModelDirector(getDrawPriority(), clipInfo, 0);
      }
    } else if (_9a && !_99) {
      if (ModelDirector::hasModel(getSubFileName(), mResFile)) {
        mModel = new ModelDirector(getDrawPriority(), clipInfo, 0x100);
      }
    } else if (!_9a && _99) {
      if (ModelDirector::hasModel(getSubFileName(), mResFile)) {
        mModel = new ModelDirector(getDrawPriority(), clipInfo, 0x200);
      }
    }
  } else {
    if (ModelDirector::hasModel(getSubFileName(), mResFile)) {
      mModel = new ModelDirector(getDrawPriority(), 0);
    }
    mLodModel = new ModelDirector(getDrawPriority(), 0);
  }

  if (System::RaceConfig::spInstance->mRaceScenario.mHudCount != 1) {
    snprintf(mLowModelName, NAME_LENGTH, "%s-low", getSubFileName());
    if (ModelDirector::hasModel(getLowModelName(), mResFile)) {
      mHasLowModel = true;
    }
  } else {
    snprintf(mLodModelName, NAME_LENGTH, "%s-lod", getSubFileName());
    if (ModelDirector::hasModel(mLodModelName, mResFile)) {
      mHasLodModel = true;
    }
  }

  if (isMat1Shp1()) {
    if (mModel) {
      mModel->loadMat1Shp1(mHasLowModel ? getLowModelName() : getSubFileName(), mResFile, nullptr);
    }
    if (mHasLodModel) {
      mLodModel->loadMat1Shp1(mLodModelName, mResFile, nullptr);
    }
  } else {
    if (mModel && vf84()) {
      mModel->loadWithOption(mHasLowModel ? getLowModelName() : getSubFileName(), mResFile, 0x100, light);
    } else if (mModel) {
      mModel->load(mHasLowModel ? getLowModelName() : getSubFileName(), mResFile, light);
    }
    if (mHasLodModel) {
      mLodModel->load(mLodModelName, mResFile, light);
    }
  }

  if (mModel) {
    mIsVisible = true;
  }
  if (mLodModel) {
    mIsLodVisible = true;
  }
  loadSound();
  loadShadow();
}

void Object::loadSound() {
  if (mSound) {
    return;
  }

  switch (getSoundType()) {
  case 1:
    mSound = new Audio::ObjectActor();
    break;
  case 2:
    mSound = new Audio::ObjectActorType2();
    break;
  case 3:
    mSound = new Audio::ObjectActorAnim();
    break;
  default:
    mSound = nullptr;
    break;
  }

  if (mModel) {
    mModel->setSoundActor(mSound);
  }
  if (mHasLodModel) {
    mLodModel->setSoundActor(mSound);
  }
}

void Object::linkSound(u16 objId) {
  if (objId == 0) {
    mSound->link(this, mObjId);
  } else {
    mSound->link(this, objId);
  }
}

void Object::startSoundLimited(u32 soundId, f32 volume) {
  if (mSound) {
    mSound->startSoundLimited(soundId, volume);
  }
}

void Object::holdSoundLimited(u32 soundId, f32 volume) {
  if (mSound) {
    mSound->holdSoundLimited(soundId);
  }
}

void Object::startNewSoundLimited(u32 soundId, f32 volume) {
  if (mSound) {
    mSound->startNewSoundLimited(soundId, volume);
  }
}

void Object::startSound(u32 soundId) {
  if (mSound) {
    mSound->startSound(soundId);
  }
}

void Object::holdSound(u32 soundId) {
  if (mSound) {
    mSound->holdSound(soundId);
  }
}

void Object::stopAllSound(s32 fadeOutFrames) {
  if (mSound) {
    mSound->stopAllSound(fadeOutFrames);
  }
}

void Object::stopSound(s32 fadeOutFrames) {
  if (mSound) {
    mSound->stopSound(fadeOutFrames);
  }
}

void Object::loadShadow() {
  snprintf(mShadowModelName, 0x20, "%s-shadow", getSubFileName());
  if (!ModelDirector::hasModel(getShadowModelName(), mResFile)) {
    return;
  }

  ClipInfo* clipInfo = getClipInfo();
  if (clipInfo) {
    mShadowModel = new ShadowModelDirector(clipInfo, 0, 0);
  } else {
    mShadowModel = new ShadowModelDirector(0);
  }
  mShadowModel->loadMat1Shp1(getShadowModelName(), mResFile, nullptr);

  if (getShadowListIdx()) {
    ShadowModelManager::spInstance->insertModel2(mShadowModel);
  } else {
    ShadowModelManager::spInstance->insertModel(mShadowModel);
  }
}

void Object::loadAnimations() {
  if (!mModel) {
    return;
  }

  u16 idx = 0;
  const char* name = getModelNameForHudCount();
  if (mResFile.GetResAnmChr(name).IsValid()) {
    loadAnimationByType(idx++, ANM_TYPE_CHR);
  }
  if (mResFile.GetResAnmClr(name).IsValid()) {
    loadAnimationByType(idx++, ANM_TYPE_CLR);
  }
  if (mResFile.GetResAnmTexSrt(name).IsValid()) {
    loadAnimationByType(idx++, ANM_TYPE_TEX_SRT);
  }
  if (mResFile.GetResAnmTexPat(name).IsValid()) {
    loadAnimationByType(idx++, ANM_TYPE_TEX_PAT);
  }
  if (mResFile.GetResAnmShp(name).IsValid()) {
    loadAnimationByType(idx++, ANM_TYPE_SHP);
  }
}

bool Object::hasAnimation() {
  if (!mModel) {
    return false;
  }

  const char* name = getModelNameForHudCount();
  if (mResFile.GetResAnmChr(name).IsValid()) {
    return true;
  }
  if (mResFile.GetResAnmClr(name).IsValid()) {
    return true;
  }
  if (mResFile.GetResAnmTexSrt(name).IsValid()) {
    return true;
  }
  if (mResFile.GetResAnmTexPat(name).IsValid()) {
    return true;
  }
  return mResFile.GetResAnmShp(name).IsValid();
}

void Object::loadRoute() {
  if (!mGobj) {
    return;
  }

  s16 pathId = mGobj->getPathId();
  if (pathId == -1) {
    return;
  }

  if (mGobj->getPointInfo()->getSetting(0) == 0) {
    mRail = new Field::RailLinearInterpolator(mGobj->getSetting(0), pathId);
  } else if (mGobj->getPointInfo()->getSetting(0) == 1) {
    mRail = new Field::RailSmoothInterpolator(mGobj->getSetting(0), pathId);
  }
}

void Object::loadAnimationByType(u16 idx, AnmType type) {
  const char* name = getModelNameForHudCount();
  if (type != ANM_TYPE_CHR) {
    mHasLodModel = false;
  }

  if (type == ANM_TYPE_CHR) {
    char soundFile[0x20];
    snprintf(soundFile, sizeof(soundFile), "brasd/%s", getBrresName());
    mModel->linkAnimation(idx, mResFile, name, type, false, soundFile, 1);
    if (mHasLodModel) {
      mLodModel->linkAnimation(idx, mResFile, mLodModelName, type, false, soundFile, 1);
    }
  } else {
    mModel->linkAnimation(idx, mResFile, name, type, false, nullptr, 9);
    if (mHasLodModel) {
      mLodModel->linkAnimation(idx, mResFile, mLodModelName, type, false, nullptr, 9);
    }
  }

  mModel->getAnmDirector()->play(idx, 0.0f, 1.0f);
  if (mHasLodModel) {
    mLodModel->getAnmDirector()->play(idx, 0.0f, 1.0f);
  }

  if (hasRandomAnimations()) {
    randomizeFrame(type);
  }

  if (type != ANM_TYPE_SHP && hasRandomAnimations()) {
    f32 rate = mModel->getAnmDirector()->getActive(type)->getUpdateRate();
    mModel->getAnmDirector()->getActive(type)->setUpdateRate(getRandomRate(rate));
    if (mHasLodModel) {
      rate = mLodModel->getAnmDirector()->getActive(type)->getUpdateRate();
      mLodModel->getAnmDirector()->getActive(type)->setUpdateRate(getRandomRate(rate));
    }
  } else {
    mModel->getAnmDirector()->getActive(type)->setUpdateRate(1.0f);
    if (mHasLodModel) {
      mLodModel->getAnmDirector()->getActive(type)->setUpdateRate(1.0f);
    }
  }
}

void Object::linkAnimations(const char* const* names, const AnmType* types, s32 count, const u8* blends) {
  if (!mModel) {
    return;
  }

  for (u16 i = 0; i < count; i++) {
    bool blend = blends ? ((const bool*)blends)[i] : false;
    switch (types[i]) {
    case ANM_TYPE_TEX_SRT:
      blend = false;
      break;
    case ANM_TYPE_TEX_PAT:
      blend = false;
      break;
    }

    if (types[i] == ANM_TYPE_CHR) {
      char soundFile[0x20];
      snprintf(soundFile, sizeof(soundFile), "brasd/%s", getBrresName());
      mModel->linkAnimation(i, mResFile, names[i], types[i], blend, soundFile, 1);
      if (mHasLodModel) {
        mLodModel->linkAnimation(i, mResFile, names[i], types[i], blend, soundFile, 1);
      }
    } else {
      mModel->linkAnimation(i, mResFile, names[i], types[i], blend, nullptr, 9);
      if (mHasLodModel) {
        mLodModel->linkAnimation(i, mResFile, names[i], types[i], blend, nullptr, 9);
      }
    }
  }
}

void Object::loadClipInfo() {
  if (getClipInfo()) {
    return;
  }

  switch (getParameter()->data.ClipBias) {
  case 1:
    mClipInfo = insertClipInfo(false, ClipInfoManager::AREA_CLIP_NONE);
    break;
  case 8:
    mClipInfo = insertClipInfo(false, ClipInfoManager::AREA_CLIP_DISABLE_AND_RECALCULATE);
    break;
  case 9:
    mClipInfo = insertClipInfo(false, ClipInfoManager::AREA_CLIP_DISABLE);
    break;
  case 2:
    mClipInfo = insertClipInfo(true, ClipInfoManager::AREA_CLIP_NONE);
    break;
  case 10:
    mClipInfo = insertClipInfo(true, ClipInfoManager::AREA_CLIP_DISABLE_AND_RECALCULATE);
    // fallthrough
  case 11:
    mClipInfo = insertClipInfo(true, ClipInfoManager::AREA_CLIP_DISABLE);
    break;
  }
}

void Object::updateMatrix() { calcMatrix(); }

void Object::setVisible(bool visible) {
  mIsVisible = visible;
  if (mModel) {
    mModel->setVisible(visible);
  }
  if (mShadowModel) {
    mShadowModel->setVisible(visible);
  }
}

void Object::setLodVisible(bool visible) {
  mIsLodVisible = visible;
  if (mLodModel) {
    mLodModel->setVisible(visible);
  }
  if (mShadowModel) {
    mShadowModel->setVisible(visible);
  }
}

void Object::set9d(bool value) { _9d = value; }

void Object::updateModel() {
  calcMatrix();
  if (mDirtyFlags & DIRTY_MATRIX) {
    mDirtyFlags &= ~DIRTY_MATRIX;
    updateModelMatrix();
    updateShadow();
  }
  if (mDirtyFlags & DIRTY_SCALE) {
    mDirtyFlags &= ~DIRTY_SCALE;
    updateModelScale();
    updateShadowScale();
  }
}

void Object::setUpVector(const EGG::Vector3f& up) {
  mDirtyFlags |= DIRTY_MATRIX;
  mUsesRotation = false;
  makeForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRQ23EGG9Matrix34f(up, mTransform);
  setMatrixPosition();
}

void Object::setUpAndForward(const EGG::Vector3f& up, const EGG::Vector3f& forward) {
  mDirtyFlags |= DIRTY_MATRIX;
  mUsesRotation = false;
  makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(up, forward, mTransform);
  setMatrixPosition();
}

void Object::updateShadow() {
  if (!mShadowModel) {
    return;
  }

  EGG::Matrix34f mtx;
  if (!usesShadowMatrix()) {
    ShadowModelDirector* model = mShadowModel;
    EGG::Matrix34f oldMtx;
    model->getMtx(oldMtx);
    oldMtx(0, 3) = mPosition.x;
    oldMtx(1, 3) = mPosition.y;
    oldMtx(2, 3) = mPosition.z;
    model->setMtx(oldMtx);
  } else {
    makeUprightMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(mPosition, Field::getColumn(mTransform, 2), mtx);
    mShadowModel->setMtx(mtx);
  }
}

void Object::updateModelMatrix() {
  if (mModel && !mIsLodActive) {
    mModel->setMtx(mTransform);
  }
  if (mHasLodModel && mIsLodActive) {
    mLodModel->setMtx(mTransform);
  }
}

static inline f32 getDistanceSquared(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 x = a.x - b.x;
  f32 y = a.y - b.y;
  f32 z = a.z - b.z;
  return x * x + y * y + z * z;
}

/// Shows the simple model instead of the normal one when the object is far from the camera of the first screen.
void Object::updateLod() {
  EGG::Vector3f cameraPosition = getScreens()->mScreens[0]->mCamera->getPosition();
  cameraPosition.y = 0.0f;
  EGG::Vector3f position = mPosition;
  position.y = 0.0f;

  f32 distanceSquared;
  if (getClipInfo()) {
    distanceSquared = getClipInfo()->mCameraDistanceSquared[0];
  } else {
    distanceSquared = getDistanceSquared(position, cameraPosition);
  }

  if (distanceSquared > sLodDistance * sLodDistance) {
    if (!mIsLodActive) {
      f32 frame = mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->getFrame();
      mLodModel->getAnmDirector()->play(0, frame, 1.0f);
    }
    mModel->setVisible(false);
    mIsVisible = false;
    mLodModel->setVisible(true);
    mIsLodVisible = true;
    mIsLodActive = true;
    mDirtyFlags |= DIRTY_MATRIX;
  } else {
    if (mIsLodActive) {
      f32 frame = mLodModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->getFrame();
      mModel->getAnmDirector()->play(0, frame, 1.0f);
    }
    mModel->setVisible(true);
    mIsVisible = true;
    mLodModel->setVisible(false);
    mIsLodVisible = false;
    mIsLodActive = false;
    mDirtyFlags |= DIRTY_MATRIX;
  }
}

void Object::resizeEntity(f32 radius, f32 thickness) {
  BoxColUnit* entity = mEntity;
  entity->radius = radius;
  entity->range = radius + thickness;
  entity->flags |= BOXCOL_FLAG_CHANGE_SIZE;
}

void Object::removeEntity() { BoxColManager::spInstance->remove(mEntity); }

void Object::disableCollision() { mEntity->flags |= BOXCOL_FLAG_DISABLED; }

void Object::enableCollision() { mEntity->flags &= ~BOXCOL_FLAG_DISABLED; }
