// Names and layout informed by Pulsar (MIT License): 3D/Scn/ScnMgr.hpp

#include <egg/core/eggAllocator.hpp>
#include <egg/core/eggDisposer.hpp>
#include <egg/core/eggHeap.hpp>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scnobj.hpp>
#include <nw4r/ut/utList.hpp>
#include <rk_types.h>

class GameScreen;
class ModelDirector;
class ScnMgr;

struct DrawSetting {
  u8 opaPass;    // 0x00
  u8 xluPass;    // 0x01
  u8 opaPrio;    // 0x02
  u8 xluPrio;    // 0x03
  u8 useGroup;   // 0x04
  u8 _05[3];     // 0x05
  u32 groupIdx;  // 0x08
};
static_assert(sizeof(DrawSetting) == 0x0c);

struct DrawSettingsTable {
  const DrawSetting* settings; // 0x00
  u8 count;                    // 0x04
};
static_assert(sizeof(DrawSettingsTable) == 0x08);

namespace nw4r {
namespace g3d {

class Camera {
public:
  void* ptr;
  Camera(void* p) : ptr(p) {}
  void SetScissor(u32 x, u32 y, u32 w, u32 h);
};

class ScnRoot : public ScnGroup {
public:
  static ScnRoot* Construct(MEMAllocator* allocator, u32* size, u32 maxChildren, u32 maxScnObj,
                            u32 numLightObj, u32 numLightSet);
  Camera GetCurrentCamera();
};

} // namespace g3d
} // namespace nw4r

namespace System {
struct RenderModeStub {
  u8 _00[0x04];
  u16 fbWidth;   // 0x04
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
} // namespace System

struct LightListBase {
  nw4r::ut::List mAcquiredList;
  nw4r::ut::List mFreeList;
};

class LightMgrHolder : public LightListBase {
public:
  virtual ~LightMgrHolder();
  virtual void loadBLIGHT();
  virtual void resetLights();
  virtual void update();
  virtual void loadBLMAP();

  u8 _1c[0x0c];
};
static_assert(sizeof(LightMgrHolder) == 0x28);

class LightMgrHolderMenu : public LightMgrHolder {
public:
  explicit LightMgrHolderMenu(ScnMgr* parent);
};
static_assert(sizeof(LightMgrHolderMenu) == 0x28);

class LightMgrHolderMii : public LightMgrHolder {
public:
  explicit LightMgrHolderMii(ScnMgr* parent);
};
static_assert(sizeof(LightMgrHolderMii) == 0x28);

class ScnMgrBase : public EGG::Disposer {
public:
  virtual ~ScnMgrBase();
  virtual void vf0c() = 0;
};

class ScnMgr : public ScnMgrBase {
public:
  ScnMgr(const DrawSettingsTable* drawSettings, u32 unk50, u32 groupCount);
  virtual ~ScnMgr();
  virtual void vf0c();
  virtual void init(EGG::Heap* heap);
  virtual void calc();
  virtual void draw();
  virtual void vf1c();
  virtual void insertModel(ModelDirector* model, u32 drawPriority);
  virtual void setModelPriority(ModelDirector* model, u32 drawPriority);
  virtual void vf28();
  virtual void vf2c(ModelDirector* model);
  virtual void setAnmScn(const nw4r::g3d::ResFile* res, const char* name);
  virtual void vf34();
  virtual void createLightMgrHolder();
  virtual void setupCamera(GameScreen* screen);
  virtual nw4r::g3d::ScnGroup* createScnGroup(u32 idx);
  virtual void setPriorityDrawXlu(u32 rootIdx, ModelDirector* model, const DrawSetting* setting);

  void setAnmScnToRoot(nw4r::g3d::ScnRoot* root, const nw4r::g3d::ResFile* res, const char* name);

