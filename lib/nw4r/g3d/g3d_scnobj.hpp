// Class layouts from https://github.com/kiwi515/ogws (include/nw4r/g3d), decompiled by kiwi515 and GibHaltmannKill.
#pragma once

#include <nw4r/g3d/g3d_anmobj.hpp>
#include <nw4r/g3d/g3d_obj.hpp>
#include <nw4r/g3d/g3d_resmdl.hpp>
#include <rvl/mtx/mtx.h>

namespace nw4r {
namespace g3d {

class ICalcWorldCallback;
class IScnObjCallback;

class ScnObj : public G3dObj {
public:
  enum ForEachResult { FOREACHRESULT_OK, FOREACHRESULT_CONTINUE, FOREACHRESULT_RETURN, FOREACHRESULT_GOBACK };
  typedef ForEachResult (*ForEachFunc)(ScnObj* parent, void* info);

  enum ScnObjMtxType { MTX_LOCAL, MTX_WORLD, MTX_VIEW, MTX_TYPE_MAX };
  enum Timing { CALLBACK_TIMING_A = 1, CALLBACK_TIMING_B = 2, CALLBACK_TIMING_C = 4 };
  enum ExecOp {
    EXECOP_CALC_WORLD = 1,
    EXECOP_CALC_MAT = 2,
    EXECOP_CALC_VIEW = 4,
    EXECOP_DRAW_OPA = 8,
    EXECOP_DRAW_XLU = 16,
  };
  enum Option {
    OPTID_NONE,
    OPTID_DISABLE_GATHER_SCNOBJ,
    OPTID_DISABLE_CALC_WORLD,
    OPTID_DISABLE_CALC_MAT,
    OPTID_DISABLE_CALC_VTX,
    OPTID_DISABLE_CALC_VIEW,
    OPTID_DISABLE_DRAW_OPA,
    OPTID_DISABLE_DRAW_XLU,
  };

  virtual void G3dProc(u32 task, u32 param, void* info) = 0;                             // 0x0c
  virtual ~ScnObj();                                                                     // 0x10
  virtual ForEachResult ForEach(ForEachFunc func, void* info, bool postOrder) = 0;       // 0x1c
  virtual bool SetScnObjOption(u32 option, u32 value);                                   // 0x20
  virtual bool GetScnObjOption(u32 option, u32* value) const;                            // 0x24
  virtual f32 GetValueForSortOpa() const;                                                // 0x28
  virtual f32 GetValueForSortXlu() const;                                                // 0x2c
  virtual void CalcWorldMtx(const math::MTX34* parent, u32* param);                      // 0x30

  bool SetMtx(ScnObjMtxType type, const math::MTX34* mtx);
  bool GetMtx(ScnObjMtxType type, math::MTX34* mtx) const;

  void SetScnObjCallback(IScnObjCallback* callback) { mpFuncObjExec = callback; }
  void EnableScnObjCallbackTiming(Timing timing);
  void EnableScnObjCallbackExecOp(ExecOp op);

  math::MTX34 mMtxArray[MTX_TYPE_MAX]; // 0x0c
  u8 _9c[0xd4 - 0x9c];
  IScnObjCallback* mpFuncObjExec; // 0xd4
  u8 _d8[0xdc - 0xd8];

private:
  NW4R_G3D_RTTI_DECL_DERIVED(ScnObj, G3dObj);
};

/// Lets the game run its own code while a scene object is calculated or drawn.
class IScnObjCallback {
public:
  virtual ~IScnObjCallback() {}
  virtual void ExecCallback_CALC_WORLD(ScnObj::Timing, ScnObj*, u32, void*) {}
  virtual void ExecCallback_CALC_MAT(ScnObj::Timing, ScnObj*, u32, void*) {}
  virtual void ExecCallback_CALC_VIEW(ScnObj::Timing, ScnObj*, u32, void*) {}
  virtual void ExecCallback_DRAW_OPA(ScnObj::Timing, ScnObj*, u32, void*) {}
  virtual void ExecCallback_DRAW_XLU(ScnObj::Timing, ScnObj*, u32, void*) {}
};

class ScnLeaf : public ScnObj {
public:
  virtual void G3dProc(u32 task, u32 param, void* info) = 0;
  virtual ~ScnLeaf() {}
  virtual ForEachResult ForEach(ForEachFunc func, void* info, bool postOrder);
  virtual bool SetScnObjOption(u32 option, u32 value);
  virtual bool GetScnObjOption(u32 option, u32* value) const;
  virtual void CalcWorldMtx(const math::MTX34* parent, u32* param);

