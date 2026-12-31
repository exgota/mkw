// Names and layout informed by Pulsar (MIT License): 3D/Scn/ScnMgr.hpp, 3D/TextureHolder.hpp,
// 3D/Model/ModelDirector.hpp

#define NW4R_UT_COLOR_NO_DESTRUCTOR
#define NW4R_UT_COLOR_NO_COPY_CTOR
#include <rk_types.h>
#include <rvl/gx/gx.h>
#include <rvl/gx/gxFrameBuf.h>
#include <egg/core/eggAllocator.hpp>
#include <egg/core/eggBuffer.hpp>
#include <egg/core/eggDisposer.hpp>
#include <egg/core/eggHeap.hpp>
#include <egg/core/eggSystem.hpp>
#include <egg/core/eggVideo.hpp>
#include <egg/gfx/eggScreen.hpp>
#include <egg/gfx/eggTexture.hpp>
#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>
#include <host_system/RKSystem.hpp>
#include <nw4r/g3d/g3d_anmobj.hpp>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scnobj.hpp>
#include <nw4r/ut/utList.hpp>
#include <model/ModelDirector.hpp>

class ScnMgr;
class LightMgrHolder;
class GameScreen;
class TextureHolder;

struct _GXRenderModeObj;

namespace nw4r {
namespace g3d {

class ResAnmScn {
public:
  void* ptr;
  ResAnmScn() : ptr(nullptr) {}
  ResAnmScn(void* p) : ptr(p) {}
  bool Bind(ResAnmScn res);
};

class AnmScn {
public:
  u8 _00[0x1C];
  PlayPolicyFunc mPlayPolicy; // 0x1C

  static inline bool chk1(const void* p) {
    return (reinterpret_cast<u32>(p) & 0xFF000000) == 0x80000000 || (reinterpret_cast<u32>(p) & 0xFF800000) == 0x81000000;
  }
  static inline bool chk2(const void* p) { return chk1(p) || (reinterpret_cast<u32>(p) & 0xF8000000) == 0x90000000; }
  static inline bool chk3(const void* p) { return chk2(p) || (reinterpret_cast<u32>(p) & 0xFF000000) == 0xC0000000; }
  static inline bool chk4(const void* p) { return chk3(p) || (reinterpret_cast<u32>(p) & 0xFF800000) == 0xC1000000; }
  static inline bool chk5(const void* p) { return chk4(p) || (reinterpret_cast<u32>(p) & 0xF8000000) == 0xD0000000; }
  static inline bool chk6(const void* p) { return chk5(p) || (reinterpret_cast<u32>(p) & 0xFFFFC000) == 0xE0000000; }
  void SetPolicy(PlayPolicyFunc func) {
    if (!chk6(reinterpret_cast<const void*>(func))) {
      Panic("g3d_anmobj.h", 0x5f, "NW4R:Pointer Error\nfunc(=%p) is not valid pointer.", func);
    }
    mPlayPolicy = func;
  }
};

f32 PlayPolicy_Loop(f32 start, f32 end, f32 frame);

namespace G3DState {
void SetRenderModeObj(const ::_GXRenderModeObj& obj);
}

class ScnGroupEx : public ScnGroup {
public:
  static ScnGroupEx* Construct(MEMAllocator* alloc, u32* size, u32 count1, u32 count2, ResMdl opt);
  void SetResMdl(ResMdl res);
};

class ScnRoot : public ScnGroup {
public:
  static ScnRoot* Construct(MEMAllocator* allocator, u32* size, u32 maxChildren, u32 maxScnObj,
                            u32 numLightObj, u32 numLightSet);
  void SetAnmScn(AnmScn* anm);
  void GatherDrawScnObj();
};

} // namespace g3d
} // namespace nw4r

namespace EGG {
class FogManager {
public:
  explicit FogManager(u16 count);
  u8 _00[0x10];
};
} // namespace EGG

extern "C" {
nw4r::g3d::AnmScn* AnmScnRes_Construct(MEMAllocator* alloc, u32* size, nw4r::g3d::ResAnmScn anm, bool flag);
void GXInvalidateTexAll();
void GXLoadTexObj(const GXTexObj* obj, u32 mapId);
void DrawGX_beginDrawScreen(u32 a, u32 b, u32 c);
void DrawGX_drawDL_8021C058(u32 dl, const EGG::Matrix34f& mtx, GXColor color);
void g3dutil_SolveCameraFrame(void* camMtx, u32 a, const void* projData, u32 b, f32 f);
void GfxEngine_beginDraw();
void ScnRenderer_detach(void* scnRenderer);
void ScnRenderer_setPriorityDrawOpa(void* scnRenderer, nw4r::g3d::ScnObj* obj, u32 pass, u32 prio);
void ScnRenderer_setFogMgr(void* scnRenderer, void* fogMgr);
void ScnRootEx_updateFrame(void* scnRenderer);
void ScnRootEx_calcMaterial(void* scnRenderer);
void ScnRootEx_calcVtx(void* scnRenderer);
void ScnRootEx_calcWorld(void* scnRenderer);
void ScnRootEx_updateCamera(void* scnRenderer, u32 idx, const EGG::Matrix34f& viewMtx, const GameScreen& screen);
void ScnRootEx_gatherDrawScnObj(void* scnRenderer);
void ScnRootEx_ZSort(void* scnRenderer);
void ScnRootEx_drawXlu(void* scnRenderer);
void ScnRootEx_calcView(void* scnRenderer);

void ScnMgr_unregister(ScnMgr* mgr);
void ScnMgr_register(ScnMgr* mgr, s32 idx);
void fn_1_9FA6C();
void* getGameScene();

extern u32 lbl_80385FB0;
extern EGG::Allocator* lbl_80386E64;
extern GXColor lbl_80388B44;
extern s32 lbl_1_data_2020;
extern s32 lbl_1_data_2028;
extern EGG::TBuffer<GameScreen*> lbl_1_bss_4188;
}

