// Names and layout informed by Pulsar (MIT License): 3D/Scn/ScnMgr.hpp, 3D/Scn/GameScnProc.hpp,
// 3D/Scn/Renderer.hpp.

#include <egg/core/eggDisposer.hpp>
#include <egg/core/eggHeap.hpp>
#include <egg/gfx/eggCamera.hpp>
#include <egg/math/eggVector.hpp>
#include <kart/KartObjectManager.hpp>
#include <nw4r/g3d/g3d_resanm.hpp>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_resmdl.hpp>
#include <nw4r/g3d/g3d_scnobj.hpp>
#include <nw4r/math/mathTypes.hpp>
#include <rk_types.h>
#include <rvl/gx/gx.h>
#include <rvl/gx/gxAttr.h>
#include <rvl/gx/gxBump.h>
#include <rvl/gx/gxLight.h>
#include <rvl/gx/gxPixel.h>
#include <rvl/gx/gxTev.h>
#include <rvl/gx/gxTexture.h>
#include <rvl/gx/gxTransform.h>
#include <rvl/mtx/mtx.h>
#include <system/CourseMap.hpp>
#include <system/RaceConfig.hpp>
#include <system/ResourceManager.hpp>

struct MEMAllocator;

enum _GXTevKColorID { GX_KCOLOR0 = 0 };
enum _GXTexCoordID { GX_TEXCOORD0 = 0 };
enum _GXTexGenType { GX_TG_MTX3x4 = 0 };
enum _GXTexGenSrc { GX_TG_POS = 0 };
enum _GXTexMapID { GX_TEXMAP0 = 0 };
enum _GXChannelID { GX_COLOR0 = 0 };

struct FogMgrStub;

namespace EGG {
class IScnProc {
protected:
  void* mpDataSet; // 0x00
  u16 mNumScnProc; // 0x04

public:
  inline IScnProc() : mpDataSet(nullptr), mNumScnProc(0) {}
  virtual void scnProcDraw(u16 idx) = 0; // vt+0x08
  virtual ~IScnProc();                   // vt+0x0C

  void createScnProc(u16 procNum, MEMAllocator* pAllocator);
  void pushToScnGroup(nw4r::g3d::ScnGroup* pScnGroup);
};
} // namespace EGG

struct ColorInit {
  union {
    u32 rgba;
    GXColor c;
  };
  inline ColorInit(u32 v) : rgba(v) {}
};

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
  WGPIPE.f = x;
  WGPIPE.f = y;
  WGPIPE.f = z;
}

struct DrawSetting {
  u8 groupOpa;  // 0x00
  u8 groupXlu;  // 0x01
  u8 prioOpa;   // 0x02
  u8 prioXlu;   // 0x03
  u8 flag4;     // 0x04
  u8 _05[3];    // 0x05
  u32 sceneIdx; // 0x08
};

struct DrawSettingsTable {
  const DrawSetting* entries; // 0x00
  u8 count;                   // 0x04
  u8 pad[3];                  // 0x05
};

extern "C" {

extern s32 lbl_1_data_2020;
extern s32 sTVMode__Q23EGG6Screen;

void Panic(const char* file, int line, const char* format, ...);
void OSReport(const char* format, ...);
void DCFlushRange(void* addr, u32 nBytes);

void GXBegin(u8 type, u8 vtxfmt, u16 nverts);
void GXSetColorUpdate(u8 enable);
void GXSetCullMode(u32 mode);
void GXSetCurrentMtx(u32 id);
u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 maxLod);
void GXSetTexCopySrc(u16 left, u16 top, u16 wd, u16 ht);
void GXSetTexCopyDst(u16 wd, u16 ht, u32 fmt, u8 mipmap);
void GXCopyTex(void* dest, u8 clear);
void GXPixModeSync();
void GXInvalidateTexAll();

const char* GetPath(const char* format, ...);
void fn_1_9F960();
void ScreenEffects_drawCourseFilterEffects(void* screenEffects, s32 screenIdx);
void ScreenEffects_copyEFBToLensFlareTextures(void* screenEffects);
void GameScreen_setAndLoadProjection(void* screen, u32 a, u32 b);
void EffectMgr_draw(void* effectsMgr);
void EffectMgr_drawSelfItem(void* effectsMgr);
void fn_1_200CEC(void* unk, EGG::LookAtCamera* cam);
void ClipInfoMgr_update(void* clipInfoMgr);

void GXUtility_getTexObj(GXTexObj* out, const void* bti);
void ScnRenderer_createPath(void* scnRenderer, u32 mask, void* arg);
void ScnRenderer_configureProc(void* scnRenderer, EGG::IScnProc* proc, u32 group, u32 prio, u32 arg);

void ResTev_GXSetTevSwapMode(void* resTev, u32 stage, u32 rasSel, u32 texSel);
void ResTev_GXSetTevAlphaIn(void* resTev, u32 stage, u32 a, u32 b, u32 c, u32 d);
void ResTev_GXSetTevAlphaOp(void* resTev, u32 stage, u32 op, u32 bias, u32 scale, u32 clamp, u32 outReg);
void ResTev_GXSetTevKColorSel(void* resTev, u32 stage, u32 sel);
void ResTev_GXSetTevKAlphaSel(void* resTev, u32 stage, u32 sel);
void ResTev_GXSetTevColorOp(void* resTev, u32 stage, u32 op, u32 bias, u32 scale, u32 clamp, u32 outReg);
void ResTev_SetNumTevStages(void* resTev, u8 numStages);

void* __nwa__FUli(u32 size, s32 align);
}

void* operator new(size_t size, EGG::Heap* heap, int align);
void* operator new[](size_t size, int align);

namespace nw4r {
namespace g3d {

struct ResTevData {
  u8 _00[0x1f];
  u8 m_1f; // 0x1f
};

class ResTev {
public:
  ResTev() : mPtr(nullptr) {}
  explicit ResTev(void* data) : mPtr(static_cast<ResTevData*>(data)) {}

  // Written the same way in every file that needs it, so that the linker merges the texts.
  static void fail(const char* function) {
    Panic("g3d_restev_ac.h", 0x25, "%s::%s: Object not valid.", "ResTev", function);
  }

  ResTevData& ref() {
    if (mPtr == nullptr) {
      fail(FunctionName<ThisFile, ResTevData>::ref());
    }
    return *mPtr;
  }
  ResTevData* ptr() { return mPtr; }

  void GXSetTevSwapModeTable(_GXTevSwapSel table, _GXTevColorChan r, _GXTevColorChan g,
                             _GXTevColorChan b, _GXTevColorChan a);
  void GXSetTevOrder(_GXTevStageID stage, _GXTexCoordID coord, _GXTexMapID map,
                     _GXChannelID color);
  void GXSetTevColorIn(_GXTevStageID stage, _GXTevColorArg a, _GXTevColorArg b, _GXTevColorArg c,
                       _GXTevColorArg d);
  void DCStore(bool sync);

private:
  ResTevData* mPtr;
};

} // namespace g3d
} // namespace nw4r

// After ResTev, because the texts of the checks are emitted in reverse order of definition
#include <nw4r/g3d/g3d_checks.hpp>

