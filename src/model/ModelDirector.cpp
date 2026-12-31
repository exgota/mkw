// Models: loads them from brres files, puts them in the scene and decides on which screens they show.
// Most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), 3D/Model/ModelDirector.hpp

#include "model/ModelDirector.hpp"

#include "geo/ClipInfo.hpp"
#include "host_system/RKSystem.hpp"
#include "host_system/SystemManager.hpp"
#include "model/AnmDirector.hpp"
#include "model/Light.hpp"
#include "model/ModelCalc.hpp"
#include "system/GameScene.hpp"
#include "system/Mii.hpp"
#include "system/ResourceManager.hpp"
#include "model/ScnMgr.hpp"

#include <nw4r/g3d/g3d_resmat.hpp>

using namespace nw4r::g3d;

extern "C" {

// Draw the head of a Mii with different shading.
void fn_1_9FAD4(ScnRfl* model, const void* charModel, u32 maskDiff, u32 maskSpec, GXColor ambient,
                bool opaque);
void fn_1_9FD00(ScnRfl* model, const void* charModel, u32 maskDiff, u32 maskSpec, GXColor ambient,
                bool opaque);
void fn_1_9FEE8(ScnRfl* model, const void* charModel, u32 maskDiff, u32 maskSpec, GXColor ambient,
                bool opaque);

u32 G3DUtility_setMaterialTexObj(ResMat* mat, u32 unused, const char* name, const GXTexObj* texture,
                bool setFilterAndWrap, u32* indices, u32 maxCount);
}

inline ClipDistance::ClipDistance(int screenCount) : mClippedScreens(0xffff) {
  for (int i = 0; i < screenCount; i++) {
    resetClipped((u8)i);
  }
  mDistanceSquared = 1e10f;
}

ModelDirectorPair::ModelDirectorPair(ModelDirector* model0, ModelDirector* model1, f32 distance) {
  mModels[0] = model0;
  mModels[1] = model1;
  setDistance(distance);
}

void ModelDirectorPair::setDistance(f32 distance) {
  f32 distanceSquared = distance * distance;
  mModels[0]->mClipDistance->mDistanceSquared = distanceSquared;
  mModels[1]->mClipDistance->mDistanceSquared = distanceSquared;
}

void ModelDirectorPair::setScale(const EGG::Vector3f& scale) {
  for (u32 i = 0; i < 2; i++) {
    getModel(i)->setScale(scale);
  }
}

void ModelDirector::setScale(const EGG::Vector3f& scale) {
  for (int i = 0; i < SCN_MDL_COUNT; i++) {
    mScnMdls[i]->setScale(scale);
  }
}

void ModelDirectorPair::setMtx(const EGG::Matrix34f& mtx) {
  for (u32 i = 0; i < 2; i++) {
    getModel(i)->setMtx(mtx);
  }
}

void ModelDirectorPair::setVisible(bool visible) {
  for (u32 i = 0; i < 2; i++) {
    getModel(i)->setVisible(visible);
  }
}

void ModelDirectorPair::setNoClipDistance(bool noClip) {
  for (int i = 0; i < 2; i++) {
    mModels[i]->setNoClipDistance(noClip);
  }
}

bool ModelDirectorPair::isNoClipDistance() const {
  return (mModels[0]->mFlags & ModelDirector::FLAG_NO_CLIP_DISTANCE) != 0;
}

void ModelDirectorPair::enablePlayerScreen(u32 screen) {
  for (u32 i = 0; i < 2; i++) {
    getModel(i)->enablePlayerScreen(screen);
  }
}

ModelDirectorPair::~ModelDirectorPair() {}

ModelDirector::ModelDirector(u32 drawPriority, ClipInfo* clipInfo, u32 flags)
    : mFlags(flags), mClipFlags(0), mResMdl(nullptr), mDrawPriority(drawPriority),
      mAnmDirector(nullptr), mSceneIdx(0), mLight(nullptr), mClipInfo(clipInfo),
      mClipDistance(nullptr) {
  for (int i = 0; i < SCN_MDL_COUNT; i++) {
    mScnMdls[i] = nullptr;
    mScnGroups[i] = nullptr;
  }
  mFlags |= FLAG_VISIBLE | FLAG_DRAWN | 0x800000;
  if (clipInfo) {
    if (mFlags & (FLAG_CLIP_DISTANCE | FLAG_CLIP_NEAR | FLAG_CLIP_FAR)) {
      mClipDistance = new (getScene()->mHeap, 4) ClipDistance(lbl_1_data_2020);
    }
    if (mClipInfo->mFlags & 0x40404040) {
      mFlags |= FLAG_CLIP_KEEPS_WORLD;
    } else {
      mFlags &= ~FLAG_CLIP_KEEPS_WORLD;
    }
  }
}

