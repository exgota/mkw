// Names and layout informed by Pulsar (MIT License), 3D/Scn/ScnMgr.hpp.
#include <egg/core/eggDisposer.hpp>
#include <rk_types.h>
#include <system/RaceConfig.hpp>

class GameScreen {
public:
  GameScreen(s32 a, s32 b);
  void updateLayout();
  void updateTVMode();
  u8 _00[0x10c];
};
static_assert(sizeof(GameScreen) == 0x10c);

class CameraLinkCallback {
public:
  CameraLinkCallback();
  u8 _00[0x04];
};
static_assert(sizeof(CameraLinkCallback) == 0x04);

class CameraLink {
public:
  static void setCallback(CameraLinkCallback* cb);
};

class GameCamera {
public:
  GameCamera(GameScreen* screen, bool append);
  u8 _00[0x9c];
};
static_assert(sizeof(GameCamera) == 0x9c);

struct DrawSettingsTable;

class ScnMgr : public EGG::Disposer {
public:
  ScnMgr(const DrawSettingsTable* table, u32 a, u32 b);
  virtual ~ScnMgr();
  virtual void vf0c();
  virtual void init(EGG::Heap* heap);
  virtual void calc();
  virtual void draw();

  u8 _10[0x98 - 0x10];
};
static_assert(sizeof(ScnMgr) == 0x98);

class ScnMgrMenu : public ScnMgr {
public:
  ScnMgrMenu();
  u8 _98[0xa4 - 0x98];
};
static_assert(sizeof(ScnMgrMenu) == 0xa4);

class ScnMgrRace : public ScnMgr {
public:
  ScnMgrRace();
  u8 _98[0xcc - 0x98];
};
static_assert(sizeof(ScnMgrRace) == 0xcc);

class RendererBase {
public:
  u8 _00[0x20];
  ScnMgr* mScnMgr;  // 0x20
  u8 _24[0x0c];
  ScnMgr* mScnMgr2; // 0x30
};

class RendererMenu : public RendererBase {
public:
  RendererMenu(u32 screen);
};
static_assert(sizeof(RendererMenu) == 0x34);

class RendererGlobe : public RendererBase {
public:
  RendererGlobe(u32 screen);
};
static_assert(sizeof(RendererGlobe) == 0x34);

class Renderer2D {
public:
  Renderer2D(GameScreen* screen);
  u8 _00[0x24];
};
static_assert(sizeof(Renderer2D) == 0x24);

class Renderer2DAll {
public:
  Renderer2DAll(GameScreen* screen);
  u8 _00[0x24];
};
static_assert(sizeof(Renderer2DAll) == 0x24);

class RendererRace {
public:
  RendererRace(GameScreen* screen, ScnMgr* scnMgr);
  u8 _00[0x24];
};
static_assert(sizeof(RendererRace) == 0x24);

class RendererAward {
public:
  RendererAward(GameScreen* screen, ScnMgr* scnMgr);
  u8 _00[0x3c];
};
static_assert(sizeof(RendererAward) == 0x3c);

class RendererBattle {
public:
  RendererBattle(GameScreen* screen, ScnMgr* scnMgr);
  u8 _00[0x44];
};
static_assert(sizeof(RendererBattle) == 0x44);

namespace System {
struct GameSceneStub {
  u8 _00[0xc98];
  EGG::Heap* mHeap; // 0xc98
};
} // namespace System

extern "C" {
extern s32 lbl_1_data_2020;
System::GameSceneStub* getGameScene();
void Renderer_registerAndAppendScreen(void* renderer);
void Renderer_register_805652E8(void* renderer, u32 idx);
}

#ifndef __MWERKS__
class ScnMgrCreator;
template <>
EGG::TDisposer<ScnMgrCreator>::~TDisposer();
#endif

class ScnMgrCreatorBase {
public:
  virtual ~ScnMgrCreatorBase() {}
  virtual void create(s32 sceneId) = 0;
};

class ScnMgrCreator : public ScnMgrCreatorBase {
public:
  static ScnMgrCreator* sInstance;

  ScnMgrCreator() {}
  virtual ~ScnMgrCreator();

  static ScnMgrCreator* createInstance();
  static void destroyInstance();

