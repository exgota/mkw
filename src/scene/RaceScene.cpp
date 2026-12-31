// Structure informed by Kinoko (MIT): https://github.com/vabold/Kinoko
// (source/game/scene/RaceScene.cc).

#include <egg/core/eggExpHeap.hpp>
#include <kart/KartObjectManager.hpp>
#include <model/ShadowModelDirector.hpp>
#include <rk_types.h>
#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>

namespace {
// Class with non-virtual 0x10-byte base and primary vtable at +0x10
struct AwardUnkBase0 {
  u8 pad[0x10];
};
struct AwardUnk : public AwardUnkBase0 {
  virtual void v0();
  virtual void callC();
};
} // namespace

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
void vf5c__Q26System9GameSceneFv(void* self);

void __ct__Q34nw4r2ut7RomFontFv(void* romFont);
void Unload__Q34nw4r2ut7RomFontFPv(void* romFont);
void __dt__Q34nw4r2ut7RomFontFv(void* romFont, s32 dtor);

u8* getGameScene(void);
void setGroupIdAll__14HeapCollectionFl(void* hc, s32 id);
EGG::ExpHeap* create__Q23EGG7ExpHeapFUlPQ23EGG4HeapUs(u32 size, void* parentHeap, u16 optFlag);
void becomeCurrentHeap__Q23EGG4HeapFv(void* heap);

void* load__Q26System15ResourceManagerFQ26System17ResourceChannelIDPQ23EGG4HeapPCc(
    void* resMgr, s32 channelId, void* heap, const char* path);
void* loadCompetition__Q26System15ResourceManagerFQ26System8CourseIdPvUlPQ23EGG4HeapUc(
    void* resMgr, s32 courseId, void* data, u32 size, void* heap, u32 unk);
void* loadMission__Q26System15ResourceManagerFQ26System8CourseIdlPQ23EGG4Heapb(
    void* resMgr, s32 courseId, s32 missionId, void* heap, bool split);
void* loadCourse__Q26System15ResourceManagerFQ26System8CourseIdPQ23EGG4Heapb(
    void* resMgr, s32 courseId, void* heap, bool split);
void* loadKartFromArchive2__Q26System15ResourceManagerFlQ26System9VehicleIdQ26System11CharacterIdQ26System10BattleTeamQ26System8PlayModePQ23EGG4HeapPQ23EGG4Heap(
    void* resMgr, s32 playerIdx, s32 vehicleId, s32 charId, s32 team, s32 playMode,
    void* heap1, void* heap2);
void* loadKartFromArchive3__Q26System15ResourceManagerFlQ26System9VehicleIdQ26System11CharacterIdQ26System10BattleTeamQ26System8PlayModePQ23EGG4HeapPQ23EGG4Heap(
    void* resMgr, s32 playerIdx, s32 vehicleId, s32 charId, s32 team, s32 playMode,
    void* heap1, void* heap2);

s32 isLoaded__Q26System15MultiDvdArchiveFv(void* arc);
void unmount__Q26System15MultiDvdArchiveFv(void* arc);
s32 getCompetitionWrapper(void* nwc24, void* outWrapper);
void addArchive__Q26System9GameSceneFPQ26System15MultiDvdArchivel(void* self, void* arc, s32 channelId);
void setFramerate__Q26System9GameSceneFb(void* self, s32 halfFramerate);
u32 AudioGameHeap_setType(void* snd, s32 arg);
void SomethingSound_createInstance(void* snd, void* heap);
void createInstance__13CameraManagerFv(void);
void createInstance__Q26System9CourseMapFv(void);
void BattleGraph_createInstance(void);
void Raceinfo_initStaticInstance(void);
void loadRumbleSettings__Q26System12KPadDirectorFv(void* kpad);
void RenderGroupManager_createInstance(void);
void createInstance__13BoxColManagerFv(void);
void PlayerModels_initStatic(void);
void AiHolder_initStaticInstance(void);
void JugemManager_createInstance(void);
void createInstance__Q25Field11CourseModelFv(void);
void createInstance__Q24Item11ItemManagerFv(void);
void createInstance__Q25Field11RailManagerFv(void);
void MiiRenderMgr_createInstance(void);
void* createHeap__Q26System9GameSceneFUll(void* self, u32 size, s32 arg);
void MiiRenderMgr_init(void* obj, s32 arg);
void MiiRenderMgr_init2(void* obj);
void MiiRenderMgr_createTextures(void* obj);
void MiiRenderMgr_initRaceModels(void* obj);
void RaceResults_createInstance(void);
void Map2DRenderer_createInstance(void);
void createInstance__13MapObjManagerFv(void);
void EffectMgr_loadRaceEffects(void* effectsMgr);
void EffectMgr_createPlayerEffects(void* effectsMgr);
void EffectCreateEffects_items(void* effectsMgr);
void createInstance__13AwardCupModelFv(void);
void RacePauseMgr_createInstance(void);
void loadSection__Q22UI10SectionMgrFv(void* sectionMgr);
void RKNetPacketCreator_initStaticInstance(void);

