// Layout and some names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), 3D/Scn/ScnMgr.hpp
#pragma once

#include <egg/core/eggAllocator.hpp>
#include <egg/core/eggDisposer.hpp>
#include <egg/core/eggHeap.hpp>
#include <nw4r/g3d/g3d_scnobj.hpp>
#include <nw4r/ut/utList.hpp>

class LightMgrHolder;
class ModelDirector;
class TextureHolder;

namespace nw4r {
namespace g3d {
class ResAnmScn;
}
} // namespace nw4r

namespace EGG {

class ScnMdlEx;

class LightTextureManager {
public:
  void setTexture(const char* name, ScnMdlEx* model);
};

class LightManager {
public:
  u8 _00[0x20];
  LightTextureManager* mTextureManager; // 0x20
};

/// Draws a scene in passes: models in the order of their priorities, light maps and effects.
class ScnRenderer {
public:
  void setPriorityDrawXlu(nw4r::g3d::ScnObj* scnObj, u32 pass, u32 addedPriority);

  u8 _00[0x04];
  LightManager* mLightManager; // 0x04
  u8 _08[0xc4 - 0x08];
  void** mDrawPaths; // 0xc4
};

} // namespace EGG

/// The allocator that nw4r objects without an own one use
extern "C" EGG::Allocator* lbl_80386E64;

/// One of the scenes that models are drawn in: the main one, or a second one for the heads of Miis.
class ScnMgr : public EGG::Disposer {
public:
  enum { SCENE_COUNT = 2 };

  static ScnMgr* sInstance[SCENE_COUNT];

  static void initScn(u32 screenCount);
  static void calcAll();
  static void drawAll();
  static void reset();
  static void finalize();

  virtual ~ScnMgr();
  virtual void vf0c();
  virtual void init(EGG::Heap* heap);
  virtual void calc();
  virtual void draw();
  virtual void vf1c();
  virtual void insertModel(ModelDirector* model, u32 drawPriority);     // 0x20
  virtual void setModelPriority(ModelDirector* model, u32 drawPriority); // 0x24

  void appendModel(ModelDirector* model);
  void removeModel(ModelDirector* model);
  void appendScreenModel(ModelDirector* model);
  void updateModelPriority(ModelDirector* model, u32 drawPriority);

  /// Creates the next models in another heap.
  static void setHeap(EGG::Heap* heap, EGG::Allocator* allocator) {
    sInstance[0]->mHeap = heap;
    sInstance[0]->mAllocator = allocator;
    lbl_80386E64 = allocator;
  }
  static void setHeap(EGG::Heap* heap) { sInstance[0]->mHeap = heap; }
  static void setAllocator(EGG::Allocator* allocator) {
    lbl_80386E64 = sInstance[0]->mAllocator = allocator;
  }
  static void restoreHeap() {
    sInstance[0]->mHeap = sInstance[0]->_14;
    lbl_80386E64 = sInstance[0]->mAllocator = sInstance[0]->_1c;
  }

  EGG::Heap* mHeap;            // 0x10
  EGG::Heap* _14;              // 0x14, what mHeap is normally
  EGG::Allocator* mAllocator;    // 0x18
  EGG::Allocator* _1c;           // 0x1c, what mAllocator is normally
  EGG::Allocator* mAllocatorMem2; // 0x20
  u8 _24[0x30 - 0x24];
  EGG::ScnRenderer* mRenderer; // 0x30
  LightMgrHolder* mLightMgrHolder; // 0x34
  u8 _38[0x84 - 0x38];
  TextureHolder* mScreenTexture; // 0x84, gets a copy of the picture for screens on the course
  u8 _88[0x8c - 0x88];
  nw4r::g3d::ResAnmScn* mCameraAnimation; // 0x8c
  f32 mCameraFrame;            // 0x90
  u32 _94;                     // 0x94
};
static_assert(sizeof(ScnMgr) == 0x98);

/// Creates the ScnMgrs that a kind of scene needs.
class ScnMgrCreator {
public:
  static ScnMgrCreator* sInstance;

  virtual ~ScnMgrCreator();
  virtual void create(u32 sceneId); // 0x0c
};

extern "C" s32 lbl_1_data_2020; // number of screens
extern "C" u8 lbl_1_data_2030;  // frames to advance animations by
