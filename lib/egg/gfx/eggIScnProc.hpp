// Source:
// https://github.com/doldecomp/ogws/blob/master/include/egg/gfxe/eggIScnProc.h

#pragma once

#include <rk_types.h>
#include <nw4r/math/mathTypes.hpp>

struct MEMAllocator;

namespace nw4r {
namespace g3d {

class G3dObj {
public:
  void Destroy();
};

class ScnObj : public G3dObj {
public:
  enum ScnObjMtxType {
    MTX_LOCAL,
    MTX_WORLD,
    MTX_VIEW,
    MTX_TYPE_MAX,
  };

  bool SetMtx(ScnObjMtxType type, const math::MTX34& mtx);
  void SetPriorityDrawOpa(int prio);
  void SetPriorityDrawXlu(int prio);
};

class ScnGroup : public ScnObj {
public:
  virtual void G3dProc(u32, u32, void*);
  virtual ~ScnGroup();
  virtual u32 GetTypeObj() const;
  virtual const char* GetTypeName() const;
  virtual bool IsDerivedFrom(u32) const;
  virtual int ForEach(void*, void*, bool);
  virtual bool SetScnObjOption(u32, u32);
  virtual bool GetScnObjOption(u32, u32*) const;
  virtual f32 GetValueForSortOpa() const;
  virtual f32 GetValueForSortXlu() const;
  virtual void CalcWorldMtx(const math::MTX34*, u32*);
  virtual bool Insert(u32 idx, ScnObj* pObj);
  virtual ScnObj* Remove(u32 idx);
  virtual bool Remove(ScnObj* pObj);

  u32 Size() const { return mNumScnObj; }

private:
  u8 mPad[0xE4 - 0x04];
  u32 mNumScnObj; // 0xE4
};

class ScnProc : public ScnObj {
public:
  typedef void (*DrawProc)(ScnProc* pScnProc, bool opa);

  static ScnProc* Construct(MEMAllocator* pAllocator, u32* pSize, DrawProc pProc,
                            bool opa, bool xlu, u32 userDataSize = 0);

  void SetDrawProc(DrawProc pProc, bool opa, bool xlu) {
    mpDrawProc = pProc;
    if (opa) {
      mFlag |= 1;
    } else {
      mFlag &= ~1;
    }
    if (xlu) {
      mFlag |= 2;
    } else {
      mFlag &= ~2;
    }
  }

  void SetUserData(void* pData) { mpUserData = pData; }
  void* GetUserData() { return mpUserData; }

private:
  u8 mPad[0xE8];
  u32 mFlag;           // 0xE8
  DrawProc mpDrawProc; // 0xEC
  void* mpUserData;    // 0xF0
};

} // namespace g3d
} // namespace nw4r

namespace EGG {

class IScnProc {
public:
  struct ProcData {
    IScnProc* mpThis;              // 0x00
    nw4r::g3d::ScnProc* mpScnProc; // 0x04
    u16 mStep;                     // 0x08
    bool mOpa;                     // 0x0A
  };

protected:
  ProcData* mpDataSet; // 0x00
  u16 mNumScnProc;     // 0x04

public:
  virtual void scnProcDraw(u16 idx) = 0; // vt+0x08
  virtual ~IScnProc();                   // vt+0x0C

  void createScnProc(u16 procNum, MEMAllocator* pAllocator);
  void setPriorityScnProc(u16 procIndex, u8 priority, bool opa);
  void pushToScnGroup(nw4r::g3d::ScnGroup* pScnGroup);
  void removeFromScnGroup(nw4r::g3d::ScnGroup* pScnGroup);

  static void drawProcFunc(nw4r::g3d::ScnProc* pScnProc, bool opa);

  ProcData* getData(u16 procIndex) { return &mpDataSet[procIndex]; }
  u16 getNumScnProc() const { return mNumScnProc; }
};

} // namespace EGG