namespace nw4r {
namespace g3d {

struct ResGenModeData {
  u8 numTexGens; // 0x00
  u8 numChans;   // 0x01
  u8 numTevs;    // 0x02
  u8 numInds;    // 0x03
};

class ResGenMode {
public:
  explicit ResGenMode(void* data) : mPtr(static_cast<ResGenModeData*>(data)) {
    if ((u32)data & 0x3) {
      Panic("g3d_resmat_ac.h", 0xaf, "NW4R:Failed assertion !((u32)p & 0x3)");
    }
  }
  bool IsValid() const { return mPtr != nullptr; }
  u8 GXGetNumTexGens() const {
    if (!IsValid()) {
      failGetNumTexGens();
    }
    return IsValid() ? mPtr->numTexGens : 0;
  }
  u8 GXGetNumTevStages() const {
    if (!IsValid()) {
      failGetNumTevStages();
    }
    return IsValid() ? mPtr->numTevs : 0;
  }
  void GXSetNumTexGens(u8 n);
  void GXSetNumTevStages(u8 n);

private:
  ResGenModeData* mPtr;
};

struct ResMatTevColorData;

class ResMatTevColor {
public:
  explicit ResMatTevColor(void* data) : mPtr(data) {
    if ((u32)data & 0x1f) {
      failResMatTevColorPointer();
    }
  }
  void GXSetTevKColor(_GXTevKColorID id, GXColor color);
  void DCStore(bool sync);

private:
  void* mPtr;
};

class ResMatTexCoordGen {
public:
  explicit ResMatTexCoordGen(void* data) : mPtr(data) {
    if ((u32)data & 0x1f) {
      failResMatTexCoordGenPointer();
    }
  }
  void GXSetTexCoordGen2(_GXTexCoordID dstCoord, _GXTexGenType func, _GXTexGenSrc srcParam,
                         u8 normalize, u32 postMtx);
  void DCStore(bool sync);

private:
  void* mPtr;
};

class ResTexObj {
public:
  explicit ResTexObj(void* data) : mPtr(data) {
    if ((u32)data & 0x3) {
      failResTexObjPointer();
    }
  }
  GXTexObj* GetTexObj(_GXTexMapID id);
  void Validate(_GXTexMapID id);

private:
  void* mPtr;
};

struct ResTexSrtData {
  u32 flag; // 0x00
};

class ResTexSrt {
public:
  explicit ResTexSrt(void* data) : mPtr(static_cast<ResTexSrtData*>(data)) {
    if ((u32)data & 0x3) {
      failResTexSrtPointer();
    }
  }
  ResTexSrtData* ptr() { return mPtr; }
  bool SetEffectMtx(u32 id, const math::MTX34* mtx);
  bool SetMapMode(u32 id, u32 mode, int camRef, int lightRef);

private:
  ResTexSrtData* mPtr;
};

struct ResMatDLData {
  u8 _00[0x20];
  u8 mTevColor[0xc0]; // 0x20
  u8 mTexCoordGen[0x60]; // 0xe0
};

struct ResMatData {
  u32 size;               // 0x00
  s32 toResMdlData;       // 0x04
  s32 name;               // 0x08
  u32 id;                 // 0x0c
  u32 flag;               // 0x10
  ResGenModeData genMode; // 0x14
  u8 _18[0x2c - 0x18];
  u32 numResTexPlttInfo;  // 0x2c
  u8 _30[0x3c - 0x30];
  s32 toResMatDLData;     // 0x3c
  u8 mTexObjData[0x168];  // 0x40
  ResTexSrtData mTexSrt;  // 0x1a8
};

class ResMat {
public:
  explicit ResMat(void* data = nullptr) : mPtr(static_cast<ResMatData*>(data)) {}

  bool IsValid() const { return mPtr != nullptr; }
  static const char* className() { return "ResMat"; }

  ResMatData& ref() {
    if (!IsValid()) {
      Panic("g3d_resmat_ac.h", 0x26d, "%s::%s: Object not valid.", className(), FunctionName<ThisFile, ResMatData>::ref());
    }
    return *mPtr;
  }
  static void failConst(const char* function) {
    Panic("g3d_resmat_ac.h", 0x26d, "%s::%s: Object not valid.", className(), function);
  }
  const ResMatData& ref() const {
    if (!IsValid()) {
      failConst(FunctionName<ThisFile, const ResMatData>::ref());
    }
    return *mPtr;
  }

  template <typename T>
  T* ofs_to_ptr(s32 offset) {
    return offset != 0 ? reinterpret_cast<T*>(reinterpret_cast<u8*>(mPtr) + offset) : nullptr;
  }
  template <typename T>
  const T* ofs_to_ptr(s32 offset) const {
    return offset != 0 ? reinterpret_cast<const T*>(reinterpret_cast<const u8*>(mPtr) + offset)
                       : nullptr;
  }

  ResGenMode GetResGenMode() { return ResGenMode(&ref().genMode); }
  ResMatTevColor GetResMatTevColor() {
    return ResMatTevColor(ofs_to_ptr<ResMatDLData>(ref().toResMatDLData)->mTevColor);
  }
  ResMatTexCoordGen GetResMatTexCoordGen() {
    return ResMatTexCoordGen(ofs_to_ptr<ResMatDLData>(ref().toResMatDLData)->mTexCoordGen);
  }
  ResTexObj GetResTexObj() { return ResTexObj(&ref().mTexObjData); }
  ResTexSrt GetResTexSrt() { return ResTexSrt(&ref().mTexSrt); }
  ResTev GetResTev();

  u32 GetNumResTexPlttInfo() const { return ref().numResTexPlttInfo; }
  const char* GetName() const {
    const ResMatData& d = ref();
    return d.name != 0 ? reinterpret_cast<const char*>(&d) + d.name : nullptr;
  }

private:
  ResMatData* mPtr;
};

class Camera {
public:
  struct PostureInfo {
    u32 tp;                  // 0x00
    math::VEC3 cameraUp;     // 0x04
    math::VEC3 cameraTarget; // 0x10
    math::VEC3 cameraRotate; // 0x1c
    f32 cameraTwist;         // 0x28
  };

  void SetPosture(const PostureInfo& info);
  void SetPosition(f32 x, f32 y, f32 z);
  void SetPosition(const math::VEC3& pos);
  void SetOrtho(f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
  void SetViewport(f32 x, f32 y, f32 w, f32 h);
  void GXSetViewport_() const;
  void GXSetProjection_() const;
  void GXSetScissor_() const;
  void GXSetScissorBoxOffset_() const;

  void* mData;
};

enum ResMdlDrawMode {
  RESMDL_DRAWMODE_DEFAULT = 0,
  RESMDL_DRAWMODE_2 = 2,
  RESMDL_DRAWMODE_4 = 4,
};

class ScnRoot : public ScnGroup {
public:
  Camera GetCamera(int idx);
  void SetCurrentCamera(int idx);
  void CalcView();
  void GatherDrawScnObj();
  void ZSort();
  void SetForceDrawMode(bool enable, ResMdlDrawMode mode);
  void DrawOpa();
  void DrawXlu();
};

namespace G3DState {
enum ScnDependentTexMtxFuncType {
  SCNDEPENDENT_TEXMTX_FUNCTYPE_TEXMTX_NOTEXIST = 0,
  SCNDEPENDENT_TEXMTX_FUNCTYPE_SRC_TEXCOORD = 1,
  SCNDEPENDENT_TEXMTX_FUNCTYPE_SRC_NRM = 2,
};
typedef void (*ScnDependentTexMtxFuncPtr)(math::MTX34* mtx, s8 camId, s8 lightId);
void SetScnDependentTexMtxFunc(u32 id, ScnDependentTexMtxFuncPtr func,
                               ScnDependentTexMtxFuncType type);
const math::MTX34* GetInvCameraMtxPtr();
const math::MTX34* GetCameraMtxPtr(int id);
void Invalidate(u32 flag);
} // namespace G3DState

} // namespace g3d
} // namespace nw4r

// Need ResMdl methods with exact signatures
namespace nw4r {
namespace g3d {
struct ResMdlWrap {
  void* mPtr;
  ResMdlWrap(void* p) : mPtr(p) {}
};
} // namespace g3d
} // namespace nw4r

extern "C" {
u32 GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(const nw4r::g3d::ResMdlWrap* self);
void* GetResMat__Q34nw4r3g3d6ResMdlCFUl(const nw4r::g3d::ResMdlWrap* self, u32 idx);
}

struct ScnMdlSimpleStub {
  u8 _00[0xe8];
  void* mResMdl; // 0xe8
};

struct ModelScnObjHolder {
  nw4r::g3d::ScnObj* mObj; // 0x00
  s32 mType;               // 0x04
};

class ModelDirector {
public:
  u8 _00[0x10];
  ModelScnObjHolder* mMainHolder; // 0x10
  ModelScnObjHolder* mHolders[4]; // 0x14
  s32 m_24;                       // 0x24
};

namespace EGG {

struct RenderModeStub {
  u8 _00[0x04];
  u16 fbWidth;  // 0x04
  u16 efbHeight; // 0x06
};

struct VideoStub {
  RenderModeStub* pRenderMode; // 0x00
};

class BaseSystem {
public:
  virtual VideoStub* getVideo() = 0;
  static BaseSystem* sSystem;
};

struct PostEffectBinaryBase {
  virtual void loadBinary(const void* data);
};

struct DrawPath0Stub {
  u8 _00[0x15];
  u8 m_15;  // 0x15
  u8 _16[2];
  u32 m_18; // 0x18
  u32 m_1c; // 0x1c
};

struct DrawPath12Stub {
  u8 _00[0x16];
  u8 m_16;        // 0x16
  u8 _17[0x20 - 0x17];
  GXColor mColor; // 0x20
  u32 m_24;       // 0x24
  u8 _28[6];
  u8 m_2e;        // 0x2e
};

struct DrawPathBloomStub {
  u8 _00[0x14];
  PostEffectBinaryBase mBinary; // 0x14 (vtable ptr at +0x14)
  u16 mFlags;                   // 0x18
  u8 m_1a;                      // 0x1a
};

struct DrawPathDofStub {
  u8 _00[0x14];
  PostEffectBinaryBase mBinary; // 0x14 (vtable ptr at +0x14)
  u16 mFlags;                   // 0x18
  u8 m_1a;                      // 0x1a
  u8 m_1b;                      // 0x1b
  u32 m_1c;                     // 0x1c
  f32 m_20;                     // 0x20
  f32 m_24;                     // 0x24
  u32 m_28;                     // 0x28
  f32 m_2c;                     // 0x2c
  u8 _30[8];
  GXTexObj mTexObj;             // 0x38
};

struct ScnRenderer {
  void setPriorityDrawXlu(nw4r::g3d::ScnObj* obj, u32 group, u32 prio);
  inline void setFlag(u16 bit, bool on) {
    if (on) {
      mFlags |= bit;
    } else {
      mFlags &= ~bit;
    }
  }

