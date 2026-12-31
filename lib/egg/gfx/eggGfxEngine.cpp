#define NW4R_UT_COLOR_NO_DESTRUCTOR
#include <egg/core/eggDisplay.hpp>
#include <egg/core/eggHeap.hpp>
#include <egg/core/eggSystem.hpp>
#include <egg/core/eggTextureBuffer.hpp>
#include <egg/core/eggVideo.hpp>
#include <egg/math/eggMatrix.hpp>
#include <rvl/gx/gx.h>
#include <rvl/gx/gxTexFmt.h>
#include <rvl/gx/gxTexture.h>

extern "C" {
void DrawGX_initialize(EGG::Heap*);
void initialize__Q23EGG12LightTextureFUsPQ23EGG4Heap(u16, EGG::Heap*);
void create__Q23EGG14PostProcessMgrFPQ23EGG4Heap(EGG::Heap*);
void drawAll__Q23EGG14PostProcessMgrFv(void*);
void Initialize__Q23EGG6ScreenFPCUsPCUsPQ23EGG6Screen(const u16*, const u16*, void*);
void SetTVModeDefault__Q23EGG6ScreenFv();
void StateGX_initialize();
void StateGX_initFrame();

extern void* sInstance__Q23EGG14PostProcessMgr;
extern u16 lbl_80386F48;
extern u16 lbl_80386F4A;
extern u32 lbl_80386F4C;
extern GXColor lbl_80386F5C;
extern EGG::Matrix34f lbl_80384140;
}

namespace EGG {

class G3DUtility {
public:
  static void initialize(u32 tmpSize, Heap* pHeap);
  static u32 sTempMemIndex;
};

class GfxEngine {
public:
  struct Configuration {
    u16 efbWidth;       // 0x00
    u16 efbHeight;      // 0x02
    GXColor clearColor; // 0x04
    u32 field_0x08;     // 0x08
    u16 field_0x0C;     // 0x0C
    u16 field_0x0E;     // 0x0E
    u16 field_0x10;     // 0x10
    u16 field_0x12;     // 0x12
    u16 field_0x14;     // 0x14
    Configuration();
    virtual ~Configuration() {}
  };

  u32 m0;
  u32 m4;
  u32 m8;

  GfxEngine();
  virtual ~GfxEngine() {}

  static void initialize(const Configuration& cfg, Heap* pHeap);
  static GfxEngine* spInstance;
};

GfxEngine* GfxEngine::spInstance;

static inline void setDisplayClearColor(Display* disp, nw4r::ut::Color c) {
  disp->mClearColor = c;
}

extern "C" void GfxEngine_create(u16 efbWidth, u16 efbHeight, Heap* pHeap) {
  GfxEngine::Configuration cfg;
  cfg.efbWidth = efbWidth;
  cfg.efbHeight = efbHeight;
  GfxEngine::initialize(cfg, pHeap);
}

void GfxEngine::initialize(const Configuration& cfg, Heap* pHeap) {
  Heap* heap = pHeap == nullptr ? Heap::getCurrentHeap() : pHeap;

  spInstance = new (heap, 4) GfxEngine();

  StateGX_initialize();
  lbl_80386F48 = cfg.efbWidth;
  lbl_80386F4A = cfg.efbHeight;
  lbl_80386F5C = cfg.clearColor;
  lbl_80386F4C = cfg.field_0x08;
  setDisplayClearColor(BaseSystem::sSystem->getDisplay(), cfg.clearColor);

  u16 maxX[2] = {cfg.field_0x12, cfg.field_0x14};
  u16 maxY[2] = {cfg.efbHeight, cfg.efbHeight};
  Initialize__Q23EGG6ScreenFPCUsPCUsPQ23EGG6Screen(maxX, maxY, nullptr);
  SetTVModeDefault__Q23EGG6ScreenFv();

  G3DUtility::initialize(cfg.field_0x0E * 0x30, heap);
  DrawGX_initialize(heap);
  initialize__Q23EGG12LightTextureFUsPQ23EGG4Heap(cfg.field_0x0C, heap);
  u32 numBuf = cfg.field_0x10;
  u32 bufSize =
      GXGetTexBufferSize(cfg.efbWidth, cfg.efbHeight, (GXTexFmt)6, false, 0);
  TextureBuffer::initialize(bufSize * numBuf, heap);
  create__Q23EGG14PostProcessMgrFPQ23EGG4Heap(heap);
}

struct InlineMtx34 {
  f32 m[3][4];
  inline InlineMtx34(f32 _00, f32 _01, f32 _02, f32 _03,
                     f32 _10, f32 _11, f32 _12, f32 _13,
                     f32 _20, f32 _21, f32 _22, f32 _23) {
    m[0][0] = _00; m[0][1] = _01; m[0][2] = _02; m[0][3] = _03;
    m[1][0] = _10; m[1][1] = _11; m[1][2] = _12; m[1][3] = _13;
    m[2][0] = _20; m[2][1] = _21; m[2][2] = _22; m[2][3] = _23;
  }
};

extern "C" void GfxEngine_beginDraw() {
  StateGX_initFrame();
  G3DUtility::sTempMemIndex = 0;

  static InlineMtx34 sIdent(1.0f, 0.0f, 0.0f, 0.0f,
                            0.0f, 1.0f, 0.0f, 0.0f,
                            0.0f, 0.0f, 1.0f, 0.0f);
  *reinterpret_cast<InlineMtx34*>(&lbl_80384140) = sIdent;

  if (sInstance__Q23EGG14PostProcessMgr != nullptr) {
    drawAll__Q23EGG14PostProcessMgrFv(sInstance__Q23EGG14PostProcessMgr);
  }
}

GfxEngine::GfxEngine() : m0(0), m4(0) {}

GfxEngine::Configuration::Configuration() {
  efbWidth = BaseSystem::sSystem->getVideo()->getRenderModeObj()->fb_width;
  efbHeight = BaseSystem::sSystem->getVideo()->getRenderModeObj()->efb_height;
  clearColor = BaseSystem::sSystem->getDisplay()->mClearColor.mChannels;
  field_0x08 = 0;
  field_0x0C = 32;
  field_0x0E = 512;
  field_0x10 = 3;
  field_0x12 = 608;
  field_0x14 = 832;
}

} // namespace EGG
