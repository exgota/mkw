// Class layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW),
// MarioKartWii/Scene/GameScene.hpp

// RKScene gets the empty functions of EGG::Scene
#define EGGSCENE_INLINEBODY
#include <system/GameScene.hpp>

#include <camera/CameraLink.hpp>
#include <effect/Items.hpp>
#include <egg/math/eggVector.hpp>
#include <host_system/RKSystem.hpp>
#include <model/ScnMgr.hpp>
#include <rvl/gx.h>
#include <rvl/gx/gxAttr.h>
#include <rvl/gx/gxBump.h>
#include <rvl/gx/gxGeometry.h>
#include <rvl/gx/gxLight.h>
#include <rvl/gx/gxPixel.h>
#include <rvl/gx/gxTev.h>
#include <rvl/gx/gxTexture.h>
#include <rvl/gx/gxTransform.h>
#include <rvl/gx/gxVert.h>
#include <rvl/mtx/mtx.h>
#include <rvl/os/os.h>
#include <rvl/os/osError.h>
#include <rvl/vi.h>
#include <sound/AudioManager.hpp>
#include <sound/RaceRSARPlayer.hpp>
#include <system/HomeMenuMgr.hpp>
#include <system/KPadDirector.hpp>
#include <system/MiiManager.hpp>
#include <system/MovieManager.hpp>
#include <system/RaceConfig.hpp>
#include <system/ResourceManager.hpp>
#include <ui/section/SectionMgr.hpp>
#include <util/Random.hpp>

namespace EGG {

// These belong in the header, but the main binary has its copies in another file
inline void Thread::onEnter() {}
inline void Thread::onExit() {}

} // namespace EGG

extern "C" {
// Both are empty
void fn_1_20B4B0(void* self);
void fn_1_20B4B4(void* self);
extern void* lbl_1_bss_51D0;

void params_reset();

int __fpclassifyf(f32 value);
}

enum { FP_NAN = 1 };

namespace System {

// Nothing calls the functions from here to the constructor.

//! @brief Move a value up to a target by a part of the distance.
bool approachFromBelow(f32& value, f32 target, f32 rate) {
  bool isMoving;
  if (value < target) {
    value += rate * (target - value);
    isMoving = true;
  } else {
    isMoving = false;
  }
  return isMoving;
}

//! @brief Move a value down to a target by a part of the distance.
bool approachFromAbove(f32& value, f32 target, f32 rate) {
  bool isMoving;
  if (value > target) {
    value += rate * (target - value);
    isMoving = true;
  } else {
    isMoving = false;
  }
  return isMoving;
}

} // namespace System

namespace EGG {

static inline bool isCloser(const Vector3f& a, const Vector3f& b, f32 distance) {
  return PSVECSquareDistance((const Vec*)&a, (const Vec*)&b) < distance * distance;
}

bool isSphereContainedInOther(const Vector3f& center, f32 radius, const Vector3f& otherCenter,
                              f32 otherRadius) {
  bool isContained = false;
  f32 distance = otherRadius - radius;
  if (distance >= 0.0f && isCloser(otherCenter, center, distance)) {
    isContained = true;
  }
  return isContained;
}

} // namespace EGG

namespace System {

bool isNan(const EGG::Vector3f& vector) {
  bool result = false;
  if (__fpclassifyf(vector.x) == FP_NAN || __fpclassifyf(vector.y) == FP_NAN ||
      __fpclassifyf(vector.z) == FP_NAN) {
    result = true;
  }
  return result;
}

// The classes of these functions are unknown.
class Unk8051A164 {
public:
  u32 get(s32 idx) const;

  u8 _00[0xd8];
  u32 _d8[1];
};

u32 Unk8051A164::get(s32 idx) const { return _d8[idx]; }

class Unk8051A174 {
public:
  bool isDone(const void* object, s32 count) const;
  u32 getB8() const;
  u32 getCC() const;