  u8 _00[0x08];
  FogMgrStub* mFogMgr;        // 0x08
  u8 _0c[0xc4 - 0x0c];
  void** mDrawPaths;          // 0xc4
  u8 _c8[4];
  u16 mFlags;                 // 0xcc
};

} // namespace EGG

class BFGHolder {
public:
  void setEntry(u8 entry);
  u8 _00[0x20];
  u8 mTargetEntry; // 0x20
};

class FogManager {
public:
  FogManager(FogMgrStub* fogMgr);
  void update(s32 idx);
  void apply(s32 idx);

  u8 _00[0x08];
  BFGHolder** mHolders; // 0x08
  u8 _0c[0x18 - 0x0c];
};
static_assert(sizeof(FogManager) == 0x18);

class CameraPostEffectEntry {
public:
  void draw();
  u8 _00[0x05];
  u8 mTarget; // 0x05
};

class ScnMgr;

class CameraPostEffectMgr {
public:
  CameraPostEffectMgr(ScnMgr* mgr);
  void calcEntry(s32 idx);

  u8 _00[0x08];
  void* mFiles[4];                 // 0x08
  CameraPostEffectEntry** mEntries; // 0x18
  u32 _1c;                         // 0x1c
  f32 mBlend;                      // 0x20
  u32 _24;                         // 0x24
};
static_assert(sizeof(CameraPostEffectMgr) == 0x28);

class LightMgrHolderRace {
public:
  LightMgrHolderRace(ScnMgr* mgr);
  u8 _00[0x18];
  virtual void vf08();
  virtual void vf0c();
  u8 _1c[0x28 - 0x1c];
};
static_assert(sizeof(LightMgrHolderRace) == 0x28);

class GameScreen {
public:
  u8 _00[0x68];
  s32 mIdx;                   // 0x68
  EGG::LookAtCamera* mCamera; // 0x6c
};

struct RendererHolderStub {
  u8 _00[0x10];
  GameScreen* mScreen; // 0x10
};

extern "C" {
extern RendererHolderStub* lbl_1_bss_4168[2];
extern void* lbl_1_bss_5118;
}

class RaceCamera {
public:
  u8 _00[0x9c];
  s8 mPlayerId; // 0x9c
};

class CameraManager {
public:
  static CameraManager* spInstance;
  u8 _00[0x18];
  RaceCamera** mSortedCameras; // 0x18
  u8 _1c[0x14];
  void* mScreenEffects;        // 0x30
};

class RKAwardDemoCamera {
public:
  static RKAwardDemoCamera* spInstance;
  u8 _00[0x28];
  s32 m_28; // 0x28
};

class ClipInfoManager {
public:
  static ClipInfoManager* spInstance;
};

class ShadowModelManager {
public:
  static ShadowModelManager* spInstance;
  void draw();
  void draw2();
};

namespace GeoObj {
class ObjDrivableManager {
public:
  static ObjDrivableManager* spInstance;
  void debugDraw();
};
} // namespace GeoObj

class MapObjManager {
public:
  static MapObjManager* spInstance;
  void drawDebug();
};

namespace Effects {
class Mgr {
public:
  static Mgr* sInstance;
};
} // namespace Effects

namespace Item {
class ItemManager {
public:
  static ItemManager* spInstance;
  void calcFibColors(s32 screenIdx);
};
} // namespace Item

namespace System {
class RKSystem {
public:
  static RKSystem* getStaticInstance();
  u8 _00[0x68];
  bool m_68; // 0x68
  bool m_69; // 0x69
};
} // namespace System

class ScnMgr : public EGG::Disposer {
public:
  ScnMgr(const DrawSettingsTable* table, u32 a, u32 b);
  virtual ~ScnMgr();
  virtual void calc();
  virtual void init(EGG::Heap* heap);
  virtual void vf14();
  virtual void draw();
  virtual void vf1c();
  virtual void insertModel(ModelDirector* model, u32 idx);
  virtual void setModelPriority(ModelDirector* model, u32 idx);
  virtual void vf28();
  virtual void vf2c(ModelDirector* model);
  virtual void setAnmScn(const nw4r::g3d::ResFile* res, const char* name);
  virtual void createPostEffect();
  virtual void createLightMgr();
  virtual void setupCamera(GameScreen* screen);
  virtual void createScnGroup(u32 idx);
  virtual void setPriorityXlu(u32 idx, ModelDirector* model, const DrawSetting* setting);

  void initImpl(EGG::Heap* heap, u32 maxChildren, u32 maxScnObj);
  void drawImpl(GameScreen* screen);
  nw4r::g3d::ScnGroup* getTargetGroup(u32 sceneIdx, u32 drawSettingIdx);