namespace System {
struct GameScene {
  static u32 sStateFlags;
  u8 _00[0xC94];
  EGG::Heap* mMem1Heap; // 0xC94
  EGG::Heap* mMem2Heap; // 0xC98
};
} // namespace System

struct RendererStub {
  u8 _00[0x10];
  GameScreen* mScreen; // 0x10
};

extern "C" {
extern RendererStub* lbl_1_bss_4168[2];
}

struct CameraBase {
  virtual const EGG::Matrix34f& getViewMatrix() = 0;
  EGG::Matrix34f mViewMtx; // 0x04
};

namespace EGG {
class LookAtCamera {
public:
  virtual Matrix34f& getViewMatrix() { return mViewMatrix; }
  Matrix34f mViewMatrix; // 0x04
};
} // namespace EGG

class GameScreen : public EGG::Screen {
public:
  s32 mIdx;                  // 0x68
  CameraBase* mCam;          // 0x6C
  EGG::LookAtCamera mAltCam; // 0x70

  void setupOrtho1(s32 mode);
};

struct LightListBase {
  nw4r::ut::List mAcquiredList;
  nw4r::ut::List mFreeList;
};

class LightMgrHolder : public LightListBase {
public:
  explicit LightMgrHolder(ScnMgr* parent);
  virtual ~LightMgrHolder();
  virtual void loadBLIGHT();
  virtual void resetLights();
  virtual void update();
  virtual void loadBLMAP();

  u8 _1C[0x0C];
};

namespace EGG {

class ScnRootEx {
public:
  u8 _00[0x10];
  u16 mFlags; // 0x10
  u8 _12[0xA2];
  virtual ~ScnRootEx();             // 0x08
  virtual void configure();         // 0x0C
  virtual void finishDraw();        // 0x10
  virtual void vf_14();             // 0x14
  virtual void changeScnRoot(nw4r::g3d::ScnRoot* root); // 0x18

  void calcView();
  void drawOpa();
};

class ScnRenderer : public ScnRootEx {
public:
  ScnRenderer(nw4r::g3d::ScnRoot* root);
  void attach();
  void setPriorityDrawXlu(nw4r::g3d::ScnObj* scnObj, u32 pass, u32 addedPriority);
  u8 _b8[0xF0 - 0xB8];
};

} // namespace EGG

struct DrawSetting {
  u8 opaPass;   // 0x00
  u8 xluPass;   // 0x01
  u8 opaPrio;   // 0x02
  u8 xluPrio;   // 0x03
  u8 useGroup;  // 0x04
  u8 _05[3];
  u32 groupIdx; // 0x08
};

struct DrawSettingsTable {
  const DrawSetting* settings; // 0x00
  u32 count;                   // 0x04
};

static DrawSetting sDefaultDrawSettings[] = {
  { 3, 6, 0, 0, 0, { 0, 0, 0 }, 0 },
};

static DrawSettingsTable sDefaultDrawSettingsTable = {
  sDefaultDrawSettings,
  0x01000000,
};

class ScnMgrBase : public EGG::Disposer {
public:
  ScnMgrBase() {}
  virtual ~ScnMgrBase() {}
  virtual void vf0c() = 0;
};

struct ScnGroupExHolder {
  ScnGroupExHolder(ScnMgr* mgr, nw4r::g3d::ResMdl resMdl, s32 drawPriority);
  virtual ~ScnGroupExHolder() {}

  bool eqResMdl(nw4r::g3d::ResMdl b) const { return mResMdl.ptr() == b.ptr(); }
  bool matches(const ModelDirector* m) const {
    return eqResMdl(m->mResMdl) && mDrawPriority == (s32)m->mDrawPriority;
  }
  bool check1(const ModelDirector* m) const {
    return mCount > 1 && (m->mFlags & (ModelDirector::FLAG_SCENE_1 | ModelDirector::FLAG_OWN_MATERIALS)) != 0;
  }
  bool check2(const ModelDirector* m) const {
    return check1(m) && eqResMdl(m->mResMdl);
  }
  bool isSharedAndMatches(const ModelDirector* m) const {
    return check2(m) && mDrawPriority == (s32)m->mDrawPriority;
  }

