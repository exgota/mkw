// Names of nw4r::g3d::ResAnmScn from https://github.com/kiwi515/ogws, decompiled by kiwi515 and GibHaltmannKill.

#include "camera/RKAwardDemoCamera.hpp"

#include "host_system/SystemManager.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartObjectProxy.hpp"
#include "model/ModelDirector.hpp"
#include "model/ScnMgr.hpp"
#include "system/GameScreen.hpp"

RKAwardDemoCamera* RKAwardDemoCamera::spInstance;

extern "C" {
const char* GetPath(const char* format, ...);
nw4r::g3d::ResAnmScn GetResAnmScn__Q34nw4r3g3d7ResFileCFPCc(const nw4r::g3d::ResFile* file, const char* name);
void loadFromAnmScn__Q23EGG7FrustumFQ34nw4r3g3d9ResAnmScnifUl(GameScreen* screen, nw4r::g3d::ResAnmScn animation, u32 cameraIdx, u32 flags,
                 f32 frame);
void applyProjAdjustCam__6ScnMgrFP10CameraBase(ScnMgr* scnMgr, RaceCamera* camera);
}

AutoCameraMoverAwardWin::AutoCameraMoverAwardWin(RaceCamera* camera)
    : AutoCameraMoverRace(camera), mAnimationIdx(0), mIsRunFinished(false) {
  mMode = MODE_SEQUENCE;
}

void AutoCameraMoverAwardWin::init() {
  AutoCameraMoverRace::init();
  mCourseCamera = getOpeningCamera();
  startState();
}

void AutoCameraMoverAwardWin::calc() {
  if (RKAwardDemoCamera::spInstance->isPlaying()) {
    if (RKAwardDemoCamera::spInstance->isFinished() && mAnimationIdx < 1) {
      mAnimationIdx++;
      RKAwardDemoCamera::spInstance->play(mAnimationIdx);
    }
  } else {
    RKAwardDemoCamera::spInstance->setStarted(false);
    if (!mIsRunFinished) {
      AutoCameraMoverRace::calc();
    } else {
      RKAwardDemoCamera::spInstance->play(static_cast<u32>(mAnimationIdx));
    }
    if (mIsLastCamera) {
      if (!mIsRunFinished) {
        RKAwardDemoCamera::spInstance->setStarted(true);
      }
      mIsRunFinished = true;
    }
  }
}

AutoCameraMoverAwardLoss::AutoCameraMoverAwardLoss(RaceCamera* camera)
    : AutoCameraMoverRace(camera) {
  mMode = MODE_SEQUENCE;
}

void AutoCameraMoverAwardLoss::init() {
  AutoCameraMoverRace::init();
  mCourseCamera = getOpeningCamera();
  startState();
}

void AutoCameraMoverAwardLoss::calc() { AutoCameraMoverRace::calc(); }

// The files of the winning run
static const char* sWinFiles[] = {"123dai", "hiradai2", "hiradai3", "hiradai4"};
static const char* sWinAnimation = "demowin0";

template <>
EGG::TDisposer<RKAwardDemoCamera>::~TDisposer() {
  RKAwardDemoCamera::destroyInstance();
}

RKAwardDemoCamera* RKAwardDemoCamera::createInstance() {
  if (spInstance == nullptr) {
    spInstance = new RKAwardDemoCamera();
  }
  return spInstance;
}

void RKAwardDemoCamera::destroyInstance() {
  if (spInstance != nullptr) {
    RKAwardDemoCamera* instance = spInstance;
    spInstance = nullptr;
    delete instance;
  }
}

RKAwardDemoCamera::~RKAwardDemoCamera() {}

RKAwardDemoCamera::RKAwardDemoCamera()
    : mAnimation(nullptr), mIsFinished(true), mIsWin(true), mIdx(-1) {}

void RKAwardDemoCamera::load(bool isWin) {
  mIsWin = isWin;
  if (mIsWin) {
    loadWin();
  } else {
    loadLoss();
  }
}