  EGG::Heap* mHeap;                    // 0x10
  u8 _14[0x24 - 0x14];
  nw4r::g3d::ScnRoot* mScnRoot;        // 0x24
  u8 _28[0x30 - 0x28];
  EGG::ScnRenderer* mRenderer;         // 0x30
  LightMgrHolderRace* mLightMgrHolder; // 0x34
  FogManager* mFogMgr;                 // 0x38
  u8 _3c[0x98 - 0x3c];
};
static_assert(sizeof(ScnMgr) == 0x98);

// Draw settings table in .data
extern "C" {
DrawSetting lbl_1_data_4300[24] = {
    {0x01, 0x06, 0x17, 0x17, 1, {0, 0, 0}, 1},
    {0x00, 0x06, 0x01, 0x01, 1, {0, 0, 0}, 1},
    {0x00, 0x06, 0x02, 0x01, 1, {0, 0, 0}, 1},
    {0x01, 0x06, 0x01, 0x01, 1, {0, 0, 0}, 1},
    {0x01, 0x06, 0x04, 0x00, 1, {0, 0, 0}, 1},
    {0x01, 0x06, 0x07, 0x00, 1, {0, 0, 0}, 1},
    {0x01, 0x06, 0x0a, 0x00, 1, {0, 0, 0}, 1},
    {0x01, 0x06, 0x0d, 0x01, 1, {0, 0, 0}, 1},
    {0x01, 0x06, 0x10, 0x01, 1, {0, 0, 0}, 1},
    {0x02, 0x06, 0x01, 0x01, 1, {0, 0, 0}, 1},
    {0x03, 0x06, 0x01, 0x01, 1, {0, 0, 0}, 0},
    {0x03, 0x06, 0x04, 0x01, 1, {0, 0, 0}, 1},
    {0x03, 0x06, 0x07, 0x01, 1, {0, 0, 0}, 1},
    {0x03, 0x06, 0x0b, 0x02, 1, {0, 0, 0}, 1},
    {0x03, 0x06, 0x0b, 0x03, 1, {0, 0, 0}, 1},
    {0x03, 0x06, 0x0b, 0x04, 1, {0, 0, 0}, 1},
    {0x03, 0x06, 0x0b, 0x05, 1, {0, 0, 0}, 1},
    {0x03, 0x06, 0x0b, 0x06, 1, {0, 0, 0}, 1},
    {0x03, 0x06, 0x01, 0x01, 1, {0, 0, 0}, 2},
    {0x03, 0x06, 0x0d, 0x01, 1, {0, 0, 0}, 1},
    {0x05, 0x06, 0x01, 0x01, 1, {0, 0, 0}, 1},
    {0x07, 0x06, 0x05, 0x01, 1, {0, 0, 0}, 1},
    {0x03, 0x06, 0x00, 0x01, 1, {0, 0, 0}, 0},
    {0x07, 0x06, 0x0b, 0x01, 1, {0, 0, 0}, 0},
};

DrawSettingsTable lbl_1_data_4420 = {
    lbl_1_data_4300,
    24,
    {0, 0, 0},
};
}

class ScnMgrRace : public ScnMgr {
public:
  ScnMgrRace();
  virtual ~ScnMgrRace();
  virtual void calc();
  virtual void init(EGG::Heap* heap);
  virtual void vf14();
  virtual void draw();
  virtual void createPostEffect();
  virtual void createLightMgr();
  virtual void setupCamera(GameScreen* screen);
  virtual void setPriorityXlu(u32 idx, ModelDirector* model, const DrawSetting* setting);

  void addScnProc(u32 sceneIdx, EGG::IScnProc* proc, u32 drawSettingIdx);
  void setScnProcPriority(EGG::IScnProc* proc, u32 drawSettingIdx);

  u8 _98[0xc8 - 0x98];
  CameraPostEffectMgr* mPostEffectMgr; // 0xc8
};
static_assert(sizeof(ScnMgrRace) == 0xcc);

// 7 EGG::IScnProc subclasses
struct RaceScnProc0 : public EGG::IScnProc {
  virtual void scnProcDraw(u16 idx);
  virtual ~RaceScnProc0() {}
};

struct RaceScnProc1 : public EGG::IScnProc {
  virtual void scnProcDraw(u16 idx);
  virtual ~RaceScnProc1() {}
};

struct RaceScnProc2 : public EGG::IScnProc {
  virtual void scnProcDraw(u16 idx);
  virtual ~RaceScnProc2() {}
};

struct RaceScnProc3 : public EGG::IScnProc {
  virtual void scnProcDraw(u16 idx);
  virtual ~RaceScnProc3() {}
};

struct RaceScnProc4 : public EGG::IScnProc {
  virtual void scnProcDraw(u16 idx);
  virtual ~RaceScnProc4() {}
};

struct RaceScnProc5 : public EGG::IScnProc {
  virtual void scnProcDraw(u16 idx);
  virtual ~RaceScnProc5() {}
};

struct RaceScnProc6 : public EGG::IScnProc {
  virtual void scnProcDraw(u16 idx);
  virtual ~RaceScnProc6() {}
};

class ScnMgrRaceShadow : public ScnMgrRace {
public:
  ScnMgrRaceShadow();
  virtual ~ScnMgrRaceShadow();
  virtual void calc();
  virtual void draw();
  virtual void vf28();
  virtual void vf2c(ModelDirector* model);

  void initDepthTex();
  void initShadowTex();
  void initDepthTable(u16* buf);
  void fillDepthTable(u16* buf, s32 w, s32 h, s32 bw, s32 bh, bool transpose);
  void makeDepthMtx(nw4r::math::MTX34* mtx, f32 nearZ, f32 farZ, bool isOrtho);

  nw4r::math::MTX34 mShadowMtx; // 0xcc
  GXTexObj mDepthTexObj;        // 0xfc
  GXTexObj mShadowTexObj;       // 0x11c
  void* mShadowBuf;             // 0x13c
  u16 mShadowW;                 // 0x140
  u16 mShadowH;                 // 0x142
  f32 mNear;                    // 0x144
  f32 mFar;                     // 0x148
  f32 mHalfW;                   // 0x14c
  f32 mHalfH;                   // 0x150
};
static_assert(sizeof(ScnMgrRaceShadow) == 0x154);

extern "C" {
void fn_1_A19A8();
void fn_1_A1B78();
void fn_1_A238C(nw4r::g3d::ResMat mat, const GXTexObj* tex0, const GXTexObj* tex1,
                const nw4r::math::MTX34* effMtx, bool flag, const GXColor* kcol);
void fn_1_A2ED8(ScnMdlSimpleStub* scnMdl, const GXTexObj* tex0, const GXTexObj* tex1,
                const nw4r::math::MTX34* effMtx, bool flag, const GXColor* kcol);
void fn_1_A3198(const GXColor* color);
void fn_1_A32BC(nw4r::math::MTX34* mtx, s8 camId, s8 lightId);
const DrawSetting* fn_1_A36A4(u32 idx);
}

static inline int isCourse(s32 id) {
  return System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == id;
}

enum PostTexMtx { POST_TEXMTX_BASE = 0x40 };

static inline PostTexMtx getPostTexMtx(u32 idx) {
  return static_cast<PostTexMtx>(0x40 + idx * 3);
}

static inline ScnMdlSimpleStub* getScnMdlSimple(ModelScnObjHolder* h) {
  bool valid = (h->mType == 0 || h->mType == 1);
  return valid ? reinterpret_cast<ScnMdlSimpleStub*>(h->mObj) : nullptr;
}

ScnMgrRace::ScnMgrRace() : ScnMgr(&lbl_1_data_4420, 0x18, 3) {
  0.0f;
  1.0f;
  mPostEffectMgr = nullptr;
}

ScnMgrRace::~ScnMgrRace() {}

void ScnMgrRace::addScnProc(u32 sceneIdx, EGG::IScnProc* proc, u32 drawSettingIdx) {
  proc->createScnProc(1, nullptr);
  proc->pushToScnGroup(getTargetGroup(sceneIdx, drawSettingIdx));
  setScnProcPriority(proc, drawSettingIdx);
}

void ScnMgrRace::setScnProcPriority(EGG::IScnProc* proc, u32 drawSettingIdx) {
  const DrawSetting* s = &lbl_1_data_4300[drawSettingIdx];
  ScnRenderer_configureProc(mRenderer, proc, s->groupOpa, s->prioOpa, 0);
}

void ScnMgrRace::setPriorityXlu(u32 idx, ModelDirector* model, const DrawSetting* setting) {
  if (model->mMainHolder->mType == 4 && model->m_24 == 1) {
    ModelScnObjHolder* h = model->mHolders[idx];
    nw4r::g3d::ScnObj* obj = (h->mType == 4) ? h->mObj : nullptr;
    mRenderer->setPriorityDrawXlu(obj, 7, 2);
  } else {
    mRenderer->setPriorityDrawXlu(model->mHolders[idx]->mObj, setting->groupXlu, setting->prioXlu);
  }
}

void ScnMgrRace::createPostEffect() {
  u32 mask;
  System::RaceConfig* rc;

  if (lbl_1_data_2020 >= 2) {
    mask = 6;
    if (!isCourse(0x24) && !isCourse(0x20) && !isCourse(5) && !isCourse(7) &&
        !isCourse(0xf) && !isCourse(0xa) && !isCourse(0xd) && !isCourse(0x21) &&
        !isCourse(0x22)) {
      mask |= 0x10;
    }
  } else {
    mask = 0x26;
    bool enableBloom = true;
    if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
        System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO) {
      if (System::RaceConfig::spInstance->mRaceScenario.mHudCount2 >= 2 && isCourse(5)) {
        enableBloom = false;
      }
    } else if (isCourse(0x20)) {
      enableBloom = false;
    }
    if (enableBloom) {
      mask |= 0x10;
    }
  }

