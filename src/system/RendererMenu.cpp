// Names and layout informed by Pulsar (MIT License): 3D/Scn/Renderer.hpp, 3D/Model/Menu/MenuModelMgr.hpp

#include <egg/core/eggDisposer.hpp>
#include <egg/gfx/eggScreen.hpp>
#include <egg/math/eggVector.hpp>
#include <nw4r/ut/utList.hpp>
#include <rk_types.h>

namespace EGG {

class BaseCamera {
public:
  virtual void vf_08();
  virtual void vf_0c();
  virtual void updateMatrix();
  virtual void doUpdateMatrix(); // 0x14
};

class LookAtCamera : public BaseCamera {
public:
  inline void set(f32 ux, f32 uy, f32 uz, f32 px, f32 py, f32 pz, f32 tx, f32 ty, f32 tz) {
    mPosition.set(px, py, pz);
    mTarget.set(tx, ty, tz);
    mUp.set(ux, uy, uz);
  }

  u8 _04[0x60];
  Vector3f mPosition; // 0x64
  Vector3f mTarget;   // 0x70
  Vector3f mUp;       // 0x7c
};

} // namespace EGG

class GameScreen {
public:
  GameScreen(s32 a, s32 b);
  void setMode3WithScale(u32 projType, s32 canvasMode);
  void setMode5(u32 projType, s32 canvasMode);
  void setupOrtho1(s32 mode);
  void setupOrtho4(s32 mode);
  void enableFlag20();
  void disableFlag20();

  inline void setFlag08() {
    if (!(mFlags & 8)) {
      mFlags |= 1;
    }
    mFlags |= 8;
  }
  inline void setSizeX(f32 x) {
    mFlags |= 1;
    mSizeX = x;
  }

  u8 _00[0x08];
  f32 mSizeX;                 // 0x08
  u8 _0c[0x28];
  u16 mFlags;                 // 0x34
  u8 _36[0x32];
  s32 mIdx;                   // 0x68
  EGG::LookAtCamera* mCamera; // 0x6c
  u8 _70[0x10c - 0x70];
};
static_assert(sizeof(GameScreen) == 0x10c);

class GameCamera {
public:
  GameCamera(GameScreen* screen, bool append);
  u8 _00[0x9c];
};
static_assert(sizeof(GameCamera) == 0x9c);

namespace UI {
enum SectionId { SECTION_NONE = 0 };
class Section {
public:
  static bool hasBackModel(SectionId id);
  void draw(u32 pass);
  SectionId mSectionId; // 0x00
};
class SectionMgr {
public:
  static SectionMgr* sInstance;
  Section* mCurSection; // 0x00
};
} // namespace UI

namespace System {
struct RenderModeStub {
  u8 _00[0x04];
  u16 fbWidth;   // 0x04
  u16 efbHeight; // 0x06
};
struct VideoStub {
  inline RenderModeStub* getRenderMode() const { return pRenderMode; }
  RenderModeStub* pRenderMode; // 0x00
};
class RKSystem {
public:
  static RKSystem* spInstance;
  static inline RKSystem* getInstance() { return spInstance; }
  inline VideoStub* getVideo() const { return mVideo; }
  u8 _00[0x44];
  VideoStub* mVideo; // 0x44
};
} // namespace System

namespace Effects {
class Mgr {
public:
  static Mgr* sInstance;
};
} // namespace Effects

class LightMgrHolder {
public:
  void initLightSets(class ScnMgr* mgr);
};

class ScnMgr : public EGG::Disposer {
public:
  virtual ~ScnMgr();
  virtual void vf0c();
  virtual void init(void* heap);
  virtual void calc();
  virtual void draw(); // 0x18

  static void beginEFBCopy();
  static void endEFBCopy();

  void detachGroup(u32 idx);
  void attachGroup(u32 idx);

  u8 _10[0x20];
  void* mRenderer;                 // 0x30
  LightMgrHolder* mLightMgrHolder; // 0x34
  u8 _38[0x08];
  u16 mFlags;                      // 0x40
  u8 _42[0x98 - 0x42];
};

class ScnMgrMenu : public ScnMgr {
public:
  void setScissor(bool enable, u16 w, u16 h);
};

class ModelDirector {
public:
  void setTransparent(bool isTransparent);
  bool isLoaded() const { return (mFlags & 0x100000) != 0; }
  u32 _00;
  u32 mFlags; // 0x04
};