  u8 _000[0xb8];
  u32 _0b8;
  u8 _0bc[0xcc - 0xbc];
  u32 _0cc;
  u8 _0d0[0x6dc - 0xd0];
  s32 mCount;         // 0x6dc
  const void* mObject; // 0x6e0
};

bool Unk8051A174::isDone(const void* object, s32 count) const {
  bool result = false;
  if (mCount > count && (object == nullptr || object == mObject)) {
    result = true;
  }
  return result;
}

u32 Unk8051A174::getCC() const { return _0cc; }

u32 Unk8051A174::getB8() const { return _0b8; }

class Unk8051A1B4 {
public:
  bool calc();

  u8 _00[0x6c];
  f32 mSpeed;    // 0x6c
  f32 mProgress; // 0x70
};

bool Unk8051A1B4::calc() {
  mProgress += mSpeed;
  return mProgress >= 1.0f;
}

GameScene::GameScene() : mSoundHeap(nullptr) {
  mCapTexture = nullptr;
  mNextSceneId = -1;
  nw4r::ut::List_Init(&mArchiveLinks, 0);
}

GameScene::~GameScene() {}

void GameScene::fadeIn() {
  HomeMenuMgr::sInstance->mIsAllowed = true;
  if (Audio::RaceRSARPlayer::sInstance != nullptr) {
    Audio::RaceRSARPlayer::sInstance->deactivate();
  }
  VISetBlack(false);
  RKSystem::spInstance->mSceneMgr->fadeIn();
}

void GameScene::fadeOutToScene(int sceneId) {
  RKSystem::spInstance->mSceneMgr->changeSiblingSceneAfterFadeOut(sceneId);
  if (Audio::RaceRSARPlayer::sInstance != nullptr) {
    Audio::RaceRSARPlayer::sInstance->stop();
  }
  HomeMenuMgr::sInstance->mIsAllowed = false;
}

static inline GameScene* getCurrentScene() {
  GameScene* gameScene = nullptr;
  EGG::Scene* scene = RKSystem::spInstance->mSceneMgr->getCurrentScene();
  if (scene->getSceneID() != RK_SCENE_ID_GAME_START && scene->getSceneID() != RK_SCENE_ID_BOOTSTRAP) {
    gameScene = static_cast<GameScene*>(scene);
  }
  return gameScene;
}

//! @brief Set the category that memory is counted under from now on.
static inline void setGroupId(s32 id) { getCurrentScene()->mStructHeaps.setGroupIdAll(id); }

void GameScene::initInstances() {
  mHeapCount = 0;
  mWasSpectating = false;

  setGroupId(14);
  getCurrentScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM2]->becomeCurrentHeap();
  getCurrentScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM1]->becomeCurrentHeap();
  setGroupId(RK_HEAP_TAG_DEFAULT);

  setGroupId(RK_HEAP_TAG_MISC_SINGLETON);
  ScnMgr::initScn(getScreenCount());
  CameraLink::initList();
  ScnMgrCreator::sInstance->create(getSceneID());
  setGroupId(RK_HEAP_TAG_DEFAULT);

  setGroupId(RK_HEAP_TAG_EFFECT);
  Effects::Mgr::sInstance->init(getSceneID());
  setGroupId(RK_HEAP_TAG_DEFAULT);

  setGroupId(RK_HEAP_TAG_AUDIO);
  Audio::RaceRSARPlayer::createInstance(getSceneID());
  setGroupId(RK_HEAP_TAG_DEFAULT);

  createInstances();

  setGroupId(RK_HEAP_TAG_AUDIO);
  if (Audio::RaceRSARPlayer::sInstance != nullptr) {
    Audio::RaceRSARPlayer::sInstance->prepare();
  }
  setGroupId(RK_HEAP_TAG_DEFAULT);

  setGroupId(RK_HEAP_TAG_MISC_SINGLETON);
  ScnMgr::finalize();
  setGroupId(RK_HEAP_TAG_DEFAULT);

  KPadDirector::spInstance->reset();
  onEnterEnd();

  s32 size = 0x140 - mRandomSizes[0];
  if (size > 0) {
    mRandomFillers[0] = mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM1]->alloc(size, 4);
  } else {
    mRandomFillers[0] = nullptr;
  }
  size = 0x140 - mRandomSizes[1];
  if (size > 0) {
    mRandomFillers[1] = mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM2]->alloc(size, 4);
  } else {
    mRandomFillers[1] = nullptr;
  }

  mStructHeaps.lock();
  getCurrentScene()->mStructHeaps.calcGroupSizes();
  vf58();
  ScnMgr::calcAll();
  ResourceManager::getInstance()->flush();
  fadeIn();

  mIsLate = false;
  mNeedsExtraFrame = false;
  mFrame = 0;
}

