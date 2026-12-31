// Structure informed by Kinoko (MIT): https://github.com/vabold/Kinoko
// (source/game/scene/RootScene.cc).

#include <system/ChannelInstaller.hpp>
#include <system/InitScene.hpp>
#include <system/RaceConfig.hpp>
#include <system/SceneCreatorDynamic.hpp>
#include <util/Random.hpp>

inline void* operator new(size_t, void* p) {
  return p;
}

System::InitScene* System::InitScene::spInstance;

namespace {
struct Color4 {
  u8 r, g, b, a;
};

struct VirtualObj44 {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void call44(s32 arg);
};

struct BaseSystemObj {
  virtual u8** getVideo();
};

struct RKSystemObj {
  virtual void v0();
  virtual void* getSysHeap();
};

struct GroupSizeRecords {
  EGG::ExpHeap::GroupSizeRecord records[3];
};

struct SaveDataBusy {
  u8 pad[0x25000];
  volatile u8 busy;
  u8 pad2[3];
  volatile u32 status;
};
} // namespace

extern "C" {

void __ct__Q23EGG5SceneFv(void* self);
void __dt__Q23EGG5SceneFv(void* self, s32 dtor);
void __ct__Q33EGG7ExpHeap15GroupSizeRecordFv(void* rec);
void setGroupIdAll__14HeapCollectionFl(void* hc, s32 id);
void* create__Q23EGG7ExpHeapFUlPQ23EGG4HeapUs(u32 size, void* parentHeap, u16 optFlag);
void* __nw__FUlPQ23EGG4Heapi(u32 size, void* heap, s32 align);

void createInstance__Q26System15ResourceManagerFv(void);
void init__Q26System11CourseCacheFv(void* cache);
void* load__Q26System15ResourceManagerFQ26System17ResourceChannelIDPQ23EGG4HeapPCc(
    void* resMgr, s32 channelId, void* heap, const char* path);
void NandManager_initStaticInstance(void);
void createInstance__Q26System15SaveDataManagerFv(void);
void initAsync__Q26System15SaveDataManagerFv(void* mgr);
void SaveManager_getLocation(void* mgr, void* out);
void SaveDataManager_getLongitude(void* mgr, void* out);
void SaveDataManager_getLatitude(void* mgr, void* out);
void createInstance__Q26System12KPadDirectorFv(void);
void initialize__Q26System12KPadDirectorFv(void* mgr);
void initPlayerControllers__Q26System12KPadDirectorFv(void* mgr);
void calc__Q26System12KPadDirectorFv(void* mgr);
void createInstance__Q26System10MiiManagerFv(void);
void init__Q26System10MiiManagerFPQ23EGG4Heap(void* mgr, void* heap);
void* AudioManager_createInstance(void);
void AudioManager_init(void* snd, void* heap);
void createInstance__13ScnMgrCreatorFv(void);
void EffectInfo_initStaticInstance(void* mem1Heap);
void createInstance__Q26System11HomeMenuMgrFPQ23EGG4Heap(void* mem2Heap);
void RKNetController_initStaticInstance(void* mem2Heap);
void Nwc24Manager_initStaticInstance(void* mem2Heap);
void createInstance__Q22UI10SectionMgrFv(void);
void FontManager_initStaticInstance(void);
void init__Q22UI10SectionMgrFv(void* mgr);
void FontManager_init(void* mgr);
s32 getBootSectionSceneId__Q22UI10SectionMgrFv(void* sectionMgr);
void clearRaceConfig__Q26System9GameSceneFv(void);
void VISetTrapFilter(s32 enable);
void VIFlush(void);
void VIWaitForRetrace(void);
u32 OSGetTick(void);
void GfxEngine_create(u16 xfbWidth, u16 efbHeight, s32 arg);
void fn_8000A070(void* obj, void* mem2Heap, s32 arg);
void calcGroupSizes__14HeapCollectionFv(void* hc);
RKSystemObj* getStaticInstance__Q26System8RKSystemFv(void);
void changeSceneWithCreatorAfterFadeOut__Q26System14RKSceneManagerFiPQ23EGG12SceneCreator(
    void* sceneMgr, s32 id, void* creator);
void createChildScene__Q23EGG12SceneManagerFiPQ23EGG5Scene(void* sceneMgr, s32 id, void* parent);

void reinit__Q23EGG5SceneFv(void* self);
void incoming_childDestroy__Q23EGG5SceneFv(void* self);
void outgoing_childCreate__Q23EGG5SceneFv(void* self);

extern void* __vt__7RKScene[];
extern void* lbl_1_data_1078[10];
extern void* spInstance__Q26System15ResourceManager;
extern void* spInstance__Q26System12KPadDirector;
extern void* spInstance__Q26System8RKSystem;
extern SaveDataBusy* spInstance__Q26System15SaveDataManager;
extern void* spInstance__Q26System10MiiManager;
extern void* sInstance__Q22UI10SectionMgr;
extern BaseSystemObj* sSystem__Q23EGG10BaseSystem;
extern const u32 lbl_1_rodata_12888;
extern void* sInstance__Q25Audio7Manager;
extern void* lbl_1_bss_4518;
extern void* lbl_80385FF8;
extern Color4 lbl_80386F5C;
extern u32 lbl_80386F4C;

static inline EGG::ExpHeap* downcastExpHeap(EGG::Heap* heap) {
  if (heap != nullptr && heap->getHeapKind() == EGG::Heap::HEAP_KIND_EXPANDED) {
    return reinterpret_cast<EGG::ExpHeap*>(heap);
  }
  return nullptr;
}

static inline void initGroupSizeRecords(u8* self) {
  EGG::ExpHeap::GroupSizeRecord* p =
      reinterpret_cast<EGG::ExpHeap::GroupSizeRecord*>(self + 0x3c);
  EGG::ExpHeap::GroupSizeRecord* end =
      reinterpret_cast<EGG::ExpHeap::GroupSizeRecord*>(self + 0xc3c);
  do {
    __ct__Q33EGG7ExpHeap15GroupSizeRecordFv(p);
    p++;
  } while (p < end);
}

void* InitScene_construct(u8* self) {
  __ct__Q23EGG5SceneFv(self);
  *(void**)self = __vt__7RKScene;
  initGroupSizeRecords(self);
  *(void**)(self + 0x30) = nullptr;
  *(void**)(self + 0x34) = nullptr;
  *(void**)(self + 0x38) = nullptr;

  EGG::ExpHeap* a[3];
  a[0] = downcastExpHeap(*(EGG::Heap**)(self + 0x14));
  a[1] = downcastExpHeap(*(EGG::Heap**)(self + 0x18));
  a[2] = downcastExpHeap(*(EGG::Heap**)(self + 0x1c));
  *(EGG::ExpHeap**)(self + 0x30) = a[0];
  *(EGG::ExpHeap**)(self + 0x34) = a[1];
  *(EGG::ExpHeap**)(self + 0x38) = a[2];

  *(void**)self = lbl_1_data_1078;
  System::InitScene::spInstance = reinterpret_cast<System::InitScene*>(self);
  return self;
}

void* InitScene_destroy(u8* self, s32 dtor) {
  if (self != nullptr) {
    System::InitScene::spInstance = nullptr;
    if (self != nullptr) {
      __dt__Q23EGG5SceneFv(self, 0);
    }
    if (dtor > 0) {
      operator delete(self);
    }
  }
  return self;
}

void InitScene_setHeapsGroupId(u8* self, s32 groupId) {
  setGroupIdAll__14HeapCollectionFl(self + 0x30, groupId);
}

void InitScene_createArchiveMgr(u8* self, s32 initCache) {
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 0xa);
  createInstance__Q26System15ResourceManagerFv();
  if (initCache != 0) {
    init__Q26System11CourseCacheFv((u8*)spInstance__Q26System15ResourceManager + 0x588);
  }
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 0);
}

