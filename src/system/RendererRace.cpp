// Names and layout informed by Pulsar (MIT License), 3D/Scn/ScnMgr.hpp.
#include <egg/core/eggDisposer.hpp>
#include <egg/gfx/eggCamera.hpp>
#include <nw4r/ut/utList.hpp>
#include <rk_types.h>
#include <system/RaceConfig.hpp>

namespace nw4r {
namespace math {
void SinCosFIdx(f32* pSin, f32* pCos, f32 fidx);
} // namespace math
} // namespace nw4r

class GameScreen {
public:
  GameScreen(s32 a, s32 b);
  void setupOrtho(s32 a, u32 b, bool c);
  void setMode3WithScale(u32 projType, s32 canvasMode);
  void setModeMirror(bool mirror, u32 a, s32 b);

  void setFovY(f32 fovY) {
    if (mFovY != fovY) {
      f32 s, c;
      mFovY = fovY;
      f32 half = fovY / 2.0f;
      nw4r::math::SinCosFIdx(&s, &c, (256.0f / 360.0f) * half);
      mCotHalfFovY = c / s;
    }
  }

  u8 _00[0x10];
  f32 mFovY;                  // 0x10
  f32 mCotHalfFovY;           // 0x14
  f32 mNearZ;                 // 0x18
  f32 mFarZ;                  // 0x1c
  u8 _20[0x48];
  s32 mIdx;                   // 0x68
  EGG::LookAtCamera* mCamera; // 0x6c
  u8 _70[0x10c - 0x70];
};
static_assert(sizeof(GameScreen) == 0x10c);

namespace System {
class GameScene {
public:
  static u32 sStateFlags;
};
struct RenderModeStub {
  u8 _00[0x04];
  u16 efbHeight; // 0x04
};
struct VideoStub {
  RenderModeStub* pRenderMode; // 0x00
};
class RKSystem {
public:
  static RKSystem* spInstance;
  u8 _00[0x44];
  VideoStub* mVideo; // 0x44
};
} // namespace System

class RaceCamera {
public:
  u8 _00[0x9c];
  u8 mPlayerId; // 0x9c
};

class CameraManager {
public:
  static CameraManager* spInstance;
  u8 _00[0x18];
  RaceCamera** mSortedCameras; // 0x18
  u8 _1c[0x14];
  void* mScreenEffects;        // 0x30
};

namespace Effects {
class Mgr {
public:
  static Mgr* sInstance;
};
} // namespace Effects

namespace EGG {
struct DrawPathStub {
  u8 mFlags;
  inline bool isVis() const { return mFlags & 1; }
  inline void setVis(bool v) {
    if (v) {
      mFlags |= 1;
    } else {
      mFlags &= ~1;
    }
  }
};
class ScnRenderer {
public:
  void attach();
  u8 _00[0xc4];
  DrawPathStub** mDrawPaths; // 0xc4
};
} // namespace EGG

class ScnMgr : public EGG::Disposer {
public:
  virtual ~ScnMgr();
  virtual void vf0c();
  virtual void init(EGG::Heap* heap);
  virtual void calc();
  virtual void draw();

  void drawImpl(GameScreen* screen);
  void detachGroup(u32 idx);
  void attachGroup(u32 idx);

  u8 _10[0x20];
  EGG::ScnRenderer* mRenderer; // 0x30
  u8 _34[0x0c];
  u16 m_40;                    // 0x40
  u8 _42[0x42];
  void* mScreenTexture;        // 0x84
  bool m_88;                   // 0x88
  void* m_8c;                  // 0x8c
};

extern "C" {
void ScreenEffects_draw(void* screenEffects);
void TextureHolder_copyFromEFB(void* texHolder, u16 y, u16 h, u16 a, u16 b, bool c);
bool EffectMgr_isMTOrPlayer0xF4(Effects::Mgr* mgr, s8 playerId);
void fn_1_16D340(Effects::Mgr* mgr);
void ScnRenderer_detach(EGG::ScnRenderer* r);
void ScnRootEx_gatherDrawScnObj(EGG::ScnRenderer* r);
void ScnRootEx_ZSort(EGG::ScnRenderer* r);
}

class RendererBase : public EGG::Disposer {
public:
  RendererBase(GameScreen* screen);
  virtual ~RendererBase();
  virtual void calc() = 0;
  virtual void draw() = 0;

  GameScreen* mScreen;  // 0x10
  s32 mListIdx;         // 0x14
  nw4r::ut::Node mLink; // 0x18
};

class Renderer : public RendererBase {
public:
  Renderer(GameScreen* screen);
  virtual ~Renderer();
  void calc() override;
  void draw() override;
  virtual void vf_14(u32 projType, s32 canvasMode);
  virtual void vf_18();
  virtual void vf_1c();

  ScnMgr* mScnMgr; // 0x20
};

class RendererRace : public Renderer {
public:
  RendererRace(GameScreen* screen, ScnMgr* scnMgr);
  virtual ~RendererRace() {}
  void draw() override;
  void vf_18() override;
  void vf_1c() override;
};