ModelDirector::ModelDirector(u32 drawPriority, u32 flags)
    : mFlags(flags), mClipFlags(0), mResMdl(nullptr), mDrawPriority(drawPriority),
      mAnmDirector(nullptr), mSceneIdx(0), mLight(nullptr), mClipInfo(nullptr),
      mClipDistance(nullptr) {
  for (int i = 0; i < SCN_MDL_COUNT; i++) {
    mScnMdls[i] = nullptr;
    mScnGroups[i] = nullptr;
  }
  mFlags |= FLAG_VISIBLE | FLAG_DRAWN | 0x800000;
}

ModelDirector::ModelDirector(s32 sceneIdx, u32 drawPriority, u32 flags)
    : mFlags(flags), mClipFlags(0), mResMdl(nullptr), mDrawPriority(drawPriority),
      mAnmDirector(nullptr), mSceneIdx(sceneIdx), mLight(nullptr), mClipInfo(nullptr),
      mClipDistance(nullptr) {
  for (int i = 0; i < SCN_MDL_COUNT; i++) {
    mScnMdls[i] = nullptr;
    mScnGroups[i] = nullptr;
  }
  if (sceneIdx == 1) {
    mFlags |= FLAG_SCENE_1;
  }
  mFlags |= FLAG_VISIBLE | FLAG_DRAWN | 0x800000;
}

ModelDirector::~ModelDirector() {}

void* ModelDirector::getResFile(u32 archive, const char* name) {
  return System::ResourceManager::getInstance()->getFile(archive, name, nullptr);
}

void ModelDirector::bindResFile(ResFile& file, u32 archive, const char* name) {
  file = ResFile(getResFile(archive, name));
  bind(file, name, nullptr, 0);
}

void ModelDirector::bindResFile(ResFile& file, u32 archive, const char* name,
                                const ResFile& fallback) {
  file = ResFile(getResFile(archive, name));
  const ResFile* modelFile = nullptr;
  if (!file.HasResTex()) {
    modelFile = &fallback;
  }
  bind(file, name, modelFile, 0);
}

void ModelDirector::ripResFile(ResFile& file, const char* name, EGG::Heap* heap,
                               bool allocTop) {
  if (!heap) {
    heap = getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM1];
  }
  file = ResFile(System::SystemManager::ripFromDisc(name, heap, allocTop, nullptr));
  bind(file, name, nullptr, 0);
}

static inline bool bindToItself(ResFile& file) { return file.Bind(file); }

// Turns the faces of every material around, for a mirrored course. A model is only turned once.
static inline void turnFaces(ResMdl model) {
  ResMdlData& data = model.ref();
  if (data.mirrorMark == nullptr) {
    for (u32 i = 0; i < model.GetResMatNumEntries(); i++) {
      ResGenMode genMode = model.GetResMat(i).GetResGenMode();
      if (genMode.GXGetCullMode() == GX_CULL_FRONT) {
        genMode.GXSetCullMode(GX_CULL_BACK);
      } else if (genMode.GXGetCullMode() == GX_CULL_BACK) {
        genMode.GXSetCullMode(GX_CULL_FRONT);
      }
    }
    data.mirrorMark = "MIRR";
  }
}

bool ModelDirector::bind(ResFile& file, const char* name, const ResFile* fallback, u32 unused) {
  bool isRevisionOk = file.CheckRevision();
  file.Init();
  bool isBound;
  if (fallback) {
    isBound = file.Bind(*fallback);
  } else {
    isBound = bindToItself(file);
  }
  if (System::GameScene::sStateFlags & System::GameScene::STATE_MIRROR) {
    for (u32 i = 0; i < file.GetResMdlNumEntries(); i++) {
      turnFaces(file.GetResMdl(i));
    }
  }
  return isRevisionOk & isBound;
}

bool ModelDirector::resFileExists(u32 archive, const char* name) {
  return getResFile(archive, name) != nullptr;
}

ResMdl ModelDirector::getResMdl(const char* name, const ResFile& file) {
  return file.GetResMdl(name);
}

ResMdl ModelDirector::getResMdl(int idx, const ResFile& file) { return file.GetResMdl(idx); }

bool ModelDirector::hasModel(const char* name, const ResFile& file) {
  return file.GetResMdl(name).IsValid();
}

bool ModelDirector::hasModel(const ResFile& file) { return file.HasResTex(); }

void ModelDirector::init(ModelType type, u32 bufferOption, Light* light, System::Mii* mii,
                         u32 resolution, s32 userData) {
  if (mSceneIdx != 1 && getScene()->mRenderer->mDrawPaths[1]) {
    enableDstAlpha();
  }
  if (light && type == MODEL_TYPE_MDL) {
    bufferOption |= ScnMdl::BUFFER_RESMATMISC;
    mFlags |= FLAG_OWN_MATERIALS;
  }
  if (bufferOption & (ScnMdl::BUFFER_RESCHAN | ScnMdl::BUFFER_RESGENMODE |
                      ScnMdl::BUFFER_RESMATMISC | ScnMdl::BUFFER_RESTEVCOLOR |
                      ScnMdl::BUFFER_RESTEV)) {
    mFlags |= FLAG_OWN_MATERIALS;
  }
  switch (mSceneIdx) {
  case 0:
    createScnMdls(type, bufferOption, mii, getScene(), mDrawPriority, resolution, userData);
    break;
  case 1:
    createScnMdls(type, bufferOption, mii, getScene(), 0, resolution, userData);
    break;
  }
  if (light && !mii) {
    setLight(light);
  }
}