  nw4r::g3d::ResMdl mResMdl;       // 0x04
  s32 mDrawPriority;               // 0x08
  nw4r::g3d::ScnGroup* mCurGroup;  // 0x0C
  nw4r::g3d::ScnGroup* mGroups[2]; // 0x10
  u32 mCount;                      // 0x18
  nw4r::ut::Node mLink;            // 0x1C
};

struct ScnGroupHolder {
  ScnGroupHolder(u32 idx) : mUnk0C(idx) {}
  virtual ~ScnGroupHolder() {}
  nw4r::g3d::ScnGroup* mGroups[2]; // 0x04
  u32 mUnk0C;                      // 0x0C
};

struct ScnCallback {
  virtual ~ScnCallback();
  virtual void vf_0c();
  virtual void vf_10();
  virtual void vf_14();
  virtual void vf_18();
  virtual void vf_1c();
  virtual void vf_20();
  virtual void vf_24();
  virtual void vf_28();
  virtual void vf_2c();
  virtual void vf_30();
  virtual void onDraw(s32 screenIdx); // 0x34
};

class ScnMgr : public ScnMgrBase {
public:
  ScnMgr(const DrawSettingsTable* drawSettings, u32 unk50, u32 groupCount);
  virtual ~ScnMgr();
  virtual void init(EGG::Heap* heap) { initImpl(heap, 16, 16); }
  virtual void vf0c() {}
  virtual void calc() {}
  virtual void draw() { drawImpl(nullptr); }
  virtual void vf1c();
  virtual void insertModel(ModelDirector* model, u32 drawPriority);
  virtual void setModelPriority(ModelDirector* model, u32 drawPriority);
  virtual void vf28();
  virtual void vf2c(ModelDirector* model) {}
  virtual void setAnmScn(const nw4r::g3d::ResFile* res, const char* name);
  virtual void vf34();
  virtual void createLightMgrHolder();
  virtual void setupCamera(GameScreen* screen);
  virtual nw4r::g3d::ScnGroup* createScnGroup(u32 idx);
  virtual void setPriorityDrawXlu(u32 rootIdx, ModelDirector* model, const DrawSetting* setting);

  void resetRenderMode();
  void initImpl(EGG::Heap* heap, u32 numLightObj, u32 numLightSet);
  void createScnGroups();
  void preDraw();
  void doneDraw();
  void postDraw();
  void drawImpl(GameScreen* screen);
  void calcScene();
  void updateClipDistances(u32 screenIdx);
  GameScreen* getCurScreen() const;
  void insertModelDirect(ModelDirector* model);
  void insertModelToGroupEx(ModelDirector* model, ScnGroupExHolder* holder);
  nw4r::g3d::ScnGroup* insertScnObj(nw4r::g3d::ScnObj* obj, nw4r::g3d::ScnGroup* root, int rootIdx, s32 drawPriority);
  void removeScnObj(nw4r::g3d::ScnObj* obj, nw4r::g3d::ScnGroup* group);
  void insertCurScnMdl(ModelDirector* model, nw4r::g3d::ScnGroup* root, u32 rootIdx);
  void removeCurScnMdl(ModelDirector* model, nw4r::g3d::ScnGroup* group);
  void setAnmScnToRoot(nw4r::g3d::ScnRoot* root, const nw4r::g3d::ResFile* res, const char* name);
  void appendGroupEx(ScnGroupExHolder* holder);
  void appendModel(ModelDirector* model);
  void removeModel(ModelDirector* model);
  void appendScreenModel(ModelDirector* model);
  void appendCallback(ScnCallback* cb);
  void removeCallback(ScnCallback* cb);
  void swapRoots();
  void updateScreenModels(GameScreen* screen);
  void registerGroupExChecked(ModelDirector* model);
  void registerGroupEx(ModelDirector* model);
  void buildGroupExs();
  void attachModelsToGroupExs();
  void gatherDrawScnObjs();
  void applyProjAdjust(GameScreen* screen);
  void applyProjAdjustCam(CameraBase* cam);
  void updateModelPriority(ModelDirector* model, u32 drawPriority);
  void detachGroup(u32 groupIdx);
  void attachGroup(u32 groupIdx);
  nw4r::g3d::ScnGroup* getTargetGroup(u32 rootIdx, u32 drawPriority);

