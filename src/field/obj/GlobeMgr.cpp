// The spinning globe with its galaxy background and camera transitions.
// Class layouts and names adapted from Pulsar (MIT, Copyright (c) 2023 MelgMKW).
#pragma legacy_struct_alignment off
#define EGG_VECTOR3F_DESTRUCTOR
#define ANM_HOLDER_FRAME_OUTLINE
#include <egg/core/eggDisposer.hpp>
#include <egg/math/eggMath.hpp>
#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>

extern "C" void Panic(const char* file, int line, const char* format, ...);

// Declared before g3d_resfile.h so MWCC emits @STRING@__ct__Q34nw4r3g3d7ResFileFPv
// before these assert strings in .data (matching original .data layout).
struct ResFileChecked {
  void* mPtr;

  static const char* className() { return "ResFile"; }

  inline void* ref() const {
    if (!mPtr) {
      const char* function = functionName();
      Panic("g3d_resfile_ac.h", 0x3c, "%s::%s: Object not valid.", className(), function);
    }
    return mPtr;
  }

  static const char* functionName() { return "ref"; }
};

#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/math/mathCast.hpp>

#include "geo/obj/ObjectMath.hpp"
#include "geo/obj/StatePtmfTrigger.hpp"
#include "model/AnmDirector.hpp"
#include "model/ModelDirector.hpp"
#include "model/ScnMgr.hpp"
#include "sound/RaceRSARPlayer.hpp"
#include "system/GameScreen.hpp"
#include "system/KPadDirector.hpp"
#include "system/Mii.hpp"
#include "system/ResourceManager.hpp"

extern "C" {
void DCFlushRange(const void* addr, u32 nBytes);
EGG::Vector3f Vec3_add(const EGG::Vector3f& a, const EGG::Vector3f& b);
EGG::Vector3f VEC3_sub(const EGG::Vector3f& a, const EGG::Vector3f& b);
EGG::Vector3f Vec3_scale(const EGG::Vector3f& v, f32 s);
EGG::Vector3f VEC3_fromCross(const EGG::Vector3f& a, const EGG::Vector3f& b);
u16 ScreenEffects_getRootScreenWidth();
u16 ScreenEffects_getRootScreenHeight();

struct GlobeSceneBase {
  u8 _000[0xc94];
  u8 mHeapCollection[4];
};
GlobeSceneBase* getGameScene();
void setGroupIdAll__14HeapCollectionFl(void* hc, s32 groupId);

extern const EGG::Vector3f RKSystem_ex;
extern const EGG::Vector3f RKSystem_ey;
extern const EGG::Vector3f lbl_802A4100; // zero

// Exported to GlobeMii.cpp
extern const f32 lbl_1_rodata_137C0 = 30.0f;
extern const f32 lbl_1_rodata_137C4 = 3.0f;
}

class GlobeMii {
public:
  GlobeMii();
  virtual void init();                              // 0x08
  virtual void update();                            // 0x0c
  virtual void setMii(const System::Mii& mii);      // 0x10
  virtual void show(s32 view);                      // 0x14
  virtual void reset();                             // 0x18
  virtual const EGG::Vector3f& getPosition() const; // 0x1c

  u8 _04[0x18c - 0x04];
  EGG::Vector3f mPosition; // 0x18c
  u8 _198[0x1a8 - 0x198];
};
static_assert(sizeof(GlobeMii) == 0x1a8);

inline const EGG::Vector3f& GlobeMii::getPosition() const {
  return mPosition;
}

class ScnMgrGlobe : public ScnMgr {
public:
  virtual void vf28();
  virtual void vf2c();
  virtual void loadEarthEnv(nw4r::g3d::ResFile& file, const char* name); // 0x30
};

struct GlobeCoords {
  f32 lat;
  f32 lon;
};

static inline nw4r::g3d::ResFileData& checkedResFileRef(const nw4r::g3d::ResFile& file) {
  return *static_cast<nw4r::g3d::ResFileData*>(
      reinterpret_cast<const ResFileChecked&>(file).ref());
}

static inline f32 toRadians(f32 degrees) {
  degrees *= 0.017453292f;
  return degrees;
}

static inline void setScreenFovY(GameScreen* screen, f32 fovY) {
  if (screen->mFovY != fovY) {
    screen->mFovY = fovY;
    f32 halfFovY = screen->mFovY / 2.0f;
    f32 sin, cos;
    nw4r::math::SinCosDeg(&sin, &cos, halfFovY);
    screen->mCotHalfFovY = cos / sin;
  }
}

class EarthModel;

class GlobeMgr {
private:
  EGG::TDisposer<GlobeMgr> mDisposer; // 0x00

public:
  static GlobeMgr* sInstance;

  static GlobeMgr* createInstance();
  static void destroyInstance();

  GlobeMgr();
  virtual ~GlobeMgr(); // vptr at 0x10

  void init(u32 earthModelCount);
  void reset();
  void setView(s32 view);
  void updatePointer();
  void update();
  void loadEarthAsync();
  void setPositionImmediate(f32 lat, f32 lon);
  void setIdleSpin();
  bool isMiiEnabled();
  void setPosition(s32 view, f32 lat, f32 lon);
  void fn_1_2405E4();
  void fn_1_2405E8();
  void setMii(const System::Mii& mii);
  void displayMii();
  void resetGlobeMii();