void GameScene::addArchive(MultiDvdArchive* archive, s32 channel) {
  ArchiveLink* link =
      new (getCurrentScene()->mArchiveHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM2], 4) ArchiveLink;
  link->mArchive = archive;
  link->mChannel = channel;
  nw4r::ut::List_Append(&mArchiveLinks, link);
}

void GameScene::unmountArchives() {
  ArchiveLink* link = nullptr;
  while ((link = (ArchiveLink*)nw4r::ut::List_GetNext(&mArchiveLinks, link)) != nullptr) {
    ResourceManager::getInstance()->unmountMulti(link->mArchive);
    delete link;
  }
}

void GameScene::enter() {
  ResourceManager::getInstance()->_60d = true;
  mIsCapTextureShown = false;
  mIsCapRequested = false;
  if (MiiManager::spInstance != nullptr) {
    MiiManager::spInstance->mRandom.reseed();
  }

  EGG::ExpHeap* heapMem1 = HeapCollection::toExpHeap(getHeap_Mem1());
  EGG::ExpHeap* heapMem2 = HeapCollection::toExpHeap(getHeap_Mem2());
  EGG::ExpHeap* heapDebug = HeapCollection::toExpHeap(getHeap_Debug());

  {
    Util::Random random;
    mRandomSizes[0] = (random.nextU32(8) + 1) * 32;
    mRandomBlocks[0] = heapMem1->alloc(mRandomSizes[0], 4);
    mRandomSizes[1] = (random.nextU32(8) + 1) * 32;
    mRandomBlocks[1] = heapMem1->alloc(mRandomSizes[1], 4);
  }

  // The archives get all the memory for now, and give back what they do not need.
  u32 sizeMem1 = heapMem1->getAllocatableSize(4);
  u32 sizeMem2 = heapMem2->getAllocatableSize(4);
  mArchiveHeapMem1 = EGG::ExpHeap::create(sizeMem1, heapMem1, 0);
  mArchiveHeapMem2 = EGG::ExpHeap::create(sizeMem2, heapMem2, 0);
  mArchiveHeaps.set(mArchiveHeapMem1, mArchiveHeapMem2, nullptr);

  onEnter();
  MultiDvdArchive* archive = ResourceManager::getInstance()->loadUI(
      UI::SectionMgr::sInstance->getNextSectionArchiveName(), mArchiveHeapMem2);
  addArchive(archive, 2);
  mArchiveHeapMem1->adjust();
  mArchiveHeapMem2->adjust();

  mStructHeapMem1 = EGG::ExpHeap::create(heapMem1->getAllocatableSize(4), heapMem1, 1);
  mStructHeapMem2 = EGG::ExpHeap::create(heapMem2->getAllocatableSize(4), heapMem2, 1);
  if (heapDebug != nullptr) {
    mStructHeapDebug = EGG::ExpHeap::create(heapDebug->getAllocatableSize(4), heapDebug, 1);
  } else {
    mStructHeapDebug = nullptr;
  }

  mHeapCollection.lock();
  mStructHeaps.set(mStructHeapMem1, mStructHeapMem2, mStructHeapDebug);
  getCurrentScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM1]->becomeCurrentHeap();
  setGroupId(RK_HEAP_TAG_DEFAULT);

  initInstances();
  mIsPaused = false;
  ResourceManager::getInstance()->_60d = false;
}

