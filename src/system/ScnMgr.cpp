// Names and layout informed by Pulsar (MIT License): 3D/Scn/ScnMgr.hpp, 3D/Scn/GameScreen.hpp

#include <rk_types.h>
#include <egg/core/eggBuffer.hpp>
#include <egg/core/eggDisposer.hpp>
#include <egg/core/eggHeap.hpp>
#include <egg/core/eggSystem.hpp>
#include <egg/core/eggVideo.hpp>
#include <egg/gfx/eggScreen.hpp>
#include <host_system/RKSystem.hpp>
#include <nw4r/ut/utList.hpp>

class Light;

struct LightListBase {
  nw4r::ut::List mAcquiredList; // 0x00
  nw4r::ut::List mFreeList;     // 0x0C
};

class LightMgrHolder : public LightListBase {
public:
  virtual ~LightMgrHolder();
  virtual void loadBLIGHT();
  virtual void resetLights();
  virtual void update();
  virtual void loadBLMAP();

  Light* acquireLight();
  void releaseLight(Light* light);
};

class TextureHolder {
public:
  TextureHolder(u16 width, u16 height, u32 format, EGG::Heap* heap);
  u8 _00[0x28];
};

class GameScreen {
public:
  u32 mProjType; // 0x00
  u8 _04[0x64];
  s32 mIdx;      // 0x68

  s32 getIdx() const { return mIdx; }
  void setTVMode4_3();
  void setTVMode16_9();
  u32 updateTVMode();
};

class RendererBase : public EGG::Disposer {
public:
  virtual ~RendererBase();
  virtual void calc() = 0;
  virtual void draw() = 0;
  virtual void vf_14(u32 projType, s32 canvasMode) = 0;

  GameScreen* mScreen;  // 0x10
  s32 mListIdx;         // 0x14
  nw4r::ut::Node mLink; // 0x18
};

namespace nw4r {
namespace g3d {
void G3dInit(bool enable);
}
} // namespace nw4r

extern "C" {
void GXSetZScaleOffset(f32 scale, f32 offset);
void fn_1_9F8E4();
void TextureHolder_copyFromEFB(TextureHolder* tex, u16 x, u16 y, u32 a, u32 b, u32 c);
void swapRoots__6ScnMgrFv(class ScnMgr* scnMgr, bool isMain);
}

class ScnMgr : public EGG::Disposer {
public:
  static ScnMgr* sInstance[2];

  static void initScn(u32 screenCount);
  static void createEFBCopyTex();
  static void beginEFBCopy();
  static void endEFBCopy();
  static void calcAll();
  static void calc(u32 idx);
  static void doneDraw(u32 idx);
  static void draw(u32 idx);
  static void drawAll();
  static void calcAndDrawSecondary();
  static void doneDrawMain();
  static void reset();
  static void finalize();

  virtual ~ScnMgr();
  virtual void vf0c();
  virtual void init(EGG::Heap* heap);
  virtual void calcSelf();
  virtual void draw();

  void preDraw();
  void doneDraw();
  void postDraw();
  void calcScene();
  void buildGroupExs();
  void attachModelsToGroupExs();

  u8 _10[0x24];
  LightMgrHolder* mLightMgrHolder; // 0x34
  u8 _38[0x08];
  u16 mFlags;                      // 0x40
  u8 _42[0x46];
  u8 _88;                          // 0x88
};

struct StateFlags {
  u32 bits;
  StateFlags() : bits(0) {}
};

namespace System {
struct GameScene {
  static StateFlags sStateFlags;
};
} // namespace System

extern "C" {
f32 lbl_1_data_2018 = 0.01f;
f32 lbl_1_data_201C = 1.0f;
s32 lbl_1_data_2020 = 1;
s32 lbl_1_data_2024 = 2;
s32 lbl_1_data_2028 = -1;
s32 lbl_1_data_202C = 3;
u8 lbl_1_data_2030 = 1;

nw4r::ut::List lbl_1_bss_4150[2];
RendererBase* lbl_1_bss_4168[2];
}
ScnMgr* ScnMgr::sInstance[2];
extern "C" {
RendererBase* lbl_1_bss_4178;
EGG::TBuffer<GameScreen*> lbl_1_bss_4188;
}
StateFlags System::GameScene::sStateFlags;
extern "C" {
TextureHolder* lbl_1_bss_4198;
}

extern "C" {
void fn_1_54C08(RendererBase* r);
void ScnMgr_unregister(ScnMgr* mgr);
void Renderer_register_80565114(RendererBase* r, s32 listIdx);
void Renderer_registerAndAppendScreen(RendererBase* r);
void Renderer_register2ndList(RendererBase* r);
void Renderer_remove(RendererBase* r, s32 listIdx);
void Renderer_removeFrom1stList(RendererBase* r);
void Renderer_removeFrom2ndList(RendererBase* r);
void Renderer_register_805652E8(RendererBase* r, bool setScreen);
void ScnMgr_register(ScnMgr* mgr, s32 idx);
u32 fn_1_5501C();
void fn_1_55088();
void fn_1_550E0();
void fn_1_55138(u32 mode);
Light* ScnMgr_acquireLight();
void fn_1_5528C(Light* light);
void fn_1_552A0(u8 val);
u8 fn_1_552B0();
}

