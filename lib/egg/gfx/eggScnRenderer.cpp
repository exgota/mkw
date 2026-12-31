// Adapted from ogws (CC0): src/egg/gfxe/eggScnRenderer.cpp
#include "eggScnRenderer.hpp"
#include "eggCaptureEntry.hpp"

struct CaptureTarget {
  u8 mPad[0x10];
  virtual void unk08();
  virtual void unk0C();
  virtual void capture(void* pData);
};

extern "C" {
void DrawPathBase_createSceneProc(EGG::DrawPathBase* pPath,
                                  MEMAllocator* pAllocator);
void DrawPathBase_calc(EGG::DrawPathBase* pPath);
void fn_8021EBC8(EGG::DrawPathBase* pPath);
void CopyFromAnother__Q23EGG6ScreenFRCQ23EGG6Screen(void* pDst, const void* pSrc);
CaptureTarget* EGG_EGG__GlobalScreenCapture_Take(int id, bool alpha, const void* pOwner);
void EGG_EGG__GlobalScreenCapture_Release(int id, const void* pOwner);
extern u8 lbl_80384418[];
extern u32 lbl_80385FB0;
extern const u8 lbl_8038901C[4];
}

// Partial unit: 0x8023BD30..0x8023C684. The constructor, destructor,
// getNumDrawPath, disable and the vtable are not yet linked from source.
namespace EGG {

u16 ScnRenderer::getNumTiming() const { return 10; }

} // namespace EGG

extern "C" void ScnRenderer_createPath(EGG::ScnRenderer* pThis,
                                       u32 createFlags,
                                       MEMAllocator* pAllocator) {
  using namespace EGG;

  for (u16 i = 0; i < pThis->getNumDrawPath(); i++) {
    if (!(createFlags & 1 << i)) {
      continue;
    }

    switch (i) {
    case 0:
      pThis->mppPathSet[i] = new DrawPath0();
      break;
    case 1:
    case 2:
      pThis->mppPathSet[i] = new DrawPath1();
      break;
    case 3:
      pThis->mppPathSet[i] = new DrawPath3();
      break;
    case 4:
      pThis->mppPathSet[i] = new DrawPath4();
      break;
    case 5:
      pThis->mppPathSet[i] = new DrawPath5();
      break;
    }

    DrawPathBase* pPath = pThis->mppPathSet[i];
    DrawPathBase_createSceneProc(pPath, pAllocator);

    switch (i) {
    case 0:
      pPath->setPriorityScnProc(0, 1, true);
      pPath->setPriorityScnProc(1, 0x1a, true);
      pPath->setPriorityScnProc(2, 0x4b, false);
      break;
    case 1:
      pPath->setPriorityScnProc(0, 0, true);
      pPath->setPriorityScnProc(1, 0x33, true);
      pPath->setPriorityScnProc(2, 0x4c, true);
      break;
    case 3:
      pPath->setPriorityScnProc(0, 0x7e, false);
      pPath->setPriorityScnProc(1, 0x81, false);
      break;
    case 2:
      pPath->setPriorityScnProc(0, 0, false);
      pPath->setPriorityScnProc(1, 0x19, false);
      pPath->setPriorityScnProc(2, 0x32, false);
      break;
    case 4:
      pPath->setPriorityScnProc(0, 0x7f, false);
      pPath->setPriorityScnProc(1, 0x82, false);
      pPath->setPriorityScnProc(2, 0x86, false);
      break;
    case 5:
      pPath->setPriorityScnProc(0, 0x80, false);
      pPath->setPriorityScnProc(1, 0x83, false);
      pPath->setPriorityScnProc(2, 0x85, false);
      break;
    }
  }

  pThis->mDrawSettings &= ~0x10;
}

namespace EGG {

void ScnRenderer::attach() {
  for (u16 i = 0; i < getNumDrawPath(); i++) {
    if (mppPathSet[i] != 0) {
      mppPathSet[i]->pushToScnGroup(getScnGroup());
    }
  }
  pushToScnGroup(getScnGroup());
}

} // namespace EGG

extern "C" void ScnRenderer_detach(EGG::ScnRenderer* pThis) {
  using namespace EGG;

  for (u16 i = 0; i < pThis->getNumDrawPath(); i++) {
    if (pThis->mppPathSet[i] != 0) {
      pThis->mppPathSet[i]->removeFromScnGroup(pThis->getScnGroup());
    }
  }
  pThis->removeFromScnGroup(pThis->getScnGroup());
}