  nw4r::g3d::ResFile getEarthResFile() const { return mEarthResFile; }

  EarthModel* mEarthModels;          // 0x14
  void* mEarthFileData;              // 0x18
  nw4r::g3d::ResFile mEarthResFile;  // 0x1c
  f32 mScreenWidth;                  // 0x20
  f32 mScreenHeight;                 // 0x24
  EGG::Vector2f mPointerPos;         // 0x28
  bool mPointerValid;                // 0x30
  bool mLoadRequested;               // 0x31
  bool mHasEarthResFile;             // 0x32
  u8 _33;
  GlobeMii* mGlobeMii;               // 0x34
  bool mPauseGalaxy;                 // 0x38
  bool mGalaxyPaused;                // 0x39
  u8 _3a[2];
  s32 mViewState;                    // 0x3c
};
static_assert(sizeof(GlobeMgr) == 0x40);

class EarthModel : public StatePtmfTrigger<EarthModel> {
public:
  EarthModel();
  virtual ~EarthModel();

  void update();
  void state0Enter();
  void state0Update();
  void state1Enter();
  void state1Update();
  void setTarget(GlobeCoords coords, bool forceSpin, bool playSfx) __attribute__((never_inline));
  void state2Enter();
  void state2Update();
  void updateEarthMtx();
  void enterZoomCommon(f32 targetFov);
  void state5Enter();
  void state8Enter();
  void state11Enter();
  void state14Enter();
  void state17Enter();
  void state20Enter();
  void updateZoomArc();
  void setupTransition(bool isZoomOut, f32 angleDeg, f32 heightOffset, f32 targetFovY, f32 rotSpeed)
      __attribute__((never_inline));
  void state4Enter();
  void state7Enter();
  void state10Enter();
  void state13Enter();
  void state16Enter();
  void state19Enter();
  void state4Update();
  void state3Enter();
  void state3Update();
  void state6Enter();
  void state9Enter();
  void state12Enter();
  void state15Enter();
  void state18Enter();
  void state21Enter();
  void state6Update();
  void unusedEmpty();

  static void playZoomSound(u32 soundId) {
    if (Audio::RaceRSARPlayer::sInstance != nullptr) {
      Audio::RaceRSARPlayer::sInstance->playSound(soundId, 0);
    }
  }

  void resetSpinParams() {
    mSpinT = 0.0f;
    m6C = 0.1f;
    mSpinTimer = 0;
  }

  void startZoom(f32 targetFov) {
    if (mIsTextureBound) {
      if (mTargetFovY - targetFov > 2.0f) {
        playZoomSound(0x47);
      } else if (targetFov - mTargetFovY > 2.0f) {
        playZoomSound(0x48);
      }
    }
    mArcAngle = -1.5707964f;
    mTargetFovY = targetFov;
    mZoomTimer = 0;
  }

  template <u32 N>
  void initEarthStates(EarthModel* subject, StatePtmfTrigger<EarthModel>::Entry (&entries)[N]) {
    mSubject = subject;
    mEntries = entries;
    mStateCount = N;
    mIds = new u16[N];
    for (int i = 0; i < N; i++) {
      mIds[i] = 0xffff;
    }
    for (u16 i = 0; i < N; i++) {
      mIds[entries[i].id] = i;
    }
  }

  static StatePtmfTrigger<EarthModel>::Entry sStates[22];

  ModelDirector* mEarthModel;       // 0x20
  ModelDirector* mGalaxyModel;      // 0x24
  ModelDirector* mBlackBoardModel;  // 0x28
  EGG::Matrix34f mMtx;              // 0x2c
  EGG::Vector3f mPos;               // 0x5c
  f32 mSpinT;                       // 0x68
  f32 m6C;                          // 0x6c
  f32 mArcAngle;                    // 0x70
  f32 mTargetFovY;                  // 0x74
  s32 mZoomTimer;                   // 0x78
  f32 m7C;                          // 0x7c
  EGG::Vector3f mZoomStartCamPos;   // 0x80
  s32 mCamTimer;                    // 0x8c
  EGG::Vector3f mCamStartPos;       // 0x90
  EGG::Vector3f mCamStartTarget;    // 0x9c
  f32 mCamStartFovY;                // 0xa8
  EGG::Vector3f mCamDeltaPos;       // 0xac
  EGG::Vector3f mCamDeltaTarget;    // 0xb8
  f32 mCamDeltaFovY;                // 0xc4
  f32 mCamT;                        // 0xc8
  EGG::Vector2f mCoords;            // 0xcc (x=lat, y=lon)
  s32 mSpinTimer;                   // 0xd4
  EGG::Vector2f mDeltaCoords;       // 0xd8
  EGG::Vector2f mStartCoords;       // 0xe0
  u8 _e8[0xf4 - 0xe8];
  nw4r::g3d::ResFile mEarthResFile; // 0xf4
  bool mIsTextureBound;             // 0xf8
  bool mIsMiiShown;                 // 0xf9
  u8 _fa[2];
  f32 mRotSpeed;                    // 0xfc
  bool mGalaxyHighlight;            // 0x100
  u8 _101[3];
  GlobeMii* mGlobeMii;              // 0x104
  s32 mSpinDir;                     // 0x108
  s32 mDelayFrames;                 // 0x10c
};
static_assert(sizeof(EarthModel) == 0x110);

