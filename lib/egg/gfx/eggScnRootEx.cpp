// Source:
// https://github.com/doldecomp/ogws/blob/master/src/egg/gfxe/eggScnRootEx.cpp

#include "eggScnRootEx.hpp"

extern "C" {
void SetsUpdatesandDitherGX(bool opa, bool loadProjection);
void Calc__Q23EGG12LightManagerFPQ34nw4r3g3d7ScnRoot(EGG::LightManager* pManager, nw4r::g3d::ScnRoot* pScnRoot);
void CalcView__Q23EGG12LightManagerFRCQ34nw4r4math5MTX34UcPQ34nw4r3g3d7ScnRoot(EGG::LightManager* pManager, const nw4r::math::MTX34& rMtx,
                 u8 cameraId, nw4r::g3d::ScnRoot* pScnRoot);
void DoneDraw__Q23EGG12LightManagerFv(EGG::LightManager* pManager);
void LightMap_sendToGPU(void* pTextureManager, f32 x, f32 y, f32 w, f32 h);
void CopyFromAnother__Q23EGG6ScreenFRCQ23EGG6Screen(EGG::Screen* pScreen, void* pArg);
const f32* GetDataEfb__Q23EGG6ScreenCFv(EGG::Screen* pScreen);
void ShadowTextureManager_calc(EGG::ShadowTextureManager* pManager);
void ShadowTextureManager_draw(EGG::ShadowTextureManager* pManager, EGG::Screen* pScreen);
void fn_802402E0();
void StateGX_resetCachedState();
void ScnRootEx_setGXDrawSettings(EGG::ScnRootEx* pRoot, bool opa);
void PSMTXIdentity(nw4r::math::MTX34* pMtx);
extern nw4r::math::MTX34 lbl_80384140;
}

namespace EGG {

ScnRootEx::ScnRootEx(nw4r::g3d::ScnRoot* pScnRoot)
    : mpScnRoot(pScnRoot), mpLightManager(0), mpFogManager(0),
      mpShadowTextureManager(0), mSceneSettings(0x1ff7), mFlags(0),
      mDrawSettings(0x3f) {
  pScnRoot->GetCamera(mpScnRoot->mCurrentCameraID).GetCameraMtx(&mCameraMtx);
  mpShadowTextureManager = new ShadowTextureManager();
  mUnkB0 = 0;
}

ScnRootEx::~ScnRootEx() {
  if (!(mFlags & 0x10)) {
    detach();
  }
  delete mpShadowTextureManager;
  mpShadowTextureManager = 0;
}

void ScnRootEx::disable() { mFlags |= 0x8; }

void ScnRootEx::detach() {
  mFlags |= 0x10;
  if (PostProcessMgr::sInstance != 0) {
    PostProcessMgr::sInstance->remove(mpShadowTextureManager);
    mFlags &= ~0x4;
  }
}

} // namespace EGG

extern "C" {

void ScnRenderer_setLightMgr(EGG::ScnRootEx* pRoot, EGG::LightManager* pManager) {
  pRoot->mpLightManager = pManager;
}

void ScnRenderer_setFogMgr(EGG::ScnRootEx* pRoot, EGG::FogManager* pManager) {
  pRoot->mpFogManager = pManager;
}

void ScnRootEx_updateFrame(EGG::ScnRootEx* pRoot) {
  if (pRoot->mSceneSettings & 0x10) {
    pRoot->mpScnRoot->UpdateFrame();
  }
  pRoot->doUpdateFrame();
}

} // extern "C"

namespace EGG {

void ScnRootEx::doUpdateFrame() {}

} // namespace EGG

