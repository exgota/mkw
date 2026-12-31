// Class layouts from https://github.com/kiwi515/ogws (include/nw4r/g3d), decompiled by kiwi515 and GibHaltmannKill.
#pragma once

#include <nw4r/g3d/g3d_resmdl.hpp>
#include <nw4r/math/mathTypes.hpp>
#include <rvl/mtx/mtx.h>

namespace nw4r {
namespace g3d {

struct ChrAnmResult;
class FuncObjCalcWorld;

/// Gives a callback access to the matrix of the node that is being calculated.
class WorldMtxManip {
public:
  void GetMtx(math::MTX34* mtx) const {
    if (mtx) {
      PSMTXCopy(mM->mtx, mtx->mtx);
    }
  }
  void SetMtx(const math::MTX34* mtx) {
    if (mtx) {
      PSMTXCopy(mtx->mtx, mM->mtx);
    } else {
      PSMTXIdentity(mM->mtx);
    }
  }
  // For callers that always have a matrix
  void SetMtx(const math::MTX34& mtx) { PSMTXCopy(mtx.mtx, mM->mtx); }

private:
  math::MTX34* mM; // 0x00
  math::VEC3* mS;  // 0x04
  u32* mWMAttr;    // 0x08
};

/// Lets the game run its own code while the node matrices of a model are calculated.
class ICalcWorldCallback {
public:
  virtual ~ICalcWorldCallback() {}
  virtual void ExecCallbackA(ChrAnmResult* result, ResMdl model, FuncObjCalcWorld* function);
  virtual void ExecCallbackB(WorldMtxManip* manip, ResMdl model, FuncObjCalcWorld* function) {}
  virtual void ExecCallbackC(math::MTX34* mtxs, ResMdl model, FuncObjCalcWorld* function);
};

} // namespace g3d
} // namespace nw4r