void fn_1_27D434(void* driverMgr);
void initAll__10CameraLinkFv(void);
void Raceinfo_init(void* raceMgr);
void init__Q24Item11ItemManagerFv(void* itemMgr);
void init__13MapObjManagerFv(void* objMgr);
void enterSection__Q22UI10SectionMgrFv(void* sectionMgr);
void EffectMgr_initRace(void* effectsMgr);
void RKNetPacketCreator_init(void* pkt);
void AiHolder_init(void* aiMgr);
void JugemManager_init(void* jugemMgr);
void createCapTexture__Q26System9GameSceneFv(void* self);

void endGhostProxies__Q26System12KPadDirectorFv(void* kpad);
void unloadRumbleSettings__Q26System12KPadDirectorFv(void* kpad);
void RKNetPacketCreator_destroyStaticInstance(void);
void destroyInstance__13CameraManagerFv(void);
void AiHolder_destroyStaticInstance(void);
void fn_1_20DF48(void);
void fn_1_27C684(void);
void destroyInstance__13MapObjManagerFv(void);
void destroyInstance__Q25Field11RailManagerFv(void);
void RacePauseMgr_destroyInstance(void);
void destroyInstance__Q25Field11CourseModelFv(void);
void destroyInstance__Q24Item11ItemManagerFv(void);
void destroyInstance__13BoxColManagerFv(void);
void ClipInfoMgr_destroyInstance(void);
void Raceinfo_destroyStaticInstance(void);
void BattleGraph_destroyInstance(void);
void destroyInstance__Q26System9CourseMapFv(void);
void MiiRenderMgr_destroyInstance(void);
void MinimapMgr_destroyInstance(void);
void destroyInstance__13AwardCupModelFv(void);
void exitSection__Q22UI10SectionMgrFv(void* sectionMgr);
void RaceEndTallies_destroyInstance(void);

s32 fn_1_27DA00(void);
void RaceInfo_update(void* raceMgr);
s32 isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(void* raceMgr, s32 stage);
void calc__13BoxColManagerFv(void* boxCol);
void update__13MapObjManagerFv(void* objMgr);
void AiHolder_update(void* aiMgr);
void PlayerModels_update(void* driverMgr);
void JugemManager_calc(void* jugemMgr);
void calc__Q24Item11ItemManagerFv(void* itemMgr);
void updateBattle__13MapObjManagerFv(void* objMgr);
void EffectMgr_update(void* effectsMgr);
u32 nextU32__Q24Util6RandomFv(void* rng);
void update__Q22UI10SectionMgrFv(void* sectionMgr);
void calcScreenPiles__Q26Battle11CoinManagerFv(void* coinMgr);
void RKNetPacketCreator_calc(void* pkt);
void raceUpdate__Q22UI10SectionMgrFv(void* sectionMgr);
s32 fn_1_26DDC(void* raceMgr);

extern void* spInstance__Q26System15ResourceManager;
extern void* ptr_Nwc24Manager__6System;
extern void* lbl_1_bss_4C70;
extern u32 sStateFlags__Q26System9GameScene;
extern f32 lbl_1_data_201C;
extern u8* spInstance__Q26System12KPadDirector;
extern void* lbl_1_bss_5710;
extern void* sInstance__Q27Effects3Mgr;
extern void* sInstance__Q22UI10SectionMgr;
extern void* spInstance__13DriverManager;
extern void* spInstance__Q24Item11ItemManager;
extern void* spInstance__13MapObjManager;
extern void* spInstance__Q23Net17MiscPacketHandler;
extern void* spInstance__Q25Enemy9AIManager;
extern void* lbl_1_bss_51D8;
extern AwardUnk* sInstance__13AwardCupModel;
extern u8 sPaused__10CameraLink;
extern u8 lbl_1_bss_585C;
extern u8 lbl_1_bss_4AF8;
extern void* spInstance__13BoxColManager;
extern u8* sInstance__Q26System11HomeMenuMgr;
extern void* spInstance__Q26Battle11CoinManager;

