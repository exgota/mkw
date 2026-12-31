// Source:
// https://github.com/doldecomp/ogws/blob/master/src/egg/gfxe/eggIScnProc.cpp

#include <egg/gfx/eggIScnProc.hpp>
#include <rvl/mtx/mtx.h>

extern "C" {
extern MEMAllocator* lbl_80386E64;
extern u16 lbl_80385FB8;
void SetsUpdatesandDitherGX(bool opa, bool b);
void StateGX_resetCachedState(void);
}

namespace EGG {

IScnProc::~IScnProc() {
  if (mpDataSet != NULL) {
    for (int i = 0; i < getNumScnProc(); i++) {
      mpDataSet[i].mpScnProc->Destroy();
      mpDataSet[i].mpScnProc = NULL;
    }

    delete[] mpDataSet;
    mpDataSet = NULL;
  }
}

void IScnProc::createScnProc(u16 procNum, MEMAllocator* pAllocator) {
  mNumScnProc = procNum;
  mpDataSet = new ProcData[mNumScnProc];

  nw4r::math::MTX34 ident;
  PSMTXIdentity(ident.mtx);

  for (u16 i = 0; i < getNumScnProc(); i++) {
    u32 size;
    mpDataSet[i].mpScnProc = nw4r::g3d::ScnProc::Construct(
        pAllocator == NULL ? lbl_80386E64 : pAllocator, &size,
        IScnProc::drawProcFunc, true, false);

    mpDataSet[i].mpScnProc->SetUserData(&mpDataSet[i]);
    mpDataSet[i].mpScnProc->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, ident);
    mpDataSet[i].mStep = i;
    mpDataSet[i].mpThis = this;
    mpDataSet[i].mOpa = true;

    setPriorityScnProc(i, i, true);
  }
}

void IScnProc::setPriorityScnProc(u16 procIndex, u8 priority, bool opa) {
  nw4r::g3d::ScnProc* pScnProc = getData(procIndex)->mpScnProc;

  if (opa) {
    pScnProc->SetDrawProc(IScnProc::drawProcFunc, true, false);
    pScnProc->SetPriorityDrawOpa(priority);
  } else {
    pScnProc->SetDrawProc(IScnProc::drawProcFunc, false, true);
    pScnProc->SetPriorityDrawXlu(priority);
  }

  mpDataSet[procIndex].mOpa = opa;
}

void IScnProc::pushToScnGroup(nw4r::g3d::ScnGroup* pScnGroup) {
  for (u16 i = 0; i < getNumScnProc(); i++) {
    pScnGroup->Insert(pScnGroup->Size(), getData(i)->mpScnProc);
  }
}

void IScnProc::removeFromScnGroup(nw4r::g3d::ScnGroup* pScnGroup) {
  for (u16 i = 0; i < getNumScnProc(); i++) {
    pScnGroup->Remove(getData(i)->mpScnProc);
  }
}

void IScnProc::drawProcFunc(nw4r::g3d::ScnProc* pScnProc, bool opa) {
  ProcData* pData = static_cast<ProcData*>(pScnProc->GetUserData());

  SetsUpdatesandDitherGX(opa, false);
  lbl_80385FB8 &= ~0x40;

  pData->mpThis->scnProcDraw(pData->mStep);
  StateGX_resetCachedState();

  SetsUpdatesandDitherGX(opa, (lbl_80385FB8 & 0x40) != 0);
}

} // namespace EGG