namespace EGG {

nw4r::g3d::ScnRoot*
ScnRenderer::replaceScnRoot(nw4r::g3d::ScnRoot* pScnRoot) {
  if (pScnRoot != mpScnRoot) {
    ScnRenderer_detach(this);
    nw4r::g3d::ScnRoot* pOld = ScnRootEx::replaceScnRoot(pScnRoot);
    attach();
    return pOld;
  }
  return pScnRoot;
}

void ScnRenderer::scnProcDraw(u16 idx) {
  switch (idx) {
  case 0:
    if (mRendererFlags & 4) {
      bool alpha = false;
      DrawPath4* pPath = static_cast<DrawPath4*>(mppPathSet[4]);
      if (pPath != 0 && (pPath->mSettings & 8)) {
        alpha = true;
      }
      EGG_EGG__GlobalScreenCapture_Take(3, alpha, this)->capture(&mCaptureData);
    }
    break;
  case 1:
    if (mRendererFlags & 4) {
      EGG_EGG__GlobalScreenCapture_Release(3, this);
    }
    break;
  }
}

} // namespace EGG

// setPriorityDrawOpa (name kept: referenced by src/)
extern "C" void ScnRenderer_setPriorityDrawOpa(EGG::ScnRenderer* pThis,
                            nw4r::g3d::ScnObj* pObj, u32 timing, u32 prio) {
  using namespace EGG;
  u8 prioMin, prioMax;
  pThis->getTimingPriorityRange(timing, &prioMin, &prioMax);
  pObj->SetPriorityDrawOpa(static_cast<u8>(prioMin + prio));
}

namespace EGG {

void ScnRenderer::setPriorityDrawXlu(nw4r::g3d::ScnObj* pObj, u32 timing,
                                     u32 prio) {
  u8 prioMin, prioMax;
  getTimingPriorityRange(timing, &prioMin, &prioMax);
  pObj->SetPriorityDrawXlu(static_cast<u8>(prioMin + prio));
}

} // namespace EGG

// setPriorityScnProc (name kept: referenced by src/)
extern "C" void ScnRenderer_configureProc(EGG::ScnRenderer* pThis, EGG::IScnProc* pProc,
                            u32 timing, u32 prio, u16 procIndex) {
  using namespace EGG;
  u8 prioMin, prioMax;
  bool opa = pThis->getTimingPriorityRange(timing, &prioMin, &prioMax);
  pProc->setPriorityScnProc(procIndex, prioMin + prio, opa);
}

namespace EGG {

void ScnRenderer::doUpdateFrame() {
  if (mppPathSet[5] != 0) {
    fn_8021EBC8(mppPathSet[5]);
  }
}

void ScnRenderer::beginDraw() {
  ScnRootEx::beginDraw();

  DrawPath4* pPath4 = static_cast<DrawPath4*>(mppPathSet[4]);
  if (pPath4 != 0) {
    if (mRendererFlags & 1) {
      DrawPath5* pPath5 = static_cast<DrawPath5*>(mppPathSet[5]);
      if (pPath5 != 0 && (pPath5->mEnable & 1) && !(pPath5->mSettings & 4)) {
        pPath4->mSettings |= 8;
      } else {
        pPath4->mSettings &= ~8;
      }
    } else {
      pPath4->mSettings &= ~8;
    }
  }

  CopyFromAnother__Q23EGG6ScreenFRCQ23EGG6Screen(lbl_80384418, &mScreen);

  for (u16 i = 0; i < getNumDrawPath(); i++) {
    if (mppPathSet[i] != 0) {
      DrawPathBase_calc(mppPathSet[i]);
    }
  }

  DrawPath0* pPath0 = static_cast<DrawPath0*>(mppPathSet[0]);
  if (pPath0 != 0) {
    pPath0->setPriorityScnProc(2, lbl_8038901C[pPath0->mStep], false);
  }

  bool enable = false;
  DrawPathBase* pPath2 = mppPathSet[2];
  if (pPath2 != 0 && (pPath2->mEnable & 1)) {
    enable = true;
  }

  DrawPath1* pPath1 = static_cast<DrawPath1*>(mppPathSet[1]);
  if (pPath1 != 0) {
    bool on = false;
    if (enable && (mRendererFlags & 2)) {
      on = true;
    }
    if (on) {
      pPath1->mSettings |= 0x10;
    } else {
      pPath1->mSettings &= ~0x10;
    }
  }

  if (enable) {
    DrawPath1* pPath = static_cast<DrawPath1*>(mppPathSet[2]);
    if (!(mRendererFlags & 2)) {
      pPath->mSettings |= 4;
    } else {
      pPath->mSettings &= ~4;
    }
  }

  lbl_80385FB0 =
      (mRendererFlags & 8) ? lbl_80385FB0 | 8 : lbl_80385FB0 & ~8;
}

} // namespace EGG