  EGG::Heap* mHeap;                   // 0x10
  EGG::Heap* mHeap2;                  // 0x14
  EGG::Allocator* mAllocator;         // 0x18
  EGG::Allocator* mAllocator2;        // 0x1C
  EGG::Allocator* mAllocatorMem2;     // 0x20
  nw4r::g3d::ScnRoot* mCurScnRoot;    // 0x24
  nw4r::g3d::ScnRoot* mScnRoots[2];   // 0x28
  EGG::ScnRenderer* mRenderer;        // 0x30
  LightMgrHolder* mLightMgrHolder;    // 0x34
  void* mFogMgr;                      // 0x38
  const DrawSettingsTable* mDrawSettings; // 0x3C
  u16 mFlags;                         // 0x40
  nw4r::ut::List mGroupExList;        // 0x44
  u32 mUnk50;                         // 0x50
  u32 mGroupCount;                    // 0x54
  nw4r::ut::List mModelList;          // 0x58
  nw4r::ut::List mScreenModelList;    // 0x64
  nw4r::ut::List mCallbackList;       // 0x70
  u32 mCurRootIdx;                    // 0x7C
  ScnGroupHolder** mGroups;           // 0x80
  TextureHolder* mScreenTexture;      // 0x84
  u8 mHasSpecialGroup;                // 0x88
  void* mProjAdjuster;                // 0x8C
  f32 mUnk90;                         // 0x90
  u32 mUnk94;                         // 0x94
};

class TextureHolder {
public:
  TextureHolder(u16 width, u16 height, u32 format, EGG::Heap* heap);
  virtual ~TextureHolder();

  EGG::CpuTexture* mTexture; // 0x04
  GXTexObj mTextureObject;   // 0x08
};




ScnMgr::ScnMgr(const DrawSettingsTable* drawSettings, u32 unk50, u32 groupCount)
    : mAllocator(nullptr),
      mAllocator2(nullptr),
      mAllocatorMem2(nullptr),
      mCurScnRoot(nullptr),
      mRenderer(nullptr),
      mLightMgrHolder(nullptr),
      mFogMgr(nullptr),
      mDrawSettings(drawSettings),
      mFlags(0),
      mUnk50(unk50),
      mGroupCount(groupCount),
      mGroups(nullptr),
      mScreenTexture(nullptr),
      mHasSpecialGroup(0),
      mProjAdjuster(nullptr),
      mUnk90(0.0f),
      mUnk94(0) {
  if (drawSettings == nullptr) {
    mDrawSettings = &sDefaultDrawSettingsTable;
  }
  nw4r::ut::List_Init(&mModelList, 0x2c);
  nw4r::ut::List_Init(&mScreenModelList, 0x34);
  nw4r::ut::List_Init(&mGroupExList, 0x1c);
  nw4r::ut::List_Init(&mCallbackList, 0x5c);
  ScnMgr_register(this, 0);
  nw4r::g3d::G3DState::SetRenderModeObj(*reinterpret_cast<const _GXRenderModeObj*>(
      EGG::BaseSystem::sSystem->getVideo()->getRenderModeObj()));
  fn_1_9FA6C();
}

ScnMgr::~ScnMgr() {
  ScnMgr_unregister(this);
  vf1c();
}

void ScnMgr::resetRenderMode() {
  nw4r::g3d::G3DState::SetRenderModeObj(*reinterpret_cast<const _GXRenderModeObj*>(
      EGG::BaseSystem::sSystem->getVideo()->getRenderModeObj()));
}

void ScnMgr::initImpl(EGG::Heap* heap, u32 numLightObj, u32 numLightSet) {
  if (heap == nullptr) {
    mHeap = static_cast<System::GameScene*>(getGameScene())->mMem1Heap;
  } else {
    mHeap = heap;
  }
  mAllocator = new (mHeap, 4) EGG::Allocator(mHeap, 0x20);
  mAllocatorMem2 = new (static_cast<System::GameScene*>(getGameScene())->mMem2Heap, 4)
      EGG::Allocator(static_cast<System::GameScene*>(getGameScene())->mMem2Heap, 0x20);
  mHeap2 = mHeap;
  mAllocator2 = mAllocator;
  lbl_80386E64 = mAllocator;

  u32 size;
  for (int i = 0; i < 2; i++) {
    mScnRoots[i] = nw4r::g3d::ScnRoot::Construct(mAllocator, &size, 0x300, 0x300, numLightObj, numLightSet);
  }
  mCurScnRoot = mScnRoots[0];
  mRenderer = new (mHeap, 4) EGG::ScnRenderer(mCurScnRoot);
  mRenderer->mFlags |= 0x8000;
  mRenderer->configure();
  EGG::FogManager* fogMgr = new (mHeap, 4) EGG::FogManager(0x20);
  ScnRenderer_setFogMgr(mRenderer, fogMgr);
  vf34();
  mRenderer->attach();
  createLightMgrHolder();
  vf28();
  createScnGroups();
}

void ScnMgr::vf34() {}
void ScnMgr::vf28() {}

void ScnMgr::createScnGroups() {
  if (mGroupCount == 0) return;
  mGroups = new (mHeap, 4) ScnGroupHolder*[mGroupCount];
  for (u32 i = 0; i < mGroupCount; i++) {
    mGroups[i] = new ScnGroupHolder(i);
    ScnGroupHolder* h = mGroups[i];
    for (u8 j = 0; j < 2; j++) {
      h->mGroups[j] = createScnGroup(j);
      mScnRoots[j]->PushBack(h->mGroups[j]);
    }
  }
}

