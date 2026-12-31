// Layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), 3D/Model/ShadowModelDirector.hpp
#pragma once

#include <egg/core/eggDisposer.hpp>

#include "model/ModelDirector.hpp"

struct ShadowModelNode {
  ShadowModelNode() {
    mShadowNode.succ = nullptr;
    mShadowNode.pred = nullptr;
    _54 = false;
  }

  nw4r::ut::Node mShadowNode; // 0x4c
  bool _54;                   // 0x54
};

class ShadowModelDirector : public ModelDirector, public ShadowModelNode {
public:
  ShadowModelDirector(ClipInfo* clipInfo, u32 unused, u32 flags);
  explicit ShadowModelDirector(u32 flags);
  virtual ~ShadowModelDirector();
  virtual void setScnMdlOptions(nw4r::g3d::ScnObj* scnObj, bool rendered, bool onlyDisableDraw);
};
static_assert(sizeof(ShadowModelDirector) == 0x58);

class ShadowModelManager {
public:
  static ShadowModelManager* createInstance();
  static void destroyInstance();

  ShadowModelManager();
  void insertModel(ShadowModelDirector* model);
  void insertModel2(ShadowModelDirector* model);
  void draw();
  void draw2();

  static ShadowModelManager* spInstance;

private:
  EGG::TDisposer<ShadowModelManager> mDisposer; // 0x00
public:
  virtual ~ShadowModelManager();                // vptr at 0x10
private:
  nw4r::ut::List mList1;                        // 0x14
  nw4r::ut::List mList2;                        // 0x20
  nw4r::ut::List mList3;                        // 0x2c
  nw4r::ut::List mList4;                        // 0x38
  u32 mDrawMode;                                // 0x44
};
static_assert(sizeof(ShadowModelManager) == 0x48);