void InitScene_createGroup1Instances(u8* self) {
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 1);
  NandManager_initStaticInstance();
  createInstance__Q26System15SaveDataManagerFv();
  createInstance__Q26System12KPadDirectorFv();
  initialize__Q26System12KPadDirectorFv(spInstance__Q26System12KPadDirector);
  createInstance__Q26System10MiiManagerFv();
  System::ChannelInstaller::createInstance();
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 0);
}

void InitScene_createAudioMgr(u8* self) {
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 8);
  void* audio = AudioManager_createInstance();
  *(void**)((u8*)spInstance__Q26System8RKSystem + 0x40) = audio;
  void* sndHeap = create__Q23EGG7ExpHeapFUlPQ23EGG4HeapUs(
      lbl_1_rodata_12888 + 0x100, *(void**)(self + 0x34), 1);
  *(void**)(self + 0xc78) = sndHeap;
  AudioManager_init(sInstance__Q25Audio7Manager, sndHeap);
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 0);
}

void InitScene_createScnMgrCreator(u8* self) {
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 2);
  createInstance__13ScnMgrCreatorFv();
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 0);
}

void InitScene_createRacedata(u8* self) {
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 1);
  System::RaceConfig::createInstance();
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 0);
}

void InitScene_createEffectsMgr(u8* self) {
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 7);
  EffectInfo_initStaticInstance(*(void**)(self + 0x30));
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 0);
}

