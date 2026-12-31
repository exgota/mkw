// Layout and names adapted from Pulsar (MIT, Copyright (c) 2023 MelgMKW), 3D/MinimapMgr.hpp.

#include <egg/core/eggDisposer.hpp>
#include <egg/core/eggHeap.hpp>
#include <egg/gfx/eggCamera.hpp>
#include <egg/gfx/eggTexture.hpp>
#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>
#include <model/ModelDirector.hpp>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_resmdl.hpp>
#include <nw4r/g3d/g3d_resnode.hpp>
#include <rvl/gx/gx.h>
#include <rvl/os/osCache.h>
#include <system/CourseMap.hpp>
#include <system/RaceConfig.hpp>

class GameScreen {
public:
  void setupOrtho1(s32 mode);

  u32 mCanvasMode;             // 0x00
  void* mParent;               // 0x04
  f32 mWidth;                  // 0x08
  f32 mHeight;                 // 0x0c
  f32 mFovY;                   // 0x10
  f32 mCotHalfFovY;            // 0x14
  f32 mNearZ;                  // 0x18
  f32 mFarZ;                   // 0x1c
  u8 _20[0x08];                // 0x20
  EGG::Vector3f mScale;        // 0x28
  u16 mFlags;                  // 0x34
  u8 _36[0x36];                // 0x36
  EGG::LookAtCamera* mCamera;  // 0x6c
};

struct MinimapRenderer {
  u8 _00[0x10];
  GameScreen* mScreen; // 0x10
  u8 _14[0x10];
  bool mIsRendering;   // 0x24
};

struct ScnMgrAccess {
  u8 _00[0x10];
  EGG::Heap* mHeap;           // 0x10
  u8 _14[0xf0];
  MinimapRenderer* mRenderer; // 0x104
};

struct GameSceneAccess {
  u8 _00[0xc94];
  EGG::Heap* mHeap0; // 0xc94
  EGG::Heap* mHeap1; // 0xc98
};

struct ScnMgr {
  static void calcAndDrawSecondary();
};

struct DrawColor {
  union {
    u32 rgba;
    GXColor c;
  };
  inline DrawColor() {}
  inline DrawColor(u32 v) : rgba(v) {}
  inline DrawColor(const GXColor& g) { rgba = *reinterpret_cast<const u32*>(&g); }
  inline DrawColor(const DrawColor& other) {
    c.r = other.c.r;
    c.g = other.c.g;
    c.b = other.c.b;
    c.a = other.c.a;
  }
};

struct DtorColor {
  union {
    u32 rgba;
    GXColor c;
  };
  inline DtorColor() {}
  inline DtorColor(u32 v) : rgba(v) {}
  inline DtorColor(const GXColor& g) { c = g; }
  inline ~DtorColor() {}
};

struct AreaXform5 {
  EGG::Vector3f scale;
  EGG::Vector3f pos;
  EGG::Vector3f rot;
  EGG::Vector3f vMax;
  EGG::Vector3f vMin;
};

struct AlignedMtx {
  EGG::Matrix34f m;
} __attribute__((aligned(8)));