  s32 gameMode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
  if (gameMode == 2 || gameMode == 5) {
    mask |= 1;
  }

  ScnRenderer_createPath(mRenderer, mask, nullptr);

  if (mRenderer->mDrawPaths[1] != nullptr) {
    EGG::DrawPath12Stub* dp1 = static_cast<EGG::DrawPath12Stub*>(mRenderer->mDrawPaths[1]);
    ColorInit zero1(0);
    dp1->mColor = zero1.c;
    static_cast<EGG::DrawPath12Stub*>(mRenderer->mDrawPaths[1])->m_24 = 3;
    static_cast<EGG::DrawPath12Stub*>(mRenderer->mDrawPaths[1])->m_2e = 0x40;
    static_cast<EGG::DrawPath12Stub*>(mRenderer->mDrawPaths[1])->m_16 = 0xff;

    ColorInit zero2(0);
    static_cast<EGG::DrawPath12Stub*>(mRenderer->mDrawPaths[2])->mColor = zero2.c;
    static_cast<EGG::DrawPath12Stub*>(mRenderer->mDrawPaths[2])->m_24 = 3;
    static_cast<EGG::DrawPath12Stub*>(mRenderer->mDrawPaths[2])->m_2e = 0x40;
    static_cast<EGG::DrawPath12Stub*>(mRenderer->mDrawPaths[2])->m_16 = 0xff;
    mRenderer->mFlags |= 2;
  }

  if (mRenderer->mDrawPaths[5] != nullptr) {
    void* dofFile = nullptr;
    if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
        System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO) {
      dofFile = System::ResourceManager::spInstance.nonvol->getFile(
          1, "posteffect/posteffect.bdof_demo", nullptr);
    }
    if (dofFile == nullptr) {
      const char* bdof = "posteffect/posteffect.bdof";
      dofFile = System::ResourceManager::spInstance.nonvol->getFile(1, bdof, nullptr);
    }
    if (dofFile != nullptr) {
      static_cast<EGG::DrawPathDofStub*>(mRenderer->mDrawPaths[5])->mBinary.loadBinary(dofFile);
    } else {
      static_cast<EGG::DrawPathDofStub*>(mRenderer->mDrawPaths[5])->m_1c = 2;
      static_cast<EGG::DrawPathDofStub*>(mRenderer->mDrawPaths[5])->m_20 = 20000.0f;
      static_cast<EGG::DrawPathDofStub*>(mRenderer->mDrawPaths[5])->m_24 = 1.0f;
      static_cast<EGG::DrawPathDofStub*>(mRenderer->mDrawPaths[5])->m_2c = 1.0f;
      static_cast<EGG::DrawPathDofStub*>(mRenderer->mDrawPaths[5])->m_1a = 0;
      static_cast<EGG::DrawPathDofStub*>(mRenderer->mDrawPaths[5])->m_1b = 100;
    }

    const char* bti = "posteffect/posteffect.bti";
    void* btiFile = System::ResourceManager::spInstance.nonvol->getFile(1, bti, nullptr);
    if (btiFile != nullptr) {
      GXTexObj texObj;
      GXUtility_getTexObj(&texObj, btiFile);
      static_cast<EGG::DrawPathDofStub*>(mRenderer->mDrawPaths[5])->mTexObj = texObj;
      static_cast<EGG::DrawPathDofStub*>(mRenderer->mDrawPaths[5])->mFlags |= 2;
    }
  }

  if (mRenderer->mDrawPaths[4] != nullptr) {
    void* file;
    s32 off;
    const char* base = "posteffect/posteffect.bblm";
    s32 i = 0;
    for (off = 0; i < 4; i++, off += 4) {
      const char* path = base;
      if (i > 0) {
        path = GetPath("%s%d", base, i);
      }
      file = System::ResourceManager::spInstance.nonvol->getFile(1, path, nullptr);
      if (file != nullptr && i == 0) {
        static_cast<EGG::DrawPathBloomStub*>(mRenderer->mDrawPaths[4])->mBinary.loadBinary(file);
        mPostEffectMgr = new CameraPostEffectMgr(this);
      }
      if (mPostEffectMgr != nullptr) {
        *(void**)((u8*)mPostEffectMgr + off + 8) = file;
      }
    }
    static_cast<EGG::DrawPathBloomStub*>(mRenderer->mDrawPaths[4])->mFlags &= ~2;
    bool twoPlayer = false;
    u8 blurVal = 8;
    if (lbl_1_data_2020 == 2) {
      twoPlayer = true;
      blurVal = 4;
    }
    mRenderer->setFlag(8, twoPlayer);
    static_cast<EGG::DrawPathBloomStub*>(mRenderer->mDrawPaths[4])->m_1a = blurVal;
  }

  if (mRenderer->mDrawPaths[0] != nullptr) {
    static_cast<EGG::DrawPath0Stub*>(mRenderer->mDrawPaths[0])->m_15 = 0x80;
    static_cast<EGG::DrawPath0Stub*>(mRenderer->mDrawPaths[0])->m_18 = 1;
    static_cast<EGG::DrawPath0Stub*>(mRenderer->mDrawPaths[0])->m_1c = 1;
  }
}

void ScnMgrRace::createLightMgr() {
  mLightMgrHolder = new (mHeap, 4) LightMgrHolderRace(this);
  mLightMgrHolder->vf0c();
}

void ScnMgrRace::calc() {
  s32 playerId = CameraManager::spInstance->mSortedCameras[lbl_1_bss_4168[0]->mScreen->mIdx]->mPlayerId;
  bool isDemo = (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
                 System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO);
  Kart::KartObject* kart = Kart::KartObjectManager::spInstance->getObject(playerId);

  EGG::Vector3f pos = isDemo ? lbl_1_bss_4168[0]->mScreen->mCamera->mPosition : kart->getPos();

  s16 areaIdx = System::CourseMap::instance()->findArea(pos, -1, 2);
  s16 setting = 0;
  if (areaIdx >= 0) {
    setting = static_cast<s16>(
        System::CourseMap::instance()->getArea(static_cast<u16>(areaIdx))->getData()->parameters[0]);
  }
  if (isDemo) {
    mFogMgr->mHolders[static_cast<u16>(lbl_1_bss_4168[0]->mScreen->mIdx)]->setEntry(
        static_cast<u8>(setting));
  } else {
    mFogMgr->mHolders[static_cast<u16>(lbl_1_bss_4168[0]->mScreen->mIdx)]->mTargetEntry =
        static_cast<u8>(setting);
  }
  mFogMgr->update(lbl_1_bss_4168[0]->mScreen->mIdx);

  if (mPostEffectMgr != nullptr) {
    if (isDemo) {
      mPostEffectMgr->mBlend = 1.0f;
    }
    s16 bblmArea = System::CourseMap::instance()->findArea(pos, -1, 6);
    s16 bblmSetting = 0;
    if (bblmArea >= 0) {
      bblmSetting = static_cast<s16>(
          System::CourseMap::instance()->getArea(static_cast<u16>(bblmArea))->getData()->parameters[0]);
    }
    mPostEffectMgr->mEntries[lbl_1_bss_4168[0]->mScreen->mIdx]->mTarget =
        static_cast<u8>(bblmSetting);
    mPostEffectMgr->calcEntry(lbl_1_bss_4168[0]->mScreen->mIdx);
  }
}

void ScnMgrRace::vf14() {
  bool doUpdate = true;
  if (System::RKSystem::getStaticInstance()->m_69 &&
      System::RKSystem::getStaticInstance()->m_68) {
    doUpdate = false;
  }
  if (doUpdate) {
    ClipInfoMgr_update(ClipInfoManager::spInstance);
  }
}