void InitScene_createHomeMenuMgr(u8* self) {
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 0xb);
  createInstance__Q26System11HomeMenuMgrFPQ23EGG4Heap(*(void**)(self + 0x34));
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 0);
}

void InitScene_createRKNetInstances(u8* self) {
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 0xd);
  RKNetController_initStaticInstance(*(void**)(self + 0x34));
  Nwc24Manager_initStaticInstance(*(void**)(self + 0x34));
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 0);
}

void InitScene_createUIInstances(u8* self) {
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 6);
  createInstance__Q22UI10SectionMgrFv();
  FontManager_initStaticInstance();
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 0);
}

void fn_1_32958(u8* self) {
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 0xe);
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 0);
}

void InitScene_createInstances(u8* self) {
  fn_1_32958(self);
  Util::Random rng;
  InitScene_createArchiveMgr(self, 1);
  switch (rng.nextU32(9)) {
  case 0:
    InitScene_createGroup1Instances(self);
    InitScene_createAudioMgr(self);
    InitScene_createScnMgrCreator(self);
    InitScene_createHomeMenuMgr(self);
    InitScene_createRacedata(self);
    InitScene_createUIInstances(self);
    InitScene_createEffectsMgr(self);
    InitScene_createRKNetInstances(self);
    break;
  case 1:
    InitScene_createAudioMgr(self);
    InitScene_createScnMgrCreator(self);
    InitScene_createHomeMenuMgr(self);
    InitScene_createRacedata(self);
    InitScene_createUIInstances(self);
    InitScene_createEffectsMgr(self);
    InitScene_createRKNetInstances(self);
    InitScene_createGroup1Instances(self);
    break;
  case 3:
    InitScene_createScnMgrCreator(self);
    InitScene_createHomeMenuMgr(self);
    InitScene_createRacedata(self);
    InitScene_createUIInstances(self);
    InitScene_createEffectsMgr(self);
    InitScene_createRKNetInstances(self);
    InitScene_createGroup1Instances(self);
    InitScene_createAudioMgr(self);
    break;
  case 4:
    InitScene_createHomeMenuMgr(self);
    InitScene_createRacedata(self);
    InitScene_createUIInstances(self);
    InitScene_createEffectsMgr(self);
    InitScene_createRKNetInstances(self);
    InitScene_createGroup1Instances(self);
    InitScene_createAudioMgr(self);
    InitScene_createScnMgrCreator(self);
    break;
  case 5:
    InitScene_createRacedata(self);
    InitScene_createUIInstances(self);
    InitScene_createEffectsMgr(self);
    InitScene_createRKNetInstances(self);
    InitScene_createGroup1Instances(self);
    InitScene_createAudioMgr(self);
    InitScene_createScnMgrCreator(self);
    InitScene_createHomeMenuMgr(self);
    break;
  case 6:
    InitScene_createUIInstances(self);
    InitScene_createEffectsMgr(self);
    InitScene_createRKNetInstances(self);
    InitScene_createGroup1Instances(self);
    InitScene_createAudioMgr(self);
    InitScene_createScnMgrCreator(self);
    InitScene_createHomeMenuMgr(self);
    InitScene_createRacedata(self);
    break;
  case 7:
    InitScene_createEffectsMgr(self);
    InitScene_createRKNetInstances(self);
    InitScene_createGroup1Instances(self);
    InitScene_createAudioMgr(self);
    InitScene_createScnMgrCreator(self);
    InitScene_createHomeMenuMgr(self);
    InitScene_createRacedata(self);
    InitScene_createUIInstances(self);
    break;
  default:
    InitScene_createRKNetInstances(self);
    InitScene_createGroup1Instances(self);
    InitScene_createAudioMgr(self);
    InitScene_createScnMgrCreator(self);
    InitScene_createHomeMenuMgr(self);
    InitScene_createRacedata(self);
    InitScene_createUIInstances(self);
    InitScene_createEffectsMgr(self);
    break;
  }
  fn_1_32958(self);
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 0);
}

