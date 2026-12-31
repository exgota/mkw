// Names and layout informed by Pulsar (MIT License): 3D/Model/Menu/MenuModelMgr.hpp

#include <egg/core/eggDisposer.hpp>
#include <egg/core/eggExpHeap.hpp>
#include <egg/core/eggHeap.hpp>
#include <rk_types.h>
#include <rvl/gx/gx.h>

class BackModelMgr {
public:
  BackModelMgr();
  virtual ~BackModelMgr();
  void init();
  void update();
  void setModel(s32 type, bool restart);
  void setVisible(bool isVisible);
  u8 _04[0x0c];
};
static_assert(sizeof(BackModelMgr) == 0x10);

class MenuDriverModel;

class MenuDriverModelMgr {
public:
  struct Player {
    s32 mCharacterId;        // 0x00
    bool mIsVisible;         // 0x04
    MenuDriverModel* mModel; // 0x08
  };

  MenuDriverModelMgr(u8 playerCount);
  virtual ~MenuDriverModelMgr();
  void init();
  void update();
  void showPlayer(s32 playerId);
  void setPlayerVisible(s32 playerId, bool isVisible);
  void setPlayerCharacter(s32 playerId, s32 characterId);

  MenuDriverModel* mModels; // 0x04
  u8 mPlayerCount;          // 0x08
  u8 mModelCount;           // 0x09
  s32 mLongestAnimation;    // 0x0c
  Player mPlayers[4];       // 0x10
  u8 _40[0x14];
};
static_assert(sizeof(MenuDriverModelMgr) == 0x54);

class TextureHolder {
public:
  TextureHolder(u16 width, u16 height, u32 format, EGG::Heap* heap);
  virtual ~TextureHolder();
  void* mTexture;          // 0x04
  GXTexObj mTextureObject; // 0x08
};
static_assert(sizeof(TextureHolder) == 0x28);

class MenuKartModel {
public:
  u8 _00[0x20];
  TextureHolder* mPicture; // 0x20
  u16 mFlags;              // 0x24
  f32 mAngle;              // 0x28
};
static_assert(sizeof(MenuKartModel) == 0x2c);

class MenuKartModelMgr {
public:
  MenuKartModelMgr(u8 playerCount);
  virtual ~MenuKartModelMgr();
  void reset();
  void update();
  void showPlayer(s32 playerId);
  void setPlayerVehicle(u8 playerId, s32 vehicleId);
  void requestLoad(u8 playerId);
  void setPlayerVisible(u8 playerId, bool isVisible);
  MenuKartModel* getPlayerModel(u8 playerId);
  MenuKartModel* getModel(u8 playerId, u32 modelIdx);

  u8 _04[0x48];
  void (*mLoadCallback)(u8); // 0x4c
  u8 _50[0x0c];
};
static_assert(sizeof(MenuKartModelMgr) == 0x5c);

namespace UI {
enum SectionId { SECTION_NONE = 0 };

class Section {
public:
  static bool hasBackModel(SectionId id);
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
  u16 fbWidth;  // 0x04
  u16 efbHeight; // 0x06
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
struct GameSceneStub {
  u8 _00[0xc94];
  EGG::Heap* mMem1Heap; // 0xc94
  EGG::Heap* mMem2Heap; // 0xc98
};
} // namespace System

extern "C" {
System::GameSceneStub* getGameScene();
u8 GetLocalPlayerCount();
bool fn_1_8E2F8();
}

class MenuModelMgr;

class MenuModelMgr {
public:
  static MenuModelMgr* sInstance;

  EGG::TDisposer<MenuModelMgr> mDisposer; // 0x00

  MenuModelMgr();
  virtual ~MenuModelMgr();

  static inline void destroyInstanceImpl() {
    if (sInstance != nullptr) {
      MenuModelMgr* p = sInstance;
      sInstance = nullptr;
      delete p;
    }
  }

  TextureHolder* getKartTexture(u8 playerId, u32 modelIdx);