void ScnMgrRace::draw() {
  GameScreen* scr = lbl_1_bss_4168[0]->mScreen;
  mFogMgr->apply(scr->mIdx);
  if (mPostEffectMgr != nullptr) {
    mPostEffectMgr->mEntries[scr->mIdx]->draw();
  }
  Item::ItemManager::spInstance->calcFibColors(scr->mIdx);
  drawImpl(nullptr);
}

#pragma push
#pragma legacy_struct_alignment off
extern "C" void fn_1_A19A8() {
  GXSetCurrentMtx(0);
  GXSetColorUpdate(0);
  GXSetZMode(0, 7, 0);
  GXClearVtxDesc();
  GXSetVtxDesc(GX_ATTR_VTX_POS, 1);
  GXSetVtxAttrFmt(0, GX_ATTR_VTX_POS, 1, 4, 0);
  GXSetNumTexGens(0);
  GXSetNumChans(1);
  GXSetNumTevStages(1);

  GXColor col = {0, 0, 0, 0};
  GXSetChanMatColor(4, col);
  GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
  GXSetBlendMode(1, 6, 7, 0xf);
  GXSetCullMode(2);
  GXSetTevOrder(0, 0xff, 0xff, 4);
  GXSetTevOp((GXTevStageID)0, 4);

  f32 x0 = 0.0f;
  f32 w = 640.0f;
  f32 h = 480.0f;
  if (sTVMode__Q23EGG6Screen == 1) {
    w *= 1.3333333f;
  }

  GXBegin(0x80, 0, 4);
  GXPosition3f32(x0, x0, 0.0f);
  GXPosition3f32(w, x0, 0.0f);
  GXPosition3f32(w, h, 0.0f);
  GXPosition3f32(x0, h, 0.0f);

  GXSetColorUpdate(1);
  GXSetZMode(1, 3, 1);
  GXSetBlendMode(1, 4, 5, 0xf);
}
#pragma pop

extern "C" void fn_1_A1B78() {
  GXSetCurrentMtx(0);
  GXSetZMode(0, 7, 0);
  GXClearVtxDesc();
  GXSetVtxDesc(GX_ATTR_VTX_POS, 1);
  GXSetVtxAttrFmt(0, GX_ATTR_VTX_POS, 1, 4, 0);
  GXSetNumTevStages(1);
  GXSetNumIndStages(0);
  GXSetNumTexGens(0);
  GXSetNumChans(1);

  static const GXColor kCol = {0, 0, 0, 0x80};
  GXSetChanMatColor(4, kCol);
  GXSetTevOrder(0, 0xff, 0xff, 4);
  GXSetTevOp((GXTevStageID)0, 4);
  GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
  GXSetCullMode(2);
  GXSetBlendMode(1, 6, 7, 0xf);

  f32 x0 = 0.0f;
  f32 w = 640.0f;
  f32 h = 480.0f;
  if (sTVMode__Q23EGG6Screen == 1) {
    w *= 1.3333333f;
  }

  GXBegin(0x80, 0, 4);
  GXPosition3f32(x0, x0, 0.0f);
  GXPosition3f32(w, x0, 0.0f);
  GXPosition3f32(w, h, 0.0f);
  GXPosition3f32(x0, h, 0.0f);

  GXSetBlendMode(1, 4, 5, 0xf);
  GXSetZMode(1, 3, 1);
}

void ScnMgrRace::setupCamera(GameScreen* screen) {
  ScnMgr::setupCamera(screen);
  if (RKAwardDemoCamera::spInstance != nullptr && RKAwardDemoCamera::spInstance->m_28 >= 0) {
    fn_1_200CEC(lbl_1_bss_5118, screen->mCamera);
  }
}

ScnMgrRaceShadow::ScnMgrRaceShadow() {
  mNear = 1.0f;
  mFar = 1000.0f;
  mHalfW = 500.0f;
  mHalfH = 500.0f;
}

ScnMgrRaceShadow::~ScnMgrRaceShadow() {}