extern void* lbl_1_data_1650[24];

void* RaceScene_construct(u8* self) {
  0.0f;
  1.1920929e-7f;
  -1.0f;
  299.0f;
  1.9f;
  10.0f;
  0.5f;
  1.0f;
  __ct__Q26System9GameSceneFv(self, "\x83\x8c\x81\x5b\x83\x58\x83\x56\x81\x5b\x83\x93");
  *(void**)self = lbl_1_data_1650;
  __ct__Q34nw4r2ut7RomFontFv(self + 0x254c);
  return self;
}

void* RaceScene_destroy(u8* self, s32 dtor) {
  if (self != nullptr) {
    *(void**)self = lbl_1_data_1650;
    Unload__Q34nw4r2ut7RomFontFPv(self + 0x254c);
    __dt__Q34nw4r2ut7RomFontFv(self + 0x254c, -1);
    __dt__Q26System9GameSceneFv(self, 0);
    if (dtor > 0) {
      operator delete(self);
    }
  }
  return self;
}

static inline bool isOnlineGameMode(const System::RaceConfig* cfg) {
  return cfg->mRaceScenario.mSettings.isOnline();
}

static inline bool isWaitingOnlineRace(System::RaceManager* raceMgr) {
  bool ret = false;
  if (isOnlineGameMode(System::RaceConfig::spInstance) &&
      !raceMgr->isAtLeastStage(System::COUNTDOWN)) {
    ret = true;
  }
  return ret;
}