extern "C" {
extern ScnMgrAccess* lbl_1_bss_5710;
extern u8 lbl_80384418[];
extern EGG::Vector3f lbl_802A4148;

GameSceneAccess* getGameScene();
bool CourseMap_getMiniMapAREAParams(const System::CourseMap* self, EGG::Vector3f* outMin, EGG::Vector3f* outMax);
void fn_1_55138(u32 mode);
void Vec3_add(EGG::Vector3f* out, const EGG::Vector3f& a, const EGG::Vector3f& b);
void Vec3_div(EGG::Vector3f* out, const EGG::Vector3f& v, f32 s);
void Vec3_scale(EGG::Vector3f* out, const EGG::Vector3f& v, f32 s);
void VEC3_fromNeg(EGG::Vector3f* out, const EGG::Vector3f& v);

bool thunk_unk_80227e18(GameScreen* screen, EGG::Vector3f* out, EGG::Vector3f pos);
void ConvertToEfb__Q23EGG6ScreenCFffPfPf(GameScreen* screen, f32* outX, f32* outY, f32 x, f32 y);
void FillBufferGX__Q23EGG6ScreenCFUlQ34nw4r2ut5ColorUl(GameScreen* screen, u32 mode, const DtorColor& color, u32 flag);
void CalcMatrixForDrawQuad__Q23EGG6ScreenCFPQ34nw4r4math5MTX34ffff(GameScreen* screen, EGG::Matrix34f* mtx, f32 x, f32 y, f32 w, f32 h);
void CopyFromAnother__Q23EGG6ScreenFRCQ23EGG6Screen(void* postEffectMgr, GameScreen* screen);
void __ct__Q23EGG13OutlineEffectFv(void* outlineEffect);
void __dt__Q23EGG13OutlineEffectFv(void* outlineEffect, s32 flag);
void setupDraw__Q23EGG13OutlineEffectFv(void* outlineEffect);
void draw__Q23EGG13OutlineEffectFv(void* outlineEffect);
void DrawGX_beginDrawScreen(u32 a, u32 b, u32 c);
void DrawGX_drawDL_8021C058(u32 dl, const EGG::Matrix34f& mtx, DrawColor color);
void DrawGX_setZMode(u32 a);
void DrawGX_setBlendMode(u32 a);
void GXDrawDone();
}

struct OutlineEffectData {
  u8 _00[0x18];
  f32 mField18;   // 0x18 (0x30 in MinimapMgr)
  f32 mField1C;   // 0x1c (0x34 in MinimapMgr)
  f32 mField20;   // 0x20 (0x38 in MinimapMgr)
  f32 mField24;   // 0x24 (0x3c in MinimapMgr)
  f32 mField28;   // 0x28 (0x40 in MinimapMgr)
  GXColor mColor; // 0x2c (0x44 in MinimapMgr)
  u8 _30[0x0c];   // 0x30..0x3c
};
static_assert(sizeof(OutlineEffectData) == 0x3c);

class MinimapMgr {
public:
  MinimapMgr();
  ~MinimapMgr();

  static void destroyInstance() {
    if (spInstance != nullptr) {
      MinimapMgr* p = spInstance;
      spInstance = nullptr;
      delete p;
    }
  }

  void convertPosition(const EGG::Vector3f& position, EGG::Vector2f& mapPosition);

  static MinimapMgr* spInstance; // 809c3f58

  EGG::TDisposer<MinimapMgr> mDisposer; // 0x00
  u8 _10[0x04];                         // 0x10
  bool mIsMirror;                       // 0x14
  OutlineEffectData mOutlineEffect;     // 0x18
  EGG::CapTexture* mCapTexture;         // 0x54
  GXTexObj mTexObj;                     // 0x58
  EGG::Vector3f mBottomLeft;            // 0x78
  EGG::Vector3f mTopRight;              // 0x84
  EGG::Vector3f mOrigin;                // 0x90
  EGG::Vector3f mMax;                   // 0x9c
  ModelDirector* mMapModel;             // 0xa8
};
static_assert(sizeof(MinimapMgr) == 0xac);

MinimapMgr* MinimapMgr::spInstance;

// Nothing in the game reads it.
u32 lbl_1_data_20270 = 0x01000000;

static inline const EGG::Vector3f& getTranslate(const nw4r::g3d::ResNode& node) {
  return reinterpret_cast<const EGG::Vector3f&>(node.ref().translate);
}

extern "C" {
MinimapMgr* Map2DRenderer_createInstance();
void MinimapMgr_destroyInstance();
void fn_1_2CF7EC();
void Map2DRenderer_init(MinimapMgr* self);
void* fn_1_2CFAF0(void* self, s32 flag);
void MinimapMgr_tryDraw(MinimapMgr* self);
void Map2DRenderer_render(MinimapMgr* self);
void MinimapMgr_applyAREAType5(MinimapMgr* self, s32 pass);
void fn_1_2D0528();
void fn_1_2D052C();
}

