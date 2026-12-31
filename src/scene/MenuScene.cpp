#include <rk_types.h>
#include <egg/core/eggExpHeap.hpp>
#include <egg/core/eggSceneManager.hpp>
#include <net/packets/SELECT.hpp>
#include <system/GameScene.hpp>
#include <system/MenuModelMgr.hpp>
#include <system/Nwc24Manager.hpp>
#include <system/ResourceManager.hpp>
#include <ui/section/SectionMgr.hpp>

using Net::SELECTHandler;
using System::GameScene;
using System::MultiDvdArchive;
using System::ResourceChannelID;
using System::ResourceManager;
using UI::SectionMgr;

extern "C" {

void __ct__Q26System9GameSceneFv(void* self, const char* name);
void __dt__Q26System9GameSceneFv(void* self, s32 dtor);
void calc__Q26System9GameSceneFv(void* self);
void draw__Q26System9GameSceneFv(void* self);
void enter__Q26System9GameSceneFv(void* self);
void exit__Q26System9GameSceneFv(void* self);
void reinit__Q26System9GameSceneFv(void* self);
void incoming_childDestroy__Q23EGG5SceneFv(void* self);
void outgoing_childCreate__Q23EGG5SceneFv(void* self);
void isSpectating__Q26System9GameSceneFv(void* self);
void getSpectatingCalcCount__Q26System9GameSceneFv(void* self);
void onReinit__Q26System9GameSceneFv(void* self);
void onSpectatingEnd__Q26System9GameSceneFv(void* self);
void getScreenCount__Q26System9GameSceneFv(void* self);
void stopsWhilePaused__Q26System9GameSceneFv(void* self);
void isPaused__Q26System9GameSceneFv(void* self);
void vf58__Q26System9GameSceneFv(void* self);
void vf5c__Q26System9GameSceneFv(void* self);

u32 AudioGameHeap_setType(void* snd, s32 arg);
void SomethingSound_createInstance(void* snd, EGG::ExpHeap* heap);
void Kart_initParamBinsFromRace(void);
void MenuModelMgr_createInstance(void);
void MiiRenderMgr_createInstance(void);
void MiiRenderMgr_init(void* obj, s32 arg);
void MiiRenderMgr_init2(void* obj);
void MiiRenderMgr_initMenuModels(void* obj);
void MenuModelMgr_start(MenuModelMgr* obj);
void fn_1_8DC98(void);
void MiiRenderMgr_destroyInstance(void);
void MenuModelMgr_update(MenuModelMgr* obj);

extern void* lbl_1_bss_4C70;
extern void* lbl_1_bss_5710;

extern void* lbl_1_data_16B0[24];

void* MenuScene_construct(GameScene* self) {
  __ct__Q26System9GameSceneFv(
      self, "\x83\x81\x83\x6a\x83\x85\x81\x5b\x83\x56\x81\x5b\x83\x93");
  *(void**)self = lbl_1_data_16B0;
  return self;
}

void* MenuScene_destroy(GameScene* self, s32 dtor) {
  if (self != nullptr) {
    __dt__Q26System9GameSceneFv(self, 0);
    if (dtor > 0) {
      operator delete(self);
    }
  }
  return self;
}

void MenuScene_initSLoaders(GameScene* self) {
  GameScene* gs = getGameScene();
  MultiDvdArchive* res = ResourceManager::getInstance()->load(
      (ResourceChannelID)5, gs->mArchiveHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM2], nullptr);
  self->addArchive(res, 5);

  if (SectionMgr::sInstance->nextSectionHasDriverModel()) {
    gs = getGameScene();
    res = ResourceManager::getInstance()->load(
        (ResourceChannelID)6, gs->mArchiveHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM2], nullptr);
    self->addArchive(res, 6);
  }

  if (SectionMgr::sInstance->nextSectionHasBackModel()) {
    gs = getGameScene();
    res = ResourceManager::getInstance()->load(
        (ResourceChannelID)8, gs->mArchiveHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM2], nullptr);
    self->addArchive(res, 8);
  }

  gs = getGameScene();
  res = ResourceManager::getInstance()->load(
      (ResourceChannelID)4, gs->mArchiveHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM2], nullptr);
  self->addArchive(res, 4);
}

void MenuScene_createSubsystems(GameScene* self) {
  EGG::SceneManager::sHeapOptionFlg = 1;

  getGameScene()->mStructHeaps.setGroupIdAll(8);
  EGG::Heap* parentHeap = getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM2];
  EGG::ExpHeap* sndHeap = EGG::ExpHeap::create(
      AudioGameHeap_setType(lbl_1_bss_4C70, 0), parentHeap, 0);
  self->mSoundHeap = sndHeap;
  SomethingSound_createInstance(lbl_1_bss_4C70, sndHeap);
  getGameScene()->mStructHeaps.setGroupIdAll(0);

  Kart_initParamBinsFromRace();

  getGameScene()->mStructHeaps.setGroupIdAll(3);
  MenuModelMgr_createInstance();
  getGameScene()->mStructHeaps.setGroupIdAll(0);

  getGameScene()->mStructHeaps.setGroupIdAll(6);
  MiiRenderMgr_createInstance();
  MiiRenderMgr_init(lbl_1_bss_5710, 1);
  MiiRenderMgr_init2(lbl_1_bss_5710);
  MiiRenderMgr_initMenuModels(lbl_1_bss_5710);
  SectionMgr::sInstance->loadSection();
  getGameScene()->mStructHeaps.setGroupIdAll(0);
}

void MenuScene_onEnterEnd(void) {
  MenuModelMgr_start(MenuModelMgr::sInstance);
  SectionMgr::sInstance->enterSection();
}

void MenuScene_onExit(void) {
  SectionMgr::sInstance->exitSection();
  fn_1_8DC98();
  MiiRenderMgr_destroyInstance();
}

void MenuScene_vf30(void) {
  System::ptr_Nwc24Manager->update();
  SectionMgr::sInstance->menuUpdate();
  if (SELECTHandler::getInstance() != nullptr) {
    SELECTHandler::getInstance()->update();
  }
  MenuModelMgr_update(MenuModelMgr::sInstance);
}

void* lbl_1_data_16B0[24] = {
    nullptr,
    nullptr,
    (void*)&MenuScene_destroy,
    (void*)&calc__Q26System9GameSceneFv,
    (void*)&draw__Q26System9GameSceneFv,
    (void*)&enter__Q26System9GameSceneFv,
    (void*)&exit__Q26System9GameSceneFv,
    (void*)&reinit__Q26System9GameSceneFv,
    (void*)&incoming_childDestroy__Q23EGG5SceneFv,
    (void*)&outgoing_childCreate__Q23EGG5SceneFv,
    (void*)&isSpectating__Q26System9GameSceneFv,
    (void*)&getSpectatingCalcCount__Q26System9GameSceneFv,
    (void*)&MenuScene_vf30,
    (void*)&MenuScene_onExit,
    (void*)&MenuScene_initSLoaders,
    (void*)&MenuScene_onEnterEnd,
    (void*)&onReinit__Q26System9GameSceneFv,
    (void*)&MenuScene_createSubsystems,
    (void*)&onSpectatingEnd__Q26System9GameSceneFv,
    (void*)&getScreenCount__Q26System9GameSceneFv,
    (void*)&stopsWhilePaused__Q26System9GameSceneFv,
    (void*)&isPaused__Q26System9GameSceneFv,
    (void*)&vf58__Q26System9GameSceneFv,
    (void*)&vf5c__Q26System9GameSceneFv,
};

} // extern "C"