void RaceScene_initSLoader(u8* self) {
  {
    System::RaceConfig* cfg = System::RaceConfig::spInstance;
    s32 nextMode = cfg->mMenuScenario.mSettings.mGameMode;
    if (nextMode == System::RaceConfig::Settings::GAMEMODE_AWARDS) {
      cfg->initAwards();
    } else if (nextMode == System::RaceConfig::Settings::GAMEMODE_CREDITS) {
      cfg->initCredits();
    } else {
      cfg->initRace();
    }
  }

  u32 kartHeapSize =
      (u32)(System::RaceConfig::spInstance->mRaceScenario.mPlayerCount) *
      0x4b000;
  if (kartHeapSize > 0x320000) {
    kartHeapSize = 0x320000;
  }
  *(EGG::ExpHeap**)(self + 0x2568) = create__Q23EGG7ExpHeapFUlPQ23EGG4HeapUs(
      kartHeapSize, *(void**)(getGameScene() + 0x18d4), 0);

  void* commonArc = load__Q26System15ResourceManagerFQ26System17ResourceChannelIDPQ23EGG4HeapPCc(
      spInstance__Q26System15ResourceManager, 0, *(void**)(getGameScene() + 0x18d4), nullptr);
  void* arc = commonArc;
  addArchive__Q26System9GameSceneFPQ26System15MultiDvdArchivel(self, arc, 0);

  {
    s32 gameMode;
    if ((System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
         System::RaceConfig::Settings::MODE_FLAG_COMPETITION) != 0) {
      struct CompWrapper {
        u8 unk0;
        u8* data;
        u8 pad[0x18];
      };
      CompWrapper wrap;
      wrap.unk0 = 0;
      wrap.data = nullptr;
      if (getCompetitionWrapper(ptr_Nwc24Manager__6System, &wrap) != 0) {
        u16 unk40 = *(u16*)(wrap.data + 0x40);
        u8* gs = getGameScene();
        u8* data = wrap.data;
        arc = loadCompetition__Q26System15ResourceManagerFQ26System8CourseIdPvUlPQ23EGG4HeapUc(
            spInstance__Q26System15ResourceManager, *(u8*)(data + 0x16),
            data + 0x50, *(u32*)(data + 4) - *(u16*)(data + 0xa),
            *(void**)(gs + 0x18d8), unk40);
      }
    } else if ((gameMode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode) == 4) {
      bool split = System::RaceConfig::spInstance->mRaceScenario.mHudCount2 > 1;
      u8* gs = getGameScene();
      System::RaceConfig* c = System::RaceConfig::spInstance;
      arc = loadMission__Q26System15ResourceManagerFQ26System8CourseIdlPQ23EGG4Heapb(
          spInstance__Q26System15ResourceManager, c->mRaceScenario.mSettings.mCourseId,
          c->mRaceScenario.mCompetitionSettings.mrFile, *(void**)(gs + 0x18d8), split);
    } else {
      bool split = false;
      if (System::RaceConfig::spInstance->mRaceScenario.mHudCount2 > 1 &&
          !(gameMode >= 7 && 10 >= gameMode)) {
        split = true;
      }
      u8* gs = getGameScene();
      System::RaceConfig* c = System::RaceConfig::spInstance;
      arc = loadCourse__Q26System15ResourceManagerFQ26System8CourseIdPQ23EGG4Heapb(
          spInstance__Q26System15ResourceManager, c->mRaceScenario.mSettings.mCourseId,
          *(void**)(gs + 0x18d8), split);
    }
    addArchive__Q26System9GameSceneFPQ26System15MultiDvdArchivel(self, arc, 1);
  }

  {
    System::RaceConfig* cfg = System::RaceConfig::spInstance;
    s32 mode = cfg->mRaceScenario.mSettings.mGameMode;
    if (mode == System::RaceConfig::Settings::GAMEMODE_AWARDS) {
      s32 camMode = cfg->mRaceScenario.mSettings.mCameraMode;
      if (camMode == 0xb) {
        goto load_lose;
      }
      if (camMode != 0xc) {
        goto load_award;
      }
    load_lose: {
      const char* path = "/Demo/Lose";
      void* demoArc =
          load__Q26System15ResourceManagerFQ26System17ResourceChannelIDPQ23EGG4HeapPCc(
              spInstance__Q26System15ResourceManager, 7,
              *(void**)(getGameScene() + 0x18d8), path);
      addArchive__Q26System9GameSceneFPQ26System15MultiDvdArchivel(self, demoArc, 7);
      goto demo_done;
    }
    load_award: {
      const char* path = "/Demo/Award";
      void* demoArc =
          load__Q26System15ResourceManagerFQ26System17ResourceChannelIDPQ23EGG4HeapPCc(
              spInstance__Q26System15ResourceManager, 7,
              *(void**)(getGameScene() + 0x18d8), path);
      addArchive__Q26System9GameSceneFPQ26System15MultiDvdArchivel(self, demoArc, 7);
    }
    } else if (mode == System::RaceConfig::Settings::GAMEMODE_CREDITS) {
      const char* path = "/Demo/Ending";
      void* demoArc =
          load__Q26System15ResourceManagerFQ26System17ResourceChannelIDPQ23EGG4HeapPCc(
              spInstance__Q26System15ResourceManager, 7,
              *(void**)(getGameScene() + 0x18d8), path);
      addArchive__Q26System9GameSceneFPQ26System15MultiDvdArchivel(self, demoArc, 7);
    }
  demo_done:;
  }

  u32 playerCount = 0;
  playerCount += System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
  for (u8 i = 0; i < playerCount; i++) {
    u8 playerIdx = i;
    EGG::Heap* heap = *(EGG::Heap**)(getGameScene() + 0x18d8);
    bool loadExtra = false;
    if ((*(EGG::ExpHeap**)(self + 0x2568))->getAllocatableSize(4) > 0x4b000) {
      heap = *(EGG::ExpHeap**)(self + 0x2568);
    }

    System::RaceConfig* cfg = System::RaceConfig::spInstance;
    u8 curCount = cfg->mRaceScenario.mPlayerCount;
    if (i >= curCount) {
      playerIdx = i - curCount;
    }

    s32 mode = cfg->mRaceScenario.mSettings.mGameMode;
    s32 team = 2;
    bool isBattle = (mode == 3 || mode == 9 || mode == 10);
    if (isBattle) {
      team = cfg->mRaceScenario.mPlayers[playerIdx].mTeam;
    }

    u8 localCount = cfg->mRaceScenario.mHudCount2;
    s32 playMode = 0;
    if (localCount == 2) {
      s32 ptype = cfg->mRaceScenario.mPlayers[playerIdx].mPlayerType;
      if (ptype == 1 || ptype == 4) {
        playMode = 2;
      } else if (ptype == 0) {
        loadExtra = true;
      }
    } else if (localCount > 2) {
      s32 ptype = cfg->mRaceScenario.mPlayers[playerIdx].mPlayerType;
      if (ptype == 1 || i >= curCount) {
        playMode = 2;
      } else if (ptype == 0) {
        loadExtra = true;
      }
    }

    switch (static_cast<System::RaceConfig::Settings::CameraMode>(
        static_cast<u32>(
            System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode))) {
    case System::RaceConfig::Settings::CAMERA_MODE_TITLE_ONE_PLAYER:
      if (static_cast<s8>(cfg->getLocalPlayerCount(playerIdx)) != -1) {
        playMode = 0;
      }
      break;
    case System::RaceConfig::Settings::CAMERA_MODE_TITLE_TWO_PLAYER:
    case System::RaceConfig::Settings::CAMERA_MODE_TITLE_FOUR_PLAYER:
      if (static_cast<s8>(cfg->getLocalPlayerCount(playerIdx)) != -1) {
        playMode = 0;
        loadExtra = true;
      }
      break;
    }

    heap->getAllocatableSize(4);

    for (s32 retry = 0; retry < 5; retry++) {
      u8* gs = getGameScene();
      const System::RaceConfig::Player& player =
          System::RaceConfig::spInstance->mRaceScenario.mPlayers[playerIdx];
      arc = loadKartFromArchive2__Q26System15ResourceManagerFlQ26System9VehicleIdQ26System11CharacterIdQ26System10BattleTeamQ26System8PlayModePQ23EGG4HeapPQ23EGG4Heap(
          spInstance__Q26System15ResourceManager, i,
          player.mVehicleId, player.mCharacterId,
          team, playMode, heap, *(void**)(gs + 0x18d8));
      if (isLoaded__Q26System15MultiDvdArchiveFv(arc) != 0) {
        break;
      }
      unmount__Q26System15MultiDvdArchiveFv(arc);
    }
    addArchive__Q26System9GameSceneFPQ26System15MultiDvdArchivel(self, arc, 0xa);

    if (loadExtra) {
      EGG::Heap* heap2 = *(EGG::Heap**)(getGameScene() + 0x18d8);
      if ((*(EGG::ExpHeap**)(self + 0x2568))->getAllocatableSize(4) > 0x4b000) {
        heap2 = *(EGG::ExpHeap**)(self + 0x2568);
      }
      for (s32 retry = 0; retry < 5; retry++) {
        u8* gs = getGameScene();
        const System::RaceConfig::Player& player =
            System::RaceConfig::spInstance->mRaceScenario.mPlayers[playerIdx];
        arc = loadKartFromArchive3__Q26System15ResourceManagerFlQ26System9VehicleIdQ26System11CharacterIdQ26System10BattleTeamQ26System8PlayModePQ23EGG4HeapPQ23EGG4Heap(
            spInstance__Q26System15ResourceManager, i,
            player.mVehicleId, player.mCharacterId,
            team, 2, heap2, *(void**)(gs + 0x18d8));
        if (isLoaded__Q26System15MultiDvdArchiveFv(arc) != 0) {
          break;
        }
        unmount__Q26System15MultiDvdArchiveFv(arc);
      }
      addArchive__Q26System9GameSceneFPQ26System15MultiDvdArchivel(self, arc, 0xa);
    }
  }

  (*(EGG::ExpHeap**)(self + 0x2568))->adjust();
}