void GameScene::setFramerate(bool is30Fps) {
  RKSystem* system = RKSystem::getStaticInstance();
  system->_69 = is30Fps;
  if (is30Fps) {
    RKSystem::spInstance->mDisplay->mMaxRetraces = 2;
  } else {
    RKSystem::spInstance->mDisplay->mMaxRetraces = 1;
  }
}

static inline bool isFading() {
  return RKSystem::spInstance->mSceneMgr->getCurrentFader()->getStatus() !=
         EGG::Fader::ESTATUS_HIDDEN;
}

void GameScene::changeScene(int sceneId) {
  if (!isFading()) {
    fadeOutToScene(sceneId);
  }
}

void GameScene::reinitAfterFadeOut() {
  RKSystem::spInstance->mSceneMgr->reinitCurrentSceneAfterFadeOut();
  if (Audio::RaceRSARPlayer::sInstance != nullptr) {
    Audio::RaceRSARPlayer::sInstance->stop();
  }
}

void GameScene::createChildScene(int sceneId) {
  RKSystem::spInstance->mSceneMgr->createChildScene(sceneId, this);
}

void GameScene::reset() {
  if (mNextSceneId >= 0) {
    return;
  }

  ScnMgr::reset();
  ResourceManager::getInstance()->flush();
  onExit();
  Audio::RaceRSARPlayer* rsarPlayer = Audio::RaceRSARPlayer::sInstance;
  if (rsarPlayer != nullptr) {
    rsarPlayer->close();
    rsarPlayer->destroyInstance();
  }
  if (mSoundHeap != nullptr) {
    mSoundHeap->destroy();
    mSoundHeap = nullptr;
  }
  params_reset();
  Effects::Mgr::sInstance->reset();
  KPadDirector::spInstance->stopAllMotors();
  HomeMenuMgr::sInstance->resetControllerData();
  if (mCapTexture != nullptr) {
    delete mCapTexture;
    mCapTexture = nullptr;
  }
}

void GameScene::exit() {
  reset();
  unmountArchives();
  ResourceManager::getInstance()->_60d = true;

  mStructHeapMem1->destroy();
  mStructHeapMem2->destroy();
  mArchiveHeapMem1->destroy();
  mArchiveHeapMem2->destroy();
  if (mStructHeapDebug != nullptr) {
    mStructHeapDebug->destroy();
  }

  setFramerate(false);
  OSReport("------------------- %d Scene Exit -------------------\n", getSceneID());
}

void GameScene::clearRaceConfig() { RaceConfig::spInstance->clear(); }

void GameScene::startSpectating() {
  mWasSpectating = true;
  sStateFlags |= STATE_SPECTATING;
}

void GameScene::endSpectating() {
  sStateFlags &= ~STATE_SPECTATING;
  mWasSpectating = false;
  onSpectatingEnd();
}

//! @brief Whether drawing the last picture took a number of frames or longer.
static inline bool isLate(u32 frames) {
  EGG::AsyncDisplay* display = RKSystem::spInstance->mDisplay;
  return display->WORD_0x6C - display->WORD_0x68 >= frames;
}

