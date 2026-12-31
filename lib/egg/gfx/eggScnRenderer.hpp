// Adapted from ogws (CC0): include/egg/gfxe/eggScnRenderer.h
#pragma once

#include "eggScnRootEx.hpp"

#include <rk_types.h>

struct MEMAllocator;

namespace nw4r {
namespace g3d {

class ScnGroup;
class ScnObj {
public:
  void SetPriorityDrawOpa(int prio);
  void SetPriorityDrawXlu(int prio);
};

} // namespace g3d
} // namespace nw4r

namespace EGG {

// Local view of EGG::IScnProc (eggIScnProc.hpp clashes with eggScnRootEx.hpp).
class IScnProc {
protected:
  void* mpDataSet; // 0x00
  u16 mNumScnProc; // 0x04

public:
  IScnProc() : mpDataSet(0), mNumScnProc(0) {}

  virtual void scnProcDraw(u16 idx) = 0;
  virtual ~IScnProc();

  void createScnProc(u16 procNum, MEMAllocator* pAllocator);
  void setPriorityScnProc(u16 procIndex, u8 priority, bool opa);
  void pushToScnGroup(nw4r::g3d::ScnGroup* pScnGroup);
  void removeFromScnGroup(nw4r::g3d::ScnGroup* pScnGroup);
};

struct DrawPathHeader {
  u8 mEnable; // 0x00
  virtual ~DrawPathHeader();
};

class DrawPathBase : public DrawPathHeader, public IScnProc {
public:
  virtual ~DrawPathBase();
  virtual void scnProcDraw(u16 idx);
};

class DrawPath0 : public DrawPathBase {
public:
  DrawPath0();
  u8 mPad[0x20 - 0x14];
  u32 mStep; // 0x20
  u8 mPad2[0x34 - 0x24];
};

class DrawPath1 : public DrawPathBase {
public:
  DrawPath1();
  u16 mSettings; // 0x14
  u8 mPad[0x34 - 0x16];
};

class DrawPath3 : public DrawPathBase {
public:
  DrawPath3();
  u16 mSettings; // 0x14
  u8 mPad[0x18 - 0x16];
};

class DrawPath4 : public DrawPathBase {
public:
  DrawPath4();
  u8 mPad[0x18 - 0x14];
  u16 mSettings; // 0x18
  u8 mPad2[0xcc - 0x1a];
};

class DrawPath5 : public DrawPathBase {
public:
  DrawPath5();
  u8 mPad[0x18 - 0x14];
  u16 mSettings; // 0x18
  u8 mPad2[0x8c - 0x1a];
};

class ScnRenderer : public ScnRootEx, public IScnProc {
public:
  struct TimingPriority {
    u8 prioMin; // 0x0
    u8 prioMax; // 0x1
    bool opa;   // 0x2
  };

  ScnRenderer(nw4r::g3d::ScnRoot* pScnRoot);
  virtual ~ScnRenderer();

  virtual void disable();
  virtual nw4r::g3d::ScnRoot* replaceScnRoot(nw4r::g3d::ScnRoot* pScnRoot);
  virtual void doUpdateFrame();
  virtual void beginDraw();
  virtual void scnProcDraw(u16 idx);
  virtual u16 getNumDrawPath() const;
  virtual u16 getNumTiming() const;

  void attach();
  void setPriorityDrawXlu(nw4r::g3d::ScnObj* pObj, u32 timing, u32 prio);

  bool getTimingPriorityRange(u32 timing, u8* pPrioMin, u8* pPrioMax) const {
    if (pPrioMin != 0) {
      *pPrioMin = mpTimingPrioritySet[timing].prioMin;
    }
    if (pPrioMax != 0) {
      *pPrioMax = mpTimingPrioritySet[timing].prioMax;
    }
    return mpTimingPrioritySet[timing].opa;
  }

  nw4r::g3d::ScnGroup* getScnGroup() const {
    return reinterpret_cast<nw4r::g3d::ScnGroup*>(mpScnRoot);
  }

  DrawPathBase** mppPathSet;           // 0xC4
  TimingPriority* mpTimingPrioritySet; // 0xC8
  u16 mRendererFlags;                  // 0xCC
  u16 mReserved;
  u32 mCaptureData; // 0xD0
};

} // namespace EGG