void RaceScene_createSubsystems(u8* self) {
  {
    System::RaceConfig* cfg = System::RaceConfig::spInstance;
    s32 halfFps = 0;
    u8 screenCount = cfg->mRaceScenario.mHudCount;
    if (screenCount > 2) {
      halfFps = 1;
    } else if (screenCount == 2) {
      if (isOnlineGameMode(cfg)) {
        halfFps = 1;
      }
    }
    setFramerate__Q26System9GameSceneFb(self, halfFps);
  }

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 8);
  u32 sndSize;
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
      System::RaceConfig::Settings::GAMEMODE_BATTLE) {
    sndSize = AudioGameHeap_setType(lbl_1_bss_4C70, 2);
  } else {
    sndSize = AudioGameHeap_setType(lbl_1_bss_4C70, 1);
  }
  void* sndHeap = create__Q23EGG7ExpHeapFUlPQ23EGG4HeapUs(
      sndSize, *(void**)(getGameScene() + 0xc98), 0);
  *(void**)(self + 0xc70) = sndHeap;
  SomethingSound_createInstance(lbl_1_bss_4C70, sndHeap);
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  {
    System::RaceConfig* cfg = System::RaceConfig::spInstance;
    bool mirror = (cfg->mRaceScenario.mSettings.mModeFlags &
                   System::RaceConfig::Settings::MODE_FLAG_MIRROR) != 0;
    if (mirror) {
      sStateFlags__Q26System9GameScene |= 4;
    } else {
      sStateFlags__Q26System9GameScene &= ~4;
    }
    lbl_1_data_201C = mirror ? -1.0f : 1.0f;
    spInstance__Q26System12KPadDirector[0x4155] =
        (cfg->mRaceScenario.mSettings.mModeFlags &
         System::RaceConfig::Settings::MODE_FLAG_MIRROR);
  }

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 2);
  createInstance__13CameraManagerFv();
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 5);
  createInstance__Q26System9CourseMapFv();
  CourseMap_init(System::CourseMap::instance());
  BattleGraph_createInstance();
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 1);
  Raceinfo_initStaticInstance();
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 1);
  loadRumbleSettings__Q26System12KPadDirectorFv(spInstance__Q26System12KPadDirector);
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 2);
  ShadowModelManager::createInstance();
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 4);
  RenderGroupManager_createInstance();
  createInstance__13BoxColManagerFv();
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 3);
  PlayerModels_initStatic();
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 3);
  AiHolder_initStaticInstance();
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 4);
  JugemManager_createInstance();
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 3);
  Kart::KartObjectManager::createInstance();
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 5);
  createInstance__Q25Field11CourseModelFv();
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0xc);
  createInstance__Q24Item11ItemManagerFv();
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 4);
  createInstance__Q25Field11RailManagerFv();
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 4);
  MiiRenderMgr_createInstance();
  void* buf = createHeap__Q26System9GameSceneFUll(self, 0x80000, 1);
  *(void**)((u8*)lbl_1_bss_5710 + 0x10) = buf;
  MiiRenderMgr_init(lbl_1_bss_5710, 0);
  MiiRenderMgr_init2(lbl_1_bss_5710);
  MiiRenderMgr_createTextures(lbl_1_bss_5710);
  MiiRenderMgr_initRaceModels(lbl_1_bss_5710);
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  RaceResults_createInstance();

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 6);
  Map2DRenderer_createInstance();
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 4);
  createInstance__13MapObjManagerFv();
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 7);
  {
    void* eff = sInstance__Q27Effects3Mgr;
    EffectMgr_loadRaceEffects(eff);
    EffectMgr_createPlayerEffects(eff);
    EffectCreateEffects_items(eff);
  }
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
      System::RaceConfig::Settings::GAMEMODE_AWARDS) {
    createInstance__13AwardCupModelFv();
  }

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 6);
  RacePauseMgr_createInstance();
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 6);
  loadSection__Q22UI10SectionMgrFv(sInstance__Q22UI10SectionMgr);
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0xd);
  RKNetPacketCreator_initStaticInstance();
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0xe);
  becomeCurrentHeap__Q23EGG4HeapFv(*(void**)(getGameScene() + 0xc98));
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  becomeCurrentHeap__Q23EGG4HeapFv(*(void**)(getGameScene() + 0xc94));
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);
}

