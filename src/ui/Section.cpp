// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/section/Section.hpp>

#include <egg/core/eggAllocator.hpp>
#include <host_system/RKSystem.hpp>
#include <host_system/SystemManager.hpp>
#include <net/NetManager.hpp>
#include <nw4r/ef/ef_drawinfo.hpp>
#include <rvl/gx/gx.h>
#include <rvl/gx/gxPixel.h>
#include <rvl/gx/gxTev.h>
#include <ui/Sound.hpp>
#include <ui/section/SectionMgr.hpp>
#include <ui/text/Text.hpp>

class GameScene;
extern "C" GameScene* getGameScene();

struct TVModeInfo {
  u16 mWidth;
  u16 mHeight;
  u8 _4[0xc - 0x4];
};
extern "C" TVModeInfo sTVModeInfo__Q23EGG6Screen[];
extern "C" s32 sTVMode__Q23EGG6Screen;
extern "C" u32 sStateFlags__Q26System9GameScene;

class ScreenCamera {
public:
  virtual nw4r::math::MTX34& getViewMatrix();
};

struct Screen2D {
  u8 _00[0x70];
  ScreenCamera mCamera; // 0x70
  u8 _74[0xdc - 0x74];
  f32 mPositionZ; // 0xdc
  u8 _e0[0x100 - 0xe0];
  f32 mNear; // 0x100
  f32 mFar;  // 0x104
};

struct ScreenManager {
  u8 _00[0x10];
  Screen2D* mScreen2D; // 0x10
};
extern "C" ScreenManager* lbl_1_bss_4168;
extern "C" void GXSetCullMode(u32 mode);

namespace Effects {

class Mgr {
public:
  static Mgr* sInstance;
  void calcEffect1();
  void drawEffect1(const nw4r::ef::DrawInfo& drawInfo);
};

} // namespace Effects