// .rodata state table (0x808A2EE8..0x808A3150)
static const StatePtmfTrigger<EarthModel>::Entry sEarthStates[22] = {
    {0,  &EarthModel::state0Enter,  &EarthModel::state0Update},
    {1,  &EarthModel::state1Enter,  &EarthModel::state1Update},
    {2,  &EarthModel::state2Enter,  &EarthModel::state2Update},
    {3,  &EarthModel::state3Enter,  &EarthModel::state3Update},
    {4,  &EarthModel::state4Enter,  &EarthModel::state4Update},
    {5,  &EarthModel::state5Enter,  &EarthModel::updateZoomArc},
    {6,  &EarthModel::state6Enter,  &EarthModel::state6Update},
    {7,  &EarthModel::state7Enter,  &EarthModel::state4Update},
    {8,  &EarthModel::state8Enter,  &EarthModel::updateZoomArc},
    {9,  &EarthModel::state9Enter,  &EarthModel::state6Update},
    {10, &EarthModel::state10Enter, &EarthModel::state4Update},
    {11, &EarthModel::state11Enter, &EarthModel::updateZoomArc},
    {12, &EarthModel::state12Enter, &EarthModel::state6Update},
    {13, &EarthModel::state13Enter, &EarthModel::state4Update},
    {14, &EarthModel::state14Enter, &EarthModel::updateZoomArc},
    {15, &EarthModel::state15Enter, &EarthModel::state6Update},
    {16, &EarthModel::state16Enter, &EarthModel::state4Update},
    {17, &EarthModel::state17Enter, &EarthModel::updateZoomArc},
    {18, &EarthModel::state18Enter, &EarthModel::state6Update},
    {19, &EarthModel::state19Enter, &EarthModel::state4Update},
    {20, &EarthModel::state20Enter, &EarthModel::updateZoomArc},
    {21, &EarthModel::state21Enter, &EarthModel::state6Update},
};

// .data static tuning parameters (0x808CBD58..0x808CBDB0)
f32 sGlobeUnk0 = 2.0f;
f32 sGlobeUnk1 = 1.0f;
static s32 sTransitionFrames = 30;
static f32 sRotSpeedFast = 0.4f;
static f32 sRotSpeedSlow = 0.1f;

static f32 sView1Y = 1.27f;
static f32 sView1Angle = 5.0f;
static f32 sView1Fov = 8.0f;

static f32 sView2Y = 0.32f;
static f32 sView2Angle = 22.0f;
static f32 sView2Fov = 1.9f;

static f32 sView3Y = 0.88f;
static f32 sView3Angle = 8.0f;
static f32 sView3Fov = 5.8f;

static f32 sView4Y = 0.32f;
static f32 sView4Angle = 22.0f;
static f32 sView4Fov = 1.9f;

static f32 sView5Y = 0.05f;
static f32 sView5Fov = 4.4f;

static f32 sView6Y = 0.1f;
static f32 sView6Angle = 0.05f;
static f32 sView6Fov = 1.6f;

// .bss globals (0x809C2C68..0x809C2CC0)
static EGG::Vector3f sDefaultCamPos(0.0f, 0.0f, 25.0f);
static EGG::Vector3f sDefaultCamTarget(0.0f, 0.0f, 3.0f);
static EGG::Vector3f sDefaultCamUp(0.0f, 1.0f, 0.0f);
static s32 sTransitionStep = 90 / sTransitionFrames;
static f32 sView5Angle = 0.0f;

GlobeMgr* GlobeMgr::sInstance;

// 0x8074d5b8
template <>
EGG::TDisposer<GlobeMgr>::~TDisposer() {
  GlobeMgr::destroyInstance();
}

// 0x8074d650
GlobeMgr* GlobeMgr::createInstance() {
  if (sInstance == nullptr) {
    sInstance = new GlobeMgr();
  }
  return sInstance;
}

// 0x8074d6cc
void GlobeMgr::destroyInstance() {
  if (sInstance != nullptr) {
    GlobeMgr* instance = sInstance;
    sInstance = nullptr;
    delete instance;
  }
}

// 0x8074d700
EarthModel::EarthModel() : mEarthResFile(nullptr) {
  nw4r::g3d::ResFile earthFile(
      System::ResourceManager::spInstance.nonvol->getFile(4, "earth_with_dummy_tex.brres", nullptr));
  earthFile.Init();
  mEarthResFile = earthFile;

  mEarthModel = new ModelDirector(0, 0);
  mEarthModel->loadSimple("earth", mEarthResFile, nullptr);

  nw4r::g3d::ResFile galaxyFile;
  ModelDirector::bindResFile(galaxyFile, 4, "galaxy.brres");
  galaxyFile.Init();
  mGalaxyModel = new ModelDirector(0, 0);
  mGalaxyModel->loadSimple("ef_galaxy", galaxyFile, nullptr);
  mGalaxyModel->linkAnimation(0, galaxyFile, "ef_galaxy", ANM_TYPE_TEX_SRT, false, nullptr, 9);
  mGalaxyModel->linkAnimation(1, galaxyFile, "ef_galaxy", ANM_TYPE_CLR, false, nullptr, 9);
  mGalaxyModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  mGalaxyModel->getAnmDirector()->play(1, 0.0f, -1.0f);
  mGalaxyHighlight = false;

  nw4r::g3d::ResFile blackBoardFile;
  ModelDirector::bindResFile(blackBoardFile, 4, "blackBoard.brres");
  blackBoardFile.Init();
  mBlackBoardModel = new ModelDirector(1, 0);
  mBlackBoardModel->loadSimple("blackBoard", blackBoardFile, nullptr);
  mBlackBoardModel->linkAnimation(0, blackBoardFile, "blackBoard", ANM_TYPE_CLR, false, nullptr, 9);
  mBlackBoardModel->getAnmDirector()->play(0, 0.0f, 0.0f);

  static_cast<ScnMgrGlobe*>(ScnMgr::sInstance[0])->loadEarthEnv(earthFile, "earth");

  mPos.setZero();
  mMtx.makeIdentity();

  initEarthStates(this, const_cast<StatePtmfTrigger<EarthModel>::Entry (&)[22]>(sEarthStates));

  EGG::Matrix34f mtx = mMtx;
  mtx.setBase(3, mPos);
  mEarthModel->setMtx(mtx);
  mGalaxyModel->setMtx(mtx);

  mCoords.x = 0.0f;
  mCoords.y = 0.0f;
  mIsTextureBound = false;
  mRotSpeed = sRotSpeedFast;
  mSpinDir = 1;
  mDelayFrames = 0;
}