  MenuDriverModelMgr* mDriverModels; // 0x14
  MenuKartModelMgr* mKartModels;     // 0x18
  BackModelMgr* mBackModels;         // 0x1c
  bool mIsActive;                    // 0x20
  u8 mPlayerCount;                   // 0x21
  TextureHolder** mDriverTextures;   // 0x24
  TextureHolder* mBackTexture;       // 0x28
  EGG::ExpHeap* mMiiHeaps[4];        // 0x2c
  EGG::ExpHeap* mPictureHeap;        // 0x3c
};
static_assert(sizeof(MenuModelMgr) == 0x40);

MenuModelMgr* MenuModelMgr::sInstance;

template <>
EGG::TDisposer<MenuModelMgr>::~TDisposer() {
  MenuModelMgr::destroyInstanceImpl();
}

extern "C" MenuModelMgr* MenuModelMgr_createInstance() {
  if (MenuModelMgr::sInstance == nullptr) {
    MenuModelMgr::sInstance = new MenuModelMgr();
  }
  return MenuModelMgr::sInstance;
}

extern "C" void fn_1_8DC98() {
  MenuModelMgr::destroyInstanceImpl();
}

MenuModelMgr::MenuModelMgr()
    : mDriverModels(nullptr),
      mKartModels(nullptr),
      mBackModels(nullptr),
      mIsActive(false),
      mPlayerCount(0),
      mPictureHeap(nullptr) {}

MenuModelMgr::~MenuModelMgr() {
  if (mPictureHeap != nullptr) {
    mPictureHeap->destroy();
    mPictureHeap = nullptr;
  }
  for (s32 i = 0; i < mPlayerCount; i++) {
    if (mMiiHeaps[i] != nullptr) {
      mMiiHeaps[i]->destroy();
      mMiiHeaps[i] = nullptr;
    }
  }
}

extern "C" void MenuModelMgr_start(MenuModelMgr* self) {
  if (self->mIsActive) {
    self->mDriverModels->init();
    self->mKartModels->reset();
  }
  if (self->mBackModels != nullptr) {
    self->mBackModels->init();
  }
}

extern "C" void MenuModelMgr_init(MenuModelMgr* self, u8 playerCount, void (*loadCallback)(u8)) {
  if (UI::Section::hasBackModel(UI::SectionMgr::sInstance->mCurSection->mSectionId)) {
    self->mBackModels = new BackModelMgr();
    self->mBackTexture = new TextureHolder(
        System::RKSystem::spInstance->mVideo->pRenderMode->fbWidth,
        System::RKSystem::spInstance->mVideo->pRenderMode->efbHeight, 5, nullptr);
  }
  self->mPlayerCount = playerCount;
  if (GetLocalPlayerCount() == 1) {
    self->mPictureHeap = EGG::ExpHeap::create(0x40000, getGameScene()->mMem1Heap, 0);
  }
  if (fn_1_8E2F8()) {
    for (s32 i = 0; i < self->mPlayerCount; i++) {
      self->mMiiHeaps[i] = EGG::ExpHeap::create(0x8000, getGameScene()->mMem2Heap, 0);
    }
  }
  self->mIsActive = true;
  self->mDriverModels = new MenuDriverModelMgr(playerCount);
  self->mKartModels = new MenuKartModelMgr(playerCount);
  self->mKartModels->mLoadCallback = loadCallback;
  self->mDriverTextures = new TextureHolder*[self->mPlayerCount];
  for (u8 i = 0; i < self->mPlayerCount; i++) {
    self->mDriverTextures[i] = new TextureHolder(256, 256, 5, nullptr);
  }
}

extern "C" void MenuModelMgr_update(MenuModelMgr* self) {
  if (self->mIsActive) {
    self->mDriverModels->update();
    self->mKartModels->update();
  }
  if (self->mBackModels != nullptr) {
    self->mBackModels->update();
  }
}

extern "C" void MenuModelMgr_draw(MenuModelMgr* self, s32 playerId) {
  if (self->mIsActive) {
    self->mDriverModels->showPlayer(playerId);
    self->mKartModels->showPlayer(playerId);
  }
}

extern "C" void fn_1_8E19C(MenuModelMgr* self, u8 playerId) {
  if (self->mIsActive) {
    self->mKartModels->requestLoad(playerId);
  }
}

extern "C" void fn_1_8E1B4(MenuModelMgr* self, s32 playerId, s32 characterId) {
  if (self->mIsActive) {
    self->mDriverModels->setPlayerCharacter(playerId, characterId);
  }
}

extern "C" void fn_1_8E1CC(MenuModelMgr* self, u8 playerId, s32 vehicleId) {
  if (self->mIsActive) {
    self->mKartModels->setPlayerVehicle(playerId, vehicleId);
  }
}

extern "C" void MenuModelMgr_requestBackModel(MenuModelMgr* self, s32 type) {
  self->mBackModels->setModel(type, false);
}

extern "C" void fn_1_8E1F0(MenuModelMgr* self, s32 playerId, bool isVisible) {
  if (self->mIsActive) {
    self->mDriverModels->setPlayerVisible(playerId, isVisible);
  }
}

extern "C" void fn_1_8E208(MenuModelMgr* self, u8 playerId, bool isVisible) {
  if (self->mIsActive) {
    self->mKartModels->setPlayerVisible(playerId, isVisible);
  }
}

extern "C" void MenuModelMgr_toggleBackModel(MenuModelMgr* self, bool isVisible) {
  self->mBackModels->setVisible(isVisible);
}

extern "C" GXTexObj* MenuModelMgr_getTexObj(MenuModelMgr* self, u8 playerId) {
  return &self->mDriverTextures[playerId]->mTextureObject;
}

extern "C" MenuDriverModel* fn_1_8E23C(MenuModelMgr* self, s32 playerId) {
  if (self->mIsActive) {
    return self->mDriverModels->mPlayers[playerId].mModel;
  }
  return nullptr;
}

extern "C" MenuKartModel* fn_1_8E264(MenuModelMgr* self, u8 playerId) {
  if (self->mIsActive) {
    return self->mKartModels->getPlayerModel(playerId);
  }
  return nullptr;
}

extern "C" TextureHolder* MenuModelMgr_getDriverTexture(MenuModelMgr* self, u8 playerId) {
  return self->mDriverTextures[playerId];
}

TextureHolder* MenuModelMgr::getKartTexture(u8 playerId, u32 modelIdx) {
  TextureHolder* tex = nullptr;
  if (mIsActive) {
    MenuKartModel* mdl = mKartModels->getModel(playerId, modelIdx);
    if (mdl != nullptr && (mdl->mFlags & 1)) {
      tex = mdl->mPicture;
    }
  }
  return tex;
}

extern "C" EGG::ExpHeap* fn_1_8E2E8(MenuModelMgr* self, u8 playerId) {
  return self->mMiiHeaps[playerId];
}

extern "C" bool fn_1_8E2F8() {
  switch (UI::SectionMgr::sInstance->mCurSection->mSectionId) {
  case 0x3D:
  case 0x3E:
  case 0x4E:
  case 0x50:
  case 0x54:
  case 0x7F:
  case 0x80:
  case 0x81:
    return true;
  case 0x4B:
  case 0x4C:
    return GetLocalPlayerCount() >= 2;
  default:
    return false;
  }
}