static inline int getFbWidth() {
  return EGG::BaseSystem::sSystem->getVideo()->getRenderModeObj()->fb_width;
}

static inline int getEfbHeight() {
  return EGG::BaseSystem::sSystem->getVideo()->getRenderModeObj()->efb_height;
}

void ScnMgr::initScn(u32 screenCount) {
  lbl_1_data_2020 = screenCount;
  nw4r::g3d::G3dInit(false);
  reset();
  lbl_1_bss_4188.allocate(lbl_1_data_2020, 0);
  for (int i = 0; i < lbl_1_bss_4188.getSize(); i++) {
    lbl_1_bss_4188(i) = nullptr;
  }
  System::GameScene::sStateFlags.bits = 0;
  lbl_1_data_201C = 1.0f;
  fn_1_9F8E4();
  lbl_1_data_2028 = 0;
  System::GameScene::sStateFlags.bits &= ~8;
  lbl_1_bss_4198 = nullptr;
  lbl_1_data_202C = 3;
  lbl_1_data_2030 = 1;
}

void ScnMgr::createEFBCopyTex() {
  lbl_1_bss_4198 = new TextureHolder(512, 456, 6, nullptr);
}

void ScnMgr::beginEFBCopy() {
  if (System::GameScene::sStateFlags.bits & 0x10) {
    lbl_1_data_202C = EGG::Screen::GetTVMode();
    EGG::Screen::SetTVMode(EGG::Screen::TV_MODE_UNK_3);
  }
}

void ScnMgr::endEFBCopy() {
  if (System::GameScene::sStateFlags.bits & 0x10) {
    TextureHolder_copyFromEFB(lbl_1_bss_4198, (getFbWidth() - 512) / 2, (getEfbHeight() - 456) / 2, 0, 1, 1);
    EGG::Screen::SetTVMode(static_cast<EGG::Screen::TVMode>(lbl_1_data_202C));
    System::GameScene::sStateFlags.bits &= ~0x10;
  }
}

void ScnMgr::calcAll() {
  if (!(System::GameScene::sStateFlags.bits & 2)) {
    calc(0);
  }
}

void ScnMgr::calc(u32 idx) {
  lbl_1_data_2024 = idx;
  if (sInstance[idx] != nullptr) {
    sInstance[idx]->calcSelf();
    sInstance[idx]->calcScene();
  }
  lbl_1_bss_4168[idx] = nullptr;
  while ((lbl_1_bss_4168[idx] = static_cast<RendererBase*>(
              nw4r::ut::List_GetNext(&lbl_1_bss_4150[idx], lbl_1_bss_4168[idx]))) != nullptr) {
    lbl_1_bss_4168[idx]->calc();
  }
}

void ScnMgr::doneDraw(u32 idx) {
  if (sInstance[idx] != nullptr) {
    sInstance[idx]->doneDraw();
  }
}

void ScnMgr::draw(u32 idx) {
  lbl_1_data_2030 = (System::RKSystem::getStaticInstance()->_69 != 0) + 1;
  lbl_1_data_2024 = idx;
  if (!(System::GameScene::sStateFlags.bits & 2)) {
    if (sInstance[idx] != nullptr) {
      sInstance[idx]->preDraw();
    }
  }
  while ((lbl_1_bss_4168[idx] = static_cast<RendererBase*>(
              nw4r::ut::List_GetNext(&lbl_1_bss_4150[idx], lbl_1_bss_4168[idx]))) != nullptr) {
    lbl_1_bss_4168[idx]->draw();
  }
  if (!(System::GameScene::sStateFlags.bits & 2)) {
    if (sInstance[idx] != nullptr) {
      sInstance[idx]->postDraw();
      if (!(System::GameScene::sStateFlags.bits & 1)) {
        swapRoots__6ScnMgrFv(sInstance[idx], idx == 0);
      }
    }
  }
}

void ScnMgr::drawAll() {
  draw(0);
}

void ScnMgr::calcAndDrawSecondary() {
  calc(1);
  draw(1);
}

void ScnMgr::doneDrawMain() {
  doneDraw(0);
}

extern "C" void fn_1_54C08(RendererBase* r) {
  if (!(System::GameScene::sStateFlags.bits & 8)) {
    if (r->mListIdx < 2) {
      nw4r::ut::List_Remove(&lbl_1_bss_4150[r->mListIdx], r);
    }
  }
}