extern "C" {

void ScnRootEx_calcMaterial(EGG::ScnRootEx* pRoot) {
  if (pRoot->mSceneSettings & 0x40) {
    pRoot->mpScnRoot->CalcMaterial();
  }
}

void ScnRootEx_calcVtx(EGG::ScnRootEx* pRoot) {
  if (pRoot->mSceneSettings & 0x80) {
    pRoot->mpScnRoot->CalcVtx();
  }
}

void ScnRootEx_calcWorld(EGG::ScnRootEx* pRoot) {
  pRoot->calcBeforeWorld();
  if (pRoot->mSceneSettings & 0x20) {
    pRoot->mpScnRoot->CalcWorld();
    pRoot->mFlags |= 0x2;
  }
  pRoot->calcAfterWorld();
}

void ScnRootEx_updateCamera(EGG::ScnRootEx* pRoot, int cameraId,
                 const nw4r::math::MTX34& rMtx, void* pArg) {
  pRoot->mFlags &= ~0x1;
  pRoot->mpScnRoot->GetCamera(cameraId).SetCameraMtxDirectly(rMtx);
  pRoot->calcCamera(cameraId, pArg);
}

} // extern "C"

namespace EGG {

void ScnRootEx::calcView() {
  beginDraw();
  bool doCalc = (mSceneSettings & 0x100) && (mFlags & 0x2);
  if (doCalc && !(mSceneSettings & 0x8000)) {
    mpScnRoot->CalcView();
  }
}

} // namespace EGG

extern "C" {

void ScnRootEx_gatherDrawScnObj(EGG::ScnRootEx* pRoot) {
  if (pRoot->mSceneSettings & 0x200) {
    pRoot->mpScnRoot->GatherDrawScnObj();
  }
}

void ScnRootEx_ZSort(EGG::ScnRootEx* pRoot) {
  if (pRoot->mSceneSettings & 0x400) {
    pRoot->mpScnRoot->ZSort();
  }
}

} // extern "C"

namespace EGG {

void ScnRootEx::drawOpa() {
  if (mSceneSettings & 0x800) {
    ScnRootEx_setGXDrawSettings(this, true);
    mpScnRoot->DrawOpa();
  }
  drawAfterOpa();
}

} // namespace EGG

extern "C" {

void ScnRootEx_drawXlu(EGG::ScnRootEx* pRoot) {
  if (pRoot->mSceneSettings & 0x1000) {
    ScnRootEx_setGXDrawSettings(pRoot, false);
    pRoot->mpScnRoot->DrawXlu();
  }
  pRoot->drawAfterXlu();
}

} // extern "C"

namespace EGG {

void ScnRootEx::calcBeforeWorld() {
  if (mpLightManager != 0) {
    Calc__Q23EGG12LightManagerFPQ34nw4r3g3d7ScnRoot(mpLightManager, mpScnRoot);
  }
  if (mpFogManager != 0) {
    mpFogManager->Calc();
  }
  PSMTXIdentity(&mCameraMtx);
}

void ScnRootEx::calcAfterWorld() {
  if (mSceneSettings & 0x2) {
    ShadowTextureManager_calc(mpShadowTextureManager);
    int enable = mSceneSettings & 0x4;
    if (enable && !(mFlags & 0x4)) {
      PostProcessMgr::sInstance->add(mpShadowTextureManager);
    } else if (!enable && (mFlags & 0x4)) {
      PostProcessMgr::sInstance->remove(mpShadowTextureManager);
      mFlags &= ~0x4;
    }
  }
}

void ScnRootEx::calcCamera(u8 cameraId, void* pArg) {
  CopyFromAnother__Q23EGG6ScreenFRCQ23EGG6Screen(&mScreen, pArg);
  mpScnRoot->SetCurrentCamera(cameraId);
  nw4r::g3d::Camera camera = mpScnRoot->GetCurrentCamera();
  camera.GetCameraMtx(&mCameraMtx);
  mScreen.CopyToG3D(camera);
}

void ScnRootEx::beginDraw() {
  GlobalDrawState::beginDrawView(
      mpScnRoot->mCurrentCameraID,
      reinterpret_cast<const Matrix34f&>(mCameraMtx),
      reinterpret_cast<const ScreenBase&>(mScreen));
  fn_802402E0();
  lbl_80384140 = mCameraMtx;
  if (mpLightManager != 0) {
    CalcView__Q23EGG12LightManagerFRCQ34nw4r4math5MTX34UcPQ34nw4r3g3d7ScnRoot(mpLightManager, mCameraMtx,
                mpScnRoot->GetCurrentCameraID(), mpScnRoot);
  }
  if (mpFogManager != 0) {
    mpFogManager->LoadScreenClip(mScreen);
    mpFogManager->CopyToG3D(mpScnRoot);
  }
  StateGX_resetCachedState();
  if (mpLightManager != 0 && (mSceneSettings & 0x1)) {
    const f32* pRect = GetDataEfb__Q23EGG6ScreenCFv(&mScreen);
    LightMap_sendToGPU(mpLightManager->mTextureManager, pRect[0], pRect[1], pRect[2],
                pRect[3]);
  }
  if ((mSceneSettings & 0x2) && !(mFlags & 0x4)) {
    ShadowTextureManager_draw(mpShadowTextureManager, &mScreen);
  }
}

void ScnRootEx::drawAfterOpa() {}

void ScnRootEx::drawAfterXlu() {}

} // namespace EGG