class RendererAward : public RendererRace {
public:
  RendererAward(GameScreen* screen, ScnMgr* scnMgr);
  virtual ~RendererAward() {}
  void vf_18() override;

  void drawWithMirror(bool mirror, u32 mode);

  GameScreen* mMirrorScreen;     // 0x24
  EGG::LookAtCamera* mMirrorCam; // 0x28
  f32 mFovY;                     // 0x2c
  EGG::Vector3f mCamPos;         // 0x30
};
static_assert(sizeof(RendererAward) == 0x3c);

class RendererBattle : public RendererAward {
public:
  RendererBattle(GameScreen* screen, ScnMgr* scnMgr);
  virtual ~RendererBattle() {}
  void vf_18() override;

  u8 _3c[0x08];
};
static_assert(sizeof(RendererBattle) == 0x44);

RendererRace::RendererRace(GameScreen* screen, ScnMgr* scnMgr) : Renderer(screen) {
  0.0f;
  1.0f;
  mScnMgr = scnMgr;
}

void RendererRace::vf_18() {
  vf_14(1, 0);
  vf_1c();
}

void RendererRace::vf_1c() {
  mScreen->setupOrtho(1, 2, true);
  ScreenEffects_draw(CameraManager::spInstance->mScreenEffects);
  u8 playerId = System::RaceConfig::spInstance->getHudPlayerId(static_cast<u8>(mScreen->mIdx));
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
      System::RaceConfig::Settings::CAMERA_MODE_LIVE_VIEW) {
    playerId = CameraManager::spInstance->mSortedCameras[0]->mPlayerId;
  }
  if (EffectMgr_isMTOrPlayer0xF4(Effects::Mgr::sInstance, static_cast<s8>(playerId))) {
    mScreen->setupOrtho(0, 2, false);
    fn_1_16D340(Effects::Mgr::sInstance);
  }
}

void RendererRace::draw() {
  if ((System::GameScene::sStateFlags & 2) != 0) return;
  vf_18();
  if (mScnMgr->mScreenTexture != nullptr) {
    TextureHolder_copyFromEFB(mScnMgr->mScreenTexture,
               static_cast<u16>(static_cast<u32>(System::RKSystem::spInstance->mVideo->pRenderMode->efbHeight) >> 2),
               0xb8, 0, 0, true);
  }
}

RendererAward::RendererAward(GameScreen* screen, ScnMgr* scnMgr)
    : RendererRace(screen, scnMgr) {
  mCamPos.set(0.0f, 0.0f, 1020.0f);
  mFovY = 24.0f;
  mMirrorCam = new EGG::LookAtCamera();
  mMirrorCam->mPosition = mCamPos;
  mMirrorCam->doUpdateMatrix();
  mMirrorScreen = new GameScreen(0, screen->mIdx);
  mMirrorScreen->mCamera = mMirrorCam;
  mMirrorScreen->setFovY(mFovY);
  scnMgr->m_40 |= 4;
}

void RendererAward::vf_18() {
  drawWithMirror(false, 1);
}

void RendererAward::drawWithMirror(bool mirror, u32 mode) {
  mScnMgr->detachGroup(2);
  ScnRootEx_gatherDrawScnObj(mScnMgr->mRenderer);
  ScnRootEx_ZSort(mScnMgr->mRenderer);
  mScreen->setMode3WithScale(1, 0);
  mScnMgr->draw();
  vf_1c();
  mScnMgr->detachGroup(0);
  mScnMgr->detachGroup(1);
  ScnRenderer_detach(mScnMgr->mRenderer);

  bool reEnable = false;
  EGG::DrawPathStub* dp5 = mScnMgr->mRenderer->mDrawPaths[5];
  if (dp5 != nullptr && dp5->isVis()) {
    reEnable = true;
    dp5->setVis(false);
  }

  bool saved88 = mScnMgr->m_88;
  if (saved88) {
    mScnMgr->m_88 = false;
  }

  mScnMgr->attachGroup(2);
  if (mirror) {
    mMirrorScreen->mNearZ = 1000.0f;
    mMirrorScreen->mFarZ = -1000.0f;
  }
  mMirrorScreen->setModeMirror(mirror, mode, 0);
  mScnMgr->m_8c = nullptr;
  mScnMgr->drawImpl(mMirrorScreen);

  if (saved88) {
    mScnMgr->m_88 = true;
  }

  mScnMgr->attachGroup(0);
  mScnMgr->attachGroup(1);
  mScnMgr->mRenderer->attach();
  if (reEnable) {
    mScnMgr->mRenderer->mDrawPaths[5]->setVis(true);
  }
}

RendererBattle::RendererBattle(GameScreen* screen, ScnMgr* scnMgr)
    : RendererAward(screen, scnMgr) {}

void RendererBattle::vf_18() {
  drawWithMirror(true, 0);
}