void ScnMgrRaceShadow::initDepthTex() {
  u32 bufSize = GXGetTexBufferSize(256, 256, 3, 0, 0);
  u16* buf = static_cast<u16*>(__nwa__FUli(bufSize, 0x20));
  initDepthTable(buf);
  GXInitTexObj(&mDepthTexObj, buf, 256, 256, 3, 1, 0, 0);
  GXInitTexObjLOD(&mDepthTexObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
  makeDepthMtx(&mShadowMtx, mNear, mFar, true);
}

void ScnMgrRaceShadow::initShadowTex() {
  mShadowW = 0x200;
  mShadowH = 0x200;
  u16 fbW = EGG::BaseSystem::sSystem->getVideo()->pRenderMode->fbWidth;
  EGG::VideoStub* vid = EGG::BaseSystem::sSystem->getVideo();
  u32 bufSize = GXGetTexBufferSize(fbW, vid->pRenderMode->efbHeight, 3, 0, 0);
  mShadowBuf = __nwa__FUli(bufSize, 0x20);
  GXInitTexObj(&mShadowTexObj, mShadowBuf, mShadowW, mShadowH, 3, 0, 0, 0);
  GXInitTexObjLOD(&mShadowTexObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);

  nw4r::g3d::Camera cam = mScnRoot->GetCamera(1);
  nw4r::g3d::Camera::PostureInfo posture;
  posture.tp = 0;
  posture.cameraUp = nw4r::math::VEC3(0.0f, 1.0f, 0.0f);
  posture.cameraTarget = nw4r::math::VEC3(-15688.0f, 1140.0f, 1500.0f);
  cam.SetPosture(posture);
  cam.SetPosition(-15688.0f, 2000.0f, 1000.0f);
  cam.SetOrtho(mHalfH, -mHalfH, -mHalfW, mHalfW, mNear, mFar);
  cam.SetViewport(0.0f, 0.0f, static_cast<f32>(mShadowW), static_cast<f32>(mShadowH));
}

void ScnMgrRaceShadow::initDepthTable(u16* buf) {
  fillDepthTable(buf, 256, 256, 4, 4, true);
}

void ScnMgrRaceShadow::fillDepthTable(u16* buf, s32 w, s32 h, s32 bw, s32 bh, bool transpose) {
  s32 numBlocksX = (w + bw - 1) / bw;
  s32 numBlocksY = (h + bh - 1) / bh;
  u16* dst = buf;
  for (s32 by = 0; by < numBlocksY; by++) {
    for (s32 bx = 0; bx < numBlocksX; bx++) {
      for (s32 y = 0; y < bh; y++) {
        for (s32 x = 0; x < bw; x++) {
          s32 px = x + bx * bw;
          s32 py = y + by * bh;
          if (transpose) {
            *dst++ = static_cast<u16>(py + px * h);
          } else {
            *dst++ = static_cast<u16>(px + py * w);
          }
        }
      }
    }
  }
  DCFlushRange(buf, h * (w * 2));
}

void ScnMgrRaceShadow::makeDepthMtx(nw4r::math::MTX34* mtx, f32 nearZ, f32 farZ, bool isOrtho) {
  f32 diff = farZ - nearZ;
  nw4r::math::MTX34Zero(mtx);
  if (!isOrtho) {
    mtx->mtx[2][2] = 1.0f;
    mtx->mtx[1][2] = farZ / diff;
    mtx->mtx[1][3] = (farZ * nearZ) / diff;
  } else {
    mtx->mtx[2][3] = 1.0f;
    mtx->mtx[1][2] = -1.0f / diff;
    mtx->mtx[1][3] = -nearZ / diff;
  }
  mtx->mtx[0][2] = 256.0f * mtx->mtx[1][2];
  mtx->mtx[0][3] = 256.0f * mtx->mtx[1][3];
}

struct UTColor : public GXColor { UTColor(const GXColor& c) : GXColor(c) {} };
extern "C" void fn_1_A238C(nw4r::g3d::ResMat mat, const GXTexObj* tex0, const GXTexObj* tex1,
                           const nw4r::math::MTX34* effMtx, bool flag, const GXColor* kcol) {
  nw4r::g3d::ResGenMode genMode = mat.GetResGenMode();
  nw4r::g3d::ResMatTevColor tevColor = mat.GetResMatTevColor();
  nw4r::g3d::ResMatTexCoordGen texCoordGen = mat.GetResMatTexCoordGen();
  nw4r::g3d::ResTexObj texObj = mat.GetResTexObj();
  nw4r::g3d::ResTexSrt texSrt = mat.GetResTexSrt();
  nw4r::g3d::ResTev tev = mat.GetResTev();

  u32 numTex = mat.GetNumResTexPlttInfo();
  u32 numTexGens = genMode.GXGetNumTexGens();
  u32 numTevs = genMode.GXGetNumTevStages();
  tev.ref();

  if (numTex > 6) {
    OSReport("mat '%s' has more than %d textures.(%d)\n", mat.GetName(), 6, numTex);
    return;
  }
  if (numTexGens > 6) {
    OSReport("mat '%s' has more than %d tex coord gens.(%d)\n", mat.GetName(), 6, numTexGens);
    return;
  }
  if (numTevs > 13) {
    OSReport("mat '%s' has more than %d tev stages.(%d)\n", mat.GetName(), 13, numTevs);
    return;
  }

  u32 texMap0 = numTex;
  u32 texMap1 = numTex + 1;
  u32 texCoord0 = numTexGens;
  u32 texCoord1 = numTexGens + 1;
  u32 tev0 = numTevs;
  u32 tev1 = numTevs + 1;
  u32 tev2 = numTevs + 2;
  PostTexMtx postMtx0 = getPostTexMtx(texCoord0);
  PostTexMtx postMtx1 = getPostTexMtx(texCoord1);

  *texObj.GetTexObj((_GXTexMapID)texMap0) = *tex0;
  *texObj.GetTexObj((_GXTexMapID)texMap1) = *tex1;
  texObj.Validate((_GXTexMapID)texMap0);
  texObj.Validate((_GXTexMapID)texMap1);

  genMode.GXSetNumTevStages(static_cast<u8>(numTevs + 3));
  genMode.GXSetNumTexGens(static_cast<u8>(numTexGens + 2));

  tevColor.GXSetTevKColor((_GXTevKColorID)3, UTColor(*kcol));
  tevColor.DCStore(false);

  texCoordGen.GXSetTexCoordGen2((_GXTexCoordID)texCoord0, (_GXTexGenType)0, (_GXTexGenSrc)0, 0,
                                postMtx0);
  texCoordGen.GXSetTexCoordGen2((_GXTexCoordID)texCoord1, (_GXTexGenType)0, (_GXTexGenSrc)0, 0,
                                postMtx1);
  texCoordGen.DCStore(false);

  texSrt.SetEffectMtx(texCoord0, effMtx);
  texSrt.SetEffectMtx(texCoord1, nullptr);
  texSrt.SetMapMode(texCoord0, 0x20, 1, -1);
  texSrt.SetMapMode(texCoord1, 2, 1, -1);

  texSrt.ptr()->flag = (texSrt.ptr()->flag & ~(0xf << (texCoord0 * 4))) | (0xf << (texCoord0 * 4));
  texSrt.ptr()->flag = (texSrt.ptr()->flag & ~(0xf << (texCoord1 * 4))) | (0xf << (texCoord1 * 4));

  if (tev.ptr()->m_1f != 0) {
    return;
  }

  ResTev_SetNumTevStages(&tev, static_cast<u8>(numTevs + 3));
  ResTev_GXSetTevKAlphaSel(&tev, tev0, 0x1f);
  ResTev_GXSetTevKColorSel(&tev, tev2, 0xf);
  tev.GXSetTevSwapModeTable((_GXTevSwapSel)3, (_GXTevColorChan)1, (_GXTevColorChan)3,
                            (_GXTevColorChan)2, (_GXTevColorChan)3);

  if (flag) {
    ResTev_GXSetTevSwapMode(&tev, tev0, 0, 3);
    tev.GXSetTevOrder((_GXTevStageID)tev0, (_GXTexCoordID)texCoord0, (_GXTexMapID)texMap0,
                      (_GXChannelID)0xff);
    tev.GXSetTevColorIn((_GXTevStageID)tev0, (_GXTevColorArg)0xf, (_GXTevColorArg)0xf,
                        (_GXTevColorArg)0xf, (_GXTevColorArg)8);
    ResTev_GXSetTevColorOp(&tev, tev0, 0, 0, 0, 1, 1);
    ResTev_GXSetTevAlphaIn(&tev, tev0, 7, 7, 7, 6);
    ResTev_GXSetTevAlphaOp(&tev, tev0, 0, 0, 0, 1, 1);

    ResTev_GXSetTevSwapMode(&tev, tev1, 0, 3);
    tev.GXSetTevOrder((_GXTevStageID)tev1, (_GXTexCoordID)texCoord1, (_GXTexMapID)texMap1,
                      (_GXChannelID)0xff);
    tev.GXSetTevColorIn((_GXTevStageID)tev1, (_GXTevColorArg)2, (_GXTevColorArg)8,
                        (_GXTevColorArg)3, (_GXTevColorArg)0xf);
    ResTev_GXSetTevColorOp(&tev, tev1, 0xa, 0, 0, 0, 1);
    ResTev_GXSetTevAlphaIn(&tev, tev1, 7, 7, 7, 0);
    ResTev_GXSetTevAlphaOp(&tev, tev1, 0, 0, 0, 1, 0);

    ResTev_GXSetTevSwapMode(&tev, tev2, 0, 0);
    tev.GXSetTevOrder((_GXTevStageID)tev2, (_GXTexCoordID)0xff, (_GXTexMapID)0xff,
                      (_GXChannelID)0xff);
    tev.GXSetTevColorIn((_GXTevStageID)tev2, (_GXTevColorArg)0, (_GXTevColorArg)0xe,
                        (_GXTevColorArg)2, (_GXTevColorArg)0xf);
    ResTev_GXSetTevColorOp(&tev, tev2, 0, 0, 0, 1, 0);
    ResTev_GXSetTevAlphaIn(&tev, tev2, 7, 7, 7, 0);
    ResTev_GXSetTevAlphaOp(&tev, tev2, 0, 0, 0, 1, 0);
  } else {
    ResTev_GXSetTevSwapMode(&tev, tev0, 0, 0);
    tev.GXSetTevOrder((_GXTevStageID)tev0, (_GXTexCoordID)texCoord0, (_GXTexMapID)texMap0,
                      (_GXChannelID)0xff);
    tev.GXSetTevColorIn((_GXTevStageID)tev0, (_GXTevColorArg)0xf, (_GXTevColorArg)0xf,
                        (_GXTevColorArg)0xf, (_GXTevColorArg)8);
    ResTev_GXSetTevColorOp(&tev, tev0, 0, 0, 0, 1, 1);
    ResTev_GXSetTevAlphaIn(&tev, tev0, 7, 7, 7, 6);
    ResTev_GXSetTevAlphaOp(&tev, tev0, 0, 0, 0, 1, 1);

    ResTev_GXSetTevSwapMode(&tev, tev1, 0, 0);
    tev.GXSetTevOrder((_GXTevStageID)tev1, (_GXTexCoordID)texCoord1, (_GXTexMapID)texMap1,
                      (_GXChannelID)0xff);
    tev.GXSetTevColorIn((_GXTevStageID)tev1, (_GXTevColorArg)2, (_GXTevColorArg)8,
                        (_GXTevColorArg)3, (_GXTevColorArg)0xf);
    ResTev_GXSetTevColorOp(&tev, tev1, 8, 0, 0, 0, 1);
    ResTev_GXSetTevAlphaIn(&tev, tev1, 7, 7, 7, 0);
    ResTev_GXSetTevAlphaOp(&tev, tev1, 0, 0, 0, 1, 0);

    ResTev_GXSetTevSwapMode(&tev, tev2, 0, 0);
    tev.GXSetTevOrder((_GXTevStageID)tev2, (_GXTexCoordID)0xff, (_GXTexMapID)0xff,
                      (_GXChannelID)0xff);
    tev.GXSetTevColorIn((_GXTevStageID)tev2, (_GXTevColorArg)0, (_GXTevColorArg)0xe,
                        (_GXTevColorArg)2, (_GXTevColorArg)0xf);
    ResTev_GXSetTevColorOp(&tev, tev2, 0, 0, 0, 1, 0);
    ResTev_GXSetTevAlphaIn(&tev, tev2, 7, 7, 7, 0);
    ResTev_GXSetTevAlphaOp(&tev, tev2, 0, 0, 0, 1, 0);
  }

  tev.ptr()->m_1f = 0xc3;
  tev.DCStore(false);
}

extern "C" void fn_1_A2ED8(ScnMdlSimpleStub* scnMdl, const GXTexObj* tex0, const GXTexObj* tex1,
                           const nw4r::math::MTX34* effMtx, bool flag, const GXColor* kcol) {
  nw4r::g3d::G3DState::SetScnDependentTexMtxFunc(
      0x20, fn_1_A32BC, nw4r::g3d::G3DState::SCNDEPENDENT_TEXMTX_FUNCTYPE_SRC_NRM);
  nw4r::g3d::ResMdlWrap resMdl(scnMdl->mResMdl);
  u32 count = GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(&resMdl);
  for (u32 i = 0; i < count; i++) {
    nw4r::g3d::ResMat mat(GetResMat__Q34nw4r3g3d6ResMdlCFUl(&resMdl, i));
    fn_1_A238C(mat, tex0, tex1, effMtx, flag, kcol);
  }
}

void ScnMgrRaceShadow::vf28() {
  initDepthTex();
  initShadowTex();
}

void ScnMgrRaceShadow::vf2c(ModelDirector* model) {
  ColorInit kcol(0x00000080);
  ScnMdlSimpleStub* scnMdl = getScnMdlSimple(model->mMainHolder);
  fn_1_A2ED8(scnMdl, &mDepthTexObj, &mShadowTexObj, &mShadowMtx, true, &kcol.c);
}

extern "C" void fn_1_A3198(const GXColor* color) {
  GXSetNumTexGens(0);
  GXSetNumChans(1);
  GXSetNumTevStages(1);
  GXSetNumIndStages(0);
  GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
  GXSetChanCtrl(5, 0, 0, 0, 0, 0, 2);
  GXSetChanAmbColor(4, *color);
  GXSetChanMatColor(4, *color);
  GXSetTevOrder(0, 0xff, 0xff, 4);
  GXSetTevOp((GXTevStageID)0, 4);
  GXSetZMode(1, 3, 1);
  GXSetBlendMode(0, 0, 0, 3);
}

extern "C" void fn_1_A32BC(nw4r::math::MTX34* mtx, s8 camId, s8 lightId) {
  if (mtx != nullptr) {
    if (static_cast<u8>(camId) <= 0x1f) {
      const nw4r::math::MTX34* invCam = nw4r::g3d::G3DState::GetInvCameraMtxPtr();
      const nw4r::math::MTX34* cam = nw4r::g3d::G3DState::GetCameraMtxPtr(camId);
      PSMTXConcat(cam->mtx, invCam->mtx, mtx->mtx);
    } else {
      PSMTXIdentity(mtx->mtx);
    }
  }
}

void ScnMgrRaceShadow::calc() {}

void ScnMgrRaceShadow::draw() {
  GameScreen* scr = lbl_1_bss_4168[0]->mScreen;
  nw4r::g3d::Camera cam = mScnRoot->GetCamera(1);
  mScnRoot->SetCurrentCamera(1);
  cam.SetViewport(0.0f, 0.0f, static_cast<f32>(mShadowW), static_cast<f32>(mShadowH));

  EGG::Vector3f pos = Kart::KartObjectManager::spInstance->getObject(0)->getPos();
  nw4r::g3d::Camera::PostureInfo posture;
  posture.tp = 0;
  posture.cameraUp = nw4r::math::VEC3(0.0f, 1.0f, 0.0f);
  posture.cameraTarget = EGG::Vector3f(pos);
  cam.SetPosture(posture);

  pos.z += 500.0f;
  pos.y += 500.0f;
  cam.SetPosition(pos);

  cam.GXSetViewport_();
  cam.GXSetProjection_();
  cam.GXSetScissor_();
  cam.GXSetScissorBoxOffset_();
  GXSetColorUpdate(0);

  mScnRoot->CalcView();
  mScnRoot->GatherDrawScnObj();
  mScnRoot->ZSort();
  mScnRoot->SetForceDrawMode(true, nw4r::g3d::RESMDL_DRAWMODE_4);

  ColorInit white(0xffffffff);
  fn_1_A3198(&white.c);
  GXSetCullMode(1);
  GXSetZMode(1, 3, 1);

  mScnRoot->DrawOpa();
  mScnRoot->DrawXlu();
  mScnRoot->SetForceDrawMode(false, nw4r::g3d::RESMDL_DRAWMODE_2);

  GXSetTexCopySrc(0, 0, mShadowW, mShadowH);
  GXSetTexCopyDst(mShadowW, mShadowH, 0x13, 0);
  GXCopyTex(mShadowBuf, 1);
  GXPixModeSync();
  GXInvalidateTexAll();

  mScnRoot->SetCurrentCamera(0);
  GXSetColorUpdate(1);
  mScnRoot->CalcView();
  mScnRoot->GatherDrawScnObj();
  mScnRoot->ZSort();
  nw4r::g3d::G3DState::Invalidate(0x7ff);
  mScnRoot->DrawOpa();
  mScnRoot->DrawXlu();
  GameScreen_setAndLoadProjection(scr, 1, 0);
}

extern "C" const DrawSetting* fn_1_A36A4(u32 idx) {
  return &lbl_1_data_4300[idx];
}

void RaceScnProc0::scnProcDraw(u16 idx) {
  ShadowModelManager::spInstance->draw();
}

void RaceScnProc1::scnProcDraw(u16 idx) {
  ShadowModelManager::spInstance->draw2();
}

void RaceScnProc2::scnProcDraw(u16 idx) {
  GeoObj::ObjDrivableManager::spInstance->debugDraw();
}

void RaceScnProc3::scnProcDraw(u16 idx) {
  MapObjManager::spInstance->drawDebug();
}

void RaceScnProc4::scnProcDraw(u16 idx) {
  ScreenEffects_copyEFBToLensFlareTextures(CameraManager::spInstance->mScreenEffects);
  EffectMgr_draw(Effects::Mgr::sInstance);
}

void RaceScnProc5::scnProcDraw(u16 idx) {
  ScreenEffects_drawCourseFilterEffects(CameraManager::spInstance->mScreenEffects, lbl_1_bss_4168[0]->mScreen->mIdx);
}

void RaceScnProc6::scnProcDraw(u16 idx) {
  EffectMgr_drawSelfItem(Effects::Mgr::sInstance);
}

void ScnMgrRace::init(EGG::Heap* heap) {
  initImpl(heap, 0x80, 0x80);
  for (s32 i = 0; i < 2; i++) {
    addScnProc(i, new (mHeap, 4) RaceScnProc0(), 9);
    addScnProc(i, new (mHeap, 4) RaceScnProc1(), 0x14);
    addScnProc(i, new (mHeap, 4) RaceScnProc2(), 8);
    addScnProc(i, new (mHeap, 4) RaceScnProc3(), 0x13);
    addScnProc(i, new (mHeap, 4) RaceScnProc4(), 0x15);
    addScnProc(i, new (mHeap, 4) RaceScnProc5(), 0x16);
    addScnProc(i, new (mHeap, 4) RaceScnProc6(), 0x17);
  }
  mFogMgr = new (mHeap, 4) FogManager(mRenderer->mFogMgr);
  fn_1_9F960();
}

struct ScnMgrRodata2EF8 {
  f32 f;
  u32 a;
  u32 b;
  u32 c;
};
extern "C" {
extern const ScnMgrRodata2EF8 lbl_1_rodata_2EF8;
const ScnMgrRodata2EF8 lbl_1_rodata_2EF8 = {256.0f, 9, 3, 0};
}

// The texts of the checks above are emitted at the end of the file, four byte aligned.
#pragma legacy_struct_alignment off