// 0x8074dcc8 (StatePtmfTrigger<EarthModel>::~StatePtmfTrigger emitted at 0x8074dc64)
EarthModel::~EarthModel() {
  mEarthResFile.Release();
}

// 0x8074dd48
void EarthModel::update() {
  if (!mIsTextureBound) {
    GlobeMgr* mgr = GlobeMgr::sInstance;
    if (mgr->mHasEarthResFile) {
      mEarthResFile.Bind(mgr->mEarthResFile);
      mIsTextureBound = true;
      DCFlushRange(GlobeMgr::sInstance->mEarthResFile.ptr(),
                   checkedResFileRef(GlobeMgr::sInstance->mEarthResFile).fileHeader.fileSize);
      mBlackBoardModel->getAnmDirector()->play(0, 0.0f, 1.0f);
    }
  }
  calcState();
  EGG::Matrix34f mtx = mMtx;
  mtx.setBase(3, mPos);
  mEarthModel->setMtx(mtx);
}

// 0x8074df78
void EarthModel::state0Enter() {}

// 0x8074df7c
void EarthModel::state0Update() {}

// 0x8074df80
void EarthModel::state1Enter() {}

// 0x8074df84
void EarthModel::state1Update() {
  mCoords.y -= mRotSpeed;
  if (mCoords.y < -180.0f) {
    mCoords.y += 360.0f;
  }
  EGG::Matrix34f rotX;
  EGG::Matrix34f rotY;
  rotY.setAxisRotation(RKSystem_ey, toRadians(-mCoords.y));
  rotX.setAxisRotation(RKSystem_ex, toRadians(mCoords.x));
  rotX.multiplyTo(rotY, mMtx);
}

// 0x8074e030
void EarthModel::setTarget(GlobeCoords coords, bool forceSpin, bool playSfx) {
  mStartCoords = mCoords;
  mDeltaCoords.x = (coords.lat - 30.0f) - mCoords.x;
  mDeltaCoords.y = coords.lon - mCoords.y;
  if (forceSpin) {
    if (mDeltaCoords.x == 0.0f && mDeltaCoords.y == 0.0f) {
      mDeltaCoords.y += 360.0f * (f32)mSpinDir;
      mSpinDir *= -1.0f;
    } else if (-180.0f < mDeltaCoords.y && mDeltaCoords.y < 0.0f) {
      mDeltaCoords.y += 360.0f;
    } else if (0.0f < mDeltaCoords.y && mDeltaCoords.y < 180.0f) {
      mDeltaCoords.y += -360.0f;
    }
  } else {
    if (mDeltaCoords.y < -180.0f) {
      mDeltaCoords.y += 360.0f;
    } else if (180.0f < mDeltaCoords.y) {
      mDeltaCoords.y += -360.0f;
    }
  }
  if (mIsTextureBound && playSfx) {
    if (nw4r::math::FAbs(mDeltaCoords.y) > 20.0f || nw4r::math::FAbs(mDeltaCoords.x) > 20.0f) {
      playZoomSound(0x49);
    }
  }
}

// 0x8074e1f0
void EarthModel::state2Enter() {
  resetSpinParams();
}

// 0x8074e214
void EarthModel::state2Update() {
  mSpinTimer += sTransitionStep;
  if (mSpinTimer == 90) {
    mSpinT = 1.0f;
    mNextState = 0;
    mIsMiiShown = true;
  } else {
    mSpinT = EGG::Mathf::sin(toRadians((f32)mSpinTimer));
  }
  mCoords.x = mStartCoords.x + mDeltaCoords.x * mSpinT;
  mCoords.y = mStartCoords.y + mDeltaCoords.y * mSpinT;
  EGG::Matrix34f rotX;
  EGG::Matrix34f rotY;
  rotY.setAxisRotation(RKSystem_ey, toRadians(-mCoords.y));
  rotX.setAxisRotation(RKSystem_ex, toRadians(mCoords.x));
  rotX.multiplyTo(rotY, mMtx);
}

