// Names and layout informed by Pulsar (MIT License), 3D/Scn/ScnMgr.hpp.
#include <egg/core/eggDisposer.hpp>
#include <nw4r/ut/utList.hpp>
#include <rk_types.h>

class GameScreen {
public:
  void setupOrtho1(s32 mode);
  u8 _00[0x68];
  s32 mIdx; // 0x68
};

namespace UI {
class Section {
public:
  void draw(u32 pass);
};
class SectionMgr {
public:
  static SectionMgr* sInstance;
  Section* mCurSection; // 0x00
};
} // namespace UI

class RendererBase : public EGG::Disposer {
public:
  RendererBase(GameScreen* screen);
  virtual ~RendererBase();
  virtual void calc() = 0;
  virtual void draw() = 0;

  GameScreen* mScreen;  // 0x10
  s32 mListIdx;         // 0x14
  nw4r::ut::Node mLink; // 0x18
};

class Renderer2D : public RendererBase {
public:
  Renderer2D(GameScreen* screen);
  virtual ~Renderer2D();
  void calc() override {}
  void draw() override;

  void* m_20; // 0x20
};

class Renderer2DAll : public RendererBase {
public:
  Renderer2DAll(GameScreen* screen);
  virtual ~Renderer2DAll();
  void calc() override {}
  void draw() override;

  void* m_20; // 0x20
};

Renderer2D::Renderer2D(GameScreen* screen) : RendererBase(screen), m_20(nullptr) {}

Renderer2D::~Renderer2D() {}

void Renderer2D::draw() {
  mScreen->setupOrtho1(0);
  u32 pass = 2;
  switch (mScreen->mIdx) {
  case 0: pass = 2; break;
  case 1: pass = 3; break;
  case 2: pass = 4; break;
  case 3: pass = 5; break;
  }
  UI::SectionMgr::sInstance->mCurSection->draw(pass);
}

Renderer2DAll::Renderer2DAll(GameScreen* screen) : RendererBase(screen), m_20(nullptr) {}

Renderer2DAll::~Renderer2DAll() {}

void Renderer2DAll::draw() {
  mScreen->setupOrtho1(0);
  UI::SectionMgr::sInstance->mCurSection->draw(0);
}