void ModelDirector::createScnMdls(ModelType type, u32 bufferOption, System::Mii* mii,
                                  ScnMgr* scene, u32 drawPriority, u32 resolution, s32 userData) {
  if (mFlags & FLAG_SCREEN_SPECIFIC) {
    scene->appendScreenModel(this);
  }
  for (int i = 0; i < SCN_MDL_COUNT; i++) {
    ScnObj* scnObj = createScnObj(type, bufferOption, mii, scene, resolution, userData, i);
    setScnMdl(i, new (getScene()->mHeap, 4) EGG::ScnMdlEx(scnObj));
  }
  mCurScnMdl = mScnMdls[0];
  if (!(mFlags & FLAG_NO_INSERT)) {
    scene->insertModel(this, drawPriority);
  }
  if (!(mFlags & (FLAG_NO_PRIORITY | FLAG_NEVER_DRAWN))) {
    scene->setModelPriority(this, drawPriority);
  }
  for (int i = 0; i < SCN_MDL_COUNT; i++) {
    ScnObj* scnObj = getScnMdl(i)->mScnObj;
    if (mFlags & FLAG_NEVER_DRAWN) {
      scnObj->SetScnObjOption(ScnObj::OPTID_DISABLE_GATHER_SCNOBJ, true);
    }
    scene->mRenderer->mLightManager->mTextureManager->setTexture("lm_", getScnMdl(i & 0xff));
  }
  appendToScene();
  mFlags |= FLAG_LOADED;
}

void ModelDirector::appendToScene() { getScene()->appendModel(this); }

ScnObj* ModelDirector::createScnObj(ModelType type, u32 bufferOption, System::Mii* mii,
                                    ScnMgr* scene, u32 resolution, s32 userData, u8 idx) {
  u32 size = 0;
  ScnObj* scnObj = nullptr;
  switch (type) {
  case MODEL_TYPE_SIMPLE:
    scnObj = ScnMdlSimple::Construct(scene->mAllocator, &size, mResMdl, lbl_1_data_2020 + 1);
    break;
  case MODEL_TYPE_MDL:
    scnObj = ScnMdl::Construct(scene->mAllocator, &size, mResMdl, bufferOption, lbl_1_data_2020 + 1);
    break;
  case MODEL_TYPE_1MAT_1SHP:
    scnObj = createMat1Shp1(scene);
    break;
  case MODEL_TYPE_MII: {
    bool hasUserData = System::RKSystem::spInstance->mSceneMgr->getCurrentSceneID() == 2;
    // The second model shares the head that was made for the first.
    ScnRfl* other = idx == 1 ? mScnMdls[0]->getScnRfl() : nullptr;
    ScnRfl* head = mii->createModel(scene->mAllocatorMem2, resolution, bufferOption, other,
                                    hasUserData && userData >= 0 ? sizeof(s32) : 0);
    if (hasUserData && userData >= 0) {
      *(s32*)head->GetUserData() = userData;
    }
    scnObj = head;
    scene->mRenderer->setPriorityDrawXlu(scnObj, 7, 0);
    break;
  }
  }
  return scnObj;
}

void ModelDirector::load(const char* name, ResFile& file, Light* light) {
  mResMdl = file.GetResMdl(name);
  init(MODEL_TYPE_MDL, getBufferOption(file), light, nullptr, 0x80, -1);
}

void ModelDirector::load(int idx, ResFile& file, Light* light) {
  mResMdl = file.GetResMdl(idx);
  init(MODEL_TYPE_MDL, getBufferOption(file), light, nullptr, 0x80, -1);
}

void ModelDirector::loadSimple(const char* name, ResFile& file, Light* light) {
  mResMdl = file.GetResMdl(name);
  init(MODEL_TYPE_SIMPLE, 0, light, nullptr, 0x80, -1);
}

void ModelDirector::loadSimple(int idx, ResFile& file, Light* light) {
  mResMdl = file.GetResMdl(idx);
  init(MODEL_TYPE_SIMPLE, 0, light, nullptr, 0x80, -1);
}

void ModelDirector::loadWithOption(const char* name, ResFile& file, u32 bufferOption,
                                   Light* light) {
  mResMdl = file.GetResMdl(name);
  init(MODEL_TYPE_MDL, bufferOption | getBufferOption(file), light, nullptr, 0x80, -1);
}

