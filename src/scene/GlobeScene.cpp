#include <rk_types.h>
#include <system/GameScene.hpp>
#include <system/ResourceManager.hpp>
#include <ui/section/SectionMgr.hpp>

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

void Kart_initParamBinsFromRace(void);
void createInstance__8GlobeMgrFv(void);
void init__8GlobeMgrFUl(void* obj, s32 arg);
void MenuModelMgr_createInstance(void);
void MiiRenderMgr_createInstance(void);
void MiiRenderMgr_init(void* obj, s32 arg);
void MiiRenderMgr_init2(void* obj);
void MiiRenderMgr_initMenuModels(void* obj);
void MenuModelMgr_start(void* obj);
void reset__8GlobeMgrFv(void* obj);
void fn_1_8DC98(void);
void MiiRenderMgr_destroyInstance(void);
void destroyInstance__8GlobeMgrFv(void);
void fn_1_14B004(void);
void ServerMgr_update(void* nwc24);
void update__8GlobeMgrFv(void* obj);
void fn_1_14B058(void* obj);
void EffectMgr_update(void* effectsMgr);
void MenuModelMgr_update(void* obj);
void MiiRenderMgr_processTopAddRequest(void* obj);

extern void* sInstance__8GlobeMgr;
extern void* lbl_1_bss_5710;
extern void* sInstance__12MenuModelMgr;
extern void* lbl_1_bss_4A08;
extern void* ptr_Nwc24Manager__6System;
extern void* sInstance__Q27Effects3Mgr;

extern void* lbl_1_data_15F0[24];

void* GlobeScene_construct(GameScene* self) {
  0.0f;
  1.0f;
  __ct__Q26System9GameSceneFv(self, "\x92\x6e\x8b\x85\x8b\x56\x83\x56\x81\x5b\x83\x93");
  *(void**)self = lbl_1_data_15F0;
  return self;
}

void* GlobeScene_destroy(GameScene* self, s32 dtor) {
  if (self != nullptr) {
    __dt__Q26System9GameSceneFv(self, 0);
    if (dtor > 0) {
      operator delete(self);
    }
  }
  return self;
}

void GlobeScene_initSLoaders(GameScene* self) {
  GameScene* gs = getGameScene();
  MultiDvdArchive* res = ResourceManager::getInstance()->load(
      (ResourceChannelID)4, gs->mArchiveHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM2], nullptr);
  self->addArchive(res, 4);

  gs = getGameScene();
  res = ResourceManager::getInstance()->load(
      (ResourceChannelID)5, gs->mArchiveHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM2], nullptr);
  self->addArchive(res, 5);

  if (SectionMgr::sInstance->nextSectionHasDriverModel()) {
    gs = getGameScene();
    res = ResourceManager::getInstance()->load(
        (ResourceChannelID)6, gs->mArchiveHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM1], nullptr);
    self->addArchive(res, 6);
  }
}

void GlobeScene_createAndInitInstances(void) {
  Kart_initParamBinsFromRace();

  getGameScene()->mStructHeaps.setGroupIdAll(9);
  createInstance__8GlobeMgrFv();
  init__8GlobeMgrFUl(sInstance__8GlobeMgr, 1);
  getGameScene()->mStructHeaps.setGroupIdAll(0);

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

void GlobeScene_onEnterEnd(void) {
  MenuModelMgr_start(sInstance__12MenuModelMgr);
  SectionMgr::sInstance->enterSection();
  reset__8GlobeMgrFv(sInstance__8GlobeMgr);
}

void GlobeScene_onExit(void) {
  fn_1_8DC98();
  SectionMgr::sInstance->exitSection();
  MiiRenderMgr_destroyInstance();
  destroyInstance__8GlobeMgrFv();
  if (lbl_1_bss_4A08 != nullptr) {
    fn_1_14B004();
  }
}

void GlobeScene_vf30(void) {
  ServerMgr_update(ptr_Nwc24Manager__6System);
  SectionMgr::sInstance->menuUpdate();
  update__8GlobeMgrFv(sInstance__8GlobeMgr);
  if (lbl_1_bss_4A08 != nullptr) {
    fn_1_14B058(lbl_1_bss_4A08);
  }
  EffectMgr_update(sInstance__Q27Effects3Mgr);
  MenuModelMgr_update(sInstance__12MenuModelMgr);
  MiiRenderMgr_processTopAddRequest(lbl_1_bss_5710);
}

void* lbl_1_data_15F0[24] = {
    nullptr,
    nullptr,
    (void*)&GlobeScene_destroy,
    (void*)&calc__Q26System9GameSceneFv,
    (void*)&draw__Q26System9GameSceneFv,
    (void*)&enter__Q26System9GameSceneFv,
    (void*)&exit__Q26System9GameSceneFv,
    (void*)&reinit__Q26System9GameSceneFv,
    (void*)&incoming_childDestroy__Q23EGG5SceneFv,
    (void*)&outgoing_childCreate__Q23EGG5SceneFv,
    (void*)&isSpectating__Q26System9GameSceneFv,
    (void*)&getSpectatingCalcCount__Q26System9GameSceneFv,
    (void*)&GlobeScene_vf30,
    (void*)&GlobeScene_onExit,
    (void*)&GlobeScene_initSLoaders,
    (void*)&GlobeScene_onEnterEnd,
    (void*)&onReinit__Q26System9GameSceneFv,
    (void*)&GlobeScene_createAndInitInstances,
    (void*)&onSpectatingEnd__Q26System9GameSceneFv,
    (void*)&getScreenCount__Q26System9GameSceneFv,
    (void*)&stopsWhilePaused__Q26System9GameSceneFv,
    (void*)&isPaused__Q26System9GameSceneFv,
    (void*)&vf58__Q26System9GameSceneFv,
    (void*)&vf5c__Q26System9GameSceneFv,
};

} // extern "C"