nw4r::g3d::ScnGroup* ScnMgr::createScnGroup(u32) {
  u32 size;
  return nw4r::g3d::ScnGroup::Construct(mAllocator, &size, 0x300);
}

void ScnMgr::createLightMgrHolder() {
  mLightMgrHolder = new (mHeap, 4) LightMgrHolder(this);
  mLightMgrHolder->loadBLIGHT();
}

void ScnMgr::preDraw() {
  if (!(System::GameScene::sStateFlags & 1)) {
    if (mLightMgrHolder != nullptr) {
      mLightMgrHolder->update();
    }
  }
  GXInvalidateTexAll();
  GfxEngine_beginDraw();
}

void ScnMgr::doneDraw() {}

void ScnMgr::postDraw() {
  mRenderer->vf_14();
  GXSetCopyFilter(
      0,
      EGG::BaseSystem::sSystem->getVideo()->getRenderModeObj()->sample,
      1,
      EGG::BaseSystem::sSystem->getVideo()->getRenderModeObj()->vert_filter);
}

void ScnMgr::drawImpl(GameScreen* screen) {
  GameScreen* scr;
  if (screen != nullptr) {
    scr = screen;
  } else {
    scr = getCurScreen();
  }
  if (scr->mIdx + 1 == lbl_1_data_2020) {
    lbl_80385FB0 |= 4;
  } else {
    lbl_80385FB0 &= ~4;
  }
  setupCamera(scr);
  ScnCallback* cb = nullptr;
  while ((cb = static_cast<ScnCallback*>(nw4r::ut::List_GetNext(&mCallbackList, cb))) != nullptr) {
    cb->onDraw(scr->mIdx);
  }
  if ((mFlags & 6) != 0 || scr->mIdx >= 1) {
    if (screen == nullptr) {
      ModelDirector* mdl = nullptr;
      while ((mdl = static_cast<ModelDirector*>(nw4r::ut::List_GetNext(&mModelList, mdl))) != nullptr) {
        if (mdl->mCurScnMdl != nullptr && mdl->mClipInfo != nullptr) {
          mdl->updateClip(scr->mIdx);
        }
      }
      updateScreenModels(scr);
    }
    ScnRootEx_calcView(mRenderer);
    mRenderer->calcView();
    if (screen != nullptr) {
      ScnRootEx_gatherDrawScnObj(mRenderer);
    } else if (mHasSpecialGroup != 0) {
      detachGroup(0);
      ScnRootEx_gatherDrawScnObj(mRenderer);
    }
    ScnRootEx_ZSort(mRenderer);
  } else {
    mRenderer->calcView();
  }
  mRenderer->drawOpa();
  ScnRootEx_drawXlu(mRenderer);
  if (mHasSpecialGroup != 0) {
    detachGroup(1);
    attachGroup(0);
    ScnRenderer_detach(mRenderer);
    ScnRootEx_gatherDrawScnObj(mRenderer);
    ScnRootEx_ZSort(mRenderer);
    mRenderer->drawOpa();
    ScnRootEx_drawXlu(mRenderer);
    attachGroup(1);
    mRenderer->attach();
  }
}

static inline GameScreen* passScreen(GameScreen* s) { return s; }
void ScnMgr::calcScene() {
  bool doUpdate = true;
  if (!(mFlags & 2)) {
    bool cond = true;
    if (System::RKSystem::getStaticInstance()->_69 != 0 &&
        System::RKSystem::getStaticInstance()->mFrameClock != 0) {
      cond = false;
    }
    if (!cond) {
      doUpdate = false;
    }
  }
  if (!(System::RKSystem::getStaticInstance()->_69 != 0 &&
        System::RKSystem::getStaticInstance()->mFrameClock != 0)) {
    for (u8 i = 0; i < lbl_1_data_2020; i++) {
      updateClipDistances(i);
    }
  }
  if (doUpdate) {
    ModelDirector* mdl = nullptr;
    while ((mdl = static_cast<ModelDirector*>(nw4r::ut::List_GetNext(&mModelList, mdl))) != nullptr) {
      if (mdl->mCurScnMdl != nullptr && mdl->mClipInfo != nullptr) {
        mdl->updateClip();
      }
    }
  }
  if (!(System::GameScene::sStateFlags & 1)) {
    ScnRootEx_updateFrame(mRenderer);
  }
  if (doUpdate) {
    ScnRootEx_calcWorld(mRenderer);
    if (!(System::GameScene::sStateFlags & 1)) {
      ScnRootEx_calcMaterial(mRenderer);
      ScnRootEx_calcVtx(mRenderer);
    }
  }
  if (!(mFlags & 6) && doUpdate) {
    GameScreen* scr = passScreen(lbl_1_bss_4188(0));
    setupCamera(scr);
    ModelDirector* mdl = nullptr;
    while ((mdl = static_cast<ModelDirector*>(nw4r::ut::List_GetNext(&mModelList, mdl))) != nullptr) {
      if (mdl->mCurScnMdl != nullptr && mdl->mClipInfo != nullptr) {
        mdl->updateClip(scr->mIdx);
      }
    }
    updateScreenModels(scr);
    ScnRootEx_calcView(mRenderer);
    if (mHasSpecialGroup != 0) {
      detachGroup(0);
    }
    ScnRootEx_gatherDrawScnObj(mRenderer);
    ScnRootEx_ZSort(mRenderer);
  } else {
    ScnRootEx_gatherDrawScnObj(mRenderer);
  }
}

