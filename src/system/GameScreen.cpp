// Names and layout informed by Pulsar (MIT License): 3D/Scn/GameScreen.hpp,
// core/egg/3D/Camera.hpp, core/egg/3D/Screen.hpp, core/egg/3D/Frustum.hpp

#define VEC2_DTOR_INLINE
#include <rk_types.h>
#include <rvl/mtx/mtx.h>
#include <egg/math/eggVector.hpp>
#include <egg/math/eggMatrix.hpp>
#include <egg/core/eggViewport.hpp>
#include <host_system/SystemManager.hpp>

extern "C" {
extern f32 lbl_1_data_201C;
extern s32 lbl_1_data_2020;

void fn_1_55138(u32 mode);
void SetTVMode__Q23EGG6ScreenFQ33EGG6Screen6TVMode(u32 tvMode);
bool getViewToScreen__Q23EGG7FrustumCFPQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3(void* screen, EGG::Vector3f* out, const EGG::Vector3f& viewPos);
}

namespace nw4r {
namespace g3d {
class Camera;
}
} // namespace nw4r

namespace EGG {

struct TVModeInfo {
  u16 width;
  u16 height;
  f32 widthScale;
  f32 heightScale;
};
static_assert(sizeof(TVModeInfo) == 0xC);

extern "C" {
extern TVModeInfo sTVModeInfo__Q23EGG6Screen[3];
extern u32 sTVMode__Q23EGG6Screen;
extern bool lbl_80386EF0;
}

class BaseCamera {
public:
  virtual Matrix34f& getViewMatrix() = 0;             // 0x08
  virtual const Matrix34f& getViewMatrix() const = 0; // 0x0c
  virtual void updateMatrix();                        // 0x10
  virtual void doUpdateMatrix() = 0;                  // 0x14
  virtual void loadMatrix() = 0;                      // 0x18
  virtual void loadOldMatrix() = 0;                   // 0x1c
  virtual Vector3f getPosition() = 0;                 // 0x20
  virtual void draw(BaseCamera* camera);              // 0x24
  virtual void doDraw() = 0;                          // 0x28
  virtual Matrix34f& getOldViewMatrix() = 0;          // 0x2c
};

class LookAtCamera : public BaseCamera {
public:
  LookAtCamera();
  ~LookAtCamera() {}

  Matrix34f& getViewMatrix() override;
  const Matrix34f& getViewMatrix() const override;
  void doUpdateMatrix() override;
  void loadMatrix() override;
  void loadOldMatrix() override;
  Vector3f getPosition() override;
  void doDraw() override;
  Matrix34f& getOldViewMatrix() override;

  Matrix34f mViewMatrix;    // 0x04
  Matrix34f mOldViewMatrix; // 0x34
  Vector3f mPosition;       // 0x64
  Vector3f mTarget;         // 0x70
  Vector3f mUp;             // 0x7c
};
static_assert(sizeof(LookAtCamera) == 0x88);

class OrthoCamera : public LookAtCamera {
public:
  OrthoCamera();
  ~OrthoCamera() {}

  void doUpdateMatrix() override;

  f32 _88;
  f32 _8C;
};
static_assert(sizeof(OrthoCamera) == 0x90);

class Frustum {
public:
  enum ProjectionType {
    PROJ_ORTHO = 0,
    PROJ_PERSP = 1,
  };

  u32 mProjType;      // 0x00
  s32 mCanvasMode;    // 0x04
  Vector2f mSize;     // 0x08
  f32 mFovY;          // 0x10
  f32 mTanFovY;       // 0x14
  f32 mNearZ;         // 0x18
  f32 mFarZ;          // 0x1C
  Vector2f mOffset;   // 0x20
  Vector3f mScale;    // 0x28
  u16 mFlags;         // 0x34

  virtual ~Frustum() {}
  virtual void SetProjectionGX() const;
  virtual void CopyToG3D(nw4r::g3d::Camera camera) const;