// 0x8074e32c
void EarthModel::updateEarthMtx() {
  EGG::Matrix34f rotY;
  EGG::Matrix34f rotX;
  rotY.setAxisRotation(RKSystem_ey, toRadians(-mCoords.y));
  rotX.setAxisRotation(RKSystem_ex, toRadians(mCoords.x));
  rotX.multiplyTo(rotY, mMtx);
}

// 0x8074e3ac
void EarthModel::enterZoomCommon(f32 targetFov) {
  startZoom(targetFov);
  EGG::LookAtCamera* cam = lbl_1_bss_4188.getScreen(0)->mCamera;
  mZoomStartCamPos.x = cam->mPosition.x;
  mZoomStartCamPos.y = cam->mPosition.y;
  mZoomStartCamPos.z = cam->mPosition.z;
}

// 0x8074e4d4
void EarthModel::state5Enter() {
  f32 v = sView1Fov;
  startZoom(v);
  EGG::LookAtCamera* cam = lbl_1_bss_4188.getScreen(0)->mCamera;
  mZoomStartCamPos.x = cam->mPosition.x;
  mZoomStartCamPos.y = cam->mPosition.y;
  mZoomStartCamPos.z = cam->mPosition.z;
}

// 0x8074e600
void EarthModel::state8Enter() {
  f32 v = sView2Fov;
  startZoom(v);
  EGG::LookAtCamera* cam = lbl_1_bss_4188.getScreen(0)->mCamera;
  mZoomStartCamPos.x = cam->mPosition.x;
  mZoomStartCamPos.y = cam->mPosition.y;
  mZoomStartCamPos.z = cam->mPosition.z;
}

// 0x8074e72c
void EarthModel::state11Enter() {
  f32 v = sView3Fov;
  startZoom(v);
  EGG::LookAtCamera* cam = lbl_1_bss_4188.getScreen(0)->mCamera;
  mZoomStartCamPos.x = cam->mPosition.x;
  mZoomStartCamPos.y = cam->mPosition.y;
  mZoomStartCamPos.z = cam->mPosition.z;
}

// 0x8074e858
void EarthModel::state14Enter() {
  f32 v = sView4Fov;
  startZoom(v);
  EGG::LookAtCamera* cam = lbl_1_bss_4188.getScreen(0)->mCamera;
  mZoomStartCamPos.x = cam->mPosition.x;
  mZoomStartCamPos.y = cam->mPosition.y;
  mZoomStartCamPos.z = cam->mPosition.z;
}

// 0x8074e984
void EarthModel::state17Enter() {
  f32 v = sView5Fov;
  startZoom(v);
  EGG::LookAtCamera* cam = lbl_1_bss_4188.getScreen(0)->mCamera;
  mZoomStartCamPos.x = cam->mPosition.x;
  mZoomStartCamPos.y = cam->mPosition.y;
  mZoomStartCamPos.z = cam->mPosition.z;
}

// 0x8074eab0
void EarthModel::state20Enter() {
  f32 v = sView6Fov;
  startZoom(v);
  EGG::LookAtCamera* cam = lbl_1_bss_4188.getScreen(0)->mCamera;
  mZoomStartCamPos.x = cam->mPosition.x;
  mZoomStartCamPos.y = cam->mPosition.y;
  mZoomStartCamPos.z = cam->mPosition.z;
}

// 0x8074ebdc
void EarthModel::updateZoomArc() {
  mZoomTimer++;
  EGG::LookAtCamera* cam = lbl_1_bss_4188.getScreen(0)->mCamera;
  EGG::Vector3f pos = cam->mPosition;
  EGG::Vector3f target = cam->mTarget;
  EGG::Matrix34f mtx;
  mtx.setBase(3, lbl_802A4100);
  EGG::Vector3f axis(1.0f, 0.0f, 0.0f);
  f32 s = EGG::Mathf::sin(toRadians((f32)mZoomTimer));
  mtx.setAxisRotation(axis, mArcAngle * s);
  EGG::Vector3f rel = VEC3_sub(pos, target);
  rel = mtx.multVector(rel);
  pos = Vec3_add(rel, target);
  EGG::Vector3f dir = VEC3_sub(target, pos);
  EGG::Vector3f up = VEC3_fromCross(dir, axis);
  up.normalise();
  cam->mPosition = pos;
  cam->mUp = up;

  GameScreen* scr = lbl_1_bss_4188.getScreen(0);
  f32 t = EGG::Mathf::sin(toRadians((f32)mZoomTimer));
  setScreenFovY(scr, 20.0f + (mTargetFovY - 20.0f) * t);
  if (mZoomTimer == 90) {
    mNextState = 1;
    mIsMiiShown = true;
  }
}