void ScnMgr::setupCamera(GameScreen* screen) {
  applyProjAdjust(screen);
  const EGG::Matrix34f* viewMtx;
  if (mFlags & 1) {
    screen->SetProjectionType(EGG::Frustum::PROJ_ORTHO);
    viewMtx = &screen->mAltCam.getViewMatrix();
  } else {
    viewMtx = &screen->mCam->getViewMatrix();
  }
  ScnRootEx_updateCamera(mRenderer, 0, *viewMtx, *screen);
}

void ScnMgr::vf1c() {
  mRenderer->finishDraw();
}

void ScnMgr::updateClipDistances(u32 screenIdx) {
  ModelDirector* mdl = nullptr;
  while ((mdl = static_cast<ModelDirector*>(nw4r::ut::List_GetNext(&mModelList, mdl))) != nullptr) {
    if (mdl->mCurScnMdl != nullptr && mdl->mClipInfo != nullptr) {
      mdl->updateClipDistance(screenIdx);
    }
  }
}

GameScreen* ScnMgr::getCurScreen() const {
  if (mFlags & 2) {
    return lbl_1_bss_4168[1]->mScreen;
  }
  return lbl_1_bss_4168[0]->mScreen;
}

void ScnMgr::insertModel(ModelDirector* model, u32 drawPriority) {
  insertModelDirect(model);
  if (!(model->mFlags & (ModelDirector::FLAG_SCENE_1 | ModelDirector::FLAG_OWN_MATERIALS))) {
    registerGroupExChecked(model);
  }
}

void ScnMgr::setModelPriority(ModelDirector* model, u32 drawPriority) {
  const DrawSetting* setting = &mDrawSettings->settings[drawPriority];
  for (int i = 0; i < 2; i++) {
    mRenderer->changeScnRoot(mScnRoots[i]);
    ScnRenderer_setPriorityDrawOpa(mRenderer, model->mScnMdls[i]->mScnObj, setting->opaPass, setting->opaPrio);
    setPriorityDrawXlu(i, model, setting);
  }
  mRenderer->changeScnRoot(mScnRoots[mCurRootIdx]);
}

void ScnMgr::setPriorityDrawXlu(u32 rootIdx, ModelDirector* model, const DrawSetting* setting) {
  mRenderer->setPriorityDrawXlu(model->mScnMdls[rootIdx]->mScnObj, setting->xluPass, setting->xluPrio);
}

void ScnMgr::insertModelDirect(ModelDirector* model) {
  for (int i = 0; i < 2; i++) {
    model->mScnGroups[i] = insertScnObj(model->mScnMdls[i]->mScnObj, mScnRoots[i], i, model->mDrawPriority);
  }
}

static inline nw4r::g3d::ScnGroup* pushToGroup(nw4r::g3d::ScnObj* obj, nw4r::g3d::ScnGroup* grp) {
  grp->PushBack(obj);
  return grp;
}
void ScnMgr::insertModelToGroupEx(ModelDirector* model, ScnGroupExHolder* holder) {
  for (int i = 0; i < 2; i++) {
    model->mScnGroups[i] = pushToGroup(model->mScnMdls[i]->mScnObj, holder->mGroups[i]);
  }
}

nw4r::g3d::ScnGroup* ScnMgr::insertScnObj(nw4r::g3d::ScnObj* obj, nw4r::g3d::ScnGroup* root, int rootIdx, s32 drawPriority) {
  if (mGroupCount != 0 && drawPriority >= 0) {
    const DrawSetting* s = &mDrawSettings->settings[(u8)drawPriority];
    if (s->useGroup != 0) {
      root = mGroups[s->groupIdx]->mGroups[rootIdx];
      root->PushBack(obj);
      return root;
    }
  }
  root->PushBack(obj);
  return root;
}

void ScnMgr::removeScnObj(nw4r::g3d::ScnObj* obj, nw4r::g3d::ScnGroup* group) {
  group->Remove(obj);
}

void ScnMgr::insertCurScnMdl(ModelDirector* model, nw4r::g3d::ScnGroup* root, u32 rootIdx) {
  insertScnObj(model->mCurScnMdl->mScnObj, root, rootIdx, model->mDrawPriority);
}

void ScnMgr::removeCurScnMdl(ModelDirector* model, nw4r::g3d::ScnGroup* group) {
  group->Remove(model->mCurScnMdl->mScnObj);
}

static inline nw4r::g3d::ScnRoot* getRootInline(ScnMgr* s) { return s->mCurScnRoot; }
void ScnMgr::setAnmScn(const nw4r::g3d::ResFile* res, const char* name) {
  nw4r::g3d::ScnRoot* r = getRootInline(this);
  setAnmScnToRoot(r, res, name);
}