void RKAwardDemoCamera::loadWin() {
  nw4r::g3d::ResFile file;
  ModelDirector::bindResFile(file, 7, GetPath("%s.brres", sWinFiles[0]));
  for (s32 num = 0; num < ANIMATION_COUNT; num++) {
    mAnimations[num] = GetResAnmScn__Q34nw4r3g3d7ResFileCFPCc(&file, GetPath("%s%d", sWinAnimation, num + 1));
    if (!mAnimations[num].IsValid()) {
      Panic("RKAwardDemoCamera.cpp", 215, "NW4R:Failed assertion mResCamAnm[num].IsValid()");
    }
  }
}

void RKAwardDemoCamera::loadLoss() {
  nw4r::g3d::ResFile file;
  const char* name = "demolos01";
  ModelDirector::bindResFile(file, 7, GetPath("%s.brres", name));
  const char* aspectRatio = System::SystemManager::sInstance->mAspectRatio == 0 ? "4vs3" : "16vs9";
  mAnimations[0] = GetResAnmScn__Q34nw4r3g3d7ResFileCFPCc(&file, GetPath("%s_%s", name, aspectRatio));
  if (!mAnimations[0].IsValid()) {
    Panic("RKAwardDemoCamera.cpp", 241, "NW4R:Failed assertion mResCamAnm[0].IsValid()");
  }
  mAnimation = &mAnimations[0];
}

inline bool RKAwardDemoCamera::clampFrame() {
  f32 end = mAnimation->GetNumFrame();
  if (end < mFrame) {
    mFrame = end;
    return true;
  }
  return false;
}

void RKAwardDemoCamera::calc(bool isPaused) {
  if (mIsWin) {
    calcWin(isPaused);
  } else {
    calcLoss();
  }
  if (mAnimation != nullptr) {
    applyProjAdjustCam__6ScnMgrFP10CameraBase(ScnMgr::sInstance[0], CameraManager::spInstance->getSortedCamera(0));
  }
}

static inline GameScreen* getFirstScreen(ScreensHolder& screens) {
  if (screens.mScreenCount <= 0) {
    screens.onInvalidIndex();
  }
  return screens.mScreens[0];
}

void RKAwardDemoCamera::calcWin(bool isPaused) {
  if (mAnimation != nullptr) {
    if (!isPaused) {
      mFrame += 1.0f;
    }
    if (!mIsFinished && clampFrame()) {
      mIsFinished = true;
    }
    ScnMgr::sInstance[0]->mCameraAnimation = mAnimation;
    ScnMgr::sInstance[0]->mCameraFrame = mFrame;
    loadFromAnmScn__Q23EGG7FrustumFQ34nw4r3g3d9ResAnmScnifUl(getFirstScreen(lbl_1_bss_4188), *mAnimation, 0, 6, mFrame);
  }
}

void RKAwardDemoCamera::calcLoss() {
  ScnMgr::sInstance[0]->mCameraAnimation = mAnimation;
  ScnMgr::sInstance[0]->mCameraFrame = 0.0f;
  loadFromAnmScn__Q23EGG7FrustumFQ34nw4r3g3d9ResAnmScnifUl(getFirstScreen(lbl_1_bss_4188), *mAnimation, 0, 6, 0.0f);
}

void RKAwardDemoCamera::showPlayers() {
  for (u8 i = 0; i < Kart::KartObjectManager::spInstance->getCount(); i++) {
    Kart::KartObjectManager::spInstance->getObject(i)->shouldVanishPlayer(true);
  }
}

bool RKAwardDemoCamera::isEnding() const {
  bool isEnding = false;
  if (mAnimation == nullptr && mIdx == -1) {
    isEnding = true;
  }
  if (mAnimation != nullptr && mIdx == 0 && mFrame < 400.0f) {
    isEnding = true;
  }
  return isEnding;
}