extern "C" {

void ScnRootEx_calcView(EGG::ScnRootEx* pRoot) {
  bool doCalc = (pRoot->mSceneSettings & 0x100) && (pRoot->mFlags & 0x2);
  if (doCalc && (pRoot->mSceneSettings & 0x8000)) {
    pRoot->mpScnRoot->CalcView();
  }
}

} // extern "C"

namespace EGG {

void ScnRootEx::reset() {
  if (mpLightManager != 0) {
    DoneDraw__Q23EGG12LightManagerFv(mpLightManager);
  }
  if (mpFogManager != 0) {
    mpFogManager->mFlags &= ~0x4;
  }
  mFlags |= 0x1;
  mFlags &= ~0x2;
}

nw4r::g3d::ScnRoot* ScnRootEx::replaceScnRoot(nw4r::g3d::ScnRoot* pScnRoot) {
  nw4r::g3d::ScnRoot* pOld = mpScnRoot;
  mpScnRoot = pScnRoot;
  return pOld;
}

} // namespace EGG

extern "C" {

void ScnRootEx_setGXDrawSettings(EGG::ScnRootEx* pRoot, bool opa) {
  u32 flag = 0;
  if (opa) {
    if (pRoot->mDrawSettings & 0x1) {
      flag |= 1;
    }
    if (pRoot->mDrawSettings & 0x2) {
      flag |= 2;
    }
    if (pRoot->mDrawSettings & 0x4) {
      flag |= 4;
    }
  } else {
    if (pRoot->mDrawSettings & 0x8) {
      flag |= 1;
    }
    if (pRoot->mDrawSettings & 0x10) {
      flag |= 2;
    }
    if (pRoot->mDrawSettings & 0x20) {
      flag |= 4;
    }
  }
  EGG::GlobalDrawState::sDrawFlag = flag;
  SetsUpdatesandDitherGX(opa, true);
}

int ScnRootEx_getLightObjects(EGG::ScnRootEx* pRoot, int cameraId,
                EGG::LightObject** ppLights, int* pAmbient) {
  if (pRoot->mpLightManager == 0 || cameraId < 0) {
    return 0;
  }
  int num = 0;
  nw4r::g3d::LightSet lightSet = pRoot->mpScnRoot->GetLightSet(cameraId);
  if (ppLights != 0) {
    for (int i = 0; i < 8; i++) {
      s8 idx = lightSet.mData->mLight[i];
      if (idx != -1) {
        EGG::LightObject* pObj = pRoot->mpLightManager->mLightObjects[(u16)idx];
        if (pObj->mFlags & 0x1) {
          ppLights[num++] = pObj;
        }
      }
    }
  }
  if (pAmbient != 0) {
    u8 ambient = lightSet.mData->mAmbient;
    if ((s8)ambient != -1) {
      *pAmbient = ambient;
    } else {
      *pAmbient = -1;
    }
  }
  return num;
}

} // extern "C"