void RaceScene_initSubsystems(u8* self) {
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 3);
  Kart::KartObjectManager::spInstance->init();
  fn_1_27D434(spInstance__13DriverManager);
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 2);
  initAll__10CameraLinkFv();
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 1);
  Raceinfo_init(System::RaceManager::spInstance);
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0xc);
  init__Q24Item11ItemManagerFv(spInstance__Q24Item11ItemManager);
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 4);
  init__13MapObjManagerFv(spInstance__13MapObjManager);
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 6);
  enterSection__Q22UI10SectionMgrFv(sInstance__Q22UI10SectionMgr);
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 7);
  EffectMgr_initRace(sInstance__Q27Effects3Mgr);
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0xd);
  RKNetPacketCreator_init(spInstance__Q23Net17MiscPacketHandler);
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 3);
  AiHolder_init(spInstance__Q25Enemy9AIManager);
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 4);
  JugemManager_init(lbl_1_bss_51D8);
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
      System::RaceConfig::Settings::GAMEMODE_AWARDS) {
    sInstance__13AwardCupModel->callC();
  }

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 1);
  createCapTexture__Q26System9GameSceneFv(self);
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0xe);
  becomeCurrentHeap__Q23EGG4HeapFv(*(void**)(getGameScene() + 0xc98));
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);

  becomeCurrentHeap__Q23EGG4HeapFv(*(void**)(getGameScene() + 0xc94));
  setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);
}