  inline void setCanvasMode(s32 mode) {
    if (mode != mCanvasMode) {
      mCanvasMode = mode;
      mFlags |= 1;
    }
  }
  inline void setScale(const Vector3f& scale) {
    mScale.x = scale.x;
    mScale.y = scale.y;
    mScale.z = scale.z;
  }
  inline void setSizeX(f32 x) {
    mFlags |= 1;
    mSize.x = x;
  }
  inline void setSizeY(f32 y) {
    mFlags |= 1;
    mSize.y = y;
  }
  inline void setSize(f32 x, f32 y) {
    mSize.x = x;
    mFlags |= 1;
    mSize.y = y;
  }
};
static_assert(sizeof(Frustum) == 0x3C);

class Screen : public Frustum {
public:
  Screen();
  virtual ~Screen() {}
  virtual void SetProjectionGX() const;
  virtual void CopyToG3D(nw4r::g3d::Camera camera) const;

  static inline u16 GetSizeXMax() { return sTVModeInfo__Q23EGG6Screen[sTVMode__Q23EGG6Screen].width; }
  static inline u16 GetSizeYMax() { return sTVModeInfo__Q23EGG6Screen[sTVMode__Q23EGG6Screen].height; }
  inline s16 getPosX() const { return (s16)mPos.x; }
  inline s16 getPosY() const { return (s16)mPos.y; }

  Screen* mParent;   // 0x3C
  Vector2f mPos;     // 0x40
  u8 _48[0x20];      // 0x48
};
static_assert(sizeof(Screen) == 0x68);

struct ProjectionBase {
  virtual ~ProjectionBase();
  virtual void vf_0c();
};
inline ProjectionBase::~ProjectionBase() {}

struct ProjectionData : public ProjectionBase {
  ProjectionData();
  virtual ~ProjectionData();
  virtual void vf_0c();

  Viewport* mViewport; // 0x04
  f32 mNear;           // 0x08
  f32 mFar;            // 0x0C
  u8 _10[0x20];        // 0x10
};
static_assert(sizeof(ProjectionData) == 0x30);
inline ProjectionData::~ProjectionData() {}

extern "C" {
void ProjectionData_unProject(Vector3f* out, const ProjectionData* proj, const LookAtCamera* cam,
                              const Vector2f& pos);
}

} // namespace EGG

class GameScreen : public EGG::Screen {
public:
  GameScreen(s32 type, s32 idx);
  virtual ~GameScreen() {}

  void setFullScreen();
  void setSplitScreen(s32 screenCount);
  void updateLayout();
  void setTVMode4_3();
  void setTVMode16_9();
  u32 updateTVMode();
  void enableFlag20();
  void disableFlag20();

  void setupOrtho(s32 canvasMode, u32 drawMode, bool callDrawMode);
  void setupOrtho1(s32 canvasMode);
  void setupOrtho4(s32 canvasMode);
  void setupOrtho6(s32 canvasMode);
  void setupPersp(u32 projType, s32 canvasMode, u32 drawMode);
  void setupPersp5(u32 projType, s32 canvasMode);
  void setMode(u32 projType, s32 canvasMode, u32 drawMode);
  void setMode3WithScale(u32 projType, s32 canvasMode);
  void setModeMirror(bool flag, u32 projType, s32 canvasMode);
  void setMode5(u32 projType, s32 canvasMode);
  void setMode3KeepOffset(u32 projType, s32 canvasMode);
  void setupOrtho3NoSave(s32 canvasMode);
  void loadOrthoProjection(s32 canvasMode);

  EGG::Vector3f unProject(const EGG::Vector2f& pos);
  bool worldToScreen(EGG::Vector3f* out, const EGG::Vector3f& pos);
  void viewToWorldDir(EGG::Vector3f* out, const EGG::Vector3f& dir);

  s32 mIdx;                    // 0x68
  EGG::LookAtCamera* mCamera;  // 0x6C
  EGG::OrthoCamera mOrthoCam;  // 0x70
  f32 mOrthoNear;              // 0x100
  f32 mOrthoFar;               // 0x104
  s32 mType;                   // 0x108
};
static_assert(sizeof(GameScreen) == 0x10C);