static inline void doBind(nw4r::g3d::ResAnmScn& r) { r.Bind(r); }
void ScnMgr::setAnmScnToRoot(nw4r::g3d::ScnRoot* root, const nw4r::g3d::ResFile* res, const char* name) {
  u32 size;
  nw4r::g3d::ResAnmScn resAnm = res->GetResAnmScn(name);
  doBind(resAnm);
  nw4r::g3d::AnmScn* anm = AnmScnRes_Construct(mAllocator, &size, resAnm, false);
  anm->SetPolicy(nw4r::g3d::PlayPolicy_Loop);
  root->SetAnmScn(anm);
}

void ScnMgr::appendGroupEx(ScnGroupExHolder* holder) {
  nw4r::ut::List_Append(&mGroupExList, holder);
}

void ScnMgr::appendModel(ModelDirector* model) {
  nw4r::ut::List_Append(&mModelList, model);
}

void ScnMgr::removeModel(ModelDirector* model) {
  nw4r::ut::List_Remove(&mModelList, model);
}

void ScnMgr::appendScreenModel(ModelDirector* model) {
  nw4r::ut::List_Append(&mScreenModelList, model);
}

void ScnMgr::appendCallback(ScnCallback* cb) {
  nw4r::ut::List_Append(&mCallbackList, cb);
}

void ScnMgr::removeCallback(ScnCallback* cb) {
  nw4r::ut::List_Remove(&mCallbackList, cb);
}

void ScnMgr::swapRoots() {
  mCurRootIdx = (~mCurRootIdx) & 1;
  mCurScnRoot = mScnRoots[mCurRootIdx];
  mRenderer->changeScnRoot(mCurScnRoot);
  ModelDirector* mdl = nullptr;
  while ((mdl = static_cast<ModelDirector*>(nw4r::ut::List_GetNext(&mModelList, mdl))) != nullptr) {
    mdl->selectScnMdl(mCurRootIdx);
  }
}

void ScnMgr::updateScreenModels(GameScreen* screen) {
  ModelDirector* mdl = nullptr;
  while ((mdl = static_cast<ModelDirector*>(nw4r::ut::List_GetNext(&mScreenModelList, mdl))) != nullptr) {
    mdl->updateScreen(screen->mIdx);
  }
}

void ScnMgr::registerGroupExChecked(ModelDirector* model) {
  if (lbl_1_data_2028 == 0 && model->mResMdl.ptr() != nullptr) {
    registerGroupEx(model);
  }
}

void ScnMgr::registerGroupEx(ModelDirector* model) {
  if (lbl_1_data_2028 != 0) return;
  ScnGroupExHolder* h = nullptr;
  bool found = false;
  while ((h = static_cast<ScnGroupExHolder*>(nw4r::ut::List_GetNext(&mGroupExList, h))) != nullptr) {
    if (h->matches(model)) {
      h->mCount++;
      found = true;
      break;
    }
  }
  if (found) return;
  new (mHeap, 4) ScnGroupExHolder(this, model->mResMdl, model->mDrawPriority);
}

static inline nw4r::g3d::ScnGroupEx* constructGroupEx(MEMAllocator* alloc, u32* size, u32 c1, u32 c2) {
  return nw4r::g3d::ScnGroupEx::Construct(alloc, size, c1, c2, nw4r::g3d::ResMdl(nullptr));
}
void ScnMgr::buildGroupExs() {
  ScnGroupExHolder* h = nullptr;
  while ((h = static_cast<ScnGroupExHolder*>(nw4r::ut::List_GetNext(&mGroupExList, h))) != nullptr) {
    if (h->mCount > 1) {
      const DrawSetting* setting = &mDrawSettings->settings[h->mDrawPriority];
      for (int i = 0; i < 2; i++) {
        u32 size;
        h->mGroups[i] = constructGroupEx(mAllocator, &size, h->mCount, h->mCount);
        static_cast<nw4r::g3d::ScnGroupEx*>(h->mGroups[i])->SetResMdl(h->mResMdl);
        ScnRenderer_setPriorityDrawOpa(mRenderer, h->mGroups[i], setting->opaPass, setting->opaPrio);
        mRenderer->setPriorityDrawXlu(h->mGroups[i], setting->xluPass, setting->xluPrio);
        insertScnObj(h->mGroups[i], mScnRoots[i], i, h->mDrawPriority);
      }
      h->mCurGroup = h->mGroups[0];
    }
  }
}

void ScnMgr::attachModelsToGroupExs() {
  ModelDirector* mdl = nullptr;
  while ((mdl = static_cast<ModelDirector*>(nw4r::ut::List_GetNext(&mModelList, mdl))) != nullptr) {
    ScnGroupExHolder* h = nullptr;
    while ((h = static_cast<ScnGroupExHolder*>(nw4r::ut::List_GetNext(&mGroupExList, h))) != nullptr) {
      if (h->isSharedAndMatches(mdl)) {
        mdl->removeFromParents();
        insertModelToGroupEx(mdl, h);
      }
    }
  }
}