void RaceScene_vf_0x58_805549AC(void) {}

void RaceScene_onExit(void) {
  endGhostProxies__Q26System12KPadDirectorFv(spInstance__Q26System12KPadDirector);
  unloadRumbleSettings__Q26System12KPadDirectorFv(spInstance__Q26System12KPadDirector);

  sStateFlags__Q26System9GameScene &= ~4;
  lbl_1_data_201C = 1.0f;
  spInstance__Q26System12KPadDirector[0x4155] = 0;
  sPaused__10CameraLink = 0;

  RKNetPacketCreator_destroyStaticInstance();
  destroyInstance__13CameraManagerFv();
  ShadowModelManager::destroyInstance();
  Kart::KartObjectManager::destroyInstance();
  AiHolder_destroyStaticInstance();
  fn_1_20DF48();
  fn_1_27C684();
  destroyInstance__13MapObjManagerFv();
  destroyInstance__Q25Field11RailManagerFv();
  RacePauseMgr_destroyInstance();
  destroyInstance__Q25Field11CourseModelFv();
  destroyInstance__Q24Item11ItemManagerFv();
  destroyInstance__13BoxColManagerFv();
  ClipInfoMgr_destroyInstance();
  Raceinfo_destroyStaticInstance();
  BattleGraph_destroyInstance();
  destroyInstance__Q26System9CourseMapFv();
  MiiRenderMgr_destroyInstance();
  MinimapMgr_destroyInstance();
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
      System::RaceConfig::Settings::GAMEMODE_AWARDS) {
    destroyInstance__13AwardCupModelFv();
  }
  exitSection__Q22UI10SectionMgrFv(sInstance__Q22UI10SectionMgr);
  RacePauseMgr_destroyInstance();
  RaceEndTallies_destroyInstance();
}

void RaceScene_onReinit(void* self) {
  System::RaceConfig::spInstance->initRace();
  setFramerate__Q26System9GameSceneFb(self, 0);
}

static inline bool isGameSceneStateFlag(const u32& flags, u32 mask) {
  return (flags & mask) != 0;
}

void RaceScene_updateRaceInstances(void) {
  if (sPaused__10CameraLink != 0) {
    sPaused__10CameraLink = 0;
  }
  if (isGameSceneStateFlag(sStateFlags__Q26System9GameScene, 1)) {
    sStateFlags__Q26System9GameScene &= ~1;
  }
  if (fn_1_27DA00() != 0) {
    lbl_1_bss_585C = 0;
  }
  if (lbl_1_bss_4AF8 != 0) {
    lbl_1_bss_4AF8 = 0;
  }

  RaceInfo_update(System::RaceManager::spInstance);

  if (!isWaitingOnlineRace(System::RaceManager::spInstance)) {
    calc__13BoxColManagerFv(spInstance__13BoxColManager);
    update__13MapObjManagerFv(spInstance__13MapObjManager);
  }

  if (!System::RaceManager::spInstance->spectatorMode) {
    AiHolder_update(spInstance__Q25Enemy9AIManager);
    PlayerModels_update(spInstance__13DriverManager);
    Kart::KartObjectManager::spInstance->update();
    JugemManager_calc(lbl_1_bss_51D8);
  }

  if (!System::RaceManager::spInstance->spectatorMode) {
    if (!isWaitingOnlineRace(System::RaceManager::spInstance)) {
      calc__Q24Item11ItemManagerFv(spInstance__Q24Item11ItemManager);
    }
  }

  if (!isWaitingOnlineRace(System::RaceManager::spInstance)) {
    updateBattle__13MapObjManagerFv(spInstance__13MapObjManager);
  }

  if (!System::RaceManager::spInstance->spectatorMode) {
    EffectMgr_update(sInstance__Q27Effects3Mgr);
  }

  nextU32__Q24Util6RandomFv(System::RaceManager::spInstance->random1);
}