extern "C" {
void GameScreen_setAndLoadProjection(GameScreen* self, u32 projType, s32 canvasMode);
void GameScreen_getAbsoluteToView(GameScreen* self, EGG::Vector3f* out, EGG::Vector3f pos) NEVER_INLINE;
bool thunk_unk_80227e18(GameScreen* self, EGG::Vector3f* out, EGG::Vector3f viewPos) NEVER_INLINE;
}

EGG::Vector3f multVec33Transpose(const EGG::Matrix34f& m, const EGG::Vector3f& v) NEVER_INLINE;

GameScreen::GameScreen(s32 type, s32 idx) : mIdx(idx), mCamera(nullptr) {
  mOrthoNear = 0.0f;
  mOrthoFar = 1.0f;
  mType = type;
  mOrthoCam.doUpdateMatrix();
  if (System::SystemManager::sInstance->mAspectRatio == 0) {
    setTVMode4_3();
  } else {
    setTVMode16_9();
  }
}

void GameScreen::setupOrtho(s32 canvasMode, u32 drawMode, bool callDrawMode) {
  if (callDrawMode) {
    fn_1_55138(drawMode);
  }
  f32 nearZ = mNearZ;
  f32 farZ = mFarZ;
  setScale(EGG::Vector3f(1.0f, 1.0f, 1.0f));
  setCanvasMode(canvasMode);
  mNearZ = mOrthoNear;
  mFarZ = mOrthoFar;
  mProjType = EGG::Frustum::PROJ_ORTHO;
  SetProjectionGX();
  mNearZ = nearZ;
  mFarZ = farZ;
  mOrthoCam.loadMatrix();
}

void GameScreen::setupOrtho1(s32 canvasMode) {
  fn_1_55138(1);
  f32 nearZ = mNearZ;
  f32 farZ = mFarZ;
  setScale(EGG::Vector3f(1.0f, 1.0f, 1.0f));
  setCanvasMode(canvasMode);
  f32 oNear = mOrthoNear;
  f32 oFar = mOrthoFar;
  mNearZ = oNear;
  mFarZ = oFar;
  mProjType = EGG::Frustum::PROJ_ORTHO;
  SetProjectionGX();
  mNearZ = nearZ;
  mFarZ = farZ;
  mOrthoCam.loadMatrix();
}

void GameScreen::setupOrtho4(s32 canvasMode) {
  fn_1_55138(4);
  f32 nearZ = mNearZ;
  f32 farZ = mFarZ;
  setScale(EGG::Vector3f(1.0f, 1.0f, 1.0f));
  setCanvasMode(canvasMode);
  f32 oNear = mOrthoNear;
  f32 oFar = mOrthoFar;
  mNearZ = oNear;
  mFarZ = oFar;
  mProjType = EGG::Frustum::PROJ_ORTHO;
  SetProjectionGX();
  mNearZ = nearZ;
  mFarZ = farZ;
  mOrthoCam.loadMatrix();
}

void GameScreen::setupOrtho6(s32 canvasMode) {
  fn_1_55138(6);
  f32 nearZ = mNearZ;
  f32 farZ = mFarZ;
  setScale(EGG::Vector3f(1.0f, 1.0f, 1.0f));
  setCanvasMode(canvasMode);
  f32 oNear = mOrthoNear;
  f32 oFar = mOrthoFar;
  mNearZ = oNear;
  mFarZ = oFar;
  mProjType = EGG::Frustum::PROJ_ORTHO;
  SetProjectionGX();
  mNearZ = nearZ;
  mFarZ = farZ;
  mOrthoCam.loadMatrix();
}

void GameScreen::setupPersp(u32 projType, s32 canvasMode, u32 drawMode) {
  fn_1_55138(drawMode);
  mProjType = projType;
  setScale(EGG::Vector3f(1.0f, 1.0f, 1.0f));
  setCanvasMode(canvasMode);
  SetProjectionGX();
  mCamera->loadMatrix();
}