void ModelDirector::loadWithOption(int idx, ResFile& file, u32 bufferOption, Light* light) {
  mResMdl = file.GetResMdl(idx);
  init(MODEL_TYPE_MDL, bufferOption | getBufferOption(file), light, nullptr, 0x80, -1);
}

void ModelDirector::loadMat1Shp1(const char* name, ResFile& file, Light* light) {
  mResMdl = file.GetResMdl(name);
  init(MODEL_TYPE_1MAT_1SHP, 0, light, nullptr, 0x80, -1);
}

#pragma push
#pragma legacy_struct_alignment on
ModelCalcCBFaceLinked* ModelDirector::loadMii(System::Mii* mii, ModelDirector* driver,
                                              u32 resolution, u32 expressions, s32 drawKind,
                                              s32 userData) {
  init(MODEL_TYPE_MII, expressions, nullptr, mii, resolution, userData);
  ModelCalcCBFaceLinked* callback =
      new (getScene()->mHeap, 4) ModelCalcCBFaceLinked(this, driver);
  for (int i = 0; i < SCN_MDL_COUNT; i++) {
    ScnRfl* head = mScnMdls[i]->getScnRfl();
    head->SetFogIdx(0);
    if (userData >= 0) {
      if (driver->mLight) {
        head->SetLightSetIdx(driver->mLight->mLightSetIdx);
      } else {
        head->SetLightSetIdx(0);
      }
    } else {
      head->SetLightSetIdx(0);
    }
    GXColor ambient = {255, 255, 255, 255};
    head->SetAmbientColor(ambient);
    switch (drawKind) {
    case 0:
      head->SetDrawProc(fn_1_9FAD4);
      break;
    case 1:
      head->SetDrawProc(fn_1_9FD00);
      break;
    case 2:
      head->SetDrawProc(fn_1_9FEE8);
      break;
    }
  }
  if (driver->mLight) {
    setLight(driver->mLight);
    for (int i = 0; i < SCN_MDL_COUNT; i++) {
      const s8 idx = mLight->mLightSetIdx;
      mScnMdls[i]->getScnRfl()->SetLightSetIdx(idx);
    }
  }
  // The driver's own face is replaced by the head.
  ResNode face = driver->getResMdl().GetResNode("face_1");
  if (face.IsValid()) {
    face.SetVisibility(false);
  }
  return callback;
}
#pragma pop

void ModelDirector::setMii(System::Mii* mii) {
  if (mCurScnMdl->getScnRfl()) {
    for (int i = 0; i < SCN_MDL_COUNT; i++) {
      mii->setupModel(mScnMdls[i]->getScnRfl(), i == 0 ? nullptr : mScnMdls[0]->getScnRfl());
    }
  }
}

ScnObj* ModelDirector::createMat1Shp1(ScnMgr* scene) {
  u32 size;
  ResMat mat = mResMdl.GetResMat(0);
  ResShp shp = mResMdl.GetResShp(0);
  return ScnMdl1Mat1Shp::Construct(scene->mAllocator, &size, mat, shp, true);
}

u32 ModelDirector::getBufferOption(const ResFile& file) {
  u32 option = 0;
  if (file.HasResAnmVis()) {
    option |= ScnMdl::ANM_VIS;
  }
  if (file.HasResAnmTexPat()) {
    option |= ScnMdl::ANM_TEXPAT;
  }
  if (file.HasResAnmTexSrt()) {
    option |= ScnMdl::ANM_TEXSRT;
  }
  if (file.HasResAnmClr() || (mFlags & FLAG_COLOR_ANM)) {
    option |= ScnMdl::ANM_MATCLR;
  }
  if (file.HasResAnmShp()) {
    option |= ScnMdl::ANM_SHP;
  }
  return option;
}

void ModelDirector::setVisible(bool visible) {
  if (visible != ((mFlags & FLAG_VISIBLE) != 0)) {
    if (visible) {
      attachToScene();
    } else {
      detachFromScene();
    }
    if (visible) {
      mFlags |= FLAG_VISIBLE;
    } else {
      mFlags &= ~FLAG_VISIBLE;
    }
  }
}

void ModelDirector::setDraw(bool draw) {
  if (draw != ((mFlags & FLAG_DRAWN) != 0) && (mFlags & FLAG_VISIBLE)) {
    setTransparent(draw);
    if (draw) {
      mFlags |= FLAG_DRAWN;
    } else {
      mFlags &= ~FLAG_DRAWN;
    }
  }
}

void ModelDirector::setSceneParameter(u32 value) { getScene()->_94 = value; }

void ModelDirector::updateScreen(u32 screen) {
  if (!(mClipFlags & (u16)(1 << screen))) {
    bool isEnabled = isScreenEnabled(screen);
    for (int i = 0; i < SCN_MDL_COUNT; i++) {
      setScnMdlOptions(mScnMdls[i]->mScnObj, isEnabled, true);
    }
    if (!isEnabled) {
      mClipFlags |= CLIP_FLAG_SCREEN_HIDDEN;
    } else {
      mClipFlags &= ~CLIP_FLAG_SCREEN_HIDDEN;
    }
  }
}