namespace {

inline bool isBattleMode() {
  u32 d = (u32)(System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode - 3);
  s32 ret = 0;
  if (d <= 7u) {
    s32 bit = 1;
    if ((bit << d) & 0xc1) {
      ret = bit;
    }
  }
  return ret != 0;
}

inline f32 calcRatio(f32 v, f32 lo, f32 hi) {
  return (v - lo) / (hi - lo);
}

inline void setSizeX(GameScreen* s, f32 x) {
  s->mFlags |= 1;
  s->mWidth = x;
}

inline void setSizeY(GameScreen* s, f32 y) {
  s->mFlags |= 1;
  s->mHeight = y;
}

inline void worldTo2D(GameScreen* screen, const EGG::Vector3f& pos, f32* outX, f32* outY) {
  EGG::Vector3f tmp(pos.x, -pos.z, pos.y);
  EGG::Vector3f proj;
  thunk_unk_80227e18(screen, &proj, tmp);
  ConvertToEfb__Q23EGG6ScreenCFffPfPf(screen, outX, outY, proj.x, proj.y);
}

inline void calcQuadMtx(GameScreen* screen, EGG::Matrix34f* mtx, const f32& x0, const f32& y1,
                        f32 x1, f32 y0) {
  f32 w = fabsf(x1 - x0);
  f32 h = fabsf(y0 - y1);
  CalcMatrixForDrawQuad__Q23EGG6ScreenCFPQ34nw4r4math5MTX34ffff(screen, mtx, x0, y1, w, h);
  (*mtx)(2, 3) = -0.999f;
}

inline void tryDrawImpl(MinimapMgr* self) {
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode != 11) {
    if (self->mMapModel != nullptr) {
      self->mMapModel->setVisible(true);
    }
    Map2DRenderer_render(self);
    if (self->mMapModel != nullptr) {
      self->mMapModel->setVisible(false);
    }
  }
}

inline void getAreaBox5(const System::MapdataAreaBase* area, AreaXform5* b) {
  const System::MapdataAreaBase::SData* d = area->getData();
  f32 sx, sy, sz, px, py, pz, rx, ry, rz;
  sz = d->scale.z;
  sy = d->scale.y;
  sx = d->scale.x;
  pz = d->position.z;
  py = d->position.y;
  px = d->position.x;
  rz = d->rotation.z;
  ry = d->rotation.y;
  rx = d->rotation.x;
  b->rot.set(rx, ry, rz);
  b->pos.set(px, py, pz);
  b->scale.set(sx, sy, sz);
  b->vMin.x = b->pos.x - b->scale.x * 5000.0f;
  b->vMin.y = b->pos.y + 5000.0f * b->scale.y;
  b->vMin.z = b->pos.z + b->scale.z * 5000.0f;
  b->vMax.x = b->pos.x + b->scale.x * 5000.0f;
  b->vMax.y = b->pos.y + 5000.0f * b->scale.y;
  b->vMax.z = b->pos.z - b->scale.z * 5000.0f;
}

inline f32 remapNdc(f32 lo, f32 hi, f32 v) {
  hi -= lo;
  return (0.0f == hi) ? -1.0f : (-1.0f + (2.0f * (v - lo)) / hi);
}

} // namespace

template <>
EGG::TDisposer<MinimapMgr>::~TDisposer() {
  MinimapMgr::destroyInstance();
}

extern "C" MinimapMgr* Map2DRenderer_createInstance() {
  if (MinimapMgr::spInstance == nullptr) {
    MinimapMgr::spInstance = new MinimapMgr();
  }
  return MinimapMgr::spInstance;
}

extern "C" void MinimapMgr_destroyInstance() {
  MinimapMgr::destroyInstance();
}