extern "C" void GameScreen_setAndLoadProjection(GameScreen* self, u32 projType, s32 canvasMode) {
  fn_1_55138(3);
  self->mProjType = projType;
  self->setScale(EGG::Vector3f(1.0f, 1.0f, 1.0f));
  self->setCanvasMode(canvasMode);
  self->SetProjectionGX();
  self->mCamera->loadMatrix();
}

void GameScreen::setupPersp5(u32 projType, s32 canvasMode) {
  fn_1_55138(5);
  mProjType = projType;
  setScale(EGG::Vector3f(1.0f, 1.0f, 1.0f));
  setCanvasMode(canvasMode);
  SetProjectionGX();
  mCamera->loadMatrix();
}

void GameScreen::setMode(u32 projType, s32 canvasMode, u32 drawMode) {
  fn_1_55138(drawMode);
  mProjType = projType;
  setCanvasMode(canvasMode);
}

void GameScreen::setMode3WithScale(u32 projType, s32 canvasMode) {
  setScale(EGG::Vector3f(lbl_1_data_201C, 1.0f, 1.0f));
  fn_1_55138(3);
  mProjType = projType;
  setCanvasMode(canvasMode);
}

void GameScreen::setModeMirror(bool flag, u32 projType, s32 canvasMode) {
  setScale(EGG::Vector3f(flag ? 1.0f : lbl_1_data_201C, 1.0f, 1.0f));
  u32 mode = 2;
  if (flag) {
    mode = 1;
  }
  fn_1_55138(mode);
  mProjType = projType;
  setCanvasMode(canvasMode);
}

void GameScreen::setMode5(u32 projType, s32 canvasMode) {
  setScale(EGG::Vector3f(1.0f, 1.0f, 1.0f));
  fn_1_55138(5);
  mProjType = projType;
  setCanvasMode(canvasMode);
}

void GameScreen::setMode3KeepOffset(u32 projType, s32 canvasMode) {
  EGG::Vector3f cur = mScale;
  setScale(EGG::Vector3f(cur.x, cur.y, cur.z));
  fn_1_55138(3);
  mProjType = projType;
  setCanvasMode(canvasMode);
}

void GameScreen::setupOrtho3NoSave(s32 canvasMode) {
  fn_1_55138(3);
  mProjType = EGG::Frustum::PROJ_ORTHO;
  setCanvasMode(canvasMode);
  SetProjectionGX();
  mOrthoCam.loadMatrix();
}

void GameScreen::loadOrthoProjection(s32 canvasMode) {
  f32 nearZ = mNearZ;
  f32 farZ = mFarZ;
  setCanvasMode(canvasMode);
  f32 oNear = mOrthoNear;
  f32 oFar = mOrthoFar;
  mNearZ = oNear;
  mFarZ = oFar;
  mProjType = EGG::Frustum::PROJ_ORTHO;
  SetProjectionGX();
  mNearZ = nearZ;
  mFarZ = farZ;
}

EGG::Vector3f GameScreen::unProject(const EGG::Vector2f& pos) {
  EGG::Viewport vp;
  EGG::ProjectionData proj;
  vp.set(getPosX(), getPosY(), EGG::sTVModeInfo__Q23EGG6Screen[EGG::sTVMode__Q23EGG6Screen].width,
         EGG::sTVModeInfo__Q23EGG6Screen[EGG::sTVMode__Q23EGG6Screen].height);
  proj.mViewport = &vp;
  EGG::lbl_80386EF0 = (EGG::sTVMode__Q23EGG6Screen == 1);
  f32 f = mFarZ;
  f32 n = mNearZ;
  proj.mNear = n;
  proj.mFar = f;
  EGG::Vector3f out;
  EGG::ProjectionData_unProject(&out, &proj, mCamera, pos);
  return out;
}

void GameScreen::setTVMode4_3() {
  SetTVMode__Q23EGG6ScreenFQ33EGG6Screen6TVMode(0);
  updateLayout();
}

void GameScreen::setTVMode16_9() {
  SetTVMode__Q23EGG6ScreenFQ33EGG6Screen6TVMode(1);
  updateLayout();
}

enum AspectMode {
  ASPECT_4_3 = 0,
  ASPECT_16_9 = 1,
};