class TextureHolder {
public:
  void* mVtable;  // 0x00
  void* mTexture; // 0x04
};

class MenuModel {
public:
  virtual ~MenuModel();
  virtual void init() {}
  virtual void update() {}
  virtual void setVisible(bool isVisible) {}
  virtual void setTransparent(bool isTransparent);

  ModelDirector* mModel; // 0x04
};

class MenuKartModel : public MenuModel {
public:
  u8 _08[0x10];
  MenuModel mPictureModel; // 0x18
  TextureHolder* mPicture; // 0x20
  u16 mFlags;              // 0x24
  f32 mAngle;              // 0x28
};
static_assert(sizeof(MenuKartModel) == 0x2c);

class MenuKartModelMgr {
public:
  struct Player {
    u8 _00[0x09];
    bool mIsLoaded; // 0x09
    u8 _0a[0x06];
  };
  static_assert(sizeof(Player) == 0x10);

  MenuKartModel* getModel(u8 playerId, u32 modelIdx);
  inline bool isPlayerLoaded(u8 playerId) const { return mPlayers[playerId].mIsLoaded; }

  void* mVtable;       // 0x00
  u8 mModelCount;      // 0x04
  u8 mPlayerCount;     // 0x05
  u8 _06[2];           // 0x06
  Player mPlayers[4];  // 0x08
  u16 mPictureWidth;   // 0x48
  u16 mPictureHeight;  // 0x4a
};

class MenuModelMgr {
public:
  static MenuModelMgr* sInstance;
  static inline MenuModelMgr* getInstance() { return sInstance; }
  inline u8 getPlayerCount() const { return mPlayerCount; }
  inline MenuKartModelMgr* getKartModels() const { return mKartModels; }
  u8 _00[0x18];
  MenuKartModelMgr* mKartModels; // 0x18
  void* mBackModels;             // 0x1c
  bool mIsActive;                // 0x20
  u8 mPlayerCount;               // 0x21
  TextureHolder** mDriverTextures; // 0x24
  TextureHolder* mBackTexture;   // 0x28
};

extern "C" {
extern void* lbl_1_bss_5710;
extern s32 lbl_1_data_2024;
void EffectMgr_draw(Effects::Mgr* mgr);
void MiiRenderMgr_processTopAddRequest(void* p);
u8 GetLocalPlayerCount();
void TextureHolder_copyFromEFB(TextureHolder* tex, u16 x, u16 y, bool isHalf, bool clearBuf, bool fillBg);
void MenuModelMgr_draw(MenuModelMgr* mgr, s32 playerId);
TextureHolder* MenuModelMgr_getDriverTexture(MenuModelMgr* mgr, u8 playerId);
void CpuTexture_invalidate(void* capTex);
void ScnRootEx_gatherDrawScnObj(void* scnRenderer);
void ScnRootEx_ZSort(void* scnRenderer);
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

  void drawWithPassFlags();

  ScnMgr* mScnMgr; // 0x20
};

class RendererScreen : public Renderer {
public:
  RendererScreen(GameScreen* screen);
  virtual ~RendererScreen();
  u8 mCount; // 0x24
};

class RendererMenuBase : public RendererScreen {
public:
  RendererMenuBase(GameScreen* screen);
  void calc() override;
  void draw() override;
  void vf_18() override;
  ~RendererMenuBase() override;

  void drawPass0();
  void drawPass1();
};

class RendererMenu : public RendererScreen {
public:
  RendererMenu(u32 screen);
  void calc() override;
  void draw() override;
  void vf_18() override;
  ~RendererMenu() override;

  GameScreen* mMainScreen; // 0x28
  GameScreen* mSubScreen;  // 0x2c
  ScnMgrMenu* mScnMgrMenu; // 0x30
};
static_assert(sizeof(RendererMenu) == 0x34);

RendererMenuBase::RendererMenuBase(GameScreen* screen) : RendererScreen(screen) {
  0.0f;
  1.0f;
}

void RendererMenuBase::calc() {
  Renderer::calc();
}

void RendererMenuBase::draw() {
  mScreen->enableFlag20();
  mScreen->setupOrtho4(0);
  mScreen->disableFlag20();
  UI::SectionMgr::sInstance->mCurSection->draw(1);
  vf_18();
  mScreen->enableFlag20();
  mScreen->setupOrtho4(0);
  mScreen->disableFlag20();
  UI::SectionMgr::sInstance->mCurSection->draw(0);
  mScreen->setupOrtho1(0);
  ScnMgr::endEFBCopy();
}

