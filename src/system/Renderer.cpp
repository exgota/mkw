// Names and layout informed by Pulsar (MIT License): 3D/Scn/ScnMgr.hpp, 3D/Scn/GameScreen.hpp

#include <rk_types.h>
#include <egg/core/eggDisposer.hpp>
#include <egg/core/eggHeap.hpp>
#include <nw4r/ut/utList.hpp>

class GameScreen {
public:
  u32 mProjType; // 0x00
  void setMode3WithScale(u32 projType, s32 canvasMode);
  void setMode3KeepOffset(u32 projType, s32 canvasMode);
};

namespace EGG {
struct ScnRendererStub {
  u8 _00[0x14];
  u16 mFlags; // 0x14
  inline void setFlag(u16 bit) { mFlags |= bit; }
  inline void clearFlag(u16 bit) { mFlags &= ~bit; }
};
} // namespace EGG

class ScnMgr : public EGG::Disposer {
public:
  virtual ~ScnMgr();
  virtual void vf0c();
  virtual void init(EGG::Heap* heap);
  virtual void calcSelf();
  virtual void draw();

  u8 _10[0x20];
  EGG::ScnRendererStub* mRenderer; // 0x30
};

class RendererBase;
extern "C" void fn_1_54C08(RendererBase* r);

class RendererBase : public EGG::Disposer {
public:
  RendererBase(GameScreen* screen);
  virtual ~RendererBase();
  virtual void calc() = 0;
  virtual void draw() = 0;
  virtual void vf_14(u32 projType, s32 canvasMode) = 0;

  GameScreen* mScreen;  // 0x10
  s32 mListIdx;         // 0x14
  nw4r::ut::Node mLink; // 0x18
};

class Renderer : public RendererBase {
public:
  Renderer(GameScreen* screen);
  virtual ~Renderer();
  virtual void calc();
  virtual void draw();
  virtual void vf_14(u32 projType, s32 canvasMode);

  void drawWithPassFlags();

  ScnMgr* mScnMgr; // 0x20
};

class RendererScreen : public Renderer {
public:
  RendererScreen(GameScreen* screen);
  virtual ~RendererScreen() {}
  virtual void draw();
};

class RendererScreenEx : public RendererScreen {
public:
  RendererScreenEx(GameScreen* screen);
  virtual ~RendererScreenEx();
  virtual void vf_14(u32 projType, s32 canvasMode);

  bool mUseScale; // 0x24
};

RendererBase::RendererBase(GameScreen* screen) : mScreen(screen), mListIdx(-1) {}

RendererBase::~RendererBase() {
  fn_1_54C08(this);
}

Renderer::Renderer(GameScreen* screen) : RendererBase(screen) {}

Renderer::~Renderer() {
  mScnMgr = nullptr;
}

void Renderer::calc() {
  mScnMgr->vf0c();
}

void Renderer::draw() {
  mScreen->setMode3WithScale(mScreen->mProjType, 0);
  mScnMgr->draw();
}

void Renderer::vf_14(u32 projType, s32 canvasMode) {
  mScreen->setMode3WithScale(projType, canvasMode);
  mScnMgr->draw();
}

void Renderer::drawWithPassFlags() {
  mScnMgr->mRenderer->setFlag(1);
  mScnMgr->mRenderer->setFlag(2);
  mScnMgr->mRenderer->setFlag(8);
  mScnMgr->mRenderer->setFlag(0x10);
  mScnMgr->draw();
  mScnMgr->mRenderer->clearFlag(1);
  mScnMgr->mRenderer->clearFlag(8);
  mScnMgr->mRenderer->clearFlag(0x10);
  mScnMgr->draw();
  mScnMgr->mRenderer->setFlag(1);
  mScnMgr->mRenderer->setFlag(2);
  mScnMgr->mRenderer->setFlag(8);
  mScnMgr->mRenderer->setFlag(0x10);
}

RendererScreen::RendererScreen(GameScreen* screen) : Renderer(screen) {}

void RendererScreen::draw() {
  vf_14(mScreen->mProjType, 0);
}

RendererScreenEx::RendererScreenEx(GameScreen* screen) : RendererScreen(screen), mUseScale(false) {}

void RendererScreenEx::vf_14(u32 projType, s32 canvasMode) {
  if (mUseScale) {
    mScreen->setMode3WithScale(projType, canvasMode);
  } else {
    mScreen->setMode3KeepOffset(projType, canvasMode);
  }
  mScnMgr->draw();
}

RendererScreenEx::~RendererScreenEx() {}