// 0x8074ee8c
void EarthModel::setupTransition(bool isZoomOut, f32 angleDeg, f32 heightOffset, f32 targetFovY,
                                 f32 rotSpeed) {
  mCamStartPos = lbl_1_bss_4188.getScreen(0)->mCamera->mPosition;
  mCamStartTarget = lbl_1_bss_4188.getScreen(0)->mCamera->mTarget;
  mCamStartFovY = lbl_1_bss_4188.getScreen(0)->mFovY;
  if (mIsTextureBound) {
    if (mCamStartFovY - targetFovY > 2.0f) {
      playZoomSound(0x47);
    } else if (targetFovY - mCamStartFovY > 2.0f) {
      playZoomSound(0x48);
    }
  }
  EGG::Vector3f endPos;
  EGG::Vector3f endTarget;
  EGG::Vector3f offset(0.0f, 0.0f, 25.0f);
  Objects::rotateAroundAxis(RKSystem_ex, offset, toRadians(angleDeg));
  EGG::Vector3f yOff(0.0f, heightOffset, 0.0f);
  endPos = Vec3_add(Vec3_add(mGlobeMii->getPosition(), offset), yOff);
  endTarget = Vec3_add(mGlobeMii->getPosition(), yOff);
  mCamDeltaPos = VEC3_sub(endPos, mCamStartPos);
  mCamDeltaTarget = VEC3_sub(endTarget, mCamStartTarget);
  mCamDeltaFovY = targetFovY - mCamStartFovY;
  mCamTimer = 0;
  mRotSpeed = rotSpeed;
  if (isZoomOut && mGalaxyHighlight) {
    mGalaxyModel->getAnmDirector()->play(1, 30.0f, -1.0f);
    mGalaxyHighlight = false;
  } else if (!isZoomOut && !mGalaxyHighlight) {
    mGalaxyModel->getAnmDirector()->play(1, 0.0f, 1.0f);
    mGalaxyHighlight = true;
  }
}

// 0x8074f210 (GlobeMii::getPosition emitted at 0x8074f208)
void EarthModel::state4Enter() {
  setupTransition(true, sView1Angle, sView1Y, sView1Fov, sRotSpeedFast);
  mDelayFrames = 1;
}

// 0x8074f260
void EarthModel::state7Enter() {
  setupTransition(false, sView2Angle, sView2Y, sView2Fov, sRotSpeedSlow);
}

// 0x8074f280
void EarthModel::state10Enter() {
  setupTransition(true, sView3Angle, sView3Y, sView3Fov, sRotSpeedFast);
}

// 0x8074f2a0
void EarthModel::state13Enter() {
  setupTransition(false, sView4Angle, sView4Y, sView4Fov, sRotSpeedSlow);
}

// 0x8074f2c0
void EarthModel::state16Enter() {
  setupTransition(true, sView5Angle, sView5Y, sView5Fov, sRotSpeedFast);
}

// 0x8074f2e4
void EarthModel::state19Enter() {
  setupTransition(false, sView6Angle, sView6Y, sView6Fov, sRotSpeedSlow);
}

// 0x8074f304
void EarthModel::state4Update() {
  if (--mDelayFrames >= 0) {
    return;
  }
  mCamTimer += sTransitionStep;
  if (mCamTimer >= 90) {
    mCamT = 1.0f;
    mNextState = 1;
    mIsMiiShown = true;
  } else {
    mCamT = EGG::Mathf::sin(toRadians((f32)mCamTimer));
  }
  EGG::LookAtCamera* cam = lbl_1_bss_4188.getScreen(0)->mCamera;
  cam->mPosition = Vec3_add(mCamStartPos, Vec3_scale(mCamDeltaPos, mCamT));
  cam->mTarget = Vec3_add(mCamStartTarget, Vec3_scale(mCamDeltaTarget, mCamT));
  setScreenFovY(lbl_1_bss_4188.getScreen(0), mCamStartFovY + mCamDeltaFovY * mCamT);

  mCoords.y -= mRotSpeed;
  if (mCoords.y < -180.0f) {
    mCoords.y += 360.0f;
  }
  EGG::Matrix34f rotY;
  EGG::Matrix34f rotX;
  rotY.setAxisRotation(RKSystem_ey, toRadians(-mCoords.y));
  rotX.setAxisRotation(RKSystem_ex, toRadians(mCoords.x));
  rotX.multiplyTo(rotY, mMtx);
}

// 0x8074f558
void EarthModel::state3Enter() {
  mCamStartPos = lbl_1_bss_4188.getScreen(0)->mCamera->mPosition;
  mCamStartTarget = lbl_1_bss_4188.getScreen(0)->mCamera->mTarget;
  mCamStartFovY = lbl_1_bss_4188.getScreen(0)->mFovY;
  mCamDeltaPos = VEC3_sub(sDefaultCamPos, mCamStartPos);
  mCamDeltaTarget = VEC3_sub(sDefaultCamTarget, mCamStartTarget);
  mCamDeltaFovY = 20.0f - mCamStartFovY;
  mCamTimer = 0;
  mRotSpeed = sRotSpeedFast;
  mStartCoords = mCoords;
  mDeltaCoords.x = -mCoords.x;
  mDeltaCoords.y = 0.0f;
  if (mGalaxyHighlight) {
    mGalaxyModel->getAnmDirector()->play(1, 30.0f, -1.0f);
    mGalaxyHighlight = false;
  }
  if (mIsTextureBound) {
    if (mCamDeltaFovY > 2.0f) {
      playZoomSound(0x48);
    }
  }
}