  void SetScale(const math::VEC3& scale) {
    mScale.x = scale.x;
    mScale.y = scale.y;
    mScale.z = scale.z;
  }
  void GetScale(math::VEC3* scale) const {
    if (scale) {
      scale->x = mScale.x;
      scale->y = mScale.y;
      scale->z = mScale.z;
    }
  }

private:
  math::VEC3 mScale; // 0xdc

  NW4R_G3D_RTTI_DECL_DERIVED(ScnLeaf, ScnObj);
};

class ScnGroup : public ScnObj {
public:
  static ScnGroup* Construct(MEMAllocator* allocator, u32* size, u32 maxChildren);

  virtual void G3dProc(u32 task, u32 param, void* info);
  virtual ~ScnGroup();
  virtual ForEachResult ForEach(ForEachFunc func, void* info, bool postOrder);
  virtual bool Insert(u32 idx, ScnObj* obj); // 0x34
  virtual ScnObj* Remove(u32 idx);           // 0x38
  virtual bool Remove(ScnObj* obj);          // 0x3c

  bool PushBack(ScnObj* obj) { return Insert(mNumScnObj, obj); }

private:
  ScnObj** mScnObjArray; // 0xdc
  u32 mSizeScnObj;       // 0xe0
  u32 mNumScnObj;        // 0xe4

  NW4R_G3D_RTTI_DECL_DERIVED(ScnGroup, ScnObj);
};

class ScnMdlSimple : public ScnLeaf {
public:
  enum AnmObjType {
    ANMOBJTYPE_CHR,
    ANMOBJTYPE_VIS,
    ANMOBJTYPE_MATCLR,
    ANMOBJTYPE_TEXPAT,
    ANMOBJTYPE_TEXSRT,
    ANMOBJTYPE_SHP,
    ANMOBJTYPE_NOT_SPECIFIED,
  };

  static ScnMdlSimple* Construct(MEMAllocator* allocator, u32* size, ResMdl model, int numView);

  virtual void G3dProc(u32 task, u32 param, void* info);
  virtual ~ScnMdlSimple();
  virtual bool SetScnObjOption(u32 option, u32 value);
  virtual bool GetScnObjOption(u32 option, u32* value) const;
  virtual bool SetAnmObj(AnmObj* obj, AnmObjType type = ANMOBJTYPE_NOT_SPECIFIED); // 0x34
  virtual bool RemoveAnmObj(AnmObj* obj);                                          // 0x38
  virtual AnmObj* RemoveAnmObj(AnmObjType type);                                   // 0x3c
  virtual AnmObj* GetAnmObj(AnmObjType type);                                      // 0x40
  virtual const AnmObj* GetAnmObj(AnmObjType type) const;                          // 0x44

  bool GetScnMtxPos(math::MTX34* mtx, ScnObjMtxType type, u32 nodeId) const;
  void EnableScnMdlCallbackTiming(Timing timing);
  void DisableScnMdlCallbackTiming(Timing timing);
  void SetScnMdlCallback(ICalcWorldCallback* callback) { mpCalcWorldCallback = callback; }
  /// The node that the callback runs for.
  void SetScnMdlCallbackNodeID(u32 id) { mCallbackNodeID = id; }

  // The world matrices of all nodes
  const math::MTX34* GetWorldMtxArray() const { return mWorldMtxArray; }

private:
  void* mResMdl;               // 0xe8
  math::MTX34* mWorldMtxArray; // 0xec
  u8 _f0[0x11c - 0xf0];
  ICalcWorldCallback* mpCalcWorldCallback; // 0x11c
  u8 mCallbackTiming;                      // 0x120
  u8 mCallbackDeleteOption;                // 0x121
  u16 mCallbackNodeID;                     // 0x122

  NW4R_G3D_RTTI_DECL_DERIVED(ScnMdlSimple, ScnLeaf);
};

} // namespace g3d
} // namespace nw4r