void GameScene::calc() {
  if (isSpectating()) {
    if (!mWasSpectating) {
      startSpectating();
    } else {
      KPadDirector::spInstance->calc();
      HomeMenuMgr::sInstance->calc();
      UI::SectionMgr::sInstance->calcSpectating();
      ScnMgr::calcAll();
      RKSystem::spInstance->mAudioMgr->calc();
      for (s32 i = 0; i < getSpectatingCalcCount(); i++) {
        MovieManager::waitDrawDone();
        onCalc();
        CameraLink::calcAll();
        mFrame++;
        if (!isSpectating()) {
          endSpectating();
          ScnMgr::calcAll();
          break;
        }
      }
    }
  } else {
    MovieManager::waitDrawDone();
    sStateFlags &= ~STATE_PAUSED;
    mIsPaused = isPaused();
    KPadDirector::setPaused(mIsPaused);
    KPadDirector::setRaceInputDisabled(
        UI::SectionMgr::sInstance->mCurSection->isRaceInputDisabled());
    KPadDirector::spInstance->calc();

    if (stopsWhilePaused()) {
      if (mIsPaused) {
        sStateFlags |= STATE_PAUSED;
      } else {
        onCalc();
        CameraLink::calcAll();
      }
    } else {
      onCalc();
      CameraLink::calcAll();
    }

    ScnMgr::calcAll();
    Audio::Manager::sInstance->calc();
    HomeMenuMgr::sInstance->calc();
    if (mCapTexture != nullptr) {
      mIsCapRequested = false;
      if (HomeMenuMgr::sInstance->mIsActive) {
        if (!mIsCapTextureShown) {
          mIsCapRequested = true;
        }
      } else if (mIsCapTextureShown) {
        mIsCapTextureShown = false;
      }
    }
    fn_1_20B4B0(lbl_1_bss_51D0);
    mFrame++;
  }

  if (RKSystem::getStaticInstance()->_69) {
    mIsLate = isLate(2);
  } else {
    mIsLate = isLate(1);
  }

  if (mNeedsExtraFrame) {
    RKSystem::spInstance->getDisplay()->beginFrame();
    RKSystem::spInstance->getDisplay()->endFrame();
    mNeedsExtraFrame = false;
  }
}

void GameScene::reinit() {
  reset();
  mStructHeaps.freeAll();
  mStructHeaps.unlock();
  OSReport("-------------------- %d Scene Restart --------------------\n", getSceneID());
  if (MiiManager::spInstance != nullptr) {
    MiiManager::spInstance->mRandom.restart();
  }

  if (mNextSceneId >= 0) {
    RKSystem::spInstance->mSceneMgr->changeSiblingScene(mNextSceneId);
  } else {
    onReinit();
    initInstances();
  }
}

bool GameScene::isPaused() { return HomeMenuMgr::sInstance->mIsActive; }

EGG::ExpHeap* GameScene::createHeap(u32 size, s32 parentIdx) {
  void* block = getCurrentScene()->mStructHeaps.mpHeaps[parentIdx]->alloc(size, -8);
  EGG::ExpHeap* heap = EGG::ExpHeap::create(block, size, 0);
  if (heap != nullptr) {
    mHeapCount++;
  }
  return heap;
}

void GameScene::destroyHeap(EGG::Heap* heap) {
  heap->destroy();
  mHeapCount--;
}

void GameScene::vf5c() {}