MinimapMgr::MinimapMgr() {
  f32 zero = 0.0f;
  __ct__Q23EGG13OutlineEffectFv(&mOutlineEffect);
  lbl_1_bss_5710->mRenderer->mIsRendering = true;
  Map2DRenderer_init(this);
  tryDrawImpl(this);
  lbl_1_bss_5710->mRenderer->mIsRendering = false;
}

extern "C" void fn_1_2CF7EC() {}

extern "C" void Map2DRenderer_init(MinimapMgr* self) {
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode == 11) {
    return;
  }

  EGG::Heap* heap = getGameScene()->mHeap1;
  self->mIsMirror = (System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags & 1) != 0;

  bool isBattle = isBattleMode();
  GXTexFmt fmt = isBattle ? static_cast<GXTexFmt>(5) : static_cast<GXTexFmt>(2);

  EGG::CapTexture* cap = new (heap, 0x20) EGG::CapTexture(220, 220, fmt);
  self->mCapTexture = cap;
  cap->configure();
  self->mCapTexture->alloc(heap);

  lbl_1_bss_5710->mHeap->becomeCurrentHeap();

  nw4r::g3d::ResFile resFile;
  if (ModelDirector::resFileExists(1, "map_model.brres")) {
    ModelDirector::bindResFile(resFile, 1, "map_model.brres");
    resFile.Init();
    resFile.Bind(resFile);

    ModelDirector* model = new (heap, 0x20) ModelDirector(1L, 0UL, 0UL);
    self->mMapModel = model;
    model->load(0, resFile, nullptr);

    if (System::CourseMap::instance() == nullptr ||
        !CourseMap_getMiniMapAREAParams(System::CourseMap::instance(), &self->mBottomLeft, &self->mTopRight)) {
      nw4r::g3d::ResMdl mdlLD = self->mMapModel->mResMdl;
      nw4r::g3d::ResNode nodeLD = mdlLD.GetResNode("posLD");
      nw4r::g3d::ResMdl mdlRU = self->mMapModel->mResMdl;
      nw4r::g3d::ResNode nodeRU = mdlRU.GetResNode("posRU");
      self->mBottomLeft = getTranslate(nodeLD);
      self->mTopRight = getTranslate(nodeRU);
    }
  } else {
    self->mBottomLeft.set(-1000000.0f, 0.0f, 1000000.0f);
    self->mMapModel = nullptr;
    self->mBottomLeft.set(1000000.0f, 0.0f, -1000000.0f);
  }

  getGameScene()->mHeap0->becomeCurrentHeap();

  static const GXColor kOutlineColor = {50, 50, 50, 255};
  self->mOutlineEffect.mField18 = 1.6f;
  self->mOutlineEffect.mField24 = 0.5f;
  self->mOutlineEffect.mField28 = 1.0f;
  self->mOutlineEffect.mColor.r = kOutlineColor.r;
  self->mOutlineEffect.mColor.g = kOutlineColor.g;
  self->mOutlineEffect.mColor.b = kOutlineColor.b;
  self->mOutlineEffect.mColor.a = kOutlineColor.a;
  self->mOutlineEffect.mField1C = 1.0f;
  self->mOutlineEffect.mField20 = 1.2f;
}

extern "C" void* fn_1_2CFAF0(void* self, s32 flag) {
  if (self != nullptr && flag > 0) {
    operator delete(self);
  }
  return self;
}

MinimapMgr::~MinimapMgr() {
  __dt__Q23EGG13OutlineEffectFv(&mOutlineEffect, -1);
}

extern "C" void MinimapMgr_tryDraw(MinimapMgr* self) {
  tryDrawImpl(self);
}

struct BackgroundColor {
  GXColor color;
};

static inline void fillClearColor(bool isGalaxy, DtorColor* out) {
  static const BackgroundColor kWhite = {{255, 255, 255, 0}};
  BackgroundColor w;
  if (isGalaxy) {
    w = kWhite;
  } else {
    *(u32*)&w = 0;
  }
  out->rgba = *(u32*)&w;
}

