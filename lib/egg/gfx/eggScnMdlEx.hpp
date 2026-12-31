// Layout and some names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), core/egg/3D/Scn.hpp
#pragma once

#include <egg/math/eggMatrix.hpp>
#include <nw4r/g3d/g3d_scnmdl.hpp>
#include <rvl/mtx/mtx.h>

namespace nw4r {
namespace g3d {
class ResMatMisc;
}
} // namespace nw4r

namespace EGG {

/// Wraps one scene object and remembers what kind it is.
class ScnMdlEx {
public:
  enum Type { TYPE_MDL_SIMPLE, TYPE_MDL, TYPE_MDL_1MAT_1SHP, TYPE_3, TYPE_RFL };

  explicit ScnMdlEx(nw4r::g3d::ScnObj* scnObj);

  nw4r::g3d::ResMdl getResMdl();
  nw4r::g3d::ResMatMisc getResMatMisc(u16 matIdx);
  u16 replaceTexture(const char* name, const GXTexObj* texture, bool setFilterAndWrap,
                     u32* indices, u16 maxCount, bool useCopiedMat);
  void func_80230ae0(int mode);
  static u32 getDrawMode(u32 drawFlag);
  static u32 getDrawCtrl(u32 drawFlag, u8* useMat);

  void setMtx(const Matrix34f& mtx) {
    if (mScnObj) {
      mScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }
  }
  void getMtx(Matrix34f& mtx) const {
    if (mScnObj) {
      PSMTXCopy(mScnObj->mMtxArray[nw4r::g3d::ScnObj::MTX_LOCAL].mtx, mtx.mtx);
    } else {
      PSMTXIdentity(mtx.mtx);
    }
  }

  void setScale(const Vector3f& scale) {
    if (mScnObj) {
      ((nw4r::g3d::ScnLeaf*)mScnObj)->SetScale(scale);
    }
  }
  void getScale(Vector3f& scale) const {
    if (mScnObj) {
      ((nw4r::g3d::ScnLeaf*)mScnObj)->GetScale(&scale);
    } else {
      scale.x = scale.y = scale.z = 1.0f;
    }
  }

  // Each of these returns null if the object is of another kind.
  nw4r::g3d::ScnMdlSimple* getScnMdlSimple() const {
    return isScnMdlSimple() ? (nw4r::g3d::ScnMdlSimple*)mScnObj : nullptr;
  }
  nw4r::g3d::ScnMdl* getScnMdl() const {
    return mType == TYPE_MDL ? (nw4r::g3d::ScnMdl*)mScnObj : nullptr;
  }
  nw4r::g3d::ScnRfl* getScnRfl() const {
    return mType == TYPE_RFL ? (nw4r::g3d::ScnRfl*)mScnObj : nullptr;
  }
  bool isScnMdlSimple() const { return mType == TYPE_MDL_SIMPLE || mType == TYPE_MDL; }

  nw4r::g3d::ScnObj* mScnObj; // 0x00
  s32 mType;                  // 0x04
  u8 _08[0x10 - 0x08];

  virtual ~ScnMdlEx();
};
static_assert(sizeof(ScnMdlEx) == 0x14);

} // namespace EGG