void ScnMgr::gatherDrawScnObjs() {
  for (int i = 0; i < 2; i++) {
    mScnRoots[i]->GatherDrawScnObj();
  }
}

void ScnMgr::applyProjAdjust(GameScreen* screen) {
  applyProjAdjustCam(screen->mCam);
}

void ScnMgr::applyProjAdjustCam(CameraBase* cam) {
  if (mProjAdjuster != nullptr) {
    u32 val = *static_cast<u32*>(mProjAdjuster);
    g3dutil_SolveCameraFrame(&cam->mViewMtx, 0, &val, 0, mUnk90);
  }
}

ScnGroupExHolder::ScnGroupExHolder(ScnMgr* mgr, nw4r::g3d::ResMdl resMdl, s32 drawPriority)
    : mResMdl(resMdl), mDrawPriority(drawPriority), mCurGroup(nullptr), mCount(1) {
  mgr->appendGroupEx(this);
}

TextureHolder::TextureHolder(u16 width, u16 height, u32 format, EGG::Heap* heap) {
  if (heap == nullptr) {
    heap = static_cast<System::GameScene*>(getGameScene())->mMem1Heap;
  }
  mTexture = new (heap, 4) EGG::CapTexture(width, height, (GXTexFmt)format);
  mTexture->configure();
  mTexture->alloc(heap);
  mTexture->getTexObj(&mTextureObject);
}

#pragma push
#pragma legacy_struct_alignment on
extern "C" void TextureHolder_copyFromEFB(TextureHolder* self, u16 x, u16 y, bool isHalf, bool clearBuf, bool fillBg) {
  static_cast<EGG::CapTexture*>(self->mTexture)->setCapFlag(0x10);
  static_cast<EGG::CapTexture*>(self->mTexture)->clearCapFlag(0x08);
  if (clearBuf) {
    static_cast<EGG::CapTexture*>(self->mTexture)->setCapFlag(4);
    static_cast<EGG::CapTexture*>(self->mTexture)->setCapFlag(2);
    static_cast<EGG::CapTexture*>(self->mTexture)->setCapFlag(1);
  } else {
    static_cast<EGG::CapTexture*>(self->mTexture)->clearCapFlag(4);
    static_cast<EGG::CapTexture*>(self->mTexture)->clearCapFlag(2);
    static_cast<EGG::CapTexture*>(self->mTexture)->clearCapFlag(1);
  }
  if (fillBg) {
    static const GXColor black = { 0, 0, 0, 0xFF };
    lbl_1_bss_4168[0]->mScreen->FillBufferGX(2, reinterpret_cast<const nw4r::ut::Color&>(black), 0);
  }
  static_cast<EGG::CapTexture*>(self->mTexture)->copyFromScreen(x, y, isHalf, (GXTexFmt)-1);
}

extern "C" void fn_1_53B34(TextureHolder* self, f32 w, f32 h, f32 x, f32 y, bool flag) {
  lbl_1_bss_4188(0)->setupOrtho1(0);
  EGG::Vector3f scale(w, h, 1.0f);
  EGG::Vector3f trans(-w / 2.0f + x, -h / 2.0f + y, 0.0f);
  EGG::Matrix34f mtx;
  mtx.makeST(scale, trans);
  // The original keeps this texture object on an 8 byte boundary.
  union {
    GXTexObj texObj;
    s64 alignment;
  };
  self->mTexture->getTexObj(&texObj);
  GXLoadTexObj(&texObj, 0);
  DrawGX_beginDrawScreen(0, 1, !flag);
  DrawGX_drawDL_8021C058(0x10, mtx, lbl_80388B44);
}
#pragma pop

void ScnMgr::updateModelPriority(ModelDirector* model, u32 drawPriority) {
  const DrawSetting* setting = &mDrawSettings->settings[drawPriority];
  for (int i = 0; i < 2; i++) {
    ScnRenderer_setPriorityDrawOpa(mRenderer, model->mScnMdls[i]->mScnObj, setting->opaPass, setting->opaPrio);
    mRenderer->setPriorityDrawXlu(model->mScnMdls[i]->mScnObj, setting->xluPass, setting->xluPrio);
  }
}

void ScnMgr::detachGroup(u32 groupIdx) {
  mCurScnRoot->Remove(mGroups[groupIdx]->mGroups[mCurRootIdx]);
}

void ScnMgr::attachGroup(u32 groupIdx) {
  mCurScnRoot->PushBack(mGroups[groupIdx]->mGroups[mCurRootIdx]);
}

nw4r::g3d::ScnGroup* ScnMgr::getTargetGroup(u32 rootIdx, u32 drawPriority) {
  if (mGroupCount != 0) {
    const DrawSetting* s = &mDrawSettings->settings[(u8)drawPriority];
    if (s->useGroup != 0) {
      return mGroups[s->groupIdx]->mGroups[rootIdx];
    }
  }
  return mScnRoots[rootIdx];
}

TextureHolder::~TextureHolder() {}