void RendererMenuBase::drawPass0() {
  mScreen->enableFlag20();
  mScreen->setupOrtho4(0);
  mScreen->disableFlag20();
  UI::SectionMgr::sInstance->mCurSection->draw(0);
  mScreen->setupOrtho1(0);
}

void RendererMenuBase::drawPass1() {
  mScreen->enableFlag20();
  mScreen->setupOrtho4(0);
  mScreen->disableFlag20();
  UI::SectionMgr::sInstance->mCurSection->draw(1);
}

void RendererMenuBase::vf_18() {
  mScreen->setMode5(1, 0);
  mScnMgr->draw();
  EffectMgr_draw(Effects::Mgr::sInstance);
}

RendererMenu::RendererMenu(u32 screen)
    : RendererScreen(reinterpret_cast<GameScreen*>(screen)),
      mMainScreen(reinterpret_cast<GameScreen*>(screen)) {
  mSubScreen = new GameScreen(0, reinterpret_cast<GameScreen*>(screen)->mIdx);
  new GameCamera(mSubScreen, true);
}

void RendererMenu::calc() {
  mScnMgr->mFlags |= 4;
  MenuModelMgr* mgr = MenuModelMgr::sInstance;
  if (mgr != nullptr && mgr->mIsActive) {
    mCount = mgr->mPlayerCount;
  }
  Renderer::calc();
}