extern "C" void ScnMgr_unregister(ScnMgr* mgr) {
  if (!(System::GameScene::sStateFlags.bits & 8)) {
    for (s32 i = 0; i < 2; i++) {
      if (ScnMgr::sInstance[i] == mgr) {
        ScnMgr::sInstance[i] = nullptr;
      }
    }
  }
}

void ScnMgr::reset() {
  for (u8 i = 0; i < 2; i++) {
    nw4r::ut::List_Init(&lbl_1_bss_4150[i], 0x18);
    lbl_1_bss_4168[i] = nullptr;
    sInstance[i] = nullptr;
  }
  lbl_1_bss_4178 = nullptr;
  System::GameScene::sStateFlags.bits |= 8;
}

void ScnMgr::finalize() {
  if (sInstance[0] != nullptr) {
    sInstance[0]->buildGroupExs();
    sInstance[0]->attachModelsToGroupExs();
    sInstance[0]->mLightMgrHolder->loadBLMAP();
  }
  lbl_1_data_2028 = 1;
}

extern "C" void Renderer_register_80565114(RendererBase* r, s32 listIdx) {
  nw4r::ut::List_Append(&lbl_1_bss_4150[listIdx], r);
  r->mListIdx = listIdx;
}

extern "C" void Renderer_registerAndAppendScreen(RendererBase* r) {
  s32 idx = r->mScreen->getIdx();
  if (idx >= 0 && lbl_1_bss_4188(idx) == nullptr) {
    lbl_1_bss_4188(idx) = r->mScreen;
  }
  Renderer_register_80565114(r, 0);
}

extern "C" void Renderer_register2ndList(RendererBase* r) {
  Renderer_register_80565114(r, 1);
}

extern "C" void Renderer_remove(RendererBase* r, s32 listIdx) {
  nw4r::ut::List_Remove(&lbl_1_bss_4150[listIdx], r);
}

extern "C" void Renderer_removeFrom1stList(RendererBase* r) {
  Renderer_remove(r, 0);
}

extern "C" void Renderer_removeFrom2ndList(RendererBase* r) {
  Renderer_remove(r, 1);
}

extern "C" void Renderer_register_805652E8(RendererBase* r, bool setScreen) {
  lbl_1_bss_4178 = r;
  nw4r::ut::List_Append(&lbl_1_bss_4150[0], r);
  if (setScreen) {
    lbl_1_bss_4188(r->mScreen->mIdx) = r->mScreen;
  }
}

extern "C" void ScnMgr_register(ScnMgr* mgr, s32 idx) {
  if (ScnMgr::sInstance[idx] == nullptr) {
    ScnMgr::sInstance[idx] = mgr;
    if (idx == 1) {
      mgr->mFlags |= 2;
    }
  }
}

extern "C" u32 fn_1_5501C() {
  RendererBase* r = nullptr;
  u32 ret = 3;
  while ((r = static_cast<RendererBase*>(nw4r::ut::List_GetNext(&lbl_1_bss_4150[0], r))) != nullptr) {
    ret = r->mScreen->updateTVMode();
  }
  return ret;
}

extern "C" void fn_1_55088() {
  RendererBase* r = nullptr;
  while ((r = static_cast<RendererBase*>(nw4r::ut::List_GetNext(&lbl_1_bss_4150[0], r))) != nullptr) {
    r->mScreen->setTVMode4_3();
  }
}

extern "C" void fn_1_550E0() {
  RendererBase* r = nullptr;
  while ((r = static_cast<RendererBase*>(nw4r::ut::List_GetNext(&lbl_1_bss_4150[0], r))) != nullptr) {
    r->mScreen->setTVMode16_9();
  }
}

extern "C" void fn_1_55138(u32 mode) {
  f32 table[8][2] = {
    { lbl_1_data_2018, 0.0f },
    { 0.1f, lbl_1_data_2018 },
    { 0.05f, 0.1f + lbl_1_data_2018 },
    { 0.85f - lbl_1_data_2018, (f32)(0.15 + lbl_1_data_2018) },
    { 0.1f, lbl_1_data_2018 },
    { 0.8f, 0.1f + lbl_1_data_2018 },
    { 0.1f - lbl_1_data_2018, 0.9f + lbl_1_data_2018 },
    { 1.0f - lbl_1_data_2018, lbl_1_data_2018 },
  };
  GXSetZScaleOffset(table[mode][0], table[mode][1]);
}

extern "C" Light* ScnMgr_acquireLight() {
  return ScnMgr::sInstance[0]->mLightMgrHolder->acquireLight();
}

extern "C" void fn_1_5528C(Light* light) {
  ScnMgr::sInstance[0]->mLightMgrHolder->releaseLight(light);
}

extern "C" void fn_1_552A0(u8 val) {
  ScnMgr::sInstance[0]->_88 = val;
}

extern "C" u8 fn_1_552B0() {
  return ScnMgr::sInstance[0]->_88;
}