void ModelDirector::enableScreen(u32 screen) { mFlags |= FLAG_SCREEN_0 << screen; }

void ModelDirector::disableScreen(u32 screen) { mFlags &= ~(FLAG_SCREEN_0 << screen); }

bool ModelDirector::isScreenEnabled(u32 screen) const {
  return (mFlags & (FLAG_SCREEN_0 << screen)) != 0;
}

void ModelDirector::enablePlayerScreen(u32 screen) { enableScreen(screen); }

bool ModelDirector::isPlayerScreenEnabled(u32 screen) const {
  return (mFlags & (FLAG_SCREEN_0 << screen)) != 0;
}

void ModelDirector::setScnMdlOptions(ScnObj* scnObj, bool rendered, bool onlyDisableDraw) {
  bool isDisabled = !rendered;
  if (!onlyDisableDraw) {
    scnObj->SetScnObjOption(ScnObj::OPTID_DISABLE_GATHER_SCNOBJ, isDisabled);
    if (!(mFlags & FLAG_CLIP_KEEPS_WORLD)) {
      scnObj->SetScnObjOption(ScnObj::OPTID_DISABLE_CALC_WORLD, isDisabled);
    }
    scnObj->SetScnObjOption(ScnObj::OPTID_DISABLE_CALC_MAT, isDisabled);
    scnObj->SetScnObjOption(ScnObj::OPTID_DISABLE_CALC_VTX, isDisabled);
  }
  scnObj->SetScnObjOption(ScnObj::OPTID_DISABLE_CALC_VIEW, isDisabled);
  scnObj->SetScnObjOption(ScnObj::OPTID_DISABLE_DRAW_OPA, isDisabled);
  scnObj->SetScnObjOption(ScnObj::OPTID_DISABLE_DRAW_XLU, isDisabled);
}

void ModelDirector::detachFromScene() {
  if (!(mFlags & FLAG_DETACHED)) {
    for (int i = 0; i < SCN_MDL_COUNT; i++) {
      mScnGroups[i]->Remove(mScnMdls[i]->mScnObj);
    }
    mFlags |= FLAG_DETACHED;
  }
}

void ModelDirector::attachToScene() {
  if (mFlags & FLAG_DETACHED) {
    for (int i = 0; i < SCN_MDL_COUNT; i++) {
      mScnGroups[i]->PushBack(mScnMdls[i]->mScnObj);
    }
    mFlags &= ~FLAG_DETACHED;
  }
}

bool ModelDirector::hasNoAnimation(const ResFile& file) {
  bool ret = false;
  if (!file.HasResAnmChr() && !file.HasResAnmVis() && !file.HasResAnmTexPat() &&
      !file.HasResAnmTexSrt() && !file.HasResAnmClr() && !file.HasResAnmShp() &&
      !file.HasResAnmScn()) {
    ret = true;
  }
  return ret;
}

bool ModelDirector::isMat1Shp1(ResMdl model) {
  bool ret = false;
  bool isSingle = false;
  if (model.GetResShpNumEntries() == 1 && model.GetResMatNumEntries() == 1) {
    isSingle = true;
  }
  if (isSingle) {
    ResTev tev = mResMdl.GetResMat(0).GetResTev();
    if (!tev.GXGetIndTexOrder(GX_INDTEXSTAGE0, nullptr, nullptr)) {
      ret = true;
    }
  }
  return ret;
}

inline bool ModelDirector::isStaticMat1Shp1(const ResFile& file) {
  bool ret = false;
  if (hasNoAnimation(file)) {
    if (isMat1Shp1(getResMdl())) {
      ret = true;
    }
  }
  return ret;
}

inline bool ModelDirector::canUseMat1Shp1(const ResFile& file) { return isStaticMat1Shp1(file); }

ModelType ModelDirector::getModelType(ModelType type, const ResFile& file) {
  if (canUseMat1Shp1(file)) {
    type = MODEL_TYPE_1MAT_1SHP;
  }
  return type;
}

void ModelDirector::selectScnMdl(u32 idx) {
  mCurScnMdl = mScnMdls[idx];
  if (mAnmDirector) {
    mAnmDirector->setModel(mScnMdls[idx]->getScnMdlSimple());
    for (int i = 0; (u8)i < lbl_1_data_2030; i++) {
      mAnmDirector->update();
    }
  }
}