  void create(s32 sceneId) override;
  void createRaceScene();
  void createMenuCommon(ScnMgr** outScnMgr, GameScreen* screen);
  void createMenuScene(GameScreen* screen);
  void createGlobeScene(GameScreen* screen);
  void createSimpleScene(RendererBase* renderer, GameScreen* screen, bool noCamera);

  EGG::TDisposer<ScnMgrCreator> mDisposer; // 0x04
};
static_assert(sizeof(ScnMgrCreator) == 0x14);

ScnMgrCreator* ScnMgrCreator::sInstance;

template <>
EGG::TDisposer<ScnMgrCreator>::~TDisposer() {
  ScnMgrCreator::destroyInstance();
}

ScnMgrCreator* ScnMgrCreator::createInstance() {
  if (sInstance == nullptr) {
    sInstance = new ScnMgrCreator();
  }
  return sInstance;
}

void ScnMgrCreator::destroyInstance() {
  if (sInstance != nullptr) {
    ScnMgrCreator* p = sInstance;
    sInstance = nullptr;
    delete p;
  }
}

ScnMgrCreator::~ScnMgrCreator() {}

void ScnMgrCreator::create(s32 sceneId) {
  switch (sceneId) {
  case 1: {
    GameScreen* screen = new GameScreen(0, 0);
    createMenuScene(screen);
    break;
  }
  case 2:
    createRaceScene();
    break;
  case 4: {
    GameScreen* screen = new GameScreen(0, 0);
    createGlobeScene(screen);
    break;
  }
  }
}

static inline bool isBattleLikeMode(s32 mode) {
  return mode == 3 || mode == 9 || mode == 10;
}

void ScnMgrCreator::createRaceScene() {
  ScnMgr* scnMgr = new ScnMgrRace();
  scnMgr->init(nullptr);
  for (s32 i = 0; i < lbl_1_data_2020; i++) {
    GameScreen* screen = new GameScreen(1, i);
    screen->updateLayout();
    screen->updateTVMode();
    void* renderer;
    System::RaceConfig* rc = System::RaceConfig::spInstance;
    s32 mode = rc->mRaceScenario.mSettings.mGameMode;
    if (mode == System::RaceConfig::Settings::GAMEMODE_AWARDS) {
      renderer = new RendererAward(screen, scnMgr);
    } else if (isBattleLikeMode(mode) && (s32)rc->mRaceScenario.mSettings.mBattleType == 1) {
      renderer = new RendererBattle(screen, scnMgr);
    } else {
      renderer = new RendererRace(screen, scnMgr);
    }
    void* miiRenderer = new Renderer2D(screen);
    Renderer_registerAndAppendScreen(renderer);
    Renderer_registerAndAppendScreen(miiRenderer);
  }
  void* extra = new Renderer2DAll(new GameScreen(0, -1));
  Renderer_register_805652E8(extra, 0);
}

void ScnMgrCreator::createMenuCommon(ScnMgr** outScnMgr, GameScreen* screen) {
  CameraLink::setCallback(new CameraLinkCallback());
  *outScnMgr = new ScnMgrMenu();
  (*outScnMgr)->init(getGameScene()->mHeap);
  new GameCamera(screen, true);
}

void ScnMgrCreator::createMenuScene(GameScreen* screen) {
  ScnMgr* scnMgr;
  createMenuCommon(&scnMgr, screen);
  RendererBase* r = new RendererMenu(reinterpret_cast<u32>(screen));
  r->mScnMgr = scnMgr;
  r->mScnMgr2 = scnMgr;
  Renderer_register_805652E8(r, 1);
}

void ScnMgrCreator::createGlobeScene(GameScreen* screen) {
  ScnMgr* scnMgr;
  createMenuCommon(&scnMgr, screen);
  RendererBase* r = new RendererGlobe(reinterpret_cast<u32>(screen));
  r->mScnMgr = scnMgr;
  r->mScnMgr2 = scnMgr;
  Renderer_register_805652E8(r, 1);
}

void ScnMgrCreator::createSimpleScene(RendererBase* renderer, GameScreen* screen, bool noCamera) {
  CameraLink::setCallback(new CameraLinkCallback());
  ScnMgr* scnMgr = new ScnMgr(nullptr, 1, 0);
  scnMgr->init(nullptr);
  if (!noCamera) {
    new GameCamera(screen, true);
  }
  renderer->mScnMgr = scnMgr;
  Renderer_registerAndAppendScreen(renderer);
}