  EGG::Heap* mHeap;                 // 0x10
  EGG::Heap* mHeap2;                // 0x14
  EGG::Allocator* mAllocator;       // 0x18
  EGG::Allocator* mAllocator2;      // 0x1C
  EGG::Allocator* mAllocatorMem2;   // 0x20
  nw4r::g3d::ScnRoot* mCurScnRoot;  // 0x24
  nw4r::g3d::ScnRoot* mScnRoots[2]; // 0x28
  void* mRenderer;                  // 0x30
  LightMgrHolder* mLightMgrHolder;  // 0x34
  u8 _38[0x98 - 0x38];
};
static_assert(sizeof(ScnMgr) == 0x98);

static DrawSetting sMenuDrawSettings[5] = {
    {3, 6, 0, 0, 1, {0, 0, 0}, 0},
    {3, 6, 0, 1, 1, {0, 0, 0}, 0},
    {3, 6, 1, 0, 1, {0, 0, 0}, 1},
    {3, 6, 2, 0, 1, {0, 0, 0}, 2},
    {3, 6, 3, 0, 1, {0, 0, 0}, 3},
};

static DrawSettingsTable sMenuDrawSettingsTable = {sMenuDrawSettings, 5};

class ScnMgrMenu : public ScnMgr {
public:
  ScnMgrMenu();
  ~ScnMgrMenu() override;
  void setAnmScn(const nw4r::g3d::ResFile* res, const char* name) override;
  void createLightMgrHolder() override;
  void setupCamera(GameScreen* screen) override;
  nw4r::g3d::ScnGroup* createScnGroup(u32 idx) override;

  void setScissor(bool enable, u16 w, u16 h);

  bool mEnableScissor;            // 0x98
  u16 mScissorW;                  // 0x9A
  u16 mScissorH;                  // 0x9C
  nw4r::g3d::ScnRoot* mBgScnRoot; // 0xA0
};
static_assert(sizeof(ScnMgrMenu) == 0xA4);

class ScnMgrMii : public ScnMgr {
public:
  explicit ScnMgrMii(bool useLights);
  ~ScnMgrMii() override;
  void createLightMgrHolder() override;

  bool mUseLights; // 0x98
};
static_assert(sizeof(ScnMgrMii) == 0x9C);

ScnMgrMenu::ScnMgrMenu()
    : ScnMgr(&sMenuDrawSettingsTable, 5, 4),
      mEnableScissor(false),
      mScissorW(0),
      mScissorH(0) {}

ScnMgrMenu::~ScnMgrMenu() {}

void ScnMgrMenu::setupCamera(GameScreen* screen) {
  ScnMgr::setupCamera(screen);
  if (mEnableScissor) {
    System::RenderModeStub* rm = System::RKSystem::spInstance->mVideo->pRenderMode;
    u16 fbH = rm->efbHeight;
    u16 fbW = rm->fbWidth;
    nw4r::g3d::Camera cam = mCurScnRoot->GetCurrentCamera();
    u32 x = ((u32)fbW >> 1) - ((u32)mScissorW >> 1);
    u32 y = ((u32)fbH >> 1) - ((u32)mScissorH >> 1);
    cam.SetScissor(x, y, mScissorW, mScissorH);
  }
}

void ScnMgrMenu::setScissor(bool enable, u16 w, u16 h) {
  mEnableScissor = enable;
  mScissorW = w;
  mScissorH = h;
}

void ScnMgrMenu::createLightMgrHolder() {
  mLightMgrHolder = new (mHeap, 4) LightMgrHolderMenu(this);
  mLightMgrHolder->loadBLIGHT();
}

nw4r::g3d::ScnGroup* ScnMgrMenu::createScnGroup(u32 idx) {
  if (idx == 0) {
    u32 size;
    mBgScnRoot = nw4r::g3d::ScnRoot::Construct(mAllocator, &size, 0x40, 0x40, 0x80, 0x80);
    return mBgScnRoot;
  }
  return ScnMgr::createScnGroup(idx);
}

void ScnMgrMenu::setAnmScn(const nw4r::g3d::ResFile* res, const char* name) {
  setAnmScnToRoot(mBgScnRoot, res, name);
}

ScnMgrMii::ScnMgrMii(bool useLights) : ScnMgr(nullptr, 1, 0), mUseLights(useLights) {}

ScnMgrMii::~ScnMgrMii() {}

void ScnMgrMii::createLightMgrHolder() {
  if (mUseLights) {
    mLightMgrHolder = new (mHeap, 4) LightMgrHolderMii(this);
    mLightMgrHolder->loadBLIGHT();
  }
}