void ModelDirector::updateClipDistance(u32 screen) {
  if (!(mFlags & (FLAG_CLIP_DISTANCE | FLAG_CLIP_NEAR | FLAG_CLIP_FAR))) {
    return;
  }
  if (mFlags & FLAG_NO_CLIP_DISTANCE) {
    return;
  }
  bool isClipped = false;
  if (mFlags & (FLAG_CLIP_NEAR | FLAG_CLIP_FAR)) {
    if (mFlags & FLAG_CLIP_BY_SCREEN) {
      if (mFlags & FLAG_CLIP_NEAR) {
        if (!(mFlags & (FLAG_SCREEN_0 << screen))) {
          isClipped = true;
        }
      } else {
        if (mFlags & (FLAG_SCREEN_0 << screen)) {
          isClipped = true;
        }
      }
      if (!isClipped) {
        isClipped = mClipInfo->mCameraDistanceSquared[screen] > mClipDistance->mDistanceSquared;
      }
    } else if (mFlags & FLAG_CLIP_NEAR) {
      isClipped = mClipInfo->mCameraDistanceSquared[screen] > mClipDistance->mDistanceSquared;
    } else {
      isClipped = mClipInfo->mCameraDistanceSquared[screen] <= mClipDistance->mDistanceSquared;
    }
  } else {
    isClipped = mClipInfo->mCameraDistanceSquared[screen] > mClipDistance->mDistanceSquared;
  }
  if (isClipped) {
    mClipDistance->setClipped(screen);
  } else {
    mClipDistance->resetClipped(screen);
  }
}

void ModelDirector::updateClip() {
  if (isShown()) {
    bool isHidden = false;
    if (mClipInfo->isClipped()) {
      isHidden = true;
    }
    if (mFlags & (FLAG_CLIP_DISTANCE | FLAG_CLIP_NEAR | FLAG_CLIP_FAR)) {
      if (!(~mClipDistance->mClippedScreens & 0xf)) {
        isHidden = true;
      }
    }
    if (isHidden != ((mClipFlags & CLIP_FLAG_HIDDEN) != 0)) {
      for (int i = 0; i < SCN_MDL_COUNT; i++) {
        setScnMdlOptions(mScnMdls[i]->mScnObj, !isHidden, false);
      }
      if (isHidden) {
        mClipFlags |= CLIP_FLAG_HIDDEN | CLIP_FLAG_SCREENS;
      } else {
        mClipFlags &= ~(CLIP_FLAG_HIDDEN | CLIP_FLAG_SCREENS);
      }
    }
  }
}

void ModelDirector::updateClip(u32 screen) {
  if (isShown() && !(mClipFlags & CLIP_FLAG_HIDDEN)) {
    bool isHidden = false;
    if (((const u8*)&mClipInfo->mFlags)[screen] & 1) {
      isHidden = true;
    }
    if (mFlags & (FLAG_CLIP_DISTANCE | FLAG_CLIP_NEAR | FLAG_CLIP_FAR)) {
      if (mClipDistance->isClipped(screen)) {
        isHidden = true;
      }
    }
    if (screen == 0 || isHidden != ((mClipFlags & CLIP_FLAG_SCREEN_HIDDEN) != 0)) {
      for (int i = 0; i < SCN_MDL_COUNT; i++) {
        setScnMdlOptions(mScnMdls[i]->mScnObj, !isHidden, true);
      }
      if (isHidden) {
        mClipFlags |= CLIP_FLAG_SCREEN_HIDDEN;
      } else {
        mClipFlags &= ~CLIP_FLAG_SCREEN_HIDDEN;
      }
    }
    if (isHidden) {
      mClipFlags |= (u16)(1 << screen);
    } else {
      mClipFlags &= ~(u16)(1 << screen);
    }
  } else {
    mClipFlags |= CLIP_FLAG_SCREEN_HIDDEN;
  }
}

void ModelDirector::mirror(ResMdl model) {
  ResMdlData& data = model.ref();
  if (data.mirrorMark == nullptr) {
    for (u32 i = 0; i < model.GetResMatNumEntries(); i++) {
      ResGenMode genMode = model.GetResMat(i).GetResGenMode();
      if (genMode.GXGetCullMode() == GX_CULL_FRONT) {
        genMode.GXSetCullMode(GX_CULL_BACK);
      } else if (genMode.GXGetCullMode() == GX_CULL_BACK) {
        genMode.GXSetCullMode(GX_CULL_FRONT);
      }
    }
    data.mirrorMark = "MIRR";
  }
}

void ModelDirector::enableDstAlpha() {
  if (mResMdl.IsValid()) {
    for (u32 i = 0; i < getResMdl().GetResMatNumEntries(); i++) {
      ResMatPix pix = getResMdl().GetResMat(i).GetResMatPix();
      pix.GXSetDstAlpha(true, 0);
    }
  }
}

void ModelDirector::setLightSetIdx(int idx) {
  if (mCurScnMdl->getScnRfl()) {
    mCurScnMdl->getScnRfl()->SetLightSetIdx(idx);
  } else {
    for (int i = 0; i < SCN_MDL_COUNT; i++) {
      EGG::ScnMdlEx* scnMdl = mScnMdls[i];
      for (u16 j = 0; j < scnMdl->getResMdl().GetResMatNumEntries(); j++) {
        scnMdl->getResMatMisc(j).SetLightSetIdx(idx);
      }
    }
  }
}