u32 GameScreen::updateTVMode() {
  u32 ret = 0;
  AspectMode aspect = static_cast<AspectMode>(System::SystemManager::sInstance->mAspectRatio);
  if (aspect == ASPECT_4_3) {
    setTVMode4_3();
  } else {
    setTVMode16_9();
    ret = 1;
  }
  return ret;
}

void GameScreen::enableFlag20() {
  mFlags |= 0x20;
  setSizeX(EGG::sTVModeInfo__Q23EGG6Screen[0].width);
  setSizeY(EGG::sTVModeInfo__Q23EGG6Screen[0].height);
}

void GameScreen::disableFlag20() {
  mFlags &= ~0x20;
  setSizeX(EGG::sTVModeInfo__Q23EGG6Screen[EGG::sTVMode__Q23EGG6Screen].width);
  setSizeY(EGG::sTVModeInfo__Q23EGG6Screen[EGG::sTVMode__Q23EGG6Screen].height);
}

void GameScreen::updateLayout() {
  switch (mType) {
  case 0:
    setFullScreen();
    break;
  case 1:
    setSplitScreen(lbl_1_data_2020);
    break;
  default:
    setFullScreen();
    break;
  }
}

void GameScreen::setFullScreen() {
  f32 w = GetSizeXMax();
  f32 h = GetSizeYMax();
  f32 x = 0.0f;
  f32 y = 0.0f;
  mPos.x = x;
  mPos.y = y;
  setSize(w, h);
}

void GameScreen::setSplitScreen(s32 screenCount) {
  u32 tvMode = EGG::sTVMode__Q23EGG6Screen;
  u16 tvW = EGG::sTVModeInfo__Q23EGG6Screen[tvMode].width;
  u16 tvH = EGG::sTVModeInfo__Q23EGG6Screen[tvMode].height;
  f32 w = tvW;
  f32 h = tvH;
  f32 posX = 0.0f;
  f32 posY = 0.0f;
  if (screenCount == 3 || screenCount == 4) {
    w = (u16)(tvW / 2);
    h = (u16)(tvH / 2);
    posX = w * (mIdx % 2);
    posY = h * (mIdx / 2);
  } else if (screenCount == 2) {
    h = (u16)(tvH / 2);
    posY = h * mIdx;
  }
  mPos.x = posX;
  mPos.y = posY;
  setSize(w, h);
}

extern "C" void GameScreen_getAbsoluteToView(GameScreen* self, EGG::Vector3f* out, EGG::Vector3f pos) {
  PSMTXMultVec(self->mCamera->getViewMatrix().mtx, reinterpret_cast<const Vec*>(&pos),
               reinterpret_cast<Vec*>(out));
}

extern "C" bool thunk_unk_80227e18(GameScreen* self, EGG::Vector3f* out, EGG::Vector3f viewPos) {
  return getViewToScreen__Q23EGG7FrustumCFPQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3(self, out, viewPos);
}

bool GameScreen::worldToScreen(EGG::Vector3f* out, const EGG::Vector3f& pos) {
  EGG::Vector3f viewPos;
  GameScreen_getAbsoluteToView(this, &viewPos, pos);
  return thunk_unk_80227e18(this, out, viewPos);
}

void GameScreen::viewToWorldDir(EGG::Vector3f* out, const EGG::Vector3f& dir) {
  *out = multVec33Transpose(mCamera->getViewMatrix(), dir);
}

EGG::Vector3f multVec33Transpose(const EGG::Matrix34f& m, const EGG::Vector3f& v) {
  EGG::Vector3f ret;
  ret.z = m.mtx[0][2] * v.x + m.mtx[1][2] * v.y + m.mtx[2][2] * v.z;
  ret.y = m.mtx[0][1] * v.x + m.mtx[1][1] * v.y + m.mtx[2][1] * v.z;
  ret.x = m.mtx[0][0] * v.x + m.mtx[1][0] * v.y + m.mtx[2][0] * v.z;
  return ret;
}

inline EGG::Vector2f::~Vector2f() {}