void InitScene_initInstances(u8* self) {
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 1);
  clearRaceConfig__Q26System9GameSceneFv();
  (*(VirtualObj44**)((u8*)spInstance__Q26System8RKSystem + 0x50))->call44(0);

  setGroupIdAll__14HeapCollectionFl(self + 0x30, 1);
  System::RaceConfig::spInstance->init();
  initAsync__Q26System15SaveDataManagerFv(spInstance__Q26System15SaveDataManager);
  {
    SaveDataBusy* save = spInstance__Q26System15SaveDataManager;
    while (save->busy != 0) {
      VIWaitForRetrace();
    }
    (void)save->status;
  }
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 0);

  init__Q26System10MiiManagerFPQ23EGG4Heap(
      spInstance__Q26System10MiiManager, *(void**)(self + 0x34));

  setGroupIdAll__14HeapCollectionFl(self + 0x30, 6);
  init__Q22UI10SectionMgrFv(sInstance__Q22UI10SectionMgr);
  load__Q26System15ResourceManagerFQ26System17ResourceChannelIDPQ23EGG4HeapPCc(
      spInstance__Q26System15ResourceManager, 3, *(void**)(self + 0x34), nullptr);
  FontManager_init(lbl_1_bss_4518);
  setGroupIdAll__14HeapCollectionFl(self + 0x30, 0);

  u32 loc;
  u16 unkA;
  u16 unk8;
  SaveManager_getLocation(spInstance__Q26System15SaveDataManager, &loc);
  SaveDataManager_getLongitude(spInstance__Q26System15SaveDataManager, &unkA);
  SaveDataManager_getLatitude(spInstance__Q26System15SaveDataManager, &unk8);

  System::ChannelInstaller::sInstance->init(*reinterpret_cast<EGG::Heap**>(self + 0x34));
  System::ChannelInstaller::sInstance->reportInstallStatus(0);

  VISetTrapFilter(0);
  VIFlush();

  {
    u16 efbHeight = *(u16*)(*sSystem__Q23EGG10BaseSystem->getVideo() + 6);
    u16 xfbWidth = *(u16*)(*sSystem__Q23EGG10BaseSystem->getVideo() + 4);
    GfxEngine_create(xfbWidth, efbHeight, 0);
  }

  {
    Color4 c2;
    Color4 c1;
    *(u32*)&c1 = 0;
    u8* disp = *(u8**)((u8*)spInstance__Q26System8RKSystem + 0x4c);
    *(Color4*)(disp + 0x14) = c1;
    *(u32*)&c2 = 0;
    lbl_80386F5C = c2;
    lbl_80386F4C = 1;
  }

  setGroupIdAll__14HeapCollectionFl(self + 0x30, 0);
}

void* __dt__Q34nw4r2ut5ColorFv(void* self, s32 dtor) {
  if (self != nullptr && dtor > 0) {
    operator delete(self);
  }
  return self;
}

#pragma dont_inline on
void fn_1_33758(void* self) {}
#pragma dont_inline reset

void rel_main(void) {
  EGG::Heap* heap = static_cast<EGG::Heap*>(getStaticInstance__Q26System8RKSystemFv()->getSysHeap());
  EGG::SceneCreator* creator = new (heap, 4) System::SceneCreatorDynamic();
  void* sceneMgr = *(void**)((u8*)spInstance__Q26System8RKSystem + 0x54);
  changeSceneWithCreatorAfterFadeOut__Q26System14RKSceneManagerFiPQ23EGG12SceneCreator(
      sceneMgr, 0, creator);
}

void* fn_1_337C8(u8* self) {
  return *(void**)(self + 0x64);
}

void fn_1_338DC(u8* self);

void InitScene_enter(u8* self) {
  fn_8000A070(lbl_80385FF8, *(void**)(self + 0x34), 1);
  InitScene_createInstances(self);
  InitScene_initInstances(self);
  fn_1_33758(self);
  initPlayerControllers__Q26System12KPadDirectorFv(spInstance__Q26System12KPadDirector);
  calc__Q26System12KPadDirectorFv(spInstance__Q26System12KPadDirector);
  calcGroupSizes__14HeapCollectionFv(self + 0x30);
  s32 sceneId = getBootSectionSceneId__Q22UI10SectionMgrFv(sInstance__Q22UI10SectionMgr);
  createChildScene__Q23EGG12SceneManagerFiPQ23EGG5Scene(
      *(void**)((u8*)spInstance__Q26System8RKSystem + 0x54), sceneId, self);
  if (self[0xc70] != 0) {
    fn_1_338DC(self);
  }
}

void InitScene_exit(void) {}

void InitScene_calc(void) {}

void InitScene_draw(void) {}

void fn_1_338DC(u8* self) {
  u32 i = 0;
  do {
    u32 elapsed = (OSGetTick() - *(u32*)(self + 0xc74)) /
                  ((*(u32*)0x800000F8 >> 2) / 1000);
    if (elapsed >= 0x682) {
      break;
    }
    i++;
    VIWaitForRetrace();
  } while (i < 100);
}

void* lbl_1_data_1078[10] = {
    nullptr,
    nullptr,
    (void*)&InitScene_destroy,
    (void*)&InitScene_calc,
    (void*)&InitScene_draw,
    (void*)&InitScene_enter,
    (void*)&InitScene_exit,
    (void*)&reinit__Q23EGG5SceneFv,
    (void*)&incoming_childDestroy__Q23EGG5SceneFv,
    (void*)&outgoing_childCreate__Q23EGG5SceneFv,
};

} // extern "C"