AnmDirector* ModelDirector::replaceAnmDirector() {
  AnmDirector* anmDirector = newAnmDirector();
  mAnmDirector->findModel();
  return anmDirector;
}

void ModelDirector::createAnmDirector(bool findModel) {
  if (!mAnmDirector) {
    mAnmDirector = newAnmDirector();
  }
  if (findModel) {
    mAnmDirector->findModel();
  }
}

AnmDirector* ModelDirector::newAnmDirector() {
  if (mFlags & FLAG_ADDED_CHRS) {
    return new (getScene()->mHeap, 4) AnmDirectorAddedChrs(this, 2);
  }
  return new (getScene()->mHeap, 4) AnmDirector(this);
}

void ModelDirector::setSoundActor(Audio::LinkedRaceActor* actor) {
  createAnmDirector(false);
  mAnmDirector->mSoundActor = actor;
}

void ModelDirector::linkAnimation(u16 idx, ResFile file, const char* name, AnmType type,
                                  bool blend, const char* soundFile, s32 soundArchive,
                                  u8 playerIdx) {
  createAnmDirector(true);
  ScnMgr* scene = getScene();
  mAnmDirector->linkAnimation(idx, scene->mHeap, scene->mAllocator, mResMdl, file, name, type,
                              blend, soundFile, soundArchive, playerIdx);
}

void ModelDirector::linkAnimation(u16 idx, ResFile file, u32 fileIdx, AnmType type) {
  createAnmDirector(true);
  ScnMgr* scene = getScene();
  mAnmDirector->linkAnimation(idx, scene->mHeap, scene->mAllocator, mResMdl, file, fileIdx, type);
}

void ModelDirector::linkNodeAnimation(u16 idx, ResFile file, const char* name, int excludeNode,
                                      const char* nodeName) {
  createAnmDirector(true);
  ScnMgr* scene = getScene();
  mAnmDirector->linkNodeAnimation(idx, scene->mHeap, scene->mAllocator, mResMdl, file, name,
                                  ANM_TYPE_CHR, nodeName, excludeNode);
}

void ModelDirector::linkEmptyAnimation(u16 idx) {
  createAnmDirector(true);
  mAnmDirector->linkEmptyAnimation(idx);
}

void ModelDirector::linkAnimations(ResFile& file, const char* name) {
  u16 idx = 0;
  if (file.GetResAnmChr(name).IsValid()) {
    linkAnimation(idx++, file, name, ANM_TYPE_CHR, false, nullptr, 9, 0);
  }
  if (file.GetResAnmClr(name).IsValid()) {
    linkAnimation(idx++, file, name, ANM_TYPE_CLR, false, nullptr, 9, 0);
  }
  if (file.GetResAnmTexSrt(name).IsValid()) {
    linkAnimation(idx++, file, name, ANM_TYPE_TEX_SRT, false, nullptr, 9, 0);
  }
  if (file.GetResAnmTexPat(name).IsValid()) {
    linkAnimation(idx++, file, name, ANM_TYPE_TEX_PAT, false, nullptr, 9, 0);
  }
  if (file.GetResAnmShp(name).IsValid()) {
    linkAnimation(idx++, file, name, ANM_TYPE_SHP, false, nullptr, 9, 0);
  }
}

void ModelDirector::linkAllAnimations(ResFile& file) {
  u16 idx = 0;
  for (u32 i = 0; i < file.GetResAnmChrNumEntries(); i++) {
    file.GetResAnmChr(i);
    linkAnimation(idx++, file, i, ANM_TYPE_CHR);
  }
  for (u32 i = 0; i < file.GetResAnmClrNumEntries(); i++) {
    file.GetResAnmClr(i);
    linkAnimation(idx++, file, i, ANM_TYPE_CLR);
  }
  for (u32 i = 0; i < file.GetResAnmTexSrtNumEntries(); i++) {
    file.GetResAnmTexSrt(i);
    linkAnimation(idx++, file, i, ANM_TYPE_TEX_SRT);
  }
  for (u32 i = 0; i < file.GetResAnmTexPatNumEntries(); i++) {
    file.GetResAnmTexPat(i);
    linkAnimation(idx++, file, i, ANM_TYPE_TEX_PAT);
  }
  for (u32 i = 0; i < file.GetResAnmShpNumEntries(); i++) {
    file.GetResAnmShp(i);
    linkAnimation(idx++, file, i, ANM_TYPE_SHP);
  }
  if (mAnmDirector) {
    mAnmDirector->addBlendToModel(ANM_TYPE_CHR);
    mAnmDirector->addBlendToModel(ANM_TYPE_CLR);
    mAnmDirector->addBlendToModel(ANM_TYPE_TEX_SRT);
    mAnmDirector->addBlendToModel(ANM_TYPE_TEX_PAT);
    mAnmDirector->addBlendToModel(ANM_TYPE_SHP);
  }
}