extern "C" void Map2DRenderer_render(MinimapMgr* self) {
  GameScreen* screen = lbl_1_bss_5710->mRenderer->mScreen;

  if (!(screen->mFlags & 8)) {
    screen->mFlags |= 1;
  }
  screen->mFlags |= 8;
  if (screen->mParent != nullptr) {
    screen->mFlags |= 1;
    screen->mParent = nullptr;
  }
  screen->mCanvasMode = 0;
  screen->mNearZ = 1.0f;
  screen->mFarZ = 600.0f;
  setSizeX(screen, 440.0f);
  setSizeY(screen, 440.0f);

  EGG::Vector3f center, oneScale, ms, sum, mid, up;
  oneScale.set(1.0f, 1.0f, 1.0f);
  screen->mScale = oneScale;

  self->mCapTexture->setCapFlag(EGG::CapTexture::CAP_FLAG_10);
  self->mCapTexture->clearCapFlag(8);
  self->mCapTexture->clearCapFlag(4);
  self->mCapTexture->clearCapFlag(2);
  self->mCapTexture->clearCapFlag(1);

  f32 ldX, ruX, ruY, ldY;
  worldTo2D(screen, self->mBottomLeft, &ldX, &ldY);
  worldTo2D(screen, self->mTopRight, &ruX, &ruY);

  f32 scale = 220.0f / (ruX - ldX);
  f32 scaleY = 220.0f / (ldY - ruY);
  if (scale < scaleY) {
    f32 dx = self->mTopRight.x - self->mBottomLeft.x;
    f32 span = (220.0f * dx) / 220.0f;
    f32 midZ = (self->mBottomLeft.z + self->mTopRight.z) / 2.0f;
    f32 halfSpan = span / 2.0f;
    self->mOrigin.x = self->mBottomLeft.x;
    self->mMax.x = self->mTopRight.x;
    self->mOrigin.z = midZ + halfSpan;
    self->mMax.z = midZ - halfSpan;
  } else {
    scale = scaleY;
    f32 dz = self->mBottomLeft.z - self->mTopRight.z;
    f32 span = (220.0f * dz) / 220.0f;
    f32 midX = (self->mBottomLeft.x + self->mTopRight.x) / 2.0f;
    f32 halfSpan = span / 2.0f;
    self->mMax.z = self->mTopRight.z;
    self->mOrigin.z = self->mBottomLeft.z;
    self->mOrigin.x = midX - halfSpan;
    self->mMax.x = midX + halfSpan;
  }

  scale *= 2.0f;
  if (self->mMapModel != nullptr) {
    ms.set(scale, 0.006f, scale);
    self->mMapModel->setScale(ms);
  }

  EGG::LookAtCamera* cam = screen->mCamera;
  Vec3_add(&sum, self->mBottomLeft, self->mTopRight);
  Vec3_div(&mid, sum, 2.0f);
  Vec3_scale(&center, mid, scale);
  VEC3_fromNeg(&up, lbl_802A4148);
  cam->mUp = up;
  cam->mTarget = center;
  cam->mPosition = center;
  cam->mPosition.y += 300.0f;
  cam->doUpdateMatrix();

  DtorColor fbg1, fbg2;
  bool isGalaxy = (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0x36);
  fillClearColor(isGalaxy, &fbg1);
  FillBufferGX__Q23EGG6ScreenCFUlQ34nw4r2ut5ColorUl(screen, 7, fbg1, 0);

  screen->setupOrtho1(0);
  fn_1_55138(3);

  EGG::Matrix34f mtx;
  f32 qMin = -220.0f;
  f32 qMax = 220.0f;
  calcQuadMtx(screen, &mtx, qMin, qMax, qMax, qMin);

  DrawGX_beginDrawScreen(0, 0, 0);
  DrawGX_setBlendMode(9);
  DrawGX_setZMode(3);
  static const GXColor kBgWhite = {255, 255, 255, 0};
  DrawGX_drawDL_8021C058(0x11, mtx, *(const DrawColor*)&kBgWhite);

  ScnMgr::calcAndDrawSecondary();
  MinimapMgr_applyAREAType5(self, 0);

  if (!isGalaxy) {
    CopyFromAnother__Q23EGG6ScreenFRCQ23EGG6Screen(lbl_80384418, screen);
    setupDraw__Q23EGG13OutlineEffectFv(&self->mOutlineEffect);
    draw__Q23EGG13OutlineEffectFv(&self->mOutlineEffect);
  }

  MinimapMgr_applyAREAType5(self, 1);

  DCFlushRange(self->mCapTexture->mBuffer, self->mCapTexture->getBufferSize());
  self->mCapTexture->copyFromScreen(0, 0, true, static_cast<GXTexFmt>(-1));
  GXDrawDone();
  self->mCapTexture->getTexObj(&self->mTexObj);

  fbg2.rgba = 0;
  FillBufferGX__Q23EGG6ScreenCFUlQ34nw4r2ut5ColorUl(screen, 7, fbg2, 0);
}