namespace UI {

static inline AspectRatio getAspectRatio() {
  AspectRatio aspectRatio =
      (AspectRatio)System::SystemManager::sInstance->mAspectRatio;
  return aspectRatio;
}

static inline bool isFading() {
  return System::RKSystem::spInstance->mSceneMgr
             ->getCurrentFader()->getStatus() != EGG::Fader::ESTATUS_HIDDEN;
}

Section::Section()
    : mSectionId(SECTION_NONE), mLayerCount(0), mHidepointer(false),
      mPauseGame(false), mControllerDcPause(false), mIsPaused(false),
      unk_0x38C(false), unk_0x38D(false), mIsDisconnecting(false),
      mIsInitializing(false), mLayoutAllocator(nullptr), mMoviePlayer(nullptr),
      mFriendList(nullptr) {
  // Not used, but the original has these two constants before the ones below.
  f32 zero = 0.0f;
  f32 one = 1.0f;
}

const f32 Section::sNearZ = 1001.0f;
const f32 Section::sFarZ = -1000.0f;
const f32 Section::sWideWidth = 832.0f;
const f32 Section::sWidth = 608.0f;
const f32 Section::sHeight = 456.0f;
const f32 Section::sWideScaleX = 608.0f / 832.0f;
const f32 Section::sWideScaleY = 832.0f / 608.0f;

Section::~Section() {
  delete mLayoutAllocator;
  delete mMoviePlayer;
  delete mFriendList;
}

void Section::init(SectionId sectionId) {
  mIsInitializing = true;
  mSectionId = sectionId;
  for (s32 i = 0; i < PAGE_COUNT; i++) {
    mPages[i] = nullptr;
  }
  for (s32 i = 0; i < MAX_LAYER_COUNT; i++) {
    mActivePages[i] = nullptr;
  }
  mLayerCount = 0;
  for (s32 i = 0; i < SYSTEM_PAGE_COUNT; i++) {
    mSystemPages[i] = nullptr;
  }

  if (getSceneId(mSectionId) == SCENE_ID_GLOBE) {
    mLayoutAllocator = new EGG::Allocator(
        reinterpret_cast<EGG::Heap**>(getGameScene())[0xc94 / 4], 4);
  } else {
    mLayoutAllocator = new EGG::Allocator(
        reinterpret_cast<EGG::Heap**>(getGameScene())[0xc98 / 4], 4);
  }
  nw4r::lyt::Layout::mspAllocator = mLayoutAllocator;
  mResourceAccessorList = new LayoutResourceAccessorList;
  mPictureLayoutList = new PictureLayoutList;

  if (getSceneId(mSectionId) == SCENE_ID_RACE &&
      getAspectRatio() == ASPECT_RATIO_16_9) {
    mPointerTranslationBoxSize.x = 832.0f;
    mPointerTranslationBoxSize.y = 456.0f;
  } else {
    mPointerTranslationBoxSize.x = 608.0f;
    mPointerTranslationBoxSize.y = 456.0f;
  }
  if (getSceneId(mSectionId) == SCENE_ID_RACE ||
      getAspectRatio() == ASPECT_RATIO_4_3) {
    mPointerScale.x = 1.0f;
    mPointerScale.y = 1.0f;
  } else {
    mPointerScale.x = 608.0f / 832.0f;
    mPointerScale.y = 832.0f / 608.0f;
  }

  Text::Mgr::createInstance();
  for (s32 i = 0; i < SYSTEM_PAGE_COUNT; i++) {
    createSystemPage(i);
  }
  mPauseGame = false;
  mControllerDcPause = false;
  mHidepointer = false;
  mIsPaused = false;
  unk_0x38C = false;
  unk_0x38D = false;
  mIsDisconnecting = false;
  createSectionPages(sectionId);
  mIsInitializing = false;
}

void Section::enter(u32 animDirection) {
  mAnimDirection = animDirection;
  removePageLayers(0);
  addInitialLayers(mSectionId);

  nw4r::math::VEC2 locationAdjustScale(608.0f / 832.0f, 1.0f);
  mDrawInfo.mFlag.invisiblePaneCalculateMtx = false;
  mDrawInfo.mLocationAdjustScale = locationAdjustScale;
  *Text::Mgr::sSectionDuration = 0;
  SectionPad& pad = SectionMgr::sInstance->pad;
  pad.enablePointer(
      getPageAtLayer(mLayerCount - 1)->mManipulatorManager->isPointerEnabled());
}

void Section::exit() {
  removePageLayers(0);
  SectionMgr::sInstance->pad.enablePointer(false);

  for (s32 i = 0; i < PAGE_COUNT; i++) {
    if (mPages[i]) {
      mPages[i]->dispose();
      delete mPages[i];
    }
  }
  for (s32 i = 0; i < SYSTEM_PAGE_COUNT; i++) {
    if (mSystemPages[i]) {
      mSystemPages[i]->exit();
      mSystemPages[i]->dispose();
      delete mSystemPages[i];
    }
  }

  Text::Mgr::destroyInstance();
  delete mPictureLayoutList;
  delete mResourceAccessorList;
  nw4r::lyt::Layout::mspAllocator = nullptr;
  if (mMoviePlayer) {
    mMoviePlayer->quit();
  }
  if (mIsDisconnecting) {
    while (!Net::NetManager::spInstance->isTaskThreadIdle()) {
      OSSleepTicks(OSMillisecondsToTicks((OSTime)1));
    }
  }
}

void Section::updateSystemPages() {
  for (s32 i = 0; i < SYSTEM_PAGE_COUNT; i++) {
    Pages::System* page = mSystemPages[i];
    if (!page) {
      continue;
    }
    while (true) {
      page->updateState();
      if (page->mCurrentState == STATE_EXITED) {
        page->deactivate();
      }
      if (page->mCurrentState != STATE_DEACTIVATED ||
          !page->checkForConditions()) {
        break;
      }
      page->activate();
    }
  }

  bool isPaused = mPauseGame || mControllerDcPause;
  if (getSceneId(mSectionId) == SCENE_ID_RACE) {
    if (!isPaused && mIsPaused == true) {
      Audio::RaceRSARPlayer::sInstance->resume();
    } else if (isPaused == true && !mIsPaused) {
      Audio::RaceRSARPlayer::sInstance->pause();
    }
  }
  mIsPaused = isPaused;
  unk_0x38C = mPauseGame || mHidepointer;
  unk_0x38D = mHidepointer;
}

inline void Section::updatePointer() {
  if (mLayerCount > 0) {
    SectionPad& pad = SectionMgr::sInstance->pad;
    pad.enablePointer(getPageAtLayer(mLayerCount - 1)
                          ->mManipulatorManager->isPointerEnabled());
  } else {
    SectionMgr::sInstance->pad.enablePointer(false);
  }
}

void Section::update() {
  updateLayers();
  for (s32 i = 0; i < mLayerCount; i++) {
    mActivePages[i]->incrementDuration();
  }
  for (s32 i = 0; i < SYSTEM_PAGE_COUNT; i++) {
    if (mSystemPages[i]) {
      mSystemPages[i]->incrementDuration();
    }
  }

  if (!unk_0x38D && mLayerCount > 0 &&
      SectionMgr::sInstance->mFadeSceneAction == 0 &&
      !isFading()) {
    getPageAtLayer(mLayerCount - 1)->checkActions();
  }
  if (mMoviePlayer) {
    mMoviePlayer->update();
  }
  if (mFriendList) {
    mFriendList->update();
  }

  for (s32 i = 0; i < mLayerCount; i++) {
    mActivePages[i]->updateControls();
  }
  for (s32 i = 0; i < SYSTEM_PAGE_COUNT; i++) {
    if (mSystemPages[i] &&
        mSystemPages[i]->getState() >= STATE_ACTIVATING &&
        mSystemPages[i]->getState() <= STATE_EXITING) {
      mSystemPages[i]->updateControls();
    }
  }

  (*Text::Mgr::sSectionDuration)++;
  Effects::Mgr::sInstance->calcEffect1();

  for (s32 i = 0; i < mLayerCount; i++) {
    mActivePages[i]->update();
  }
  for (s32 i = 0; i < SYSTEM_PAGE_COUNT; i++) {
    if (mSystemPages[i] &&
        mSystemPages[i]->getState() >= STATE_ACTIVATING &&
        mSystemPages[i]->getState() <= STATE_EXITING) {
      mSystemPages[i]->update();
    }
  }

  updatePointer();
}

void Section::draw(u32 curZIdx) {
  Screen2D* screen = lbl_1_bss_4168->mScreen2D;
  bool locationAdjust = false;
  screen->mNear = screen->mPositionZ - 1001.0f;
  screen->mFar = screen->mPositionZ - -1000.0f;

  u16 halfWidth = sTVModeInfo__Q23EGG6Screen[sTVMode__Q23EGG6Screen].mWidth / 2;
  u16 halfHeight = sTVModeInfo__Q23EGG6Screen[sTVMode__Q23EGG6Screen].mHeight / 2;
  f32 width = halfWidth;
  f32 height = halfHeight;
  mDrawInfo.mViewRect = nw4r::ut::Rect(-width, height, width, -height);

  bool isWide = false;
  if (getSceneId(mSectionId) != SCENE_ID_RACE &&
      System::SystemManager::sInstance->mAspectRatio ==
          ASPECT_RATIO_16_9) {
    isWide = true;
  }
  if (isWide && !(sStateFlags__Q26System9GameScene & 0x10)) {
    locationAdjust = true;
  }
  mDrawInfo.mFlag.locationAdjust = locationAdjust;
  mDrawInfo.mViewMtx = screen->mCamera.getViewMatrix();

  GXSetZMode(true, 3, true);
  GXSetZCompLoc(false);
  GXSetZTexture(0, 0x11, 0);
  GXSetCullMode(2);

  for (s32 i = 0; i < mLayerCount; i++) {
    mActivePages[i]->draw(curZIdx);
  }

  if (curZIdx == 0) {
    for (s32 i = 0; i < SYSTEM_PAGE_COUNT; i++) {
      if (mSystemPages[i] && mSystemPages[i]->getState() >= STATE_ACTIVATING &&
          mSystemPages[i]->getState() <= STATE_EXITING) {
        if (i == 1) {
          nw4r::ef::DrawInfo drawInfo;
          drawInfo.SetViewMtx(screen->mCamera.getViewMatrix());
          Effects::Mgr::sInstance->drawEffect1(drawInfo);
        }
        mSystemPages[i]->draw(curZIdx);
      }
    }
  }
}

void Section::pause() {
  if (mLayerCount > 0) {
    getPageAtLayer(mLayerCount - 1)->resetManipulatorManager();
  }
  if (mMoviePlayer) {
    mMoviePlayer->pause();
  }
  SectionMgr::sInstance->pad.enablePointer(true);
}

void Section::resume() {
  if (mMoviePlayer) {
    mMoviePlayer->play();
  }
  if (mLayerCount > 0) {
    getPageAtLayer(mLayerCount - 1)->unk8060238C();
  }
  updatePointer();
}

void Section::onTransition() {
  for (s32 i = 0; i < mLayerCount; i++) {
    mActivePages[i]->handleSectionChange();
  }
}

void Section::createMoviePlayer() {
  if (!mMoviePlayer) {
    mMoviePlayer = new MoviePlayer;
    mMoviePlayer->init();
  }
}

void Section::createFriendList() {
  if (!mFriendList) {
    mFriendList = new FriendList;
    mFriendList->init();
  }
}

void Section::createAndInitPage(PageId pageId) {
  mPages[pageId] = createPageById(pageId);
  mPages[pageId]->init(pageId);
}

void Section::createSystemPage(s32 idx) {
  mSystemPages[idx] = SectionMgr::createSystemPages(idx, mSectionId);
  if (mSystemPages[idx]) {
    mSystemPages[idx]->setup();
  }
}

void Section::addPageLayer(PageId pageId) {
  addPageLayerAnimated(pageId, mAnimDirection);
}

Page* Section::addPageLayerAnimatedReturnTopLayer(PageId pageId,
                                                  s32 animDirection) {
  s32 layer = mLayerCount;
  addPageLayerAnimated(pageId, animDirection);
  return mActivePages[layer];
}

bool Section::isPageTopLayer(const Page* page) const {
  if (mLayerCount < 1) {
    return false;
  }
  return getPageAtLayer(mLayerCount - 1) == page;
}

Page* Section::getTopLayerPage() const {
  return mLayerCount < 1 ? nullptr : getPageAtLayer(mLayerCount - 1);
}

u32 Section::isHomeMenuWorking() const {
  u32 flags = 0;
  for (s32 i = 0; i < mLayerCount; i++) {
    flags |= mActivePages[i]->isHomeMenuWorking();
  }
  for (s32 i = 0; i < SYSTEM_PAGE_COUNT; i++) {
    if (mSystemPages[i] &&
        mSystemPages[i]->mCurrentState != STATE_DEACTIVATED) {
      flags |= mSystemPages[i]->isHomeMenuWorking();
    }
  }
  return flags;
}

bool Section::isDvdEnabled() const {
  for (s32 i = 0; i < mLayerCount; i++) {
    if (!mActivePages[i]->isDVDEnabled()) {
      return false;
    }
  }
  for (s32 i = 0; i < SYSTEM_PAGE_COUNT; i++) {
    if (mSystemPages[i] &&
        mSystemPages[i]->mCurrentState != STATE_DEACTIVATED &&
        !mSystemPages[i]->isDVDEnabled()) {
      return false;
    }
  }
  return true;
}

void Section::scheduleDisconnection() {
  mIsDisconnecting = true;
  Net::NetManager::spInstance->scheduleShutdown();
}

void Section::updateLayers() {
  s32 layer = getTopLayer();
  while (layer >= 0) {
    bool hasChanged = mActivePages[layer]->updateState();
    if (layer == getTopLayer()) {
      if (mActivePages[layer]->mCurrentState == STATE_EXITED) {
        PageId nextPageId = mActivePages[layer]->getNextPage();
        s32 animDirection = mActivePages[layer]->mAnimDirection;
        removeTopLayerPage();
        if (nextPageId != PAGE_NONE) {
          addPageLayerAnimated(nextPageId, animDirection);
        } else if (mLayerCount > 0) {
          getPageAtLayer(mLayerCount - 1)->resume();
        }
        layer = getTopLayer();
      } else {
        layer--;
      }
    } else {
      layer--;
    }

    if (hasChanged) {
      layer = getTopLayer();
      if (getTopLayerPage()) {
        Page* page = getTopLayerPage();
        Audio::RaceRSARPlayer::sInstance->onPageChange(
            page->getId(), getTopLayerPage()->getState());
      }
    }
  }
}

void Section::addPageLayerAnimated(PageId pageId, s32 animDirection) {
  Page* page = mPages[pageId];
  mActivePages[mLayerCount] = page;
  mLayerCount++;
  page->setAnimDirection(animDirection);
  page->activate();
}

void Section::removeTopLayerPage() {
  getPageAtLayer(mLayerCount - 1)->deactivate();
  mActivePages[mLayerCount] = nullptr;
  mLayerCount--;
}

void Section::removePageLayers(s32 layerCount) {
  while (mLayerCount > layerCount) {
    s32 layer = mLayerCount - 1;
    mActivePages[layer]->exit();
    if (layer == mLayerCount - 1) {
      removeTopLayerPage();
    }
  }
}

const f32 Section::sLocationAdjustScaleX = 608.0f / 832.0f;
const f32 Section::sUnused_8c = 0.0f;

} // namespace UI