void ModelDirector::prepareAllAnimations() {
  if (mAnmDirector) {
    AnmDirector* anmDirector = mAnmDirector;
    u16 count = nw4r::ut::List_GetSize(&anmDirector->mAnms);
    for (u16 i = 0; i < count; i++) {
      mAnmDirector->play(i, 0.0f, 1.0f);
    }
  }
}

bool ModelDirector::isBlendingChr() const { return mAnmDirector->isBlending(ANM_TYPE_CHR); }

f32 ModelDirector::getChrBlendWeight() const {
  return mAnmDirector->mBlends[ANM_TYPE_CHR]->getWeight(1);
}

void ModelDirector::func_4EEF8(int mode) { mCurScnMdl->func_80230ae0(mode); }

void ModelDirector::setLight(Light* light) {
  mLight = light;
  setLightSetIdx(light->mLightSetIdx);
}

ScnMgr* ModelDirector::getScene() {
  ScnMgr* scene = nullptr;
  switch (mSceneIdx) {
  case 0:
    scene = ScnMgr::sInstance[0];
    break;
  case 1:
    scene = ScnMgr::sInstance[1];
    break;
  }
  return scene;
}

void ModelDirector::removeFromParents() {
  for (int i = 0; i < SCN_MDL_COUNT; i++) {
    mScnMdls[i]->mScnObj->DetachFromParent();
  }
}

static inline void setDisabled(ScnObj* scnObj, bool isDisabled) {
  scnObj->SetScnObjOption(ScnObj::OPTID_DISABLE_DRAW_OPA, isDisabled);
  scnObj->SetScnObjOption(ScnObj::OPTID_DISABLE_DRAW_XLU, isDisabled);
}
void ModelDirector::setTransparent(bool transparent) {
  bool isDisabled = !transparent;
  for (int i = 0; i < SCN_MDL_COUNT; i++) {
    setDisabled(getScnObj(i), isDisabled);
  }
}

void ModelDirector::replaceTexture(const char* name, const GXTexObj* texture) {
  u32 indices[0x100];
  mCurScnMdl->replaceTexture(name, texture, false, indices, 0xff, false);
}

bool ModelDirector::replaceTexture(ResMdl model, const char* name, const GXTexObj* texture) {
  bool isReplaced = false;
  for (u32 i = 0; i < model.GetResMatNumEntries(); i++) {
    u32 indices[0xff];
    ResMat mat = model.GetResMat(i);
    bool isInMaterial = (u16)G3DUtility_setMaterialTexObj(&mat, 0, name, texture, false, indices, 0xff) != 0;
    if (!isReplaced && isInMaterial) {
      isReplaced = true;
    }
  }
  return isReplaced;
}

void ModelDirector::setDrawPriority(u32 drawPriority) {
  getScene()->updateModelPriority(this, drawPriority);
}

void ModelDirector::setKColorAlpha(_GXTevKColorID id, u8 alpha) {
  for (int i = 0; i < SCN_MDL_COUNT; i++) {
    setKColorAlpha(mScnMdls[i]->getScnMdl(), id, alpha);
  }
}

void ModelDirector::setCurrentKColorAlpha(_GXTevKColorID id, u8 alpha) {
  setKColorAlpha(mCurScnMdl->getScnMdl(), id, alpha);
}

void ModelDirector::setKColorAlpha(ScnMdl* model, _GXTevKColorID id, u8 alpha) {
  for (u32 i = 0; i < getResMdl().GetResMatNumEntries(); i++) {
    ScnMdl::CopiedMatAccess access(model, i);
    ResMatTevColor tevColor = access.GetResMatTevColorEx();
    GXColor color;
    tevColor.GXGetTevKColor(id, &color);
    color.a = alpha;
    tevColor.GXSetTevKColor(id, color);
    tevColor.EndEdit();
  }
}

void ModelDirector::removeFromScene() {
  if (mFlags & FLAG_LOADED) {
    setVisible(false);
    getScene()->removeModel(this);
  }
}

void ModelDirector::setAnmDirector(AnmDirector* anmDirector, bool stopCurrent) {
  if (stopCurrent && mAnmDirector) {
    for (u32 i = 0; i < ANM_TYPE_COUNT; i++) {
      mAnmDirector->stop((AnmType)(u8)i);
    }
  }
  mAnmDirector = anmDirector;
}

void ModelDirector::getScale(EGG::Vector3f& scale) const { mCurScnMdl->getScale(scale); }

void ModelDirector::setScale(f32 scale) {
  EGG::Vector3f vec;
  vec.x = scale;
  vec.y = scale;
  vec.z = scale;
  setScale(vec);
}