static inline void drawAreaColor(const EGG::Matrix34f& mtx) {
  System::CourseId cid = System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId;
#ifdef __MWERKS__
  // Jumps into a block, which only MWCC accepts. The if/else below gives other registers.
  if (cid != 0x36) {
    goto zero;
  }
  {
    GXColor w = {255, 255, 255, 0};
    goto done;
  zero:
    *(u32*)&w = 0;
  done:
    DrawGX_drawDL_8021C058(0x11, mtx, DrawColor(w));
  }
#else
  GXColor w = {0, 0, 0, 0};
  if (cid == 0x36) {
    w.r = 255;
    w.g = 255;
    w.b = 255;
  }
  DrawGX_drawDL_8021C058(0x11, mtx, DrawColor(w));
#endif
}

extern "C" void MinimapMgr_applyAREAType5(MinimapMgr* self, s32 pass) {
  u32 count;
  GameScreen* const screen = lbl_1_bss_5710->mRenderer->mScreen;
  screen->setupOrtho1(0);
  fn_1_55138(3);

  const System::CourseMap* courseMap = System::CourseMap::instance();
  if (courseMap == nullptr) {
    return;
  }

  u16 i = 0;
  count = courseMap->countAreas();
  AlignedMtx mtx;
  AreaXform5 b;
  for (; i < count; i++) {
    System::MapdataAreaBase* area = courseMap->getAreaByPriority(i);
    if (area == nullptr || (s32)area->getData()->type != 5) {
      continue;
    }
    s16 param0 = area->getData()->parameters[0];
    if (param0 != (pass != 0 ? 1 : 0) + 1) {
      continue;
    }

    getAreaBox5(area, &b);

    calcQuadMtx(screen, &mtx.m,
                220.0f * remapNdc(self->mOrigin.x, self->mMax.x, b.vMin.x),
                220.0f * remapNdc(self->mOrigin.z, self->mMax.z, b.vMax.z),
                220.0f * remapNdc(self->mOrigin.x, self->mMax.x, b.vMax.x),
                220.0f * remapNdc(self->mOrigin.z, self->mMax.z, b.vMin.z));

    DrawGX_beginDrawScreen(0, 0, 0);
    DrawGX_setBlendMode(9);
    DrawGX_setZMode(3);
    drawAreaColor(mtx.m);
  }
}

// Both functions are empty in the game. The unused constants only reproduce the order of
// this file's constants in .rodata; where they really came from is a guess.
extern "C" void fn_1_2D0528() {
  f32 a = 10000.0f;
}
extern "C" void fn_1_2D052C() {
  static const f32 kHalf = 5000.0f;
  (void)kHalf;
}

void MinimapMgr::convertPosition(const EGG::Vector3f& position, EGG::Vector2f& mapPosition) {
  f32 px = position.x;
  mapPosition.x = calcRatio(px, mOrigin.x, mMax.x);
  mapPosition.y = calcRatio(position.z, mOrigin.z, mMax.z);
  if (mIsMirror) {
    mapPosition.x = 1.0f - mapPosition.x;
  }
}