void GameScene::drawCapTexture() {
  f32 width = RKSystem::spInstance->mVideo->getRenderModeObj()->fb_width;
  f32 height = RKSystem::spInstance->mVideo->getRenderModeObj()->efb_height;

  Mtx44 projection;
  C_MTXOrtho(projection, 0.0f, height, 0.0f, width, 0.0f, -1.0f);
  GXSetViewport(0.0f, 0.0f, width, height, 0.0f, 1.0f);
  GXSetScissor(0, 0, (u16)width, (u16)height);
  GXSetProjection((const f32*)projection, 1);
  Mtx view;
  PSMTXIdentity(view);
  GXLoadPosMtxImm(view, 0);
  GXSetCurrentMtx(0);

  GXSetNumChans(1);
  GXSetBlendMode(2, 1, 0, 3);
  GXSetColorUpdate(true);
  GXSetNumIndStages(0);
  GXSetCullMode(0);

  GXClearVtxDesc();
  GXSetVtxAttrFmt(0, GX_ATTR_VTX_POS, 0, 4, 0);
  GXSetVtxDesc(GX_ATTR_VTX_POS, 1);
  GXSetVtxAttrFmt(0, GX_ATTR_VTX_TEX_COORD, 1, 1, 0);
  GXSetVtxDesc(GX_ATTR_VTX_TEX_COORD, 1);
  GXSetNumTexGens(1);
  GXSetNumTevStages(1);
  GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);

  GXTexObj texObj;
  mCapTexture->getTexObj(&texObj);
  GXLoadTexObj(&texObj, 0);
  GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
  GXSetTevOrder(0, 0, 0, 0xff);
  GXSetTevOp(GX_TEV_STAGE_ID_0, 1);

  GXBegin(0x80, 0, 4);
  GXPosition2f32(0.0f, 0.0f);
  GXTexCoord2s8(0, 0);
  GXPosition2f32(width, 0.0f);
  GXTexCoord2s8(1, 0);
  GXPosition2f32(width, height);
  GXTexCoord2s8(1, 1);
  GXPosition2f32(0.0f, height);
  GXTexCoord2s8(0, 1);
}

void GameScene::draw() {
  if (isSpectating()) {
    ScnMgr::drawAll();
    HomeMenuMgr::sInstance->draw();
    return;
  }

  if (mIsCapTextureShown) {
    drawCapTexture();
  } else {
    ScnMgr::drawAll();
  }
  if (mCapTexture != nullptr && mIsCapRequested) {
    mCapTexture->copyFromScreen(0, 0, true, (GXTexFmt)-1);
    mIsCapTextureShown = true;
  }
  HomeMenuMgr::sInstance->draw();
  fn_1_20B4B4(lbl_1_bss_51D0);
}

//! @brief The size that the picture of a texture needs. Also gives the free size of the heap.
static inline u32 getRequiredSize(EGG::Heap* heap, const EGG::CapTexture* texture, u32* freeSize) {
  u32 requiredSize = texture->getBufferSize();
  *freeSize = heap->getAllocatableSize(4);
  return requiredSize;
}

void GameScene::createCapTexture() {
  int width = RKSystem::spInstance->mVideo->getRenderModeObj()->fb_width;
  int height = RKSystem::spInstance->mVideo->getRenderModeObj()->efb_height;
  int halfWidth = width >> 1;
  int halfHeight = height >> 1;
  mCapTexture = new EGG::CapTexture(halfWidth, halfHeight, GX_TF_RGB565);
  mCapTexture->configure();
  mCapTexture->setCapFlag(EGG::CapTexture::CAP_FLAG_10);
  mCapTexture->clearCapFlag(EGG::CapTexture::CAP_FLAG_COPY_FILTER);

  u32 freeSize;
  u32 requiredSize =
      getRequiredSize(getCurrentScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM2], mCapTexture, &freeSize);
  if (freeSize > requiredSize) {
    mCapTexture->alloc(getCurrentScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM2]);
  } else {
    delete mCapTexture;
    mCapTexture = nullptr;
  }
}

} // namespace System

extern "C" System::GameScene* getGameScene() { return System::getCurrentScene(); }

namespace System {

void* SpectatingThread::run() {
  OSInitFastCast();
  OSSuspendThread(getOSThread());
  while (true) {
    RKSystem::spInstance->mDisplay->beginFrame();
    RKSystem::spInstance->mDisplay->beginRender();
    ScnMgr::drawAll();
    HomeMenuMgr::sInstance->draw();
    RKSystem::spInstance->mDisplay->endRender();
    KPadDirector::spInstance->calc();
    HomeMenuMgr::sInstance->calc();
    UI::SectionMgr::sInstance->calcSpectating();
    ScnMgr::calcAll();
    RKSystem::spInstance->mDisplay->endFrame();
    RKSystem::spInstance->mAudioMgr->calc();
  }
  return nullptr;
}

} // namespace System