void RendererMenu::vf_18() {
  MiiRenderMgr_processTopAddRequest(lbl_1_bss_5710);
  lbl_1_data_2024 = 0;

  mScnMgr->detachGroup(0);
  mScnMgr->detachGroup(2);
  mScnMgr->detachGroup(1);
  mScnMgr->detachGroup(3);
  mScnMgr->mLightMgrHolder->initLightSets(mScnMgr);

  EGG::LookAtCamera* cam = mSubScreen->mCamera;
  EGG::Vector3f savedPos = cam->mPosition;
  EGG::Vector3f savedTarget = cam->mTarget;
  EGG::Vector3f savedUp = cam->mUp;
  cam->set(0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 15.0f, 0.0f, 0.0f, 0.0f);
  cam->doUpdateMatrix();

  if (MenuModelMgr::sInstance != nullptr && MenuModelMgr::sInstance->mIsActive) {
    if (GetLocalPlayerCount() == 1) {
      mScnMgr->attachGroup(3);
      ScnRootEx_gatherDrawScnObj(mScnMgr->mRenderer);
      ScnRootEx_ZSort(mScnMgr->mRenderer);

      for (s32 p = 0; p < MenuModelMgr::getInstance()->getPlayerCount(); p++) {
        if (MenuModelMgr::sInstance->mKartModels->isPlayerLoaded((u8)p) && p == 0) {
          u8 drawn = 0;
          for (u8 idx = 0; idx < MenuModelMgr::sInstance->mKartModels->mModelCount; idx++) {
            mScreen = mSubScreen;
            MenuKartModel* kart = MenuModelMgr::sInstance->mKartModels->getModel((u8)p, idx);
            if (kart == nullptr || !kart->mModel->isLoaded() || kart->mPicture == nullptr ||
                (kart->mFlags & 1)) {
              continue;
            }
            if (&kart->mPictureModel == nullptr) {
              continue;
            }
            kart->mPictureModel.setTransparent(true);
            mScreen->setFlag08();
            mScreen->setSizeX(System::RKSystem::spInstance->mVideo->pRenderMode->fbWidth);
            MenuKartModelMgr* kMgr = MenuModelMgr::sInstance->mKartModels;
            mScnMgrMenu->setScissor(true, kMgr->mPictureWidth, kMgr->mPictureHeight);
            mScreen->setMode5(1, 0);

            TextureHolder* pic = kart->mPicture;
            u8 passCount = (drawn == 0) ? 2 : 1;
            for (u8 pass = 0; pass < passCount; pass++) {
              drawWithPassFlags();
              CpuTexture_invalidate(pic->mTexture);
              u16 x = ((u32)System::RKSystem::getInstance()->getVideo()->getRenderMode()->fbWidth >> 1) -
                      ((u32)MenuModelMgr::getInstance()->getKartModels()->mPictureWidth >> 1);
              u16 y = ((u32)System::RKSystem::getInstance()->getVideo()->getRenderMode()->efbHeight >> 1) -
                      ((u32)MenuModelMgr::getInstance()->getKartModels()->mPictureHeight >> 1);
              TextureHolder_copyFromEFB(pic, x, y, false, true, false);
            }
            kart->mFlags |= 1;
            kart->mPictureModel.setTransparent(false);
            drawn++;
            if (drawn >= 2) {
              break;
            }
          }
        }
      }
    }

    mScnMgr->detachGroup(3);
    mScnMgr->attachGroup(1);
    ScnRootEx_gatherDrawScnObj(mScnMgr->mRenderer);
    ScnRootEx_ZSort(mScnMgr->mRenderer);

    for (s32 p = 0; p < MenuModelMgr::sInstance->mPlayerCount; p++) {
      mScreen = mSubScreen;
      mScreen->setFlag08();
      mScreen->setSizeX(System::RKSystem::spInstance->mVideo->pRenderMode->fbWidth);
      MenuModelMgr_draw(MenuModelMgr::sInstance, p);
      mScnMgrMenu->setScissor(true, 256, 256);
      mScreen->setMode5(1, 0);
      drawWithPassFlags();
      TextureHolder* drvTex = MenuModelMgr_getDriverTexture(MenuModelMgr::sInstance, (u8)p);
      System::RenderModeStub* rm = System::RKSystem::spInstance->mVideo->pRenderMode;
      u16 x = ((u32)rm->fbWidth >> 1) - 128;
      u16 y = ((u32)rm->efbHeight >> 1) - 128;
      TextureHolder_copyFromEFB(drvTex, x, y, false, true, false);
    }

    mScreen->setSizeX(EGG::Screen::GetSizeXMax());
    mScreen = mMainScreen;
    mScnMgr->detachGroup(1);
  }

  if (UI::Section::hasBackModel(UI::SectionMgr::sInstance->mCurSection->mSectionId) &&
      MenuModelMgr::sInstance->mIsActive) {
    mScnMgr->attachGroup(2);
    ScnRootEx_gatherDrawScnObj(mScnMgr->mRenderer);
    ScnRootEx_ZSort(mScnMgr->mRenderer);
    mScreen = mSubScreen;
    mScreen->setFlag08();
    mScreen->setSizeX(System::RKSystem::spInstance->mVideo->pRenderMode->fbWidth);
    System::RenderModeStub* rm = System::RKSystem::spInstance->mVideo->pRenderMode;
    mScnMgrMenu->setScissor(true, rm->fbWidth, rm->efbHeight);
    mScreen->setMode5(1, 0);
    drawWithPassFlags();
    TextureHolder_copyFromEFB(MenuModelMgr::sInstance->mBackTexture, 0, 0, false, true, false);
    mScreen->setSizeX(EGG::Screen::GetSizeXMax());
    mScreen = mMainScreen;
    mScnMgr->detachGroup(2);
  }

  mScnMgr->attachGroup(0);
  ScnRootEx_gatherDrawScnObj(mScnMgr->mRenderer);
  ScnRootEx_ZSort(mScnMgr->mRenderer);
  mScnMgrMenu->setScissor(false, 0, 0);
  mScreen->setMode3WithScale(1, 0);
  mScnMgr->draw();
  EffectMgr_draw(Effects::Mgr::sInstance);

  cam->mPosition = savedPos;
  cam->mTarget = savedTarget;
  cam->mUp = savedUp;
  cam->doUpdateMatrix();

  mScnMgr->attachGroup(0);
  mScnMgr->attachGroup(1);
  mScnMgr->attachGroup(2);
  mScnMgr->attachGroup(3);
}

void MenuModel::setTransparent(bool isTransparent) {
  if (mModel->isLoaded()) {
    mModel->setTransparent(isTransparent);
  }
}

void RendererMenu::draw() {
  ScnMgr::beginEFBCopy();
  vf_18();
  mScreen->enableFlag20();
  mScreen->setupOrtho4(0);
  mScreen->disableFlag20();
  UI::SectionMgr::sInstance->mCurSection->draw(1);
  mScreen->enableFlag20();
  mScreen->setupOrtho4(0);
  mScreen->disableFlag20();
  UI::SectionMgr::sInstance->mCurSection->draw(0);
  mScreen->setupOrtho1(0);
  ScnMgr::endEFBCopy();
}