// 0x8074f774
void EarthModel::state3Update() {
  mCamTimer += sTransitionStep;
  if (mCamTimer == 90) {
    mCamT = 1.0f;
    mNextState = 1;
    mIsMiiShown = true;
  } else {
    mCamT = EGG::Mathf::sin(toRadians((f32)mCamTimer));
  }
  EGG::LookAtCamera* cam = lbl_1_bss_4188.getScreen(0)->mCamera;
  cam->mPosition = Vec3_add(mCamStartPos, Vec3_scale(mCamDeltaPos, mCamT));
  cam->mTarget = Vec3_add(mCamStartTarget, Vec3_scale(mCamDeltaTarget, mCamT));
  setScreenFovY(lbl_1_bss_4188.getScreen(0), mCamStartFovY + mCamDeltaFovY * mCamT);

  mCoords.x = mStartCoords.x + mDeltaCoords.x * mCamT;
  mCoords.y -= mRotSpeed;
  if (mCoords.y < -180.0f) {
    mCoords.y += 360.0f;
  }
  EGG::Matrix34f rotX;
  EGG::Matrix34f rotY;
  rotY.setAxisRotation(RKSystem_ey, toRadians(-mCoords.y));
  rotX.setAxisRotation(RKSystem_ex, toRadians(mCoords.x));
  rotX.multiplyTo(rotY, mMtx);
}

// 0x8074f9d0
void EarthModel::state6Enter() {
  resetSpinParams();
  setupTransition(true, sView1Angle, sView1Y, sView1Fov, sRotSpeedFast);
  mDelayFrames = 1;
}

// 0x8074fa40
void EarthModel::state9Enter() {
  resetSpinParams();
  setupTransition(false, sView2Angle, sView2Y, sView2Fov, sRotSpeedSlow);
}

// 0x8074fa80
void EarthModel::state12Enter() {
  resetSpinParams();
  setupTransition(true, sView3Angle, sView3Y, sView3Fov, sRotSpeedFast);
}

// 0x8074fac0
void EarthModel::state15Enter() {
  resetSpinParams();
  setupTransition(false, sView4Angle, sView4Y, sView4Fov, sRotSpeedSlow);
}

// 0x8074fb00
void EarthModel::state18Enter() {
  resetSpinParams();
  setupTransition(true, sView5Angle, sView5Y, sView5Fov, sRotSpeedFast);
}

// 0x8074fb44
void EarthModel::state21Enter() {
  resetSpinParams();
  setupTransition(false, sView6Angle, sView6Y, sView6Fov, sRotSpeedSlow);
}

// 0x8074fb84
void EarthModel::state6Update() {
  mSpinTimer += sTransitionStep;
  if (mSpinTimer >= 90) {
    mSpinT = 1.0f;
  } else {
    mSpinT = EGG::Mathf::sin(toRadians((f32)mSpinTimer));
  }
  mCoords.x = mStartCoords.x + mDeltaCoords.x * mSpinT;
  mCoords.y = mStartCoords.y + mDeltaCoords.y * mSpinT;
  EGG::Matrix34f rotX;
  EGG::Matrix34f rotY;
  rotY.setAxisRotation(RKSystem_ey, toRadians(-mCoords.y));
  rotX.setAxisRotation(RKSystem_ex, toRadians(mCoords.x));
  rotX.multiplyTo(rotY, mMtx);

  mCamTimer += sTransitionStep;
  if (mCamTimer >= 90) {
    mCamT = 1.0f;
  } else {
    mCamT = EGG::Mathf::sin(toRadians((f32)mCamTimer));
  }
  EGG::LookAtCamera* cam = lbl_1_bss_4188.getScreen(0)->mCamera;
  cam->mPosition = Vec3_add(mCamStartPos, Vec3_scale(mCamDeltaPos, mCamT));
  cam->mTarget = Vec3_add(mCamStartTarget, Vec3_scale(mCamDeltaTarget, mCamT));
  setScreenFovY(lbl_1_bss_4188.getScreen(0), mCamStartFovY + mCamDeltaFovY * mCamT);

  if (mSpinTimer >= 90 && mCamTimer >= 90) {
    mNextState = 0;
    mIsMiiShown = true;
  }
}

// 0x8074fe38
void EarthModel::unusedEmpty() {}

// 0x8074fe3c
GlobeMgr::GlobeMgr() : mEarthResFile(nullptr) {}

// 0x8074fe8c
GlobeMgr::~GlobeMgr() {
  delete[] mEarthModels;
  System::ResourceManager::spInstance.nonvol->deinitGlobeHeap();
}

// 0x8074ff54
void GlobeMgr::init(u32 earthModelCount) {
  static const u32 kGlobeHeapSize = 0x107d080;
  setGroupIdAll__14HeapCollectionFl(&getGameScene()->mHeapCollection, 9);
  System::ResourceManager::spInstance.nonvol->initGlobeHeap(kGlobeHeapSize, nullptr);
  mGlobeMii = new GlobeMii();
  mEarthModels = new EarthModel[earthModelCount];
  mEarthModels[0].mNextState = 1;
  mEarthModels[0].mGlobeMii = mGlobeMii;
  setGroupIdAll__14HeapCollectionFl(&getGameScene()->mHeapCollection, 0);
}

// 0x80750018
void GlobeMgr::reset() {
  mPointerValid = false;
  mLoadRequested = false;
  mHasEarthResFile = false;
  lbl_1_bss_4188.getScreen(0);
  mScreenWidth = ScreenEffects_getRootScreenWidth();
  lbl_1_bss_4188.getScreen(0);
  mScreenHeight = ScreenEffects_getRootScreenHeight();

  EGG::LookAtCamera* cam = lbl_1_bss_4188.getScreen(0)->mCamera;
  cam->mPosition = sDefaultCamPos;
  cam->mTarget = sDefaultCamTarget;
  cam->mUp = sDefaultCamUp;
  cam->doUpdateMatrix();

  setScreenFovY(lbl_1_bss_4188.getScreen(0), 20.0f);
  mGlobeMii->init();
  mPauseGalaxy = false;
  mGalaxyPaused = false;
}

