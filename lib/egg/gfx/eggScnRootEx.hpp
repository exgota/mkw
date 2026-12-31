// Source:
// https://github.com/doldecomp/ogws/blob/master/include/egg/gfxe/eggScnRootEx.h

#pragma once

#include <rk_types.h>

namespace nw4r {
namespace math {
struct MTX34 {
  f32 m[3][4];
};
} // namespace math

namespace g3d {
struct LightSetData {
  s8 mLight[8];
  u8 mAmbient;
};

struct LightSet {
  LightSet() {}
  LightSet(const LightSet& rOther)
      : mSetting(rOther.mSetting), mData(rOther.mData) {}

  void* mSetting;
  LightSetData* mData;
};

class Camera {
public:
  void GetCameraMtx(math::MTX34* pMtx) const;
  void SetCameraMtxDirectly(const math::MTX34& rMtx);

  void* mData;
};

class ScnRoot {
public:
  void UpdateFrame();
  void CalcMaterial();
  void CalcVtx();
  void CalcWorld();
  void CalcView();
  void GatherDrawScnObj();
  void ZSort();
  void DrawOpa();
  void DrawXlu();
  Camera GetCamera(int id);
  Camera GetCurrentCamera();
  void SetCurrentCamera(int id);
  LightSet GetLightSet(int id);

  u8 GetCurrentCameraID() const { return mCurrentCameraID; }

  u8 mPad[0xf4];
  u8 mCurrentCameraID; // 0xF4
};
} // namespace g3d
} // namespace nw4r

namespace EGG {

struct Matrix34f {
  f32 mtx[3][4];
};

class ScreenBase;

class Screen {
public:
  Screen();

  u8 mData[0x38]; // the vtable pointer follows these members

  virtual void unk08();
  virtual void SetProjectionGX() const;
  virtual void CopyToG3D(nw4r::g3d::Camera camera) const;

  u8 mData2[0x68 - 0x3c];
};

class GlobalDrawState {
public:
  static void beginDrawView(u16 cameraId, const Matrix34f& mtx,
                            const ScreenBase& screen);

  static u32 sDrawFlag;
};

class FogManager {
public:
  void Calc();
  void LoadScreenClip(Screen& rScreen);
  void CopyToG3D(nw4r::g3d::ScnRoot* pScnRoot) const;

  u32 mVtable;
  u8 mFlags; // 0x4
};

struct LightObject {
  u8 mPad[0x76];
  u16 mFlags; // 0x76
};

struct LightManager {
  u8 mPad[0xc];
  LightObject** mLightObjects; // 0xC
  u8 mPad2[0x20 - 0x10];
  void* mTextureManager; // 0x20
};

class ShadowTextureManager {
public:
  ShadowTextureManager();

  u8 mData[0x44];

  virtual ~ShadowTextureManager() {}
};

class PostProcessMgr {
public:
  void add(void* pEffect);
  void remove(void* pEffect);

  static PostProcessMgr* sInstance;
};

class ScnRootEx {
public:
  ScnRootEx(nw4r::g3d::ScnRoot* pScnRoot);

  void calcView();
  void drawOpa();

  nw4r::g3d::ScnRoot* mpScnRoot;                // 0x00
  LightManager* mpLightManager;                 // 0x04
  FogManager* mpFogManager;                     // 0x08
  ShadowTextureManager* mpShadowTextureManager; // 0x0C
  u16 mSceneSettings;                           // 0x10
  u16 mFlags;                                   // 0x12
  u16 mDrawSettings;                            // 0x14
  nw4r::math::MTX34 mCameraMtx;                 // 0x18
  Screen mScreen;                               // 0x48
  u32 mUnkB0;                                   // 0xB0

  virtual ~ScnRootEx();
  virtual void disable();
  virtual void detach();
  virtual void reset();
  virtual nw4r::g3d::ScnRoot* replaceScnRoot(nw4r::g3d::ScnRoot* pScnRoot);
  virtual void doUpdateFrame();
  virtual void calcBeforeWorld();
  virtual void calcAfterWorld();
  virtual void calcCamera(u8 cameraId, void* pArg);
  virtual void beginDraw();
  virtual void drawAfterOpa();
  virtual void drawAfterXlu();
};

} // namespace EGG