void fn_1_4495C(void) {
  if (sPaused__10CameraLink == 0) {
    sPaused__10CameraLink = 1;
  }
  if (!isGameSceneStateFlag(sStateFlags__Q26System9GameScene, 1)) {
    sStateFlags__Q26System9GameScene |= 1;
  }
  if (fn_1_27DA00() == 0) {
    lbl_1_bss_585C = 1;
  }
  if (lbl_1_bss_4AF8 == 0) {
    lbl_1_bss_4AF8 = 1;
  }
}

void RaceScene_updateSomeInstances(void) {
  if (sInstance__Q26System11HomeMenuMgr[0x4c] == 0) {
    if (!System::RaceManager::spInstance->spectatorMode) {
      update__Q22UI10SectionMgrFv(sInstance__Q22UI10SectionMgr);
    }
    if (!System::RaceManager::spInstance->spectatorMode &&
        spInstance__Q26Battle11CoinManager != nullptr) {
      calcScreenPiles__Q26Battle11CoinManagerFv(spInstance__Q26Battle11CoinManager);
    }
  }
  RKNetPacketCreator_calc(spInstance__Q23Net17MiscPacketHandler);
}

u8 RaceScene_isPaused(void) {
  if (sInstance__Q26System11HomeMenuMgr[0x4c] == 0) {
    raceUpdate__Q22UI10SectionMgrFv(sInstance__Q22UI10SectionMgr);
    return (*(u8**)sInstance__Q22UI10SectionMgr)[0x38b];
  }
  return 1;
}

void RaceScene_onCalc(u8* self) {
  if (self[0x2540] != 0) {
    fn_1_4495C();
  } else {
    RaceScene_updateRaceInstances();
  }
  RaceScene_updateSomeInstances();
}

u8 RaceScene_getScreenCount(void) {
  return System::RaceConfig::spInstance->mRaceScenario.mHudCount;
}

u8 RaceScene_isSpectating(void) {
  return System::RaceManager::spInstance->spectatorMode;
}

s32 RaceScene_vf_0x48(void) {
  return fn_1_26DDC(System::RaceManager::spInstance);
}

s32 RaceScene_vf_0x50(void) {
  return 0;
}

s32 RaceScene_vf_0x58_80554F9C(void) {
  return 8;
}

void* lbl_1_data_1650[24] = {
    nullptr,
    nullptr,
    (void*)&RaceScene_destroy,
    (void*)&calc__Q26System9GameSceneFv,
    (void*)&draw__Q26System9GameSceneFv,
    (void*)&enter__Q26System9GameSceneFv,
    (void*)&exit__Q26System9GameSceneFv,
    (void*)&reinit__Q26System9GameSceneFv,
    (void*)&incoming_childDestroy__Q23EGG5SceneFv,
    (void*)&outgoing_childCreate__Q23EGG5SceneFv,
    (void*)&RaceScene_isSpectating,
    (void*)&RaceScene_vf_0x58_80554F9C,
    (void*)&RaceScene_onCalc,
    (void*)&RaceScene_onExit,
    (void*)&RaceScene_initSLoader,
    (void*)&RaceScene_initSubsystems,
    (void*)&RaceScene_onReinit,
    (void*)&RaceScene_createSubsystems,
    (void*)&RaceScene_vf_0x48,
    (void*)&RaceScene_getScreenCount,
    (void*)&RaceScene_vf_0x50,
    (void*)&RaceScene_isPaused,
    (void*)&RaceScene_vf_0x58_805549AC,
    (void*)&vf5c__Q26System9GameSceneFv,
};

} // extern "C"