// 0x80750238
void GlobeMgr::setView(s32 view) {
  switch (view) {
  case 0:
    mEarthModels[0].mNextState = 3;
    break;
  case 1:
    mEarthModels[0].mNextState = 4;
    break;
  case 2:
    mEarthModels[0].mNextState = 7;
    break;
  case 3:
    mEarthModels[0].mNextState = 10;
    break;
  case 4:
    mEarthModels[0].mNextState = 13;
    break;
  case 5:
    mEarthModels[0].mNextState = 16;
    break;
  case 6:
    mEarthModels[0].mNextState = 19;
    break;
  }
  mViewState = view;
  mEarthModels[0].mIsMiiShown = false;
}

// 0x807502f4
void GlobeMgr::updatePointer() {
  u8* kpad = reinterpret_cast<u8*>(System::KPadDirector::spInstance);
  if ((kpad[0x8c] >> 6) & 1) {
    mPointerValid = true;
    mPointerPos.set(mScreenWidth * *(f32*)(kpad + 0x78), mScreenHeight * -*(f32*)(kpad + 0x7c));
    return;
  }
  mPointerValid = false;
}

// 0x80750344
void GlobeMgr::update() {
  if (!mLoadRequested) {
    loadEarthAsync();
    mLoadRequested = true;
  }
  if (!mHasEarthResFile) {
    if (!System::ResourceManager::spInstance.nonvol->mIsGlobeLoadingBusy) {
      mEarthResFile = nw4r::g3d::ResFile(mEarthFileData);
      mHasEarthResFile = true;
    }
  }
  mEarthModels[0].update();
  mGlobeMii->update();
  if (mPauseGalaxy) {
    f32 frame = mEarthModels[0].mGalaxyModel->getAnmDirector()->getActive(ANM_TYPE_TEX_SRT)->getFrame();
    mEarthModels[0].mGalaxyModel->getAnmDirector()->play(0, frame, 0.0f);
    mGalaxyPaused = true;
  }
  if (!mPauseGalaxy && mGalaxyPaused) {
    f32 frame = mEarthModels[0].mGalaxyModel->getAnmDirector()->getActive(ANM_TYPE_TEX_SRT)->getFrame();
    mEarthModels[0].mGalaxyModel->getAnmDirector()->play(0, frame, 1.0f);
    mGalaxyPaused = false;
  }
}

// 0x807506c8
void GlobeMgr::loadEarthAsync() {
  System::ResourceManager::spInstance.nonvol->loadGlobeAsync(&mEarthFileData);
  mHasEarthResFile = false;
}

static inline bool inOpenRange(f32 v, f32 lo, f32 hi) {
  return lo < v && v < hi;
}

// 0x80750708
void GlobeMgr::setPositionImmediate(f32 lat, f32 lon) {
  GlobeCoords coords;
  coords.lat = inOpenRange(lat, -90.0f, 90.0f) ? lat : 0.0f;
  // Both range checks use lat. The second selects lon.
  coords.lon = inOpenRange(lat, -180.0f, 180.0f) ? lon : 0.0f;
  bool isMode3 = mViewState == 3;
  mEarthModels[0].setTarget(coords, isMode3, false);
  mEarthModels[0].mNextState = 2;
  mEarthModels[0].mIsMiiShown = false;
}

// 0x807507ec
void GlobeMgr::setIdleSpin() {
  mEarthModels[0].mNextState = 1;
}

// 0x807507fc
bool GlobeMgr::isMiiEnabled() {
  return mEarthModels[0].mIsMiiShown;
}

// 0x80750808
void GlobeMgr::setPosition(s32 view, f32 lat, f32 lon) {
  GlobeCoords coords;
  coords.lat = inOpenRange(lat, -90.0f, 90.0f) ? lat : 0.0f;
  coords.lon = inOpenRange(lat, -180.0f, 180.0f) ? lon : 0.0f;
  bool isMode3 = mViewState == 3;
  mEarthModels[0].setTarget(coords, isMode3, true);
  switch (view) {
  case 0:
    mEarthModels[0].mNextState = 3;
    break;
  case 1:
    mEarthModels[0].mNextState = 6;
    break;
  case 2:
    mEarthModels[0].mNextState = 9;
    break;
  case 3:
    mEarthModels[0].mNextState = 12;
    break;
  case 4:
    mEarthModels[0].mNextState = 15;
    break;
  case 5:
    mEarthModels[0].mNextState = 18;
    break;
  case 6:
    mEarthModels[0].mNextState = 21;
    break;
  }
  mViewState = view;
  mEarthModels[0].mIsMiiShown = false;
}

// 0x80750998
void GlobeMgr::fn_1_2405E4() {}

// 0x8075099c
void GlobeMgr::fn_1_2405E8() {}

// 0x807509a0
void GlobeMgr::setMii(const System::Mii& mii) {
  mGlobeMii->setMii(mii);
}

// 0x807509b4
void GlobeMgr::displayMii() {
  mGlobeMii->show(mViewState);
}

// 0x807509d0
void GlobeMgr::resetGlobeMii() {
  mGlobeMii->reset();
}

inline EGG::Vector3f::~Vector3f() {}
